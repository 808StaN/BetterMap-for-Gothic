# Graph Report - Gothic Minimap - union plugin  (2026-12-19)

## Corpus Check
- 96 files · ~147,377 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 10 file(s) not represented in the graph (top: .bat 4, (none) 1, .vm 1)

## Summary
- 2524 nodes · 5742 edges · 243 communities (134 shown, 109 thin omitted)
- Extraction: 90% EXTRACTED · 10% INFERRED · 0% AMBIGUOUS · INFERRED: 592 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `591d4fbe`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- TileModels
- GroundItem
- plugin.cpp
- EnclosedFloorSurvey
- Vec3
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
- redraw_terrain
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
- update_union_hud_probe
- InteriorTileCapture
- invalidate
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
- bsp_capture.cpp
- MapNpc
- system_path
- world_map_npcs.cpp
- HudTiming
- InteriorTile
- upload_surface
- interior_map.cpp
- ItemSearch
- WorldMapPyramid
- world_map_is_open
- interior_plan.hpp
- update_world_map
- HudRowFilter
- Point
- Pixels
- world_map_portrait.cpp
- HudDial
- ItemKind
- Region
- world_map_disk.cpp
- Command
- Row
- MinimapRouteLayer
- skin_positions
- hud.cpp
- settings_menu_scroll.cpp
- tile_disk_cache.hpp
- ExplorationFogTile
- world_map.cpp
- WorldMapInteriorTileRequest
- ExplorationFade
- map/exploration.cpp
- ItemFields
- InteriorTileStamp
- ram_overlay.hpp
- tile_disk_cache_tests.cpp
- map/exploration.cpp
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
- ControlsLayout
- TestInstallation
- tile_disk_cache.cpp
- WorldMapRoute
- world_map_items.cpp
- TileHeader
- render_portrait
- InteriorTileCapture
- LiveMap
- cmath
- CachedPortrait
- ItemSource
- BetterMap on Steam Workshop
- WorldMapCamera
- AtlasDiskOperation
- Stage
- .Blit
- Triangle
- Read
- TileKey
- TileKey
- windows
- Language
- hud.hpp
- .HandleEvent
- map_preview_tests.cpp
- item_search.hpp
- HudPinPlacement
- treasure_box
- world_map_npcs.hpp
- WorldMapLod
- optional
- AtlasTile
- CompassLabels
- ControlHelpLine
- ReleasePrototype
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

## Communities (243 total, 109 thin omitted)

### Community 0 - "TileModels"
Cohesion: 0.09
Nodes (21): AtlasCapture, capture, models, terrain_done, TileModels, excluded, face, front_facing_canopy (+13 more)

### Community 1 - "GroundItem"
Cohesion: 0.13
Nodes (12): GroundItem, amount, empty_site, instance, key, kind, locked, meters (+4 more)

### Community 2 - "plugin.cpp"
Cohesion: 0.20
Nodes (10): oCGame, set_flat_minimap(), first_call(), GameCall, on_change_level(), on_done(), on_init(), on_load_new() (+2 more)

### Community 3 - "EnclosedFloorSurvey"
Cohesion: 0.07
Nodes (18): Column, first, floors, EnclosedFloorSurvey::take_plan(), EnclosedFloorSurvey, columns_, floor_count_, next_ (+10 more)

### Community 4 - "Vec3"
Cohesion: 0.26
Nodes (4): different_floor(), InteriorTrace, previous_, world_map_interior_feet()

### Community 5 - "world_map_route.cpp"
Cohesion: 0.21
Nodes (17): can_walk_connector(), closest_waypoints(), copy_position(), find_route(), find_world_map_floor_route(), find_world_map_item_route(), find_world_map_npc_route(), find_world_map_route() (+9 more)

### Community 6 - "common.ps1"
Cohesion: 0.14
Nodes (11): Get-GameCandidates(), Get-RegistryValue(), Get-SteamLibraries(), Invoke-Tool(), Publish-StagedFile(), Resolve-GameRoot(), Test-UnionGame(), Assert-NoOtherMapPlugin() (+3 more)

### Community 7 - "Pin"
Cohesion: 0.10
Nodes (19): follow(), NpcLink, session, symbol, unique, Pin, description, floor (+11 more)

### Community 8 - "InteriorPlan"
Cohesion: 0.08
Nodes (16): InteriorPlan, center_, default_reach, floors_, grid_center_, half_, InteriorPlan::InteriorPlan(), max_step (+8 more)

