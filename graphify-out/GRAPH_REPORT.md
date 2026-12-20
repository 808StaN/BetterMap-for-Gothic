# Graph Report - Gothic Minimap - union plugin  (2026-12-20)

## Corpus Check
- 96 files · ~151,837 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 10 file(s) not represented in the graph (top: .bat 4, (none) 1, .vm 1)

## Summary
- 2593 nodes · 5890 edges · 230 communities (124 shown, 106 thin omitted)
- Extraction: 90% EXTRACTED · 10% INFERRED · 0% AMBIGUOUS · INFERRED: 595 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `4c2829a7`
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
- ItemPlacement
- world_map.cpp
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
- redraw_terrain
- world_map_autorun.cpp
- MapNpc
- world_map_disk.cpp
- Vec3
- Archive
- zoom_keys.cpp
- Preview
- MapNpcId
- AtlasDisk
- preview.cpp
- map/exploration.cpp
- InteriorTileCapture
- interior_map.cpp
- TerrainTile
- world_map_npcs.cpp
- engine/world_map.hpp
- AtlasTile
- map_installation_fingerprint
- TextureFormat
- ItemKind
- npc_services.hpp
- CachedPortrait
- OceanCrop
- MapRect
- engine/exploration.cpp
- Layout
- TerrainRequest
- DecorationCapture
- .add
- draw_npc_tooltip
- texture_for
- HudTiming
- .HandleEvent
- update_union_hud_probe
- Run
- ItemSearch
- hud.cpp
- DialSample
- interior_plan.hpp
- read_pointer
- HudRowFilter
- FloorTile
- Texture
- Capture
- language.cpp
- world_map_portrait.cpp
- Region
- world_map_disk.cpp
- Command
- Row
- WorldMapInterior
- CreaturePortrait
- NpcDestination
- settings_menu_scroll.cpp
- MinimapRouteLayer
- plugin.cpp
- upload_world_map_argb
- Language
- TileDiskCache
- Rgb
- Pin
- TileValidation
- ram_overlay.hpp
- InventoryBehavior
- NpcSearchHit
- time_point
- TileValidation
- NpcPortraitTexture
- texture.cpp
- main
- TileLayers
- WorldMapTileId
- ColorSample
- World
- route_stroke.hpp
- Point
- skin_positions
- generate-pin-art.py
- HudDimensions
- ram_counter.cpp
- TestInstallation
- bsp_capture.cpp
- world_map_items.cpp
- TileHeader
- filesystem
- Binding
- FogView
- WorldMapLod
- ItemSource
- BetterMap on Steam Workshop
- WorldMapCamera
- tile_disk_cache.hpp
- Pixels
- .Blit
- Triangle
- item_search.hpp
- WorldMapRoute
- NpcSearch
- world_map_npcs.hpp
- Sample
- windows
- tile_disk_cache.cpp
- Candidate
- hud_layout.hpp
- DiskTileBatch
- Stage
- Read
- LegacyKey

## God Nodes (most connected - your core abstractions)
1. `Vec3` - 116 edges
2. `main()` - 100 edges
3. `Point` - 80 edges
4. `log_line()` - 61 edges
5. `update_world_map()` - 53 edges
6. `MapNpc` - 51 edges
7. `span` - 50 edges
8. `MapRect` - 49 edges
9. `TileKey` - 48 edges
10. `Rgb` - 47 edges

## Surprising Connections (you probably didn't know these)
- `main()` --calls--> `interior_overlay_argb()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/world_map_interior.hpp
- `main()` --calls--> `sun_blocker_name()`  [INFERRED]
  tests/map_preview_tests.cpp → src/engine/map_material.hpp
- `main()` --calls--> `heading_on_map()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/hud_layout.cpp
- `main()` --calls--> `hud_layout()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/hud_layout.cpp
- `main()` --calls--> `map_window()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/hud_layout.cpp

## Import Cycles
- None detected.

## Communities (230 total, 106 thin omitted)

