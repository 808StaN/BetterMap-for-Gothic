# Graph Report - Gothic Minimap - union plugin  (2026-12-19)

## Corpus Check
- 96 files · ~148,593 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 10 file(s) not represented in the graph (top: .bat 4, (none) 1, .vm 1)

## Summary
- 2537 nodes · 5770 edges · 256 communities (133 shown, 123 thin omitted)
- Extraction: 90% EXTRACTED · 10% INFERRED · 0% AMBIGUOUS · INFERRED: 587 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `96ed18f8`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- TileModels
- GroundItem
- InteriorTile
- EnclosedFloorSurvey
- WorldMapPyramid
- world_map_route.cpp
- common.ps1
- .Blit
- InteriorPlan
- log_line
- read_union_hud_options
- algorithm
- Gothic Minimap
- hud_layout.cpp
- World-aligned tiled HUD runtime evidence
- union_hud_probe.cpp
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
- update_world_map
- map_installation_fingerprint
- Vec3
- Archive
- zoom_keys.cpp
- Preview
- NpcSearchHit
- AtlasDisk
- preview.cpp
- FloorTile
- InteriorMapSnapshot
- TileKey
- TerrainTile
- language.cpp
- Capture
- uint64_t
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
- PolygonSurface
- MapNpc
- texture_for
- world_map_npcs.cpp
- HudTiming
- ULONGLONG
- zCTexture
- InteriorTrace
- ItemSearch
- world_map_pins.hpp
- world_map_is_open
- interior_plan.hpp
- read_pointer
- HudRowFilter
- CreaturePortrait
- Pixels
- HudDial
- ItemKind
- Region
- world_map_disk.cpp
- Command
- Row
- optional
- skin_positions
- interior_map.cpp
- settings_menu_scroll.cpp
- ExplorationFogTile
- plugin.cpp
- world_map.cpp
- CachedHudTile
- world_map_portrait.cpp
- WorldMapInteriorTileRequest
- Pin
- TileValidation
- ram_overlay.hpp
- PolygonBounds
- map/world_map.hpp
- time_point
- TileValidation
- bsp_capture.cpp
- texture.cpp
- NpcPortraitTexture
- TileLayers
- WorldMapTileId
- ColorSample
- World
- world_map
- route_stroke.hpp
- Binding
- Point
- skin_positions
- generate-pin-art.py
- DiskTileBatch
- ram_counter.cpp
- map/exploration.hpp
- TestInstallation
- tile_disk_cache.cpp
- WorldMapRoute
- world_map_items.cpp
- TileHeader
- InteriorPlanBuilder
- InteriorTileCapture
- world_map_npcs.hpp
- InteriorTileCapture
- WorldMapLod
- ItemSource
- BetterMap on Steam Workshop
- WorldMapCamera
- LiveMap
- DecorationCapture
- .Blit
- Triangle
- Read
- InventoryBehavior
- main
- log.hpp
- skin_positions
- tile_disk_cache.hpp
- ReleaseVisual
- FogView
- item_search.hpp
- Run
- ItemFields
- map_material.hpp
- ItemMarker
- Sample
- .project
- treasure_box
- ReleasePrototype
- CompassLabels
- migrate_cache_directory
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
- `main()` --calls--> `world_map_detail_level()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/world_map.hpp
- `main()` --calls--> `sun_blocker_name()`  [INFERRED]
  tests/map_preview_tests.cpp → src/engine/map_material.hpp
- `main()` --calls--> `cropped_level()`  [INFERRED]
  tests/map_preview_tests.cpp → src/engine/ocean_crop.hpp
- `main()` --calls--> `is_world_save()`  [INFERRED]
  tests/map_preview_tests.cpp → src/engine/world_archive.hpp
- `main()` --calls--> `read_world_geometry()`  [INFERRED]
  tests/map_preview_tests.cpp → src/engine/world_archive.hpp

## Import Cycles
- None detected.

## Communities (256 total, 123 thin omitted)

### Community 0 - "TileModels"
Cohesion: 0.12
Nodes (17): TileModels, excluded, face, front_facing_canopy, leaf_index, node_index, node_visual_id, prop_base (+9 more)

### Community 1 - "GroundItem"
Cohesion: 0.13
Nodes (12): GroundItem, amount, empty_site, instance, key, kind, locked, meters (+4 more)

### Community 2 - "InteriorTile"
Cohesion: 0.15
Nodes (10): is_world_save(), center_of(), InteriorTile, last_seen, pixels, retry_upload, revision, texture (+2 more)

### Community 3 - "EnclosedFloorSurvey"
Cohesion: 0.06
Nodes (19): Column, first, floors, EnclosedFloorSurvey::project_batch(), EnclosedFloorSurvey::take_plan(), EnclosedFloorSurvey, columns_, floor_count_ (+11 more)

### Community 4 - "WorldMapPyramid"
Cohesion: 0.21
Nodes (6): world_map_pyramid(), WorldMapPyramid, base_levels, bounds, max_extra, overview_level

### Community 5 - "world_map_route.cpp"
Cohesion: 0.22
Nodes (17): can_walk_connector(), closest_waypoints(), copy_position(), find_route(), find_world_map_floor_route(), find_world_map_item_route(), find_world_map_npc_route(), find_world_map_route() (+9 more)

### Community 6 - "common.ps1"
Cohesion: 0.14
Nodes (11): Get-GameCandidates(), Get-RegistryValue(), Get-SteamLibraries(), Invoke-Tool(), Publish-StagedFile(), Resolve-GameRoot(), Test-UnionGame(), Assert-NoOtherMapPlugin() (+3 more)

### Community 7 - ".Blit"
Cohesion: 0.15
Nodes (14): draw_compass_labels(), draw_hud_quad(), draw_navigation_pin(), draw_player_arrow(), draw_square_fallback(), hud_depth(), hud_vertex(), navigation_pin_size() (+6 more)

### Community 8 - "InteriorPlan"
Cohesion: 0.09
Nodes (16): InteriorPlan, center_, default_reach, floors_, grid_center_, half_, InteriorPlan::InteriorPlan(), max_step (+8 more)

### Community 9 - "log_line"
Cohesion: 0.10
Nodes (24): log_line(), begin_union_hud_load(), begin_exploration_save_load(), configure_hooks(), install_exploration_hooks(), remove_exploration_hooks(), reset_exploration(), Trace (+16 more)

### Community 10 - "read_union_hud_options"
Cohesion: 0.19
Nodes (14): clear_zoom_notice(), hud_x(), read_union_hud_options(), refresh_union_hud_presentation(), release_panel(), remove_union_hud_probe(), save_zoom_option(), set_map_animations() (+6 more)

### Community 11 - "algorithm"
Cohesion: 0.12
Nodes (13): oCWorld, WorldMapNavigation, custom_pin, destination, npc, remaining, route_head, route_revision (+5 more)

### Community 12 - "Gothic Minimap"
Cohesion: 0.13
Nodes (11): Compatibility diagnostics, Geometry proof, Standalone geometry proof, Floor-aware local maps, Technical implementation plan, BSP leaf and polygon collections, Engine research, Win32 build and CTest evidence (+3 more)

### Community 13 - "hud_layout.cpp"
Cohesion: 0.19
Nodes (20): argb(), arrow_at(), arrow_pixel(), arrow_texture_pixel(), bezel_at(), bezel_pixel(), destination_pin_at(), destination_pin_texture_pixel() (+12 more)

### Community 14 - "World-aligned tiled HUD runtime evidence"
Cohesion: 0.40
Nodes (5): ARGB4444 ordered dithering fallback, HUD area filter and antialiasing, World-aligned tiled HUD runtime evidence, Union HUD runtime verification, Union tiled HUD probe

### Community 15 - "union_hud_probe.cpp"
Cohesion: 0.10
Nodes (37): update_union_hud_probe(), exploration_enabled(), exploration_revision(), Clock, DecorationTilePixels, floor_at_time(), has_union_hud_tile(), hud_dimensions() (+29 more)

### Community 16 - "Pinned Gothic API"
Cohesion: 0.50
Nodes (3): Pinned Gothic API, GothicMinimap build target, map_preview static library

### Community 17 - "Union paired flat and textured BMP probe"
Cohesion: 0.67
Nodes (3): Union paired BMP runtime verification, Union flat BMP probe, Union paired flat and textured BMP probe

### Community 39 - "Texture"
Cohesion: 0.22
Nodes (7): Texture::fully_transparent(), Texture, height_, max_mip_side, max_side, pixels_, width_

### Community 40 - "world_map_autorun.cpp"
Cohesion: 0.06
Nodes (37): AutorunInput, can_run(), configure_hooks(), continue_running(), feet_position(), gameplay_available(), hold_world_map_enter(), InputState (+29 more)

### Community 41 - "update_world_map"
Cohesion: 0.20
Nodes (16): set_world_map_autorun_input_enabled(), can_open_map(), focused(), init_world(), layout(), pin_world_identity(), prepare_world_map(), selected_npc() (+8 more)

### Community 42 - "map_installation_fingerprint"
Cohesion: 0.21
Nodes (7): Candidate, cached, geometry, region, slot_path(), TileFingerprint, value

### Community 43 - "Vec3"
Cohesion: 0.18
Nodes (17): span, inspect(), Instruction, op, value, advance_world_map_route(), world_map_remaining_distance(), world_map_route_distance() (+9 more)

### Community 44 - "Archive"
Cohesion: 0.15
Nodes (11): HudTilePixels, map_tile_checksum(), Archive, assets_, current_details_, header_, input_, output_ (+3 more)

### Community 45 - "zoom_keys.cpp"
Cohesion: 0.18
Nodes (21): read_exploration_radius(), reset_settings_menu_scroll(), zCMenu, adjust_exploration_radius(), adjust_language(), check_activation_key_released(), configure_hook(), consume_menu_key() (+13 more)

### Community 46 - "Preview"
Cohesion: 0.09
Nodes (15): Preview::bmp(), Preview::overlay_pixels(), Preview, detail_size, floor_, height_, interior_above_floor, interior_below_floor (+7 more)

### Community 47 - "NpcSearchHit"
Cohesion: 0.50
Nodes (4): NpcSearchHit, id, meters, rank

### Community 48 - "AtlasDisk"
Cohesion: 0.09
Nodes (18): AtlasDisk, changed_, generation_, mutex_, pending_, result_, stopped_, thread_ (+10 more)

### Community 49 - "preview.cpp"
Cohesion: 0.17
Nodes (7): palette(), edge(), finite(), MapVertex, position, uv, slope_shade()

### Community 50 - "FloorTile"
Cohesion: 0.22
Nodes (9): FloorTile, current, detail, detail_arrived, detail_ready, previous, previous_detail, previous_detail_arrived (+1 more)

### Community 51 - "InteriorMapSnapshot"
Cohesion: 0.18
Nodes (9): InteriorMapSnapshot, active, complete, layer, plan, InteriorPlan, oCNpc, oCWorld (+1 more)

### Community 52 - "TileKey"
Cohesion: 0.12
Nodes (15): needs_union_hud_decorations(), needs_union_hud_detail(), TileKey, x, z, EnclosedFloorSurvey::rasterize_batch(), WorldMapInterior::WorldMapInterior(), interior_overview_level() (+7 more)

### Community 53 - "TerrainTile"
Cohesion: 0.20
Nodes (10): TerrainTile, arrived, decorations, decorations_arrived, decorations_ready, detail_arrived, detail_ready, detailed_decorations (+2 more)

### Community 54 - "language.cpp"
Cohesion: 0.13
Nodes (14): catalog(), cycle(), display_name(), encode(), field(), identify(), initialize(), Language (+6 more)

### Community 55 - "Capture"
Cohesion: 0.11
Nodes (15): Capture, decoded, detailed, faces, flat, forward, frames, leaf_index (+7 more)

### Community 56 - "uint64_t"
Cohesion: 0.14
Nodes (18): cache_portrait(), DetailHeader, assets, checksum, level, revision, version, x (+10 more)

### Community 57 - "TileDiskCache"
Cohesion: 0.12
Nodes (10): discard_tile_disk_reads(), TileDiskCache, changed_, mutex_, pending_, ready_, serial_, stopped_ (+2 more)

### Community 58 - "TextureFormat"
Cohesion: 0.14
Nodes (14): TextureFormat, abgr8, argb1555, argb4444, argb8, bgr8, bgra8, dxt1 (+6 more)

### Community 59 - "ItemPlacement"
Cohesion: 0.22
Nodes (5): ItemPlacement, dont_render, hidden, item, y

### Community 60 - "npc_services.hpp"
Cohesion: 0.14
Nodes (28): available(), calls_teaching(), checks_unlearned(), Code, evaluate(), Function, code, name (+20 more)

### Community 61 - "NpcSearch"
Cohesion: 0.20
Nodes (10): NpcSearch, confirm, dirty, first, hits, length, open, selected (+2 more)

### Community 62 - "OceanCrop"
Cohesion: 0.06
Nodes (25): cropped_level(), Edges, east, north, south, west, OceanCrop, budget (+17 more)

### Community 63 - "MapRect"
Cohesion: 0.04
Nodes (51): ControlsLayout, button, column_gap, input_width, line_height, padding, panel, section_gap (+43 more)

### Community 64 - "engine/exploration.cpp"
Cohesion: 0.13
Nodes (21): browse_exploration(), CopyToCurrent, current_tiles(), exploration_bands(), exploration_fog_tile(), exploration_tiles(), on_copy_to_current(), on_save() (+13 more)

### Community 65 - "Layout"
Cohesion: 0.10
Nodes (15): draw_scrollbar(), Layout, back, back_y, bar_left, bar_width, bottom, count (+7 more)

### Community 66 - "TerrainRequest"
Cohesion: 0.06
Nodes (35): compose_terrain(), compose_terrain_frame(), elapsed_ms(), terrain_mask(), TerrainFrame, capacity, compose_ms, composed (+27 more)

### Community 67 - "WorldInteriorSurvey"
Cohesion: 0.10
Nodes (17): world_map_interior_epoch(), WorldInteriorSurvey, enclosed, enclosed_geometry_done, epoch, feet, floor_change, focused_floor (+9 more)

### Community 68 - "PolygonSurface"
Cohesion: 0.22
Nodes (9): fingerprint_polygon(), is_baked_canopy_backface(), map_polygon(), PolygonSurface, bounds, have_uv, points, read_polygon_surface() (+1 more)

### Community 69 - "MapNpc"
Cohesion: 0.11
Nodes (17): MapNpc, approximate, attitude, can_talk, guild, id, MapNpc::marker_position(), max_hp (+9 more)

### Community 70 - "texture_for"
Cohesion: 0.26
Nodes (8): texture_for(), sample_scrollbar_colors(), invisible_ocean_helper(), classic_face(), compiled_texture_name(), compiled_world_texture_name(), read_compiled_world_texture(), read_world_texture()

### Community 71 - "world_map_npcs.cpp"
Cohesion: 0.09
Nodes (30): Attitude, attitude_to_hero(), copy_position(), engine_activation_position(), filter_option(), map_attitude(), map_npc_services(), NpcAttitudeScripts (+22 more)

### Community 72 - "HudTiming"
Cohesion: 0.17
Nodes (10): HudTiming, capture, compose, latency, since, texture, Timing, count (+2 more)

### Community 73 - "ULONGLONG"
Cohesion: 0.12
Nodes (19): AtlasTile, fade_start, last_seen, pixels, retry_upload, texture, DestinationClick, pin (+11 more)

### Community 74 - "zCTexture"
Cohesion: 0.16
Nodes (21): attach_panel(), HudFormat, dithered, full_color, layered, square, pack_argb4444(), prepare_navigation_textures() (+13 more)

### Community 75 - "InteriorTrace"
Cohesion: 0.25
Nodes (5): collect_interior_waypoints(), InteriorTrace, previous_, survey_enclosed_world(), world_map_interior_feet()

### Community 76 - "ItemSearch"
Cohesion: 0.10
Nodes (20): ItemGroup, center, count, index, ItemSearch, categories, counts, dirty (+12 more)

### Community 78 - "world_map_pins.hpp"
Cohesion: 0.12
Nodes (6): read(), write(), zCTexture, npc_marker_position(), npc_route_target_moved(), npc_search_key()

### Community 81 - "world_map_is_open"
Cohesion: 0.15
Nodes (7): HudDimensions, height, texture_size, width, MinimapView, RamView, world_map_is_open()

### Community 82 - "interior_plan.hpp"
Cohesion: 0.16
Nodes (3): InteriorPlan, normalize_cached_background(), interior_overlay_argb()

### Community 83 - "read_pointer"
Cohesion: 0.08
Nodes (44): exploration_visible(), draw_minimap_pins(), add_pin_at(), reset_world_map_autorun(), can_route_to_pin(), choose_search_result(), click_items(), click_map() (+36 more)

### Community 84 - "HudRowFilter"
Cohesion: 0.21
Nodes (7): HudRowFilter, rows, source_rows, TileTap, local, tile, weight

### Community 86 - "CreaturePortrait"
Cohesion: 0.33
Nodes (4): CreaturePortrait, ambiguous, model_asset, pixels

### Community 88 - "Pixels"
Cohesion: 0.11
Nodes (18): CachedPortrait, appearance, has_model, pixels, CreatureAppearance, details, instance, exact_portrait() (+10 more)

### Community 89 - "HudDial"
Cohesion: 0.13
Nodes (15): arrow_screen_size(), hud_bezel_argb4444(), hud_layout(), hud_pin_placement(), hud_rgb555(), hud_terrain_argb1555(), HudDial, scale (+7 more)

### Community 91 - "ItemKind"
Cohesion: 0.13
Nodes (13): ItemKind, ammo, armor, chest, document, food, jewelry, other (+5 more)

### Community 93 - "Region"
Cohesion: 0.13
Nodes (12): AtlasCapture, capture, models, terrain_done, overlaps_leaf(), PendingPage, image, region (+4 more)

### Community 94 - "world_map_disk.cpp"
Cohesion: 0.14
Nodes (16): stop_tile_disk_cache(), discard_atlas_disk_work(), discard_visited_atlas(), open_atlas_archive(), open_visited_atlas(), publish_atlas_archive(), read_atlas_tiles(), read_visited_details() (+8 more)

### Community 95 - "Command"
Cohesion: 0.17
Nodes (12): Command, detail, details, operation, pixels, read_only, rebuild, requested (+4 more)

### Community 96 - "Row"
Cohesion: 0.18
Nodes (10): Row, control, heading, heading_height, height, label, label_height, start (+2 more)

### Community 97 - "optional"
Cohesion: 0.10
Nodes (22): exploration_fades(), world_map_interior_plan(), draw_exploration_fog(), draw_interior_atlas(), draw_terrain_tile(), fill_map_background(), interior_overlay_available(), interior_overview_ready() (+14 more)

### Community 99 - "skin_positions"
Cohesion: 0.18
Nodes (17): NpcDestination, id, routed_approximate, routed_position, MapNpcId, instance, token, find_portrait_npc() (+9 more)

### Community 100 - "interior_map.cpp"
Cohesion: 0.26
Nodes (13): begin_plan(), Clock, confirm_floor_change(), confirm_mode(), different_floor(), focus_world_interior(), has_roof(), locate_world_interior() (+5 more)

### Community 102 - "settings_menu_scroll.cpp"
Cohesion: 0.32
Nodes (9): cursor_position(), drag_to(), font_height(), keep_selection_visible(), measure(), move_y(), render_settings_menu(), scroll_settings_menu() (+1 more)

### Community 103 - "ExplorationFogTile"
Cohesion: 0.15
Nodes (8): FogTexture, fog, ready, texture, ExplorationFogTile::has_feather(), ExplorationFogTile, side, weights

### Community 104 - "plugin.cpp"
Cohesion: 0.06
Nodes (42): begin_minimap_load(), end_minimap_load(), invalidate(), minimap_is_loading(), oCGame, reset_minimap_capture(), set_flat_minimap(), can_draw() (+34 more)

### Community 105 - "world_map.cpp"
Cohesion: 0.07
Nodes (49): AtlasKey, AtlasView, baseline_level(), clear_interior_tiles(), clear_world_map_tiles(), close_world_map(), confirm_pin_dialog(), ControlHelpLine (+41 more)

### Community 106 - "CachedHudTile"
Cohesion: 0.31
Nodes (8): CachedHudTile, geometry, tile, read_tile(), save_disk_tile(), Write, write_tile(), world

### Community 107 - "world_map_portrait.cpp"
Cohesion: 0.25
Nodes (9): renderer_surface_lost(), DetachedModel, has_compiled_visual(), load_detached_npc_model(), release_map_npc_portrait_texture(), reset_map_npc_portraits(), upload_map_npc_portrait(), upload_pixels() (+1 more)

### Community 108 - "WorldMapInteriorTileRequest"
Cohesion: 0.16
Nodes (11): WorldInteriorCapture, bsp_done, capture, models, request, set_world_map_interior_overview(), WorldMapInteriorTileRequest, detail_level (+3 more)

### Community 109 - "Pin"
Cohesion: 0.15
Nodes (13): NpcLink, session, symbol, unique, Pin, description, floor, hidden (+5 more)

### Community 110 - "TileValidation"
Cohesion: 0.17
Nodes (10): TileValidation, active, candidates, leaf_index, poly_index, polygons, read_ms, started (+2 more)

### Community 112 - "ram_overlay.hpp"
Cohesion: 0.31
Nodes (5): RamTiles, bytes, seen, update_ram_overlay(), count_atlas_pixels()

### Community 113 - "PolygonBounds"
Cohesion: 0.18
Nodes (10): PolygonBounds, max_x, max_z, min_x, min_z, PolygonStamp, applied, bounds (+2 more)

### Community 115 - "map/world_map.hpp"
Cohesion: 0.26
Nodes (9): world_map_detail_level(), world_map_has_sharper_coverage(), world_map_max_zoom(), world_map_parent(), world_map_reduce(), world_map_tile_at(), world_map_tile_overlaps(), world_map_tile_region() (+1 more)

### Community 116 - "time_point"
Cohesion: 0.30
Nodes (4): overlaps(), prepare_world_interior(), step_tile(), update_interior_tiles()

### Community 117 - "TileValidation"
Cohesion: 0.13
Nodes (8): Entry, position, texture, WorldTextureCache, budget, bytes, order, textures

### Community 118 - "bsp_capture.cpp"
Cohesion: 0.23
Nodes (9): capture_minimap_frame(), capture_union_bmp_once(), Clock, copy_vector(), end_union_hud_load(), InteriorTileCache, update(), write_preview() (+1 more)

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
Nodes (14): read_atlas_detail(), write_atlas_detail(), AtlasSchedule, leaves_, ready_, remaining_, AtlasWork, cost_ (+6 more)

### Community 125 - "ColorSample"
Cohesion: 0.12
Nodes (12): ColorSample, b, g, r, weight, ScrollbarColors, edge, thumb (+4 more)

### Community 126 - "World"
Cohesion: 0.15
Nodes (13): read(), Registry, snapshot(), World, bounds, center, extra_levels, level (+5 more)

### Community 127 - "world_map"
Cohesion: 0.20
Nodes (8): AtlasDiskOperation, discard, open, publish, read, read_detail, write, write_detail

### Community 130 - "route_stroke.hpp"
Cohesion: 0.09
Nodes (21): MinimapRouteLayer, coverage, fog_revision, half, offset, pixels, projection, retry (+13 more)

### Community 131 - "Binding"
Cohesion: 0.33
Nodes (6): Binding, default_index, label_item, legacy_option, scan_code_option, value_item

### Community 132 - "Point"
Cohesion: 0.19
Nodes (18): diamond(), draw_arrow(), draw_destination_pin(), draw_pin_icon(), draw_pin_sprite(), draw_triangle(), map_pins::draw_icon(), map_pins::draw_marker() (+10 more)

### Community 133 - "skin_positions"
Cohesion: 0.12
Nodes (12): Face, color, points, texture, Portrait, bottom, faces, left (+4 more)

### Community 135 - "DiskTileBatch"
Cohesion: 0.31
Nodes (5): DiskTileBatch, read_ms, tiles, take_disk_tiles(), restore()

### Community 136 - "ram_counter.cpp"
Cohesion: 0.28
Nodes (3): bettermap_live_bytes(), operator delete(), operator new()

### Community 140 - "map/exploration.hpp"
Cohesion: 0.09
Nodes (24): ExplorationFade, bands, start, tiles, cell_at(), exploration_bit(), exploration_radius_meters(), ExplorationBand (+16 more)

### Community 143 - "TestInstallation"
Cohesion: 0.25
Nodes (5): TestInstallation, root, source, staged, steamapps

### Community 144 - "tile_disk_cache.cpp"
Cohesion: 0.36
Nodes (7): Clock, map_installation_fingerprint(), staged_volume(), volume_header(), volume_name(), VolumeHeader, WorkshopSources

### Community 147 - "WorldMapRoute"
Cohesion: 0.24
Nodes (7): oCNpc, oCWorld, WorldMapRoute, first_nonwalking_point, npc_target, points, reaches_pin

### Community 149 - "world_map_items.cpp"
Cohesion: 0.17
Nodes (17): instructions(), symbol_at(), classify(), dig_site(), dig_site_is_buried(), distance_to(), literal(), map_item_exists() (+9 more)

### Community 158 - "TileHeader"
Cohesion: 0.25
Nodes (7): TileHeader, checksum, format_id, geometry, world, x, z

### Community 159 - "InteriorPlanBuilder"
Cohesion: 0.25
Nodes (4): InteriorPlanBuilder, direction_, next_, pending_

### Community 163 - "InteriorTileCapture"
Cohesion: 0.22
Nodes (7): interior_stamp(), InteriorTileEntry, pixels, stamp, InteriorTileStamp, cells, hash

### Community 166 - "world_map_npcs.hpp"
Cohesion: 0.14
Nodes (9): MapNpcAttitude, angry, friendly, hostile, neutral, oCNpc, oCWorld, zCTexture (+1 more)

### Community 167 - "InteriorTileCapture"
Cohesion: 0.25
Nodes (7): InteriorTileCapture, bsp_done, capture, keys, models, snapshot, stamp

### Community 169 - "WorldMapLod"
Cohesion: 0.36
Nodes (4): WorldMapLod, from, start, target

### Community 172 - "ItemSource"
Cohesion: 0.22
Nodes (8): ItemTarget, instance, source, token, ItemSource, chest, ground, treasure

### Community 173 - "BetterMap on Steam Workshop"
Cohesion: 0.40
Nodes (4): BetterMap on Steam Workshop, First upload only, Prepare a release, Updates

### Community 175 - "WorldMapCamera"
Cohesion: 0.21
Nodes (6): WorldMapCamera, bounds, center, opening_focus, viewport, zoom

### Community 178 - "LiveMap"
Cohesion: 0.29
Nodes (7): LiveMap, camera, enclosed, id, interior, pyramid, title

### Community 179 - "DecorationCapture"
Cohesion: 0.29
Nodes (7): DecorationCapture, capture, complete, key, models, models_done, pixels

### Community 182 - ".Blit"
Cohesion: 0.21
Nodes (31): bottom_map_button_row(), controls_layout(), draw_checkbox(), draw_controls(), draw_interior_button(), draw_item_search(), draw_item_tooltip(), draw_map_panel() (+23 more)

### Community 183 - "Triangle"
Cohesion: 0.29
Nodes (7): Triangle, a, b, c, cursor, first, last

### Community 184 - "Read"
Cohesion: 0.29
Nodes (6): Read, keys, serial, side, world, request_disk_tiles()

### Community 186 - "InventoryBehavior"
Cohesion: 0.50
Nodes (4): InventoryBehavior, hide, keep_position, move_left

### Community 187 - "main"
Cohesion: 0.19
Nodes (17): hud_distance_to_tile(), hud_fade_weight(), hud_filter_axis(), hud_filter_pixel(), hud_filter_radius(), hud_mix_overlay(), hud_mix_rgb(), hud_tile_at() (+9 more)

### Community 189 - "skin_positions"
Cohesion: 0.33
Nodes (3): skin_positions(), standing_animation(), standing_bones()

### Community 190 - "tile_disk_cache.hpp"
Cohesion: 0.33
Nodes (3): HudTile, key, pixels

### Community 192 - "FogView"
Cohesion: 0.33
Nodes (5): FogView, fade_time, first, last, revision

### Community 194 - "item_search.hpp"
Cohesion: 0.25
Nodes (5): oCWorld, zCRenderer, zCTexture, item_key(), plant_instance()

### Community 195 - "Run"
Cohesion: 0.40
Nodes (3): Run, argb, count

### Community 196 - "ItemFields"
Cohesion: 0.29
Nodes (6): ItemFields, base, category, description, flags, name

### Community 197 - "map_material.hpp"
Cohesion: 0.50
Nodes (3): advance_enclosed_geometry(), sun_blocker(), sun_blocker_name()

### Community 199 - "ItemMarker"
Cohesion: 0.40
Nodes (5): item_at(), ItemMarker, count, index, pixel

### Community 200 - "Sample"
Cohesion: 0.40
Nodes (5): Sample, key, position, queued, y

### Community 217 - ".project"
Cohesion: 0.40
Nodes (4): map_window(), TextureWindow, center, radius

### Community 234 - "CompassLabels"
Cohesion: 0.50
Nodes (4): CompassLabels, all, none, north_only

### Community 236 - "LegacyKey"
Cohesion: 0.67
Nodes (3): LegacyKey, code, name

## Knowledge Gaps
- **799 isolated node(s):** `last_player_reason`, `attack_state`, `ignores_armor`, `ignores_fake_guild`, `current_level` (+794 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1134 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **123 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `InteriorPlan` to `GroundItem`, `EnclosedFloorSurvey`, `Point`, `skin_positions`, `world_map_route.cpp`, `union_hud_probe.cpp`, `WorldMapRoute`, `world_map_items.cpp`, `world_map_autorun.cpp`, `update_world_map`, `Vec3`, `preview.cpp`, `TileKey`, `Capture`, `Triangle`, `main`, `OceanCrop`, `engine/exploration.cpp`, `TerrainRequest`, `WorldInteriorSurvey`, `MapNpc`, `world_map_npcs.cpp`, `Sample`, `zCTexture`, `InteriorTrace`, `world_map_pins.hpp`, `interior_plan.hpp`, `.project`, `optional`, `skin_positions`, `interior_map.cpp`, `plugin.cpp`, `world_map.cpp`, `WorldMapInteriorTileRequest`, `time_point`, `bsp_capture.cpp`?**
  _High betweenness centrality (0.127) - this node is a cross-community bridge._
- **Are the 93 inferred relationships involving `main()` (e.g. with `sun_blocker_name()` and `cropped_level()`) actually correct?**
  _`main()` has 93 INFERRED edges - model-reasoned connections that need verification._
- **What connects `last_player_reason`, `attack_state`, `ignores_armor` to the rest of the system?**
  _799 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `TileModels` be split into smaller, more focused modules?**
  _Cohesion score 0.11764705882352941 - nodes in this community are weakly interconnected._
- **Why does `main()` connect `main` to `InteriorTile`, `route_stroke.hpp`, `Point`, `WorldMapPyramid`, `.Blit`, `InteriorPlan`, `map/exploration.hpp`, `hud_layout.cpp`, `InteriorPlanBuilder`, `WorldMapLod`, `Vec3`, `WorldMapCamera`, `TileKey`, `OceanCrop`, `MapRect`, `item_search.hpp`, `map_material.hpp`, `ItemSearch`, `world_map_pins.hpp`, `interior_plan.hpp`, `.project`, `HudDial`, `ItemKind`, `map/world_map.hpp`, `texture.cpp`, `WorldMapTileId`?**
  _High betweenness centrality (0.041) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `log_line()` (e.g. with `begin_union_hud_load()` and `capture_minimap_frame()`) actually correct?**
  _`log_line()` has 59 INFERRED edges - model-reasoned connections that need verification._
- **Should `GroundItem` be split into smaller, more focused modules?**
  _Cohesion score 0.13333333333333333 - nodes in this community are weakly interconnected._