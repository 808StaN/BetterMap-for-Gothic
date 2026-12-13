#pragma once

#include "map/hud_tile.hpp"

#include <optional>
#include <span>

namespace minimap {

struct MapRect {
    double left, top, right, bottom;

    double width() const { return right - left; }
    double height() const { return bottom - top; }
    bool contains(Point point) const {
        return point.x >= left && point.x < right && point.y >= top && point.y < bottom;
    }
};

inline bool clip_map_segment(MapRect rect, Point& from, Point& to) {
    const Point delta{to.x - from.x, to.y - from.y};
    double first = 0, last = 1;
    const auto clip_edge = [&](double direction, double offset) {
        if (direction == 0) return offset >= 0;
        const auto limit = offset / direction;
        if (direction < 0) first = (std::max)(first, limit);
        else last = (std::min)(last, limit);
        return first <= last;
    };
    if (!clip_edge(-delta.x, from.x - rect.left) || !clip_edge(delta.x, rect.right - from.x) ||
        !clip_edge(-delta.y, from.y - rect.top) || !clip_edge(delta.y, rect.bottom - from.y)) return false;
    to = {from.x + last * delta.x, from.y + last * delta.y};
    from = {from.x + first * delta.x, from.y + first * delta.y};
    return true;
}

inline double world_map_tile_side(int level) { return std::ldexp(double(hud_tile_side), level); }
inline constexpr int world_map_previous_finest_level = -3;
inline constexpr int world_map_local_finest_level = -4;

inline double world_map_max_zoom(double fit_scale, int overview_level) {
    const double sample_limit = 1.5 * Preview::detail_size /
        (world_map_tile_side(world_map_previous_finest_level) * fit_scale);
    return (std::max)(1.0, (std::min)(sample_limit, std::ldexp(8.0, overview_level)));
}

inline int world_map_detail_level(double pixels_per_unit, double viewport_span, int overview_level, int finest_level,
        std::optional<int> previous = {}) {
    // Keep texels near screen size while limiting the number of visible tiles
    // at high display resolutions. Negative levels split the usual HUD tiles.
    const double pixels_per_tile = (std::max)(320.0, viewport_span / 4);
    const auto exact = std::log2(pixels_per_tile / (pixels_per_unit * hud_tile_side));
    if (previous && *previous >= finest_level && *previous <= overview_level && std::abs(exact - *previous) <= 0.56)
        return *previous;
    return std::clamp(int(std::round(exact)), finest_level, overview_level);
}

struct WorldMapLod {
    int target{};
    double from{};
    std::uint64_t start{};

    double displayed(std::uint64_t now) const {
        return std::lerp(from, double(target), (std::min)(1.0, (now - start) / 180.0));
    }

    void update(int level, std::uint64_t now, bool animate) {
        if (animate && level == target) return;
        from = animate ? displayed(now) : double(level);
        target = level;
        start = now;
    }

    static double opacity(int level, double displayed_level) {
        // Coarser layers stay underneath as fallback while finer tiles load.
        return std::clamp(level + 1.0 - displayed_level, 0.0, 1.0);
    }
};

inline TileKey world_map_tile_at(double x, double z, int level) {
    const double side = world_map_tile_side(level);
    return {int(std::floor(x / side)), int(std::floor(z / side))};
}

inline Region world_map_tile_region(TileKey key, int level) {
    const double side = world_map_tile_side(level);
    return {(key.x + 0.5) * side, (key.z + 0.5) * side, side * 0.5};
}

struct WorldMapTileId {
    int level;
    TileKey key;
    auto operator<=>(const WorldMapTileId&) const = default;
};

inline bool world_map_tile_overlaps(WorldMapTileId tile, MapRect area) {
    const auto region = world_map_tile_region(tile.key, tile.level);
    return region.x - region.radius < area.right && region.x + region.radius > area.left &&
        -region.z - region.radius < area.bottom && -region.z + region.radius > area.top;
}

// A coarser tile is redundant only when sharper tiles cover its visible area.
template<class HasTile>
bool world_map_has_sharper_coverage(WorldMapTileId tile, MapRect area, int finest, const HasTile& has_tile) {
    if (tile.level <= finest) return false;
    for (int x = 0; x < 2; ++x) {
        for (int z = 0; z < 2; ++z) {
            const WorldMapTileId child{tile.level - 1, {tile.key.x * 2 + x, tile.key.z * 2 + z}};
            if (world_map_tile_overlaps(child, area) && !has_tile(child) &&
                    !world_map_has_sharper_coverage(child, area, finest, has_tile)) return false;
        }
    }
    return true;
}

inline TileKey world_map_parent(TileKey key) {
    const auto half = [](int coordinate) { return coordinate / 2 - (coordinate % 2 < 0); };
    return {half(key.x), half(key.z)};
}

// Each 512px child contributes one 256px quadrant to its parent. Z grows
// northwards in the tile grid, while raster rows grow southwards.
inline void world_map_reduce(std::span<const Rgb> child, std::span<Rgb> parent, int side, TileKey key) {
    const auto base = world_map_parent(key);
    const int half = side / 2;
    const int left = (key.x - 2 * base.x) * half, top = (1 - (key.z - 2 * base.z)) * half;
    for (int y = 0; y < half; ++y) {
        for (int x = 0; x < half; ++x) {
            const auto corner = (2 * y) * side + 2 * x;
            const auto& a = child[corner];
            const auto& b = child[corner + 1];
            const auto& c = child[corner + side];
            const auto& d = child[corner + side + 1];
            const auto average = [&](std::uint8_t Rgb::* channel) {
                return std::uint8_t((a.*channel + b.*channel + c.*channel + d.*channel + 2) / 4);
            };
            parent[(top + y) * side + left + x] = {average(&Rgb::r), average(&Rgb::g), average(&Rgb::b)};
        }
    }
}

struct WorldMapPyramid {
    static constexpr int base_levels = 5;
    static constexpr int max_extra = 2;
    int overview_level{};
    std::vector<HudTileBounds> bounds;

