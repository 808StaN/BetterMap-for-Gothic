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

constexpr std::uint32_t arrow_outline = 0x272017;
constexpr std::uint32_t cursor_outline = 0x252525;

std::uint32_t arrow_at(Point p, double feather = 1.0, bool white = false) {
    constexpr Point tip{16, arrow_size * arrow_tip_uv}, right{26, 27}, notch{16, 22};
    constexpr double width = right.x - tip.x, side_height = right.y - tip.y, tail_height = right.y - notch.y;
    static const double side_normalize = 1 / std::hypot(width, side_height);
    static const double tail_normalize = 1 / std::hypot(width, tail_height);
    const double across = std::abs(p.x - tip.x);
    const double side = (width * (p.y - tip.y) - side_height * across) * side_normalize;
    const double tail = (width * (notch.y - p.y) + tail_height * across) * tail_normalize;
    const double depth = std::min(side, tail);
    auto color = white ? cursor_outline : arrow_outline;
    if (depth >= 1.65)
        color = p.x < 16 ? (white ? 0xffffffu : 0xf6d598u) : (white ? 0xe9e9e9u : 0xc49b59u);
    return argb(color, (depth + 0.5) / feather + 0.5);
}

constexpr std::uint32_t pin_outline = 0x2d2119;

std::uint32_t destination_pin_at(Point p) {
    const double across = std::abs(p.x);
    // Broad shield shoulders, a shallow crest, and a taper into the metal point.
    const double head_depth = std::min({9.0 - across, (p.y + 26.0 - 0.30 * across) / 1.04,
        (-7.5 - p.y - 0.95 * across) / 1.38});
    if (head_depth >= 0) {
        const bool lit = p.x < 0;
        const double stone = across / 4.7 + std::abs(p.y + 18.0) / 5.2;
        if (head_depth < 0.85) return 0xff000000 | pin_outline;
        if (head_depth < 2.0) return lit ? 0xffd5af6c : 0xff906339;
        if (stone < 1.0) {
            if (stone > 0.78) return 0xff523024;
            if (p.y < -18.0) return lit ? 0xffb25845 : 0xff863b31;
            return lit ? 0xff913c30 : 0xff622a25;
        }
        return lit ? 0xffab7e48 : 0xff76502e;
    }

    if (p.y < -16.0 || p.y > 0 || across > -0.24 * p.y) return pin_outline;
    if (-0.24 * p.y - across < 0.70) return 0xff000000 | pin_outline;
    return p.x < 0 ? 0xffbdad88 : 0xff79684f;
}

template<class Sample>
std::uint32_t sample_marker(const Sample& sample, std::uint32_t transparent_color) {
    constexpr double offsets[]{-0.375, -0.125, 0.125, 0.375};
    unsigned alpha{}, r{}, g{}, b{};
    for (double sy : offsets) {
        for (double sx : offsets) {
            const auto pixel = sample(sx, sy);
            const auto opacity = pixel >> 24;
            alpha += opacity;
            r += ((pixel >> 16) & 255) * opacity;
            g += ((pixel >> 8) & 255) * opacity;
            b += (pixel & 255) * opacity;
        }
    }
    // Keep the outline color just outside the silhouette for bilinear sampling.
    if (!alpha) return transparent_color;
    const auto channel = [alpha](unsigned weighted) { return (weighted + alpha / 2) / alpha; };
    return (((alpha + 8) / 16) << 24) | (channel(r) << 16) | (channel(g) << 8) | channel(b);
}

