#pragma once

#include "map/world_map.hpp"

#include <algorithm>
#include <functional>
#include <map>
#include <optional>

namespace minimap {

// Estimate the two BSP passes before baking. Every leaf tile has a fixed
// scan/raster cost, whereas a parent only combines and writes existing pixels.
class AtlasWork {
    std::map<WorldMapTileId, double> cost_;
    double total_{}, finished_{};
public:
    AtlasWork(const WorldMapPyramid& plan, std::span<const WorldMapTileId> slots, int leaves) {
        const double scan = (std::max)(128.0, leaves / 24.0);
        for (auto id : slots) {
            const double cost = id.level == plan.finest_level() ? scan : scan * 0.25;
            cost_.emplace(id, cost);
            total_ += cost;
        }
    }

    void add(WorldMapTileId id, int polygons, int models) {
        const auto it = cost_.find(id);
        if (it == cost_.end()) return;
        // Model instances can require walking multiple submeshes per reference.
        const double extra = (std::max)(0, polygons) + 12.0 * (std::max)(0, models);
        it->second += extra;
        total_ += extra;
    }

    void finish(WorldMapTileId id) { finished_ += cost_.at(id); }
    int percent(std::optional<WorldMapTileId> active = {}, double fraction = 0) const {
        const double partial = active ? cost_.at(*active) * std::clamp(fraction, 0.0, 1.0) : 0;
        // Only a published, readable archive may report 100%.
        return total_ ? (std::min)(99, int(100 * (finished_ + partial) / total_)) : 0;
    }
};

inline double tile_distance_squared(WorldMapTileId id, Point focus) {
    const double side = world_map_tile_side(id.level);
    const double x = id.key.x + 0.5 - focus.x / side;
    const double z = id.key.z + 0.5 + focus.y / side;
    return x * x + z * z;
}

// Keep archive slots stable. Only the order of work depends on the player.
class AtlasSchedule {
    std::vector<WorldMapTileId> leaves_;
    std::map<WorldMapTileId, unsigned> remaining_;
    std::optional<WorldMapTileId> ready_;
public:
    AtlasSchedule(const WorldMapPyramid& plan, std::span<const WorldMapTileId> slots) {
        for (auto id : slots) {
            if (id.level == plan.finest_level()) leaves_.push_back(id);
            if (id.level < plan.overview_level) ++remaining_[{id.level + 1, world_map_parent(id.key)}];
        }
    }

    WorldMapTileId take(Point hero, std::optional<MapRect> visible) {
        if (ready_) {
            const auto id = *ready_;
            ready_.reset();
            return id;
        }
        auto focus = hero;
        if (visible && !visible->contains(hero))
            focus = {(visible->left + visible->right) / 2, (visible->top + visible->bottom) / 2};
        const auto best = std::ranges::min_element(leaves_, {}, [&](WorldMapTileId id) {
            return std::pair{visible && !world_map_tile_overlaps(id, *visible), tile_distance_squared(id, focus)};
        });
        const auto id = *best;
        *best = leaves_.back();
        leaves_.pop_back();
        return id;
    }

    // Called after reducing a child. Edge parents may have fewer than four children.
    void contributed(WorldMapTileId parent) {
        if (--remaining_.at(parent) == 0) ready_ = parent;
    }
};

}
