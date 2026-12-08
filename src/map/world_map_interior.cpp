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
    add_floor(key, point, layer);
    pending_.push_back({key, point, layer});
}

void WorldMapInterior::add_floor(TileKey key, Vec3 point, std::size_t layer) {
    const auto center = grid_position(key, point.y);
    if (layer == layers_.size()) layers_.push_back(Layer{{}, {}, center, center});
    auto& sheet = layers_[layer];
    sheet.mins = {(std::min)(sheet.mins.x, center.x), (std::min)(sheet.mins.y, center.y),
        (std::min)(sheet.mins.z, center.z)};
    sheet.maxs = {(std::max)(sheet.maxs.x, center.x), (std::max)(sheet.maxs.y, center.y),
        (std::max)(sheet.maxs.z, center.z)};
    columns_[key].push_back({point.y, layer});
    ++sample_count_;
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

void EnclosedFloorSurvey::begin_triangle(Vec3 a, Vec3 b, Vec3 c) {
    const auto valid = [](Vec3 p) {
        return std::abs(p.x) < 1e8f && std::abs(p.z) < 1e8f && std::abs(p.y) < 1e8f;
    };
    if (!valid(a) || !valid(b) || !valid(c)) return;
    const double area = (double(b.x) - a.x) * (double(c.z) - a.z) - (double(b.z) - a.z) * (double(c.x) - a.x);
    if (std::abs(area) < 1) return;
    const auto first = WorldMapInterior::column((std::min)({a.x, b.x, c.x}), (std::min)({a.z, b.z, c.z}));
    const auto last = WorldMapInterior::column((std::max)({a.x, b.x, c.x}), (std::max)({a.z, b.z, c.z}));
    triangle_ = Triangle{a, b, c, first, last, first};
}

bool EnclosedFloorSurvey::rasterize_batch() {
    if (!triangle_) return true;
    auto& [a, b, c, first, last, key] = *triangle_;
    const double bx = double(b.x) - a.x, bz = double(b.z) - a.z;
    const double cx = double(c.x) - a.x, cz = double(c.z) - a.z;
    const double inverse = 1 / (bx * cz - bz * cx);
    constexpr double tolerance = 0.00001;
    for (int work = 0; work < 64 && !limited_; ++work) {
        const auto center = WorldMapInterior::grid_position(key, 0);
        const double x = double(center.x) - a.x, z = double(center.z) - a.z;
        const double u = (x * cz - z * cx) * inverse, v = (bx * z - bz * x) * inverse;
        if (u >= -tolerance && v >= -tolerance && u + v <= 1 + tolerance)
            sample(key, float(a.y + u * (b.y - a.y) + v * (c.y - a.y)));
        if (++key.x > last.x) {
            key.x = first.x;
            if (++key.z > last.z) {
                triangle_.reset();
                return true;
            }
        }
    }
    return limited_;
}

void EnclosedFloorSurvey::sample(Vec3 floor) {
    if (std::abs(floor.x) < 1e8f && std::abs(floor.z) < 1e8f && std::abs(floor.y) < 1e8f)
        sample(WorldMapInterior::column(floor.x, floor.z), floor.y);
}

void EnclosedFloorSurvey::sample(TileKey key, float y) {
    // At a tread edge the two faces can land in the same grid column. There
    // cannot be two walkable passages at this spot without standing room.
    constexpr float clearance = 120;
    if (limited_) return;
    auto& floors = columns_[key].floors;
    const auto above = std::lower_bound(floors.begin(), floors.end(), y);
    if (above != floors.end() && *above - y < clearance) return;
    if (above != floors.begin() && y - above[-1] < clearance) {
        above[-1] = y;
        return;
    }
    floors.insert(above, y);
    limited_ = ++floor_count_ >= sample_limit;
}

void EnclosedFloorSurvey::finish_geometry() {
    triangle_.reset();
    samples_.reserve(floor_count_);
    next_column_ = columns_.begin();
}

void EnclosedFloorSurvey::index_column() {
    auto& [key, column] = *next_column_++;
    column.first = samples_.size();
    for (float y : column.floors) {
        const auto index = samples_.size();
        Sample point{key, y, column.first, column.floors.size(), index};
        point.first_member = point.last_member = index;
        if (column.floors.size() > 1) {
            point.first_overlap = point.last_overlap = index;
            point.overlap_count = 1;
        }
        samples_.push_back(point);
    }
}

void EnclosedFloorSurvey::link_sample(std::size_t index) {
    const auto& from = samples_[index];
    const auto nearest = [&](std::size_t first, std::size_t count, float height) {
        auto best = none;
        float rise = InteriorPlan::max_step;
        for (auto i = first; i < first + count; ++i) {
            const float distance = std::abs(samples_[i].y - height);
            if (distance > rise) continue;
            best = i;
            rise = distance;
        }
        return best;
    };
    for (const auto offset : {TileKey{1, 0}, TileKey{0, 1}}) {
        const auto found = columns_.find({from.key.x + offset.x, from.key.z + offset.z});
        if (found == columns_.end()) continue;
        const auto to = nearest(found->second.first, found->second.floors.size(), from.y);
        if (to == none || nearest(from.column_first, from.column_size, samples_[to].y) != index) continue;
        const auto rise = std::size_t(std::abs(from.y - samples_[to].y));
        edges_[rise].push_back({index, to});
    }
}

std::size_t EnclosedFloorSurvey::root(std::size_t index) {
    while (samples_[index].parent != index) {
        auto& parent = samples_[index].parent;
        parent = samples_[parent].parent;
        index = parent;
    }
    return index;
}

void EnclosedFloorSurvey::join(Edge edge) {
    auto a = root(edge.a), b = root(edge.b);
    if (a == b) return;
    if (samples_[a].overlap_count > samples_[b].overlap_count) std::swap(a, b);
    if (samples_[b].overlap_count) {
        for (auto i = samples_[a].first_overlap; i != none; i = samples_[i].next_overlap) {
            const auto& point = samples_[i];
            for (auto j = point.column_first; j < point.column_first + point.column_size; ++j)
                if (j != i && root(j) == b) return;
        }
    }
    if (samples_[a].count < samples_[b].count) std::swap(a, b);
    auto& keep = samples_[a];
    auto& merge = samples_[b];
    merge.parent = a;
    keep.count += merge.count;
    samples_[keep.last_member].next_member = merge.first_member;
    keep.last_member = merge.last_member;
    if (merge.first_overlap == none) return;
    if (keep.first_overlap == none) keep.first_overlap = merge.first_overlap;
    else samples_[keep.last_overlap].next_overlap = merge.first_overlap;
    keep.last_overlap = merge.last_overlap;
    keep.overlap_count += merge.overlap_count;
}

std::optional<EnclosedFloorSurvey::Edge> EnclosedFloorSurvey::next_edge() {
    while (bucket_ < edges_.size()) {
        if (edge_ < edges_[bucket_].size()) return edges_[bucket_][edge_++];
        ++bucket_;
        edge_ = 0;
    }
    return {};
}

void EnclosedFloorSurvey::measure_sample(const Sample& point) {
    if (conflicts_.empty()) return;
    const auto column = plan_.columns_.find(point.key);
    if (column != plan_.columns_.end())
        for (const auto& floor : column->second) ++conflicts_[floor.layer];
    for (const auto offset : {TileKey{1, 0}, TileKey{-1, 0}, TileKey{0, 1}, TileKey{0, -1}}) {
        const auto adjacent = plan_.columns_.find({point.key.x + offset.x, point.key.z + offset.z});
        if (adjacent == plan_.columns_.end()) continue;
        for (const auto& floor : adjacent->second)
            if (std::abs(point.y - floor.y) <= InteriorPlan::max_step) ++neighbors_[floor.layer];
    }
}

void EnclosedFloorSurvey::choose_layer() {
    const auto sheets = conflicts_.size();
    layer_ = sheets;
    // A few conflicting cells at a seam should not split a stair or a ledge.
    // Only a connected patch with a substantial overlap warrants a new sheet.
    constexpr std::size_t min_patch = 12, min_overlap = 3;
    const bool small = samples_[components_[component_]].count < min_patch;
    for (std::size_t i = 0; i < sheets; ++i) {
        // A detached step on top of the main floor shouldn't reappear as
        // an isolated speck on an unrelated upper sheet.
        if (small && i > 0 && neighbors_[i] == 0) continue;
        if (layer_ == sheets || conflicts_[i] < conflicts_[layer_] ||
                (conflicts_[i] == conflicts_[layer_] && neighbors_[i] > neighbors_[layer_])) layer_ = i;
    }
    if (layer_ < sheets && conflicts_[layer_] >= min_overlap && !small) layer_ = sheets;
}

void EnclosedFloorSurvey::classify_step() {
    switch (phase_) {
    case Phase::index:
        if (next_column_ != columns_.end()) index_column();
        else phase_ = Phase::link;
        break;
    case Phase::link:
        if (cursor_ < samples_.size()) link_sample(cursor_++);
        else phase_ = Phase::join;
        break;
    case Phase::join:
        // Grow along level floors before trying the steeper connections.
        if (const auto edge = next_edge()) join(*edge);
        else {
            phase_ = Phase::collect;
            cursor_ = 0;
        }
        break;
    case Phase::collect:
        if (cursor_ < samples_.size()) {
            if (samples_[cursor_].parent == cursor_) components_.push_back(cursor_);
            ++cursor_;
        } else {
            std::ranges::sort(components_, [&](auto a, auto b) {
                return samples_[a].count != samples_[b].count ? samples_[a].count > samples_[b].count : a < b;
            });
            phase_ = Phase::measure;
        }
        break;
    case Phase::measure:
        if (component_ == components_.size()) {
            bucket_ = edge_ = 0;
            phase_ = Phase::transitions;
        } else if (member_ == none) {
            conflicts_.assign(plan_.layers_.size(), 0);
            neighbors_.assign(plan_.layers_.size(), 0);
            member_ = samples_[components_[component_]].first_member;
        } else {
            measure_sample(samples_[member_]);
            member_ = samples_[member_].next_member;
            if (member_ == none) {
                choose_layer();
                member_ = samples_[components_[component_]].first_member;
                phase_ = Phase::publish;
            }
        }
        break;
    case Phase::publish: {
        auto& point = samples_[member_];
        const auto position = WorldMapInterior::grid_position(point.key, point.y);
        if (!plan_.floor_at(layer_, position.x, position.z)) {
            plan_.add_floor(point.key, position, layer_);
            point.layer = layer_;
        }
        member_ = point.next_member;
        if (member_ == none) {
            ++component_;
            phase_ = Phase::measure;
        }
        break;
    }
    case Phase::transitions:
        if (const auto edge = next_edge()) {
            const auto& a = samples_[edge->a];
            const auto& b = samples_[edge->b];
            if (a.layer != none && b.layer != none && a.layer != b.layer)
                plan_.share_steps({a.key, WorldMapInterior::grid_position(a.key, a.y), a.layer},
                    {b.key, WorldMapInterior::grid_position(b.key, b.y), b.layer});
        } else {
            phase_ = Phase::done;
        }
        break;
    case Phase::done: break;
    }
}

bool EnclosedFloorSurvey::classify_batch() {
    for (int work = 0; work < 64 && phase_ != Phase::done; ++work) classify_step();
    return phase_ == Phase::done;
}

WorldMapInterior EnclosedFloorSurvey::take_plan() && {
    plan_.limited_ = limited_;
    return std::move(plan_);
}
} // namespace minimap
