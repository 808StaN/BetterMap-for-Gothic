# Graph Report - Gothic Minimap - union plugin  (2026-12-20)

## Corpus Check
- 96 files · ~150,696 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 10 file(s) not represented in the graph (top: .bat 4, (none) 1, .vm 1)

## Summary
- 2560 nodes · 5829 edges · 242 communities (135 shown, 107 thin omitted)
- Extraction: 90% EXTRACTED · 10% INFERRED · 0% AMBIGUOUS · INFERRED: 592 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `147a01ab`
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
- ExplorationFogTile
- algorithm
- Gothic Minimap
- hud_layout.cpp
- World-aligned tiled HUD runtime evidence
- update_union_hud_probe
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
- union_hud_probe.cpp
- world_map_autorun.cpp
- redraw_terrain
- map_installation_fingerprint
- Vec3
- Archive
- zoom_keys.cpp
- Preview
- map/exploration.cpp
- AtlasDisk
- preview.cpp
- map/exploration.hpp
- InteriorTileCapture
- WorldMapInterior
- TerrainTile
- world_map_npcs.cpp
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
- bsp_capture.cpp
- MapNpc
- texture_for
- HudTiming
- ExplorationFade
- zCTexture
- InteriorTrace
- ItemSearch
- bsp_capture.cpp
- world_map_is_open
- interior_plan.hpp
- read_pointer
- HudRowFilter
- ULONGLONG
- engine/world_map.hpp
- world_map_portrait.cpp
- language.cpp
- ItemKind
- Region
- world_map_disk.cpp
- Command
- Row
- AtlasTile
- hud.cpp
- InteriorMapSnapshot
- settings_menu_scroll.cpp
- MinimapRouteLayer
- plugin.cpp
- world_map.cpp
- CachedHudTile
- WorldMapInteriorTileRequest
- world_map_interior.cpp
- Pin
- TileValidation
- ram_overlay.hpp
- PolygonBounds
- Vec3
- time_point
- TileValidation
- HudDial
- texture.cpp
- main
- TileLayers
- WorldMapTileId
- ColorSample
- World
- map_preview_tests.cpp
- RouteCoverage
- map_script.hpp
- Point
- skin_positions
- generate-pin-art.py
- DiskTileBatch
- ram_counter.cpp
- ControlsLayout
- main
- tile_disk_cache.cpp
- copy_vector
- world_map_items.cpp
- TileHeader
- .HandleEvent
- invalidate
- world_map_npcs.hpp
- LiveMap
- WorldMapLod
- ItemSource
- BetterMap on Steam Workshop
- WorldMapCamera
- Stage
- ItemFields
- .Blit
- Triangle
- Read
- InventoryBehavior
- TileKey
- log.hpp
- DllMain
- Binding
- Sample
- DialSample
- world_map_items.hpp
- interior_map.cpp
- treasure_box
- cstring
- HudLayout
- map_window
- Candidate
- CompassLabels
- hud.hpp
- ControlHelpLine
- MapNpcServiceKind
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
- `main()` --calls--> `interior_overlay_argb()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/world_map_interior.hpp
- `main()` --calls--> `save_disk_tile()`  [INFERRED]
  tests/tile_disk_cache_tests.cpp → src/engine/tile_disk_cache.cpp
- `main()` --calls--> `hud_bezel_argb4444()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/hud_layout.cpp
- `main()` --calls--> `hud_terrain_argb1555()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/hud_layout.cpp
- `main()` --calls--> `world_map_detail_level()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/world_map.hpp

## Import Cycles
- None detected.

## Communities (242 total, 107 thin omitted)

### Community 0 - "TileModels"
Cohesion: 0.09
Nodes (18): draw_model_surface(), TileModels, excluded, face, front_facing_canopy, leaf_index, node_index, node_visual_id (+10 more)

### Community 1 - "GroundItem"
Cohesion: 0.12
Nodes (13): item_result_has_subtitle(), GroundItem, amount, empty_site, instance, key, kind, locked (+5 more)

### Community 2 - "InteriorTile"
Cohesion: 0.09
Nodes (21): center_of(), InteriorOverview, level, pages, revisions, InteriorOverviewPage, dirty, has_floor (+13 more)

