#include <Windows.h>

#include "engine/tile_disk_cache.hpp"
#include "engine/cache_directory.hpp"
#include "core/log.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <condition_variable>
#include <deque>
#include <filesystem>
#include <fstream>
#include <map>
#include <mutex>
#include <optional>
#include <span>
#include <thread>

namespace BETTERMAP_ENGINE_NAMESPACE {
namespace {
namespace fs = std::filesystem;
using minimap::Rgb;
using minimap::TileKey;
using Clock = std::chrono::steady_clock;

// Fixed slots bound the cache without directory scans or cleanup on the game thread.
constexpr unsigned slot_count = 1024;
static_assert(sizeof(Rgb) == 3);
constexpr std::uint32_t format = 0x324d4d47; // GMM2; bump with rasterizer or file format changes.

struct TileHeader {
    std::uint64_t world, geometry;
    std::uint32_t format_id;
    int x, z;
    std::uint32_t checksum;
};
static_assert(sizeof(TileHeader) == 32);

} // namespace

std::uint32_t map_tile_checksum(const std::vector<Rgb>& pixels) noexcept {
    std::uint32_t hash = 2166136261u;
    for (const auto& pixel : pixels) {
        hash = (hash ^ (pixel.r | std::uint32_t(pixel.g) << 8 | std::uint32_t(pixel.b) << 16)) * 16777619u;
    }
    return hash;
}

namespace {
// Steam stages Workshop volumes in Data on each launch. Their filesystem
// timestamps are transient, but the VDF timestamp at offset 280 sets priority.
using VolumeHeader = std::array<char, 296>;
std::optional<VolumeHeader> volume_header(const fs::path& path) {
    VolumeHeader bytes{};
    std::ifstream file(path, std::ios::binary);
    if (!file.read(bytes.data(), bytes.size()) ||
            std::string_view(bytes.data() + 256, 12) != "PSVDSC_V2.00") return {};
    return bytes;
}

std::wstring volume_name(const fs::path& path) {
    auto name = path.filename().wstring();
    for (auto& ch : name) if (ch >= L'A' && ch <= L'Z') ch += L'a' - L'A';
    return name;
}

using WorkshopSources = std::multimap<std::wstring, fs::path>;
std::optional<VolumeHeader> staged_volume(const WorkshopSources& sources, const fs::path& path, std::uintmax_t size) {
    const auto [first, last] = sources.equal_range(volume_name(path));
    if (first == last) return {};
    const auto staged = volume_header(path);
    if (!staged) return {};
    for (auto it = first; it != last; ++it) {
        if (fs::file_size(it->second) != size) continue;
        auto original = volume_header(it->second);
        if (!original) continue;
        std::copy_n(staged->begin() + 280, 4, original->begin() + 280);
        if (*original == *staged) return staged;
    }
    return {};
}
}

std::uint64_t map_installation_fingerprint(const fs::path& system, bool workshop) {
    const auto root = system.parent_path();
#ifdef BETTERMAP_G1
    const auto executable = fs::exists(system / L"GothicMod.exe") ? L"GothicMod.exe" : L"Gothic.exe";
    constexpr auto workshop_path = L"workshop/content/65540";
#else
    constexpr auto executable = L"Gothic2.exe";
    constexpr auto workshop_path = L"workshop/content/39510";
#endif
    std::vector<fs::path> assets{system / executable};
    std::vector directories{root / L"Data", root / L"_work/Data"};
    const auto workshop_root = root.parent_path().parent_path() / workshop_path;
    if (workshop) directories.push_back(workshop_root);
    WorkshopSources sources;
    for (const auto& data : directories) {
        if (!fs::exists(data)) continue;
        for (const auto& entry : fs::recursive_directory_iterator(data)) {
            const auto ext = entry.path().extension();
            if ((_wcsicmp(ext.c_str(), L".vdf") == 0 || _wcsicmp(ext.c_str(), L".mod") == 0 ||
                    _wcsicmp(ext.c_str(), L".zen") == 0 || _wcsicmp(ext.c_str(), L".tex") == 0) &&
                    entry.is_regular_file() &&
                    _wcsicmp(entry.path().filename().c_str(), L"GothicMinimap-UnionHud.vdf") != 0 &&
                    _wcsicmp(entry.path().filename().c_str(), L"BetterMap-G1.vdf") != 0 &&
                    _wcsicmp(entry.path().filename().c_str(), L"BetterMap.vdf") != 0) {
                assets.push_back(entry.path());
                if (data == workshop_root && (_wcsicmp(ext.c_str(), L".vdf") == 0 || _wcsicmp(ext.c_str(), L".mod") == 0))
                    sources.emplace(volume_name(entry.path()), entry.path());
            }
        }
    }
    std::sort(assets.begin(), assets.end());
    TileFingerprint hash;
    hash.add(4); // Rebuild minimap tiles and live atlases baked with SUN_BLOCKER geometry.
    for (const auto& asset : assets) {
        const auto relative = asset.lexically_relative(root);
        hash.add_text<wchar_t>(relative.native());
        const auto size = fs::file_size(asset);
        hash.add_wide(size);
        // The original Workshop files are hashed separately, including mtime.
        // Only replace the mtime of a matching staged copy, never the source.
        if (!sources.empty() && *relative.begin() == L"Data") {
            if (const auto staged = staged_volume(sources, asset, size)) {
                hash.add_text<char>({staged->data(), staged->size()});
                continue;
            }
        }
        hash.add_wide(fs::last_write_time(asset).time_since_epoch().count());
    }
    return hash.value;
}

namespace {

fs::path slot_path(const fs::path& directory, std::uint64_t world, TileKey key) {
    TileFingerprint hash;
    hash.add_wide(world);
    hash.add(key.x);
    hash.add(key.z);
    auto mixed = hash.value;
    mixed ^= mixed >> 33;
    mixed *= 0xff51afd7ed558ccdull;
    mixed ^= mixed >> 33;
    return directory / (std::to_wstring(mixed % slot_count) + L".tile");
}

std::optional<CachedHudTile> read_tile(const fs::path& directory, std::uint64_t world, TileKey key, int side) {
    std::ifstream input(slot_path(directory, world, key), std::ios::binary);
    TileHeader header{};
    if (!input.read(reinterpret_cast<char*>(&header), sizeof(header)) || header.format_id != format ||
            header.world != world || header.x != key.x || header.z != key.z) return {};
    auto pixels = std::make_shared<std::vector<Rgb>>(side * side);
    if (!input.read(reinterpret_cast<char*>(pixels->data()), pixels->size() * sizeof(Rgb)) ||
            input.peek() != std::char_traits<char>::eof() || input.bad() ||
            map_tile_checksum(*pixels) != header.checksum) return {};
    minimap::normalize_cached_background(*pixels);
    return CachedHudTile{{key, std::move(pixels)}, header.geometry};
}

void write_tile(const fs::path& directory, std::uint64_t world, const CachedHudTile& cached) {
    const auto& tile = cached.tile;
    const TileHeader header{world, cached.geometry, format, tile.key.x, tile.key.z, map_tile_checksum(*tile.pixels)};
    const auto file = slot_path(directory, world, tile.key);
    // Each process writes its own staging file. The slot is replaced atomically.
    const auto temporary = file.parent_path() / (std::to_wstring(GetCurrentProcessId()) + L".tmp");
    const auto output = CreateFileW(temporary.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
        FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
    if (output == INVALID_HANDLE_VALUE) return;
    const auto write = [output](std::span<const std::byte> bytes) {
        DWORD written{};
        return WriteFile(output, bytes.data(), static_cast<DWORD>(bytes.size()), &written, nullptr) &&
            written == bytes.size();
    };
    const bool ready = write(std::as_bytes(std::span(&header, 1))) && write(std::as_bytes(std::span(*tile.pixels)));
    CloseHandle(output);
    if (!ready || !MoveFileExW(temporary.c_str(), file.c_str(), MOVEFILE_REPLACE_EXISTING))
        DeleteFileW(temporary.c_str());
}

class TileDiskCache {
    struct Read {
        std::uint64_t world, serial;
        std::vector<TileKey> keys;
        int side;
    };
    struct Write {
        std::uint64_t world;
        CachedHudTile tile;
    };

    std::mutex mutex_;
    std::condition_variable changed_;
    bool stopped_{};
    std::uint64_t serial_{};
    std::optional<Read> pending_;
    std::deque<Write> writes_;
    std::optional<DiskTileBatch> ready_;
    std::thread thread_;

    void run() noexcept {
        try {
            wchar_t path[32768];
            if (!system_path(path, ARRAYSIZE(path), L"BetterMapTileCache-v1")) return;
            const fs::path directory(path);
            migrate_cache_directory(directory, L"GothicMinimapTileCache-v1");
            fs::create_directory(directory);
            const auto flags = GetFileAttributesW(path);
            if (flags == INVALID_FILE_ATTRIBUTES || (flags & FILE_ATTRIBUTE_REPARSE_POINT)) return;
            const auto installation = map_installation_fingerprint(directory.parent_path(), true);
            const auto storage_key = [installation](std::uint64_t world) {
                TileFingerprint key{installation};
                key.add_wide(world);
                return key.value;
            };

            for (;;) {
                std::unique_lock lock(mutex_);
                changed_.wait(lock, [&] { return stopped_ || pending_ || !writes_.empty(); });
                if (stopped_) return;
                if (pending_) {
                    auto request = std::move(*pending_);
                    pending_.reset();
                    lock.unlock();
                    const auto start = Clock::now();
                    const auto world = storage_key(request.world);
                    DiskTileBatch batch;
                    for (const auto key : request.keys)
                        if (auto tile = read_tile(directory, world, key, request.side)) batch.tiles.push_back(std::move(*tile));
                    batch.read_ms = std::chrono::duration<double, std::milli>(Clock::now() - start).count();
                    lock.lock();
                    if (request.serial == serial_) ready_ = std::move(batch);
                } else {
                    auto write = std::move(writes_.front());
                    writes_.pop_front();
                    lock.unlock();
                    write_tile(directory, storage_key(write.world), write.tile);
                }
            }
        } catch (...) {
            {
                std::lock_guard lock(mutex_);
                stopped_ = true;
                writes_.clear();
            }
            log_line("union-hud: disk tile cache unavailable");
        }
    }

public:
    TileDiskCache() : thread_([this] { run(); }) {}
    ~TileDiskCache() {
        {
            std::lock_guard lock(mutex_);
            stopped_ = true;
        }
        changed_.notify_one();
        thread_.join();
    }

    void discard_reads() {
        std::lock_guard lock(mutex_);
        ++serial_;
        pending_.reset();
        ready_.reset();
    }

    void request(std::uint64_t world, std::vector<TileKey> keys, int side) {
        std::lock_guard lock(mutex_);
        if (stopped_) return;
        pending_.emplace(Read{world, ++serial_, std::move(keys), side});
        ready_.reset();
        changed_.notify_one();
    }

    std::optional<DiskTileBatch> take() {
        std::lock_guard lock(mutex_);
        return std::exchange(ready_, std::nullopt);
    }

    void save(std::uint64_t world, CachedHudTile tile) {
        std::lock_guard lock(mutex_);
        constexpr auto queue_limit = 64;
        if (stopped_ || writes_.size() == queue_limit) return;
        writes_.push_back({world, std::move(tile)});
        changed_.notify_one();
    }
};

TileDiskCache* disk_cache{};
}

void start_tile_disk_cache() noexcept {
    if (disk_cache) return;
    try { disk_cache = new TileDiskCache; }
    catch (...) { log_line("union-hud: could not start disk tile cache"); }
}

void discard_tile_disk_reads() noexcept {
    if (disk_cache) disk_cache->discard_reads();
}

void stop_tile_disk_cache() noexcept { delete std::exchange(disk_cache, nullptr); }

void request_disk_tiles(std::uint64_t world, std::vector<TileKey> keys, int side) {
    if (disk_cache && (side == minimap::Preview::size || side == minimap::Preview::detail_size))
        disk_cache->request(world, std::move(keys), side);
}

std::optional<DiskTileBatch> take_disk_tiles() noexcept {
    return disk_cache ? disk_cache->take() : std::nullopt;
}

void save_disk_tile(std::uint64_t world, CachedHudTile tile) {
    if (disk_cache) disk_cache->save(world, std::move(tile));
}
}
