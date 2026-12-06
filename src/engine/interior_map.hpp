#pragma once

#include "map/preview.hpp"

#include <chrono>

namespace Gothic_II_Addon {
class oCWorld;
class oCNpc;

void reset_interior_map() noexcept;
bool update_interior_map(oCWorld& world, oCNpc& hero, minimap::Vec3 position,
    std::chrono::steady_clock::time_point deadline);
}
