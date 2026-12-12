#pragma once

#include "engine/tile_disk_cache.hpp"
#include "map/world_map.hpp"

namespace Gothic_II_Addon {
enum class AtlasDiskOperation { open, write, read, publish, read_detail, write_detail, discard };

struct AtlasDiskResult {
    AtlasDiskOperation operation;
    bool ok{}, ready{};
    std::vector<std::pair<std::size_t, HudTilePixels>> tiles;
    HudTilePixels detail;
};

void open_atlas_archive(std::uint64_t world, std::uint64_t revision, std::size_t slots, bool rebuild = false);
void write_atlas_tile(std::size_t slot, HudTilePixels pixels);
void read_atlas_tiles(std::vector<std::size_t> slots);
void publish_atlas_archive();
void read_atlas_detail(minimap::WorldMapTileId id);
void write_atlas_detail(minimap::WorldMapTileId id, HudTilePixels pixels);
std::optional<AtlasDiskResult> take_atlas_disk_result();
void discard_atlas_disk_work() noexcept;
void open_visited_atlas(std::uint64_t world, std::uint64_t revision, std::size_t slots);
void read_visited_tiles(std::vector<std::size_t> slots);
std::optional<AtlasDiskResult> take_visited_result();
void discard_visited_atlas() noexcept;
void stop_atlas_disk() noexcept;
}
