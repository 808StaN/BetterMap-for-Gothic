# Graph Report - Gothic Minimap - union plugin  (2026-12-19)

## Corpus Check
- 96 files · ~146,430 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 10 file(s) not represented in the graph (top: .bat 4, (none) 1, .vm 1)

## Summary
- 2506 nodes · 5732 edges · 246 communities (133 shown, 113 thin omitted)
- Extraction: 89% EXTRACTED · 11% INFERRED · 0% AMBIGUOUS · INFERRED: 614 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `ce2e0f9c`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- TileModels
- GroundItem
- plugin.cpp
- EnclosedFloorSurvey
- MapNpc
- world_map_route.cpp
- common.ps1
- Pin
- InteriorPlan
- log_line
- init_world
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
- world_map_interior.cpp
- union_hud_probe.cpp
- language.cpp
- Capture
- uint64_t
- TileDiskCache
- TextureFormat
- CompassLabels
- DecorationCapture
- NpcSearch
- OceanCrop
- MapRect
- engine/exploration.cpp
- Layout
- TerrainRequest
- WorldInteriorSurvey
- bsp_capture.cpp
- log.hpp
- world_map_npcs.cpp
- HudTiming
- DiskTileBatch
- upload_surface
- interior_map.cpp
- ItemSearch
- WorldMapPyramid
- world_map_is_open
- interior_plan.hpp
- .Blit
- HudRowFilter
- Point
- CreaturePortrait
- world_map_portrait.cpp
- texture_for
- ItemKind
- Region
- world_map_disk.cpp
- Command
- Row
- MinimapRouteLayer
- skin_positions
- hud.cpp
- settings_menu_scroll.cpp
- CachedHudTile
- Run
- ULONGLONG
- span
- map/exploration.hpp
- ItemFields
- read_reward
- InteriorTileStamp
- ram_overlay.hpp
- CachedPortrait
- map/exploration.cpp
- time_point
- TileValidation
- TileKey
- texture.cpp
- NpcPortraitTexture
- TileLayers
- WorldMapTileId
- ColorSample
- World
- engine/world_map.hpp
- route_stroke.hpp
- Binding
- HudRotation
- skin_positions
- generate-pin-art.py
- Rgb
- ram_counter.cpp
- ExplorationFogTile
- map_preview_tests.cpp
- tile_disk_cache.cpp
- WorldMapRoute
- world_map_items.cpp
- TileHeader
- render_portrait
- InteriorTileStamp
- on_game_exit
- cmath
- Pixels
- ItemSource
- BetterMap on Steam Workshop
- WorldMapCamera
- tile_disk_cache_tests.cpp
- Stage
- .Blit
- Triangle
- Read
- TileKey
- FogView
- filesystem
- LiveMap
- Point
- .HandleEvent
- npc_services.hpp
- world_map_items.hpp
- Sample
- InventoryBehavior
- windows
- WorldMapLod
- optional
- InteriorTile
- ControlHelpLine
- DialSample
- Candidate
- Column
- LegacyKey

## God Nodes (most connected - your core abstractions)
1. `main()` - 122 edges
2. `Vec3` - 116 edges
3. `Point` - 80 edges
4. `log_line()` - 61 edges
5. `update_world_map()` - 53 edges
6. `span` - 50 edges
7. `MapRect` - 49 edges
8. `TileKey` - 48 edges
9. `Rgb` - 47 edges
10. `EnclosedFloorSurvey` - 43 edges

## Surprising Connections (you probably didn't know these)
- `main()` --references--> `EnclosedFloorSurvey`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/world_map_interior.hpp
- `main()` --references--> `Preview`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/preview.hpp
- `restore()` --calls--> `request_disk_tiles()`  [INFERRED]
  tests/tile_disk_cache_tests.cpp → src/engine/tile_disk_cache.cpp
- `main()` --calls--> `save_disk_tile()`  [INFERRED]
  tests/tile_disk_cache_tests.cpp → src/engine/tile_disk_cache.cpp