### Community 0 - "TileModels"
Cohesion: 0.09
Nodes (18): draw_model_surface(), TileModels, excluded, face, front_facing_canopy, leaf_index, node_index, node_visual_id (+10 more)

### Community 1 - "GroundItem"
Cohesion: 0.13
Nodes (12): GroundItem, amount, empty_site, instance, key, kind, locked, meters (+4 more)

### Community 2 - "InteriorTile"
Cohesion: 0.09
Nodes (22): append_npc_combat(), center_of(), InteriorOverview, level, pages, revisions, InteriorOverviewPage, dirty (+14 more)

### Community 3 - "EnclosedFloorSurvey"
Cohesion: 0.07
Nodes (18): Column, first, floors, EnclosedFloorSurvey::take_plan(), EnclosedFloorSurvey, columns_, floor_count_, next_ (+10 more)

### Community 4 - "WorldMapPyramid"
Cohesion: 0.13
Nodes (13): LiveMap, camera, enclosed, id, interior, pyramid, title, world_map_pyramid() (+5 more)

### Community 5 - "world_map_route.cpp"
Cohesion: 0.21
Nodes (17): can_walk_connector(), closest_waypoints(), copy_position(), find_route(), find_world_map_floor_route(), find_world_map_item_route(), find_world_map_npc_route(), find_world_map_route() (+9 more)

### Community 6 - "common.ps1"
Cohesion: 0.14
Nodes (11): Get-GameCandidates(), Get-RegistryValue(), Get-SteamLibraries(), Invoke-Tool(), Publish-StagedFile(), Resolve-GameRoot(), Test-UnionGame(), Assert-NoOtherMapPlugin() (+3 more)

### Community 7 - ".Blit"
Cohesion: 0.18
Nodes (14): draw_compass_labels(), draw_hud_quad(), draw_minimap_pins(), draw_navigation_pin(), draw_player_arrow(), draw_square_fallback(), hud_depth(), hud_vertex() (+6 more)

### Community 8 - "InteriorPlan"
Cohesion: 0.08
Nodes (16): InteriorPlan, center_, default_reach, floors_, grid_center_, half_, InteriorPlan::InteriorPlan(), max_step (+8 more)

### Community 9 - "log_line"
Cohesion: 0.11
Nodes (20): log_line(), begin_union_hud_load(), end_union_hud_load(), begin_exploration_save_load(), Trace, after, start_tile_disk_cache(), remove_ram_overlay() (+12 more)

### Community 10 - "ItemPlacement"
Cohesion: 0.25
Nodes (5): ItemPlacement, dont_render, hidden, item, y

### Community 11 - "world_map.cpp"
Cohesion: 0.08
Nodes (61): world_map_interior_plan(), AtlasKey, baseline_level(), can_open_map(), clear_interior_tiles(), clear_world_map_tiles(), close_world_map(), ControlHelpLine (+53 more)

### Community 12 - "Gothic Minimap"
Cohesion: 0.13
Nodes (11): Compatibility diagnostics, Geometry proof, Standalone geometry proof, Floor-aware local maps, Technical implementation plan, BSP leaf and polygon collections, Engine research, Win32 build and CTest evidence (+3 more)

### Community 13 - "hud_layout.cpp"
Cohesion: 0.22
Nodes (17): argb(), arrow_at(), arrow_pixel(), arrow_texture_pixel(), bezel_at(), bezel_pixel(), destination_pin_at(), destination_pin_texture_pixel() (+9 more)

### Community 14 - "World-aligned tiled HUD runtime evidence"
Cohesion: 0.40
Nodes (5): ARGB4444 ordered dithering fallback, HUD area filter and antialiasing, World-aligned tiled HUD runtime evidence, Union HUD runtime verification, Union tiled HUD probe

### Community 15 - "union_hud_probe.cpp"
Cohesion: 0.13
Nodes (19): clear_zoom_notice(), Clock, CompassLabels, all, none, north_only, compose_terrain(), compose_terrain_frame() (+11 more)

