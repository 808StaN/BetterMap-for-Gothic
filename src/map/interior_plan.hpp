#pragma once

#include "map/preview.hpp"

#include <array>
#include <cmath>
#include <optional>
#include <vector>

namespace minimap {
// A local, north-up plan. Each cell represents the first floor reached
// from the player's floor, so a second storey cannot overwrite it.
class InteriorPlan {
public:
    static constexpr int spacing = 60; // ZenGin centimeters.
    static constexpr float max_step = 95;

    explicit InteriorPlan(Vec3 seed);
    Vec3 seed() const noexcept { return seed_; }
    std::optional<float> floor_at(float x, float z) const noexcept;
    Vec3 mins() const noexcept { return mins_; }
    Vec3 maxs() const noexcept { return maxs_; }

private:
    static constexpr int half = 56;
    static constexpr int side = 2 * half + 1;
    static constexpr int center = half * side + half;
    friend class InteriorPlanBuilder;

    float height(int x, int z) const noexcept;
    Vec3 position(int x, int z, float y) const noexcept;
    void set_floor(int x, int z, float y) noexcept;
    Vec3 seed_;
    Vec3 grid_center_;
    Vec3 mins_, maxs_;
    std::array<float, side * side> floors_;
};

class InteriorPlanBuilder {
public:
    explicit InteriorPlanBuilder(Vec3 seed);
    const InteriorPlan& plan() const noexcept { return plan_; }
    std::size_t coverage() const noexcept { return pending_.size(); }
    bool complete() const noexcept { return next_ == pending_.size(); }

    // Sample one edge at a time so the engine caller can yield between probes.
    // A failed edge does not mark its destination: a different approach may
    // reach that floor around a corner or from the other side of a step.
    template<class Probe>
    void advance(Probe&& probe) {
        const auto source = pending_[next_];
        const int x = source % InteriorPlan::side;
        const int z = source / InteriorPlan::side;
        constexpr int dx[] = {1, -1, 0, 0};
        constexpr int dz[] = {0, 0, 1, -1};
        const int nx = x + dx[direction_], nz = z + dz[direction_];
        if (++direction_ == 4) {
            direction_ = 0;
            ++next_;
        }
        if (nx < 0 || nx >= InteriorPlan::side || nz < 0 || nz >= InteriorPlan::side ||
            std::isfinite(plan_.height(nx, nz))) return;
        const float y = plan_.floors_[source];
        const auto from = source == InteriorPlan::center ? plan_.seed() : plan_.position(x, z, y);
        const auto to = plan_.position(nx, nz, y);
        const auto floor = probe(from, to);
        if (!floor || !std::isfinite(*floor) || std::abs(y - *floor) > InteriorPlan::max_step) return;
        const int target = nz * InteriorPlan::side + nx;
        pending_.push_back(target);
        plan_.set_floor(nx, nz, *floor);
    }

private:
    InteriorPlan plan_;
    std::vector<int> pending_;
    std::size_t next_{};
    int direction_{};
};
} // namespace minimap
