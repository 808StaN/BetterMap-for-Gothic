#pragma once

#include "map/world_map.hpp"

#include <bit>
#include <vector>

namespace minimap {

struct RouteCoverage {
    std::uint16_t outline{}, core{};
};

inline constexpr double route_core_radius = 2.0;
inline constexpr double route_border_width = 1.4;
inline constexpr double route_outline_radius = route_core_radius + route_border_width;

// Work in world space so the same bend follows the same terrain at every zoom.
inline std::vector<Point> round_route(std::vector<Point> points) {
    points.erase(std::unique(points.begin(), points.end(), [](Point a, Point b) {
        return a.x == b.x && a.y == b.y;
    }), points.end());
    if (points.size() < 3) return points;

    constexpr double max_trim = 160.0;
    constexpr double max_shortcut = 25.0;
    constexpr double chord_error = 0.0625;
    std::vector<Point> rounded;
    rounded.reserve(points.size());
    rounded.push_back(points.front());
    for (std::size_t i = 1; i + 1 < points.size(); ++i) {
        const auto corner = points[i];
        const Point incoming{corner.x - points[i - 1].x, corner.y - points[i - 1].y};
        const Point outgoing{points[i + 1].x - corner.x, points[i + 1].y - corner.y};
        const double before = std::hypot(incoming.x, incoming.y), after = std::hypot(outgoing.x, outgoing.y);
        const Point in{incoming.x / before, incoming.y / before}, out{outgoing.x / after, outgoing.y / after};
        const double alignment = in.x * out.x + in.y * out.y;
        if (alignment >= 0.999 || alignment <= -0.866) {
            rounded.push_back(corner);
            continue;
        }

        const double sine = std::abs(in.x * out.y - in.y * out.x);
        // Along an equal-trim quadratic, the farthest point from the nearer
        // leg is at the midpoint (trim * sin(turn) / 4).
        const double trim = (std::min)({max_trim, before / 3, after / 3, 4 * max_shortcut / sine});
        const Point start{corner.x - in.x * trim, corner.y - in.y * trim};
        const Point end{corner.x + out.x * trim, corner.y + out.y * trim};
        const double curvature = trim * std::hypot(out.x - in.x, out.y - in.y);
        // Include the midpoint so no chord cuts across the two halves of the bend.
        const int steps = 2 * int(std::ceil(std::sqrt(curvature / (4 * chord_error)) / 2));
        rounded.push_back(start);
        for (int step = 1; step < steps; ++step) {
            const double t = double(step) / steps, remaining = 1 - t;
            rounded.push_back({corner.x - in.x * trim * remaining * remaining + out.x * trim * t * t,
                corner.y - in.y * trim * remaining * remaining + out.y * trim * t * t});
        }
        rounded.push_back(end);
    }
    rounded.push_back(points.back());
    return rounded;
}

// Each segment is a capsule. Union the covered samples before blending, so
// round joins and crossings have exactly the same opacity as a single stroke.
template<class AddCoverage>
void rasterize_route_segment(Point from, Point to, MapRect clip, const AddCoverage& add) {
    constexpr double radius = route_outline_radius;
    if (!clip_map_segment({clip.left - radius, clip.top - radius, clip.right + radius, clip.bottom + radius},
            from, to)) return;
    const Point delta{to.x - from.x, to.y - from.y};
    const double length_squared = delta.x * delta.x + delta.y * delta.y;
    if (length_squared == 0) return;
    const double inverse_length_squared = 1 / length_squared;
    const int top = (std::max)(int(clip.top), int(std::floor((std::min)(from.y, to.y) - radius)));
    const int bottom = (std::min)(int(clip.bottom), int(std::ceil((std::max)(from.y, to.y) + radius)));
    for (int y = top; y < bottom; ++y) {
        double first = 0, last = 1;
        if (delta.y != 0) {
            const double a = (y - radius - from.y) / delta.y;
            const double b = (y + 1 + radius - from.y) / delta.y;
            first = std::clamp((std::min)(a, b), 0.0, 1.0);
            last = std::clamp((std::max)(a, b), 0.0, 1.0);
        }
        const double a = from.x + delta.x * first, b = from.x + delta.x * last;
        const int left = (std::max)(int(clip.left), int(std::floor((std::min)(a, b) - radius)));
        const int right = (std::min)(int(clip.right), int(std::ceil((std::max)(a, b) + radius)));
        for (int x = left; x < right; ++x) {
            RouteCoverage coverage;
            for (int sy = 0; sy < 4; ++sy) {
                for (int sx = 0; sx < 4; ++sx) {
                    const Point sample{x + (sx + 0.5) / 4 - from.x, y + (sy + 0.5) / 4 - from.y};
                    const double along = std::clamp((sample.x * delta.x + sample.y * delta.y) *
                        inverse_length_squared, 0.0, 1.0);
                    const double dx = sample.x - along * delta.x, dy = sample.y - along * delta.y;
                    const double distance_squared = dx * dx + dy * dy;
                    const auto bit = std::uint16_t(1u << (sy * 4 + sx));
                    if (distance_squared <= radius * radius) coverage.outline |= bit;
                    if (distance_squared <= route_core_radius * route_core_radius) coverage.core |= bit;
                }
            }
            if (coverage.outline) add(x, y, coverage);
        }
    }
}

inline std::uint32_t route_coverage_argb(RouteCoverage coverage, Rgb outline, Rgb core) {
    const auto covered = std::popcount(coverage.outline);
    if (!covered) return 0;
    const auto inside = std::popcount(coverage.core);
    const auto blend = [&](int dark, int light) {
        return std::uint32_t((dark * (covered - inside) + light * inside + covered / 2) / covered);
    };
    return (std::uint32_t((covered * 255 + 8) / 16) << 24) |
        (blend(outline.r, core.r) << 16) | (blend(outline.g, core.g) << 8) | blend(outline.b, core.b);
}

}
