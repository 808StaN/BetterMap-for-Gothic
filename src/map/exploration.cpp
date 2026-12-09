#include "map/exploration.hpp"

#include <array>
#include <istream>
#include <ostream>
#include <utility>

namespace minimap {
namespace {
constexpr double coordinate_limit = 1e8;
constexpr int tile_limit = int((coordinate_limit + 100 * exploration_max_meters) / hud_tile_side) + 1;
constexpr std::uint32_t max_tiles = 1 << 18;
constexpr std::array<char, 6> magic{'B', 'M', 'E', 'X', 'P', 1};

bool valid_position(double x, double z) {
    return std::abs(x) <= coordinate_limit && std::abs(z) <= coordinate_limit;
}

int cell_at(double coordinate) {
    return int(std::floor(coordinate / exploration_cell_side));
}

int tile_at_cell(int cell) {
    constexpr int side = exploration_cells_per_tile;
    return (cell < 0 ? cell - (side - 1) : cell) / side;
}

template<class T>
bool write_value(std::ostream& output, const T& value) {
    return bool(output.write(reinterpret_cast<const char*>(&value), sizeof(value)));
}

template<class T>
bool read_value(std::istream& input, T& value) {
    return bool(input.read(reinterpret_cast<char*>(&value), sizeof(value)));
}
}

bool ExplorationFogTile::has_feather() const {
    for (int y = 0; y < side; ++y) {
        for (int x = 0; x < side; ++x) {
            const auto own = at(x, y);
            if (own == 255) continue;
            for (int dy = -1; dy <= 1; ++dy)
                for (int dx = -1; dx <= 1; ++dx)
                    if (at(x + dx, y + dy) > own) return true;
        }
    }
    return false;
}

unsigned ExplorationFogTile::feather(int x, int y, double u, double v) const {
    const auto own = at(x, y);
    if (own == 255) return 0;
    const int dx = u < 0.5 ? -1 : 1;
    const int dy = v < 0.5 ? -1 : 1;
    const auto extra = [own](unsigned neighbor) { return neighbor > own ? neighbor - own : 0; };
    const auto across_x = extra(at(x + dx, y));
    const auto across_y = extra(at(x, y + dy));
    const auto diagonal = extra(at(x + dx, y + dy));
    if (!(across_x || across_y || diagonal)) return 0;

    // Interpolate toward the three neighboring cells over half a cell.
    // Only add fog, so smoothing never exposes anything outside the discovery mask.
    const auto ramp = [](double fraction) {
        const double t = 2 * std::abs(fraction - 0.5);
        return 0.5 * t * t * (3 - 2 * t);
    };
    const double a = ramp(u), b = ramp(v);
    const double added = 2 * (a * (1 - b) * across_x + (1 - a) * b * across_y + a * b * diagonal);
    return unsigned(255 * (std::min)(1.0, added / (255 - own)) + 0.5);
}

bool reveal_exploration(ExplorationTiles& tiles, double x, double z, int meters, ExplorationTiles* newly_explored) {
    if (!valid_position(x, z)) return false;
    const double reveal_radius = 100.0 * exploration_radius_meters(meters);
    constexpr int side = exploration_cells_per_tile;
    const auto first = hud_tile_at(x - reveal_radius, z - reveal_radius);
    const auto last = hud_tile_at(x + reveal_radius, z + reveal_radius);
    bool changed = false;
    for (int tz = first.z; tz <= last.z; ++tz) {
        for (int tx = first.x; tx <= last.x; ++tx) {
            std::uint64_t mask{};
            for (int row = 0; row < side; ++row) {
                const auto dz = (tz * side + row + 0.5) * exploration_cell_side - z;
                for (int column = 0; column < side; ++column) {
                    const auto dx = (tx * side + column + 0.5) * exploration_cell_side - x;
                    if (dx * dx + dz * dz <= reveal_radius * reveal_radius) mask |= exploration_bit(column, row);
                }
            }
            if (!mask) continue;
            const TileKey key{tx, tz};
            auto& discovered = tiles[key];
            const auto added = mask & ~discovered;
            if (!added) continue;
            discovered |= added;
            changed = true;
            if (newly_explored) newly_explored->emplace(key, added);
        }
    }
    return changed;
}

bool is_explored(const ExplorationTiles& tiles, double x, double z) noexcept {
    if (!valid_position(x, z)) return false;
    constexpr int side = exploration_cells_per_tile;
    const auto key = hud_tile_at(x, z);
    const auto found = tiles.find(key);
    return found != tiles.end() &&
        (found->second & exploration_bit(cell_at(x) - key.x * side, cell_at(z) - key.z * side));
}

std::vector<ExplorationBand> explored_bands(const ExplorationTiles& tiles) {
    constexpr int side = exploration_cells_per_tile;
    std::map<int, std::vector<ExplorationSpan>> rows;
    for (const auto& [key, mask] : tiles) {
        for (int z = 0; z < side; ++z) {
            if (((mask >> (z * side)) & 0xff) == 0) continue;
            auto& spans = rows[-(key.z * side + z) - 1];
            for (int x = 0; x < side; ++x) {
                if (!(mask & exploration_bit(x, z))) continue;
                const int left = key.x * side + x;
                if (!spans.empty() && spans.back().right == left) ++spans.back().right;
                else spans.push_back({left, left + 1});
            }
        }
    }
    std::vector<ExplorationBand> bands;
    for (auto& [y, spans] : rows) {
        if (!bands.empty() && bands.back().bottom == y && bands.back().spans == spans) ++bands.back().bottom;
        else bands.push_back({y, y + 1, std::move(spans)});
    }
    return bands;
}

bool write_exploration(std::ostream& output, std::uint64_t save_fingerprint, const ExplorationProgress& progress) {
    std::uint32_t count{};
    for (const auto& entry : progress) {
        if (entry.second.size() > max_tiles - count) return false;
        count += static_cast<std::uint32_t>(entry.second.size());
    }
    if (!output.write(magic.data(), magic.size()) || !write_value(output, save_fingerprint) ||
            !write_value(output, count)) return false;
    for (const auto& [world, tiles] : progress) {
        for (const auto& [key, mask] : tiles) {
            if (!write_value(output, world) || !write_value(output, std::int32_t(key.x)) ||
                    !write_value(output, std::int32_t(key.z)) || !write_value(output, mask)) return false;
        }
    }
    return true;
}

bool read_exploration(std::istream& input, std::uint64_t save_fingerprint, ExplorationProgress& progress) {
    auto signature = magic;
    std::uint64_t fingerprint{};
    std::uint32_t count{};
    if (!input.read(signature.data(), signature.size()) || signature != magic ||
            !read_value(input, fingerprint) || fingerprint != save_fingerprint ||
            !read_value(input, count) || count > max_tiles) return false;
    ExplorationProgress loaded;
    for (std::uint32_t i = 0; i < count; ++i) {
        std::uint64_t world{}, mask{};
        std::int32_t x{}, z{};
        if (!read_value(input, world) || !read_value(input, x) || !read_value(input, z) ||
                !read_value(input, mask) || !mask || x < -tile_limit || x > tile_limit ||
                z < -tile_limit || z > tile_limit || !loaded[world].emplace(TileKey{x, z}, mask).second)
            return false;
    }
    if (input.peek() != std::char_traits<char>::eof() || input.bad()) return false;
    progress = std::move(loaded);
    return true;
}
}
