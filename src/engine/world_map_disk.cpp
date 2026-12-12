#include <Windows.h>

#include "core/log.hpp"
#include "engine/world_map_disk.hpp"
#include "engine/cache_directory.hpp"

#include <condition_variable>
#include <cstdio>
#include <fstream>
#include <mutex>
#include <set>
#include <thread>

namespace BETTERMAP_ENGINE_NAMESPACE {
namespace {
namespace fs = std::filesystem;
constexpr auto tile_pixels = minimap::Preview::detail_size * minimap::Preview::detail_size;
constexpr auto tile_bytes = std::uint64_t(tile_pixels) * sizeof(minimap::Rgb);
constexpr auto record_size = tile_bytes + sizeof(std::uint32_t);
constexpr std::uint32_t archive_version = 0x31414d47; // GMA1
constexpr std::uint32_t detail_version = 0x31444d47; // GMD1
constexpr std::size_t prune_batch = 32;

struct Header {
    std::uint32_t version, slots;
    std::uint64_t world, assets, revision;
    bool operator==(const Header&) const = default;
};
static_assert(sizeof(Header) == 32);

struct Command {
    AtlasDiskOperation operation;
    std::uint64_t world{}, revision{};
    std::size_t slots{}, slot{};
    bool rebuild{};
    HudTilePixels pixels;
    std::vector<std::size_t> requested;
    minimap::WorldMapTileId detail{};
    bool read_only{};
    std::vector<minimap::WorldMapTileId> details;
};

struct DetailHeader {
    std::uint64_t assets, revision;
    std::uint32_t version, checksum;
    int level, x, z;
};

class Archive {
    std::ifstream input_;
    std::ofstream output_;
    fs::path path_, staging_;
    std::optional<std::uint64_t> assets_;
    std::vector<bool> written_;
    Header header_{};
    std::set<fs::path> current_details_;

    void close() {
        current_details_.clear();
        path_.clear();
        input_.close();
        input_.clear();
        output_.close();
        output_.clear();
        if (!staging_.empty()) DeleteFileW(staging_.c_str());
        staging_.clear();
    }

    bool open_existing(bool historical = false) {
        std::error_code error;
        if (fs::file_size(path_, error) != sizeof(Header) + header_.slots * record_size || error) return false;
        input_.open(path_, std::ios::binary);
        Header actual{};
        if (input_.read(reinterpret_cast<char*>(&actual), sizeof(actual))) {
            // Browsing can use an older rendering of this exact world geometry
            // even after an unrelated VDF changes. Live baking stays strict.
            if (historical) header_.assets = actual.assets;
            if (actual == header_) return true;
        }
        input_.close();
        input_.clear();
        return false;
    }

    AtlasDiskResult open(const Command& command) {
        close();
        wchar_t directory[32768];
        if (!system_path(directory, ARRAYSIZE(directory), L"BetterMapAtlas")) return {command.operation};
        const fs::path cache(directory);
        if (!command.read_only) migrate_cache_directory(cache, L"GothicMinimapAtlas");
        if (!command.read_only) fs::create_directory(cache);
        const auto flags = GetFileAttributesW(directory);
        if (flags == INVALID_FILE_ATTRIBUTES || (flags & FILE_ATTRIBUTE_REPARSE_POINT)) return {command.operation};
        if (!command.read_only && !assets_) assets_ = map_installation_fingerprint(cache.parent_path(), true);
        path_ = cache / (std::to_wstring(command.world) + L".atlas");
        header_ = {archive_version, std::uint32_t(command.slots), command.world, assets_.value_or(0), command.revision};
        if (!command.rebuild && open_existing(command.read_only)) {
            if (!command.read_only) index_details();
            return {command.operation, true, true};
        }
        if (command.read_only) return {command.operation};
        staging_ = path_;
        staging_ += L"-" + std::to_wstring(GetCurrentProcessId()) + L".tmp";
        output_.open(staging_, std::ios::binary | std::ios::trunc);
        written_.assign(command.slots, false);
        return {command.operation, bool(output_.write(reinterpret_cast<const char*>(&header_), sizeof(header_)))};
    }

    static std::streamoff offset(std::size_t slot) { return std::streamoff(sizeof(Header) + slot * record_size); }

    bool write(std::size_t slot, const HudTilePixels& pixels) {
        if (!output_ || slot >= written_.size() || !pixels || pixels->size() != tile_pixels) return false;
        const auto checksum = map_tile_checksum(*pixels);
        output_.seekp(offset(slot));
        output_.write(reinterpret_cast<const char*>(&checksum), sizeof(checksum));
        output_.write(reinterpret_cast<const char*>(pixels->data()), tile_bytes);
        if (!output_) return false;
        written_[slot] = true;
        return true;
    }

