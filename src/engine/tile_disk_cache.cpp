#include <Windows.h>

#include "engine/tile_disk_cache.hpp"
#include "core/log.hpp"

#include <condition_variable>
#include <deque>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <optional>
#include <thread>

namespace Gothic_II_Addon {
namespace {
namespace fs = std::filesystem;
using minimap::Rgb;
using minimap::TileKey;

// Fixed slots bound the cache without directory scans or cleanup on the game thread.
constexpr unsigned slot_count = 1024;
constexpr std::size_t pixel_count = minimap::Preview::size * minimap::Preview::size;
constexpr std::size_t pixel_bytes = pixel_count * sizeof(Rgb);
static_assert(sizeof(Rgb) == 3);
constexpr std::uint32_t format = 0x314d4d47; // GMM1; bump with rasterizer or file format changes.

struct TileHeader {
    std::uint64_t world;
    std::uint32_t format_id;
    int x, z;
    std::uint32_t checksum;
};
static_assert(sizeof(TileHeader) == 24);

std::uint32_t pixel_checksum(const std::vector<Rgb>& pixels) noexcept {
    std::uint32_t hash = 2166136261u;
    for (const auto& pixel : pixels) {
        hash = (hash ^ (pixel.r | std::uint32_t(pixel.g) << 8 | std::uint32_t(pixel.b) << 16)) * 16777619u;
    }
    return hash;
}

void add_word(TileFingerprint& hash, std::uint64_t value) {
    hash.add(static_cast<std::uint32_t>(value));
    hash.add(static_cast<std::uint32_t>(value >> 32));
}

std::uint64_t installation_fingerprint(const fs::path& system) {
    const auto root = system.parent_path();
    std::vector<fs::path> assets{system / L"Gothic2.exe"};
    for (const auto* folder : {L"Data", L"_work/Data"}) {
        const auto data = root / folder;
        if (!fs::exists(data)) continue;
        for (const auto& entry : fs::recursive_directory_iterator(data)) {
            const auto ext = entry.path().extension();
            if ((_wcsicmp(ext.c_str(), L".vdf") == 0 || _wcsicmp(ext.c_str(), L".mod") == 0 ||
                    _wcsicmp(ext.c_str(), L".zen") == 0 || _wcsicmp(ext.c_str(), L".tex") == 0) &&
                    entry.is_regular_file() &&
                    _wcsicmp(entry.path().filename().c_str(), L"GothicMinimap-UnionHud.vdf") != 0)
                assets.push_back(entry.path());
        }
    }
    std::sort(assets.begin(), assets.end());
    TileFingerprint hash;
    for (const auto& asset : assets) {
        hash.add_text<wchar_t>(asset.lexically_relative(root).native());
        add_word(hash, fs::file_size(asset));
        add_word(hash, fs::last_write_time(asset).time_since_epoch().count());
    }
    return hash.value;
}

fs::path slot_path(const fs::path& directory, std::uint64_t world, TileKey key) {
    TileFingerprint hash;
    add_word(hash, world);
    hash.add(key.x);
    hash.add(key.z);
    auto mixed = hash.value;
    mixed ^= mixed >> 33;
    mixed *= 0xff51afd7ed558ccdull;
    mixed ^= mixed >> 33;
    return directory / (std::to_wstring(mixed % slot_count) + L".tile");
}

HudTilePixels read_tile(const fs::path& directory, std::uint64_t world, TileKey key) {
    std::ifstream input(slot_path(directory, world, key), std::ios::binary);
    TileHeader header{};
    if (!input.read(reinterpret_cast<char*>(&header), sizeof(header)) || header.format_id != format ||
            header.world != world || header.x != key.x || header.z != key.z) return {};
    auto pixels = std::make_shared<std::vector<Rgb>>(pixel_count);
    if (!input.read(reinterpret_cast<char*>(pixels->data()), pixel_bytes) ||
            input.peek() != std::char_traits<char>::eof() || input.bad() ||
            pixel_checksum(*pixels) != header.checksum) return {};
    return pixels;
}

void write_tile(const fs::path& directory, std::uint64_t world, const HudTile& tile) {
    const auto file = slot_path(directory, world, tile.key);
    // Each process writes its own staging file. The slot is replaced atomically.
    const auto temporary = directory / (std::to_wstring(GetCurrentProcessId()) + L".tmp");
    const auto output = CreateFileW(temporary.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
        FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
    if (output == INVALID_HANDLE_VALUE) return;
    const TileHeader header{world, format, tile.key.x, tile.key.z, pixel_checksum(*tile.pixels)};
    DWORD written{};
    const bool ready = WriteFile(output, &header, sizeof(header), &written, nullptr) && written == sizeof(header) &&
        WriteFile(output, tile.pixels->data(), pixel_bytes, &written, nullptr) && written == pixel_bytes;
    CloseHandle(output);
    if (!ready || !MoveFileExW(temporary.c_str(), file.c_str(), MOVEFILE_REPLACE_EXISTING))
        DeleteFileW(temporary.c_str());
}

class TileDiskCache {
    struct Read {
        std::uint64_t world, serial;
        std::vector<TileKey> keys;
    };
    struct Write {
        std::uint64_t world;
        HudTile tile;
    };

    std::mutex mutex_;
    std::condition_variable changed_;
    bool stopped_{};
    std::uint64_t serial_{};
    std::optional<Read> pending_;
    std::deque<Write> writes_;
    std::optional<std::vector<HudTile>> ready_;
    std::thread thread_;

    void run() noexcept {
        try {
            wchar_t path[32768];
            if (!system_path(path, ARRAYSIZE(path), L"GothicMinimapTileCache-v1")) return;
            const fs::path directory(path);
            fs::create_directory(directory);
            const auto flags = GetFileAttributesW(path);
            if (flags == INVALID_FILE_ATTRIBUTES || (flags & FILE_ATTRIBUTE_REPARSE_POINT)) return;
            const auto installation = installation_fingerprint(directory.parent_path());
            const auto storage_key = [installation](std::uint64_t world) {
                TileFingerprint key{installation};
                add_word(key, world);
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
                    std::vector<HudTile> loaded;
                    const auto world = storage_key(request.world);
                    for (const auto key : request.keys) {
                        if (auto pixels = read_tile(directory, world, key)) loaded.push_back({key, std::move(pixels)});
                    }
                    lock.lock();
                    if (request.serial == serial_) ready_ = std::move(loaded);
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

    void request(std::uint64_t world, std::vector<TileKey> keys) {
        std::lock_guard lock(mutex_);
        if (stopped_) return;
        pending_.emplace(Read{world, ++serial_, std::move(keys)});
        changed_.notify_one();
    }

    std::optional<std::vector<HudTile>> take() {
        std::lock_guard lock(mutex_);
        return std::exchange(ready_, std::nullopt);
    }

    void save(std::uint64_t world, HudTile tile) {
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

void request_disk_tiles(std::uint64_t world, std::vector<TileKey> keys) {
    if (disk_cache) disk_cache->request(world, std::move(keys));
}

std::optional<std::vector<HudTile>> take_disk_tiles() noexcept {
    return disk_cache ? disk_cache->take() : std::nullopt;
}

void save_disk_tile(std::uint64_t world, HudTile tile) {
    if (disk_cache) disk_cache->save(world, std::move(tile));
}
}