std::uint32_t bezel_at(double dx, double dy, double r, double edge) {
    // Use the same brass tick along each of the four compass axes.
    const auto [across, along] = std::minmax({std::abs(dx), std::abs(dy)});
    if (across < 1.7 && along > edge - 7 && along < edge + 5) return argb(0xd0b57d, 1);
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

DialSample dial_sample(int x, int y, int size, HudDial dial = {}) {
    const double edge = dial.edge();
    const double scale = bezel_size * dial.canvas_scale() / size;
    const double dx = (x + 0.5 - size / 2.0) * scale, dy = (y + 0.5 - size / 2.0) * scale;
    const auto r = std::hypot(dx, dy);
    if (r >= edge + 7.7) return {};
    const auto rim = bezel_at(dx, dy, r, edge);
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

HudPinPlacement hud_pin_placement(Point target, double edge, double canvas) noexcept {
    const double distance = std::hypot(target.x, target.y);
    if (distance == 0) return {target, {}, 0};
    const double limit = (std::max)(0.0, edge - 2);
    const double scale = (std::min)(1.0, limit / distance);
    // The upright pin can overhang the rim when approaching it from below.
    const double weight = std::clamp((distance - limit + canvas) / (canvas * 0.35), 0.0, 1.0);
    return {{target.x * scale, target.y * scale}, {target.y / distance, target.x / distance}, weight};
}

bool clip_hud_segment(Point& from, Point& to, double radius) noexcept {
    if (radius <= 0 ||
            (from.x < -radius && to.x < -radius) || (from.x > radius && to.x > radius) ||
            (from.y < -radius && to.y < -radius) || (from.y > radius && to.y > radius)) return false;
    const double length = std::hypot(to.x - from.x, to.y - from.y);
    if (length == 0) return false;
    const Point direction{(to.x - from.x) / length, (to.y - from.y) / length};
    const double cross = from.x * direction.y - from.y * direction.x;
    if (std::abs(cross) >= radius) return false;
    const double center = -from.x * direction.x - from.y * direction.y;
    const double reach = std::sqrt(radius * radius - cross * cross);
    const double first = (std::max)(0.0, center - reach);
    const double last = (std::min)(length, center + reach);
    if (last <= first) return false;
    if (last < length) to = {from.x + last * direction.x, from.y + last * direction.y};
    if (first > 0) from = {from.x + first * direction.x, from.y + first * direction.y};
    return true;
}

std::uint32_t bezel_pixel(int x, int y) {
    constexpr double half = bezel_size / 2.0;
    const auto dx = x + 0.5 - half, dy = y + 0.5 - half;
    return bezel_at(dx, dy, std::hypot(dx, dy), HudDial{}.edge());
}

std::uint32_t hud_dial_pixel(Rgb map, int x, int y, int size, HudDial dial) {
    return dial_sample(x, y, size, dial).compose(map);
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

std::uint16_t hud_terrain_argb1555(Rgb map, int x, int y, int size, HudDial dial) {
    const double edge = (dial.edge() + 1.6) * size / (bezel_size * dial.canvas_scale());
    const double dx = x + 0.5 - size / 2.0, dy = y + 0.5 - size / 2.0;
    // Hide the terrain cutoff underneath the opaque part of the bezel.
    const unsigned alpha = dx * dx + dy * dy < edge * edge ? 0x8000 : 0;
    return static_cast<std::uint16_t>(alpha | hud_rgb555(map));
}

std::uint16_t hud_bezel_argb4444(int x, int y, int size, HudDial dial) {
    const double edge = dial.edge();
    const double scale = bezel_size * dial.canvas_scale() / size;
    const double dx = (x + 0.5 - size / 2.0) * scale, dy = (y + 0.5 - size / 2.0) * scale;
    const double inner = edge - 7 - scale, outer = edge + 7.7 + scale;
    const double distance_squared = dx * dx + dy * dy;
    if (distance_squared < inner * inner || distance_squared > outer * outer) return 0;

    // Average coverage before quantizing, weighting colors by their alpha so
    // transparent samples do not darken the anti-aliased edge.
    unsigned alpha{}, r{}, g{}, b{};
    for (double sy : {-0.25, 0.25}) {
        for (double sx : {-0.25, 0.25}) {
            const double px = dx + sx * scale, py = dy + sy * scale;
            const auto pixel = bezel_at(px, py, std::hypot(px, py), edge);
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

std::uint32_t arrow_texture_pixel(int x, int y, int size, double screen_size, bool white) {
    const double texel = double(arrow_size) / size;
    // At small HUD sizes, cover one screen pixel rather than letting bilinear
    // filtering pick a tiny patch of the much larger texture.
    const double footprint = std::max(texel, arrow_size / std::max(1.0, screen_size));
    return sample_marker([&](double sx, double sy) {
        return arrow_at({(x + 0.5) * texel + sx * footprint,
            (y + 0.5) * texel + sy * footprint}, footprint / 4, white);
    }, white ? cursor_outline : arrow_outline);
}

std::uint32_t destination_pin_texture_pixel(int x, int y) {
    constexpr double texel = destination_pin_canvas / destination_pin_texture_size;
    const Point center{(x + 0.5) * texel - destination_pin_canvas / 2,
        (y + 0.5) * texel - destination_pin_canvas + destination_pin_tip_inset};
    return sample_marker([&](double sx, double sy) {
        // Sample one screen pixel's footprint in the unscaled pin geometry.
        return destination_pin_at({center.x + sx / destination_pin_scale, center.y + sy / destination_pin_scale});
    }, pin_outline);
}

} // namespace minimap
