#pragma once

#include "map/hud_tile.hpp"
#include "map/interior_plan.hpp"

#include <limits>
#include <map>
#include <span>
#include <vector>

namespace minimap {

inline constexpr int interior_overview_tile_pixels = 64;
inline constexpr int interior_overview_page_pixels = Preview::detail_size;
inline constexpr int interior_overview_first_level = 3;
inline constexpr int interior_overview_page_limit = 64;

int interior_overview_level(HudTileBounds bounds);
TileKey interior_overview_page(TileKey key, int level);
constexpr std::uint32_t interior_overlay_argb(Texel texel) noexcept {
    const auto [r, g, b] = texel.color;
    return texel.alpha ?
        (std::uint32_t(texel.alpha) << 24) | (std::uint32_t(r) << 16) | (std::uint32_t(g) << 8) | b : 0;
}
void write_interior_overview_patch(std::span<const Texel> pixels, std::span<std::uint32_t> page, TileKey key, int level);

// One projection of the whole interior. At overlaps use the floor reached
// from the entry until a local scan selects the hero's current floor.
class WorldMapInterior {
public:
    explicit WorldMapInterior() = default;
    explicit WorldMapInterior(Vec3 entrance);

    const auto& tiles() const noexcept { return tiles_; }
    Vec3 mins() const noexcept { return mins_; }
    Vec3 maxs() const noexcept { return maxs_; }
    std::size_t sample_count() const noexcept { return columns_.size(); }
    std::size_t revision() const noexcept { return revision_; }
    bool complete() const noexcept { return next_ == pending_.size() || limited_; }
    bool limited() const noexcept { return limited_; }
    std::optional<float> floor_at(float x, float z) const;
    bool shows(Vec3 position, float tolerance = 105, bool surface_underlay = false) const;
    void resume(Vec3 position);
    void select_floor(Vec3 position);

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
        auto to = grid_position(key, source.position.y);
        const auto floor = probe(source.position, to);
        if (!floor || !std::isfinite(*floor) || std::abs(source.position.y - *floor) > InteriorPlan::max_step) return;
        to.y = *floor;
        add_sample(key, to);
    }

private:
    friend class EnclosedFloorSurvey;
    struct Sample { TileKey key; Vec3 position; };
    static TileKey column(float x, float z);
    static Vec3 grid_position(TileKey key, float y);
    void add_sample(TileKey key, Vec3 point);
    void expand(TileKey key, float height);
    void invalidate_tiles(TileKey key);

    std::map<TileKey, std::vector<float>> columns_;
    std::map<TileKey, std::size_t> tiles_;
    Vec3 mins_{}, maxs_{};
    std::vector<Sample> pending_;
    std::size_t next_{};
    std::size_t revision_{};
    int direction_{};
    bool limited_{};
};

class EnclosedFloorSurvey {
public:
    // Rasterize the entire closed ZEN before projecting it. Work in batches
    // so large surfaces don't block the game thread.
    void begin_triangle(Vec3 a, Vec3 b, Vec3 c);
    bool rasterize_batch();
    void sample(Vec3 floor);
    void finish_geometry(Vec3 origin);
    bool project_batch();
    bool limited() const noexcept { return limited_; }
    WorldMapInterior take_plan() &&;

private:
    struct Column { std::vector<float> floors; std::size_t first{}; };
    using Columns = std::map<TileKey, Column>;
    struct Triangle {
        Vec3 a, b, c;
        TileKey first, last, cursor;
    };
    struct Sample {
        TileKey key;
        float y;
        bool queued{};
    };

    static constexpr std::size_t sample_limit = 320'000;
    void sample(TileKey key, float y);
    void enqueue(std::size_t i);
    void project_sample(std::size_t index);

    Columns columns_;
    std::optional<Triangle> triangle_;
    std::size_t floor_count_{};
    Columns::iterator next_column_;
    std::vector<Sample> samples_;
    std::vector<std::size_t> pending_;
    std::size_t next_{}, unvisited_{};
    Vec3 origin_{};
    std::optional<std::size_t> start_;
    float start_distance_ = std::numeric_limits<float>::infinity();
    WorldMapInterior plan_;
    bool limited_{};
};

} // namespace minimap
