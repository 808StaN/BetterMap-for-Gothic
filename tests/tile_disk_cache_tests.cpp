#include <Windows.h>

#include "core/log.hpp"
#include "engine/tile_disk_cache.hpp"

#include <chrono>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <thread>

namespace {
namespace fs = std::filesystem;
using namespace Gothic_II_Addon;
using namespace std::chrono_literals;
fs::path system_directory;

struct TestInstallation {
    fs::path root;
    TestInstallation() {
        root = fs::temp_directory_path() / (L"GothicMinimapCacheTest-" +
            std::to_wstring(GetCurrentProcessId()) + L"-" + std::to_wstring(GetTickCount64()));
        fs::create_directory(root);
        fs::create_directory(root / L"Data");
        system_directory = root / L"System";
        fs::create_directory(system_directory);
        std::ofstream(system_directory / L"Gothic2.exe") << "test executable";
        std::ofstream(root / L"Data" / L"worlds.mod") << "first asset version";
    }

    ~TestInstallation() {
        stop_tile_disk_cache();
        std::error_code error;
        fs::remove_all(root, error);
    }

    std::vector<fs::path> slots() const {
        std::vector<fs::path> files;
        const auto cache = system_directory / L"GothicMinimapTileCache-v1";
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

DiskTileBatch restore(std::uint64_t world, std::optional<std::uint64_t> geometry,
        std::vector<minimap::TileKey> keys) {
    std::optional<DiskTileBatch> result;
    request_disk_tiles(world, geometry, std::move(keys));
    wait_until([&] {
        result = take_disk_tiles();
        return result.has_value();
    }, "cache worker did not answer");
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
    constexpr std::uint64_t world = 4567;
    constexpr std::uint64_t geometry = 9876;
    constexpr minimap::TileKey original{-4, 17};
    constexpr minimap::Rgb color{31, 99, 171};
    const auto pixels = std::make_shared<const std::vector<minimap::Rgb>>(
        minimap::Preview::size * minimap::Preview::size, color);

    start_tile_disk_cache();
    save_disk_tile(geometry, {original, pixels});
    wait_until([&] { return installation.slots().size() == 1; }, "first tile was not written");
    const auto file_path = installation.slots().front();

    stop_tile_disk_cache();
    start_tile_disk_cache();
    const auto without_hint = restore(world, std::nullopt, {original});
    check(!without_hint.geometry && without_hint.tiles.empty(), "missing hint was treated as verified");
    const auto valid = restore(world, geometry, {original, {100, 100}});
    check(valid.geometry == geometry && valid.tiles.size() == 1 && valid.tiles.front().key == original &&
        *valid.tiles.front().pixels == *pixels,
        "tiles did not survive a worker restart or a missing key was accepted");
    stop_tile_disk_cache();
    start_tile_disk_cache();
    const auto predicted = restore(world, std::nullopt, {original});
    check(predicted.geometry == geometry && predicted.tiles.size() == 1,
        "hint did not locate the previously saved tiles");
    check(restore(world + 1, std::nullopt, {original}).tiles.empty(), "hint from a different world was accepted");
    const auto outdated = restore(world, geometry + 1, {original});
    check(outdated.geometry == geometry + 1 && outdated.tiles.empty(), "geometry did not override the hint");
    check(restore(world, std::nullopt, {original}).geometry == geometry + 1, "stale hint was not replaced");

    // Keep the length and header valid so this tests pixel validation specifically.
    {
        std::fstream file(file_path, std::ios::in | std::ios::out | std::ios::binary);
        file.seekp(-1, std::ios::end);
        file.put('\0');
        check(file.good(), "could not corrupt fixture");
    }
    check(restore(world, geometry, {original}).tiles.empty(), "corrupt tile was accepted");
    {
        std::fstream file(file_path, std::ios::in | std::ios::out | std::ios::binary);
        file.seekp(-1, std::ios::end);
        file.put(static_cast<char>(color.b));
        check(file.good(), "could not restore fixture");
    }
    check(restore(world, std::nullopt, {original}).tiles.size() == 1, "fixture was not repaired");

    stop_tile_disk_cache();
    std::ofstream(installation.root / L"Data" / L"worlds.mod", std::ios::app) << " changed";
    start_tile_disk_cache();
    check(!restore(world, std::nullopt, {original}).geometry, "hint from outdated assets was accepted");
    check(restore(world, geometry, {original}).tiles.empty(), "tile from outdated assets was accepted");
    return 0;
} catch (const std::exception& error) {
    std::fprintf(stderr, "%s\n", error.what());
    return 1;
}