### Community 3 - "EnclosedFloorSurvey"
Cohesion: 0.07
Nodes (15): EnclosedFloorSurvey::take_plan(), EnclosedFloorSurvey, columns_, floor_count_, next_, next_column_, origin_, pending_ (+7 more)

### Community 4 - "WorldMapPyramid"
Cohesion: 0.23
Nodes (6): world_map_pyramid(), WorldMapPyramid, base_levels, bounds, max_extra, overview_level

### Community 5 - "world_map_route.cpp"
Cohesion: 0.23
Nodes (17): can_walk_connector(), closest_waypoints(), copy_position(), find_route(), find_world_map_floor_route(), find_world_map_item_route(), find_world_map_npc_route(), find_world_map_route() (+9 more)

### Community 6 - "common.ps1"
Cohesion: 0.14
Nodes (11): Get-GameCandidates(), Get-RegistryValue(), Get-SteamLibraries(), Invoke-Tool(), Publish-StagedFile(), Resolve-GameRoot(), Test-UnionGame(), Assert-NoOtherMapPlugin() (+3 more)

### Community 7 - ".Blit"
Cohesion: 0.13
Nodes (19): draw_compass_labels(), draw_hud_quad(), draw_minimap_pins(), draw_navigation_pin(), draw_player_arrow(), draw_square_fallback(), hud_depth(), hud_vertex() (+11 more)

### Community 8 - "InteriorPlan"
Cohesion: 0.11
Nodes (13): InteriorPlan, center_, default_reach, floors_, grid_center_, half_, max_step, side_ (+5 more)

### Community 9 - "log_line"
Cohesion: 0.11
Nodes (21): log_line(), begin_union_hud_load(), end_union_hud_load(), begin_exploration_save_load(), Trace, after, start_tile_disk_cache(), remove_ram_overlay() (+13 more)

### Community 10 - "ExplorationFogTile"
Cohesion: 0.15
Nodes (8): FogTexture, fog, ready, texture, ExplorationFogTile::has_feather(), ExplorationFogTile, side, weights

### Community 11 - "algorithm"
Cohesion: 0.25
Nodes (7): WorldMapNavigation, custom_pin, destination, npc, remaining, route_head, route_revision

### Community 12 - "Gothic Minimap"
Cohesion: 0.13
Nodes (11): Compatibility diagnostics, Geometry proof, Standalone geometry proof, Floor-aware local maps, Technical implementation plan, BSP leaf and polygon collections, Engine research, Win32 build and CTest evidence (+3 more)

### Community 13 - "hud_layout.cpp"
Cohesion: 0.21
Nodes (18): argb(), arrow_at(), arrow_pixel(), arrow_texture_pixel(), bezel_at(), bezel_pixel(), destination_pin_at(), destination_pin_texture_pixel() (+10 more)

### Community 14 - "World-aligned tiled HUD runtime evidence"
Cohesion: 0.40
Nodes (5): ARGB4444 ordered dithering fallback, HUD area filter and antialiasing, World-aligned tiled HUD runtime evidence, Union HUD runtime verification, Union tiled HUD probe

### Community 15 - "update_union_hud_probe"
Cohesion: 0.11
Nodes (26): update_union_hud_probe(), reset_interior_map(), renderer_surface_lost(), DecorationTilePixels, has_union_hud_tile(), InteriorTilePixels, InteriorTileSet, needs_union_hud_floor_detail() (+18 more)

### Community 16 - "Pinned Gothic API"
Cohesion: 0.50
Nodes (3): Pinned Gothic API, GothicMinimap build target, map_preview static library

### Community 17 - "Union paired flat and textured BMP probe"
Cohesion: 0.67
Nodes (3): Union paired BMP runtime verification, Union flat BMP probe, Union paired flat and textured BMP probe

### Community 39 - "union_hud_probe.cpp"
Cohesion: 0.15
Nodes (15): clear_zoom_notice(), Clock, compose_terrain(), compose_terrain_frame(), hud_x(), refresh_union_hud_presentation(), release_panel(), remove_union_hud_probe() (+7 more)

