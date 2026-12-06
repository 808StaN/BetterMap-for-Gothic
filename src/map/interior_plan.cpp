#include "map/interior_plan.hpp"

#include <limits>

namespace minimap {
InteriorPlan::InteriorPlan(Vec3 seed) : seed_(seed) {
    floors_.fill(-std::numeric_limits<float>::infinity());
    floors_[center] = seed.y;
}

float InteriorPlan::height(int x, int z) const noexcept {
    if (x < 0 || z < 0 || x >= side || z >= side) return -std::numeric_limits<float>::infinity();
    return floors_[z * side + x];
}

std::optional<float> InteriorPlan::floor_at(float x, float z) const noexcept {
    const int column = int(std::floor((x - seed_.x) / spacing + half + 0.5));
    const int row = int(std::floor((z - seed_.z) / spacing + half + 0.5));
    const float y = height(column, row);
    return std::isfinite(y) ? std::optional{y} : std::nullopt;
}

Rgb InteriorPlan::pixel(double x, double z) const noexcept {
    const double u = (x - seed_.x) / spacing + half + 0.5;
    const double v = (z - seed_.z) / spacing + half + 0.5;
    if (u < 0 || u >= side || v < 0 || v >= side) return {22, 23, 24};
    const int column = int(u), row = int(v);
    if (!std::isfinite(height(column, row))) return {22, 23, 24};

    constexpr double edge = 0.22;
    const bool outline =
        (u - column < edge && !std::isfinite(height(column - 1, row))) ||
        (u - column > 1 - edge && !std::isfinite(height(column + 1, row))) ||
        (v - row < edge && !std::isfinite(height(column, row - 1))) ||
        (v - row > 1 - edge && !std::isfinite(height(column, row + 1)));
    return outline ? Rgb{161, 143, 111} : Rgb{105, 94, 76};
}

InteriorPlanBuilder::InteriorPlanBuilder(Vec3 seed) : plan_(seed) {
    pending_.reserve(512);
    pending_.push_back(InteriorPlan::center);
}

Vec3 InteriorPlanBuilder::position(int x, int z, float y) const noexcept {
    const auto seed = plan_.seed();
    return {seed.x + (x - InteriorPlan::half) * InteriorPlan::spacing, y,
        seed.z + (z - InteriorPlan::half) * InteriorPlan::spacing};
}
} // namespace minimap
