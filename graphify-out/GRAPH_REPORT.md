# Graph Report - Gothic Minimap - union plugin  (2026-12-20)

## Corpus Check
- 96 files · ~151,749 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 10 file(s) not represented in the graph (top: .bat 4, (none) 1, .vm 1)

## Summary
- 2591 nodes · 5883 edges · 243 communities (133 shown, 110 thin omitted)
- Extraction: 90% EXTRACTED · 10% INFERRED · 0% AMBIGUOUS · INFERRED: 594 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `835e90bb`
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
- world_map_npcs.hpp
- ULONGLONG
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
- WorldMapInteriorTileRequest
- uint64_t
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
- WorldInteriorSurvey
- .add
- MapNpc
- texture_for
- HudTiming
- span
- update_union_hud_probe
- interior_map.cpp
- ItemSearch
- hud.cpp
- map_script.hpp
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
- map/exploration.hpp
- NpcDestination
- settings_menu_scroll.cpp
- MinimapRouteLayer
- plugin.cpp
- upload_world_map_argb
- .draw_mesh
- TileDiskCache
- world_map_interior.cpp
- Pin
- TileValidation
- ram_overlay.hpp
- PolygonBounds
- InteriorTileCapture
- time_point
- TileValidation
- NpcPortraitTexture
- texture.cpp
- main
- TileLayers
- WorldMapTileId
- ColorSample
- World
- map_preview_tests.cpp
- route_stroke.hpp
- HudDial
- Point
- skin_positions
- generate-pin-art.py
- HudDimensions
- ram_counter.cpp
- skin_positions
- main
- ItemFields
- bsp_capture.cpp
- world_map_items.cpp
- TileHeader
- filesystem
- Binding
- MapNpcAttitude
- TileKey
- WorldMapLod
- ItemSource
- BetterMap on Steam Workshop
- WorldMapCamera
- CachedHudTile
- Pixels
- .Blit
- Triangle
- world_map_items.hpp
- WorldMapRoute
- read_rewards
- NpcSearch
- refresh_links
- MapNpcDamage
- Sample
- windows
- tile_disk_cache.cpp
- .project_sample
- ControlHelpLine
- HudTile
- Candidate
- HudPinPlacement
- ReleasePrototype
- DiskTileBatch
- Stage
- Read
- LegacyKey
- LiveMap

## God Nodes (most connected - your core abstractions)
1. `Vec3` - 116 edges
2. `main()` - 100 edges
3. `Point` - 80 edges
4. `log_line()` - 61 edges
5. `update_world_map()` - 53 edges
6. `MapNpc` - 52 edges
7. `span` - 50 edges
8. `MapRect` - 49 edges
9. `TileKey` - 48 edges
10. `Rgb` - 47 edges

## Surprising Connections (you probably didn't know these)
- `main()` --calls--> `interior_overlay_argb()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/world_map_interior.hpp
- `main()` --calls--> `plant_instance()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/item_search.hpp
- `main()` --calls--> `sun_blocker_name()`  [INFERRED]
  tests/map_preview_tests.cpp → src/engine/map_material.hpp
- `main()` --calls--> `write_interior_overview_patch()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/world_map_interior.cpp
- `main()` --calls--> `hud_distance_to_tile()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/hud_tile.hpp

## Import Cycles
- None detected.

## Communities (243 total, 110 thin omitted)

### Community 0 - "TileModels"
Cohesion: 0.12
Nodes (17): TileModels, excluded, face, front_facing_canopy, leaf_index, node_index, node_visual_id, prop_base (+9 more)

### Community 1 - "GroundItem"
Cohesion: 0.13
Nodes (12): GroundItem, amount, empty_site, instance, key, kind, locked, meters (+4 more)

### Community 2 - "InteriorTile"
Cohesion: 0.08
Nodes (25): append_npc_combat(), center_of(), hovered_npc_group(), level, InteriorOverviewPage, dirty, has_floor, next_upload (+17 more)

### Community 3 - "EnclosedFloorSurvey"
Cohesion: 0.08
Nodes (15): EnclosedFloorSurvey::take_plan(), EnclosedFloorSurvey, columns_, floor_count_, next_, next_column_, origin_, pending_ (+7 more)

### Community 4 - "WorldMapPyramid"
Cohesion: 0.16
Nodes (10): world_map_pyramid(), hud_tile_bounds(), HudTileBounds, first, last, WorldMapPyramid, base_levels, bounds (+2 more)