### Community 40 - "world_map_autorun.cpp"
Cohesion: 0.07
Nodes (36): AutorunInput, can_run(), configure_hooks(), continue_running(), feet_position(), gameplay_available(), hold_world_map_enter(), InputState (+28 more)

### Community 41 - "redraw_terrain"
Cohesion: 0.11
Nodes (25): exploration_enabled(), exploration_revision(), hud_dimensions(), hud_terrain_radius(), HudFormat, dithered, full_color, layered (+17 more)

### Community 42 - "map_installation_fingerprint"
Cohesion: 0.29
Nodes (5): map_installation_fingerprint(), slot_path(), TileFingerprint, value, pin_world_identity()

### Community 43 - "Vec3"
Cohesion: 0.21
Nodes (15): span, oCNpc, oCWorld, advance_world_map_route(), world_map_remaining_distance(), world_map_route_distance(), world_map_route_head(), world_map_segment_fraction() (+7 more)

### Community 44 - "Archive"
Cohesion: 0.14
Nodes (11): HudTilePixels, map_tile_checksum(), Archive, assets_, current_details_, header_, input_, output_ (+3 more)

### Community 45 - "zoom_keys.cpp"
Cohesion: 0.18
Nodes (21): read_exploration_radius(), reset_settings_menu_scroll(), zCMenu, adjust_exploration_radius(), adjust_language(), check_activation_key_released(), configure_hook(), consume_menu_key() (+13 more)

### Community 46 - "Preview"
Cohesion: 0.09
Nodes (15): Preview::bmp(), Preview::overlay_pixels(), Preview, detail_size, floor_, height_, interior_above_floor, interior_below_floor (+7 more)

### Community 47 - "map/exploration.cpp"
Cohesion: 0.38
Nodes (5): ExplorationProgress, read_exploration(), read_value(), write_exploration(), write_value()

### Community 48 - "AtlasDisk"
Cohesion: 0.09
Nodes (18): AtlasDisk, changed_, generation_, mutex_, pending_, result_, stopped_, thread_ (+10 more)

### Community 49 - "preview.cpp"
Cohesion: 0.20
Nodes (7): palette(), edge(), finite(), MapVertex, position, uv, slope_shade()

### Community 50 - "map/exploration.hpp"
Cohesion: 0.11
Nodes (19): current_tiles(), exploration_bands(), exploration_tiles(), cell_at(), exploration_bit(), exploration_radius_meters(), ExplorationBand, bottom (+11 more)

### Community 51 - "InteriorTileCapture"
Cohesion: 0.22
Nodes (7): interior_stamp(), InteriorTileEntry, pixels, stamp, InteriorTileStamp, cells, hash

### Community 52 - "WorldMapInterior"
Cohesion: 0.12
Nodes (8): Column, first, floors, WorldMapInterior, columns_, direction_, next_, pending_

### Community 53 - "TerrainTile"
Cohesion: 0.20
Nodes (10): TerrainTile, arrived, decorations, decorations_arrived, decorations_ready, detail_arrived, detail_ready, detailed_decorations (+2 more)

### Community 54 - "world_map_npcs.cpp"
Cohesion: 0.10
Nodes (30): Attitude, attitude_to_hero(), copy_position(), engine_activation_position(), filter_option(), map_attitude(), map_npc_services(), NpcAttitudeScripts (+22 more)

### Community 55 - "Capture"
Cohesion: 0.14
Nodes (14): Capture, decoded, detailed, faces, flat, forward, frames, leaf_index (+6 more)

### Community 56 - "uint64_t"
Cohesion: 0.14
Nodes (18): cache_portrait(), DetailHeader, assets, checksum, level, revision, version, x (+10 more)

### Community 57 - "TileDiskCache"
Cohesion: 0.15
Nodes (10): discard_tile_disk_reads(), TileDiskCache, changed_, mutex_, pending_, ready_, serial_, stopped_ (+2 more)

### Community 58 - "TextureFormat"
Cohesion: 0.14
Nodes (14): TextureFormat, abgr8, argb1555, argb4444, argb8, bgr8, bgra8, dxt1 (+6 more)

### Community 59 - "ItemPlacement"
Cohesion: 0.25
Nodes (5): ItemPlacement, dont_render, hidden, item, y