### Community 9 - "log_line"
Cohesion: 0.11
Nodes (21): log_line(), begin_union_hud_load(), end_union_hud_load(), begin_exploration_save_load(), Trace, after, start_tile_disk_cache(), remove_ram_overlay() (+13 more)

### Community 10 - "union_hud_probe.cpp"
Cohesion: 0.11
Nodes (24): renderer_surface_lost(), clear_zoom_notice(), Clock, hud_x(), InventoryBehavior, hide, keep_position, move_left (+16 more)

### Community 11 - "algorithm"
Cohesion: 0.22
Nodes (7): WorldMapNavigation, custom_pin, destination, npc, remaining, route_head, route_revision

### Community 12 - "Gothic Minimap"
Cohesion: 0.13
Nodes (11): Compatibility diagnostics, Geometry proof, Standalone geometry proof, Floor-aware local maps, Technical implementation plan, BSP leaf and polygon collections, Engine research, Win32 build and CTest evidence (+3 more)

### Community 13 - "hud_layout.cpp"
Cohesion: 0.19
Nodes (20): argb(), arrow_at(), arrow_pixel(), arrow_texture_pixel(), bezel_at(), bezel_pixel(), destination_pin_at(), destination_pin_texture_pixel() (+12 more)

### Community 14 - "World-aligned tiled HUD runtime evidence"
Cohesion: 0.40
Nodes (5): ARGB4444 ordered dithering fallback, HUD area filter and antialiasing, World-aligned tiled HUD runtime evidence, Union HUD runtime verification, Union tiled HUD probe

### Community 15 - "redraw_terrain"
Cohesion: 0.16
Nodes (18): exploration_enabled(), hud_dimensions(), hud_terrain_radius(), HudFormat, dithered, full_color, layered, square (+10 more)

### Community 16 - "Pinned Gothic API"
Cohesion: 0.50
Nodes (3): Pinned Gothic API, GothicMinimap build target, map_preview static library

### Community 17 - "Union paired flat and textured BMP probe"
Cohesion: 0.67
Nodes (3): Union paired BMP runtime verification, Union flat BMP probe, Union paired flat and textured BMP probe

### Community 39 - "Texture"
Cohesion: 0.11
Nodes (17): Entry, position, texture, texture_for(), invisible_ocean_helper(), classic_face(), compiled_texture_name(), compiled_world_texture_name() (+9 more)

### Community 40 - "world_map_autorun.cpp"
Cohesion: 0.07
Nodes (36): AutorunInput, can_run(), configure_hooks(), continue_running(), feet_position(), gameplay_available(), hold_world_map_enter(), InputState (+28 more)

### Community 41 - "WorldMapInterior"
Cohesion: 0.14
Nodes (8): EnclosedFloorSurvey::project_batch(), EnclosedFloorSurvey::rasterize_batch(), WorldMapInterior::WorldMapInterior(), WorldMapInterior, columns_, direction_, next_, pending_

### Community 42 - "map_installation_fingerprint"
Cohesion: 0.21
Nodes (6): Candidate, cached, geometry, region, TileFingerprint, value

### Community 43 - "Vec3"
Cohesion: 0.19
Nodes (18): span, next_interior_overview_patch(), Vec3, x, y, z, advance_world_map_route(), world_map_remaining_distance() (+10 more)

### Community 44 - "Archive"
Cohesion: 0.14
Nodes (11): HudTilePixels, map_tile_checksum(), Archive, assets_, current_details_, header_, input_, output_ (+3 more)

### Community 45 - "zoom_keys.cpp"
Cohesion: 0.17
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
Cohesion: 0.23
Nodes (7): palette(), edge(), finite(), MapVertex, position, uv, slope_shade()

### Community 50 - "update_union_hud_probe"
Cohesion: 0.09
Nodes (27): update_union_hud_probe(), DecorationTilePixels, floor_at_time(), FloorTile, current, detail, detail_arrived, detail_ready (+19 more)

### Community 51 - "InteriorTileCapture"
Cohesion: 0.18
Nodes (9): InteriorMapSnapshot, active, complete, layer, plan, InteriorPlan, oCNpc, oCWorld (+1 more)