### Community 5 - "world_map_route.cpp"
Cohesion: 0.21
Nodes (17): can_walk_connector(), closest_waypoints(), copy_position(), find_route(), find_world_map_floor_route(), find_world_map_item_route(), find_world_map_npc_route(), find_world_map_route() (+9 more)

### Community 6 - "common.ps1"
Cohesion: 0.14
Nodes (11): Get-GameCandidates(), Get-RegistryValue(), Get-SteamLibraries(), Invoke-Tool(), Publish-StagedFile(), Resolve-GameRoot(), Test-UnionGame(), Assert-NoOtherMapPlugin() (+3 more)

### Community 7 - ".Blit"
Cohesion: 0.17
Nodes (14): draw_compass_labels(), draw_hud_quad(), draw_minimap_pins(), draw_navigation_pin(), draw_player_arrow(), draw_square_fallback(), hud_depth(), hud_vertex() (+6 more)

### Community 8 - "InteriorPlan"
Cohesion: 0.08
Nodes (16): InteriorPlan, center_, default_reach, floors_, grid_center_, half_, InteriorPlan::InteriorPlan(), max_step (+8 more)

### Community 9 - "log_line"
Cohesion: 0.09
Nodes (27): log_line(), begin_union_hud_load(), end_union_hud_load(), begin_exploration_save_load(), configure_hooks(), install_exploration_hooks(), remove_exploration_hooks(), reset_exploration() (+19 more)

### Community 10 - "world_map_npcs.hpp"
Cohesion: 0.15
Nodes (9): oCNpc, oCWorld, zCTexture, oCWorld, WorldMapTileRequest, keys, level, nearest (+1 more)

### Community 11 - "ULONGLONG"
Cohesion: 0.13
Nodes (21): AtlasKey, AtlasTile, fade_start, last_seen, pixels, retry_upload, texture, baseline_level() (+13 more)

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
Cohesion: 0.11
Nodes (26): attach_panel(), clear_zoom_notice(), Clock, CompassLabels, all, none, north_only, hud_x() (+18 more)

### Community 16 - "Pinned Gothic API"
Cohesion: 0.50
Nodes (3): Pinned Gothic API, GothicMinimap build target, map_preview static library

### Community 17 - "Union paired flat and textured BMP probe"
Cohesion: 0.67
Nodes (3): Union paired BMP runtime verification, Union flat BMP probe, Union paired flat and textured BMP probe

### Community 39 - "redraw_terrain"
Cohesion: 0.16
Nodes (18): exploration_enabled(), hud_dimensions(), hud_terrain_radius(), HudFormat, dithered, full_color, layered, square (+10 more)

### Community 40 - "world_map_autorun.cpp"
Cohesion: 0.06
Nodes (36): AutorunInput, can_run(), configure_hooks(), continue_running(), feet_position(), gameplay_available(), hold_world_map_enter(), InputState (+28 more)

### Community 41 - "MapNpc"
Cohesion: 0.07
Nodes (24): MapNpc, approximate, attacks, attitude, base_damage, can_talk, dexterity, guild (+16 more)

### Community 42 - "world_map_disk.cpp"
Cohesion: 0.24
Nodes (14): stop_tile_disk_cache(), discard_atlas_disk_work(), discard_visited_atlas(), open_atlas_archive(), open_visited_atlas(), publish_atlas_archive(), read_atlas_detail(), read_atlas_tiles() (+6 more)

### Community 43 - "Vec3"
Cohesion: 0.24
Nodes (16): Vec3, x, y, z, advance_world_map_route(), world_map_remaining_distance(), world_map_route_distance(), world_map_route_head() (+8 more)

### Community 44 - "Archive"
Cohesion: 0.14
Nodes (11): HudTilePixels, map_tile_checksum(), Archive, assets_, current_details_, header_, input_, output_ (+3 more)

### Community 45 - "zoom_keys.cpp"
Cohesion: 0.18
Nodes (20): read_exploration_radius(), reset_settings_menu_scroll(), zCMenu, adjust_exploration_radius(), adjust_language(), check_activation_key_released(), configure_hook(), consume_menu_key() (+12 more)

