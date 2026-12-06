#pragma once

#include "map/preview.hpp"

#include <algorithm>

namespace minimap {

inline constexpr double hud_radius_world = 2400;
inline constexpr double recenter_distance = 1000;
inline constexpr float dial_radius = 0.925f; // In units of half the HUD square.
inline constexpr int bezel_size = 256;
inline constexpr int arrow_size = 32;
inline constexpr Point hud_north{0, -1};

struct HudRotation {
    double cosine = 1, sine = 0;
    bool operator==(const HudRotation&) const = default;

    static constexpr HudRotation following(Point heading) { return {-heading.y, heading.x}; }

    // Both spaces use X right and Y down. World offsets here are north-up.
    constexpr Point to_world(Point screen) const {
        return {cosine * screen.x - sine * screen.y, sine * screen.x + cosine * screen.y};
    }

    constexpr Point to_screen(Point world) const {
        return {cosine * world.x + sine * world.y, -sine * world.x + cosine * world.y};
    }
};

inline Rgb sample_hud_raster(const Rgb* pixels, int size, Point source) {
    const double x = std::clamp(source.x, 0.0, double(size - 1));
    const double y = std::clamp(source.y, 0.0, double(size - 1));
    const int left = (std::min)(int(x), size - 2), top = (std::min)(int(y), size - 2);
    const int fx = int((x - left) * 256), fy = int((y - top) * 256);
    const auto* row = pixels + top * size + left;
    const auto blend = [&](auto channel) {
        const int a = row[0].*channel * (256 - fx) + row[1].*channel * fx;
        const int b = row[size].*channel * (256 - fx) + row[size + 1].*channel * fx;
        return static_cast<std::uint8_t>((a * (256 - fy) + b * fy + 32768) / 65536);
    };
    return {blend(&Rgb::r), blend(&Rgb::g), blend(&Rgb::b)};
}

struct HudLayout { Point center; float half; };
struct TextureWindow { Point center; float radius; };

struct HudDial {
    double scale = 1.0;
    // Keep the padding outside the rim fixed as the map face grows.
    constexpr double canvas_scale() const { return (1.0 - dial_radius) + dial_radius * scale; }
    constexpr double edge() const { return bezel_size / 2.0 * dial_radius * scale; }
    constexpr double terrain_window_scale() const { return canvas_scale() / scale; }
};

HudLayout hud_layout(int width, int height);
bool map_window(Region page, Vec3 player, TextureWindow& window);
Point heading_on_map(Vec3 forward);
Rgb hud_marker_pixel(Rgb background, Point heading, int x, int y, int size, double marker_scale = 1.0);
std::uint32_t bezel_pixel(int x, int y);
std::uint32_t hud_dial_pixel(Rgb map, int x, int y, int size, HudDial dial = {});
std::uint32_t hud_dial_pixel_256(Rgb map, int x, int y);
std::uint16_t hud_terrain_argb1555(Rgb map, int x, int y, int size = bezel_size, HudDial dial = {});
inline std::uint16_t hud_rgb555(Rgb map) {
    const auto channel = [](unsigned value) { return (value * 31 + 127) / 255; };
    return static_cast<std::uint16_t>((channel(map.r) << 10) | (channel(map.g) << 5) | channel(map.b));
}
std::uint16_t hud_bezel_argb4444(int x, int y, int size, HudDial dial = {});
std::uint16_t hud_argb4444(std::uint32_t argb, int x, int y);
std::uint32_t arrow_pixel(int x, int y);

} // namespace minimap