### Community 52 - "invalidate"
Cohesion: 0.25
Nodes (7): begin_minimap_load(), end_minimap_load(), invalidate(), reset_minimap_capture(), captures_map(), configure_hooks(), LoadScope

### Community 53 - "TerrainTile"
Cohesion: 0.20
Nodes (10): TerrainTile, arrived, decorations, decorations_arrived, decorations_ready, detail_arrived, detail_ready, detailed_decorations (+2 more)

### Community 54 - "language.cpp"
Cohesion: 0.19
Nodes (9): catalog(), cycle(), display_name(), encode(), field(), identify(), initialize(), refresh() (+1 more)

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
Cohesion: 0.25
Nodes (5): ItemPlacement, dont_render, hidden, item, y

### Community 60 - "npc_services.hpp"
Cohesion: 0.14
Nodes (19): available(), Code, evaluate(), Function, code, name, returns, start (+11 more)

### Community 61 - "NpcSearch"
Cohesion: 0.14
Nodes (14): NpcSearch, confirm, dirty, first, hits, length, open, selected (+6 more)

### Community 62 - "OceanCrop"
Cohesion: 0.07
Nodes (26): cropped_level(), Edges, east, north, south, west, OceanCrop, budget (+18 more)

### Community 63 - "MapRect"
Cohesion: 0.04
Nodes (44): cursor_over_map_ui(), PinsLayout, button, control_height, description_label, dialog, fields, gap (+36 more)

### Community 64 - "engine/exploration.cpp"
Cohesion: 0.12
Nodes (23): browse_exploration(), configure_hooks(), CopyToCurrent, exploration_revision(), install_exploration_hooks(), on_copy_to_current(), on_save(), remove_exploration_hooks() (+15 more)

### Community 65 - "Layout"
Cohesion: 0.09
Nodes (15): draw_scrollbar(), Layout, back, back_y, bar_left, bar_width, bottom, count (+7 more)

### Community 66 - "TerrainRequest"
Cohesion: 0.06
Nodes (34): compose_terrain(), compose_terrain_frame(), elapsed_ms(), terrain_mask(), TerrainFrame, capacity, compose_ms, composed (+26 more)

### Community 67 - "WorldInteriorSurvey"
Cohesion: 0.10
Nodes (16): world_map_interior_epoch(), WorldInteriorSurvey, enclosed, enclosed_geometry_done, epoch, feet, floor_change, focused_floor (+8 more)

### Community 68 - "bsp_capture.cpp"
Cohesion: 0.13
Nodes (19): capture_minimap_frame(), capture_union_bmp_once(), Clock, copy_vector(), fingerprint_polygon(), InteriorTileCache, is_baked_canopy_backface(), map_polygon() (+11 more)

### Community 69 - "MapNpc"
Cohesion: 0.10
Nodes (19): MapNpc, approximate, attitude, can_talk, guild, id, MapNpc::marker_position(), max_hp (+11 more)

### Community 70 - "system_path"
Cohesion: 0.25
Nodes (3): system_path(), DllMain(), read_stage()

### Community 71 - "world_map_npcs.cpp"
Cohesion: 0.15
Nodes (18): Attitude, attitude_to_hero(), copy_position(), engine_activation_position(), filter_option(), map_attitude(), map_npc_services(), NpcLocation (+10 more)

### Community 72 - "HudTiming"
Cohesion: 0.17
Nodes (10): HudTiming, capture, compose, latency, since, texture, Timing, count (+2 more)

### Community 73 - "InteriorTile"
Cohesion: 0.11
Nodes (18): InteriorOverviewPage, dirty, has_floor, next_upload, pixels, texture, InteriorTile, last_seen (+10 more)

### Community 74 - "upload_surface"
Cohesion: 0.22
Nodes (15): attach_panel(), pack_argb4444(), prepare_navigation_textures(), rebuild_panel(), upload_arrow(), upload_bezel(), upload_dimming(), upload_preview() (+7 more)

### Community 75 - "interior_map.cpp"
Cohesion: 0.19
Nodes (16): advance_enclosed_geometry(), begin_plan(), Clock, collect_interior_waypoints(), confirm_floor_change(), confirm_mode(), focus_world_interior(), has_roof() (+8 more)

### Community 76 - "ItemSearch"
Cohesion: 0.10
Nodes (20): ItemGroup, center, count, index, ItemSearch, categories, counts, dirty (+12 more)

