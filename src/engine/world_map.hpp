#pragma once

#include "engine/tile_disk_cache.hpp"
#include "engine/world_map_npcs.hpp"
#include "map/world_map.hpp"

#include <optional>
#include <span>

namespace BETTERMAP_ENGINE_NAMESPACE {
class oCWorld;
class zCTexture;

struct WorldMapTileRequest {
    int level;
    std::vector<minimap::TileKey> keys;
    minimap::TileKey nearest;
};

struct WorldMapInteriorTileRequest {
    minimap::TileKey key;
    std::size_t revision;
    int overview_level{}; // Nonzero packs a base tile into an overview page.
    int detail_level{};   // Subdivide detail tiles as the player zooms in.
};

struct WorldMapNavigation {
    std::optional<minimap::Point> destination;
    minimap::Point route_head{};
    std::span<const minimap::Point> remaining;
    std::uint64_t route_revision{};
    std::optional<MapNpcId> npc;
    std::optional<std::size_t> custom_pin;
};

WorldMapNavigation world_map_navigation() noexcept;
const minimap::WorldMapPyramid& world_map_pyramid() noexcept;
minimap::MapRect world_map_bounds() noexcept;
std::optional<minimap::MapRect> world_map_visible_area() noexcept;
int world_map_prewarm_level();
std::uint64_t world_map_identity() noexcept;
std::uint64_t world_map_identity_for(const oCWorld& world);
inline constexpr int world_map_cache_failed = -2;
inline constexpr int world_map_generation_failed = -3;
void set_world_map_progress(int percent) noexcept;
void clear_world_map_tiles() noexcept;
bool update_world_map(oCWorld& world, minimap::Vec3 position, minimap::Vec3 heading);
bool prepare_world_map(oCWorld& world);
bool world_map_is_open() noexcept;
bool browsing_world() noexcept;
bool world_map_shows_interior() noexcept;
std::optional<WorldMapInteriorTileRequest> world_map_interior_tile_request();
void set_world_map_interior_tile(WorldMapInteriorTileRequest request, std::vector<std::uint32_t> pixels);
void set_world_map_interior_overview(WorldMapInteriorTileRequest request, std::span<const minimap::Texel> pixels);
void set_world_map_key(int key) noexcept;
void set_world_map_animations(bool enabled) noexcept;
void set_world_map_surface_dimming(unsigned weight) noexcept;
void close_world_map() noexcept;
void reset_world_map() noexcept;
std::optional<WorldMapTileRequest> world_map_tile_request(minimap::Vec3 hero_position, bool building = false);
void set_world_map_tile(int level, HudTile tile);
void skip_world_map_detail(minimap::WorldMapTileId id);

zCTexture* upload_world_map_rgb(const minimap::Rgb* pixels, int side, zCTexture* format_source = nullptr);
// A reusable texture's reference transfers to the upload, including on failure.
zCTexture* upload_world_map_argb(std::span<const std::uint32_t> pixels, int side,
    zCTexture* reusable = nullptr, bool binary_alpha = false);
}
