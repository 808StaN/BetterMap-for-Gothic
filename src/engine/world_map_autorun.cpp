#include <Windows.h>
#include <detours.h>
#include <ZenGin/zGothicAPI.h>

#include "core/log.hpp"
#include "engine/world_map.hpp"
#include "engine/world_map_autorun.hpp"
#include "engine/world_map_route.hpp"
#include "map/world_map_walk.hpp"

#include <algorithm>
#include <limits>
#include <numbers>
#include <utility>

namespace BETTERMAP_ENGINE_NAMESPACE {
namespace {
using minimap::Vec3;
using WalkCycle = void (__thiscall*)(oCAIHuman*);
using InputState = float (__thiscall*)(zCInput_Win32*, unsigned short);

bool running{};
struct Run {
    std::vector<Vec3> points;
    std::size_t next{1}; // Point zero is the hero's position when the route was found.
    bool reaches_pin{}, ends_before_obstacle{};
    bool npc_target{};
    float arrival_radius{};
    int health{};
    float best_distance = std::numeric_limits<float>::infinity();
    ULONGLONG last_walk{}, last_progress{};
} run;

WalkCycle original_walk_cycle{};
InputState original_input_state{};
bool installed{}, requested{};
int held_enter{};
thread_local bool run_forward{};

bool gameplay_available() {
    return ogame && player && zinput && hWndApp && GetForegroundWindow() == hWndApp &&
        !ogame->IsOnPause() && !ogame->inLoadSaveGame && !ogame->inLevelChange && !ogame->load_screen &&
        player->GetHomeWorld() && player->GetHomeWorld() == ogame->GetGameWorld() &&
        !zCMenu::GetActive() && !player->inventory2.IsOpen() &&
        oCInformationManager::GetInformationManager().HasFinished();
}

bool can_run(oCNpc& hero) {
    const int body = hero.GetBodyState();
    return (body == BS_STAND || body == BS_WALK || body == BS_RUN || body == BS_SNEAK || body == BS_SPRINT) &&
        !hero.IsDead() && !hero.IsMovLock() && hero.GetWeaponMode() == NPC_WEAPON_NONE &&
        !hero.GetInteractMob() && !hero.IsInGlobalCutscene();
}

bool manual_input() {
    constexpr unsigned short controls[]{GAME_UP, GAME_DOWN, GAME_LEFT, GAME_RIGHT, GAME_STRAFELEFT, GAME_STRAFERIGHT,
        GAME_ACTION, GAME_ACTION2, GAME_SMOVE, GAME_SMOVE2, GAME_WEAPON, GAME_SNEAK, GAME_SLOW};
    return std::ranges::any_of(controls, [](auto control) { return zinput->GetState(control) != 0; });
}

void stop_run(const char* message) noexcept {
    running = false;
    run = {};
    log_line(message);
}

Vec3 feet_position(oCNpc& hero, oCAniCtrl_Human& controller) {
    const auto position = hero.GetPositionWorld();
    return {position[0], controller.GetModelFloorWorld(), position[2]};
}

bool continue_running() {
    if (!gameplay_available() || !can_run(*player)) {
        stop_run("world-map: autorun interrupted by game state");
        return false;
    }
    const auto health = player->GetAttribute(NPC_ATR_HITPOINTS);
    if (health < run.health) {
        stop_run("world-map: autorun interrupted by damage");
        return false;
    }
    run.health = health;
    return true;
}

bool steer(oCAIHuman& controller) {
    if (!continue_running()) return false;
    if (manual_input()) {
        stop_run("world-map: autorun interrupted by player input");
        return false;
    }

    auto& hero = *player;
    const auto feet = feet_position(hero, controller);
    const auto now = GetTickCount64();
    const auto elapsed = now - std::exchange(run.last_walk, now);
    const auto next = minimap::world_map_walk_next(run.points, run.next, feet, run.arrival_radius);
    if (next == run.points.size()) {
        if (run.ends_before_obstacle)
            stop_run("world-map: autorun stopped at a non-walking segment");
        else
            stop_run(!run.reaches_pin ? "world-map: autorun reached the end of the partial route" :
                run.npc_target ? "world-map: autorun reached the NPC destination" : "world-map: autorun reached the pin");
        return false;
    }

    const auto target = run.points[next];
    const float dx = target.x - feet.x, dz = target.z - feet.z;
    const float distance = std::hypot(dx, dz);
    if (next != run.next || distance + 12 < run.best_distance) {
        run.next = next;
        run.best_distance = distance;
        run.last_progress = now;
    } else if (now - run.last_progress >= 1800) {
        stop_run("world-map: autorun stopped without progress");
        return false;
    }
    if (!std::isfinite(distance) || distance < 1.f) return false;

    const auto heading = hero.GetAtVectorWorld();
    const float yaw = std::atan2(heading[0], heading[2]);
    const float error = std::remainder(std::atan2(dx, dz) - yaw, 2 * std::numbers::pi_v<float>);
    if (!std::isfinite(error)) return false;
    constexpr float max_turn_per_ms = 0.006f;
    const float limit = float((std::min)(elapsed, ULONGLONG{50})) * max_turn_per_ms;
    const float turn = std::clamp(error, -limit, limit);
    if (std::abs(turn) > 0.001f) {
        const auto origin = hero.GetPositionWorld();
        const float angle = yaw + turn;
        hero.SetHeadingYWorld(zVEC3(origin[0] + 100 * std::sin(angle), origin[1], origin[2] + 100 * std::cos(angle)));
    }
    return std::abs(error - turn) <= 0.30f;
}

void __fastcall on_walk_cycle(oCAIHuman* controller, void*) {
    if (!running || controller->npc != player || !controller->model || controller->vob != player) {
        original_walk_cycle(controller);
        return;
    }
    // Let the player AI handle forward animation, collision, ledges and stopping.
    // The logical forward command is only visible inside this native walk cycle.
    const bool forward = steer(*controller);
    const struct ForwardScope {
        bool previous;
        ~ForwardScope() { run_forward = previous; }
    } scope{std::exchange(run_forward, forward)};
    original_walk_cycle(controller);
}

float __fastcall on_input_state(zCInput_Win32* input, void*, unsigned short control) {
    return run_forward && input == zinput && control == GAME_UP ? 1.f : original_input_state(input, control);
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
    set_hook(original_walk_cycle, &on_walk_cycle);
    set_hook(original_input_state, &on_input_state);
    if (status == NO_ERROR) return DetourTransactionCommit() == NO_ERROR;
    DetourTransactionAbort();
    return false;
}

class AutorunInput final : public zCInputCallback {
public:
    int HandleEvent(int key) override {
        if ((key != KEY_RETURN && key != KEY_NUMPADENTER) || world_map_is_open() || !gameplay_available())
            return 0;
        // Consume an accepted key's repeat even if the hero reached the end in the meantime.
        if (held_enter && zinput->KeyPressed(held_enter)) return 1;
        if (!can_run(*player)) return 0;
        if (!queue_world_map_autorun(key)) return 0;
        if (running)
            pause_world_map_autorun();
        return 1;
    }
};

std::optional<AutorunInput> input_callback;

bool set_running_route(WorldMapRoute route, Vec3 feet) noexcept {
    const auto arrival_radius = route.arrival_radius();
    if (route.first_nonwalking_point) route.points.resize(*route.first_nonwalking_point);
    const auto next = minimap::world_map_walk_next(route.points, 1, feet, arrival_radius);
    if (next >= route.points.size()) return false;

    run.next = next;
    run.best_distance = std::hypot(route.points[next].x - feet.x, route.points[next].z - feet.z);
    run.points = std::move(route.points);
    run.reaches_pin = route.reaches_pin;
    run.ends_before_obstacle = route.first_nonwalking_point.has_value();
    run.npc_target = route.npc_target;
    run.arrival_radius = arrival_radius;
    return true;
}
}

void install_world_map_autorun() noexcept {
    if (installed) return;
    original_walk_cycle = reinterpret_cast<WalkCycle>(SIGNATURE_OF(&oCAIHuman::_WalkCycle));
    original_input_state = reinterpret_cast<InputState>(SIGNATURE_OF(&zCInput_Win32::GetState));
    installed = configure_hooks(true);
    if (installed) input_callback.emplace();
    log_line(installed ? "world-map: autorun hooks installed" : "world-map: autorun hooks failed");
}

void remove_world_map_autorun() noexcept {
    reset_world_map_autorun();
    input_callback.reset();
    if (installed && configure_hooks(false)) installed = false;
}

bool world_map_autorun_available() noexcept { return input_callback.has_value(); }

void set_world_map_autorun_input_enabled(bool enabled) noexcept {
    // Register for Enter as soon as a destination is available.
    if (!input_callback) return;
    if (enabled) input_callback->SetHandleEventTop();
    else input_callback->SetEnableHandleEvent(0);
}

bool hold_world_map_enter(int key) noexcept {
    if (!zinput || (key != KEY_RETURN && key != KEY_NUMPADENTER)) return false;
    if (held_enter && zinput->KeyPressed(held_enter)) return false;
    held_enter = key;
    zinput->ResetRepeatKey(1);
    return true;
}

bool queue_world_map_autorun(int key) noexcept {
    if (!world_map_autorun_available() || !hold_world_map_enter(key)) return false;
    requested = true;
    return true;
}

bool take_world_map_autorun_request() noexcept {
    if (held_enter && (!zinput || !zinput->KeyPressed(held_enter))) held_enter = 0;
    return std::exchange(requested, false);
}

bool start_world_map_autorun(WorldMapRoute route, oCNpc& hero) noexcept {
    auto* controller = hero.GetAnictrl();
    if (!input_callback || route.points.size() < 2 || !controller || !controller->model || controller->vob != &hero ||
            !can_run(hero)) return false;
    const auto feet = feet_position(hero, *controller);
    if (!route.npc_target && route.reaches_pin && !route.first_nonwalking_point &&
            minimap::world_map_walk_arrived(feet, route.points.back(), true, route.arrival_radius())) return false;
    if (!set_running_route(std::move(route), feet)) return false;

    const auto now = GetTickCount64();
    run.health = hero.GetAttribute(NPC_ATR_HITPOINTS);
    run.last_walk = run.last_progress = now;
    running = true;
    input_callback->SetHandleEventTop();
    log_line(run.npc_target ? "world-map: autorun started toward an NPC" :
        run.reaches_pin ? "world-map: autorun started" : "world-map: autorun started on a partial route");
    return true;
}

void retarget_world_map_autorun(const WorldMapRoute& route, oCNpc& hero) {
    if (!running || !run.npc_target || !continue_running()) return;
    if (manual_input()) {
        stop_run("world-map: autorun interrupted by player input");
        return;
    }
    auto* controller = hero.GetAnictrl();
    if (!controller || !controller->model || controller->vob != &hero) {
        stop_run("world-map: player movement is unavailable");
        return;
    }
    const auto feet = feet_position(hero, *controller);
    // Keep the health and no-progress watchdog when changing paths.
    if (!set_running_route(route, feet))
        stop_run("world-map: NPC route has no further walking segment");
}

void update_world_map_autorun() noexcept {
    if (running && continue_running() && GetTickCount64() - run.last_walk >= 1800)
        stop_run("world-map: player movement is unavailable");
}

void pause_world_map_autorun() noexcept {
    requested = false;
    if (running)
        stop_run("world-map: autorun paused");
}

void reset_world_map_autorun() noexcept {
    requested = false;
    running = false;
    run = {};
}
}