### Community 16 - "Pinned Gothic API"
Cohesion: 0.50
Nodes (3): Pinned Gothic API, GothicMinimap build target, map_preview static library

### Community 17 - "Union paired flat and textured BMP probe"
Cohesion: 0.67
Nodes (3): Union paired BMP runtime verification, Union flat BMP probe, Union paired flat and textured BMP probe

### Community 39 - "redraw_terrain"
Cohesion: 0.11
Nodes (25): arrow_screen_size(), hud_dimensions(), hud_terrain_radius(), HudFormat, dithered, full_color, layered, square (+17 more)

### Community 40 - "world_map_autorun.cpp"
Cohesion: 0.06
Nodes (35): AutorunInput, can_run(), configure_hooks(), continue_running(), feet_position(), gameplay_available(), hold_world_map_enter(), InputState (+27 more)

### Community 41 - "MapNpc"
Cohesion: 0.08
Nodes (23): MapNpc, approximate, attacks, attitude, base_damage, can_talk, dexterity, guild (+15 more)

### Community 42 - "world_map_disk.cpp"
Cohesion: 0.13
Nodes (17): discard_atlas_disk_work(), discard_visited_atlas(), open_atlas_archive(), open_visited_atlas(), publish_atlas_archive(), read_atlas_detail(), read_atlas_tiles(), read_visited_details() (+9 more)

### Community 43 - "Vec3"
Cohesion: 0.16
Nodes (20): span, npc_marker_position(), npc_route_target_moved(), npc_search_key(), Vec3, x, y, z (+12 more)

### Community 44 - "Archive"
Cohesion: 0.15
Nodes (11): HudTilePixels, map_tile_checksum(), Archive, assets_, current_details_, header_, input_, output_ (+3 more)

### Community 45 - "zoom_keys.cpp"
Cohesion: 0.18
Nodes (21): read_exploration_radius(), reset_settings_menu_scroll(), zCMenu, adjust_exploration_radius(), adjust_language(), check_activation_key_released(), configure_hook(), consume_menu_key() (+13 more)

### Community 46 - "Preview"
Cohesion: 0.09
Nodes (15): Preview::bmp(), Preview::overlay_pixels(), Preview, detail_size, floor_, height_, interior_above_floor, interior_below_floor (+7 more)

### Community 47 - "MapNpcId"
Cohesion: 0.25
Nodes (13): MapNpcId, instance, token, find_portrait_npc(), inspect_appearance(), log_portrait_status(), model_asset(), npc_model() (+5 more)

### Community 48 - "AtlasDisk"
Cohesion: 0.09
Nodes (18): AtlasDisk, changed_, generation_, mutex_, pending_, result_, stopped_, thread_ (+10 more)

### Community 49 - "preview.cpp"
Cohesion: 0.20
Nodes (7): palette(), edge(), finite(), MapVertex, position, uv, slope_shade()

### Community 50 - "map/exploration.cpp"
Cohesion: 0.11
Nodes (20): cell_at(), exploration_bit(), exploration_radius_meters(), ExplorationBand, bottom, spans, top, ExplorationProgress (+12 more)

### Community 51 - "InteriorTileCapture"
Cohesion: 0.12
Nodes (14): interior_stamp(), InteriorTileCapture, bsp_done, capture, keys, models, snapshot, stamp (+6 more)

### Community 52 - "interior_map.cpp"
Cohesion: 0.05
Nodes (45): advance_enclosed_geometry(), begin_plan(), Clock, collect_interior_waypoints(), confirm_floor_change(), confirm_mode(), different_floor(), focus_world_interior() (+37 more)

### Community 53 - "TerrainTile"
Cohesion: 0.20
Nodes (10): TerrainTile, arrived, decorations, decorations_arrived, decorations_ready, detail_arrived, detail_ready, detailed_decorations (+2 more)