### Community 78 - "WorldMapPyramid"
Cohesion: 0.17
Nodes (9): world_map_pyramid(), HudTileBounds, first, last, WorldMapPyramid, base_levels, bounds, max_extra (+1 more)

### Community 81 - "world_map_is_open"
Cohesion: 0.15
Nodes (7): HudDimensions, height, texture_size, width, MinimapView, RamView, world_map_is_open()

### Community 82 - "interior_plan.hpp"
Cohesion: 0.13
Nodes (9): oCWorld, WorldMapTileRequest, keys, level, nearest, zCTexture, InteriorPlan, normalize_cached_background() (+1 more)

### Community 83 - "update_world_map"
Cohesion: 0.07
Nodes (53): exploration_visible(), world_map_interior_plan(), add_pin_at(), reset_world_map_autorun(), set_world_map_autorun_input_enabled(), can_open_map(), can_route_to_pin(), choose_search_result() (+45 more)

### Community 84 - "HudRowFilter"
Cohesion: 0.20
Nodes (9): hud_filter_axis(), hud_filter_pixel(), HudRowFilter, rows, source_rows, TileTap, local, tile (+1 more)

### Community 85 - "Point"
Cohesion: 0.15
Nodes (24): cursor_position(), diamond(), draw_arrow(), draw_destination_pin(), draw_pin_icon(), draw_pin_sprite(), draw_route(), draw_terrain_tile() (+16 more)

### Community 86 - "Pixels"
Cohesion: 0.15
Nodes (9): CreaturePortrait, ambiguous, model_asset, pixels, Pixels, argb, end_column, first_column (+1 more)

### Community 88 - "world_map_portrait.cpp"
Cohesion: 0.18
Nodes (13): DetachedModel, exact_portrait(), has_compiled_visual(), load_detached_npc_model(), map_npc_portrait_key(), portrait_pixels(), release_map_npc_portrait_texture(), ReleaseVisual (+5 more)

### Community 89 - "HudDial"
Cohesion: 0.19
Nodes (10): arrow_screen_size(), hud_bezel_argb4444(), hud_layout(), hud_rgb555(), hud_terrain_argb1555(), HudDial, scale, HudLayout (+2 more)

### Community 91 - "ItemKind"
Cohesion: 0.13
Nodes (13): ItemKind, ammo, armor, chest, document, food, jewelry, other (+5 more)

### Community 93 - "Region"
Cohesion: 0.10
Nodes (18): DecorationCapture, capture, complete, key, models, models_done, pixels, PendingPage (+10 more)

### Community 94 - "world_map_disk.cpp"
Cohesion: 0.24
Nodes (14): stop_tile_disk_cache(), discard_atlas_disk_work(), discard_visited_atlas(), open_atlas_archive(), open_visited_atlas(), publish_atlas_archive(), read_atlas_detail(), read_atlas_tiles() (+6 more)

### Community 95 - "Command"
Cohesion: 0.17
Nodes (12): Command, detail, details, operation, pixels, read_only, rebuild, requested (+4 more)

### Community 96 - "Row"
Cohesion: 0.18
Nodes (10): Row, control, heading, heading_height, height, label, label_height, start (+2 more)

### Community 97 - "MinimapRouteLayer"
Cohesion: 0.17
Nodes (11): MinimapRouteLayer, coverage, fog_revision, half, offset, pixels, projection, retry (+3 more)

### Community 99 - "skin_positions"
Cohesion: 0.26
Nodes (12): MapNpcId, instance, token, find_portrait_npc(), inspect_appearance(), log_portrait_status(), model_asset(), npc_model() (+4 more)

### Community 100 - "hud.cpp"
Cohesion: 0.27
Nodes (11): can_draw(), clear_minimap_page(), copy_vector(), draw_map(), draw_minimap_hud(), draw_square(), release(), release_minimap_hud() (+3 more)

### Community 102 - "settings_menu_scroll.cpp"
Cohesion: 0.30
Nodes (10): cursor_position(), drag_to(), font_height(), keep_selection_visible(), measure(), move_y(), render_settings_menu(), sample_scrollbar_colors() (+2 more)

### Community 103 - "tile_disk_cache.hpp"
Cohesion: 0.22
Nodes (8): CachedHudTile, geometry, tile, HudTile, key, pixels, Write, world

### Community 104 - "ExplorationFogTile"
Cohesion: 0.15
Nodes (8): FogTexture, fog, ready, texture, ExplorationFogTile::has_feather(), ExplorationFogTile, side, weights

