#pragma once

#include "map/preview.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <compare>

namespace minimap {
inline constexpr int hud_tile_side = 3200;
inline constexpr double union_hud_radius_world = 3600;
inline constexpr int union_hud_terrain_size = 192;

struct TileKey {
    int x, z;
    auto operator<=>(const TileKey&) const = default;
};

inline TileKey hud_tile_at(double x, double z) {
    return {int(std::floor(x / hud_tile_side)), int(std::floor(z / hud_tile_side))};
}

inline Region hud_tile_region(TileKey key) {
    return {(key.x + 0.5) * hud_tile_side, (key.z + 0.5) * hud_tile_side, hud_tile_side / 2.0};
}

struct TileTap { int tile, local; double weight; };
inline constexpr double tile_texel_world = double(hud_tile_side) / Preview::size;

inline std::array<TileTap, 4> hud_filter_axis(double world_start) {
    // A HUD pixel spans exactly three source texels, or four with fractional edges.
    const double start = world_start / tile_texel_world;
    const int first = int(std::floor(start));
    const double fraction = start - first;
    const double weights[]{1 - fraction, 1, 1, fraction};
    std::array<TileTap, 4> taps{};
    for (int i = 0; i < 4; ++i) {
        const int index = first + i;
        const int tile = (index < 0 ? index - (Preview::size - 1) : index) / Preview::size;
        taps[i] = {tile, index - tile * Preview::size, weights[i]};
    }
    return taps;
}

template<class Fetch>
Rgb hud_filter_pixel(const std::array<TileTap, 4>& xs, const std::array<TileTap, 4>& zs, Fetch fetch) {
    double r{}, g{}, b{};
    for (const auto& z : zs) {
        for (const auto& x : xs) {
            const double area = x.weight * z.weight;
            if (area == 0) continue;
            const auto color = fetch(TileKey{x.tile, z.tile}, x.local, Preview::size - 1 - z.local);
            r += area * color.r;
            g += area * color.g;
            b += area * color.b;
        }
    }
    return {std::uint8_t(r / 9 + 0.5), std::uint8_t(g / 9 + 0.5), std::uint8_t(b / 9 + 0.5)};
}
}
