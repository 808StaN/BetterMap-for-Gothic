# Graph Report - Gothic Minimap - union plugin  (2026-12-19)

## Corpus Check
- 96 files · ~147,827 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 10 file(s) not represented in the graph (top: .bat 4, (none) 1, .vm 1)

## Summary
- 2526 nodes · 5750 edges · 243 communities (132 shown, 111 thin omitted)
- Extraction: 90% EXTRACTED · 10% INFERRED · 0% AMBIGUOUS · INFERRED: 592 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `6f79eba1`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- TileModels
- GroundItem
- release_texture
- EnclosedFloorSurvey
- Rgb
- world_map_route.cpp
- common.ps1
- Pin
- InteriorPlan
- log_line
- union_hud_probe.cpp
- algorithm
- Gothic Minimap
- hud_layout.cpp
- World-aligned tiled HUD runtime evidence
- read_union_hud_options
- Pinned Gothic API
- Union paired flat and textured BMP probe
- Union bounded BSP runtime verification
- Union Game_Loop runtime verification
- Microsoft Detours MIT
- PE32 x86 and map preview tests
- Pinned Union API
- Union diagnostic probe variants
- GD3D11 renderer research
- Pinned Gothic API engine entry points
- ZenKit offline ZEN decoding
- Archolos render detour diagnostics
- Khorinis?Jharkendar BSP round-trip smoke test
- Bounded BSP scan and soft deadline
- Textured HUD NoTR runtime verification
- Cumulative diagnostic modes and independent mode 6
- Safe DLL and VDF deployment
- Gothic API BSD-3-Clause with legacy header banners
- Texture
- world_map_autorun.cpp
- WorldMapInterior
- map_installation_fingerprint
- Vec3
- Archive
- zoom_keys.cpp
- Preview
- NpcDestination
- AtlasDisk
- preview.cpp
- FloorTile
- InteriorTileCapture
- world_map_interior.cpp
- TerrainTile
- language.cpp
- Capture
- DetailHeader
- TileDiskCache
- TextureFormat
- ItemPlacement
- npc_services.hpp
- NpcSearch
- OceanCrop
- MapRect
- engine/exploration.cpp
- Layout
- TerrainRequest
- WorldInteriorSurvey
- bsp_capture.cpp
- MapNpc
- texture_for
- world_map_npcs.cpp
- HudTiming
- InteriorTile
- zCTexture
- interior_map.cpp
- ItemSearch
- world_map_pins.hpp
- world_map_is_open
- interior_plan.hpp
- update_world_map
- HudRowFilter
- Point
- Pixels
- world_map_portrait.cpp
- hud_layout.hpp
- ItemKind
- Region
- world_map_disk.cpp
- Command
- Row
- MinimapRouteLayer
- skin_positions
- plugin.cpp
- settings_menu_scroll.cpp
- tile_disk_cache.hpp
- ExplorationFogTile
- world_map.cpp
- CachedHudTile
- ExplorationFade
- map/exploration.cpp
- algorithm
- InteriorTileStamp
- ram_overlay.hpp
- preview.hpp
- map/exploration.hpp
- time_point
- TileValidation
- texture.cpp
- NpcPortraitTexture
- TileLayers
- WorldMapTileId
- ColorSample
- World
- NpcAttitudeScripts
- route_stroke.hpp
- Binding
- HudRotation
- skin_positions
- generate-pin-art.py
- DiskTileBatch
- ram_counter.cpp
- ExplorationBand
- TestInstallation
- tile_disk_cache.cpp
- WorldMapRoute
- world_map_items.cpp
- TileHeader
- render_portrait
- InteriorTileCapture
- engine/world_map.hpp
- cmath
- CachedPortrait
- ItemSource
- BetterMap on Steam Workshop
- WorldMapCamera
- AtlasDiskOperation
- Header
- .Blit
- Triangle
- Read
- TileKey
- TileKey
- windows
- zgothicapi
- FogView
- CreaturePortrait
- cstring
- item_search.hpp
- Run
- ItemGroup
- world_map_npcs.hpp
- WorldMapLod
- Sample
- ULONGLONG
- CompassLabels
- InventoryBehavior
- .project_sample
- LegacyKey