### Community 60 - "npc_services.hpp"
Cohesion: 0.08
Nodes (45): available(), calls_teaching(), checks_unlearned(), Code, evaluate(), evaluate_guard(), Function, code (+37 more)

### Community 61 - "NpcSearch"
Cohesion: 0.14
Nodes (14): NpcSearch, confirm, dirty, first, hits, length, open, selected (+6 more)

### Community 62 - "OceanCrop"
Cohesion: 0.07
Nodes (25): cropped_level(), Edges, east, north, south, west, OceanCrop, budget (+17 more)

### Community 63 - "MapRect"
Cohesion: 0.04
Nodes (44): cursor_over_map_ui(), PinsLayout, button, control_height, description_label, dialog, fields, gap (+36 more)

### Community 64 - "engine/exploration.cpp"
Cohesion: 0.12
Nodes (23): browse_exploration(), configure_hooks(), CopyToCurrent, exploration_fog_tile(), install_exploration_hooks(), on_copy_to_current(), on_save(), remove_exploration_hooks() (+15 more)

### Community 65 - "Layout"
Cohesion: 0.12
Nodes (13): Layout, back, back_y, bar_left, bar_width, bottom, count, left (+5 more)

### Community 66 - "TerrainRequest"
Cohesion: 0.08
Nodes (21): elapsed_ms(), TerrainFrame, capacity, compose_ms, composed, dimming, pixels, projection (+13 more)

### Community 67 - "WorldInteriorSurvey"
Cohesion: 0.09
Nodes (17): advance_enclosed_geometry(), world_map_interior_epoch(), WorldInteriorSurvey, enclosed, enclosed_geometry_done, epoch, feet, floor_change (+9 more)

### Community 68 - "bsp_capture.cpp"
Cohesion: 0.22
Nodes (9): fingerprint_polygon(), is_baked_canopy_backface(), map_polygon(), PolygonSurface, bounds, have_uv, points, read_polygon_surface() (+1 more)

### Community 69 - "MapNpc"
Cohesion: 0.08
Nodes (37): exploration_visible(), add_pin_at(), reset_world_map_autorun(), set_world_map_autorun_input_enabled(), can_route_to_pin(), choose_search_result(), destination_pin_contains(), displayed_npc() (+29 more)

### Community 70 - "texture_for"
Cohesion: 0.33
Nodes (7): texture_for(), sample_scrollbar_colors(), invisible_ocean_helper(), compiled_texture_name(), compiled_world_texture_name(), read_compiled_world_texture(), read_world_texture()

### Community 72 - "HudTiming"
Cohesion: 0.17
Nodes (10): HudTiming, capture, compose, latency, since, texture, Timing, count (+2 more)

### Community 73 - "ExplorationFade"
Cohesion: 0.29
Nodes (5): exploration_fades(), ExplorationFade, bands, start, tiles

### Community 74 - "zCTexture"
Cohesion: 0.18
Nodes (16): attach_panel(), pack_argb4444(), prepare_navigation_textures(), rebuild_panel(), upload_arrow(), upload_bezel(), upload_dimming(), upload_preview() (+8 more)

### Community 75 - "InteriorTrace"
Cohesion: 0.14
Nodes (17): begin_plan(), collect_interior_waypoints(), confirm_floor_change(), confirm_mode(), different_floor(), focus_world_interior(), has_roof(), InteriorTrace (+9 more)

### Community 76 - "ItemSearch"
Cohesion: 0.09
Nodes (20): ItemGroup, center, count, index, ItemSearch, categories, counts, dirty (+12 more)

### Community 78 - "bsp_capture.cpp"
Cohesion: 0.12
Nodes (6): Clock, item_key(), plant_instance(), npc_marker_position(), npc_route_target_moved(), npc_search_key()

### Community 81 - "world_map_is_open"
Cohesion: 0.15
Nodes (7): HudDimensions, height, texture_size, width, MinimapView, RamView, world_map_is_open()

### Community 82 - "interior_plan.hpp"
Cohesion: 0.20
Nodes (3): InteriorPlan, normalize_cached_background(), interior_overlay_argb()