### Community 105 - "world_map.cpp"
Cohesion: 0.11
Nodes (40): AtlasKey, baseline_level(), clear_interior_tiles(), clear_world_map_tiles(), detail_level(), draw_interior_atlas(), draw_surface_atlas(), eviction_candidate() (+32 more)

### Community 106 - "WorldMapInteriorTileRequest"
Cohesion: 0.16
Nodes (11): WorldInteriorCapture, bsp_done, capture, models, request, set_world_map_interior_overview(), WorldMapInteriorTileRequest, detail_level (+3 more)

### Community 107 - "ExplorationFade"
Cohesion: 0.29
Nodes (5): exploration_fades(), ExplorationFade, bands, start, tiles

### Community 108 - "map/exploration.cpp"
Cohesion: 0.28
Nodes (8): cell_at(), ExplorationProgress, is_explored(), read_exploration(), read_value(), valid_position(), write_exploration(), write_value()

### Community 109 - "ItemFields"
Cohesion: 0.29
Nodes (6): ItemFields, base, category, description, flags, name

### Community 110 - "InteriorTileStamp"
Cohesion: 0.18
Nodes (10): PolygonBounds, max_x, max_z, min_x, min_z, PolygonStamp, applied, bounds (+2 more)

### Community 112 - "ram_overlay.hpp"
Cohesion: 0.27
Nodes (5): RamTiles, bytes, seen, update_ram_overlay(), count_atlas_pixels()

### Community 113 - "tile_disk_cache_tests.cpp"
Cohesion: 0.17
Nodes (3): migrate_cache_directory(), thread, system_path()

### Community 115 - "map/exploration.cpp"
Cohesion: 0.12
Nodes (16): current_tiles(), exploration_bands(), exploration_fog_tile(), exploration_tiles(), exploration_bit(), exploration_radius_meters(), ExplorationBand, bottom (+8 more)

### Community 116 - "time_point"
Cohesion: 0.25
Nodes (5): overlaps(), overlaps_leaf(), prepare_world_interior(), step_tile(), update_interior_tiles()

### Community 117 - "TileValidation"
Cohesion: 0.09
Nodes (15): TileValidation, active, candidates, leaf_index, poly_index, polygons, read_ms, started (+7 more)

### Community 119 - "texture.cpp"
Cohesion: 0.24
Nodes (10): Byte, expand(), little16(), mix(), rgb565(), Texel, alpha, color (+2 more)

### Community 120 - "NpcPortraitTexture"
Cohesion: 0.38
Nodes (5): map_npc_portrait_texture(), NpcPortraitTexture, texture, uv, uploaded_portrait()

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
Cohesion: 0.15
Nodes (13): read(), Registry, snapshot(), World, bounds, center, extra_levels, level (+5 more)

### Community 127 - "NpcAttitudeScripts"
Cohesion: 0.17
Nodes (12): NpcAttitudeScripts, addon_world, attack_state, bandit_armor, current_level, has_bandit_disguise, ignores_armor, ignores_fake_guild (+4 more)

### Community 130 - "route_stroke.hpp"
Cohesion: 0.16
Nodes (10): clip_route_pixel_to_circle(), round_route(), route_coverage_argb(), route_line_position(), RouteCoverage, core, outline, RouteLinePosition (+2 more)

### Community 131 - "Binding"
Cohesion: 0.33
Nodes (6): Binding, default_index, label_item, legacy_option, scan_code_option, value_item

### Community 132 - "HudRotation"
Cohesion: 0.17
Nodes (14): draw_compass_labels(), draw_hud_quad(), draw_minimap_pins(), draw_navigation_pin(), draw_player_arrow(), draw_square_fallback(), hud_depth(), hud_vertex() (+6 more)

### Community 133 - "skin_positions"
Cohesion: 0.15
Nodes (11): Face, color, points, texture, Portrait, bottom, faces, left (+3 more)

### Community 135 - "DiskTileBatch"
Cohesion: 0.27
Nodes (5): DiskTileBatch, read_ms, tiles, take_disk_tiles(), restore()

### Community 136 - "ram_counter.cpp"
Cohesion: 0.28
Nodes (3): bettermap_live_bytes(), operator delete(), operator new()

