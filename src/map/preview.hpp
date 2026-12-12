#pragma once

#include "map/texture.hpp"

#include <cstddef>
#include <cstdint>
#include <optional>
#include <utility>
#include <vector>

namespace minimap {

struct Vec3 { float x, y, z; };
struct Point { double x, y; };
struct MapVertex { Vec3 position; Point uv; };
inline constexpr Rgb map_background{24, 24, 24};

// Old RGB caches baked the empty terrain color directly into their pixels.
inline void normalize_cached_background(std::vector<Rgb>& pixels) {
    for (auto& pixel : pixels)
        if (pixel == Rgb{25, 27, 24} || pixel == Rgb{25, 26, 28}) pixel = map_background;
}

// ZenGin uses Y as elevation. This diagnostic orientation is +Z up, +X right.
struct Region {
    double x, z, radius;
    bool overlaps(double min_x, double min_z, double max_x, double max_z) const;
    Point project(Vec3 point, int size) const;
};

class InteriorPlan;

class Preview {
public:
    static constexpr int size = 256;
    static constexpr int detail_size = 512;
    explicit Preview(Region region, const InteriorPlan* interior = nullptr, bool detailed = false);
    Preview(Region region, int side);
    Preview(Region region, const InteriorPlan* interior, int side);
    unsigned texture_side(std::span<const MapVertex> points, bool detailed) const;
    static constexpr float interior_below_floor = 95;
    static constexpr float interior_above_floor = 53;
    static constexpr float prop_floor_tolerance = 45;
    static constexpr float prop_max_height = 220;
    void add(Vec3 a, Vec3 b, Vec3 c, Rgb color);
    void add_surface(MapVertex a, MapVertex b, MapVertex c, Rgb fallback,
        const Texture* texture, bool cutout, bool occlude = false, std::optional<float> prop_base = {});
    void mark_origin(Vec3 forward);
    std::vector<std::uint8_t> bmp() const;
    std::size_t coverage() const { return coverage_; }
    std::size_t textured_coverage() const { return textured_coverage_; }
    Rgb pixel(int x, int y) const { return pixels_[y * side_ + x]; }
    // A completed HUD tile only needs colors; rasterization data stays in Preview.
    std::vector<Rgb> take_pixels() && noexcept { return std::move(pixels_); }
    // Coverage comes from rasterization, independent of the surface color.
    std::vector<Texel> overlay_pixels() const;

private:
    void rasterize(MapVertex a, MapVertex b, MapVertex c, Rgb color,
        const Texture* texture, bool cutout, double shade, bool occlude = false, std::optional<float> prop_base = {});
    Region region_;
    int side_;
    std::vector<Rgb> pixels_;
    std::vector<double> height_;
    std::vector<float> floor_;
    std::vector<std::uint8_t> textured_;
    std::size_t coverage_{}, textured_coverage_{};
};

} // namespace minimap