### Community 83 - "read_pointer"
Cohesion: 0.09
Nodes (32): click_items(), click_map(), click_pins(), cursor_position(), destination_custom_pin(), DestinationClick, pin, pixel (+24 more)

### Community 84 - "HudRowFilter"
Cohesion: 0.21
Nodes (9): hud_filter_axis(), hud_filter_pixel(), HudRowFilter, rows, source_rows, TileTap, local, tile (+1 more)

### Community 85 - "ULONGLONG"
Cohesion: 0.13
Nodes (15): floor_at_time(), FloorTile, current, detail, detail_arrived, detail_ready, previous, previous_detail (+7 more)

### Community 86 - "engine/world_map.hpp"
Cohesion: 0.14
Nodes (11): oCWorld, WorldMapRoute, first_nonwalking_point, npc_target, points, reaches_pin, WorldMapTileRequest, keys (+3 more)

### Community 88 - "world_map_portrait.cpp"
Cohesion: 0.05
Nodes (54): MapNpcId, instance, token, CachedPortrait, appearance, has_model, pixels, CreatureAppearance (+46 more)

### Community 89 - "language.cpp"
Cohesion: 0.13
Nodes (14): catalog(), cycle(), display_name(), encode(), field(), identify(), initialize(), Language (+6 more)

### Community 91 - "ItemKind"
Cohesion: 0.13
Nodes (13): ItemKind, ammo, armor, chest, document, food, jewelry, other (+5 more)

### Community 93 - "Region"
Cohesion: 0.14
Nodes (12): AtlasCapture, capture, models, terrain_done, overlaps_leaf(), PendingPage, image, region (+4 more)

### Community 94 - "world_map_disk.cpp"
Cohesion: 0.24
Nodes (14): stop_tile_disk_cache(), discard_atlas_disk_work(), discard_visited_atlas(), open_atlas_archive(), open_visited_atlas(), publish_atlas_archive(), read_atlas_detail(), read_atlas_tiles() (+6 more)

### Community 95 - "Command"
Cohesion: 0.10
Nodes (20): AtlasDiskOperation, discard, open, publish, read, read_detail, write, write_detail (+12 more)

### Community 96 - "Row"
Cohesion: 0.18
Nodes (10): Row, control, heading, heading_height, height, label, label_height, start (+2 more)

### Community 97 - "AtlasTile"
Cohesion: 0.09
Nodes (20): AtlasTile, fade_start, last_seen, pixels, retry_upload, texture, fading(), FogView (+12 more)

### Community 99 - "hud.cpp"
Cohesion: 0.27
Nodes (11): can_draw(), clear_minimap_page(), copy_vector(), draw_map(), draw_minimap_hud(), draw_square(), release(), release_minimap_hud() (+3 more)

### Community 100 - "InteriorMapSnapshot"
Cohesion: 0.13
Nodes (12): InteriorTileCapture, bsp_done, capture, keys, models, snapshot, stamp, InteriorMapSnapshot (+4 more)

### Community 102 - "settings_menu_scroll.cpp"
Cohesion: 0.20
Nodes (11): cursor_position(), drag_to(), draw_scrollbar(), font_height(), keep_selection_visible(), measure(), move_y(), render_settings_menu() (+3 more)

### Community 103 - "MinimapRouteLayer"
Cohesion: 0.17
Nodes (11): MinimapRouteLayer, coverage, fog_revision, half, offset, pixels, projection, retry (+3 more)

### Community 104 - "plugin.cpp"
Cohesion: 0.17
Nodes (13): minimap_is_loading(), oCGame, set_flat_minimap(), captures_map(), configure_hooks(), first_call(), GameCall, on_change_level() (+5 more)

### Community 105 - "world_map.cpp"
Cohesion: 0.10
Nodes (48): world_map_interior_plan(), AtlasKey, baseline_level(), can_open_map(), clear_interior_tiles(), clear_world_map_tiles(), close_world_map(), detail_level() (+40 more)

### Community 106 - "CachedHudTile"
Cohesion: 0.23
Nodes (11): CachedHudTile, geometry, tile, HudTile, key, pixels, read_tile(), save_disk_tile() (+3 more)

