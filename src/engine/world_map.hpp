#pragma once

#include "engine/tile_disk_cache.hpp"
#include "map/world_map.hpp"

#include <span>

namespace Gothic_II_Addon {
class oCWorld;
class zCTexture;

struct WorldMapTileRequest {
    int level;
    std::vector<minimap::TileKey> keys;
    minimap::TileKey nearest;
};

bool update_world_map(oCWorld& world, minimap::Vec3 position, minimap::Vec3 heading);
bool world_map_is_open() noexcept;
void set_world_map_key(int key) noexcept;
void close_world_map() noexcept;
void reset_world_map() noexcept;
std::optional<WorldMapTileRequest> world_map_tile_request();
std::optional<WorldMapTileRequest> world_map_decoration_request();
void set_world_map_tile(int level, HudTile tile);
void set_world_map_decorations(int level, minimap::TileKey key, std::span<const minimap::Texel> pixels);

zCTexture* upload_world_map_rgb(const minimap::Rgb* pixels, int side, zCTexture* format_source = nullptr);
zCTexture* upload_world_map_argb(std::span<const std::uint32_t> pixels, int side);
}
