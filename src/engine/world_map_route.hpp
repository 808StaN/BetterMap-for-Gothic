#pragma once

#include "map/preview.hpp"
#include "map/world_map_walk.hpp"

namespace BETTERMAP_ENGINE_NAMESPACE {
class oCWorld;
class oCNpc;

struct WorldMapRoute {
    std::vector<minimap::Vec3> points;
    bool reaches_pin{};
    std::optional<std::size_t> first_nonwalking_point;
    bool npc_target{};

    float arrival_radius() const noexcept {
        return npc_target && reaches_pin && !first_nonwalking_point ? 120.f : minimap::world_map_pin_arrival_radius;
    }
};

WorldMapRoute find_world_map_route(oCWorld& world, oCNpc& hero,
    minimap::Vec3 position, minimap::Point pin, float world_top, float world_bottom, bool resume_walking = false);
WorldMapRoute find_world_map_npc_route(oCWorld& world, oCNpc& hero,
    minimap::Vec3 position, minimap::Vec3 target, bool resume_walking);
WorldMapRoute find_world_map_item_route(oCWorld& world, oCNpc& hero,
    minimap::Vec3 position, minimap::Vec3 target, bool resume_walking);
WorldMapRoute find_world_map_floor_route(oCWorld& world, oCNpc& hero,
    minimap::Vec3 position, minimap::Vec3 target, bool resume_walking);
}
