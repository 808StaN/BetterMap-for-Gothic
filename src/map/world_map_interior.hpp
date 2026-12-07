#pragma once

#include "map/hud_tile.hpp"
#include "map/interior_plan.hpp"

#include <map>
#include <vector>

namespace minimap {

// Each north-up sheet contains at most one walking surface per X/Z cell.
// Follow the local floor height across slopes; start another sheet only when
// the same X/Z column is reached at a different height.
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
    std::size_t sample_count() const noexcept { return pending_.size(); }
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
    struct Sample { TileKey key; Vec3 position; std::size_t layer; };
    struct Floor { float y; std::size_t layer; };
    static TileKey column(float x, float z);
    static Vec3 grid_position(TileKey key, float y);
    std::optional<std::size_t> adjacent_layer(TileKey key, float y, std::size_t exclude) const;
    void add(TileKey key, Vec3 point, std::size_t layer);
    static void invalidate_tiles(Layer& layer, Vec3 center);
    void share_steps(Sample from, Sample to);

    std::map<TileKey, std::vector<Floor>> columns_;
    std::vector<Layer> layers_;
    std::vector<Sample> pending_;
    std::size_t next_{};
    int direction_{};
    bool limited_{};
};

} // namespace minimap