    explicit WorldMapPyramid(MapRect world, int overview, int extra = 0)
        : overview_level(overview), bounds(base_levels + std::clamp(extra, 0, max_extra)) {
        for (int level = overview; level >= finest_level(); --level)
            bounds[overview - level] = {world_map_tile_at(world.left, -world.bottom, level),
                world_map_tile_at(world.right, -world.top, level)};
    }

    int finest_level() const { return overview_level - int(bounds.size()) + 1; }
    int extra_levels() const { return int(bounds.size()) - base_levels; }

    int tile_count() const {
        int total = 0;
        for (const auto& [first, last] : bounds)
            total += (last.x - first.x + 1) * (last.z - first.z + 1);
        return total;
    }

    // Bake one uniform resolution across the world. Bound both the extra
    // passes and disk use (~1.5 GiB at 512x512 RGB per record).
    static WorldMapPyramid for_opening_scale(MapRect world, int overview, double scale) {
        WorldMapPyramid plan(world, overview);
        for (int extra = 1; extra <= max_extra; ++extra) {
            if (world_map_tile_side(plan.finest_level()) * scale <= 1.5 * Preview::detail_size) break;
            WorldMapPyramid candidate(world, overview, extra);
            if (candidate.tile_count() > 2048) break;
            plan = std::move(candidate);
        }
        return plan;
    }

    // Archive slots are post-order: all four children precede their parent.
    std::vector<WorldMapTileId> archive_order() const {
        std::vector<WorldMapTileId> order;
        const auto append = [&](auto& self, WorldMapTileId id) -> void {
            if (!contains(id)) return;
            if (id.level > finest_level())
                for (int x = 0; x < 2; ++x)
                    for (int z = 0; z < 2; ++z)
                        self(self, {id.level - 1, {2 * id.key.x + x, 2 * id.key.z + z}});
            order.push_back(id);
        };
        const auto& [first, last] = bounds.front();
        for (int x = first.x; x <= last.x; ++x)
            for (int z = first.z; z <= last.z; ++z) append(append, {overview_level, {x, z}});
        return order;
    }

    bool contains(WorldMapTileId tile) const {
        if (tile.level > overview_level || tile.level < finest_level()) return false;
        const auto& [first, last] = bounds[overview_level - tile.level];
        return tile.key.x >= first.x && tile.key.x <= last.x && tile.key.z >= first.z && tile.key.z <= last.z;
    }
};

struct WorldMapCamera {
    MapRect viewport{};
    MapRect bounds{}; // X east, -Z south, as in the minimap.
    Point center{};
    double zoom = 1;
    std::optional<Point> opening_focus{};

    void center_on_hero(Point hero) {
        opening_focus = hero;
        center = hero;
    }

    double scale() const {
        return (std::min)(viewport.width() / bounds.width(), viewport.height() / bounds.height()) * zoom;
    }

    double maximum_zoom(int overview_level) const {
        return world_map_max_zoom(scale() / zoom, overview_level);
    }

    void start_at(Point hero, int overview_level) {
        // The wheel changes scale multiplicatively, so use the geometric midpoint.
        zoom = std::sqrt(maximum_zoom(overview_level));
        center = hero;
        constrain();
    }

    Point project(Point world) const {
        const auto factor = scale();
        return {viewport.left + viewport.width() * 0.5 + (world.x - center.x) * factor,
            viewport.top + viewport.height() * 0.5 + (world.y - center.y) * factor};
    }

    Point unproject(Point pixel) const {
        const auto factor = scale();
        return {center.x + (pixel.x - viewport.left - viewport.width() * 0.5) / factor,
            center.y + (pixel.y - viewport.top - viewport.height() * 0.5) / factor};
    }

    void constrain() {
        // Allow just enough margin to keep the hero centered even at a map edge.
        const auto axis_center = [](double low, double high, double half, double value, double focus) {
            const double mid = (low + high) * 0.5;
            return std::clamp(value, (std::min)({low + half, mid, focus}), (std::max)({high - half, mid, focus}));
        };
        const auto focus = opening_focus.value_or(Point{(bounds.left + bounds.right) * 0.5, (bounds.top + bounds.bottom) * 0.5});
        center = {axis_center(bounds.left, bounds.right, viewport.width() / (2 * scale()), center.x, focus.x),
            axis_center(bounds.top, bounds.bottom, viewport.height() / (2 * scale()), center.y, focus.y)};
    }

    void pan(Point delta) {
        center.x -= delta.x / scale();
        center.y -= delta.y / scale();
        constrain();
    }

    void zoom_at(Point pixel, double factor, double maximum) {
        const auto anchor = unproject(pixel);
        zoom = std::clamp(zoom * factor, 1.0, maximum);
        const auto shifted = unproject(pixel);
        center.x += anchor.x - shifted.x;
        center.y += anchor.y - shifted.y;
        constrain();
    }

    MapRect visible_world() const {
        const auto top_left = unproject({viewport.left, viewport.top});
        const auto bottom_right = unproject({viewport.right, viewport.bottom});
        return {(std::max)(bounds.left, top_left.x), (std::max)(bounds.top, top_left.y),
            (std::min)(bounds.right, bottom_right.x), (std::min)(bounds.bottom, bottom_right.y)};
    }
};
}