### Community 54 - "world_map_npcs.cpp"
Cohesion: 0.07
Nodes (36): Attitude, attitude_to_hero(), CombatScriptInfo, has_immunity_marker, protection_labels, stock_wind_fist, copy_position(), engine_activation_position() (+28 more)

### Community 55 - "engine/world_map.hpp"
Cohesion: 0.12
Nodes (13): oCWorld, WorldMapNavigation, custom_pin, destination, npc, remaining, route_head, route_revision (+5 more)

### Community 56 - "AtlasTile"
Cohesion: 0.15
Nodes (12): AtlasTile, fade_start, last_seen, pixels, retry_upload, texture, draw_exploration_fog(), draw_surface_atlas() (+4 more)

### Community 57 - "map_installation_fingerprint"
Cohesion: 0.33
Nodes (3): map_installation_fingerprint(), TileFingerprint, value

### Community 58 - "TextureFormat"
Cohesion: 0.14
Nodes (14): TextureFormat, abgr8, argb1555, argb4444, argb8, bgr8, bgra8, dxt1 (+6 more)

### Community 59 - "ItemKind"
Cohesion: 0.13
Nodes (13): ItemKind, ammo, armor, chest, document, food, jewelry, other (+5 more)

### Community 60 - "npc_services.hpp"
Cohesion: 0.08
Nodes (45): available(), calls_teaching(), checks_unlearned(), Code, evaluate(), evaluate_guard(), Function, code (+37 more)

### Community 61 - "CachedPortrait"
Cohesion: 0.18
Nodes (10): CachedPortrait, appearance, has_model, pixels, CreatureAppearance, details, instance, PortraitAppearance (+2 more)

### Community 62 - "OceanCrop"
Cohesion: 0.07
Nodes (26): cropped_level(), Edges, east, north, south, west, OceanCrop, budget (+18 more)

### Community 63 - "MapRect"
Cohesion: 0.04
Nodes (50): ControlsLayout, button, column_gap, input_width, line_height, padding, panel, section_gap (+42 more)

### Community 64 - "engine/exploration.cpp"
Cohesion: 0.08
Nodes (32): browse_exploration(), configure_hooks(), CopyToCurrent, current_tiles(), exploration_bands(), exploration_fades(), exploration_fog_tile(), exploration_revision() (+24 more)

### Community 65 - "Layout"
Cohesion: 0.09
Nodes (15): draw_scrollbar(), Layout, back, back_y, bar_left, bar_width, bottom, count (+7 more)

### Community 66 - "TerrainRequest"
Cohesion: 0.08
Nodes (21): elapsed_ms(), TerrainFrame, capacity, compose_ms, composed, dimming, pixels, projection (+13 more)

### Community 67 - "DecorationCapture"
Cohesion: 0.25
Nodes (7): DecorationCapture, capture, complete, key, models, models_done, pixels

### Community 68 - ".add"
Cohesion: 0.18
Nodes (11): fingerprint_polygon(), is_baked_canopy_backface(), map_polygon(), PolygonSurface, bounds, have_uv, points, read_polygon_surface() (+3 more)

### Community 69 - "draw_npc_tooltip"
Cohesion: 0.10
Nodes (31): exploration_visible(), add_pin_at(), set_world_map_autorun_input_enabled(), choose_search_result(), destination_pin_contains(), displayed_npc(), displayed_npcs(), draw_npc_service_icon() (+23 more)

### Community 70 - "texture_for"
Cohesion: 0.26
Nodes (8): texture_for(), sample_scrollbar_colors(), invisible_ocean_helper(), classic_face(), compiled_texture_name(), compiled_world_texture_name(), read_compiled_world_texture(), read_world_texture()

### Community 72 - "HudTiming"
Cohesion: 0.17
Nodes (10): HudTiming, capture, compose, latency, since, texture, Timing, count (+2 more)

