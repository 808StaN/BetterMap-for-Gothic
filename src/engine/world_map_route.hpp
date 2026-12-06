#pragma once

#include "map/preview.hpp"

namespace Gothic_II_Addon {
class oCWorld;
class oCNpc;

struct WorldMapRoute {
    std::vector<minimap::Vec3> points;
    bool reaches_pin{};
};

WorldMapRoute find_world_map_route(oCWorld& world, oCNpc& hero,
    minimap::Vec3 position, minimap::Point pin, float world_top, float world_bottom);
}
