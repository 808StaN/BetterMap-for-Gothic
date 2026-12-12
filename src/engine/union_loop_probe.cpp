#include <Windows.h>
#include <ZenGin/zGothicAPI.h>

#include "core/log.hpp"
#ifdef GOTHIC_MINIMAP_UNION_HUD
#include "engine/exploration.hpp"
#include "engine/union_hud_probe.hpp"
#include "engine/world_map.hpp"
#include "engine/world_map_autorun.hpp"
#include "engine/world_map_disk.hpp"
#include "engine/zoom_keys.hpp"
#endif

#ifdef GOTHIC_MINIMAP_UNION_BMP
#include "engine/bsp_capture.hpp"
#endif
#ifdef GOTHIC_MINIMAP_UNION_BSP
#include <cmath>
#include <cstdio>
#endif

namespace UnionCore {

using TAppFunc = void (__cdecl*)();

// Union 1.0m SDK, Core/CApplication/CApplication.h: 1.0k overload.
// Only the static import is used; no CApplication instance is accessed.
class __declspec(dllimport) CApplication {
public:
    static CApplication* __cdecl CreateRefApplication(
        TAppFunc entry, TAppFunc init, TAppFunc exit,
        TAppFunc preloop, TAppFunc loop, TAppFunc postloop, TAppFunc menuloop,
        TAppFunc save_begin, TAppFunc save_end,
        TAppFunc load_begin_newgame, TAppFunc load_end_newgame,
        TAppFunc load_begin_savegame, TAppFunc load_end_savegame,
        TAppFunc load_begin_changelevel, TAppFunc load_end_changelevel,
        TAppFunc load_begin_trigger, TAppFunc load_end_trigger,
        TAppFunc pause, TAppFunc unpause, TAppFunc define_externals, TAppFunc apply_options);
};

} // namespace UnionCore