### Community 73 - ".HandleEvent"
Cohesion: 0.29
Nodes (6): AtlasView, confirm_pin_dialog(), move_item_selection(), toggle_npc_search(), type_map_key(), type_npc_search_key()

### Community 74 - "update_union_hud_probe"
Cohesion: 0.09
Nodes (28): update_union_hud_probe(), exploration_enabled(), renderer_surface_lost(), DecorationTilePixels, has_union_hud_tile(), InteriorTilePixels, InteriorTileSet, needs_union_hud_floor_detail() (+20 more)

### Community 75 - "Run"
Cohesion: 0.40
Nodes (3): Run, argb, count

### Community 76 - "ItemSearch"
Cohesion: 0.10
Nodes (20): ItemGroup, center, count, index, ItemSearch, categories, counts, dirty (+12 more)

### Community 78 - "hud.cpp"
Cohesion: 0.21
Nodes (13): can_draw(), clear_minimap_page(), copy_vector(), draw_map(), draw_minimap_hud(), draw_square(), oCGame, release() (+5 more)

### Community 81 - "DialSample"
Cohesion: 0.29
Nodes (6): DialSample, b, g, map_weight, opacity, r

### Community 82 - "interior_plan.hpp"
Cohesion: 0.18
Nodes (3): InteriorPlan, normalize_cached_background(), interior_overlay_argb()

### Community 83 - "read_pointer"
Cohesion: 0.12
Nodes (25): on_game_exit(), remove_world_map_autorun(), reset_world_map_autorun(), can_route_to_pin(), click_items(), click_map(), click_pins(), cursor_position() (+17 more)

### Community 84 - "HudRowFilter"
Cohesion: 0.20
Nodes (9): hud_filter_axis(), hud_filter_pixel(), HudRowFilter, rows, source_rows, TileTap, local, tile (+1 more)

### Community 85 - "FloorTile"
Cohesion: 0.12
Nodes (16): floor_at_time(), FloorTile, current, detail, detail_arrived, detail_ready, previous, previous_detail (+8 more)

### Community 86 - "Texture"
Cohesion: 0.22
Nodes (7): Texture::fully_transparent(), Texture, height_, max_mip_side, max_side, pixels_, width_

### Community 88 - "Capture"
Cohesion: 0.08
Nodes (25): Capture, decoded, detailed, faces, flat, forward, frames, leaf_index (+17 more)

### Community 89 - "language.cpp"
Cohesion: 0.19
Nodes (9): catalog(), cycle(), display_name(), encode(), field(), identify(), initialize(), refresh() (+1 more)

### Community 91 - "world_map_portrait.cpp"
Cohesion: 0.19
Nodes (7): DetachedModel, has_compiled_visual(), load_detached_npc_model(), release_map_npc_portrait_texture(), ReleasePrototype, ReleaseVisual, reset_map_npc_portraits()

### Community 93 - "Region"
Cohesion: 0.11
Nodes (16): AtlasCapture, capture, models, terrain_done, overlaps_leaf(), PendingPage, image, region (+8 more)

### Community 94 - "world_map_disk.cpp"
Cohesion: 0.12
Nodes (19): system_path(), cache_portrait(), DetailHeader, assets, checksum, level, revision, version (+11 more)

### Community 95 - "Command"
Cohesion: 0.10
Nodes (20): AtlasDiskOperation, discard, open, publish, read, read_detail, write, write_detail (+12 more)

### Community 96 - "Row"
Cohesion: 0.18
Nodes (10): Row, control, heading, heading_height, height, label, label_height, start (+2 more)

### Community 97 - "WorldMapInterior"
Cohesion: 0.12
Nodes (8): EnclosedFloorSurvey::project_batch(), EnclosedFloorSurvey::rasterize_batch(), WorldMapInterior::WorldMapInterior(), WorldMapInterior, columns_, direction_, next_, pending_

### Community 99 - "CreaturePortrait"
Cohesion: 0.33
Nodes (4): CreaturePortrait, ambiguous, model_asset, pixels