### Community 46 - "Preview"
Cohesion: 0.08
Nodes (18): PendingPage, image, region, Preview::bmp(), Preview::overlay_pixels(), Preview, detail_size, floor_ (+10 more)

### Community 47 - "MapNpcId"
Cohesion: 0.26
Nodes (12): MapNpcId, instance, token, find_portrait_npc(), inspect_appearance(), log_portrait_status(), model_asset(), npc_model() (+4 more)

### Community 48 - "AtlasDisk"
Cohesion: 0.09
Nodes (18): AtlasDisk, changed_, generation_, mutex_, pending_, result_, stopped_, thread_ (+10 more)

### Community 49 - "preview.cpp"
Cohesion: 0.22
Nodes (7): palette(), edge(), finite(), MapVertex, position, uv, slope_shade()

### Community 50 - "map/exploration.cpp"
Cohesion: 0.14
Nodes (16): read(), write(), cell_at(), exploration_bit(), exploration_radius_meters(), ExplorationProgress, ExplorationTiles, explored_bands() (+8 more)

### Community 51 - "InteriorTileCapture"
Cohesion: 0.22
Nodes (7): interior_stamp(), InteriorTileEntry, pixels, stamp, InteriorTileStamp, cells, hash

### Community 52 - "interior_map.cpp"
Cohesion: 0.14
Nodes (17): begin_plan(), collect_interior_waypoints(), confirm_floor_change(), confirm_mode(), different_floor(), focus_world_interior(), has_roof(), InteriorTrace (+9 more)

### Community 53 - "TerrainTile"
Cohesion: 0.20
Nodes (10): TerrainTile, arrived, decorations, decorations_arrived, decorations_ready, detail_arrived, detail_ready, detailed_decorations (+2 more)

### Community 54 - "world_map_npcs.cpp"
Cohesion: 0.07
Nodes (42): Attitude, attitude_to_hero(), CombatScriptInfo, has_immunity_marker, piercing_protection, stock_wind_fist, copy_position(), engine_activation_position() (+34 more)

### Community 55 - "WorldMapInteriorTileRequest"
Cohesion: 0.11
Nodes (17): WorldInteriorCapture, bsp_done, capture, models, request, WorldMapInteriorTileRequest, detail_level, key (+9 more)

### Community 56 - "uint64_t"
Cohesion: 0.20
Nodes (8): exploration_fades(), draw_exploration_fog(), fill_map_background(), pin_world_identity(), prepare_world_map(), world_file_basename(), world_map_identity(), world_map_identity_for()

### Community 57 - "map_installation_fingerprint"
Cohesion: 0.33
Nodes (3): slot_path(), TileFingerprint, value

### Community 58 - "TextureFormat"
Cohesion: 0.12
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
Nodes (25): cropped_level(), Edges, east, north, south, west, OceanCrop, budget (+17 more)

### Community 63 - "MapRect"
Cohesion: 0.04
Nodes (51): ControlsLayout, button, column_gap, input_width, line_height, padding, panel, section_gap (+43 more)

### Community 64 - "engine/exploration.cpp"
Cohesion: 0.15
Nodes (19): browse_exploration(), CopyToCurrent, current_tiles(), exploration_bands(), exploration_fog_tile(), exploration_revision(), exploration_tiles(), on_copy_to_current() (+11 more)

### Community 65 - "Layout"
Cohesion: 0.10
Nodes (15): draw_scrollbar(), Layout, back, back_y, bar_left, bar_width, bottom, count (+7 more)

### Community 66 - "TerrainRequest"
Cohesion: 0.06
Nodes (35): compose_terrain(), compose_terrain_frame(), elapsed_ms(), terrain_mask(), TerrainFrame, capacity, compose_ms, composed (+27 more)

### Community 67 - "WorldInteriorSurvey"
Cohesion: 0.09
Nodes (17): advance_enclosed_geometry(), world_map_interior_epoch(), WorldInteriorSurvey, enclosed, enclosed_geometry_done, epoch, feet, floor_change (+9 more)

### Community 68 - ".add"
Cohesion: 0.22
Nodes (9): fingerprint_polygon(), is_baked_canopy_backface(), map_polygon(), PolygonSurface, bounds, have_uv, points, read_polygon_surface() (+1 more)

### Community 69 - "MapNpc"
Cohesion: 0.09
Nodes (57): exploration_visible(), world_map_interior_plan(), add_pin_at(), AtlasView, reset_world_map_autorun(), set_world_map_autorun_input_enabled(), can_open_map(), can_route_to_pin() (+49 more)

