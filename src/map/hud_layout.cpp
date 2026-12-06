#include "map/hud_layout.hpp"

#include <algorithm>
#include <array>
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

std::uint32_t arrow_at(Point p) {
    const Point tip{16, 2}, right{26, 27}, notch{16, 22}, left{6, 27};
    const double sides = std::min(edge_distance(tip, right, p), edge_distance(left, tip, p));
    const double tail = p.x < 16 ? edge_distance(notch, left, p) : edge_distance(right, notch, p);
    const double depth = std::min(sides, tail);
    return argb(depth < 1.65 ? 0x272017 : p.x < 16 ? 0xf6d598 : 0xc49b59, depth + 1.0);
}

std::uint32_t bezel_at(double dx, double dy, double r) {
    constexpr double edge = bezel_size / 2.0 * dial_radius;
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

struct DialSample {
    double r{}, g{}, b{}, map_weight{}, opacity{};
    std::uint32_t compose(Rgb map) const {
        if (opacity == 0) return 0;
        const auto channel = [&](double rim, std::uint8_t base) {
            return std::uint32_t((rim + base * map_weight) / opacity + 0.5);
        };
        return argb((channel(r, map.r) << 16) | (channel(g, map.g) << 8) | channel(b, map.b), opacity);
    }
};

DialSample dial_sample(int x, int y, int size) {
    constexpr double half = bezel_size / 2.0;
    constexpr double edge = half * dial_radius;
    const double scale = double(bezel_size) / size;
    const double dx = (x + 0.5) * scale - half, dy = (y + 0.5) * scale - half;
    const auto r = std::hypot(dx, dy);
    if (r >= edge + 7.7) return {};
    const auto rim = bezel_at(dx, dy, r);
    const double a = (rim >> 24) / 255.0;
    const double m = std::clamp((edge + 1.0 - r) / scale + 0.5, 0.0, 1.0) * (1 - a);
    return {((rim >> 16) & 255) * a, ((rim >> 8) & 255) * a, (rim & 255) * a, m, a + m};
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

Rgb hud_marker_pixel(Rgb background, Point heading, int x, int y, int size, double marker_scale) {
    const double scale = 128.0 / (0.85 * size * marker_scale);
    const double dx = (x + 0.5 - size / 2.0) * scale, dy = (y + 0.5 - size / 2.0) * scale;
    if ((heading.x == 0 && heading.y == 0) || std::abs(dx) >= 18 || std::abs(dy) >= 18) return background;

    unsigned alpha{}, r{}, g{}, b{};
    for (double sy : {-0.25, 0.25}) {
        for (double sx : {-0.25, 0.25}) {
            const double px = dx + sx * scale, py = dy + sy * scale;
            const auto arrow = arrow_at({16 - px * heading.y + py * heading.x,
                16 - px * heading.x - py * heading.y});
            const auto a = arrow >> 24;
            alpha += a;
            r += ((arrow >> 16) & 255) * a;
            g += ((arrow >> 8) & 255) * a;
            b += (arrow & 255) * a;
        }
    }
    constexpr unsigned max_alpha = 4 * 255;
    const auto blend = [&](std::uint8_t channel, unsigned samples) {
        return static_cast<std::uint8_t>((channel * (max_alpha - alpha) + samples + max_alpha / 2) / max_alpha);
    };
    return {blend(background.r, r), blend(background.g, g), blend(background.b, b)};
}

std::uint32_t bezel_pixel(int x, int y) {
    constexpr double half = bezel_size / 2.0;
    const auto dx = x + 0.5 - half, dy = y + 0.5 - half;
    return bezel_at(dx, dy, std::hypot(dx, dy));
}

std::uint32_t hud_dial_pixel(Rgb map, int x, int y, int size) {
    return dial_sample(x, y, size).compose(map);
}

std::uint32_t hud_dial_pixel_256(Rgb map, int x, int y) {
    static std::array<DialSample, 256 * 256> dial;
    static const bool initialized = [] {
        // Average premultiplied samples so the transparent edge keeps its color.
        for (int y = 0; y < 256; ++y) {
            for (int x = 0; x < 256; ++x) {
                auto& cell = dial[y * 256 + x];
                for (int j = 0; j < 2; ++j) {
                    for (int i = 0; i < 2; ++i) {
                        const auto s = dial_sample(2 * x + i, 2 * y + j, 512);
                        cell.r += s.r * 0.25; cell.g += s.g * 0.25; cell.b += s.b * 0.25;
                        cell.map_weight += s.map_weight * 0.25;
                        cell.opacity += s.opacity * 0.25;
                    }
                }
            }
        }
        return true;
    }();
    (void)initialized;
    return dial[y * 256 + x].compose(map);
}

std::uint16_t hud_terrain_argb1555(Rgb map, int x, int y) {
    constexpr double half = bezel_size / 2.0;
    constexpr double edge = half * dial_radius + 1.6;
    const double dx = x + 0.5 - half, dy = y + 0.5 - half;
    // Hide the terrain cutoff underneath the opaque part of the bezel.
    const unsigned alpha = dx * dx + dy * dy < edge * edge ? 0x8000 : 0;
    const auto channel = [](unsigned value) { return (value * 31 + 127) / 255; };
    return static_cast<std::uint16_t>(alpha | (channel(map.r) << 10) | (channel(map.g) << 5) | channel(map.b));
}

std::uint16_t hud_bezel_argb4444(int x, int y, int size) {
    constexpr double half = bezel_size / 2.0;
    constexpr double edge = half * dial_radius;
    const double scale = double(bezel_size) / size;
    const double dx = (x + 0.5) * scale - half, dy = (y + 0.5) * scale - half;
    const double inner = edge - 7 - scale, outer = edge + 7.7 + scale;
    const double distance_squared = dx * dx + dy * dy;
    if (distance_squared < inner * inner || distance_squared > outer * outer) return 0;

    // Average coverage before quantizing, weighting colors by their alpha so
    // transparent samples do not darken the anti-aliased edge.
    unsigned alpha{}, r{}, g{}, b{};
    for (double sy : {-0.25, 0.25}) {
        for (double sx : {-0.25, 0.25}) {
            const double px = dx + sx * scale, py = dy + sy * scale;
            const auto pixel = bezel_at(px, py, std::hypot(px, py));
            const auto a = pixel >> 24;
            alpha += a;
            r += ((pixel >> 16) & 255) * a;
            g += ((pixel >> 8) & 255) * a;
            b += (pixel & 255) * a;
        }
    }
    const auto opacity = (alpha + 34) / 68;
    if (!opacity) return 0;
    const auto channel = [alpha](unsigned weighted) {
        const auto step = 17 * alpha;
        return (weighted + step / 2) / step;
    };
    return static_cast<std::uint16_t>((opacity << 12) | (channel(r) << 8) | (channel(g) << 4) | channel(b));
}

std::uint16_t hud_argb4444(std::uint32_t pixel, int x, int y) {
    constexpr unsigned bayer[4][4]{{0, 8, 2, 10}, {12, 4, 14, 6}, {3, 11, 1, 9}, {15, 7, 13, 5}};
    const unsigned threshold = bayer[y & 3][x & 3];
    const auto alpha = ((pixel >> 24) + 8) / 17;
    if (!alpha) return 0;
    const auto channel = [&](int shift) {
        const unsigned value = (pixel >> shift) & 255;
        return value / 17 + (32 * (value % 17) > (2 * threshold + 1) * 17);
    };
    return static_cast<std::uint16_t>((alpha << 12) | (channel(16) << 8) | (channel(8) << 4) | channel(0));
}

std::uint32_t arrow_pixel(int x, int y) {
    return arrow_at({x + 0.5, y + 0.5});
}

} // namespace minimap
