#include "map/hud_layout.hpp"

#include <algorithm>
#include <cmath>

namespace minimap {
namespace {

std::uint32_t argb(std::uint32_t rgb, double opacity) {
    auto alpha = static_cast<std::uint32_t>(std::clamp(opacity, 0.0, 1.0) * 255 + 0.5);
    return (alpha << 24) | rgb;
}

double edge_distance(Point a, Point b, Point p) {
    return ((b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x)) /
        std::hypot(b.x - a.x, b.y - a.y);
}

} // namespace

HudLayout hud_layout(int width, int height) {
    if (width <= 0 || height <= 0) return {};
    const auto side = std::min(width, height);
    const auto half = std::clamp(side * 0.112f, 35.0f, 150.0f);
    const auto inset = std::clamp(side * 0.024f, 8.0f, 30.0f);
    return {{double(width) - inset - half, double(inset) + half}, half};
}

bool map_window(Region page, Vec3 player, TextureWindow& window) {
    if (!std::isfinite(player.x) || !std::isfinite(player.z) || page.radius <= hud_radius_world) return false;
    // Leave half a texel at the texture edge for bilinear filtering.
    const double safe_radius = page.radius * (1.0 - 1.0 / Preview::size);
    if (std::abs(player.x - page.x) + hud_radius_world > safe_radius ||
        std::abs(player.z - page.z) + hud_radius_world > safe_radius) return false;
    window = {page.project(player, 1), static_cast<float>(hud_radius_world / (2 * page.radius))};
    return true;
}

Point heading_on_map(Vec3 forward) {
    const auto length = std::hypot(double(forward.x), double(forward.z));
    if (!std::isfinite(length) || length < 1e-6) return {};
    return {forward.x / length, -forward.z / length};
}

std::uint32_t bezel_pixel(int x, int y) {
    constexpr double half = bezel_size / 2.0;
    constexpr double edge = half * dial_radius;
    const auto dx = x + 0.5 - half, dy = y + 0.5 - half;
    const auto r = std::hypot(dx, dy);
    // Four engraved ticks, with the longer brass notch marking +Z.
    if (std::abs(dx) < 1.7 && dy < -(edge - 7) && dy > -(edge + 5)) return argb(0xd0b57d, 1);
    if (((std::abs(dx) < 1.4 && dy > edge - 4) || (std::abs(dy) < 1.4 && std::abs(dx) > edge - 4)) &&
        r < edge + 3) return argb(0xb39a69, 0.93);
    if (r < edge - 3.2) return 0;
    if (r < edge - 0.6) return argb(0x28251c, (r - edge + 3.2) / 2.2);
    if (r < edge + 1.6) return argb(dy < 0 ? 0xb69b67 : 0x8c744f, 0.95);
    if (r < edge + 3.7) return argb(0x26231a, 0.98);
    return argb(0x11110e, (edge + 7.7 - r) / 10.0);
}

std::uint32_t arrow_pixel(int x, int y) {
    const Point p{x + 0.5, y + 0.5};
    const Point tip{16, 2}, right{26, 27}, notch{16, 22}, left{6, 27};
    const double sides = std::min(edge_distance(tip, right, p), edge_distance(left, tip, p));
    const double tail = p.x < 16 ? edge_distance(notch, left, p) : edge_distance(right, notch, p);
    const double depth = std::min(sides, tail);
    return argb(depth < 1.65 ? 0x272017 : p.x < 16 ? 0xf6d598 : 0xc49b59, depth + 1.0);
}

} // namespace minimap