### Community 100 - "NpcDestination"
Cohesion: 0.50
Nodes (4): NpcDestination, id, routed_approximate, routed_position

### Community 102 - "settings_menu_scroll.cpp"
Cohesion: 0.32
Nodes (9): cursor_position(), drag_to(), font_height(), keep_selection_visible(), measure(), move_y(), render_settings_menu(), scroll_settings_menu() (+1 more)

### Community 103 - "MinimapRouteLayer"
Cohesion: 0.17
Nodes (11): MinimapRouteLayer, coverage, fog_revision, half, offset, pixels, projection, retry (+3 more)

### Community 104 - "plugin.cpp"
Cohesion: 0.11
Nodes (17): end_minimap_load(), minimap_is_loading(), oCGame, set_flat_minimap(), captures_map(), configure_hooks(), DllMain(), first_call() (+9 more)

### Community 105 - "upload_world_map_argb"
Cohesion: 0.21
Nodes (15): attach_panel(), pack_argb4444(), prepare_navigation_textures(), rebuild_panel(), upload_arrow(), upload_bezel(), upload_dimming(), upload_preview() (+7 more)

### Community 106 - "Language"
Cohesion: 0.33
Nodes (5): Language, code, iso, name, page

### Community 107 - "TileDiskCache"
Cohesion: 0.12
Nodes (10): discard_tile_disk_reads(), TileDiskCache, changed_, mutex_, pending_, ready_, serial_, stopped_ (+2 more)

### Community 108 - "Rgb"
Cohesion: 0.33
Nodes (4): Rgb, b, g, r

### Community 109 - "Pin"
Cohesion: 0.11
Nodes (19): follow(), NpcLink, session, symbol, unique, Pin, description, floor (+11 more)

### Community 110 - "TileValidation"
Cohesion: 0.09
Nodes (20): PolygonBounds, max_x, max_z, min_x, min_z, PolygonStamp, applied, bounds (+12 more)

### Community 112 - "ram_overlay.hpp"
Cohesion: 0.27
Nodes (5): RamTiles, bytes, seen, update_ram_overlay(), count_atlas_pixels()

### Community 113 - "InventoryBehavior"
Cohesion: 0.50
Nodes (4): InventoryBehavior, hide, keep_position, move_left

### Community 115 - "NpcSearchHit"
Cohesion: 0.50
Nodes (4): NpcSearchHit, id, meters, rank

### Community 116 - "time_point"
Cohesion: 0.30
Nodes (4): overlaps(), prepare_world_interior(), step_tile(), update_interior_tiles()

### Community 117 - "TileValidation"
Cohesion: 0.14
Nodes (8): Entry, position, texture, WorldTextureCache, budget, bytes, order, textures

### Community 118 - "NpcPortraitTexture"
Cohesion: 0.39
Nodes (6): map_npc_portrait_texture(), NpcPortraitTexture, texture, uv, saved_portrait_texture(), uploaded_portrait()

### Community 119 - "texture.cpp"
Cohesion: 0.35
Nodes (7): Byte, expand(), little16(), mix(), rgb565(), unpack(), unpack_block()

### Community 120 - "main"
Cohesion: 0.11
Nodes (34): needs_union_hud_decorations(), needs_union_hud_detail(), hud_distance_to_tile(), hud_fade_weight(), hud_filter_radius(), hud_mix_overlay(), hud_mix_rgb(), hud_tile_at() (+26 more)

### Community 122 - "TileLayers"
Cohesion: 0.06
Nodes (26): TerrainPixels, TileLayers, decoration_weight, decorations, detail_weight, detailed_decorations, detailed_floor, detailed_previous_floor (+18 more)

### Community 123 - "WorldMapTileId"
Cohesion: 0.13
Nodes (12): AtlasSchedule, leaves_, ready_, remaining_, AtlasWork, cost_, finished_, total_ (+4 more)

