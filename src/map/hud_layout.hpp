#pragma once

#include "map/preview.hpp"

namespace minimap {

inline constexpr double hud_radius_world = 2400;
inline constexpr double recenter_distance = 1000;
inline constexpr float dial_radius = 0.925f; // In units of half the HUD square.
inline constexpr int bezel_size = 256;
inline constexpr int arrow_size = 32;
inline constexpr int arrow_texture_size = 128;
inline constexpr double arrow_tip_uv = 2.0 / arrow_size;
inline constexpr int destination_pin_scale = 2;
inline constexpr int destination_pin_texture_size = 64 * destination_pin_scale;
inline constexpr double destination_pin_canvas = 28.0;
inline constexpr double destination_pin_tip_inset = 1.0; // From the bottom of the canvas.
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

struct HudLayout { Point center; float half; };
struct TextureWindow { Point center; float radius; };

struct HudPinPlacement { Point tip; HudRotation outward; double edge_weight; };

// Coordinates are offsets from the center of the dial.
HudPinPlacement hud_pin_placement(Point target, double edge, double canvas) noexcept;
bool clip_hud_segment(Point& from, Point& to, double radius) noexcept;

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
std::uint32_t arrow_texture_pixel(int x, int y, int size, double screen_size, bool white = false);
std::uint32_t destination_pin_texture_pixel(int x, int y);

} // namespace minimap
