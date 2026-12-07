#include "map/world_map_interior.hpp"

#include <algorithm>

namespace minimap {
TileKey WorldMapInterior::column(float x, float z) {
    constexpr float spacing = InteriorPlan::spacing;
    return {int(std::floor(x / spacing + 0.5f)), int(std::floor(z / spacing + 0.5f))};
}

Vec3 WorldMapInterior::grid_position(TileKey key, float y) {
    return {float(key.x * InteriorPlan::spacing), y, float(key.z * InteriorPlan::spacing)};
}

std::optional<float> WorldMapInterior::floor_at(std::size_t layer, float x, float z) const {
    const auto found = columns_.find(column(x, z));
    if (found != columns_.end()) {
        for (const auto& floor : found->second)
            if (floor.layer == layer) return floor.y;
    }
    return {};
}

std::optional<float> WorldMapInterior::render_floor_at(std::size_t layer, float x, float z) const {
    if (const auto floor = floor_at(layer, x, z)) return floor;
    const auto& shared = layers_[layer].shared_steps;
    const auto found = shared.find(column(x, z));
    return found == shared.end() ? std::nullopt : std::optional{found->second};
}

std::optional<std::size_t> WorldMapInterior::layer_at(Vec3 position, float tolerance) const {
    std::optional<std::size_t> closest;
    const auto found = columns_.find(column(position.x, position.z));
    if (found != columns_.end()) {
        for (const auto& floor : found->second) {
            const float distance = std::abs(position.y - floor.y);
            if (distance > tolerance) continue;
            closest = floor.layer;
            tolerance = distance;
        }
    }
    return closest;
}

std::optional<std::size_t> WorldMapInterior::adjacent_layer(TileKey key, float y, std::size_t exclude) const {
    std::optional<std::size_t> closest;
    float distance = same_floor;
    const auto at = grid_position(key, y);
    for (const auto offset : {TileKey{1, 0}, TileKey{-1, 0}, TileKey{0, 1}, TileKey{0, -1}}) {
        const auto found = columns_.find({key.x + offset.x, key.z + offset.z});
        if (found == columns_.end()) continue;
        for (const auto& floor : found->second) {
            const float rise = std::abs(floor.y - y);
            if (floor.layer == exclude || rise > distance || floor_at(floor.layer, at.x, at.z)) continue;
            closest = floor.layer;
            distance = rise;
        }
    }
    return closest;
}

void WorldMapInterior::seed(Vec3 position) {
    if (limited_ || layer_at(position, same_floor)) return;
    // Doors and missing grid connections can leave detached rooms on the
    // same storey. Keep them on one sheet if they don't overlap it.
    auto layer = layers_.size();
    float best_height = same_floor;
    float best_distance = std::numeric_limits<float>::infinity();
    for (std::size_t i = 0; i < layers_.size(); ++i) {
        const auto& bounds = layers_[i];
        const float height = std::abs(position.y - std::clamp(position.y, bounds.mins.y, bounds.maxs.y));
        if (height > best_height || floor_at(i, position.x, position.z)) continue;
        const float distance = std::hypot(position.x - std::clamp(position.x, bounds.mins.x, bounds.maxs.x),
            position.z - std::clamp(position.z, bounds.mins.z, bounds.maxs.z));
        if (height == best_height && distance >= best_distance) continue;
        layer = i;
        best_height = height;
        best_distance = distance;
    }
    add(column(position.x, position.z), position, layer);
}

void WorldMapInterior::add(TileKey key, Vec3 point, std::size_t layer) {
    if (pending_.size() >= sample_limit || layer >= layer_limit) {
        limited_ = true;
        return;
    }
    const auto center = grid_position(key, point.y);
    if (layer == layers_.size()) layers_.push_back(Layer{{}, {}, center, center});
    auto& sheet = layers_[layer];
    sheet.mins = {(std::min)(sheet.mins.x, center.x), (std::min)(sheet.mins.y, center.y),
        (std::min)(sheet.mins.z, center.z)};
    sheet.maxs = {(std::max)(sheet.maxs.x, center.x), (std::max)(sheet.maxs.y, center.y),
        (std::max)(sheet.maxs.z, center.z)};
    columns_[key].push_back({point.y, layer});
    pending_.push_back({key, point, layer});
    sheet.shared_steps.erase(key);
    invalidate_tiles(sheet, center);
}

void WorldMapInterior::invalidate_tiles(Layer& layer, Vec3 center) {
    ++layer.revision;
    constexpr float half = InteriorPlan::spacing * 0.5f;
    const auto first = hud_tile_at(center.x - half, center.z - half);
    const auto last = hud_tile_at(center.x + half, center.z + half);
    for (int z = first.z; z <= last.z; ++z)
        for (int x = first.x; x <= last.x; ++x) layer.tiles[{x, z}] = layer.revision;
}

void WorldMapInterior::share_steps(Sample from, Sample to) {
    for (const auto& [source, target] : {std::pair{from, to}, std::pair{to, from}}) {
        auto& layer = layers_[target.layer];
        const auto center = grid_position(source.key, source.position.y);
        if (!floor_at(target.layer, center.x, center.z) && layer.shared_steps.try_emplace(source.key, center.y).second)
            invalidate_tiles(layer, center);
    }
}
} // namespace minimap