### Community 140 - "ControlsLayout"
Cohesion: 0.22
Nodes (8): ControlsLayout, button, column_gap, input_width, line_height, padding, panel, section_gap

### Community 143 - "TestInstallation"
Cohesion: 0.25
Nodes (5): TestInstallation, root, source, staged, steamapps

### Community 144 - "tile_disk_cache.cpp"
Cohesion: 0.29
Nodes (10): Clock, map_installation_fingerprint(), read_tile(), slot_path(), staged_volume(), volume_header(), volume_name(), VolumeHeader (+2 more)

### Community 147 - "WorldMapRoute"
Cohesion: 0.24
Nodes (7): oCNpc, oCWorld, WorldMapRoute, first_nonwalking_point, npc_target, points, reaches_pin

### Community 149 - "world_map_items.cpp"
Cohesion: 0.17
Nodes (17): instructions(), symbol_at(), classify(), dig_site(), dig_site_is_buried(), distance_to(), literal(), map_item_exists() (+9 more)

### Community 158 - "TileHeader"
Cohesion: 0.25
Nodes (7): TileHeader, checksum, format_id, geometry, world, x, z

### Community 159 - "render_portrait"
Cohesion: 0.18
Nodes (5): portrait_texture(), skin_positions(), skin_texture_state(), standing_animation(), standing_bones()

### Community 163 - "InteriorTileCapture"
Cohesion: 0.12
Nodes (14): interior_stamp(), InteriorTileCapture, bsp_done, capture, keys, models, snapshot, stamp (+6 more)

### Community 166 - "LiveMap"
Cohesion: 0.29
Nodes (7): LiveMap, camera, enclosed, id, interior, pyramid, title

### Community 167 - "cmath"
Cohesion: 0.33
Nodes (3): npc_marker_position(), npc_route_target_moved(), npc_search_key()

### Community 169 - "CachedPortrait"
Cohesion: 0.18
Nodes (10): CachedPortrait, appearance, has_model, pixels, CreatureAppearance, details, instance, PortraitAppearance (+2 more)

### Community 172 - "ItemSource"
Cohesion: 0.22
Nodes (8): ItemTarget, instance, source, token, ItemSource, chest, ground, treasure

### Community 173 - "BetterMap on Steam Workshop"
Cohesion: 0.40
Nodes (4): BetterMap on Steam Workshop, First upload only, Prepare a release, Updates

### Community 175 - "WorldMapCamera"
Cohesion: 0.19
Nodes (6): WorldMapCamera, bounds, center, opening_focus, viewport, zoom

### Community 178 - "AtlasDiskOperation"
Cohesion: 0.20
Nodes (11): AtlasDiskOperation, discard, open, publish, read, read_detail, write, write_detail (+3 more)

### Community 179 - "Stage"
Cohesion: 0.25
Nodes (8): Stage, AttachOnly, Capture, EndFrame, EndFrameWithoutRender, Hud, Loads, Render

### Community 182 - ".Blit"
Cohesion: 0.19
Nodes (34): bottom_map_button_row(), center_of(), controls_layout(), draw_checkbox(), draw_controls(), draw_exploration_fog(), draw_interior_button(), draw_item_search() (+26 more)

### Community 183 - "Triangle"
Cohesion: 0.29
Nodes (7): Triangle, a, b, c, cursor, first, last

### Community 184 - "Read"
Cohesion: 0.25
Nodes (7): Read, keys, serial, side, world, request_disk_tiles(), save_disk_tile()

### Community 186 - "TileKey"
Cohesion: 0.19
Nodes (20): heading_on_map(), hud_distance_to_tile(), hud_fade_weight(), hud_filter_radius(), hud_mix_overlay(), hud_mix_rgb(), hud_tile_at(), hud_tile_bounds() (+12 more)

### Community 187 - "TileKey"
Cohesion: 0.09
Nodes (20): needs_union_hud_decorations(), needs_union_hud_detail(), FogView, fade_time, first, last, revision, TileKey (+12 more)

### Community 189 - "Language"
Cohesion: 0.33
Nodes (5): Language, code, iso, name, page

### Community 190 - "hud.hpp"
Cohesion: 0.40
Nodes (4): minimap_is_loading(), oCGame, zCRnd_D3D, on_end_frame()

### Community 191 - ".HandleEvent"
Cohesion: 0.29
Nodes (6): AtlasView, confirm_pin_dialog(), move_item_selection(), toggle_npc_search(), type_map_key(), type_npc_search_key()