### Community 107 - "WorldMapInteriorTileRequest"
Cohesion: 0.15
Nodes (11): WorldInteriorCapture, bsp_done, capture, models, request, set_world_map_interior_overview(), WorldMapInteriorTileRequest, detail_level (+3 more)

### Community 108 - "world_map_interior.cpp"
Cohesion: 0.25
Nodes (3): EnclosedFloorSurvey::project_batch(), EnclosedFloorSurvey::rasterize_batch(), WorldMapInterior::WorldMapInterior()

### Community 109 - "Pin"
Cohesion: 0.10
Nodes (19): follow(), NpcLink, session, symbol, unique, Pin, description, floor (+11 more)

### Community 110 - "TileValidation"
Cohesion: 0.17
Nodes (10): TileValidation, active, candidates, leaf_index, poly_index, polygons, read_ms, started (+2 more)

### Community 112 - "ram_overlay.hpp"
Cohesion: 0.31
Nodes (5): RamTiles, bytes, seen, update_ram_overlay(), count_atlas_pixels()

### Community 113 - "PolygonBounds"
Cohesion: 0.20
Nodes (10): PolygonBounds, max_x, max_z, min_x, min_z, PolygonStamp, applied, bounds (+2 more)

### Community 115 - "Vec3"
Cohesion: 0.18
Nodes (7): InteriorPlan::InteriorPlan(), InteriorPlanBuilder::InteriorPlanBuilder(), Preview::Preview(), Vec3, x, y, z

### Community 116 - "time_point"
Cohesion: 0.27
Nodes (5): InteriorTileCache, overlaps(), prepare_world_interior(), step_tile(), update_interior_tiles()

### Community 117 - "TileValidation"
Cohesion: 0.10
Nodes (15): Entry, position, texture, WorldTextureCache, budget, bytes, order, textures (+7 more)

### Community 118 - "HudDial"
Cohesion: 0.31
Nodes (6): arrow_screen_size(), hud_bezel_argb4444(), hud_rgb555(), hud_terrain_argb1555(), HudDial, scale

### Community 119 - "texture.cpp"
Cohesion: 0.24
Nodes (10): Byte, expand(), little16(), mix(), rgb565(), Texel, alpha, color (+2 more)

### Community 120 - "main"
Cohesion: 0.16
Nodes (18): hud_distance_to_tile(), hud_fade_weight(), hud_filter_radius(), hud_mix_overlay(), hud_mix_rgb(), hud_tile_region(), hud_world_radius(), hud_zoom_after_hold() (+10 more)

### Community 122 - "TileLayers"
Cohesion: 0.11
Nodes (18): TerrainPixels, TileLayers, decoration_weight, decorations, detail_weight, detailed_decorations, detailed_floor, detailed_previous_floor (+10 more)

### Community 123 - "WorldMapTileId"
Cohesion: 0.13
Nodes (12): AtlasSchedule, leaves_, ready_, remaining_, AtlasWork, cost_, finished_, total_ (+4 more)

### Community 125 - "ColorSample"
Cohesion: 0.17
Nodes (9): ColorSample, b, g, r, weight, ScrollbarColors, edge, thumb (+1 more)

### Community 126 - "World"
Cohesion: 0.11
Nodes (18): read(), Registry, snapshot(), World, bounds, center, extra_levels, level (+10 more)

### Community 127 - "map_preview_tests.cpp"
Cohesion: 0.14
Nodes (6): is_world_save(), read_world_geometry(), route_line_position(), RouteLinePosition, head, next

### Community 130 - "RouteCoverage"
Cohesion: 0.29
Nodes (5): clip_route_pixel_to_circle(), route_coverage_argb(), RouteCoverage, core, outline

### Community 131 - "map_script.hpp"
Cohesion: 0.36
Nodes (7): instructions(), item_name(), literal_string(), symbol_at(), classify(), literal(), read_reward()

### Community 132 - "Point"
Cohesion: 0.12
Nodes (29): diamond(), draw_arrow(), draw_destination_pin(), draw_exploration_fog(), draw_interior_atlas(), draw_pin_icon(), draw_pin_sprite(), draw_route() (+21 more)

