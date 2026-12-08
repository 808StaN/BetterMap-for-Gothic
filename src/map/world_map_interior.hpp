#pragma once

#include "map/hud_tile.hpp"
#include "map/interior_plan.hpp"

#include <map>
#include <vector>

namespace minimap {

// Each north-up sheet contains at most one walking surface per X/Z cell.
// Outdoor interiors grow from ray probes. Closed worlds publish sheets from
// the whole BSP survey once the geometry has been classified.
class WorldMapInterior {
public:
    static constexpr float same_floor = 55;
    static constexpr std::size_t sample_limit = 160'000;
    static constexpr std::size_t layer_limit = 32;

    struct Layer {
        std::map<TileKey, std::size_t> tiles;
        std::map<TileKey, float> shared_steps;
        Vec3 mins{}, maxs{};
        std::size_t revision{};
    };

    const std::vector<Layer>& layers() const noexcept { return layers_; }
    std::size_t sample_count() const noexcept { return sample_count_; }
    bool complete() const noexcept { return next_ == pending_.size() || limited_; }
    bool limited() const noexcept { return limited_; }

    std::optional<float> floor_at(std::size_t layer, float x, float z) const;
    std::optional<float> render_floor_at(std::size_t layer, float x, float z) const;
    std::optional<std::size_t> layer_at(Vec3 position, float tolerance) const;
    void seed(Vec3 position);

    template<class Probe>
    void advance(Probe&& probe) {
        if (complete()) return;
        const auto source = pending_[next_];
        constexpr int dx[] = {1, -1, 0, 0}, dz[] = {0, 0, 1, -1};
        const TileKey key{source.key.x + dx[direction_], source.key.z + dz[direction_]};
        if (++direction_ == 4) {
            direction_ = 0;
            ++next_;
        }
        const auto from = source.position;
        auto to = grid_position(key, from.y);
        const auto floor = probe(from, to);
        if (!floor || !std::isfinite(*floor) || std::abs(from.y - *floor) > InteriorPlan::max_step) return;
        to.y = *floor;
        if (const auto known = layer_at(to, same_floor)) {
            if (*known != source.layer) share_steps(source, {key, to, *known});
            return;
        }

        auto layer = source.layer;
        if (floor_at(layer, to.x, to.z)) {
            // Reuse a neighboring sheet when a second approach reaches the
            // same overlapping passage. Otherwise this is a new passage.
            const auto neighboring = adjacent_layer(key, to.y, layer);
            layer = neighboring.value_or(layers_.size());
        }
        add(key, to, layer);
        if (!limited_ && layer != source.layer) share_steps(source, {key, to, layer});
    }

private:
    friend class EnclosedFloorSurvey;

    struct Sample { TileKey key; Vec3 position; std::size_t layer; };
    struct Floor { float y; std::size_t layer; };
    static TileKey column(float x, float z);
    static Vec3 grid_position(TileKey key, float y);
    std::optional<std::size_t> adjacent_layer(TileKey key, float y, std::size_t exclude) const;
    void add(TileKey key, Vec3 point, std::size_t layer);
    void add_floor(TileKey key, Vec3 point, std::size_t layer);
    static void invalidate_tiles(Layer& layer, Vec3 center);
    void share_steps(Sample from, Sample to);

    std::map<TileKey, std::vector<Floor>> columns_;
    std::vector<Layer> layers_;
    std::vector<Sample> pending_;
    std::size_t next_{};
    std::size_t sample_count_{};
    int direction_{};
    bool limited_{};
};

class EnclosedFloorSurvey {
public:
    // Supply one upward-facing triangle at a time. Rasterize and classify in
    // small batches so even a large floor polygon can yield to the game.
    void begin_triangle(Vec3 a, Vec3 b, Vec3 c);
    bool rasterize_batch();
    void sample(Vec3 floor);
    void finish_geometry();
    bool classify_batch();
    bool limited() const noexcept { return limited_; }
    WorldMapInterior take_plan() &&;

private:
    static constexpr std::size_t none = static_cast<std::size_t>(-1);
    static constexpr std::size_t sample_limit = 320'000;
    static constexpr int max_rise = int(InteriorPlan::max_step);

    struct Column { std::vector<float> floors; std::size_t first{}; };
    using Columns = std::map<TileKey, Column>;
    struct Triangle {
        Vec3 a, b, c;
        TileKey first, last, cursor;
    };
    struct Sample {
        TileKey key;
        float y;
        std::size_t column_first, column_size;
        std::size_t parent, count = 1;
        // Only columns with more than one height can prevent two components
        // from being joined. Keep a linked list of these members per root.
        std::size_t first_overlap = none, last_overlap = none, next_overlap = none, overlap_count{};
        std::size_t first_member, last_member, next_member = none;
        std::size_t layer = none;
    };
    struct Edge { std::size_t a, b; };
    enum class Phase { index, link, join, collect, measure, publish, transitions, done };

    void sample(TileKey key, float y);
    void index_column();
    void link_sample(std::size_t index);
    std::size_t root(std::size_t index);
    void join(Edge edge);
    std::optional<Edge> next_edge();
    void classify_step();
    void measure_sample(const Sample& point);
    void choose_layer();

    Columns columns_;
    std::optional<Triangle> triangle_;
    std::size_t floor_count_{};
    Columns::iterator next_column_;
    std::vector<Sample> samples_;
    std::array<std::vector<Edge>, max_rise + 1> edges_;
    std::vector<std::size_t> components_;
    Phase phase_ = Phase::index;
    std::size_t cursor_{}, bucket_{}, edge_{}, component_{}, member_ = none;
    std::vector<std::size_t> conflicts_, neighbors_;
    std::size_t layer_ = none;
    WorldMapInterior plan_;
    bool limited_{};
};

} // namespace minimap
