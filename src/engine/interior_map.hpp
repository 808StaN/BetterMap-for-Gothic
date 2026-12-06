#pragma once

#include "map/preview.hpp"

#include <chrono>
#include <memory>

namespace minimap { class InteriorPlan; }

namespace Gothic_II_Addon {
class oCWorld;
class oCNpc;

struct InteriorMapSnapshot {
    std::shared_ptr<const minimap::InteriorPlan> plan;
    unsigned layer{};
    bool active{};
    bool complete{};
};

void reset_interior_map() noexcept;
const InteriorMapSnapshot& update_interior_map(oCWorld& world, oCNpc& hero, minimap::Vec3 position,
    double visible_reach, std::chrono::steady_clock::time_point deadline);
}