## God Nodes (most connected - your core abstractions)
1. `Vec3` - 116 edges
2. `main()` - 100 edges
3. `Point` - 80 edges
4. `log_line()` - 61 edges
5. `update_world_map()` - 53 edges
6. `span` - 50 edges
7. `MapRect` - 49 edges
8. `TileKey` - 48 edges
9. `Rgb` - 47 edges
10. `EnclosedFloorSurvey` - 42 edges

## Surprising Connections (you probably didn't know these)
- `main()` --calls--> `sun_blocker_name()`  [INFERRED]
  tests/map_preview_tests.cpp → src/engine/map_material.hpp
- `main()` --calls--> `cropped_level()`  [INFERRED]
  tests/map_preview_tests.cpp → src/engine/ocean_crop.hpp
- `main()` --calls--> `is_world_save()`  [INFERRED]
  tests/map_preview_tests.cpp → src/engine/world_archive.hpp
- `main()` --calls--> `read_world_geometry()`  [INFERRED]
  tests/map_preview_tests.cpp → src/engine/world_archive.hpp
- `main()` --calls--> `exploration_bit()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/exploration.hpp

## Import Cycles
- None detected.

## Communities (243 total, 111 thin omitted)

### Community 0 - "TileModels"
Cohesion: 0.09
Nodes (18): draw_model_surface(), TileModels, excluded, face, front_facing_canopy, leaf_index, node_index, node_visual_id (+10 more)

### Community 1 - "GroundItem"
Cohesion: 0.13
Nodes (12): GroundItem, amount, empty_site, instance, key, kind, locked, meters (+4 more)

### Community 2 - "release_texture"
Cohesion: 0.10
Nodes (27): current_tiles(), exploration_bands(), exploration_fades(), exploration_tiles(), renderer_surface_lost(), clear_interior_tiles(), close_world_map(), draw_exploration_fog() (+19 more)

### Community 3 - "EnclosedFloorSurvey"
Cohesion: 0.07
Nodes (15): EnclosedFloorSurvey::take_plan(), EnclosedFloorSurvey, columns_, floor_count_, next_, next_column_, origin_, pending_ (+7 more)

### Community 4 - "Rgb"
Cohesion: 0.13
Nodes (12): draw_pin_icon(), Face, color, points, texture, Rgb, b, g (+4 more)

### Community 5 - "world_map_route.cpp"
Cohesion: 0.21
Nodes (17): can_walk_connector(), closest_waypoints(), copy_position(), find_route(), find_world_map_floor_route(), find_world_map_item_route(), find_world_map_npc_route(), find_world_map_route() (+9 more)

### Community 6 - "common.ps1"
Cohesion: 0.14
Nodes (11): Get-GameCandidates(), Get-RegistryValue(), Get-SteamLibraries(), Invoke-Tool(), Publish-StagedFile(), Resolve-GameRoot(), Test-UnionGame(), Assert-NoOtherMapPlugin() (+3 more)

### Community 7 - "Pin"
Cohesion: 0.15
Nodes (13): NpcLink, session, symbol, unique, Pin, description, floor, hidden (+5 more)

### Community 8 - "InteriorPlan"
Cohesion: 0.08
Nodes (16): InteriorPlan, center_, default_reach, floors_, grid_center_, half_, InteriorPlan::InteriorPlan(), max_step (+8 more)

### Community 9 - "log_line"
Cohesion: 0.09
Nodes (31): log_line(), begin_union_hud_load(), end_union_hud_load(), update_union_hud_probe(), begin_exploration_save_load(), install_exploration_hooks(), update_exploration(), Trace (+23 more)

### Community 10 - "union_hud_probe.cpp"
Cohesion: 0.11
Nodes (31): clear_zoom_notice(), Clock, compose_terrain(), compose_terrain_frame(), elapsed_ms(), has_union_hud_tile(), hud_dimensions(), hud_terrain_radius() (+23 more)

### Community 11 - "algorithm"
Cohesion: 0.22
Nodes (7): WorldMapNavigation, custom_pin, destination, npc, remaining, route_head, route_revision

### Community 12 - "Gothic Minimap"
Cohesion: 0.13
Nodes (11): Compatibility diagnostics, Geometry proof, Standalone geometry proof, Floor-aware local maps, Technical implementation plan, BSP leaf and polygon collections, Engine research, Win32 build and CTest evidence (+3 more)

### Community 13 - "hud_layout.cpp"
Cohesion: 0.13
Nodes (26): arrow_screen_size(), argb(), arrow_at(), arrow_pixel(), arrow_texture_pixel(), bezel_at(), bezel_pixel(), destination_pin_at() (+18 more)

### Community 14 - "World-aligned tiled HUD runtime evidence"
Cohesion: 0.40
Nodes (5): ARGB4444 ordered dithering fallback, HUD area filter and antialiasing, World-aligned tiled HUD runtime evidence, Union HUD runtime verification, Union tiled HUD probe

### Community 15 - "read_union_hud_options"
Cohesion: 0.15
Nodes (19): exploration_enabled(), set_exploration_animations(), set_exploration_enabled(), set_exploration_radius(), pack_argb4444(), prepare_navigation_route(), prepare_navigation_textures(), read_union_hud_options() (+11 more)

### Community 16 - "Pinned Gothic API"
Cohesion: 0.50
Nodes (3): Pinned Gothic API, GothicMinimap build target, map_preview static library

### Community 17 - "Union paired flat and textured BMP probe"
Cohesion: 0.67
Nodes (3): Union paired BMP runtime verification, Union flat BMP probe, Union paired flat and textured BMP probe

### Community 39 - "Texture"
Cohesion: 0.14
Nodes (10): Entry, position, texture, Texture::fully_transparent(), Texture, height_, max_mip_side, max_side (+2 more)

### Community 40 - "world_map_autorun.cpp"
Cohesion: 0.07
Nodes (36): AutorunInput, can_run(), configure_hooks(), continue_running(), feet_position(), gameplay_available(), hold_world_map_enter(), InputState (+28 more)

### Community 41 - "WorldMapInterior"
Cohesion: 0.12
Nodes (8): Column, first, floors, WorldMapInterior, columns_, direction_, next_, pending_

### Community 42 - "map_installation_fingerprint"
Cohesion: 0.21
Nodes (7): Candidate, cached, geometry, region, slot_path(), TileFingerprint, value

### Community 43 - "Vec3"
Cohesion: 0.25
Nodes (17): span, Vec3, x, y, z, advance_world_map_route(), world_map_remaining_distance(), world_map_route_distance() (+9 more)

### Community 44 - "Archive"
Cohesion: 0.15
Nodes (11): HudTilePixels, map_tile_checksum(), Archive, assets_, current_details_, header_, input_, output_ (+3 more)

### Community 45 - "zoom_keys.cpp"
Cohesion: 0.18
Nodes (21): read_exploration_radius(), reset_settings_menu_scroll(), zCMenu, adjust_exploration_radius(), adjust_language(), check_activation_key_released(), configure_hook(), consume_menu_key() (+13 more)

### Community 46 - "Preview"
Cohesion: 0.09
Nodes (15): Preview::bmp(), Preview::overlay_pixels(), Preview, detail_size, floor_, height_, interior_above_floor, interior_below_floor (+7 more)

### Community 47 - "NpcDestination"
Cohesion: 0.50
Nodes (4): NpcDestination, id, routed_approximate, routed_position

### Community 48 - "AtlasDisk"
Cohesion: 0.09
Nodes (18): AtlasDisk, changed_, generation_, mutex_, pending_, result_, stopped_, thread_ (+10 more)

### Community 49 - "preview.cpp"
Cohesion: 0.22
Nodes (7): palette(), edge(), finite(), MapVertex, position, uv, slope_shade()

### Community 50 - "FloorTile"
Cohesion: 0.17
Nodes (13): floor_at_time(), FloorTile, current, detail, detail_arrived, detail_ready, previous, previous_detail (+5 more)

### Community 51 - "InteriorTileCapture"
Cohesion: 0.11
Nodes (16): InteriorTileCapture, bsp_done, capture, keys, models, snapshot, stamp, InteriorMapSnapshot (+8 more)

### Community 53 - "TerrainTile"
Cohesion: 0.20
Nodes (10): TerrainTile, arrived, decorations, decorations_arrived, decorations_ready, detail_arrived, detail_ready, detailed_decorations (+2 more)

### Community 54 - "language.cpp"
Cohesion: 0.13
Nodes (14): catalog(), cycle(), display_name(), encode(), field(), identify(), initialize(), Language (+6 more)

### Community 55 - "Capture"
Cohesion: 0.08
Nodes (25): Capture, decoded, detailed, faces, flat, forward, frames, leaf_index (+17 more)

### Community 56 - "DetailHeader"
Cohesion: 0.25
Nodes (8): DetailHeader, assets, checksum, level, revision, version, x, z

### Community 57 - "TileDiskCache"
Cohesion: 0.14
Nodes (10): discard_tile_disk_reads(), TileDiskCache, changed_, mutex_, pending_, ready_, serial_, stopped_ (+2 more)

### Community 58 - "TextureFormat"
Cohesion: 0.14
Nodes (14): TextureFormat, abgr8, argb1555, argb4444, argb8, bgr8, bgra8, dxt1 (+6 more)

### Community 59 - "ItemPlacement"
Cohesion: 0.25
Nodes (5): ItemPlacement, dont_render, hidden, item, y

### Community 60 - "npc_services.hpp"
Cohesion: 0.14
Nodes (21): available(), checks_unlearned(), Code, evaluate(), Function, code, name, returns (+13 more)

### Community 61 - "NpcSearch"
Cohesion: 0.14
Nodes (14): NpcSearch, confirm, dirty, first, hits, length, open, selected (+6 more)

### Community 62 - "OceanCrop"
Cohesion: 0.07
Nodes (25): cropped_level(), Edges, east, north, south, west, OceanCrop, budget (+17 more)

### Community 63 - "MapRect"
Cohesion: 0.04
Nodes (50): ControlsLayout, button, column_gap, input_width, line_height, padding, panel, section_gap (+42 more)

### Community 64 - "engine/exploration.cpp"
Cohesion: 0.15
Nodes (18): browse_exploration(), configure_hooks(), CopyToCurrent, exploration_fog_tile(), exploration_revision(), on_copy_to_current(), on_save(), remove_exploration_hooks() (+10 more)

### Community 65 - "Layout"
Cohesion: 0.09
Nodes (15): draw_scrollbar(), Layout, back, back_y, bar_left, bar_width, bottom, count (+7 more)

### Community 66 - "TerrainRequest"
Cohesion: 0.06
Nodes (32): terrain_mask(), TerrainFrame, capacity, compose_ms, composed, dimming, pixels, projection (+24 more)

### Community 67 - "WorldInteriorSurvey"
Cohesion: 0.10
Nodes (17): world_map_interior_epoch(), WorldInteriorSurvey, enclosed, enclosed_geometry_done, epoch, feet, floor_change, focused_floor (+9 more)

### Community 68 - "bsp_capture.cpp"
Cohesion: 0.13
Nodes (19): capture_minimap_frame(), capture_union_bmp_once(), Clock, copy_vector(), fingerprint_polygon(), InteriorTileCache, is_baked_canopy_backface(), map_polygon() (+11 more)

### Community 69 - "MapNpc"
Cohesion: 0.12
Nodes (14): MapNpc, approximate, attitude, can_talk, guild, id, MapNpc::marker_position(), max_hp (+6 more)

### Community 70 - "texture_for"
Cohesion: 0.27
Nodes (7): texture_for(), invisible_ocean_helper(), classic_face(), compiled_texture_name(), compiled_world_texture_name(), read_compiled_world_texture(), read_world_texture()

### Community 71 - "world_map_npcs.cpp"
Cohesion: 0.17
Nodes (17): Attitude, attitude_to_hero(), copy_position(), engine_activation_position(), filter_option(), map_attitude(), NpcLocation, routine (+9 more)

### Community 72 - "HudTiming"
Cohesion: 0.17
Nodes (10): HudTiming, capture, compose, latency, since, texture, Timing, count (+2 more)

### Community 73 - "InteriorTile"
Cohesion: 0.07
Nodes (35): click_pins(), destination_custom_pin(), DestinationClick, pin, pixel, tick, draw_custom_pins(), hovered_npc_group() (+27 more)

### Community 74 - "zCTexture"
Cohesion: 0.15
Nodes (17): attach_panel(), HudDimensions, height, texture_size, width, HudFormat, dithered, full_color (+9 more)

### Community 75 - "interior_map.cpp"
Cohesion: 0.14
Nodes (19): advance_enclosed_geometry(), begin_plan(), Clock, collect_interior_waypoints(), confirm_floor_change(), confirm_mode(), different_floor(), focus_world_interior() (+11 more)

### Community 76 - "ItemSearch"
Cohesion: 0.12
Nodes (16): ItemSearch, categories, counts, dirty, first, grouped_scale, groups, hits (+8 more)

### Community 78 - "world_map_pins.hpp"
Cohesion: 0.24
Nodes (6): follow(), read(), refresh_links(), unique_instance(), write(), zCTexture

### Community 81 - "world_map_is_open"
Cohesion: 0.29
Nodes (3): MinimapView, RamView, world_map_is_open()

### Community 83 - "update_world_map"
Cohesion: 0.11
Nodes (36): exploration_visible(), add_pin_at(), reset_world_map_autorun(), set_world_map_autorun_input_enabled(), can_route_to_pin(), choose_search_result(), click_items(), click_map() (+28 more)

### Community 84 - "HudRowFilter"
Cohesion: 0.20
Nodes (9): hud_filter_axis(), hud_filter_pixel(), HudRowFilter, rows, source_rows, TileTap, local, tile (+1 more)

### Community 85 - "Point"
Cohesion: 0.16
Nodes (22): diamond(), draw_arrow(), draw_destination_pin(), draw_pin_sprite(), draw_route(), draw_triangle(), item_at(), ItemMarker (+14 more)

### Community 86 - "Pixels"
Cohesion: 0.17
Nodes (12): CachedPortrait, appearance, has_model, pixels, exact_portrait(), map_npc_portrait_key(), Pixels, argb (+4 more)

### Community 88 - "world_map_portrait.cpp"
Cohesion: 0.21
Nodes (5): DetachedModel, has_compiled_visual(), load_detached_npc_model(), ReleasePrototype, ReleaseVisual

### Community 89 - "hud_layout.hpp"
Cohesion: 0.12
Nodes (14): hud_layout(), hud_pin_placement(), hud_rgb555(), HudLayout, center, half, HudPinPlacement, edge_weight (+6 more)

### Community 91 - "ItemKind"
Cohesion: 0.13
Nodes (13): ItemKind, ammo, armor, chest, document, food, jewelry, other (+5 more)

### Community 93 - "Region"
Cohesion: 0.11
Nodes (15): AtlasCapture, capture, models, terrain_done, DecorationCapture, capture, complete, key (+7 more)

### Community 94 - "world_map_disk.cpp"
Cohesion: 0.15
Nodes (20): cache_portrait(), discard_atlas_disk_work(), discard_visited_atlas(), open_atlas_archive(), open_visited_atlas(), portrait_hash(), portrait_path(), publish_atlas_archive() (+12 more)

### Community 95 - "Command"
Cohesion: 0.17
Nodes (12): Command, detail, details, operation, pixels, read_only, rebuild, requested (+4 more)

### Community 96 - "Row"
Cohesion: 0.18
Nodes (10): Row, control, heading, heading_height, height, label, label_height, start (+2 more)

### Community 97 - "MinimapRouteLayer"
Cohesion: 0.13
Nodes (11): MinimapRouteLayer, coverage, fog_revision, half, offset, pixels, projection, retry (+3 more)

### Community 99 - "skin_positions"
Cohesion: 0.28
Nodes (11): MapNpcId, instance, token, find_portrait_npc(), inspect_appearance(), log_portrait_status(), model_asset(), npc_model() (+3 more)

### Community 100 - "plugin.cpp"
Cohesion: 0.05
Nodes (45): begin_minimap_load(), end_minimap_load(), invalidate(), minimap_is_loading(), oCGame, reset_minimap_capture(), set_flat_minimap(), can_draw() (+37 more)

### Community 102 - "settings_menu_scroll.cpp"
Cohesion: 0.30
Nodes (10): cursor_position(), drag_to(), font_height(), keep_selection_visible(), measure(), move_y(), render_settings_menu(), sample_scrollbar_colors() (+2 more)

### Community 103 - "tile_disk_cache.hpp"
Cohesion: 0.16
Nodes (5): HudTile, key, pixels, is_world_save(), read_world_geometry()

### Community 104 - "ExplorationFogTile"
Cohesion: 0.15
Nodes (8): FogTexture, fog, ready, texture, ExplorationFogTile::has_feather(), ExplorationFogTile, side, weights

### Community 105 - "world_map.cpp"
Cohesion: 0.08
Nodes (39): AtlasKey, AtlasView, baseline_level(), can_open_map(), center_of(), clear_world_map_tiles(), confirm_pin_dialog(), ControlHelpLine (+31 more)

### Community 106 - "CachedHudTile"
Cohesion: 0.31
Nodes (8): CachedHudTile, geometry, tile, read_tile(), save_disk_tile(), Write, write_tile(), world

### Community 107 - "ExplorationFade"
Cohesion: 0.40
Nodes (4): ExplorationFade, bands, start, tiles

### Community 108 - "map/exploration.cpp"
Cohesion: 0.42
Nodes (4): read_exploration(), read_value(), write_exploration(), write_value()

### Community 109 - "algorithm"
Cohesion: 0.13
Nodes (12): instructions(), symbol_at(), classify(), ItemFields, base, category, description, flags (+4 more)

### Community 110 - "InteriorTileStamp"
Cohesion: 0.18
Nodes (10): PolygonBounds, max_x, max_z, min_x, min_z, PolygonStamp, applied, bounds (+2 more)

### Community 112 - "ram_overlay.hpp"
Cohesion: 0.31
Nodes (5): RamTiles, bytes, seen, update_ram_overlay(), count_atlas_pixels()

### Community 115 - "map/exploration.hpp"
Cohesion: 0.21
Nodes (10): cell_at(), exploration_bit(), exploration_radius_meters(), ExplorationProgress, ExplorationTiles, explored_bands(), is_explored(), reveal_exploration() (+2 more)

### Community 116 - "time_point"
Cohesion: 0.24
Nodes (5): overlaps(), overlaps_leaf(), prepare_world_interior(), step_tile(), update_interior_tiles()

### Community 117 - "TileValidation"
Cohesion: 0.09
Nodes (15): TileValidation, active, candidates, leaf_index, poly_index, polygons, read_ms, started (+7 more)

### Community 119 - "texture.cpp"
Cohesion: 0.35
Nodes (7): Byte, expand(), little16(), mix(), rgb565(), unpack(), unpack_block()

### Community 120 - "NpcPortraitTexture"
Cohesion: 0.39
Nodes (6): map_npc_portrait_texture(), NpcPortraitTexture, texture, uv, saved_portrait_texture(), uploaded_portrait()

### Community 122 - "TileLayers"
Cohesion: 0.11
Nodes (18): TerrainPixels, TileLayers, decoration_weight, decorations, detail_weight, detailed_decorations, detailed_floor, detailed_previous_floor (+10 more)

### Community 123 - "WorldMapTileId"
Cohesion: 0.12
Nodes (12): AtlasSchedule, leaves_, ready_, remaining_, AtlasWork, cost_, finished_, total_ (+4 more)

### Community 125 - "ColorSample"
Cohesion: 0.17
Nodes (9): ColorSample, b, g, r, weight, ScrollbarColors, edge, thumb (+1 more)

### Community 126 - "World"
Cohesion: 0.15
Nodes (13): read(), Registry, snapshot(), World, bounds, center, extra_levels, level (+5 more)

### Community 127 - "NpcAttitudeScripts"
Cohesion: 0.17
Nodes (12): NpcAttitudeScripts, addon_world, attack_state, bandit_armor, current_level, has_bandit_disguise, ignores_armor, ignores_fake_guild (+4 more)

### Community 130 - "route_stroke.hpp"
Cohesion: 0.17
Nodes (10): clip_route_pixel_to_circle(), round_route(), route_coverage_argb(), route_line_position(), RouteCoverage, core, outline, RouteLinePosition (+2 more)

### Community 131 - "Binding"
Cohesion: 0.33
Nodes (6): Binding, default_index, label_item, legacy_option, scan_code_option, value_item

### Community 132 - "HudRotation"
Cohesion: 0.13
Nodes (17): DecorationTilePixels, draw_compass_labels(), draw_hud_quad(), draw_minimap_pins(), draw_navigation_pin(), draw_player_arrow(), draw_square_fallback(), hud_depth() (+9 more)

### Community 133 - "skin_positions"
Cohesion: 0.25
Nodes (7): Portrait, bottom, faces, left, right, textures, top

### Community 135 - "DiskTileBatch"
Cohesion: 0.31
Nodes (5): DiskTileBatch, read_ms, tiles, take_disk_tiles(), restore()

### Community 136 - "ram_counter.cpp"
Cohesion: 0.28
Nodes (3): bettermap_live_bytes(), operator delete(), operator new()

### Community 140 - "ExplorationBand"
Cohesion: 0.22
Nodes (7): ExplorationBand, bottom, spans, top, ExplorationSpan, left, right

### Community 143 - "TestInstallation"
Cohesion: 0.18
Nodes (7): stop_tile_disk_cache(), stop_atlas_disk(), TestInstallation, root, source, staged, steamapps

### Community 144 - "tile_disk_cache.cpp"
Cohesion: 0.36
Nodes (7): Clock, map_installation_fingerprint(), staged_volume(), volume_header(), volume_name(), VolumeHeader, WorkshopSources

### Community 147 - "WorldMapRoute"
Cohesion: 0.24
Nodes (7): oCNpc, oCWorld, WorldMapRoute, first_nonwalking_point, npc_target, points, reaches_pin

### Community 149 - "world_map_items.cpp"
Cohesion: 0.19
Nodes (13): dig_site(), dig_site_is_buried(), distance_to(), map_item_exists(), near_waypoint(), on_ground(), read_rewards(), RewardSite (+5 more)

### Community 158 - "TileHeader"
Cohesion: 0.25
Nodes (7): TileHeader, checksum, format_id, geometry, world, x, z

### Community 159 - "render_portrait"
Cohesion: 0.18
Nodes (6): portrait_texture(), render_portrait(), skin_positions(), skin_texture_state(), standing_animation(), standing_bones()

### Community 163 - "InteriorTileCapture"
Cohesion: 0.22
Nodes (7): interior_stamp(), InteriorTileEntry, pixels, stamp, InteriorTileStamp, cells, hash

### Community 166 - "engine/world_map.hpp"
Cohesion: 0.25
Nodes (6): oCWorld, WorldMapTileRequest, keys, level, nearest, zCTexture

### Community 167 - "cmath"
Cohesion: 0.20
Nodes (3): npc_marker_position(), npc_route_target_moved(), npc_search_key()

### Community 169 - "CachedPortrait"
Cohesion: 0.29
Nodes (6): CreatureAppearance, details, instance, PortraitAppearance, creature, exact

### Community 172 - "ItemSource"
Cohesion: 0.22
Nodes (8): ItemTarget, instance, source, token, ItemSource, chest, ground, treasure

### Community 173 - "BetterMap on Steam Workshop"
Cohesion: 0.40
Nodes (4): BetterMap on Steam Workshop, First upload only, Prepare a release, Updates

### Community 175 - "WorldMapCamera"
Cohesion: 0.12
Nodes (13): LiveMap, camera, enclosed, id, interior, pyramid, title, WorldMapCamera (+5 more)

### Community 178 - "AtlasDiskOperation"
Cohesion: 0.20
Nodes (8): AtlasDiskOperation, discard, open, publish, read, read_detail, write, write_detail

### Community 179 - "Header"
Cohesion: 0.29
Nodes (6): Header, assets, revision, slots, version, world

### Community 182 - ".Blit"
Cohesion: 0.19
Nodes (32): bottom_map_button_row(), controls_layout(), draw_checkbox(), draw_controls(), draw_interior_button(), draw_item_search(), draw_item_tooltip(), draw_map_panel() (+24 more)

### Community 183 - "Triangle"
Cohesion: 0.29
Nodes (7): Triangle, a, b, c, cursor, first, last

### Community 184 - "Read"
Cohesion: 0.29
Nodes (6): Read, keys, serial, side, world, request_disk_tiles()

### Community 186 - "TileKey"
Cohesion: 0.11
Nodes (27): world_map_pyramid(), hud_distance_to_tile(), hud_fade_weight(), hud_filter_radius(), hud_mix_overlay(), hud_mix_rgb(), hud_tile_bounds(), hud_tile_region() (+19 more)

### Community 187 - "TileKey"
Cohesion: 0.19
Nodes (10): needs_union_hud_decorations(), needs_union_hud_detail(), TileKey, x, z, interior_overview_level(), interior_overview_page(), write_interior_overview_patch() (+2 more)

### Community 188 - "windows"
Cohesion: 0.11
Nodes (3): system_path(), migrate_cache_directory(), DllMain()

### Community 190 - "FogView"
Cohesion: 0.33
Nodes (5): FogView, fade_time, first, last, revision

### Community 191 - "CreaturePortrait"
Cohesion: 0.33
Nodes (4): CreaturePortrait, ambiguous, model_asset, pixels

### Community 192 - "cstring"
Cohesion: 0.33
Nodes (4): inspect(), Instruction, op, value

### Community 194 - "item_search.hpp"
Cohesion: 0.25
Nodes (5): oCWorld, zCRenderer, zCTexture, item_key(), plant_instance()

### Community 195 - "Run"
Cohesion: 0.40
Nodes (3): Run, argb, count

### Community 196 - "ItemGroup"
Cohesion: 0.40
Nodes (4): ItemGroup, center, count, index

### Community 197 - "world_map_npcs.hpp"
Cohesion: 0.18
Nodes (9): draw_map_npc(), MapNpcAttitude, angry, friendly, hostile, neutral, oCNpc, oCWorld (+1 more)

### Community 199 - "WorldMapLod"
Cohesion: 0.36
Nodes (4): WorldMapLod, from, start, target

### Community 200 - "Sample"
Cohesion: 0.40
Nodes (5): Sample, key, position, queued, y

### Community 203 - "ULONGLONG"
Cohesion: 0.11
Nodes (24): world_map_interior_plan(), AtlasTile, fade_start, last_seen, pixels, retry_upload, texture, draw_interior_atlas() (+16 more)

### Community 222 - "CompassLabels"
Cohesion: 0.50
Nodes (4): CompassLabels, all, none, north_only

### Community 234 - "InventoryBehavior"
Cohesion: 0.50
Nodes (4): InventoryBehavior, hide, keep_position, move_left

### Community 236 - "LegacyKey"
Cohesion: 0.67
Nodes (3): LegacyKey, code, name

## Knowledge Gaps
- **797 isolated node(s):** `last_player_reason`, `attack_state`, `ignores_armor`, `ignores_fake_guild`, `current_level` (+792 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1116 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **111 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `Vec3` to `GroundItem`, `EnclosedFloorSurvey`, `world_map_route.cpp`, `InteriorPlan`, `log_line`, `union_hud_probe.cpp`, `hud_layout.cpp`, `WorldMapRoute`, `world_map_items.cpp`, `render_portrait`, `cmath`, `world_map_autorun.cpp`, `WorldMapInterior`, `NpcDestination`, `preview.cpp`, `world_map_interior.cpp`, `Capture`, `Triangle`, `TileKey`, `OceanCrop`, `TerrainRequest`, `WorldInteriorSurvey`, `bsp_capture.cpp`, `MapNpc`, `world_map_npcs.cpp`, `Sample`, `zCTexture`, `interior_map.cpp`, `ULONGLONG`, `update_world_map`, `hud_layout.hpp`, `plugin.cpp`, `world_map.cpp`, `preview.hpp`, `time_point`?**
  _High betweenness centrality (0.124) - this node is a cross-community bridge._
- **Are the 93 inferred relationships involving `main()` (e.g. with `sun_blocker_name()` and `cropped_level()`) actually correct?**
  _`main()` has 93 INFERRED edges - model-reasoned connections that need verification._
- **What connects `last_player_reason`, `attack_state`, `ignores_armor` to the rest of the system?**
  _797 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `TileModels` be split into smaller, more focused modules?**
  _Cohesion score 0.08831908831908832 - nodes in this community are weakly interconnected._
- **Why does `log_line()` connect `log_line` to `release_texture`, `union_hud_probe.cpp`, `read_union_hud_options`, `world_map_autorun.cpp`, `Archive`, `zoom_keys.cpp`, `AtlasDisk`, `.Blit`, `windows`, `OceanCrop`, `engine/exploration.cpp`, `bsp_capture.cpp`, `texture_for`, `world_map_npcs.cpp`, `zCTexture`, `interior_map.cpp`, `update_world_map`, `skin_positions`, `plugin.cpp`, `world_map.cpp`, `CachedHudTile`, `time_point`?**
  _High betweenness centrality (0.064) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `log_line()` (e.g. with `begin_union_hud_load()` and `capture_minimap_frame()`) actually correct?**
  _`log_line()` has 59 INFERRED edges - model-reasoned connections that need verification._
- **Should `GroundItem` be split into smaller, more focused modules?**
  _Cohesion score 0.13333333333333333 - nodes in this community are weakly interconnected._