### Community 70 - "texture_for"
Cohesion: 0.19
Nodes (9): texture_for(), sample_scrollbar_colors(), invisible_ocean_helper(), classic_face(), compiled_texture_name(), compiled_world_texture_name(), read_compiled_world_texture(), read_world_texture() (+1 more)

### Community 72 - "HudTiming"
Cohesion: 0.17
Nodes (10): HudTiming, capture, compose, latency, since, texture, Timing, count (+2 more)

### Community 73 - "span"
Cohesion: 0.18
Nodes (10): span, set_world_map_interior_overview(), Texel, alpha, color, inspect(), Instruction, op (+2 more)

### Community 74 - "update_union_hud_probe"
Cohesion: 0.09
Nodes (27): update_union_hud_probe(), set_exploration_animations(), set_exploration_enabled(), set_exploration_radius(), reset_interior_map(), renderer_surface_lost(), DecorationTilePixels, has_union_hud_tile() (+19 more)

### Community 75 - "interior_map.cpp"
Cohesion: 0.14
Nodes (8): Clock, InteriorPlan, oCNpc, oCWorld, WorldMapInterior, Run, argb, count

### Community 76 - "ItemSearch"
Cohesion: 0.09
Nodes (20): ItemGroup, center, count, index, ItemSearch, categories, counts, dirty (+12 more)

### Community 78 - "hud.cpp"
Cohesion: 0.16
Nodes (17): can_draw(), clear_minimap_page(), copy_vector(), draw_map(), draw_minimap_hud(), draw_square(), release(), release_minimap_hud() (+9 more)

### Community 81 - "map_script.hpp"
Cohesion: 0.36
Nodes (7): instructions(), item_name(), literal_string(), symbol_at(), classify(), literal(), read_reward()

### Community 82 - "interior_plan.hpp"
Cohesion: 0.13
Nodes (4): zCTexture, InteriorPlan, normalize_cached_background(), interior_overlay_argb()

### Community 83 - "read_pointer"
Cohesion: 0.14
Nodes (20): destination_custom_pin(), DestinationClick, pin, pixel, tick, draw_interior_atlas(), for_display_route_segment(), interior_overlay_available() (+12 more)

### Community 84 - "HudRowFilter"
Cohesion: 0.21
Nodes (9): hud_filter_axis(), hud_filter_pixel(), HudRowFilter, rows, source_rows, TileTap, local, tile (+1 more)

### Community 85 - "FloorTile"
Cohesion: 0.15
Nodes (14): floor_at_time(), FloorTile, current, detail, detail_arrived, detail_ready, previous, previous_detail (+6 more)

### Community 86 - "Texture"
Cohesion: 0.20
Nodes (7): Texture::fully_transparent(), Texture, height_, max_mip_side, max_side, pixels_, width_

### Community 88 - "Capture"
Cohesion: 0.13
Nodes (14): Capture, decoded, detailed, faces, flat, forward, frames, leaf_index (+6 more)

### Community 89 - "language.cpp"
Cohesion: 0.13
Nodes (14): catalog(), cycle(), display_name(), encode(), field(), identify(), initialize(), Language (+6 more)

### Community 91 - "world_map_portrait.cpp"
Cohesion: 0.18
Nodes (13): DetachedModel, exact_portrait(), has_compiled_visual(), load_detached_npc_model(), map_npc_portrait_key(), portrait_pixels(), release_map_npc_portrait_texture(), ReleaseVisual (+5 more)

### Community 93 - "Region"
Cohesion: 0.10
Nodes (16): AtlasCapture, capture, models, terrain_done, DecorationCapture, capture, complete, key (+8 more)

### Community 94 - "world_map_disk.cpp"
Cohesion: 0.12
Nodes (19): system_path(), cache_portrait(), DetailHeader, assets, checksum, level, revision, version (+11 more)

### Community 95 - "Command"
Cohesion: 0.10
Nodes (20): AtlasDiskOperation, discard, open, publish, read, read_detail, write, write_detail (+12 more)

### Community 96 - "Row"
Cohesion: 0.10
Nodes (15): ItemPlacement, dont_render, hidden, item, y, Row, control, heading (+7 more)

