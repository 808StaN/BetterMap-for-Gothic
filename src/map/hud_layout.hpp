#pragma once

#include "map/preview.hpp"

namespace minimap {

inline constexpr double hud_radius_world = 2400;
inline constexpr double recenter_distance = 1000;
inline constexpr float dial_radius = 0.925f; // In units of half the HUD square.
inline constexpr int bezel_size = 256;
inline constexpr int arrow_size = 32;

struct HudLayout { Point center; float half; };
struct TextureWindow { Point center; float radius; };

HudLayout hud_layout(int width, int height);
bool map_window(Region page, Vec3 player, TextureWindow& window);
Point heading_on_map(Vec3 forward);
Rgb hud_marker_pixel(Rgb background, Point heading, int x, int y, int size, double marker_scale = 1.0);
std::uint32_t bezel_pixel(int x, int y);
std::uint32_t hud_dial_pixel(Rgb map, int x, int y, int size);
std::uint32_t hud_dial_pixel_256(Rgb map, int x, int y);
std::uint16_t hud_terrain_argb1555(Rgb map, int x, int y);
std::uint16_t hud_bezel_argb4444(int x, int y, int size);
std::uint16_t hud_argb4444(std::uint32_t argb, int x, int y);
std::uint32_t arrow_pixel(int x, int y);

} // namespace minimap