### Community 133 - "skin_positions"
Cohesion: 0.11
Nodes (13): classic_face(), Face, color, points, texture, Portrait, bottom, faces (+5 more)

### Community 135 - "DiskTileBatch"
Cohesion: 0.32
Nodes (4): DiskTileBatch, read_ms, tiles, take_disk_tiles()

### Community 136 - "ram_counter.cpp"
Cohesion: 0.28
Nodes (3): bettermap_live_bytes(), operator delete(), operator new()

### Community 140 - "ControlsLayout"
Cohesion: 0.22
Nodes (8): ControlsLayout, button, column_gap, input_width, line_height, padding, panel, section_gap

### Community 143 - "main"
Cohesion: 0.14
Nodes (10): await_atlas(), check(), restore(), system_path(), TestInstallation, root, source, staged (+2 more)

### Community 144 - "tile_disk_cache.cpp"
Cohesion: 0.31
Nodes (6): Clock, staged_volume(), volume_header(), volume_name(), VolumeHeader, WorkshopSources

### Community 147 - "copy_vector"
Cohesion: 0.32
Nodes (6): capture_minimap_frame(), capture_union_bmp_once(), copy_vector(), update(), write_preview(), set_minimap_page()

### Community 149 - "world_map_items.cpp"
Cohesion: 0.23
Nodes (12): dig_site(), dig_site_is_buried(), distance_to(), map_item_exists(), near_waypoint(), on_ground(), read_rewards(), RewardSite (+4 more)

### Community 158 - "TileHeader"
Cohesion: 0.25
Nodes (7): TileHeader, checksum, format_id, geometry, world, x, z

### Community 159 - ".HandleEvent"
Cohesion: 0.29
Nodes (6): AtlasView, confirm_pin_dialog(), move_item_selection(), toggle_npc_search(), type_map_key(), type_npc_search_key()

### Community 163 - "invalidate"
Cohesion: 0.25
Nodes (6): begin_minimap_load(), end_minimap_load(), invalidate(), reset_minimap_capture(), LoadScope, on_done()

### Community 166 - "world_map_npcs.hpp"
Cohesion: 0.15
Nodes (7): MapNpcService, kind, label, oCNpc, oCWorld, zCTexture, zCTexture

### Community 167 - "LiveMap"
Cohesion: 0.25
Nodes (7): LiveMap, camera, enclosed, id, interior, pyramid, title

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
Cohesion: 0.19
Nodes (6): WorldMapCamera, bounds, center, opening_focus, viewport, zoom

### Community 178 - "Stage"
Cohesion: 0.25
Nodes (8): Stage, AttachOnly, Capture, EndFrame, EndFrameWithoutRender, Hud, Loads, Render

### Community 179 - "ItemFields"
Cohesion: 0.29
Nodes (6): ItemFields, base, category, description, flags, name

### Community 182 - ".Blit"
Cohesion: 0.18
Nodes (33): bottom_map_button_row(), controls_layout(), draw_checkbox(), draw_controls(), draw_interior_button(), draw_item_search(), draw_item_tooltip(), draw_map_panel() (+25 more)

### Community 183 - "Triangle"
Cohesion: 0.29
Nodes (7): Triangle, a, b, c, cursor, first, last

### Community 184 - "Read"
Cohesion: 0.29
Nodes (6): Read, keys, serial, side, world, request_disk_tiles()

### Community 186 - "InventoryBehavior"
Cohesion: 0.50
Nodes (4): InventoryBehavior, hide, keep_position, move_left

### Community 187 - "TileKey"
Cohesion: 0.10
Nodes (21): DecorationCapture, capture, complete, key, models, models_done, pixels, needs_union_hud_decorations() (+13 more)

### Community 188 - "log.hpp"
Cohesion: 0.12
Nodes (3): system_path(), migrate_cache_directory(), DllMain()

### Community 190 - "Binding"
Cohesion: 0.33
Nodes (6): Binding, default_index, label_item, legacy_option, scan_code_option, value_item

### Community 191 - "Sample"
Cohesion: 0.40
Nodes (5): Sample, key, position, queued, y

### Community 192 - "DialSample"
Cohesion: 0.33
Nodes (6): DialSample, b, g, map_weight, opacity, r

