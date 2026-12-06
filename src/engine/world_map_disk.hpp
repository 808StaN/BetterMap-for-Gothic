#pragma once

#include "engine/tile_disk_cache.hpp"

namespace Gothic_II_Addon {
enum class AtlasDiskOperation { open, write, read, publish, discard };

struct AtlasDiskResult {
    AtlasDiskOperation operation;
    bool ok{}, ready{};
    std::vector<std::pair<std::size_t, HudTilePixels>> tiles;
};

void open_atlas_archive(std::uint64_t world, std::uint64_t revision, std::size_t slots, bool rebuild = false);
void write_atlas_tile(std::size_t slot, HudTilePixels pixels);
void read_atlas_tiles(std::vector<std::size_t> slots);
void publish_atlas_archive();
std::optional<AtlasDiskResult> take_atlas_disk_result();
void discard_atlas_disk_work() noexcept;
void stop_atlas_disk() noexcept;
}
