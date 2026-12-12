#include <Windows.h>
#include <detours.h>
#include <ZenGin/zGothicAPI.h>

#include "core/log.hpp"
#include "engine/exploration.hpp"
#include "engine/world_map_pins.hpp"
#include "engine/visited_worlds.hpp"
#include "engine/world_map_portrait.hpp"
#include "engine/tile_disk_cache.hpp"

#include <filesystem>
#include <fstream>
#include <utility>

namespace BETTERMAP_ENGINE_NAMESPACE {
namespace {
namespace fs = std::filesystem;
using Save = void (__thiscall*)(oCSavegameManager*, int, oCSavegameInfo*);
using CopyToCurrent = void (__thiscall*)(oCSavegameManager*, int);
Save original_save{};
CopyToCurrent original_copy_to_current{};
bool installed{}, enabled{true}, animations{true}, save_load_pending{};
int radius_meters = minimap::exploration_default_meters;
minimap::ExplorationProgress progress, pending_progress;
std::optional<std::uint64_t> current_world;
std::optional<std::uint64_t> browsed_world;
std::optional<minimap::Vec3> last_sample;
std::uint64_t revision{}, bands_revision{};
std::vector<minimap::ExplorationBand> bands;
std::deque<ExplorationFade> fades;

const minimap::ExplorationTiles* current_tiles() noexcept {
    if (!current_world) return nullptr;
    const auto found = progress.find(browsed_world.value_or(*current_world));
    return found == progress.end() ? nullptr : &found->second;
}

fs::path slot_directory(oCSavegameManager& manager, int slot) {
    if (slot < 0 || !zoptions) return {};
    const auto slot_name = manager.GetSlotDirName(slot);
    const auto* name = slot_name.ToChar();
    if (!name || !*name) return {};
    fs::path directory(name);
    if (directory.filename().empty()) directory = directory.parent_path();
    if (directory.empty() || directory.has_parent_path() || directory == L"." || directory == L"..") return {};

    // The configured string can be "\SAVES\" relative to the game root.
    // The directory object is what ZenGin actually uses when it switches paths.
    if (auto* engine_directory = zoptions->GetDir(DIR_SAVEGAMES)) {
        const auto engine_path = engine_directory->GetDirectoryPath();
        if (const auto* path = engine_path.ToChar(); path && *path) {
            const fs::path root(path);
            if (root.is_absolute()) return root / directory;
        }
    }
    const auto* configured = zoptions->GetDirString(DIR_SAVEGAMES).ToChar();
    if (!configured || !*configured) return {};
    const fs::path root(configured);
    if (root.is_absolute()) return root / directory;
    wchar_t exe[32768];
    if (!system_path(exe, ARRAYSIZE(exe), L"Gothic2.exe")) return {};
    return fs::path(exe).parent_path().parent_path() / root.relative_path() / directory;
}

struct SaveStamp {
    std::uint64_t write_time, size;
    bool operator==(const SaveStamp&) const = default;
};

std::optional<SaveStamp> save_stamp(const fs::path& file) {
    WIN32_FILE_ATTRIBUTE_DATA data{};
    if (!GetFileAttributesExW(file.c_str(), GetFileExInfoStandard, &data) ||
            (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) return {};
    return SaveStamp{(std::uint64_t(data.ftLastWriteTime.dwHighDateTime) << 32) | data.ftLastWriteTime.dwLowDateTime,
        (std::uint64_t(data.nFileSizeHigh) << 32) | data.nFileSizeLow};
}

std::optional<std::uint64_t> save_fingerprint(const fs::path& directory) {
    TileFingerprint hash;
    std::array<char, 32 * 1024> buffer;
    for (const auto* filename : {L"SAVEHDR.SAV", L"SAVEDAT.SAV"}) {
        std::ifstream input(directory / filename, std::ios::binary);
        if (!input) return {};
        std::uint64_t size{};
        while (input) {
            input.read(buffer.data(), buffer.size());
            size += input.gcount();
            for (std::streamsize i = 0; i < input.gcount(); ++i)
                hash.add(static_cast<unsigned char>(buffer[static_cast<std::size_t>(i)]));
        }
        if (!input.eof() || input.bad() || !size) return {};
        hash.add_wide(size);
    }
    return hash.value;
}

constexpr auto exploration_filename = L"BetterMap.exploration";

bool write_progress(const fs::path& directory, std::uint64_t fingerprint) {
    const auto path = directory / exploration_filename;
    if (progress.empty() && !fs::exists(path)) return true;
    const auto temporary = directory / (L"BetterMap.exploration." + std::to_wstring(GetCurrentProcessId()) + L".tmp");
    std::ofstream output(temporary, std::ios::binary | std::ios::trunc);
    const bool ready = minimap::write_exploration(output, fingerprint, progress);
    output.close();
    if (ready && output && MoveFileExW(temporary.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        log_line("exploration: saved discoveries");
        return true;
    }
    DeleteFileW(temporary.c_str());
    return false;
}

constexpr wchar_t pins_filename[] = L"BetterMap.pins";

constexpr wchar_t worlds_filename[] = L"BetterMap.worlds";

bool write_sidecar(const fs::path& directory, const wchar_t* filename, auto write) {
    const auto path = directory / filename;
    const auto temporary = directory / (std::wstring(filename) + L"." +
        std::to_wstring(GetCurrentProcessId()) + L".tmp");
    std::ofstream output(temporary, std::ios::binary | std::ios::trunc);
    const bool ready = write(output);
    output.close();
    if (ready && output && MoveFileExW(temporary.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
        return true;
    DeleteFileW(temporary.c_str());
    return false;
}

void __fastcall on_save(oCSavegameManager* manager, void*, int slot, oCSavegameInfo* info) {
    fs::path directory, metadata;
    std::optional<SaveStamp> before;
    try {
        if (ogame && manager == ogame->savegameManager) {
            directory = slot_directory(*manager, slot);
            if (!directory.empty()) {
                metadata = directory / L"SAVEINFO.SAV";
                before = save_stamp(metadata);
            }
        }
    } catch (...) {
        directory.clear();
        log_line("exploration: could not resolve the save directory");
    }
    original_save(manager, slot, info);
    if (directory.empty()) return;
    try {
        // The manager publishes slot metadata after the game archives. Hook
        // this step because Union and other plugins wrap WriteSavegame.
        const auto after = save_stamp(metadata);
        if (after && after != before) {
            const auto stamp = save_fingerprint(directory);
            if (!stamp) return;
            if (!write_sidecar(directory, pins_filename, [&](auto& out) { return map_pins::write(out, *stamp); }))
                log_line("world-map: could not save custom pins");
            if (!write_progress(directory, *stamp)) log_line("exploration: could not save discoveries");
            if (current_world && visits::current.contains(*current_world))
                visits::snapshot(visits::current.at(*current_world), map_npcs(), map_npc_portrait_key);
            if (!write_sidecar(directory, worlds_filename, [&](auto& out) {
                    return visits::write(out, *stamp, visits::current);
                })) log_line("world-map: could not save visited worlds");
        }
    } catch (...) {
        log_line("exploration: could not save discoveries");
    }
}

void __fastcall on_copy_to_current(oCSavegameManager* manager, void*, int slot) {
    original_copy_to_current(manager, slot);
    if (!ogame || manager != ogame->savegameManager || slot < 0) return;
    save_load_pending = true;
    pending_progress.clear();
    visits::pending.clear();
    map_pins::pending.clear();
    try {
        const auto directory = slot_directory(*manager, slot);
        if (directory.empty()) return;
        const auto fingerprint = save_fingerprint(directory);
        std::ifstream worlds(directory / worlds_filename, std::ios::binary | std::ios::ate);
        if (worlds && fingerprint) {
            const auto size = worlds.tellg();
            worlds.seekg(0);
            if (size < 0 || size > 64 * 1024 * 1024 || !visits::read(worlds, *fingerprint, visits::pending))
                log_line("world-map: ignored invalid or out-of-date visited worlds");
        }
        visits::import_save_worlds(directory);
        std::ifstream pins(directory / pins_filename, std::ios::binary | std::ios::ate);
        if (pins && fingerprint) {
            const auto size = pins.tellg();
            pins.seekg(0);
            if (size < 0 || size > 1'048'576 || !map_pins::read(pins, *fingerprint))
                log_line("world-map: ignored invalid or out-of-date custom pins");
        }
        std::ifstream input(directory / exploration_filename, std::ios::binary);
        if (!input) return;
        if (fingerprint && minimap::read_exploration(input, *fingerprint, pending_progress))
            log_line("exploration: loaded discoveries");
        else
            log_line("exploration: ignored invalid or out-of-date discoveries");
    } catch (...) {
        log_line("exploration: could not load discoveries");
    }
}

bool configure_hooks(bool install) noexcept {
    if (DetourTransactionBegin() != NO_ERROR) return false;
    auto status = DetourUpdateThread(GetCurrentThread());
    const auto set_hook = [&](auto& original, auto replacement) {
        if (status != NO_ERROR) return;
        auto* target = reinterpret_cast<void**>(&original);
        auto* hook = reinterpret_cast<void*>(replacement);
        status = install ? DetourAttach(target, hook) : DetourDetach(target, hook);
    };
    set_hook(original_save, &on_save);
    set_hook(original_copy_to_current, &on_copy_to_current);
    if (status == NO_ERROR) return DetourTransactionCommit() == NO_ERROR;
    DetourTransactionAbort();
    return false;
}
}

void install_exploration_hooks() noexcept {
    if (installed) return;
    original_save = reinterpret_cast<Save>(SIGNATURE_OF(&oCSavegameManager::SetAndWriteSavegame));
    original_copy_to_current = reinterpret_cast<CopyToCurrent>(SIGNATURE_OF(&oCSavegameManager::CopyToCurrent));
    installed = configure_hooks(true);
    log_line(installed ? "exploration: save hooks installed" : "exploration: could not install save hooks");
}

void remove_exploration_hooks() noexcept {
    if (installed && configure_hooks(false)) installed = false;
    reset_exploration();
}

void reset_exploration() noexcept {
    save_load_pending = false;
    progress.clear();
    visits::current.clear();
    visits::pending.clear();
    browsed_world.reset();
    pending_progress.clear();
    map_pins::current.clear();
    map_pins::pending.clear();
    current_world.reset();
    last_sample.reset();
    bands.clear();
    fades.clear();
    ++revision;
}

void begin_exploration_save_load() noexcept { save_load_pending = true; }

void set_exploration_enabled(bool value) noexcept {
    if (enabled == value) return;
    enabled = value;
    fades.clear();
    ++revision;
}

void set_exploration_radius(int meters) noexcept {
    if (radius_meters == meters) return;
    radius_meters = meters;
    last_sample.reset();
}

void set_exploration_animations(bool value) noexcept {
    animations = value;
    if (!animations) fades.clear();
}

int read_exploration_radius() {
    return minimap::exploration_radius_meters(zoptions->ReadInt(zSTRING("BetterMap"),
        "ExplorationRadiusMeters", minimap::exploration_default_meters));
}

bool exploration_enabled() noexcept { return enabled; }

void browse_exploration(std::optional<std::uint64_t> world) noexcept {
    if (browsed_world == world) return;
    browsed_world = world;
    fades.clear();
    ++revision;
}

void update_exploration(std::uint64_t world, minimap::Vec3 position, bool playing) noexcept {
    if (save_load_pending) {
        progress = std::exchange(pending_progress, {});
        visits::current = std::exchange(visits::pending, {});
        browsed_world.reset();
        map_pins::current = std::exchange(map_pins::pending, {});
        save_load_pending = false;
        current_world.reset();
    }
    if (current_world != world) {
        current_world = world;
        last_sample.reset();
        fades.clear();
        ++revision;
    }
    const auto now = GetTickCount64();
    while (!fades.empty() && !fades.front().fog_weight(now)) fades.pop_front();
    if (!playing) return;
    if (last_sample && std::hypot(position.x - last_sample->x, position.z - last_sample->z) < 100) return;
    last_sample = position;
    try {
        ExplorationFade fade{now, {}, {}};
        if (!minimap::reveal_exploration(progress[world], position.x, position.z, radius_meters,
                enabled && animations ? &fade.tiles : nullptr)) return;
        if (!fade.tiles.empty()) {
            fade.bands = minimap::explored_bands(fade.tiles);
            fades.push_back(std::move(fade));
        }
    } catch (...) {
        log_line("exploration: could not update discoveries");
    }
    ++revision;
}

const std::deque<ExplorationFade>& exploration_fades() noexcept { return fades; }

std::uint64_t exploration_revision() noexcept { return revision; }

const minimap::ExplorationTiles* exploration_tiles() noexcept { return current_tiles(); }

minimap::ExplorationFogTile exploration_fog_tile(minimap::TileKey key, std::uint64_t now) noexcept {
    minimap::ExplorationFogTile fog;
    const auto* tiles = current_tiles();
    if (!tiles) return fog;

    constexpr int side = minimap::ExplorationFogTile::side;
    for (int ty = -1; ty <= 1; ++ty) {
        for (int tx = -1; tx <= 1; ++tx) {
            const minimap::TileKey neighbor{key.x + tx, key.z - ty};
            const auto found = tiles->find(neighbor);
            if (found == tiles->end()) continue;
            const int left = (std::max)(-1, tx * side);
            const int top = (std::max)(-1, ty * side);
            const int right = (std::min)(side + 1, (tx + 1) * side);
            const int bottom = (std::min)(side + 1, (ty + 1) * side);
            const auto write = [&](std::uint64_t mask, unsigned opacity) {
                for (int y = top; y < bottom; ++y) {
                    for (int x = left; x < right; ++x) {
                        if (mask & minimap::exploration_bit(x - tx * side, side - 1 - (y - ty * side)))
                            fog.weights[y + 1][x + 1] = static_cast<std::uint8_t>(opacity);
                    }
                }
            };
            write(found->second, 0);
            for (const auto& fade : fades) {
                const auto fading = fade.tiles.find(neighbor);
                if (fading != fade.tiles.end()) write(fading->second, fade.fog_weight(now));
            }
        }
    }
    return fog;
}

bool exploration_visible(double x, double z) noexcept {
    if (!enabled) return true;
    const auto* tiles = current_tiles();
    return tiles && minimap::is_explored(*tiles, x, z);
}

std::span<const minimap::ExplorationBand> exploration_bands() {
    if (bands_revision != revision) {
        const auto* tiles = current_tiles();
        bands = tiles ? minimap::explored_bands(*tiles) : std::vector<minimap::ExplorationBand>{};
        bands_revision = revision;
    }
    return bands;
}
}
