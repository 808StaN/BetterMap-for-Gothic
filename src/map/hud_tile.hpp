#pragma once

#include "map/preview.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <compare>
#include <limits>

namespace minimap {
inline constexpr int hud_tile_side = 3200;
inline constexpr double union_hud_radius_world = 3600;
inline constexpr double hud_min_zoom_percent = 25;
inline constexpr double hud_default_zoom_percent = 100;
inline constexpr double hud_max_zoom_percent = 250;
inline constexpr double hud_detail_zoom_percent = 175;
inline constexpr double hud_full_detail_zoom_percent = 215;
inline constexpr int hud_tile_cache_radius = 6;

inline unsigned hud_fade_weight(std::uint64_t elapsed, std::uint64_t duration) {
    if (elapsed >= duration) return 255;
    const double t = double(elapsed) / double(duration);
    return unsigned(255 * t * t * (3 - 2 * t) + 0.5);
}

inline Rgb hud_mix_rgb(Rgb from, Rgb to, unsigned weight) {
    if (weight == 0) return from;
    if (weight == 255) return to;
    const auto channel = [weight](unsigned a, unsigned b) {
        return std::uint8_t((a * (255 - weight) + b * weight + 127) / 255);
    };
    return {channel(from.r, to.r), channel(from.g, to.g), channel(from.b, to.b)};
}

inline Texel hud_mix_overlay(Texel from, Texel to, unsigned weight) {
    const unsigned a = from.alpha * (255 - weight), b = to.alpha * weight;
    const unsigned alpha = (a + b + 127) / 255;
    if (!alpha) return {};
    return {hud_mix_rgb(from.color, to.color, (b * 255 + (a + b) / 2) / (a + b)), std::uint8_t(alpha)};
}

constexpr double hud_world_radius(double zoom_percent) {
    return union_hud_radius_world * (hud_default_zoom_percent / zoom_percent);
}

inline double hud_zoom_after_hold(double zoom_percent, int direction, double seconds) {
    // Holding for one second doubles or halves the zoom, at any starting level.
    return std::clamp(zoom_percent * std::exp2(direction * seconds), hud_min_zoom_percent, hud_max_zoom_percent);
}

constexpr double legacy_hud_zoom_percent(int saved_level) {
    constexpr std::array radius_scales{1.953125, 1.5625, 1.25, 1.0, 0.8, 0.64, 0.512};
    // The seven-level version extended the original saved range (0–4) to -1–5.
    return saved_level >= -1 && saved_level <= 5 ?
        hud_default_zoom_percent / radius_scales[saved_level + 1] : hud_default_zoom_percent;
}

struct TileKey {
    int x, z;
    auto operator<=>(const TileKey&) const = default;
};

inline TileKey hud_tile_at(double x, double z) {
    return {int(std::floor(x / hud_tile_side)), int(std::floor(z / hud_tile_side))};
}

struct HudTileBounds { TileKey first, last; };

inline HudTileBounds hud_tile_bounds(Vec3 position, double reach) {
    return {hud_tile_at(position.x - reach, position.z - reach),
        hud_tile_at(position.x + reach, position.z + reach)};
}

inline Region hud_tile_region(TileKey key) {
    return {(key.x + 0.5) * hud_tile_side, (key.z + 0.5) * hud_tile_side, hud_tile_side / 2.0};
}

inline double hud_distance_to_tile(Vec3 position, TileKey key) {
    const auto region = hud_tile_region(key);
    return (std::max)({0.0, std::abs(region.x - position.x) - region.radius,
        std::abs(region.z - position.z) - region.radius});
}

struct TileTap { int tile, local; double weight; };
inline constexpr double tile_texel_world = double(hud_tile_side) / Preview::size;

// Keep at least a one-texel reconstruction footprint when enlarging the map.
inline constexpr double hud_filter_scale = 0.8;
constexpr double hud_filter_radius(double world_step, int tile_size = Preview::size) {
    return (std::max)(1.0, hud_filter_scale * world_step * tile_size / hud_tile_side);
}

template<int Radius, int TileSize = Preview::size>
std::array<TileTap, 2 * Radius + 1> hud_filter_axis(double world_center, double radius = Radius) {
    // Integrate a triangular kernel over each source texel. The weights change
    // smoothly as the HUD moves, including across world tile boundaries.
    const double center = world_center * TileSize / hud_tile_side;
    const int first = int(std::floor(center - radius));
    const auto integral = [radius](double offset) {
        const double tail = std::clamp(1 - std::abs(offset) / radius, 0.0, 1.0);
        const double area = 0.5 * tail * tail;
        return offset < 0 ? area : 1 - area;
    };
    std::array<TileTap, 2 * Radius + 1> taps{};
    double previous = integral(first - center);
    std::size_t count{};
    for (int i = 0; i < int(taps.size()); ++i) {
        const int index = first + i;
        const double next = integral(index + 1 - center);
        if (next > previous) {
            const int tile = (index < 0 ? index - (TileSize - 1) : index) / TileSize;
            taps[count++] = {tile, index - tile * TileSize, next - previous};
        }
        if (next == 1) break;
        previous = next;
    }
    return taps;
}

template<int TileSize = Preview::size, std::size_t Count, class Fetch>
Rgb hud_filter_pixel(const std::array<TileTap, Count>& xs, const std::array<TileTap, Count>& zs, Fetch fetch) {
    double r{}, g{}, b{};
    for (const auto& z : zs) {
        for (const auto& x : xs) {
            const double area = x.weight * z.weight;
            if (area == 0) continue;
            const auto color = fetch(TileKey{x.tile, z.tile}, x.local, TileSize - 1 - z.local);
            r += area * color.r;
            g += area * color.g;
            b += area * color.b;
        }
    }
    return {std::uint8_t(r + 0.5), std::uint8_t(g + 0.5), std::uint8_t(b + 0.5)};
}

// The triangular kernel is separable. Keep unrounded horizontal results for
// the source rows in the current vertical footprint, reusing them as it moves.
template<int Size, std::size_t Count, int TileSize = Preview::size>
class HudRowFilter {
    using Channels = std::array<double, 3>;
    using Row = std::array<Channels, Size>;
    std::array<Row, Count> rows;
    std::array<int, Count> source_rows;

public:
    HudRowFilter() { source_rows.fill((std::numeric_limits<int>::min)()); }

