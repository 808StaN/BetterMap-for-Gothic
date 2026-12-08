#include "map/world_map_interior.hpp"
#include "map/world_map.hpp"

#include <algorithm>

namespace minimap {
namespace {
constexpr float same_surface = 55;
}

TileKey interior_overview_page(TileKey key, int level) {
    for (int i = 0; i < level; ++i) key = world_map_parent(key);
    return key;
}

int interior_overview_level(HudTileBounds bounds) {
    // At level 9 each base tile occupies just one overview texel. The world
    // map already rejects worlds wider than 10^7 units, so this last level
    // is sufficient to fit the budget even when straddling a page boundary.
    constexpr int final_level = 9;
    for (int level = interior_overview_first_level; level < final_level; ++level) {
        const auto first = interior_overview_page(bounds.first, level);
        const auto last = interior_overview_page(bounds.last, level);
        if (std::int64_t(last.x - first.x + 1) * (last.z - first.z + 1) <= interior_overview_page_limit)
            return level;
    }
    return final_level;
}

void write_interior_overview_patch(std::span<const Texel> pixels, std::span<std::uint32_t> page,
        TileKey key, int level) {
    const int tiles_per_page = 1 << level;
    const int side = interior_overview_page_pixels / tiles_per_page;
    const int scale = interior_overview_tile_pixels / side;
    const auto parent = interior_overview_page(key, level);
    const int left = (key.x - parent.x * tiles_per_page) * side;
    const int top = (tiles_per_page - 1 - (key.z - parent.z * tiles_per_page)) * side;
    for (int y = 0; y < side; ++y) {
        for (int x = 0; x < side; ++x) {
            unsigned red{}, green{}, blue{}, covered{};
            for (int row = y * scale; row < (y + 1) * scale; ++row) {
                for (int col = x * scale; col < (x + 1) * scale; ++col) {
                    const auto& texel = pixels[row * interior_overview_tile_pixels + col];
                    if (!texel.alpha) continue;
                    red += texel.color.r;
                    green += texel.color.g;
                    blue += texel.color.b;
                    ++covered;
                }
            }
            // Average floor colors alone so narrow paths survive even when
            // the overview pixels are wider than a corridor.
            page[(top + y) * interior_overview_page_pixels + left + x] = covered ?
                0xff000000u | ((red / covered) << 16) | ((green / covered) << 8) | (blue / covered) : 0;
        }
    }
}

TileKey WorldMapInterior::column(float x, float z) {
    constexpr float spacing = InteriorPlan::spacing;
    return {int(std::floor(x / spacing + 0.5f)), int(std::floor(z / spacing + 0.5f))};
}

Vec3 WorldMapInterior::grid_position(TileKey key, float y) {
    return {float(key.x * InteriorPlan::spacing), y, float(key.z * InteriorPlan::spacing)};
}

WorldMapInterior::WorldMapInterior(Vec3 entrance) {
    add_sample(column(entrance.x, entrance.z), entrance);
}

std::optional<float> WorldMapInterior::floor_at(float x, float z) const {
    const auto found = columns_.find(column(x, z));
    return found == columns_.end() ? std::nullopt : std::optional{found->second.front()};
}

bool WorldMapInterior::shows(Vec3 position, float tolerance, bool surface_underlay) const {
    const auto floor = floor_at(position.x, position.z);
    return floor ? std::abs(*floor - position.y) <= tolerance : surface_underlay;
}

void WorldMapInterior::resume(Vec3 position) {
    if (!limited_) add_sample(column(position.x, position.z), position);
}

void WorldMapInterior::select_floor(Vec3 position) {
    const auto key = column(position.x, position.z);
    auto found = columns_.find(key);
    if (found == columns_.end()) {
        expand(key, position.y);
        return;
    }

    auto& floors = found->second;
    const auto distance = [&](float floor) { return std::abs(floor - position.y); };
    const auto nearest = std::ranges::min_element(floors, {}, distance);
    if (distance(*nearest) > same_surface) {
        floors.push_back(position.y);
        std::swap(floors.front(), floors.back());
    } else {
        if (nearest == floors.begin()) return;
        std::iter_swap(floors.begin(), nearest);
    }
    invalidate_tiles(key);
}

void WorldMapInterior::add_sample(TileKey key, Vec3 point) {
    if (const auto found = columns_.find(key); found != columns_.end()) {
        for (float height : found->second)
            if (std::abs(height - point.y) <= same_surface) return;
    }
    if (pending_.size() >= 160'000) {
        limited_ = true;
        return;
    }
    expand(key, point.y);
    pending_.push_back({key, point});
}

void WorldMapInterior::expand(TileKey key, float height) {
    auto& column = columns_[key];
    column.push_back(height);
    if (column.size() != 1) return;
    const auto center = grid_position(key, height);
    if (columns_.size() == 1) mins_ = maxs_ = center;
    mins_ = {(std::min)(mins_.x, center.x), (std::min)(mins_.y, height), (std::min)(mins_.z, center.z)};
    maxs_ = {(std::max)(maxs_.x, center.x), (std::max)(maxs_.y, height), (std::max)(maxs_.z, center.z)};
    invalidate_tiles(key);
}

void WorldMapInterior::invalidate_tiles(TileKey key) {
    const auto center = grid_position(key, 0);
    ++revision_;
    constexpr float half = InteriorPlan::spacing * 0.5f;
    const auto first = hud_tile_at(center.x - half, center.z - half);
    const auto last = hud_tile_at(center.x + half, center.z + half);
    for (int z = first.z; z <= last.z; ++z)
        for (int x = first.x; x <= last.x; ++x) tiles_[{x, z}] = revision_;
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

void EnclosedFloorSurvey::finish_geometry(Vec3 origin) {
    triangle_.reset();
    samples_.reserve(floor_count_);
    next_column_ = columns_.begin();
    origin_ = origin;
}

void EnclosedFloorSurvey::enqueue(std::size_t i) {
    if (samples_[i].queued) return;
    pending_.push_back(i);
    samples_[i].queued = true;
}

void EnclosedFloorSurvey::project_sample(std::size_t index) {
    const auto& point = samples_[index];
    if (!plan_.columns_.contains(point.key)) plan_.expand(point.key, point.y);
    const auto nearest = [&](const Column& column, float height) {
        std::optional<std::size_t> best;
        float rise = InteriorPlan::max_step;
        for (std::size_t i = 0; i < column.floors.size(); ++i) {
            const auto distance = std::abs(column.floors[i] - height);
            if (distance > rise) continue;
            best = column.first + i;
            rise = distance;
        }
        return best;
    };
    const auto& here = columns_.at(point.key);
    for (const auto offset : {TileKey{1, 0}, TileKey{-1, 0}, TileKey{0, 1}, TileKey{0, -1}}) {
        const auto found = columns_.find({point.key.x + offset.x, point.key.z + offset.z});
        if (found == columns_.end()) continue;
        const auto next = nearest(found->second, point.y);
        if (next && nearest(here, samples_[*next].y) == index) enqueue(*next);
    }
}

bool EnclosedFloorSurvey::project_batch() {
    for (int work = 0; work < 64; ++work) {
        if (next_column_ != columns_.end()) {
            auto& [key, column] = *next_column_++;
            column.first = samples_.size();
            for (float height : column.floors) {
                const auto point = WorldMapInterior::grid_position(key, height);
                const auto distance = std::hypot(point.x - origin_.x, point.z - origin_.z, 2 * (height - origin_.y));
                if (distance < start_distance_) {
                    start_ = samples_.size();
                    start_distance_ = distance;
                }
                samples_.push_back({key, height});
            }
            if (next_column_ == columns_.end() && start_) enqueue(*start_);
        } else if (next_ < pending_.size()) {
            project_sample(pending_[next_++]);
        } else if (unvisited_ < samples_.size()) {
            // Include the rooms that don't connect to the starting floor in
            // the survey, for example behind a door or past a ladder.
            enqueue(unvisited_++);
        } else {
            return true;
        }
    }
    return false;
}

WorldMapInterior EnclosedFloorSurvey::take_plan() && {
    plan_.limited_ = limited_;
    return std::move(plan_);
}
} // namespace minimap