namespace {

#ifdef __G1
constexpr auto target_engine = Engine_G1;

void __cdecl on_g1_init() { log_line("union-loop: Game_Init (G1)"); }
void __cdecl on_g1_new_game() { log_line("union-loop: Game_LoadEnd_NewGame (G1)"); }
void __cdecl on_g1_load_save() { log_line("union-loop: Game_LoadEnd_SaveGame (G1)"); }
void __cdecl on_g1_change_level() { log_line("union-loop: Game_LoadEnd_ChangeLevel (G1)"); }
#else
constexpr auto target_engine = Engine_G2A;
#endif

#ifdef GOTHIC_MINIMAP_UNION_BSP
void sample_bsp_once() {
#ifdef __G1
    using namespace Gothic_I_Classic;
#else
    using namespace Gothic_II_Addon;
#endif
    static bool attempted{};
    if (attempted || !ogame || !player) return;
    const auto* world = ogame->GetGameWorld();
    if (!world || player->GetHomeWorld() != world) return;
    const auto& tree = world->bspTree;
    if (!tree.leafList || tree.numLeafs <= 0) return;

    attempted = true;
    log_line("union-bsp: starting bounded leaf and polygon sample");
    constexpr int leaf_limit = 64;
    constexpr int references_per_leaf = 8;
    int leaves{}, references{}, valid_polygons{};
    for (; leaves < tree.numLeafs && leaves < leaf_limit; ++leaves) {
        const auto& leaf = tree.leafList[leaves];
        if (!leaf.polyList) continue;
        for (int i = 0; i < leaf.numPolys && i < references_per_leaf; ++i) {
            ++references;
            const auto* poly = leaf.polyList[i];
            if (!poly || !poly->vertex || poly->polyNumVert < 3 || poly->polyNumVert > zMAX_POLY_VERTS) continue;
            bool valid = true;
            for (int j = 0; j < poly->polyNumVert; ++j) {
                const auto* vertex = poly->vertex[j];
                if (!vertex || !std::isfinite(vertex->position[0]) ||
                    !std::isfinite(vertex->position[1]) || !std::isfinite(vertex->position[2])) {
                    valid = false;
                    break;
                }
            }
            if (valid) ++valid_polygons;
        }
    }
    char message[192];
    std::snprintf(message, sizeof(message), "union-bsp: sample %s; leaves=%d/%d references=%d valid_polygon_refs=%d",
        valid_polygons ? "readable" : "inconclusive", leaves, tree.numLeafs, references, valid_polygons);
    log_line(message);
}
#endif

#if defined(GOTHIC_MINIMAP_UNION_BSP) || defined(GOTHIC_MINIMAP_UNION_BMP)
bool uses_preferred_base() noexcept {
    const auto* base = reinterpret_cast<const BYTE*>(GetModuleHandleW(nullptr));
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    const auto* pe = reinterpret_cast<const IMAGE_NT_HEADERS32*>(base + dos->e_lfanew);
    return reinterpret_cast<ULONG_PTR>(base) == pe->OptionalHeader.ImageBase;
}
#endif

#ifdef GOTHIC_MINIMAP_UNION_HUD
bool menu_options_previewed{};

void __cdecl on_game_init() {
    Gothic_II_Addon::install_zoom_key_menu_hook();
    Gothic_II_Addon::install_world_map_autorun();
    Gothic_II_Addon::install_exploration_hooks();
    Gothic_II_Addon::read_union_hud_options(false);
    Gothic_II_Addon::start_tile_disk_cache();
}

void __cdecl on_game_exit() {
    Gothic_II_Addon::reset_world_map();
    Gothic_II_Addon::remove_exploration_hooks();
    Gothic_II_Addon::remove_world_map_autorun();
    Gothic_II_Addon::stop_atlas_disk();
    Gothic_II_Addon::remove_zoom_key_menu_hook();
    Gothic_II_Addon::shutdown_union_hud();
}

void __cdecl on_new_game_begin() {
    Gothic_II_Addon::reset_exploration();
    Gothic_II_Addon::begin_union_hud_load();
}

void __cdecl on_savegame_load_begin() {
    Gothic_II_Addon::begin_exploration_save_load();
    Gothic_II_Addon::begin_union_hud_load();
}

void __cdecl on_menu_loop() {
    Gothic_II_Addon::close_world_map();
    Gothic_II_Addon::pause_world_map_autorun();
    Gothic_II_Addon::update_zoom_key_menu();
    Gothic_II_Addon::read_union_hud_options(true);
    Gothic_II_Addon::update_union_hud_zoom_input(false);
    menu_options_previewed = true;
}
#endif

void __cdecl on_game_loop() {
    static LONG seen{};
    if (InterlockedCompareExchange(&seen, 1, 0) == 0) {
        log_line("union-loop: first Game_Loop callback");
    }
#ifdef GOTHIC_MINIMAP_UNION_BSP
    sample_bsp_once();
#elif defined(GOTHIC_MINIMAP_UNION_HUD)
    if (menu_options_previewed) {
        Gothic_II_Addon::update_zoom_key_menu();
        Gothic_II_Addon::read_union_hud_options(false);
        menu_options_previewed = false;
    }
    Gothic_II_Addon::update_union_hud_probe();
#elif defined(GOTHIC_MINIMAP_UNION_BMP)
    Gothic_II_Addon::capture_union_bmp_once();
#endif
}

// The Union SDK template registers its application during DLL CRT initialization.
const bool recognized_engine = GetGameVersion() == target_engine;
#if defined(GOTHIC_MINIMAP_UNION_BSP) || defined(GOTHIC_MINIMAP_UNION_BMP)
const bool can_register = recognized_engine && uses_preferred_base();
#else
const bool can_register = recognized_engine;
#endif
auto* const application = can_register ? UnionCore::CApplication::CreateRefApplication(
#if defined(__G1)
    nullptr, &on_g1_init, nullptr,
    nullptr, &on_game_loop, nullptr, nullptr,
    nullptr, nullptr,
    nullptr, &on_g1_new_game,
    nullptr, &on_g1_load_save,
    nullptr, &on_g1_change_level,
#elif defined(GOTHIC_MINIMAP_UNION_HUD)
    nullptr, &on_game_init, &on_game_exit,
    nullptr, &on_game_loop, nullptr, &on_menu_loop,
    nullptr, nullptr,
    &on_new_game_begin, &Gothic_II_Addon::end_union_hud_load,
    &on_savegame_load_begin, &Gothic_II_Addon::end_union_hud_load,
    &Gothic_II_Addon::begin_union_hud_load, &Gothic_II_Addon::end_union_hud_load,
#else
    nullptr, nullptr, nullptr,
    nullptr, &on_game_loop, nullptr, nullptr,
    nullptr, nullptr,
    nullptr, nullptr,
    nullptr, nullptr,
    nullptr, nullptr,
#endif
    nullptr, nullptr,
    nullptr, nullptr, nullptr, nullptr) : nullptr;

} // namespace

BOOL WINAPI DllMain(HMODULE, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        log_line("union-loop: DLL_PROCESS_ATTACH; no plugin detours installed");
        if (!recognized_engine) log_line("union-loop: registration skipped; executable does not match the target engine");
        else if (!can_register) log_line("union-loop: registration skipped; executable relocated");
        else log_line(application ? "union-loop: registration returned an application"
                                  : "union-loop: registration returned null");
    }
    return TRUE;
}
