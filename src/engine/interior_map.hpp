#pragma once

#include "map/preview.hpp"

#include <chrono>
#include <memory>
#include <cstdint>

namespace minimap { class InteriorPlan; class WorldMapInterior; }

namespace BETTERMAP_ENGINE_NAMESPACE {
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
const minimap::WorldMapInterior* world_map_interior_plan() noexcept;
std::uint64_t world_map_interior_epoch() noexcept;
std::optional<minimap::Vec3> world_map_interior_feet() noexcept;
}
