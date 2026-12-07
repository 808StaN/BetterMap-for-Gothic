#pragma once

#include "map/preview.hpp"

namespace Gothic_II_Addon {
class oCWorld;
class oCNpc;

struct WorldMapRoute {
    std::vector<minimap::Vec3> points;
    bool reaches_pin{};
    std::optional<std::size_t> first_nonwalking_point;
};

WorldMapRoute find_world_map_route(oCWorld& world, oCNpc& hero,
    minimap::Vec3 position, minimap::Point pin, float world_top, float world_bottom, bool resume_walking = false);
WorldMapRoute find_world_map_npc_route(oCWorld& world, oCNpc& hero,
    minimap::Vec3 position, minimap::Vec3 target, bool resume_walking);
}
