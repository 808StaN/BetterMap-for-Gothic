#pragma once

#include "engine/world_archive.hpp"

#include <limits>
#include <vector>

namespace BETTERMAP_ENGINE_NAMESPACE {
// Temporary top-down survey in X/Z, in Gothic centimetres.
class OceanCrop {
    static constexpr int side = 256;
    static constexpr float dry = -std::numeric_limits<float>::infinity();
    WorldGeometry world;
    std::vector<float> water;
    std::vector<unsigned char> land;
    int wet{}, budget = side * side * 64;
    float left, right, south, north;

    double x(float v) const { return (double(v) - world.low.x) * side / (world.high.x - world.low.x); }
    double z(float v) const { return (double(v) - world.low.z) * side / (world.high.z - world.low.z); }
    static int cell(double v) { return int(std::clamp(v, 0., double(side - 1))); }

    void mark(int i, int j, float px, float pz) {
        land[j * side + i] = 1;
        left = (std::min)(left, px);
        right = (std::max)(right, px);
        south = (std::min)(south, pz);
        north = (std::max)(north, pz);
    }

    bool raster(minimap::Vec3 a, minimap::Vec3 b, minimap::Vec3 c, bool is_water) {
        const double ax = x(a.x), bx = x(b.x), cx = x(c.x);
        const double az = z(a.z), bz = z(b.z), cz = z(c.z);
        const double det = (bx - ax) * (cz - az) - (cx - ax) * (bz - az);
        if (!std::isfinite(det) || !std::isfinite(a.y) || !std::isfinite(b.y) || !std::isfinite(c.y)) return false;
        if (std::abs(det) < 1e-9) return true;
        const int x0 = cell((std::min)({ax, bx, cx})), x1 = cell((std::max)({ax, bx, cx}));
        const int z0 = cell((std::min)({az, bz, cz})), z1 = cell((std::max)({az, bz, cz}));
        budget -= (x1 - x0 + 1) * (z1 - z0 + 1);
        if (budget < 0) return false;
        // A small exposed island can fall between all cell centres. Sample
        // inside the face, not at a lone vertex on the rim of the seabed.
        if (!is_water && x1 - x0 <= 1 && z1 - z0 <= 1) {
            include({(a.x + b.x + c.x) / 3, (a.y + b.y + c.y) / 3, (a.z + b.z + c.z) / 3});
            return true;
        }
        for (int j = z0; j <= z1; ++j) {
            for (int i = x0; i <= x1; ++i) {
                const double dx = i + .5 - ax, dz = j + .5 - az;
                const double u = (dx * (cz - az) - dz * (cx - ax)) / det;
                const double v = (dz * (bx - ax) - dx * (bz - az)) / det;
                if (u < -1e-8 || v < -1e-8 || u + v > 1.00000001) continue;
                auto& height = water[j * side + i];
                const float y = float(a.y + u * (b.y - a.y) + v * (c.y - a.y));
                if (is_water) {
                    if (height == dry) ++wet;
                    height = (std::max)(height, y);
                } else if (y > height) {
                    mark(i, j, float(a.x + u * (b.x - a.x) + v * (c.x - a.x)),
                        float(a.z + u * (b.z - a.z) + v * (c.z - a.z)));
                }
            }
        }
        return true;
    }

    // Only trim sides reached by a substantial body of open water. An
    // inland lake or a narrow river must not cause unrelated edges to move.
    struct Edges { bool west{}, east{}, south{}, north{}; };
    Edges ocean_edges() const {
        Edges edges;
        auto seen = land;
        std::vector<int> queue;
        const auto push = [&](int id) {
            if (seen[id] || water[id] == dry) return;
            seen[id] = 1;
            queue.push_back(id);
        };
        for (int id = 0; id < side * side; ++id) {
            if (seen[id] || water[id] == dry) continue;
            queue.clear();
            push(id);
            // Count parallel strips instead of relying on one fixed rim.
            constexpr int rim = side / 16;
            std::array<int, rim> west{}, east{}, low{}, high{};
            for (std::size_t n = 0; n < queue.size(); ++n) {
                const int k = queue[n], i = k % side, j = k / side;
                if (i > 0) push(k - 1);
                if (i + 1 < side) push(k + 1);
                if (j > 0) push(k - side);
                if (j + 1 < side) push(k + side);
                if (i < rim) ++west[i];
                if (i >= side - rim) ++east[side - 1 - i];
                if (j < rim) ++low[j];
                if (j >= side - rim) ++high[side - 1 - j];
            }
            if (queue.size() < side * side / 10) continue;
            const auto open = [](const auto& strips) {
                int run = 0;
                for (int count : strips) {
                    run = count >= side / 10 ? run + 1 : 0;
                    if (run >= 3) return true;
                }
                return false;
            };
            edges.west |= open(west);
            edges.east |= open(east);
            edges.south |= open(low);
            edges.north |= open(high);
        }
        return edges;
    }

public:
    explicit OceanCrop(WorldGeometry geometry)
        : world(geometry), water(side * side, dry), land(side * side), left(world.high.x), right(world.low.x),
          south(world.high.z), north(world.low.z) {}

    bool add_water(minimap::Vec3 a, minimap::Vec3 b, minimap::Vec3 c) { return raster(a, b, c, true); }
    bool add_land(minimap::Vec3 a, minimap::Vec3 b, minimap::Vec3 c) { return raster(a, b, c, false); }

    bool substantial_water() const { return wet >= side * side / 5 && budget >= 0; }

    void include(minimap::Vec3 p) {
        if (!std::isfinite(p.x) || !std::isfinite(p.z) || !std::isfinite(p.y)) {
            budget = -1;
            return;
        }
        const int i = cell(x(p.x)), j = cell(z(p.z));
        if (p.y > water[j * side + i]) mark(i, j, p.x, p.z);
    }

    bool has_land() const { return right > left && north > south; }

    WorldGeometry result() const {
        if (!substantial_water() || !has_land()) return world;
        auto out = world;
        const auto edges = ocean_edges();
        constexpr float margin = 15000.f, threshold = 20000.f;
        if (edges.west && left - world.low.x > threshold) out.low.x = left - margin;
        if (edges.east && world.high.x - right > threshold) out.high.x = right + margin;
        if (edges.south && south - world.low.z > threshold) out.low.z = south - margin;
        if (edges.north && world.high.z - north > threshold) out.high.z = north + margin;
        return out.valid() ? out : world;
    }
};

// Increasing base detail by a whole level can consume all the savings.
// Prefer the sharpest cropped overview that still reduces the atlas size.
inline int cropped_level(const WorldGeometry& original, const WorldGeometry& cropped) {
    const auto count = [](const WorldGeometry& g, int level) {
        return minimap::WorldMapPyramid(g.bounds(), level).tile_count();
    };
    const int limit = original.level();
    int level = cropped.level();
    if (level < limit) {
        const int old_count = count(original, limit);
        while (level < limit && count(cropped, level) * 4 > old_count * 3) ++level;
    }
    return level;
}
}