### Community 125 - "ColorSample"
Cohesion: 0.12
Nodes (12): ColorSample, b, g, r, weight, ScrollbarColors, edge, thumb (+4 more)

### Community 126 - "World"
Cohesion: 0.15
Nodes (13): read(), Registry, snapshot(), World, bounds, center, extra_levels, level (+5 more)

### Community 130 - "route_stroke.hpp"
Cohesion: 0.17
Nodes (10): clip_route_pixel_to_circle(), round_route(), route_coverage_argb(), route_line_position(), RouteCoverage, core, outline, RouteLinePosition (+2 more)

### Community 132 - "Point"
Cohesion: 0.17
Nodes (21): diamond(), draw_arrow(), draw_destination_pin(), draw_pin_icon(), draw_pin_sprite(), draw_terrain_tile(), draw_triangle(), item_at() (+13 more)

### Community 133 - "skin_positions"
Cohesion: 0.09
Nodes (15): Face, color, points, texture, Portrait, bottom, faces, left (+7 more)

### Community 135 - "HudDimensions"
Cohesion: 0.15
Nodes (7): HudDimensions, height, texture_size, width, MinimapView, RamView, world_map_is_open()

### Community 136 - "ram_counter.cpp"
Cohesion: 0.28
Nodes (3): bettermap_live_bytes(), operator delete(), operator new()

### Community 143 - "TestInstallation"
Cohesion: 0.18
Nodes (7): stop_tile_disk_cache(), stop_atlas_disk(), TestInstallation, root, source, staged, steamapps

### Community 147 - "bsp_capture.cpp"
Cohesion: 0.22
Nodes (12): begin_minimap_load(), capture_minimap_frame(), capture_union_bmp_once(), Clock, copy_vector(), InteriorTileCache, invalidate(), reset_minimap_capture() (+4 more)

### Community 149 - "world_map_items.cpp"
Cohesion: 0.08
Nodes (30): instructions(), item_name(), literal_string(), symbol_at(), classify(), dig_site(), dig_site_is_buried(), distance_to() (+22 more)

### Community 158 - "TileHeader"
Cohesion: 0.25
Nodes (7): TileHeader, checksum, format_id, geometry, world, x, z

### Community 163 - "Binding"
Cohesion: 0.33
Nodes (6): Binding, default_index, label_item, legacy_option, scan_code_option, value_item

### Community 167 - "FogView"
Cohesion: 0.33
Nodes (5): FogView, fade_time, first, last, revision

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

### Community 178 - "tile_disk_cache.hpp"
Cohesion: 0.15
Nodes (10): CachedHudTile, geometry, tile, HudTile, key, pixels, read_tile(), Write (+2 more)

### Community 179 - "Pixels"
Cohesion: 0.20
Nodes (11): exact_portrait(), map_npc_portrait_key(), Pixels, argb, end_column, first_column, key, portrait_pixels() (+3 more)

### Community 182 - ".Blit"
Cohesion: 0.18
Nodes (32): bottom_map_button_row(), controls_layout(), draw_checkbox(), draw_controls(), draw_interior_button(), draw_item_search(), draw_item_tooltip(), draw_map_panel() (+24 more)

### Community 183 - "Triangle"
Cohesion: 0.29
Nodes (7): Triangle, a, b, c, cursor, first, last

### Community 184 - "item_search.hpp"
Cohesion: 0.25
Nodes (5): oCWorld, zCRenderer, zCTexture, item_key(), plant_instance()

### Community 186 - "WorldMapRoute"
Cohesion: 0.24
Nodes (7): oCNpc, oCWorld, WorldMapRoute, first_nonwalking_point, npc_target, points, reaches_pin

### Community 188 - "NpcSearch"
Cohesion: 0.18
Nodes (10): NpcSearch, confirm, dirty, first, hits, length, open, selected (+2 more)

### Community 190 - "world_map_npcs.hpp"
Cohesion: 0.08
Nodes (24): MapNpcAttack, damage, name, spell, spell_levels, MapNpcAttitude, angry, friendly (+16 more)

