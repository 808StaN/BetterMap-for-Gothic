#pragma once

namespace BETTERMAP_ENGINE_NAMESPACE {
class oCNpc;
struct WorldMapRoute;

void install_world_map_autorun() noexcept;
void remove_world_map_autorun() noexcept;
bool world_map_autorun_available() noexcept;
void set_world_map_autorun_input_enabled(bool enabled) noexcept;
bool hold_world_map_enter(int key) noexcept;
bool queue_world_map_autorun(int key) noexcept;
bool take_world_map_autorun_request() noexcept;
bool start_world_map_autorun(WorldMapRoute route, oCNpc& hero) noexcept;
void retarget_world_map_autorun(const WorldMapRoute& route, oCNpc& hero);
void update_world_map_autorun() noexcept;
void pause_world_map_autorun() noexcept;
void reset_world_map_autorun() noexcept;
}