    HudTilePixels read(std::size_t slot) {
        if (!input_.is_open() || slot >= header_.slots) return {};
        auto pixels = std::make_shared<std::vector<minimap::Rgb>>(tile_pixels);
        std::uint32_t checksum{};
        input_.seekg(offset(slot));
        if (!input_.read(reinterpret_cast<char*>(&checksum), sizeof(checksum)) ||
                !input_.read(reinterpret_cast<char*>(pixels->data()), tile_bytes) ||
                checksum != map_tile_checksum(*pixels)) return {};
        minimap::normalize_cached_background(*pixels);
        return pixels;
    }

    static fs::path detail_name(minimap::WorldMapTileId id) {
        return std::to_wstring(id.level) + L"_" + std::to_wstring(id.key.x) + L"_" +
            std::to_wstring(id.key.z) + L".tile";
    }

    fs::path detail_path(minimap::WorldMapTileId id, bool create) const {
        if (path_.empty()) return {};
        auto directory = path_;
        directory.replace_extension(L".detail");
        if (create) fs::create_directory(directory);
        const auto flags = GetFileAttributesW(directory.c_str());
        if (flags == INVALID_FILE_ATTRIBUTES || (flags & FILE_ATTRIBUTE_REPARSE_POINT)) return {};
        return directory / detail_name(id);
    }

    bool matches(const DetailHeader& header, minimap::WorldMapTileId id, bool historical) const {
        return header.version == detail_version && (historical || header.assets == header_.assets) &&
            header.revision == header_.revision && header.level == id.level && header.x == id.key.x && header.z == id.key.z;
    }

    // Run on the archive worker. Never prune another world's historical view,
    // unrecognized files or reparse points. Full pixel checksums stay on read.
    void index_details() {
        const auto sample = detail_path({}, false);
        if (sample.empty()) return;
        std::error_code ec;
        unsigned removed = 0;
        for (fs::directory_iterator it(sample.parent_path(), ec), end; !ec && it != end; it.increment(ec)) {
            const auto& file = it->path();
            if (file.extension() != L".tile") continue;
            const auto flags = GetFileAttributesW(file.c_str());
            if (flags == INVALID_FILE_ATTRIBUTES || flags & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)) continue;
            DetailHeader header{};
            std::ifstream input(file, std::ios::binary);
            if (!input.read(reinterpret_cast<char*>(&header), sizeof(header)) || header.version != detail_version) continue;
            const minimap::WorldMapTileId id{header.level, {header.x, header.z}};
            if (file.filename() != detail_name(id)) continue;
            input.close();
            std::error_code error;
            const auto bytes = it->file_size(error);
            if (error) continue;
            if (matches(header, id, false) && bytes == sizeof(header) + tile_bytes)
                current_details_.insert(file);
            else if (DeleteFileW(file.c_str())) ++removed;
        }
        char message[144];
        std::snprintf(message, sizeof(message), "world-map: HD index current=%zu staleRemoved=%u scanError=%d",
            current_details_.size(), removed, ec.value());
        log_line(message);
    }

    HudTilePixels read_detail(minimap::WorldMapTileId id, bool historical = false) const {
        const auto file = detail_path(id, false);
        if (file.empty()) return {};
        std::ifstream input(file, std::ios::binary);
        DetailHeader header{};
        if (!input.read(reinterpret_cast<char*>(&header), sizeof(header)) || !matches(header, id, historical)) return {};
        auto pixels = std::make_shared<std::vector<minimap::Rgb>>(tile_pixels);
        if (!input.read(reinterpret_cast<char*>(pixels->data()), tile_bytes) ||
                header.checksum != map_tile_checksum(*pixels)) return {};
        minimap::normalize_cached_background(*pixels);
        if (historical) return pixels;
        input.close();
        std::error_code error;
        fs::last_write_time(file, fs::file_time_type::clock::now(), error);
        return pixels;
    }

    void prune_details(const fs::path& current) {
        if (current_details_.size() <= detail_slots) return;
        std::vector<std::pair<fs::file_time_type, fs::path>> older;
        for (const auto& file : current_details_) {
            std::error_code error;
            if (file != current) {
                const auto time = fs::last_write_time(file, error);
                if (!error) older.emplace_back(time, file);
            }
        }
        const auto remove = (std::min)(older.size(), current_details_.size() - detail_slots + prune_batch - 1);
        std::partial_sort(older.begin(), older.begin() + remove, older.end());
        for (std::size_t i = 0; i < remove; ++i)
            if (DeleteFileW(older[i].second.c_str())) {
                current_details_.erase(older[i].second);
            }
    }

