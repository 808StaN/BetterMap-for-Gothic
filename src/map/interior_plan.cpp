#include "map/interior_plan.hpp"

#include <algorithm>
#include <limits>

namespace minimap {
InteriorPlan::InteriorPlan(Vec3 seed) : seed_(seed),
    grid_center_{std::round(seed.x / spacing) * spacing, seed.y, std::round(seed.z / spacing) * spacing},
    mins_(grid_center_), maxs_(grid_center_) {
    floors_.fill(-std::numeric_limits<float>::infinity());
    floors_[center] = seed.y;
}

float InteriorPlan::height(int x, int z) const noexcept {
    if (x < 0 || z < 0 || x >= side || z >= side) return -std::numeric_limits<float>::infinity();
    return floors_[z * side + x];
}

std::optional<float> InteriorPlan::floor_at(float x, float z) const noexcept {
    const int column = int(std::floor((x - grid_center_.x) / spacing + half + 0.5));
    const int row = int(std::floor((z - grid_center_.z) / spacing + half + 0.5));
    const float y = height(column, row);
    return std::isfinite(y) ? std::optional{y} : std::nullopt;
}

Vec3 InteriorPlan::position(int x, int z, float y) const noexcept {
    return {grid_center_.x + (x - half) * spacing, y, grid_center_.z + (z - half) * spacing};
}

void InteriorPlan::set_floor(int x, int z, float y) noexcept {
    floors_[z * side + x] = y;
    const auto p = position(x, z, y);
    mins_ = {std::min(mins_.x, p.x), std::min(mins_.y, y), std::min(mins_.z, p.z)};
    maxs_ = {std::max(maxs_.x, p.x), std::max(maxs_.y, y), std::max(maxs_.z, p.z)};
}

InteriorPlanBuilder::InteriorPlanBuilder(Vec3 seed) : plan_(seed) {
    pending_.reserve(512);
    pending_.push_back(InteriorPlan::center);
}

} // namespace minimap
