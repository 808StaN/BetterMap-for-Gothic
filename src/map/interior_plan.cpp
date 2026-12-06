#include "map/interior_plan.hpp"

#include <algorithm>
#include <limits>

namespace minimap {
InteriorPlan::InteriorPlan(Vec3 seed, int reach) : seed_(seed),
    grid_center_{std::round(seed.x / spacing) * spacing, seed.y, std::round(seed.z / spacing) * spacing},
    mins_(grid_center_), maxs_(grid_center_),
    half_((reach + spacing - 1) / spacing), side_(2 * half_ + 1), center_(half_ * side_ + half_),
    floors_(side_ * side_, -std::numeric_limits<float>::infinity()) {
    floors_[center_] = seed.y;
}

float InteriorPlan::height(int x, int z) const noexcept {
    if (x < 0 || z < 0 || x >= side_ || z >= side_) return -std::numeric_limits<float>::infinity();
    return floors_[z * side_ + x];
}

std::optional<float> InteriorPlan::floor_at(float x, float z) const noexcept {
    const int column = int(std::floor((x - grid_center_.x) / spacing + half_ + 0.5));
    const int row = int(std::floor((z - grid_center_.z) / spacing + half_ + 0.5));
    const float y = height(column, row);
    return std::isfinite(y) ? std::optional{y} : std::nullopt;
}

Vec3 InteriorPlan::position(int x, int z, float y) const noexcept {
    return {grid_center_.x + (x - half_) * spacing, y, grid_center_.z + (z - half_) * spacing};
}

void InteriorPlan::set_floor(int x, int z, float y) noexcept {
    floors_[z * side_ + x] = y;
    const auto p = position(x, z, y);
    mins_ = {std::min(mins_.x, p.x), std::min(mins_.y, y), std::min(mins_.z, p.z)};
    maxs_ = {std::max(maxs_.x, p.x), std::max(maxs_.y, y), std::max(maxs_.z, p.z)};
}

InteriorPlanBuilder::InteriorPlanBuilder(Vec3 seed, int reach) : plan_(seed, reach) {
    pending_.reserve(512);
    pending_.push_back(plan_.center_);
}

} // namespace minimap
