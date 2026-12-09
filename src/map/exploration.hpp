#pragma once

#include "map/hud_tile.hpp"

#include <iosfwd>
#include <map>
#include <vector>

namespace minimap {
inline constexpr int exploration_cells_per_tile = 8;
inline constexpr int exploration_cell_side = hud_tile_side / exploration_cells_per_tile;
inline constexpr Rgb exploration_fog{25, 26, 28};
using ExplorationTiles = std::map<TileKey, std::uint64_t>;
using ExplorationProgress = std::map<std::uint64_t, ExplorationTiles>;

constexpr std::uint64_t exploration_bit(int x, int z) {
    return std::uint64_t{1} << (z * exploration_cells_per_tile + x);
}

bool reveal_exploration(ExplorationTiles& tiles, double x, double z);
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
