#pragma once

#include "map/preview.hpp"

#include <chrono>
#include <memory>
#include <span>

namespace minimap { class InteriorPlan; class WorldMapInterior; }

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

void reset_world_map_interiors() noexcept;
void update_world_map_interiors(oCWorld& world, oCNpc& hero, minimap::Vec3 position,
    std::chrono::steady_clock::time_point deadline);
std::span<const minimap::WorldMapInterior> world_map_interiors() noexcept;
std::optional<std::size_t> current_world_map_interior() noexcept;
std::optional<minimap::Vec3> world_map_interior_feet() noexcept;
bool world_map_interior_scanning(std::size_t area) noexcept;
bool world_map_interior_limited(std::size_t area) noexcept;
}