### Community 97 - "WorldMapInterior"
Cohesion: 0.12
Nodes (8): Column, first, floors, WorldMapInterior, columns_, direction_, next_, pending_

### Community 99 - "map/exploration.hpp"
Cohesion: 0.14
Nodes (11): ExplorationFade, bands, start, tiles, ExplorationBand, bottom, spans, top (+3 more)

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
Cohesion: 0.10
Nodes (20): end_minimap_load(), minimap_is_loading(), reset_minimap_capture(), set_flat_minimap(), oCGame, zCRnd_D3D, captures_map(), configure_hooks() (+12 more)

### Community 105 - "upload_world_map_argb"
Cohesion: 0.12
Nodes (26): pack_argb4444(), prepare_navigation_textures(), upload_world_map_argb(), clear_interior_tiles(), clear_world_map_tiles(), InteriorOverview, pages, revisions (+18 more)

### Community 106 - ".draw_mesh"
Cohesion: 0.16
Nodes (4): copy_vector(), draw_model_surface(), sun_blocker(), sun_blocker_name()

### Community 107 - "TileDiskCache"
Cohesion: 0.15
Nodes (10): discard_tile_disk_reads(), TileDiskCache, changed_, mutex_, pending_, ready_, serial_, stopped_ (+2 more)

### Community 109 - "Pin"
Cohesion: 0.15
Nodes (13): NpcLink, session, symbol, unique, Pin, description, floor, hidden (+5 more)

### Community 110 - "TileValidation"
Cohesion: 0.18
Nodes (10): TileValidation, active, candidates, leaf_index, poly_index, polygons, read_ms, started (+2 more)

### Community 112 - "ram_overlay.hpp"
Cohesion: 0.31
Nodes (5): RamTiles, bytes, seen, update_ram_overlay(), count_atlas_pixels()

### Community 113 - "PolygonBounds"
Cohesion: 0.20
Nodes (10): PolygonBounds, max_x, max_z, min_x, min_z, PolygonStamp, applied, bounds (+2 more)

### Community 115 - "InteriorTileCapture"
Cohesion: 0.13
Nodes (12): InteriorTileCapture, bsp_done, capture, keys, models, snapshot, stamp, InteriorMapSnapshot (+4 more)

### Community 116 - "time_point"
Cohesion: 0.27
Nodes (5): InteriorTileCache, overlaps(), prepare_world_interior(), step_tile(), update_interior_tiles()

### Community 117 - "TileValidation"
Cohesion: 0.14
Nodes (8): Entry, position, texture, WorldTextureCache, budget, bytes, order, textures

### Community 118 - "NpcPortraitTexture"
Cohesion: 0.38
Nodes (5): map_npc_portrait_texture(), NpcPortraitTexture, texture, uv, uploaded_portrait()

### Community 119 - "texture.cpp"
Cohesion: 0.35
Nodes (7): Byte, expand(), little16(), mix(), rgb565(), unpack(), unpack_block()

### Community 120 - "main"
Cohesion: 0.10
Nodes (27): heading_on_map(), hud_layout(), map_window(), hud_fade_weight(), hud_filter_radius(), hud_mix_overlay(), hud_mix_rgb(), hud_world_radius() (+19 more)

### Community 122 - "TileLayers"
Cohesion: 0.06
Nodes (26): TerrainPixels, TileLayers, decoration_weight, decorations, detail_weight, detailed_decorations, detailed_floor, detailed_previous_floor (+18 more)

### Community 123 - "WorldMapTileId"
Cohesion: 0.13
Nodes (12): AtlasSchedule, leaves_, ready_, remaining_, AtlasWork, cost_, finished_, total_ (+4 more)

### Community 125 - "ColorSample"
Cohesion: 0.17
Nodes (9): ColorSample, b, g, r, weight, ScrollbarColors, edge, thumb (+1 more)

### Community 126 - "World"
Cohesion: 0.15
Nodes (13): read(), Registry, snapshot(), World, bounds, center, extra_levels, level (+5 more)

### Community 127 - "map_preview_tests.cpp"
Cohesion: 0.15
Nodes (3): is_world_save(), read_world_geometry(), npc_search_key()

### Community 130 - "route_stroke.hpp"
Cohesion: 0.19
Nodes (9): clip_route_pixel_to_circle(), route_coverage_argb(), route_line_position(), RouteCoverage, core, outline, RouteLinePosition, head (+1 more)

