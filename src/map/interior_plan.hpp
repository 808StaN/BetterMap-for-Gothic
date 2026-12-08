#pragma once

#include "map/preview.hpp"

#include <cmath>
#include <limits>
#include <optional>
#include <vector>

namespace minimap {
// A local, north-up plan. Each cell represents the first floor reached
// from the player's floor, so a second storey cannot overwrite it.
class InteriorPlan {
public:
    static constexpr int spacing = 60; // ZenGin centimeters.
    static constexpr float max_step = 95;
    static constexpr int default_reach = 56 * spacing;

    explicit InteriorPlan(Vec3 seed, int reach = default_reach);
    template<class Floor>
    static InteriorPlan sample_region(Region region, Floor&& floor) {
        InteriorPlan plan({float(region.x), 0, float(region.z)}, int(std::ceil(region.radius)) + spacing);
        plan.floors_[plan.center_] = -std::numeric_limits<float>::infinity();
        bool first = true;
        constexpr float cell_half = spacing * 0.5f;
        for (int z = 0; z < plan.side_; ++z) {
            for (int x = 0; x < plan.side_; ++x) {
                auto point = plan.position(x, z, 0);
                if (!region.overlaps(point.x - cell_half, point.z - cell_half,
                        point.x + cell_half, point.z + cell_half)) continue;
                if (const auto y = floor(point.x, point.z)) {
                    point.y = *y;
                    if (first) plan.mins_ = plan.maxs_ = point;
                    first = false;
                    plan.set_floor(x, z, *y);
                }
            }
        }
        return plan;
    }
    Vec3 seed() const noexcept { return seed_; }
    int reach() const noexcept { return half_ * spacing; }
    std::optional<float> floor_at(float x, float z) const noexcept;
    Vec3 mins() const noexcept { return mins_; }
    Vec3 maxs() const noexcept { return maxs_; }

private:
    friend class InteriorPlanBuilder;

    float height(int x, int z) const noexcept;
    Vec3 position(int x, int z, float y) const noexcept;
    void set_floor(int x, int z, float y) noexcept;
    Vec3 seed_;
    Vec3 grid_center_;
    Vec3 mins_, maxs_;
    int half_, side_, center_;
    std::vector<float> floors_;
};

class InteriorPlanBuilder {
public:
    explicit InteriorPlanBuilder(Vec3 seed, int reach = InteriorPlan::default_reach);
    const InteriorPlan& plan() const noexcept { return plan_; }
    std::size_t coverage() const noexcept { return pending_.size(); }
    bool complete() const noexcept { return next_ == pending_.size(); }

    // Sample one edge at a time so the engine caller can yield between probes.
    // A failed edge does not mark its destination: a different approach may
    // reach that floor around a corner or from the other side of a step.
    template<class Probe>
    std::optional<Vec3> advance(Probe&& probe) {
        const auto source = pending_[next_];
        const int x = source % plan_.side_;
        const int z = source / plan_.side_;
        constexpr int dx[] = {1, -1, 0, 0};
        constexpr int dz[] = {0, 0, 1, -1};
        const int nx = x + dx[direction_], nz = z + dz[direction_];
        if (++direction_ == 4) {
            direction_ = 0;
            ++next_;
        }
        if (nx < 0 || nx >= plan_.side_ || nz < 0 || nz >= plan_.side_ ||
            std::isfinite(plan_.height(nx, nz))) return {};
        const float y = plan_.floors_[source];
        const auto from = source == plan_.center_ ? plan_.seed() : plan_.position(x, z, y);
        const auto to = plan_.position(nx, nz, y);
        const auto floor = probe(from, to);
        if (!floor || !std::isfinite(*floor) || std::abs(y - *floor) > InteriorPlan::max_step) return {};
        const int target = nz * plan_.side_ + nx;
        pending_.push_back(target);
        plan_.set_floor(nx, nz, *floor);
        return plan_.position(nx, nz, *floor);
    }

private:
    InteriorPlan plan_;
    std::vector<int> pending_;
    std::size_t next_{};
    int direction_{};
};
} // namespace minimap