### Community 191 - "Sample"
Cohesion: 0.40
Nodes (5): Sample, key, position, queued, y

### Community 194 - "tile_disk_cache.cpp"
Cohesion: 0.32
Nodes (8): Clock, slot_path(), staged_volume(), volume_header(), volume_name(), VolumeHeader, WorkshopSources, write_tile()

### Community 199 - "Candidate"
Cohesion: 0.50
Nodes (4): Candidate, cached, geometry, region

### Community 200 - "hud_layout.hpp"
Cohesion: 0.17
Nodes (10): hud_layout(), hud_pin_placement(), hud_rgb555(), HudLayout, center, half, HudPinPlacement, edge_weight (+2 more)

### Community 222 - "DiskTileBatch"
Cohesion: 0.32
Nodes (4): DiskTileBatch, read_ms, tiles, take_disk_tiles()

### Community 232 - "Stage"
Cohesion: 0.25
Nodes (8): Stage, AttachOnly, Capture, EndFrame, EndFrameWithoutRender, Hud, Loads, Render

### Community 233 - "Read"
Cohesion: 0.25
Nodes (7): Read, keys, serial, side, world, request_disk_tiles(), save_disk_tile()

### Community 236 - "LegacyKey"
Cohesion: 0.67
Nodes (3): LegacyKey, code, name

## Knowledge Gaps
- **833 isolated node(s):** `pixels`, `texture`, `last_seen`, `retry_upload`, `fade_start` (+828 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1154 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **106 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `Vec3` to `GroundItem`, `EnclosedFloorSurvey`, `skin_positions`, `world_map_route.cpp`, `InteriorPlan`, `world_map.cpp`, `hud_layout.cpp`, `bsp_capture.cpp`, `world_map_items.cpp`, `redraw_terrain`, `world_map_autorun.cpp`, `MapNpc`, `preview.cpp`, `interior_map.cpp`, `world_map_npcs.cpp`, `Triangle`, `WorldMapRoute`, `OceanCrop`, `Sample`, `engine/exploration.cpp`, `TerrainRequest`, `update_union_hud_probe`, `hud.cpp`, `interior_plan.hpp`, `Capture`, `Region`, `WorldMapInterior`, `NpcDestination`, `upload_world_map_argb`, `time_point`, `main`?**
  _High betweenness centrality (0.113) - this node is a cross-community bridge._
- **Are the 93 inferred relationships involving `main()` (e.g. with `sun_blocker_name()` and `cropped_level()`) actually correct?**
  _`main()` has 93 INFERRED edges - model-reasoned connections that need verification._
- **What connects `pixels`, `texture`, `last_seen` to the rest of the system?**
  _833 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `TileModels` be split into smaller, more focused modules?**
  _Cohesion score 0.08831908831908832 - nodes in this community are weakly interconnected._
- **Why does `span` connect `Vec3` to `TileModels`, `route_stroke.hpp`, `skin_positions`, `bsp_capture.cpp`, `world_map_items.cpp`, `preview.cpp`, `engine/world_map.hpp`, `npc_services.hpp`, `OceanCrop`, `world_map_npcs.hpp`, `engine/exploration.cpp`, `tile_disk_cache.cpp`, `.add`, `draw_npc_tooltip`, `texture_for`, `interior_plan.hpp`, `Capture`, `world_map_disk.cpp`, `upload_world_map_argb`, `TileDiskCache`, `Pin`, `TileValidation`, `texture.cpp`, `main`, `WorldMapTileId`, `World`?**
  _High betweenness centrality (0.062) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `log_line()` (e.g. with `begin_union_hud_load()` and `capture_minimap_frame()`) actually correct?**
  _`log_line()` has 59 INFERRED edges - model-reasoned connections that need verification._
- **Should `GroundItem` be split into smaller, more focused modules?**
  _Cohesion score 0.13333333333333333 - nodes in this community are weakly interconnected._