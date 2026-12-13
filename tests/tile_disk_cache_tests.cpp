#include <Windows.h>

#include "core/log.hpp"
#include "engine/tile_disk_cache.hpp"
#include "engine/world_map_disk.hpp"

#include <chrono>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <thread>

namespace {
namespace fs = std::filesystem;
using namespace BETTERMAP_ENGINE_NAMESPACE;
using namespace std::chrono_literals;
fs::path system_directory;

struct TestInstallation {
    fs::path steamapps, root, source, staged;
    TestInstallation() {
        steamapps = fs::temp_directory_path() / (L"GothicMinimapCacheTest-" +
            std::to_wstring(GetCurrentProcessId()) + L"-" + std::to_wstring(GetTickCount64()));
        root = steamapps / L"common/Gothic";
        fs::create_directories(root / L"Data");
        system_directory = root / L"System";
        fs::create_directory(system_directory);
#ifdef BETTERMAP_G1
        source = steamapps / L"workshop/content/65540/123/Data/Union.vdf";
        std::ofstream(system_directory / L"GothicMod.exe") << "test executable";
#else
        source = steamapps / L"workshop/content/39510/123/Data/Union.vdf";
        std::ofstream(system_directory / L"Gothic2.exe") << "test executable";
#endif
        fs::create_directories(source.parent_path());
        std::ofstream(source, std::ios::binary) << std::string(256, '\0') << "PSVDSC_V2.00" << std::string(64, '\0');
        staged = root / L"Data/union.vdf";
        fs::copy_file(source, staged);
        std::fstream(staged, std::ios::in | std::ios::out | std::ios::binary).seekp(280).put('A');
        std::ofstream(root / L"Data" / L"worlds.mod") << "first asset version";
    }

    ~TestInstallation() {
        stop_atlas_disk();
        stop_tile_disk_cache();
        std::error_code error;
        fs::remove_all(steamapps, error);
    }

    std::vector<fs::path> slots() const {
        std::vector<fs::path> files;
        const auto cache = system_directory / L"BetterMapTileCache-v1";
        if (fs::exists(cache)) {
            for (const auto& entry : fs::directory_iterator(cache)) {
                if (entry.path().extension() == L".tile") files.push_back(entry.path());
            }
        }
        return files;
    }
};

void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

template<class Ready>
void wait_until(Ready ready, const char* message) {
    const auto deadline = std::chrono::steady_clock::now() + 5s;
    while (!ready()) {
        check(std::chrono::steady_clock::now() < deadline, message);
        std::this_thread::sleep_for(5ms);
    }
}

DiskTileBatch restore(std::uint64_t world, std::vector<minimap::TileKey> keys, int side = minimap::Preview::size) {
    std::optional<DiskTileBatch> result;
    request_disk_tiles(world, std::move(keys), side);
    wait_until([&] {
        result = take_disk_tiles();
        return result.has_value();
    }, "cache worker did not answer");
    return std::move(*result);
}

AtlasDiskResult await_atlas(AtlasDiskOperation operation) {
    std::optional<AtlasDiskResult> result;
    wait_until([&] {
        result = take_atlas_disk_result();
        return result.has_value();
    }, "atlas worker did not answer");
    check(result->operation == operation && result->ok, "atlas operation failed");
    return std::move(*result);
}
}

bool system_path(wchar_t* out, unsigned capacity, const wchar_t* name) noexcept {
    try { return wcscpy_s(out, capacity, (system_directory / name).c_str()) == 0; }
    catch (...) { return false; }
}

void log_line(const char* line) noexcept { std::fprintf(stderr, "%s\n", line); }