### Community 131 - "HudDial"
Cohesion: 0.31
Nodes (6): arrow_screen_size(), hud_bezel_argb4444(), hud_rgb555(), hud_terrain_argb1555(), HudDial, scale

### Community 132 - "Point"
Cohesion: 0.14
Nodes (26): cursor_position(), diamond(), draw_arrow(), draw_destination_pin(), draw_pin_icon(), draw_pin_sprite(), draw_route(), draw_terrain_tile() (+18 more)

### Community 133 - "skin_positions"
Cohesion: 0.15
Nodes (11): Face, color, points, texture, Portrait, bottom, faces, left (+3 more)

### Community 135 - "HudDimensions"
Cohesion: 0.15
Nodes (7): HudDimensions, height, texture_size, width, MinimapView, RamView, world_map_is_open()

### Community 136 - "ram_counter.cpp"
Cohesion: 0.28
Nodes (3): bettermap_live_bytes(), operator delete(), operator new()

### Community 140 - "skin_positions"
Cohesion: 0.18
Nodes (5): portrait_texture(), skin_positions(), skin_texture_state(), standing_animation(), standing_bones()

### Community 143 - "main"
Cohesion: 0.13
Nodes (10): await_atlas(), check(), restore(), system_path(), TestInstallation, root, source, staged (+2 more)

### Community 144 - "ItemFields"
Cohesion: 0.29
Nodes (6): ItemFields, base, category, description, flags, name

### Community 147 - "bsp_capture.cpp"
Cohesion: 0.12
Nodes (11): begin_minimap_load(), capture_minimap_frame(), capture_union_bmp_once(), Clock, invalidate(), oCGame, update(), write_preview() (+3 more)

### Community 149 - "world_map_items.cpp"
Cohesion: 0.26
Nodes (9): dig_site(), dig_site_is_buried(), distance_to(), map_item_exists(), near_waypoint(), on_ground(), scan_map_items(), treasure_box() (+1 more)

### Community 158 - "TileHeader"
Cohesion: 0.25
Nodes (7): TileHeader, checksum, format_id, geometry, world, x, z

### Community 163 - "Binding"
Cohesion: 0.33
Nodes (6): Binding, default_index, label_item, legacy_option, scan_code_option, value_item

### Community 166 - "MapNpcAttitude"
Cohesion: 0.40
Nodes (5): MapNpcAttitude, angry, friendly, hostile, neutral

### Community 167 - "TileKey"
Cohesion: 0.15
Nodes (12): needs_union_hud_decorations(), needs_union_hud_detail(), FogView, fade_time, first, last, revision, hud_distance_to_tile() (+4 more)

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

### Community 178 - "CachedHudTile"
Cohesion: 0.31
Nodes (8): CachedHudTile, geometry, tile, read_tile(), save_disk_tile(), Write, write_tile(), world

### Community 179 - "Pixels"
Cohesion: 0.15
Nodes (9): CreaturePortrait, ambiguous, model_asset, pixels, Pixels, argb, end_column, first_column (+1 more)

### Community 182 - ".Blit"
Cohesion: 0.18
Nodes (34): bottom_map_button_row(), controls_layout(), draw_checkbox(), draw_controls(), draw_interior_button(), draw_item_search(), draw_item_tooltip(), draw_map_panel() (+26 more)

### Community 183 - "Triangle"
Cohesion: 0.29
Nodes (7): Triangle, a, b, c, cursor, first, last

### Community 184 - "world_map_items.hpp"
Cohesion: 0.60
Nodes (3): oCWorld, zCRenderer, zCTexture

### Community 186 - "WorldMapRoute"
Cohesion: 0.24
Nodes (7): oCNpc, oCWorld, WorldMapRoute, first_nonwalking_point, npc_target, points, reaches_pin

### Community 187 - "read_rewards"
Cohesion: 0.50
Nodes (4): read_rewards(), RewardSite, instances, position

### Community 188 - "NpcSearch"
Cohesion: 0.14
Nodes (14): NpcSearch, confirm, dirty, first, hits, length, open, selected (+6 more)

### Community 189 - "refresh_links"
Cohesion: 0.50
Nodes (3): follow(), refresh_links(), unique_instance()

### Community 190 - "MapNpcDamage"
Cohesion: 0.20
Nodes (9): MapNpcAttack, damage, name, spell, spell_levels, MapNpcDamage, by_type, total (+1 more)

