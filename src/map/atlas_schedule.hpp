#pragma once

#include "map/world_map.hpp"

#include <algorithm>
#include <functional>
#include <map>
#include <optional>
#include <queue>

namespace minimap {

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

// Expand only the nearest branches. Even very large mods never enumerate the
// entire deepest zoom grid. Coarser coverage gets a head start at each radius.
class DetailFrontier {
    using Candidate = std::pair<double, WorldMapTileId>;
    std::priority_queue<Candidate, std::vector<Candidate>, std::greater<>> pending_;
    MapRect bounds_;
    Point hero_;
    int first_, finest_;

    void expand(WorldMapTileId parent) {
        if (parent.level <= finest_) return;
        for (int x = 0; x < 2; ++x)
            for (int z = 0; z < 2; ++z) {
                WorldMapTileId id{parent.level - 1, {parent.key.x * 2 + x, parent.key.z * 2 + z}};
                if (world_map_tile_overlaps(id, bounds_))
                    pending_.emplace(tile_distance_squared(id, hero_) + 24 * (first_ - id.level), id);
            }
    }
public:
    DetailFrontier(const WorldMapPyramid& plan, std::span<const WorldMapTileId> slots,
            MapRect bounds, Point hero, int finest)
        : bounds_(bounds), hero_(hero), first_(plan.finest_level() - 1), finest_(finest) {
        for (auto id : slots) if (id.level == plan.finest_level()) expand(id);
    }
    std::optional<WorldMapTileId> take() {
        if (pending_.empty()) return {};
        const auto id = pending_.top().second;
        pending_.pop();
        expand(id);
        return id;
    }
};
}