int main() try {
    TestInstallation installation;
    const auto assets = [] { return map_installation_fingerprint(system_directory, true); };
    const auto original_assets = assets();
    const auto source_time = fs::last_write_time(installation.source);
    fs::last_write_time(installation.source, source_time + 1h);
    check(assets() != original_assets, "Workshop source update did not invalidate cache");
    fs::last_write_time(installation.source, source_time);
    std::fstream(installation.staged, std::ios::in | std::ios::out | std::ios::binary).seekp(280).put('B');
    check(assets() != original_assets, "Workshop load priority change did not invalidate cache");
    std::fstream(installation.staged, std::ios::in | std::ios::out | std::ios::binary).seekp(280).put('A');
    check(assets() == original_assets, "restoring Workshop priority did not restore cache key");
    std::vector<std::uint32_t> face(npc_portrait_size * npc_portrait_size, 0xffaa1100u);
    const auto key = cache_portrait(face);
    check(key && read_cached_portrait(key) == face && cache_portrait(face) == key,
        "portrait did not survive a disk round trip or share its content key");
    const auto portrait_path = system_directory / L"BetterMapPortraits" / (std::to_wstring(key) + L".argb");
    std::fstream(portrait_path, std::ios::in | std::ios::out | std::ios::binary).put('x');
    check(read_cached_portrait(key).empty() && cache_portrait(face) == key && read_cached_portrait(key) == face,
        "corrupted portrait was accepted or not repaired");
    face[0] = 0;
    check(cache_portrait(face) != key, "different appearances shared a portrait");
    constexpr std::uint64_t world = 4567;
    constexpr std::uint64_t geometry = 9876;
    constexpr minimap::TileKey original{-4, 17};
    constexpr minimap::Rgb color{31, 99, 171};
    const auto pixels = std::make_shared<const std::vector<minimap::Rgb>>(
        minimap::Preview::size * minimap::Preview::size, color);

    start_tile_disk_cache();
    save_disk_tile(world, {{original, pixels}, geometry});
    wait_until([&] { return installation.slots().size() == 1; }, "first tile was not written");
    const auto file_path = installation.slots().front();

    stop_tile_disk_cache();
    fs::last_write_time(installation.staged, fs::last_write_time(installation.staged) + 1h);
    fs::rename(system_directory / L"BetterMapTileCache-v1", system_directory / L"GothicMinimapTileCache-v1");
    start_tile_disk_cache();
    const auto valid = restore(world, {original, {100, 100}});
    check(fs::exists(file_path), "legacy minimap cache was not migrated");
    check(valid.tiles.size() == 1 && valid.tiles.front().geometry == geometry &&
        valid.tiles.front().tile.key == original && *valid.tiles.front().tile.pixels == *pixels,
        "cached pixels or geometry stamp did not survive a worker restart, or a missing key was accepted");
    check(restore(world + 1, {original}).tiles.empty(), "tile from a different world was accepted");

    // Keep the length and header valid so this tests pixel validation specifically.
    {
        std::fstream file(file_path, std::ios::in | std::ios::out | std::ios::binary);
        file.seekp(-1, std::ios::end);
        file.put('\0');
        check(file.good(), "could not corrupt fixture");
    }
    check(restore(world, {original}).tiles.empty(), "corrupt tile was accepted");
    {
        std::fstream file(file_path, std::ios::in | std::ios::out | std::ios::binary);
        file.seekp(-1, std::ios::end);
        file.put(static_cast<char>(color.b));
        check(file.good(), "could not restore fixture");
    }
    check(restore(world, {original}).tiles.size() == 1, "fixture was not repaired");

    stop_tile_disk_cache();
    std::ofstream(installation.root / L"Data" / L"worlds.mod", std::ios::app) << " changed";
    start_tile_disk_cache();
    check(restore(world, {original}).tiles.empty(), "tile from outdated assets was accepted");
    constexpr int atlas_side = minimap::Preview::detail_size;
    const auto atlas_pixels = std::make_shared<const std::vector<minimap::Rgb>>(atlas_side * atlas_side, color);
    save_disk_tile(world, {{original, atlas_pixels}, geometry});
    wait_until([&] {
        for (const auto& file : installation.slots())
            if (fs::file_size(file) >= atlas_pixels->size() * sizeof(minimap::Rgb)) return true;
        return false;
    }, "512px atlas tile was not written");
    check(restore(world, {original}).tiles.empty(), "512px atlas tile was accepted as a 256px tile");
    const auto atlas = restore(world, {original}, atlas_side);
    check(atlas.tiles.size() == 1 && *atlas.tiles.front().tile.pixels == *atlas_pixels, "512px atlas tile did not round-trip");

    open_atlas_archive(world, geometry, 2);
    check(!await_atlas(AtlasDiskOperation::open).ready, "new atlas was already available");
    write_atlas_tile(1, atlas_pixels);
    await_atlas(AtlasDiskOperation::write);
    stop_atlas_disk();
    open_atlas_archive(world, geometry, 2);
    check(!await_atlas(AtlasDiskOperation::open).ready, "interrupted bake was published");
    write_atlas_tile(1, atlas_pixels);
    await_atlas(AtlasDiskOperation::write);
    write_atlas_tile(0, atlas_pixels);
    await_atlas(AtlasDiskOperation::write);
    publish_atlas_archive();
    await_atlas(AtlasDiskOperation::publish);
    stop_atlas_disk();
    fs::last_write_time(installation.staged, fs::last_write_time(installation.staged) + 1h);
    open_atlas_archive(world, geometry, 2);
    check(await_atlas(AtlasDiskOperation::open).ready, "completed bake was lost on restart");
    const auto browser_result = [] {
        std::optional<AtlasDiskResult> result;
        wait_until([&] {
            result = take_visited_result();
            return result.has_value();
        }, "world browser worker did not answer");
        return std::move(*result);
    };
    open_visited_atlas(world, geometry + 1, 2);
    check(!browser_result().ok, "visited map accepted the wrong geometry");
    open_visited_atlas(world, geometry, 2);
    check(browser_result().ready, "visited map failed to open");
    read_visited_tiles({0, 1});
    discard_visited_atlas();
    open_visited_atlas(world, geometry, 2);
    check(browser_result().ready, "stale tiles leaked across world switches");
    read_visited_tiles({0});
    read_atlas_tiles({1});
    const auto visited = browser_result();
    check(visited.ok && visited.tiles.size() == 1 && visited.tiles.front().first == 0 &&
        *visited.tiles.front().second == *atlas_pixels, "browser did not load independent tiles");
    discard_visited_atlas();
    const auto loaded = await_atlas(AtlasDiskOperation::read);
    check(loaded.tiles.size() == 1 && loaded.tiles.front().first == 1 && *loaded.tiles.front().second == *atlas_pixels,
        "visible atlas tile did not round-trip");
    const minimap::WorldMapTileId zoom_detail{-4, original};
    read_atlas_detail(zoom_detail);
    check(!await_atlas(AtlasDiskOperation::read_detail).detail, "missing detail tile should be a cache miss");
    write_atlas_detail(zoom_detail, atlas_pixels);
    check(await_atlas(AtlasDiskOperation::write_detail).detail_count == 1, "first HD write was not indexed");
    write_atlas_detail(zoom_detail, atlas_pixels);
    check(await_atlas(AtlasDiskOperation::write_detail).detail_count == 1, "rewriting a zoom tile inflated the count");
    stop_atlas_disk();
    fs::rename(system_directory / L"BetterMapAtlas", system_directory / L"GothicMinimapAtlas");
    open_atlas_archive(world, geometry, 2);
    const auto reopened = await_atlas(AtlasDiskOperation::open);
    check(reopened.ready && reopened.detail_count == 1, "HD index did not survive reopening the atlas");
    write_atlas_detail({-3, {12, 14}}, atlas_pixels);
    const auto mixed = await_atlas(AtlasDiskOperation::write_detail);
    check(mixed.detail_count == 2, "manual zoom levels did not share the disk budget");
    read_atlas_detail(zoom_detail);
    const auto detail = await_atlas(AtlasDiskOperation::read_detail).detail;
    check(detail && *detail == *atlas_pixels, "local detail did not survive a worker restart");
    open_visited_atlas(world, geometry, 2);
    check(browser_result().ready, "browser could not open world with saved detail");
    read_visited_details({{-3, original}, zoom_detail});
    const auto finer = browser_result();
    check(finer.ok && finer.details.size() == 2 && !finer.details[0].second &&
        finer.details[1].first == zoom_detail && finer.details[1].second &&
        *finer.details[1].second == *atlas_pixels, "a missing detail level blocked another visited zoom level");
    discard_visited_atlas();
    open_atlas_archive(world, geometry + 1, 2);
    check(!await_atlas(AtlasDiskOperation::open).ready, "atlas from a different world revision was accepted");
    read_atlas_detail(zoom_detail);
    check(!await_atlas(AtlasDiskOperation::read_detail).detail, "stale local detail was accepted for a different revision");
    stop_atlas_disk();
    fs::remove(system_directory / L"BetterMapAtlas" / (std::to_wstring(world) + L".atlas"));
    open_visited_atlas(world, geometry, 2);
    check(!browser_result().ready, "missing base archive should use the saved preview");
    read_visited_details({zoom_detail});
    const auto fallback = browser_result();
    check(fallback.details.size() == 1 && fallback.details.front().second &&
        *fallback.details.front().second == *atlas_pixels, "missing base atlas blocked cached detail over a preview");
    discard_visited_atlas();
    open_atlas_archive(world, geometry + 1, 1);
    await_atlas(AtlasDiskOperation::open);
    write_atlas_tile(0, atlas_pixels);
    await_atlas(AtlasDiskOperation::write);
    publish_atlas_archive();
    check(await_atlas(AtlasDiskOperation::publish).detail_count == 0, "stale geometry counted in new HD budget");
    read_atlas_detail(zoom_detail);
    check(!await_atlas(AtlasDiskOperation::read_detail).detail, "stale HD tile accepted after publication");
    return 0;
} catch (const std::exception& error) {
    std::fprintf(stderr, "%s\n", error.what());
    return 1;
}
