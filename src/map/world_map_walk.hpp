#pragma once

#include "map/preview.hpp"

#include <cmath>
#include <span>

namespace minimap {

inline bool world_map_walk_arrived(Vec3 position, Vec3 point, bool last) noexcept {
    const float radius = last ? 40.f : 55.f;
    return std::abs(position.y - point.y) <= 90.f &&
        std::hypot(position.x - point.x, position.z - point.z) <= radius;
}

inline std::size_t world_map_walk_next(std::span<const Vec3> points, std::size_t next, Vec3 position) noexcept {
    while (next < points.size() && world_map_walk_arrived(position, points[next], next + 1 == points.size()))
        ++next;
    return next;
}

inline bool world_map_walk_on_segment(Vec3 position, Vec3 start, Vec3 end) noexcept {
    const float dx = end.x - start.x, dz = end.z - start.z;
    const float length_squared = dx * dx + dz * dz;
    if (length_squared == 0) return false;
    const float progress = ((position.x - start.x) * dx + (position.z - start.z) * dz) / length_squared;
    return progress > 0 && progress < 1 &&
        std::hypot(position.x - (start.x + dx * progress), position.z - (start.z + dz * progress)) <= 100.f;
}

}
