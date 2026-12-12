#pragma once

#include "engine/tile_disk_cache.hpp"
#include "map/world_map.hpp"

namespace BETTERMAP_ENGINE_NAMESPACE {
inline constexpr int npc_portrait_size = 128;
std::uint64_t cache_portrait(std::span<const std::uint32_t> pixels) noexcept;
std::vector<std::uint32_t> read_cached_portrait(std::uint64_t key) noexcept;

enum class AtlasDiskOperation { open, write, read, publish, read_detail, write_detail, probe_detail, discard };
inline constexpr std::size_t background_detail_limit = 1536; // Reserve 512 slots for explicit zooms.

struct AtlasDiskResult {
    AtlasDiskOperation operation;
    bool ok{}, ready{};
    std::vector<std::pair<std::size_t, HudTilePixels>> tiles;
    HudTilePixels detail;
    std::vector<std::pair<minimap::WorldMapTileId, HudTilePixels>> details;
};

void open_atlas_archive(std::uint64_t world, std::uint64_t revision, std::size_t slots, bool rebuild = false);
void write_atlas_tile(std::size_t slot, HudTilePixels pixels);
void read_atlas_tiles(std::vector<std::size_t> slots);
void publish_atlas_archive();
void read_atlas_detail(minimap::WorldMapTileId id);
void probe_atlas_detail(minimap::WorldMapTileId id);
void write_atlas_detail(minimap::WorldMapTileId id, HudTilePixels pixels);
std::optional<AtlasDiskResult> take_atlas_disk_result();
void discard_atlas_disk_work() noexcept;
void open_visited_atlas(std::uint64_t world, std::uint64_t revision, std::size_t slots);
void read_visited_tiles(std::vector<std::size_t> slots);
void read_visited_details(std::vector<minimap::WorldMapTileId> ids);
std::optional<AtlasDiskResult> take_visited_result();
void discard_visited_atlas() noexcept;
void stop_atlas_disk() noexcept;
}