### Community 192 - "map_preview_tests.cpp"
Cohesion: 0.14
Nodes (5): is_world_save(), inspect(), Instruction, op, value

### Community 194 - "item_search.hpp"
Cohesion: 0.25
Nodes (5): oCWorld, zCRenderer, zCTexture, item_key(), plant_instance()

### Community 195 - "HudPinPlacement"
Cohesion: 0.40
Nodes (5): hud_pin_placement(), HudPinPlacement, edge_weight, outward, tip

### Community 197 - "world_map_npcs.hpp"
Cohesion: 0.12
Nodes (7): oCNpc, oCWorld, zCTexture, Run, argb, count, zCTexture

### Community 199 - "WorldMapLod"
Cohesion: 0.36
Nodes (4): WorldMapLod, from, start, target

### Community 200 - "optional"
Cohesion: 0.16
Nodes (16): click_pins(), destination_custom_pin(), DestinationClick, pin, pixel, tick, draw_custom_pins(), pin_at() (+8 more)

### Community 203 - "AtlasTile"
Cohesion: 0.12
Nodes (15): AtlasTile, fade_start, last_seen, pixels, retry_upload, texture, level, revision (+7 more)

### Community 222 - "CompassLabels"
Cohesion: 0.50
Nodes (4): CompassLabels, all, none, north_only

### Community 234 - "ControlHelpLine"
Cohesion: 0.67
Nodes (3): ControlHelpLine, action, input

### Community 236 - "LegacyKey"
Cohesion: 0.67
Nodes (3): LegacyKey, code, name

## Knowledge Gaps
- **797 isolated node(s):** `last_player_reason`, `attack_state`, `ignores_armor`, `ignores_fake_guild`, `current_level` (+792 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1116 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **109 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `Vec3` to `GroundItem`, `EnclosedFloorSurvey`, `Vec3`, `world_map_route.cpp`, `InteriorPlan`, `union_hud_probe.cpp`, `redraw_terrain`, `WorldMapRoute`, `world_map_items.cpp`, `render_portrait`, `cmath`, `world_map_autorun.cpp`, `WorldMapInterior`, `NpcDestination`, `preview.cpp`, `Capture`, `Triangle`, `TileKey`, `TileKey`, `OceanCrop`, `engine/exploration.cpp`, `TerrainRequest`, `WorldInteriorSurvey`, `bsp_capture.cpp`, `MapNpc`, `world_map_npcs.cpp`, `upload_surface`, `interior_map.cpp`, `interior_plan.hpp`, `update_world_map`, `Region`, `hud.cpp`, `world_map.cpp`, `WorldMapInteriorTileRequest`, `time_point`?**
  _High betweenness centrality (0.100) - this node is a cross-community bridge._
- **Are the 93 inferred relationships involving `main()` (e.g. with `sun_blocker_name()` and `cropped_level()`) actually correct?**
  _`main()` has 93 INFERRED edges - model-reasoned connections that need verification._
- **What connects `last_player_reason`, `attack_state`, `ignores_armor` to the rest of the system?**
  _797 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `TileModels` be split into smaller, more focused modules?**
  _Cohesion score 0.09090909090909091 - nodes in this community are weakly interconnected._
- **Why does `span` connect `Vec3` to `route_stroke.hpp`, `Pin`, `algorithm`, `tile_disk_cache.cpp`, `world_map_items.cpp`, `render_portrait`, `Texture`, `preview.cpp`, `Capture`, `uint64_t`, `TileDiskCache`, `TileKey`, `TileKey`, `npc_services.hpp`, `OceanCrop`, `map_preview_tests.cpp`, `bsp_capture.cpp`, `world_map_npcs.hpp`, `upload_surface`, `interior_plan.hpp`, `update_world_map`, `WorldMapInteriorTileRequest`, `map/exploration.cpp`, `TileValidation`, `texture.cpp`, `WorldMapTileId`, `World`?**
  _High betweenness centrality (0.055) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `log_line()` (e.g. with `begin_union_hud_load()` and `capture_minimap_frame()`) actually correct?**
  _`log_line()` has 59 INFERRED edges - model-reasoned connections that need verification._
- **Should `GroundItem` be split into smaller, more focused modules?**
  _Cohesion score 0.13333333333333333 - nodes in this community are weakly interconnected._