#pragma once

#include "map/hud_tile.hpp"

#include <iosfwd>
#include <map>
#include <vector>

namespace minimap {
inline constexpr int exploration_cells_per_tile = 8;
inline constexpr int exploration_cell_side = hud_tile_side / exploration_cells_per_tile;
inline constexpr Rgb exploration_fog{25, 26, 28};
inline constexpr int exploration_min_meters = 10;
inline constexpr int exploration_max_meters = 100;
inline constexpr int exploration_step_meters = 5;
inline constexpr int exploration_default_meters = 25;

constexpr int exploration_radius_meters(int meters) {
    meters = std::clamp(meters, exploration_min_meters, exploration_max_meters);
    return (meters + exploration_step_meters / 2) / exploration_step_meters * exploration_step_meters;
}

using ExplorationTiles = std::map<TileKey, std::uint64_t>;
using ExplorationProgress = std::map<std::uint64_t, ExplorationTiles>;

constexpr std::uint64_t exploration_bit(int x, int z) {
    return std::uint64_t{1} << (z * exploration_cells_per_tile + x);
}

// Opacity in screen order (north first), with a one-cell border from adjacent tiles.
struct ExplorationFogTile {
    static constexpr int side = exploration_cells_per_tile;
    std::array<std::array<std::uint8_t, side + 2>, side + 2> weights;

    ExplorationFogTile() { for (auto& row : weights) row.fill(255); }
    unsigned at(int x, int y) const { return weights[y + 1][x + 1]; }
    bool has_feather() const;
    unsigned feather(int x, int y, double u, double v) const;
    bool operator==(const ExplorationFogTile&) const = default;
};

bool reveal_exploration(ExplorationTiles& tiles, double x, double z, int meters = exploration_default_meters,
    ExplorationTiles* newly_explored = nullptr);
bool is_explored(const ExplorationTiles& tiles, double x, double z) noexcept;

struct ExplorationSpan {
    int left, right;
    bool operator==(const ExplorationSpan&) const = default;
};

struct ExplorationBand {
    int top, bottom;
    std::vector<ExplorationSpan> spans;
};

// Band rows use map coordinates (north is -Z on the screen).
std::vector<ExplorationBand> explored_bands(const ExplorationTiles& tiles);

bool write_exploration(std::ostream& output, std::uint64_t save_fingerprint, const ExplorationProgress& progress);
bool read_exploration(std::istream& input, std::uint64_t save_fingerprint, ExplorationProgress& progress);
}
