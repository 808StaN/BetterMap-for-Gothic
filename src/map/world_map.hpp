#pragma once

#include "map/hud_tile.hpp"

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
inline constexpr int world_map_finest_level = -3;

inline int world_map_detail_level(double pixels_per_unit, double viewport_span, int overview_level) {
    // Keep texels near screen size while limiting the number of visible tiles
    // at high display resolutions. Negative levels split the usual HUD tiles.
    const double pixels_per_tile = (std::max)(360.0, viewport_span / 4);
    const auto exact = std::log2(pixels_per_tile / (pixels_per_unit * hud_tile_side));
    return std::clamp(int(std::round(exact)), world_map_finest_level, overview_level);
}

inline TileKey world_map_tile_at(double x, double z, int level) {
    const double side = world_map_tile_side(level);
    return {int(std::floor(x / side)), int(std::floor(z / side))};
}

inline Region world_map_tile_region(TileKey key, int level) {
    const double side = world_map_tile_side(level);
    return {(key.x + 0.5) * side, (key.z + 0.5) * side, side * 0.5};
}

struct WorldMapCamera {
    MapRect viewport{};
    MapRect bounds{}; // X east, -Z south, as in the minimap.
    Point center{};
    double zoom = 1;

    double scale() const {
        return (std::min)(viewport.width() / bounds.width(), viewport.height() / bounds.height()) * zoom;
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
        const auto axis_center = [](double low, double high, double half, double value) {
            return high - low <= 2 * half ? (low + high) * 0.5 : std::clamp(value, low + half, high - half);
        };
        center = {axis_center(bounds.left, bounds.right, viewport.width() / (2 * scale()), center.x),
            axis_center(bounds.top, bounds.bottom, viewport.height() / (2 * scale()), center.y)};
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