### Community 191 - "Sample"
Cohesion: 0.40
Nodes (5): Sample, key, position, queued, y

### Community 194 - "tile_disk_cache.cpp"
Cohesion: 0.32
Nodes (7): Clock, map_installation_fingerprint(), staged_volume(), volume_header(), volume_name(), VolumeHeader, WorkshopSources

### Community 196 - "ControlHelpLine"
Cohesion: 0.67
Nodes (3): ControlHelpLine, action, input

### Community 197 - "HudTile"
Cohesion: 0.67
Nodes (3): HudTile, key, pixels

### Community 199 - "Candidate"
Cohesion: 0.50
Nodes (4): Candidate, cached, geometry, region

### Community 200 - "HudPinPlacement"
Cohesion: 0.40
Nodes (5): hud_pin_placement(), HudPinPlacement, edge_weight, outward, tip

### Community 222 - "DiskTileBatch"
Cohesion: 0.32
Nodes (4): DiskTileBatch, read_ms, tiles, take_disk_tiles()

### Community 232 - "Stage"
Cohesion: 0.25
Nodes (8): Stage, AttachOnly, Capture, EndFrame, EndFrameWithoutRender, Hud, Loads, Render

### Community 233 - "Read"
Cohesion: 0.29
Nodes (6): Read, keys, serial, side, world, request_disk_tiles()

### Community 236 - "LegacyKey"
Cohesion: 0.67
Nodes (3): LegacyKey, code, name

### Community 239 - "LiveMap"
Cohesion: 0.29
Nodes (7): LiveMap, camera, enclosed, id, interior, pyramid, title

## Knowledge Gaps
- **834 isolated node(s):** `pixels`, `texture`, `last_seen`, `retry_upload`, `fade_start` (+829 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1154 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **110 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `Vec3` to `GroundItem`, `EnclosedFloorSurvey`, `WorldMapPyramid`, `world_map_route.cpp`, `InteriorPlan`, `ULONGLONG`, `skin_positions`, `union_hud_probe.cpp`, `world_map_items.cpp`, `redraw_terrain`, `world_map_autorun.cpp`, `MapNpc`, `TileKey`, `preview.cpp`, `interior_map.cpp`, `world_map_npcs.cpp`, `Triangle`, `WorldMapRoute`, `read_rewards`, `OceanCrop`, `Sample`, `engine/exploration.cpp`, `TerrainRequest`, `WorldInteriorSurvey`, `MapNpc`, `update_union_hud_probe`, `hud.cpp`, `interior_plan.hpp`, `read_pointer`, `Capture`, `WorldMapInterior`, `NpcDestination`, `.draw_mesh`, `world_map_interior.cpp`, `time_point`, `main`?**
  _High betweenness centrality (0.118) - this node is a cross-community bridge._
- **Are the 93 inferred relationships involving `main()` (e.g. with `sun_blocker_name()` and `cropped_level()`) actually correct?**
  _`main()` has 93 INFERRED edges - model-reasoned connections that need verification._
- **What connects `pixels`, `texture`, `last_seen` to the rest of the system?**
  _834 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `TileModels` be split into smaller, more focused modules?**
  _Cohesion score 0.11764705882352941 - nodes in this community are weakly interconnected._
- **Why does `main()` connect `main` to `route_stroke.hpp`, `HudDial`, `WorldMapPyramid`, `.Blit`, `InteriorPlan`, `hud_layout.cpp`, `bsp_capture.cpp`, `TileKey`, `WorldMapLod`, `Vec3`, `WorldMapCamera`, `map/exploration.cpp`, `ItemKind`, `OceanCrop`, `MapRect`, `HudPinPlacement`, `span`, `ItemSearch`, `interior_plan.hpp`, `HudRowFilter`, `.draw_mesh`, `texture.cpp`, `WorldMapTileId`, `map_preview_tests.cpp`?**
  _High betweenness centrality (0.057) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `log_line()` (e.g. with `begin_union_hud_load()` and `capture_minimap_frame()`) actually correct?**
  _`log_line()` has 59 INFERRED edges - model-reasoned connections that need verification._
- **Should `GroundItem` be split into smaller, more focused modules?**
  _Cohesion score 0.13333333333333333 - nodes in this community are weakly interconnected._