    bool write_detail(minimap::WorldMapTileId id, const HudTilePixels& pixels) {
        if (!pixels || pixels->size() != tile_pixels) return false;
        const auto file = detail_path(id, true);
        if (file.empty()) return false;
        const DetailHeader header{header_.assets, header_.revision, detail_version, map_tile_checksum(*pixels),
            id.level, id.key.x, id.key.z};
        const auto temporary = file.parent_path() / (std::to_wstring(GetCurrentProcessId()) + L".tmp");
        const auto output = CreateFileW(temporary.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
            FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
        if (output == INVALID_HANDLE_VALUE) return false;
        const auto put = [output](const void* bytes, DWORD size) {
            DWORD written{};
            return WriteFile(output, bytes, size, &written, nullptr) && written == size;
        };
        const bool ok = put(&header, sizeof(header)) && put(pixels->data(), DWORD(tile_bytes));
        CloseHandle(output);
        if (ok && MoveFileExW(temporary.c_str(), file.c_str(), MOVEFILE_REPLACE_EXISTING)) {
            current_details_.insert(file);
            prune_details(file);
            return true;
        }
        DeleteFileW(temporary.c_str());
        return false;
    }

public:
    ~Archive() { close(); }
    std::size_t detail_count() const noexcept { return current_details_.size(); }

    AtlasDiskResult execute(const Command& command) {
        switch (command.operation) {
        case AtlasDiskOperation::open:
            return open(command);
        case AtlasDiskOperation::write:
            return {command.operation, write(command.slot, command.pixels)};
        case AtlasDiskOperation::read: {
            AtlasDiskResult result{command.operation, true};
            for (const auto slot : command.requested) {
                auto pixels = read(slot);
                if (!pixels) return {command.operation};
                result.tiles.emplace_back(slot, std::move(pixels));
            }
            return result;
        }
        case AtlasDiskOperation::publish:
            if (!output_.is_open() || std::find(written_.begin(), written_.end(), false) != written_.end()) return {command.operation};
            output_.close();
            if (!output_ || !MoveFileExW(staging_.c_str(), path_.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
                return {command.operation};
            staging_.clear();
            // Until publication, an interrupted rebuild must leave historical
            // details available to saves that only have a world preview.
            if (!open_existing()) return {command.operation};
            index_details();
            return {command.operation, true, true};
        case AtlasDiskOperation::read_detail: {
            AtlasDiskResult result{command.operation, true};
            if (command.read_only) {
                for (auto id : command.details) result.details.emplace_back(id, read_detail(id, true));
            } else result.detail = read_detail(command.detail);
            return result;
        }
        case AtlasDiskOperation::write_detail:
            return {command.operation, write_detail(command.detail, command.pixels)};
        case AtlasDiskOperation::discard:
            close();
            return {command.operation, true};
        }
        return {command.operation};
    }
};

class AtlasDisk {
    std::mutex mutex_;
    std::condition_variable changed_;
    bool stopped_{};
    std::uint64_t generation_{};
    std::optional<Command> pending_;
    std::optional<AtlasDiskResult> result_;
    std::thread thread_;

    void run() {
        Archive archive;
        for (;;) {
            std::unique_lock lock(mutex_);
            changed_.wait(lock, [&] { return stopped_ || pending_; });
            if (stopped_) return;
            auto command = std::move(*pending_);
            pending_.reset();
            const auto generation = generation_;
            lock.unlock();
            AtlasDiskResult result{command.operation};
            try { result = archive.execute(command); }
            catch (const std::exception& error) {
                log_line("world-map: atlas I/O failed");
                log_line(error.what());
            }
            catch (...) { log_line("world-map: atlas I/O failed"); }
            result.detail_count = archive.detail_count();
            lock.lock();
            if (generation == generation_ && command.operation != AtlasDiskOperation::discard) result_ = std::move(result);
        }
    }

public:
    AtlasDisk() : thread_([this] { run(); }) {}
    ~AtlasDisk() {
        {
            std::lock_guard lock(mutex_);
            stopped_ = true;
        }
        changed_.notify_one();
        thread_.join();
    }

    void submit(Command command) {
        std::lock_guard lock(mutex_);
        pending_ = std::move(command);
        changed_.notify_one();
    }

    std::optional<AtlasDiskResult> take() {
        std::lock_guard lock(mutex_);
        return std::exchange(result_, std::nullopt);
    }

    void discard() {
        std::lock_guard lock(mutex_);
        ++generation_;
        pending_ = Command{AtlasDiskOperation::discard};
        result_.reset();
        changed_.notify_one();
    }
};

AtlasDisk* disk{};
AtlasDisk* browser{};

constexpr auto portrait_count = npc_portrait_size * npc_portrait_size;
constexpr auto portrait_bytes = portrait_count * sizeof(std::uint32_t);

std::uint64_t portrait_hash(std::span<const std::uint32_t> pixels) {
    TileFingerprint hash;
    for (auto pixel : pixels) hash.add(pixel);
    return hash.value;
}

fs::path portrait_path(std::uint64_t key, bool create) {
    wchar_t directory[32768];
    if (!system_path(directory, ARRAYSIZE(directory), L"BetterMapPortraits")) return {};
    if (create) fs::create_directory(directory);
    const auto flags = GetFileAttributesW(directory);
    if (flags == INVALID_FILE_ATTRIBUTES || (flags & FILE_ATTRIBUTE_REPARSE_POINT)) return {};
    return fs::path(directory) / (std::to_wstring(key) + L".argb");
}
}

std::vector<std::uint32_t> read_cached_portrait(std::uint64_t key) noexcept try {
    if (!key) return {};
    std::ifstream input(portrait_path(key, false), std::ios::binary | std::ios::ate);
    if (!input || input.tellg() != portrait_bytes) return {};
    input.seekg(0);
    std::vector<std::uint32_t> pixels(portrait_count);
    if (!input.read(reinterpret_cast<char*>(pixels.data()), portrait_bytes) || portrait_hash(pixels) != key)
        return {};
    return pixels;
} catch (...) { return {}; }

std::uint64_t cache_portrait(std::span<const std::uint32_t> pixels) noexcept try {
    if (pixels.size() != portrait_count) return 0;
    const auto key = portrait_hash(pixels);
    const auto file = portrait_path(key, true);
    if (file.empty()) return 0;
    if (fs::exists(file) && !read_cached_portrait(key).empty()) return key;
    const auto temporary = file.parent_path() / (std::to_wstring(GetCurrentProcessId()) + L".tmp");
    const auto out = CreateFileW(temporary.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
        FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
    if (out == INVALID_HANDLE_VALUE) return 0;
    DWORD written{};
    const bool ok = WriteFile(out, pixels.data(), portrait_bytes, &written, nullptr) && written == portrait_bytes;
    CloseHandle(out);
    if (ok && MoveFileExW(temporary.c_str(), file.c_str(), MOVEFILE_REPLACE_EXISTING)) return key;
    DeleteFileW(temporary.c_str());
    return 0;
} catch (...) { return 0; }

void open_atlas_archive(std::uint64_t world, std::uint64_t revision, std::size_t slots, bool rebuild) {
    if (!disk) disk = new AtlasDisk;
    disk->submit({AtlasDiskOperation::open, world, revision, slots, 0, rebuild});
}

void write_atlas_tile(std::size_t slot, HudTilePixels pixels) {
    Command command{AtlasDiskOperation::write};
    command.slot = slot;
    command.pixels = std::move(pixels);
    disk->submit(std::move(command));
}

void read_atlas_tiles(std::vector<std::size_t> slots) {
    Command command{AtlasDiskOperation::read};
    command.requested = std::move(slots);
    disk->submit(std::move(command));
}

void publish_atlas_archive() { disk->submit({AtlasDiskOperation::publish}); }
void read_atlas_detail(minimap::WorldMapTileId id) {
    Command command{AtlasDiskOperation::read_detail};
    command.detail = id;
    disk->submit(std::move(command));
}

void write_atlas_detail(minimap::WorldMapTileId id, HudTilePixels pixels) {
    Command command{AtlasDiskOperation::write_detail};
    command.detail = id;
    command.pixels = std::move(pixels);
    disk->submit(std::move(command));
}
std::optional<AtlasDiskResult> take_atlas_disk_result() { return disk ? disk->take() : std::nullopt; }
void discard_atlas_disk_work() noexcept { if (disk) disk->discard(); }
void open_visited_atlas(std::uint64_t world, std::uint64_t revision, std::size_t slots) {
    if (!browser) browser = new AtlasDisk;
    browser->discard();
    Command command{AtlasDiskOperation::open, world, revision, slots};
    command.read_only = true;
    browser->submit(std::move(command));
}
void read_visited_tiles(std::vector<std::size_t> slots) {
    Command command{AtlasDiskOperation::read};
    command.requested = std::move(slots);
    browser->submit(std::move(command));
}
void read_visited_details(std::vector<minimap::WorldMapTileId> ids) {
    Command command{AtlasDiskOperation::read_detail};
    command.read_only = true;
    command.details = std::move(ids);
    browser->submit(std::move(command));
}
std::optional<AtlasDiskResult> take_visited_result() { return browser ? browser->take() : std::nullopt; }
void discard_visited_atlas() noexcept { if (browser) browser->discard(); }
void stop_atlas_disk() noexcept {
    delete std::exchange(browser, nullptr);
    delete std::exchange(disk, nullptr);
}
}