    template<class Fetch>
    const Row& horizontal(const std::array<std::array<TileTap, Count>, Size>& xs, TileTap z, Fetch fetch) {
        const int source = z.tile * TileSize + z.local;
        const int count = static_cast<int>(Count);
        const int slot = (source % count + count) % count;
        auto& row = rows[slot];
        if (source_rows[slot] == source) return row;
        source_rows[slot] = source;
        for (int x = 0; x < Size; ++x) {
            Channels sum{};
            for (const auto& tap : xs[x]) {
                if (tap.weight == 0) break;
                const auto color = fetch(TileKey{tap.tile, z.tile}, tap.local, TileSize - 1 - z.local);
                sum[0] += tap.weight * color.r;
                sum[1] += tap.weight * color.g;
                sum[2] += tap.weight * color.b;
            }
            row[x] = sum;
        }
        return row;
    }

    template<class Fetch>
    auto prepare(const std::array<std::array<TileTap, Count>, Size>& xs,
            const std::array<TileTap, Count>& zs, Fetch fetch) {
        std::array<const Row*, Count> active{};
        for (std::size_t i = 0; i < Count; ++i) {
            if (zs[i].weight == 0) break;
            active[i] = &horizontal(xs, zs[i], fetch);
        }
        return active;
    }

    static Rgb pixel(const std::array<const Row*, Count>& active, const std::array<TileTap, Count>& zs, int x) {
        Channels sum{};
        for (std::size_t i = 0; i < Count; ++i) {
            if (!active[i]) break;
            const auto& color = (*active[i])[x];
            sum[0] += zs[i].weight * color[0];
            sum[1] += zs[i].weight * color[1];
            sum[2] += zs[i].weight * color[2];
        }
        return {std::uint8_t(sum[0] + 0.5), std::uint8_t(sum[1] + 0.5), std::uint8_t(sum[2] + 0.5)};
    }
};
}