- `main()` --calls--> `exploration_bit()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/exploration.hpp

## Import Cycles
- None detected.

## Communities (246 total, 113 thin omitted)

### Community 0 - "TileModels"
Cohesion: 0.09
Nodes (18): draw_model_surface(), TileModels, excluded, face, front_facing_canopy, leaf_index, node_index, node_visual_id (+10 more)

### Community 1 - "GroundItem"
Cohesion: 0.13
Nodes (12): GroundItem, amount, empty_site, instance, key, kind, locked, meters (+4 more)

### Community 2 - "plugin.cpp"
Cohesion: 0.10
Nodes (20): begin_minimap_load(), end_minimap_load(), invalidate(), minimap_is_loading(), oCGame, reset_minimap_capture(), set_flat_minimap(), captures_map() (+12 more)

### Community 3 - "EnclosedFloorSurvey"
Cohesion: 0.08
Nodes (15): EnclosedFloorSurvey::take_plan(), EnclosedFloorSurvey, columns_, floor_count_, next_, next_column_, origin_, pending_ (+7 more)

### Community 4 - "MapNpc"
Cohesion: 0.09
Nodes (20): MapNpc, approximate, attitude, can_talk, guild, hp, id, MapNpc::marker_position() (+12 more)

### Community 5 - "world_map_route.cpp"
Cohesion: 0.21
Nodes (17): can_walk_connector(), closest_waypoints(), copy_position(), find_route(), find_world_map_floor_route(), find_world_map_item_route(), find_world_map_npc_route(), find_world_map_route() (+9 more)

### Community 6 - "common.ps1"
Cohesion: 0.14
Nodes (11): Get-GameCandidates(), Get-RegistryValue(), Get-SteamLibraries(), Invoke-Tool(), Publish-StagedFile(), Resolve-GameRoot(), Test-UnionGame(), Assert-NoOtherMapPlugin() (+3 more)

### Community 7 - "Pin"
Cohesion: 0.11
Nodes (19): follow(), NpcLink, session, symbol, unique, Pin, description, floor (+11 more)

### Community 8 - "InteriorPlan"
Cohesion: 0.08
Nodes (16): InteriorPlan, center_, default_reach, floors_, grid_center_, half_, InteriorPlan::InteriorPlan(), max_step (+8 more)

### Community 9 - "log_line"
Cohesion: 0.11
Nodes (16): log_line(), system_path(), end_union_hud_load(), read_stage(), Trace, after, start_tile_disk_cache(), CApplication (+8 more)

### Community 10 - "init_world"
Cohesion: 0.09
Nodes (22): exploration_bands(), exploration_fades(), AtlasTile, fade_start, last_seen, pixels, retry_upload, texture (+14 more)

### Community 11 - "algorithm"
Cohesion: 0.17
Nodes (7): WorldMapNavigation, custom_pin, destination, npc, remaining, route_head, route_revision

### Community 12 - "Gothic Minimap"
Cohesion: 0.13
Nodes (11): Compatibility diagnostics, Geometry proof, Standalone geometry proof, Floor-aware local maps, Technical implementation plan, BSP leaf and polygon collections, Engine research, Win32 build and CTest evidence (+3 more)

### Community 13 - "hud_layout.cpp"
Cohesion: 0.18
Nodes (20): arrow_screen_size(), argb(), arrow_at(), arrow_pixel(), arrow_texture_pixel(), bezel_at(), bezel_pixel(), destination_pin_at() (+12 more)

### Community 14 - "World-aligned tiled HUD runtime evidence"
Cohesion: 0.40
Nodes (5): ARGB4444 ordered dithering fallback, HUD area filter and antialiasing, World-aligned tiled HUD runtime evidence, Union HUD runtime verification, Union tiled HUD probe

### Community 15 - "redraw_terrain"
Cohesion: 0.17
Nodes (17): hud_dimensions(), hud_terrain_radius(), HudFormat, dithered, full_color, layered, square, redraw_terrain() (+9 more)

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
Cohesion: 0.14
Nodes (6): WorldMapInterior::WorldMapInterior(), WorldMapInterior, columns_, direction_, next_, pending_

### Community 42 - "map_installation_fingerprint"
Cohesion: 0.31
Nodes (4): map_installation_fingerprint(), slot_path(), TileFingerprint, value

### Community 43 - "Vec3"
Cohesion: 0.18
Nodes (17): world_map_interior_feet(), Vec3, x, y, z, advance_world_map_route(), world_map_remaining_distance(), world_map_route_distance() (+9 more)

### Community 44 - "Archive"
Cohesion: 0.14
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
Cohesion: 0.26
Nodes (6): edge(), finite(), MapVertex, position, uv, slope_shade()

### Community 50 - "update_union_hud_probe"
Cohesion: 0.06
Nodes (39): update_union_hud_probe(), update_exploration(), reset_interior_map(), DecorationTilePixels, floor_at_time(), FloorTile, current, detail (+31 more)

### Community 51 - "InteriorTileCapture"
Cohesion: 0.18
Nodes (9): InteriorMapSnapshot, active, complete, layer, plan, InteriorPlan, oCNpc, oCWorld (+1 more)

### Community 53 - "union_hud_probe.cpp"
Cohesion: 0.12
Nodes (22): set_exploration_animations(), set_exploration_enabled(), set_exploration_radius(), stop_tile_disk_cache(), clear_zoom_notice(), Clock, hud_x(), read_union_hud_options() (+14 more)

### Community 54 - "language.cpp"
Cohesion: 0.13
Nodes (14): catalog(), cycle(), display_name(), encode(), field(), identify(), initialize(), Language (+6 more)

### Community 55 - "Capture"
Cohesion: 0.08
Nodes (24): Capture, decoded, detailed, faces, flat, forward, frames, leaf_index (+16 more)

### Community 56 - "uint64_t"
Cohesion: 0.13
Nodes (18): cache_portrait(), DetailHeader, assets, checksum, level, revision, version, x (+10 more)

### Community 57 - "TileDiskCache"
Cohesion: 0.12
Nodes (10): discard_tile_disk_reads(), TileDiskCache, changed_, mutex_, pending_, ready_, serial_, stopped_ (+2 more)

### Community 58 - "TextureFormat"
Cohesion: 0.12
Nodes (14): TextureFormat, abgr8, argb1555, argb4444, argb8, bgr8, bgra8, dxt1 (+6 more)

### Community 59 - "CompassLabels"
Cohesion: 0.50
Nodes (4): CompassLabels, all, none, north_only

### Community 60 - "DecorationCapture"
Cohesion: 0.25
Nodes (7): DecorationCapture, capture, complete, key, models, models_done, pixels

### Community 61 - "NpcSearch"
Cohesion: 0.14
Nodes (14): NpcSearch, confirm, dirty, first, hits, length, open, selected (+6 more)

### Community 62 - "OceanCrop"
Cohesion: 0.07
Nodes (23): cropped_level(), Edges, east, north, south, west, OceanCrop, budget (+15 more)

### Community 63 - "MapRect"
Cohesion: 0.04
Nodes (51): ControlsLayout, button, column_gap, input_width, line_height, padding, panel, section_gap (+43 more)

### Community 64 - "engine/exploration.cpp"
Cohesion: 0.15
Nodes (16): configure_hooks(), CopyToCurrent, install_exploration_hooks(), on_copy_to_current(), on_save(), remove_exploration_hooks(), reset_exploration(), Save (+8 more)

### Community 65 - "Layout"
Cohesion: 0.09
Nodes (15): draw_scrollbar(), Layout, back, back_y, bar_left, bar_width, bottom, count (+7 more)

### Community 66 - "TerrainRequest"
Cohesion: 0.06
Nodes (35): compose_terrain(), compose_terrain_frame(), elapsed_ms(), terrain_mask(), TerrainFrame, capacity, compose_ms, composed (+27 more)

### Community 67 - "WorldInteriorSurvey"
Cohesion: 0.10
Nodes (17): world_map_interior_epoch(), WorldInteriorSurvey, enclosed, enclosed_geometry_done, epoch, feet, floor_change, focused_floor (+9 more)

### Community 68 - "bsp_capture.cpp"
Cohesion: 0.14
Nodes (17): capture_minimap_frame(), capture_union_bmp_once(), Clock, copy_vector(), fingerprint_polygon(), is_baked_canopy_backface(), map_polygon(), PolygonSurface (+9 more)

### Community 71 - "world_map_npcs.cpp"
Cohesion: 0.10
Nodes (30): Attitude, attitude_to_hero(), copy_position(), engine_activation_position(), filter_option(), map_attitude(), map_npc_marker_fraction(), NpcAttitudeScripts (+22 more)

### Community 72 - "HudTiming"
Cohesion: 0.17
Nodes (10): HudTiming, capture, compose, latency, since, texture, Timing, count (+2 more)

### Community 73 - "DiskTileBatch"
Cohesion: 0.32
Nodes (4): DiskTileBatch, read_ms, tiles, take_disk_tiles()

### Community 74 - "upload_surface"
Cohesion: 0.21
Nodes (12): attach_panel(), HudDimensions, height, texture_size, width, rebuild_panel(), upload_arrow(), upload_bezel() (+4 more)

### Community 75 - "interior_map.cpp"
Cohesion: 0.17
Nodes (17): advance_enclosed_geometry(), begin_plan(), Clock, collect_interior_waypoints(), confirm_floor_change(), confirm_mode(), different_floor(), focus_world_interior() (+9 more)

### Community 76 - "ItemSearch"
Cohesion: 0.09
Nodes (20): ItemGroup, center, count, index, ItemSearch, categories, counts, dirty (+12 more)

### Community 78 - "WorldMapPyramid"
Cohesion: 0.23
Nodes (6): world_map_pyramid(), WorldMapPyramid, base_levels, bounds, max_extra, overview_level

### Community 81 - "world_map_is_open"
Cohesion: 0.29
Nodes (3): MinimapView, RamView, world_map_is_open()

### Community 82 - "interior_plan.hpp"
Cohesion: 0.17
Nodes (3): InteriorPlan, normalize_cached_background(), interior_overlay_argb()

### Community 83 - ".Blit"
Cohesion: 0.08
Nodes (64): exploration_visible(), world_map_interior_plan(), on_menu_loop(), add_pin_at(), AtlasKey, pause_world_map_autorun(), reset_world_map_autorun(), set_world_map_autorun_input_enabled() (+56 more)

### Community 84 - "HudRowFilter"
Cohesion: 0.21
Nodes (9): hud_filter_axis(), hud_filter_pixel(), HudRowFilter, rows, source_rows, TileTap, local, tile (+1 more)

### Community 85 - "Point"
Cohesion: 0.17
Nodes (19): draw_arrow(), draw_pin_icon(), draw_pin_sprite(), draw_route(), item_at(), ItemMarker, count, index (+11 more)

### Community 86 - "CreaturePortrait"
Cohesion: 0.33
Nodes (4): CreaturePortrait, ambiguous, model_asset, pixels

### Community 88 - "world_map_portrait.cpp"
Cohesion: 0.17
Nodes (10): DetachedModel, has_compiled_visual(), load_detached_npc_model(), release_map_npc_portrait_texture(), ReleasePrototype, ReleaseVisual, reset_map_npc_portraits(), upload_map_npc_portrait() (+2 more)

### Community 89 - "texture_for"
Cohesion: 0.36
Nodes (4): palette(), texture_for(), compiled_world_texture_name(), read_world_texture()

### Community 91 - "ItemKind"
Cohesion: 0.13
Nodes (13): ItemKind, ammo, armor, chest, document, food, jewelry, other (+5 more)

### Community 93 - "Region"
Cohesion: 0.16
Nodes (10): AtlasCapture, capture, models, terrain_done, overlaps_leaf(), set_minimap_page(), Region, radius (+2 more)

### Community 94 - "world_map_disk.cpp"
Cohesion: 0.30
Nodes (12): discard_atlas_disk_work(), discard_visited_atlas(), open_atlas_archive(), open_visited_atlas(), publish_atlas_archive(), read_atlas_detail(), read_atlas_tiles(), read_visited_details() (+4 more)

### Community 95 - "Command"
Cohesion: 0.10
Nodes (20): AtlasDiskOperation, discard, open, publish, read, read_detail, write, write_detail (+12 more)

### Community 96 - "Row"
Cohesion: 0.11
Nodes (15): ItemPlacement, dont_render, hidden, item, y, Row, control, heading (+7 more)

### Community 97 - "MinimapRouteLayer"
Cohesion: 0.14
Nodes (12): MinimapRouteLayer, coverage, fog_revision, half, offset, pixels, projection, retry (+4 more)

### Community 99 - "skin_positions"
Cohesion: 0.28
Nodes (11): MapNpcId, instance, token, find_portrait_npc(), inspect_appearance(), log_portrait_status(), model_asset(), npc_model() (+3 more)

### Community 100 - "hud.cpp"
Cohesion: 0.17
Nodes (16): can_draw(), clear_minimap_page(), copy_vector(), draw_map(), draw_minimap_hud(), draw_square(), oCGame, PendingPage (+8 more)

### Community 102 - "settings_menu_scroll.cpp"
Cohesion: 0.26
Nodes (9): cursor_position(), drag_to(), font_height(), keep_selection_visible(), measure(), move_y(), render_settings_menu(), scroll_settings_menu() (+1 more)

### Community 103 - "CachedHudTile"
Cohesion: 0.23
Nodes (11): CachedHudTile, geometry, tile, HudTile, key, pixels, read_tile(), save_disk_tile() (+3 more)

### Community 104 - "Run"
Cohesion: 0.33
Nodes (3): Run, argb, count

### Community 105 - "ULONGLONG"
Cohesion: 0.10
Nodes (36): browse_exploration(), current_tiles(), exploration_enabled(), exploration_fog_tile(), exploration_revision(), exploration_tiles(), renderer_surface_lost(), pack_argb4444() (+28 more)

### Community 106 - "span"
Cohesion: 0.18
Nodes (10): span, set_world_map_interior_overview(), Texel, alpha, color, inspect(), Instruction, op (+2 more)

### Community 107 - "map/exploration.hpp"
Cohesion: 0.14
Nodes (11): ExplorationFade, bands, start, tiles, ExplorationBand, bottom, spans, top (+3 more)

### Community 108 - "ItemFields"
Cohesion: 0.29
Nodes (6): ItemFields, base, category, description, flags, name

### Community 109 - "read_reward"
Cohesion: 0.23
Nodes (9): instructions(), symbol_at(), classify(), literal(), read_reward(), read_rewards(), RewardSite, instances (+1 more)

### Community 110 - "InteriorTileStamp"
Cohesion: 0.18
Nodes (10): PolygonBounds, max_x, max_z, min_x, min_z, PolygonStamp, applied, bounds (+2 more)

### Community 112 - "ram_overlay.hpp"
Cohesion: 0.31
Nodes (5): RamTiles, bytes, seen, update_ram_overlay(), count_atlas_pixels()

### Community 113 - "CachedPortrait"
Cohesion: 0.29
Nodes (6): CreatureAppearance, details, instance, PortraitAppearance, creature, exact

### Community 115 - "map/exploration.cpp"
Cohesion: 0.17
Nodes (14): cell_at(), exploration_bit(), exploration_radius_meters(), ExplorationProgress, ExplorationTiles, explored_bands(), is_explored(), read_exploration() (+6 more)

### Community 116 - "time_point"
Cohesion: 0.27
Nodes (5): InteriorTileCache, overlaps(), prepare_world_interior(), step_tile(), update_interior_tiles()

### Community 117 - "TileValidation"
Cohesion: 0.09
Nodes (15): TileValidation, active, candidates, leaf_index, poly_index, polygons, read_ms, started (+7 more)

### Community 118 - "TileKey"
Cohesion: 0.18
Nodes (11): needs_union_hud_decorations(), needs_union_hud_detail(), hud_tile_bounds(), HudTileBounds, first, last, TileKey, x (+3 more)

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
Cohesion: 0.13
Nodes (12): AtlasSchedule, leaves_, ready_, remaining_, AtlasWork, cost_, finished_, total_ (+4 more)

### Community 125 - "ColorSample"
Cohesion: 0.13
Nodes (11): ColorSample, b, g, r, weight, sample_scrollbar_colors(), ScrollbarColors, edge (+3 more)

### Community 126 - "World"
Cohesion: 0.15
Nodes (13): read(), Registry, snapshot(), World, bounds, center, extra_levels, level (+5 more)

### Community 127 - "engine/world_map.hpp"
Cohesion: 0.17
Nodes (9): oCNpc, oCWorld, zCTexture, oCWorld, WorldMapTileRequest, keys, level, nearest (+1 more)

### Community 130 - "route_stroke.hpp"
Cohesion: 0.16
Nodes (10): clip_route_pixel_to_circle(), round_route(), route_coverage_argb(), route_line_position(), RouteCoverage, core, outline, RouteLinePosition (+2 more)

### Community 131 - "Binding"
Cohesion: 0.33
Nodes (6): Binding, default_index, label_item, legacy_option, scan_code_option, value_item

### Community 132 - "HudRotation"
Cohesion: 0.15
Nodes (15): draw_compass_labels(), draw_hud_quad(), draw_minimap_pins(), draw_navigation_pin(), draw_player_arrow(), draw_square_fallback(), hud_depth(), hud_vertex() (+7 more)

### Community 133 - "skin_positions"
Cohesion: 0.14
Nodes (10): classic_face(), Portrait, bottom, faces, left, right, portrait_texture(), textures (+2 more)

### Community 135 - "Rgb"
Cohesion: 0.18
Nodes (8): Face, color, points, texture, Rgb, b, g, r

### Community 136 - "ram_counter.cpp"
Cohesion: 0.28
Nodes (3): bettermap_live_bytes(), operator delete(), operator new()

### Community 140 - "ExplorationFogTile"
Cohesion: 0.15
Nodes (8): FogTexture, fog, ready, texture, ExplorationFogTile::has_feather(), ExplorationFogTile, side, weights

### Community 144 - "tile_disk_cache.cpp"
Cohesion: 0.36
Nodes (6): Clock, staged_volume(), volume_header(), volume_name(), VolumeHeader, WorkshopSources

### Community 147 - "WorldMapRoute"
Cohesion: 0.24
Nodes (7): oCNpc, oCWorld, WorldMapRoute, first_nonwalking_point, npc_target, points, reaches_pin

### Community 149 - "world_map_items.cpp"
Cohesion: 0.26
Nodes (9): dig_site(), dig_site_is_buried(), distance_to(), map_item_exists(), near_waypoint(), on_ground(), scan_map_items(), treasure_box() (+1 more)

### Community 158 - "TileHeader"
Cohesion: 0.25
Nodes (7): TileHeader, checksum, format_id, geometry, world, x, z

### Community 159 - "render_portrait"
Cohesion: 0.31
Nodes (5): render_portrait(), skin_positions(), skin_texture_state(), standing_animation(), standing_bones()

### Community 163 - "InteriorTileStamp"
Cohesion: 0.12
Nodes (14): interior_stamp(), InteriorTileCapture, bsp_done, capture, keys, models, snapshot, stamp (+6 more)

### Community 166 - "on_game_exit"
Cohesion: 0.25
Nodes (7): begin_union_hud_load(), begin_exploration_save_load(), remove_ram_overlay(), on_game_exit(), on_new_game_begin(), on_savegame_load_begin(), stop_atlas_disk()

### Community 167 - "cmath"
Cohesion: 0.24
Nodes (5): item_key(), plant_instance(), npc_marker_position(), npc_route_target_moved(), npc_search_key()

### Community 169 - "Pixels"
Cohesion: 0.17
Nodes (12): CachedPortrait, appearance, has_model, pixels, exact_portrait(), map_npc_portrait_key(), Pixels, argb (+4 more)

### Community 172 - "ItemSource"
Cohesion: 0.22
Nodes (8): ItemTarget, instance, source, token, ItemSource, chest, ground, treasure

### Community 173 - "BetterMap on Steam Workshop"
Cohesion: 0.40
Nodes (4): BetterMap on Steam Workshop, First upload only, Prepare a release, Updates

### Community 175 - "WorldMapCamera"
Cohesion: 0.19
Nodes (6): WorldMapCamera, bounds, center, opening_focus, viewport, zoom

### Community 178 - "tile_disk_cache_tests.cpp"
Cohesion: 0.13
Nodes (10): await_atlas(), check(), restore(), system_path(), TestInstallation, root, source, staged (+2 more)

### Community 179 - "Stage"
Cohesion: 0.25
Nodes (8): Stage, AttachOnly, Capture, EndFrame, EndFrameWithoutRender, Hud, Loads, Render

### Community 182 - ".Blit"
Cohesion: 0.20
Nodes (34): bottom_map_button_row(), controls_layout(), diamond(), draw_checkbox(), draw_controls(), draw_destination_pin(), draw_interior_button(), draw_item_search() (+26 more)

### Community 183 - "Triangle"
Cohesion: 0.29
Nodes (7): Triangle, a, b, c, cursor, first, last

### Community 184 - "Read"
Cohesion: 0.29
Nodes (6): Read, keys, serial, side, world, request_disk_tiles()

### Community 186 - "TileKey"
Cohesion: 0.16
Nodes (19): hud_distance_to_tile(), hud_fade_weight(), hud_filter_radius(), hud_mix_overlay(), hud_mix_rgb(), hud_tile_region(), hud_world_radius(), hud_zoom_after_hold() (+11 more)

### Community 187 - "FogView"
Cohesion: 0.33
Nodes (5): FogView, fade_time, first, last, revision

### Community 189 - "LiveMap"
Cohesion: 0.25
Nodes (7): LiveMap, camera, enclosed, id, interior, pyramid, title

### Community 190 - "Point"
Cohesion: 0.12
Nodes (14): hud_layout(), hud_pin_placement(), hud_rgb555(), HudLayout, center, half, HudPinPlacement, edge_weight (+6 more)

### Community 191 - ".HandleEvent"
Cohesion: 0.29
Nodes (6): AtlasView, confirm_pin_dialog(), move_item_selection(), toggle_npc_search(), type_map_key(), type_npc_search_key()

### Community 192 - "npc_services.hpp"
Cohesion: 0.57
Nodes (5): available(), Code, lesson(), lesson_choices(), operand()

### Community 194 - "world_map_items.hpp"
Cohesion: 0.50
Nodes (3): oCWorld, zCRenderer, zCTexture

### Community 195 - "Sample"
Cohesion: 0.40
Nodes (5): Sample, key, position, queued, y

### Community 196 - "InventoryBehavior"
Cohesion: 0.50
Nodes (4): InventoryBehavior, hide, keep_position, move_left

### Community 199 - "WorldMapLod"
Cohesion: 0.36
Nodes (4): WorldMapLod, from, start, target

### Community 200 - "optional"
Cohesion: 0.15
Nodes (17): destination_custom_pin(), DestinationClick, pin, pixel, tick, draw_custom_pins(), interior_overview_ready(), interior_tile_revision() (+9 more)

### Community 203 - "InteriorTile"
Cohesion: 0.07
Nodes (26): center_of(), InteriorOverview, level, pages, revisions, InteriorOverviewPage, dirty, has_floor (+18 more)

### Community 222 - "ControlHelpLine"
Cohesion: 0.67
Nodes (3): ControlHelpLine, action, input

### Community 234 - "DialSample"
Cohesion: 0.33
Nodes (6): DialSample, b, g, map_weight, opacity, r

### Community 235 - "Candidate"
Cohesion: 0.50
Nodes (4): Candidate, cached, geometry, region

### Community 236 - "Column"
Cohesion: 0.50
Nodes (3): Column, first, floors

### Community 237 - "LegacyKey"
Cohesion: 0.67
Nodes (3): LegacyKey, code, name

## Knowledge Gaps
- **788 isolated node(s):** `last_player_reason`, `attack_state`, `ignores_armor`, `ignores_fake_guild`, `current_level` (+783 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1112 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **113 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `Vec3` to `GroundItem`, `EnclosedFloorSurvey`, `MapNpc`, `skin_positions`, `world_map_route.cpp`, `InteriorPlan`, `hud_layout.cpp`, `redraw_terrain`, `WorldMapRoute`, `world_map_items.cpp`, `cmath`, `world_map_autorun.cpp`, `WorldMapInterior`, `NpcDestination`, `preview.cpp`, `update_union_hud_probe`, `world_map_interior.cpp`, `union_hud_probe.cpp`, `Capture`, `Triangle`, `TileKey`, `OceanCrop`, `Point`, `TerrainRequest`, `WorldInteriorSurvey`, `bsp_capture.cpp`, `Sample`, `world_map_npcs.cpp`, `optional`, `upload_surface`, `interior_map.cpp`, `interior_plan.hpp`, `.Blit`, `hud.cpp`, `read_reward`, `time_point`, `TileKey`?**
  _High betweenness centrality (0.107) - this node is a cross-community bridge._
- **Are the 115 inferred relationships involving `main()` (e.g. with `sun_blocker_name()` and `cropped_level()`) actually correct?**
  _`main()` has 115 INFERRED edges - model-reasoned connections that need verification._
- **What connects `last_player_reason`, `attack_state`, `ignores_armor` to the rest of the system?**
  _788 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `TileModels` be split into smaller, more focused modules?**
  _Cohesion score 0.08831908831908832 - nodes in this community are weakly interconnected._
- **Why does `main()` connect `TileKey` to `route_stroke.hpp`, `EnclosedFloorSurvey`, `HudRotation`, `InteriorPlan`, `hud_layout.cpp`, `map_preview_tests.cpp`, `cmath`, `WorldMapInterior`, `Vec3`, `Preview`, `WorldMapCamera`, `preview.cpp`, `world_map_interior.cpp`, `Point`, `OceanCrop`, `MapRect`, `bsp_capture.cpp`, `WorldMapLod`, `optional`, `ItemSearch`, `WorldMapPyramid`, `interior_plan.hpp`, `HudRowFilter`, `Point`, `ItemKind`, `Region`, `span`, `map/exploration.cpp`, `TileKey`, `texture.cpp`, `WorldMapTileId`?**
  _High betweenness centrality (0.042) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `log_line()` (e.g. with `begin_union_hud_load()` and `capture_minimap_frame()`) actually correct?**
  _`log_line()` has 59 INFERRED edges - model-reasoned connections that need verification._
- **Should `GroundItem` be split into smaller, more focused modules?**
  _Cohesion score 0.13333333333333333 - nodes in this community are weakly interconnected._