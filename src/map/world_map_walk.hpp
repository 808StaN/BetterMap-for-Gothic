#pragma once

#include "map/preview.hpp"

#include <algorithm>
#include <cmath>
#include <span>

namespace minimap {

inline constexpr float world_map_pin_arrival_radius = 40.f;

inline bool world_map_walk_arrived(Vec3 position, Vec3 point, bool last,
        float final_radius = world_map_pin_arrival_radius) noexcept {
    const float radius = last ? final_radius : 55.f;
    return std::abs(position.y - point.y) <= 90.f &&
        std::hypot(position.x - point.x, position.z - point.z) <= radius;
}

inline std::size_t world_map_walk_next(std::span<const Vec3> points, std::size_t next, Vec3 position,
        float final_radius = world_map_pin_arrival_radius) noexcept {
    while (next < points.size() && world_map_walk_arrived(position, points[next], next + 1 == points.size(), final_radius))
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

struct WorldMapRouteProgress {
    std::size_t next{1};
    float fraction{};
};

inline float world_map_segment_fraction(Vec3 position, Vec3 from, Vec3 to) noexcept {
    const float dx = to.x - from.x, dz = to.z - from.z;
    const float length_squared = dx * dx + dz * dz;
    if (length_squared == 0) return 0;
    return std::clamp(((position.x - from.x) * dx + (position.z - from.z) * dz) / length_squared, 0.f, 1.f);
}

inline Vec3 world_map_segment_point(Vec3 from, Vec3 to, float fraction) noexcept {
    return {std::lerp(from.x, to.x, fraction), std::lerp(from.y, to.y, fraction), std::lerp(from.z, to.z, fraction)};
}

inline float world_map_route_distance(Vec3 position, Vec3 point) noexcept {
    return std::hypot(position.x - point.x, position.z - point.z, position.y - point.y);
}

inline Vec3 world_map_route_head(std::span<const Vec3> points, WorldMapRouteProgress progress) noexcept {
    if (progress.next >= points.size()) return points.back();
    return world_map_segment_point(points[progress.next - 1], points[progress.next], progress.fraction);
}

inline double world_map_remaining_distance(std::span<const Vec3> points, WorldMapRouteProgress progress) noexcept {
    if (progress.next >= points.size()) return 0;
    double distance = world_map_route_distance(world_map_route_head(points, progress), points[progress.next]);
    for (auto i = progress.next + 1; i < points.size(); ++i)
        distance += world_map_route_distance(points[i - 1], points[i]);
    return distance;
}

inline WorldMapRouteProgress advance_world_map_route(std::span<const Vec3> points,
        WorldMapRouteProgress progress, Vec3 position, float final_radius = world_map_pin_arrival_radius) noexcept {
    const auto next = world_map_walk_next(points, progress.next, position, final_radius);
    if (next != progress.next) progress = {next, 0};
    if (progress.next >= points.size()) return progress;

    const auto from = points[progress.next - 1], to = points[progress.next];
    const float fraction = world_map_segment_fraction(position, from, to);
    const auto projected = world_map_segment_point(from, to, fraction);
    const float distance = world_map_route_distance(position, projected);
    if (progress.next + 1 < points.size() && fraction >= 0.75f) {
        // A player can round a corner without entering the waypoint's arrival circle.
        const auto following = points[progress.next + 1];
        const float along = world_map_segment_fraction(position, to, following);
        const auto on_following = world_map_segment_point(to, following, along);
        const float separation = world_map_route_distance(position, on_following);
        if (along > 0 && separation <= 100 && separation + 15 < distance)
            return {progress.next + 1, along};
    }
    if (distance <= 100) progress.fraction = (std::max)(progress.fraction, fraction);
    return progress;
}

}