### Community 194 - "world_map_items.hpp"
Cohesion: 0.60
Nodes (3): oCWorld, zCRenderer, zCTexture

### Community 195 - "interior_map.cpp"
Cohesion: 0.16
Nodes (8): Clock, InteriorPlan, oCNpc, oCWorld, WorldMapInterior, Run, argb, count

### Community 197 - "cstring"
Cohesion: 0.25
Nodes (6): sun_blocker(), sun_blocker_name(), inspect(), Instruction, op, value

### Community 199 - "HudLayout"
Cohesion: 0.67
Nodes (3): HudLayout, center, half

### Community 200 - "map_window"
Cohesion: 0.67
Nodes (3): TextureWindow, center, radius

### Community 203 - "Candidate"
Cohesion: 0.50
Nodes (4): Candidate, cached, geometry, region

### Community 217 - "CompassLabels"
Cohesion: 0.50
Nodes (4): CompassLabels, all, none, north_only

### Community 232 - "ControlHelpLine"
Cohesion: 0.67
Nodes (3): ControlHelpLine, action, input

### Community 233 - "MapNpcServiceKind"
Cohesion: 0.67
Nodes (3): MapNpcServiceKind, trade, training

### Community 236 - "LegacyKey"
Cohesion: 0.67
Nodes (3): LegacyKey, code, name

## Knowledge Gaps
- **813 isolated node(s):** `pixels`, `texture`, `last_seen`, `retry_upload`, `fade_start` (+808 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1131 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **107 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `Vec3` to `GroundItem`, `EnclosedFloorSurvey`, `skin_positions`, `world_map_route.cpp`, `InteriorPlan`, `hud_layout.cpp`, `update_union_hud_probe`, `copy_vector`, `world_map_items.cpp`, `world_map_autorun.cpp`, `redraw_terrain`, `Vec3`, `preview.cpp`, `WorldMapInterior`, `world_map_npcs.cpp`, `Capture`, `Triangle`, `TileKey`, `OceanCrop`, `Sample`, `engine/exploration.cpp`, `TerrainRequest`, `WorldInteriorSurvey`, `MapNpc`, `zCTexture`, `InteriorTrace`, `bsp_capture.cpp`, `interior_plan.hpp`, `read_pointer`, `engine/world_map.hpp`, `hud.cpp`, `world_map.cpp`, `WorldMapInteriorTileRequest`, `world_map_interior.cpp`, `time_point`, `main`?**
  _High betweenness centrality (0.116) - this node is a cross-community bridge._
- **Are the 93 inferred relationships involving `main()` (e.g. with `sun_blocker_name()` and `cropped_level()`) actually correct?**
  _`main()` has 93 INFERRED edges - model-reasoned connections that need verification._
- **What connects `pixels`, `texture`, `last_seen` to the rest of the system?**
  _813 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `TileModels` be split into smaller, more focused modules?**
  _Cohesion score 0.09230769230769231 - nodes in this community are weakly interconnected._
- **Why does `span` connect `Vec3` to `TileModels`, `map_script.hpp`, `skin_positions`, `algorithm`, `tile_disk_cache.cpp`, `world_map_npcs.hpp`, `preview.cpp`, `map/exploration.hpp`, `uint64_t`, `TileKey`, `npc_services.hpp`, `OceanCrop`, `bsp_capture.cpp`, `MapNpc`, `texture_for`, `cstring`, `zCTexture`, `bsp_capture.cpp`, `interior_plan.hpp`, `engine/world_map.hpp`, `world_map_portrait.cpp`, `WorldMapInteriorTileRequest`, `Pin`, `TileValidation`, `texture.cpp`, `main`, `WorldMapTileId`, `World`, `map_preview_tests.cpp`?**
  _High betweenness centrality (0.052) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `log_line()` (e.g. with `begin_union_hud_load()` and `capture_minimap_frame()`) actually correct?**
  _`log_line()` has 59 INFERRED edges - model-reasoned connections that need verification._
- **Should `GroundItem` be split into smaller, more focused modules?**
  _Cohesion score 0.125 - nodes in this community are weakly interconnected._