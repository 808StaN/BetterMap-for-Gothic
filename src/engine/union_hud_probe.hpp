#pragma once

#include "engine/tile_disk_cache.hpp"

#include <cstdint>
#include <map>
#include <optional>

namespace BETTERMAP_ENGINE_NAMESPACE {
using InteriorTilePixels = std::shared_ptr<const std::vector<minimap::Texel>>;
using InteriorTileSet = std::map<minimap::TileKey, InteriorTilePixels>;
using DecorationTilePixels = std::shared_ptr<const std::vector<minimap::Texel>>;

bool has_union_hud_tile(minimap::TileKey key) noexcept;
bool union_hud_enabled() noexcept;
bool union_hud_surface_ready() noexcept;
bool set_union_hud_tile(const HudTile& tile);
bool needs_union_hud_decorations(minimap::TileKey key) noexcept;
void set_union_hud_decorations(minimap::TileKey key, DecorationTilePixels pixels);
void set_union_hud_interior(std::optional<InteriorTileSet> tiles, bool switch_floor);
double union_hud_detail_radius() noexcept;
bool needs_union_hud_detail(minimap::TileKey key) noexcept;
bool needs_union_hud_floor_detail(minimap::TileKey key, const InteriorTilePixels& floor) noexcept;
void set_union_hud_detail(minimap::TileKey key, HudTilePixels terrain, DecorationTilePixels decorations);
void set_union_hud_floor_detail(minimap::TileKey key, InteriorTilePixels floor, InteriorTilePixels detail);
void trim_union_hud_tiles(minimap::TileKey center, double reach) noexcept;
double union_hud_capture_radius() noexcept;
void redraw_union_hud(minimap::Vec3 position, minimap::Vec3 direction, double capture_ms,
    bool enclosed_world, std::uint64_t world_identity) noexcept;
bool refresh_union_hud_presentation() noexcept;
void read_union_hud_options(bool menu_preview);
void update_union_hud_zoom_input(bool gameplay) noexcept;
void __cdecl remove_union_hud_probe() noexcept;
void __cdecl shutdown_union_hud() noexcept;
void update_union_hud_probe() noexcept;
void __cdecl begin_union_hud_load() noexcept;
void __cdecl end_union_hud_load() noexcept;
}
