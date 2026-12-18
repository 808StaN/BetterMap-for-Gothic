# Graph Report - Gothic Minimap - union plugin  (2026-12-18)

## Corpus Check
- 94 files · ~144,909 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 10 file(s) not represented in the graph (top: .bat 4, (none) 1, .vm 1)

## Summary
- 2488 nodes · 5702 edges · 229 communities (129 shown, 100 thin omitted)
- Extraction: 89% EXTRACTED · 11% INFERRED · 0% AMBIGUOUS · INFERRED: 606 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `595a07ef`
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
- WorldTextureCache
- WorldMapNavigation
- Gothic Minimap
- hud_layout.cpp
- World-aligned tiled HUD runtime evidence
- uint64_t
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
- interior_map.hpp
- update_union_hud_probe
- language.cpp
- Capture
- uint64_t
- TileDiskCache
- TextureFormat
- union_hud_probe.cpp
- DecorationCapture
- NpcSearch
- OceanCrop
- MapRect
- engine/exploration.cpp
- Layout
- TerrainRequest
- WorldInteriorSurvey
- PolygonSurface
- windows
- .add_mesh
- world_map_npcs.cpp
- HudTiming
- DiskTileBatch
- upload_world_map_argb
- interior_map.cpp
- ItemSearch
- WorldMapPyramid
- HudDimensions
- interior_plan.hpp
- .Blit
- HudRowFilter
- Point
- CreaturePortrait
- world_map_portrait.cpp
- compiled_world_texture_name
- ItemKind
- Region
- world_map_disk.cpp
- Command
- Row
- MinimapRouteLayer
- skin_positions
- WorldMapInteriorTileRequest
- settings_menu_scroll.cpp
- tile_disk_cache.hpp
- Run
- world_map.cpp
- span
- map/exploration.hpp
- ItemFields
- InteriorTileStamp
- ram_overlay.hpp
- WorldMapLod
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
- RouteCoverage
- Binding
- HudRotation
- skin_positions
- generate-pin-art.py
- ram_counter.cpp
- ExplorationFogTile
- map_preview_tests.cpp
- ItemPlacement
- world_map_items.cpp
- TileHeader
- HudDial
- ControlsLayout
- cmath
- Pixels
- ItemSource
- BetterMap on Steam Workshop
- WorldMapCamera
- TestInstallation
- istream
- .Blit
- Triangle
- ExplorationFade
- TileKey
- FogView
- DialSample
- read_rewards
- HudPinPlacement
- treasure_box
- FogTexture
- world_map_items.hpp
- NpcSearchHit
- world_map_route.hpp
- LegacyKey
- bsp_capture.cpp
- optional
- InteriorTile
- tile_disk_cache.cpp
- .HandleEvent
- windows
- draw_npc_tooltip

## God Nodes (most connected - your core abstractions)
1. `main()` - 122 edges
2. `Vec3` - 116 edges
3. `Point` - 80 edges
4. `log_line()` - 61 edges
5. `update_world_map()` - 53 edges
6. `MapRect` - 49 edges
7. `span` - 49 edges
8. `TileKey` - 48 edges
9. `Rgb` - 47 edges
10. `EnclosedFloorSurvey` - 43 edges

## Surprising Connections (you probably didn't know these)
- `main()` --references--> `EnclosedFloorSurvey`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/world_map_interior.hpp
- `main()` --references--> `Preview`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/preview.hpp
- `main()` --calls--> `is_world_save()`  [INFERRED]
  tests/map_preview_tests.cpp → src/engine/world_archive.hpp
- `main()` --calls--> `interior_overview_level()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/world_map_interior.cpp
- `main()` --calls--> `interior_overview_page()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/world_map_interior.cpp

## Import Cycles
- None detected.

## Communities (229 total, 100 thin omitted)

### Community 0 - "TileModels"
Cohesion: 0.10
Nodes (17): TileModels, excluded, face, front_facing_canopy, leaf_index, node_index, node_visual_id, prop_base (+9 more)

### Community 1 - "GroundItem"
Cohesion: 0.13
Nodes (12): GroundItem, amount, empty_site, instance, key, kind, locked, meters (+4 more)

### Community 2 - "plugin.cpp"
Cohesion: 0.05
Nodes (44): begin_minimap_load(), end_minimap_load(), minimap_is_loading(), oCGame, set_flat_minimap(), can_draw(), clear_minimap_page(), copy_vector() (+36 more)

### Community 3 - "EnclosedFloorSurvey"
Cohesion: 0.08
Nodes (15): EnclosedFloorSurvey::take_plan(), EnclosedFloorSurvey, columns_, floor_count_, next_, next_column_, origin_, pending_ (+7 more)

### Community 4 - "MapNpc"
Cohesion: 0.11
Nodes (18): MapNpc, approximate, attitude, id, name, portrait_key, position, previous_position (+10 more)

### Community 5 - "world_map_route.cpp"
Cohesion: 0.23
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
Cohesion: 0.10
Nodes (25): log_line(), begin_union_hud_load(), end_union_hud_load(), begin_exploration_save_load(), configure_hooks(), install_exploration_hooks(), remove_exploration_hooks(), reset_exploration() (+17 more)

### Community 10 - "WorldTextureCache"
Cohesion: 0.15
Nodes (8): Entry, position, texture, WorldTextureCache, budget, bytes, order, textures

### Community 11 - "WorldMapNavigation"
Cohesion: 0.12
Nodes (13): oCWorld, WorldMapNavigation, custom_pin, destination, npc, remaining, route_head, route_revision (+5 more)

### Community 12 - "Gothic Minimap"
Cohesion: 0.13
Nodes (11): Compatibility diagnostics, Geometry proof, Standalone geometry proof, Floor-aware local maps, Technical implementation plan, BSP leaf and polygon collections, Engine research, Win32 build and CTest evidence (+3 more)

### Community 13 - "hud_layout.cpp"
Cohesion: 0.29
Nodes (14): argb(), arrow_at(), arrow_pixel(), arrow_texture_pixel(), bezel_at(), bezel_pixel(), destination_pin_at(), destination_pin_texture_pixel() (+6 more)

### Community 14 - "World-aligned tiled HUD runtime evidence"
Cohesion: 0.40
Nodes (5): ARGB4444 ordered dithering fallback, HUD area filter and antialiasing, World-aligned tiled HUD runtime evidence, Union HUD runtime verification, Union tiled HUD probe

### Community 15 - "uint64_t"
Cohesion: 0.29
Nodes (6): Read, keys, serial, side, world, request_disk_tiles()

### Community 16 - "Pinned Gothic API"
Cohesion: 0.50
Nodes (3): Pinned Gothic API, GothicMinimap build target, map_preview static library

### Community 17 - "Union paired flat and textured BMP probe"
Cohesion: 0.67
Nodes (3): Union paired BMP runtime verification, Union flat BMP probe, Union paired flat and textured BMP probe

### Community 39 - "Texture"
Cohesion: 0.15
Nodes (10): Texture::fully_transparent(), Texel, alpha, color, Texture, height_, max_mip_side, max_side (+2 more)

### Community 40 - "world_map_autorun.cpp"
Cohesion: 0.05
Nodes (41): AutorunInput, can_run(), configure_hooks(), continue_running(), feet_position(), gameplay_available(), hold_world_map_enter(), InputState (+33 more)

### Community 41 - "WorldMapInterior"
Cohesion: 0.09
Nodes (16): Column, first, floors, EnclosedFloorSurvey::project_batch(), EnclosedFloorSurvey::rasterize_batch(), WorldMapInterior::WorldMapInterior(), Sample, key (+8 more)

### Community 42 - "map_installation_fingerprint"
Cohesion: 0.17
Nodes (7): Candidate, cached, geometry, region, TileFingerprint, value, pin_world_identity()

### Community 43 - "Vec3"
Cohesion: 0.18
Nodes (18): set_route(), update_navigation(), Vec3, x, y, z, advance_world_map_route(), world_map_remaining_distance() (+10 more)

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
Cohesion: 0.22
Nodes (7): palette(), edge(), finite(), MapVertex, position, uv, slope_shade()

### Community 50 - "FloorTile"
Cohesion: 0.07
Nodes (29): floor_at_time(), FloorTile, current, detail, detail_arrived, detail_ready, previous, previous_detail (+21 more)

### Community 51 - "InteriorTileCapture"
Cohesion: 0.12
Nodes (12): InteriorTileCapture, bsp_done, capture, keys, models, snapshot, stamp, InteriorMapSnapshot (+4 more)

### Community 52 - "interior_map.hpp"
Cohesion: 0.43
Nodes (4): InteriorPlan, oCNpc, oCWorld, WorldMapInterior

### Community 53 - "update_union_hud_probe"
Cohesion: 0.09
Nodes (36): update_union_hud_probe(), exploration_enabled(), set_exploration_animations(), set_exploration_enabled(), set_exploration_radius(), DecorationTilePixels, has_union_hud_tile(), hud_dimensions() (+28 more)

### Community 54 - "language.cpp"
Cohesion: 0.15
Nodes (14): catalog(), cycle(), display_name(), encode(), field(), identify(), initialize(), Language (+6 more)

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

### Community 59 - "union_hud_probe.cpp"
Cohesion: 0.12
Nodes (18): clear_zoom_notice(), Clock, CompassLabels, all, none, north_only, hud_x(), InventoryBehavior (+10 more)

### Community 60 - "DecorationCapture"
Cohesion: 0.29
Nodes (7): DecorationCapture, capture, complete, key, models, models_done, pixels

### Community 61 - "NpcSearch"
Cohesion: 0.14
Nodes (14): draw_route(), for_display_route_segment(), NpcSearch, confirm, dirty, first, hits, length (+6 more)

### Community 62 - "OceanCrop"
Cohesion: 0.07
Nodes (27): cropped_level(), Edges, east, north, south, west, OceanCrop, budget (+19 more)

### Community 63 - "MapRect"
Cohesion: 0.05
Nodes (41): cursor_over_map_ui(), PinsLayout, button, control_height, description_label, dialog, fields, gap (+33 more)

### Community 64 - "engine/exploration.cpp"
Cohesion: 0.13
Nodes (21): browse_exploration(), CopyToCurrent, current_tiles(), exploration_bands(), exploration_fades(), exploration_fog_tile(), exploration_revision(), exploration_tiles() (+13 more)

### Community 65 - "Layout"
Cohesion: 0.09
Nodes (15): draw_scrollbar(), Layout, back, back_y, bar_left, bar_width, bottom, count (+7 more)

### Community 66 - "TerrainRequest"
Cohesion: 0.06
Nodes (35): compose_terrain(), compose_terrain_frame(), elapsed_ms(), terrain_mask(), TerrainFrame, capacity, compose_ms, composed (+27 more)

### Community 67 - "WorldInteriorSurvey"
Cohesion: 0.10
Nodes (17): world_map_interior_epoch(), WorldInteriorSurvey, enclosed, enclosed_geometry_done, epoch, feet, floor_change, focused_floor (+9 more)

### Community 68 - "PolygonSurface"
Cohesion: 0.23
Nodes (9): fingerprint_polygon(), is_baked_canopy_backface(), map_polygon(), PolygonSurface, bounds, have_uv, points, read_polygon_surface() (+1 more)

### Community 69 - "windows"
Cohesion: 0.12
Nodes (7): system_path(), migrate_cache_directory(), await_atlas(), check(), restore(), system_path(), wait_until()

### Community 70 - ".add_mesh"
Cohesion: 0.15
Nodes (11): Face, color, points, texture, Portrait, bottom, faces, left (+3 more)

### Community 71 - "world_map_npcs.cpp"
Cohesion: 0.10
Nodes (30): Attitude, attitude_to_hero(), copy_position(), engine_activation_position(), filter_option(), map_attitude(), map_npc_marker_fraction(), NpcAttitudeScripts (+22 more)

### Community 72 - "HudTiming"
Cohesion: 0.17
Nodes (10): HudTiming, capture, compose, latency, since, texture, Timing, count (+2 more)

### Community 73 - "DiskTileBatch"
Cohesion: 0.32
Nodes (4): DiskTileBatch, read_ms, tiles, take_disk_tiles()

### Community 74 - "upload_world_map_argb"
Cohesion: 0.19
Nodes (14): attach_panel(), pack_argb4444(), prepare_navigation_textures(), rebuild_panel(), upload_arrow(), upload_bezel(), upload_dimming(), upload_preview() (+6 more)

### Community 75 - "interior_map.cpp"
Cohesion: 0.12
Nodes (21): advance_enclosed_geometry(), begin_plan(), Clock, collect_interior_waypoints(), confirm_floor_change(), confirm_mode(), different_floor(), focus_world_interior() (+13 more)

### Community 76 - "ItemSearch"
Cohesion: 0.10
Nodes (20): ItemGroup, center, count, index, ItemSearch, categories, counts, dirty (+12 more)

### Community 78 - "WorldMapPyramid"
Cohesion: 0.12
Nodes (13): LiveMap, camera, enclosed, id, interior, pyramid, title, world_map_pyramid() (+5 more)

### Community 81 - "HudDimensions"
Cohesion: 0.17
Nodes (6): HudDimensions, height, texture_size, width, MinimapView, RamView

### Community 82 - "interior_plan.hpp"
Cohesion: 0.18
Nodes (3): InteriorPlan, normalize_cached_background(), interior_overlay_argb()

### Community 83 - ".Blit"
Cohesion: 0.09
Nodes (36): exploration_visible(), add_pin_at(), pause_world_map_autorun(), reset_world_map_autorun(), set_world_map_autorun_input_enabled(), can_route_to_pin(), choose_search_result(), click_items() (+28 more)

### Community 84 - "HudRowFilter"
Cohesion: 0.21
Nodes (8): hud_filter_pixel(), HudRowFilter, rows, source_rows, TileTap, local, tile, weight

### Community 85 - "Point"
Cohesion: 0.15
Nodes (20): diamond(), draw_arrow(), draw_destination_pin(), draw_pin_icon(), draw_pin_sprite(), draw_triangle(), map_pins::draw_icon(), map_pins::draw_marker() (+12 more)

### Community 86 - "CreaturePortrait"
Cohesion: 0.33
Nodes (4): CreaturePortrait, ambiguous, model_asset, pixels

### Community 88 - "world_map_portrait.cpp"
Cohesion: 0.17
Nodes (10): DetachedModel, has_compiled_visual(), load_detached_npc_model(), release_map_npc_portrait_texture(), ReleasePrototype, ReleaseVisual, reset_map_npc_portraits(), upload_map_npc_portrait() (+2 more)

### Community 89 - "compiled_world_texture_name"
Cohesion: 0.26
Nodes (8): texture_for(), sample_scrollbar_colors(), invisible_ocean_helper(), classic_face(), compiled_texture_name(), compiled_world_texture_name(), read_compiled_world_texture(), read_world_texture()

### Community 91 - "ItemKind"
Cohesion: 0.13
Nodes (13): ItemKind, ammo, armor, chest, document, food, jewelry, other (+5 more)

### Community 93 - "Region"
Cohesion: 0.11
Nodes (15): AtlasCapture, capture, models, terrain_done, PendingPage, image, region, map_window() (+7 more)

### Community 94 - "world_map_disk.cpp"
Cohesion: 0.24
Nodes (14): stop_tile_disk_cache(), discard_atlas_disk_work(), discard_visited_atlas(), open_atlas_archive(), open_visited_atlas(), publish_atlas_archive(), read_atlas_detail(), read_atlas_tiles() (+6 more)

### Community 95 - "Command"
Cohesion: 0.10
Nodes (20): AtlasDiskOperation, discard, open, publish, read, read_detail, write, write_detail (+12 more)

### Community 96 - "Row"
Cohesion: 0.18
Nodes (10): Row, control, heading, heading_height, height, label, label_height, start (+2 more)

### Community 97 - "MinimapRouteLayer"
Cohesion: 0.12
Nodes (13): InteriorTileSet, MinimapRouteLayer, coverage, fog_revision, half, offset, pixels, projection (+5 more)

### Community 99 - "skin_positions"
Cohesion: 0.24
Nodes (12): MapNpcId, instance, token, find_portrait_npc(), inspect_appearance(), log_portrait_status(), model_asset(), npc_model() (+4 more)

### Community 100 - "WorldMapInteriorTileRequest"
Cohesion: 0.16
Nodes (11): WorldInteriorCapture, bsp_done, capture, models, request, set_world_map_interior_overview(), WorldMapInteriorTileRequest, detail_level (+3 more)

### Community 102 - "settings_menu_scroll.cpp"
Cohesion: 0.29
Nodes (9): cursor_position(), drag_to(), font_height(), keep_selection_visible(), measure(), move_y(), render_settings_menu(), scroll_settings_menu() (+1 more)

### Community 103 - "tile_disk_cache.hpp"
Cohesion: 0.21
Nodes (12): CachedHudTile, geometry, tile, HudTile, key, pixels, read_tile(), save_disk_tile() (+4 more)

### Community 104 - "Run"
Cohesion: 0.40
Nodes (3): Run, argb, count

### Community 105 - "world_map.cpp"
Cohesion: 0.09
Nodes (44): world_map_interior_plan(), renderer_surface_lost(), AtlasKey, baseline_level(), can_open_map(), clear_interior_tiles(), clear_world_map_tiles(), close_world_map() (+36 more)

### Community 106 - "span"
Cohesion: 0.18
Nodes (10): draw_model_surface(), span, route_line_position(), RouteLinePosition, head, next, inspect(), Instruction (+2 more)

### Community 107 - "map/exploration.hpp"
Cohesion: 0.17
Nodes (9): exploration_radius_meters(), ExplorationBand, bottom, spans, top, ExplorationProgress, ExplorationSpan, left (+1 more)

### Community 108 - "ItemFields"
Cohesion: 0.21
Nodes (11): classify(), instructions(), ItemFields, base, category, description, flags, name (+3 more)

### Community 110 - "InteriorTileStamp"
Cohesion: 0.11
Nodes (17): interior_stamp(), InteriorTileEntry, pixels, stamp, InteriorTileStamp, cells, hash, PolygonBounds (+9 more)

### Community 112 - "ram_overlay.hpp"
Cohesion: 0.31
Nodes (5): RamTiles, bytes, seen, update_ram_overlay(), count_atlas_pixels()

### Community 113 - "WorldMapLod"
Cohesion: 0.36
Nodes (4): WorldMapLod, from, start, target

### Community 115 - "map/exploration.cpp"
Cohesion: 0.31
Nodes (7): cell_at(), exploration_bit(), ExplorationTiles, explored_bands(), is_explored(), reveal_exploration(), valid_position()

### Community 116 - "time_point"
Cohesion: 0.22
Nodes (6): InteriorTileCache, overlaps(), overlaps_leaf(), prepare_world_interior(), step_tile(), update_interior_tiles()

### Community 117 - "TileValidation"
Cohesion: 0.17
Nodes (10): TileValidation, active, candidates, leaf_index, poly_index, polygons, read_ms, started (+2 more)

### Community 118 - "TileKey"
Cohesion: 0.16
Nodes (13): needs_union_hud_decorations(), needs_union_hud_detail(), HudTileBounds, first, last, TileKey, x, z (+5 more)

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
Cohesion: 0.17
Nodes (9): ColorSample, b, g, r, weight, ScrollbarColors, edge, thumb (+1 more)

### Community 126 - "World"
Cohesion: 0.15
Nodes (13): read(), Registry, snapshot(), World, bounds, center, extra_levels, level (+5 more)

### Community 130 - "RouteCoverage"
Cohesion: 0.29
Nodes (5): clip_route_pixel_to_circle(), route_coverage_argb(), RouteCoverage, core, outline

### Community 131 - "Binding"
Cohesion: 0.33
Nodes (6): Binding, default_index, label_item, legacy_option, scan_code_option, value_item

### Community 132 - "HudRotation"
Cohesion: 0.15
Nodes (13): draw_compass_labels(), draw_hud_quad(), draw_minimap_pins(), draw_navigation_pin(), draw_player_arrow(), draw_square_fallback(), hud_depth(), hud_vertex() (+5 more)

### Community 133 - "skin_positions"
Cohesion: 0.18
Nodes (5): portrait_texture(), skin_positions(), skin_texture_state(), standing_animation(), standing_bones()

### Community 136 - "ram_counter.cpp"
Cohesion: 0.28
Nodes (3): bettermap_live_bytes(), operator delete(), operator new()

### Community 140 - "ExplorationFogTile"
Cohesion: 0.22
Nodes (4): ExplorationFogTile::has_feather(), ExplorationFogTile, side, weights

### Community 144 - "ItemPlacement"
Cohesion: 0.25
Nodes (5): ItemPlacement, dont_render, hidden, item, y

### Community 149 - "world_map_items.cpp"
Cohesion: 0.34
Nodes (8): dig_site(), dig_site_is_buried(), distance_to(), map_item_exists(), near_waypoint(), on_ground(), scan_map_items(), visit_sites()

### Community 158 - "TileHeader"
Cohesion: 0.25
Nodes (7): TileHeader, checksum, format_id, geometry, world, x, z

### Community 159 - "HudDial"
Cohesion: 0.42
Nodes (5): arrow_screen_size(), hud_bezel_argb4444(), hud_terrain_argb1555(), HudDial, scale

### Community 163 - "ControlsLayout"
Cohesion: 0.22
Nodes (8): ControlsLayout, button, column_gap, input_width, line_height, padding, panel, section_gap

### Community 167 - "cmath"
Cohesion: 0.16
Nodes (4): zCTexture, item_key(), plant_instance(), npc_search_key()

### Community 169 - "Pixels"
Cohesion: 0.11
Nodes (18): CachedPortrait, appearance, has_model, pixels, CreatureAppearance, details, instance, exact_portrait() (+10 more)

### Community 172 - "ItemSource"
Cohesion: 0.22
Nodes (8): ItemTarget, instance, source, token, ItemSource, chest, ground, treasure

### Community 173 - "BetterMap on Steam Workshop"
Cohesion: 0.40
Nodes (4): BetterMap on Steam Workshop, First upload only, Prepare a release, Updates

### Community 175 - "WorldMapCamera"
Cohesion: 0.19
Nodes (6): WorldMapCamera, bounds, center, opening_focus, viewport, zoom

### Community 178 - "TestInstallation"
Cohesion: 0.25
Nodes (5): TestInstallation, root, source, staged, steamapps

### Community 179 - "istream"
Cohesion: 0.38
Nodes (4): read_exploration(), read_value(), write_exploration(), write_value()

### Community 182 - ".Blit"
Cohesion: 0.18
Nodes (34): bottom_map_button_row(), center_of(), controls_layout(), draw_checkbox(), draw_controls(), draw_interior_button(), draw_item_search(), draw_item_tooltip() (+26 more)

### Community 183 - "Triangle"
Cohesion: 0.29
Nodes (7): Triangle, a, b, c, cursor, first, last

### Community 184 - "ExplorationFade"
Cohesion: 0.40
Nodes (4): ExplorationFade, bands, start, tiles

### Community 186 - "TileKey"
Cohesion: 0.15
Nodes (24): hud_distance_to_tile(), hud_fade_weight(), hud_filter_axis(), hud_filter_radius(), hud_mix_overlay(), hud_mix_rgb(), hud_tile_at(), hud_tile_bounds() (+16 more)

### Community 187 - "FogView"
Cohesion: 0.33
Nodes (5): FogView, fade_time, first, last, revision

### Community 188 - "DialSample"
Cohesion: 0.33
Nodes (6): DialSample, b, g, map_weight, opacity, r

### Community 189 - "read_rewards"
Cohesion: 0.50
Nodes (4): read_rewards(), RewardSite, instances, position

### Community 190 - "HudPinPlacement"
Cohesion: 0.40
Nodes (5): hud_pin_placement(), HudPinPlacement, edge_weight, outward, tip

### Community 192 - "FogTexture"
Cohesion: 0.50
Nodes (4): FogTexture, fog, ready, texture

### Community 194 - "world_map_items.hpp"
Cohesion: 0.50
Nodes (3): oCWorld, zCRenderer, zCTexture

### Community 195 - "NpcSearchHit"
Cohesion: 0.50
Nodes (4): NpcSearchHit, id, meters, rank

### Community 197 - "LegacyKey"
Cohesion: 0.67
Nodes (3): LegacyKey, code, name

### Community 199 - "bsp_capture.cpp"
Cohesion: 0.19
Nodes (9): capture_minimap_frame(), capture_union_bmp_once(), Clock, copy_vector(), invalidate(), reset_minimap_capture(), update(), write_preview() (+1 more)

### Community 200 - "optional"
Cohesion: 0.10
Nodes (25): click_pins(), destination_custom_pin(), DestinationClick, pin, pixel, tick, draw_custom_pins(), for_visible_tiles() (+17 more)

### Community 203 - "InteriorTile"
Cohesion: 0.08
Nodes (24): InteriorOverview, level, pages, revisions, InteriorOverviewPage, dirty, has_floor, next_upload (+16 more)

### Community 222 - "tile_disk_cache.cpp"
Cohesion: 0.32
Nodes (7): Clock, map_installation_fingerprint(), staged_volume(), volume_header(), volume_name(), VolumeHeader, WorkshopSources

### Community 224 - ".HandleEvent"
Cohesion: 0.25
Nodes (6): AtlasView, confirm_pin_dialog(), move_item_selection(), toggle_npc_search(), type_map_key(), type_npc_search_key()

### Community 226 - "draw_npc_tooltip"
Cohesion: 0.13
Nodes (20): AtlasTile, fade_start, last_seen, pixels, retry_upload, texture, displayed_npc(), draw_exploration_fog() (+12 more)

## Knowledge Gaps
- **784 isolated node(s):** `pixels`, `arrived`, `decorations`, `decorations_arrived`, `decorations_ready` (+779 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1100 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **100 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `Vec3` to `GroundItem`, `plugin.cpp`, `EnclosedFloorSurvey`, `MapNpc`, `skin_positions`, `world_map_route.cpp`, `InteriorPlan`, `hud_layout.cpp`, `world_map_items.cpp`, `world_map_autorun.cpp`, `WorldMapInterior`, `NpcDestination`, `preview.cpp`, `update_union_hud_probe`, `Capture`, `Triangle`, `TileKey`, `read_rewards`, `OceanCrop`, `engine/exploration.cpp`, `TerrainRequest`, `WorldInteriorSurvey`, `bsp_capture.cpp`, `optional`, `world_map_npcs.cpp`, `upload_world_map_argb`, `interior_map.cpp`, `interior_plan.hpp`, `Region`, `WorldMapInteriorTileRequest`, `world_map.cpp`, `time_point`?**
  _High betweenness centrality (0.130) - this node is a cross-community bridge._
- **Are the 115 inferred relationships involving `main()` (e.g. with `sun_blocker_name()` and `cropped_level()`) actually correct?**
  _`main()` has 115 INFERRED edges - model-reasoned connections that need verification._
- **What connects `pixels`, `arrived`, `decorations` to the rest of the system?**
  _784 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `TileModels` be split into smaller, more focused modules?**
  _Cohesion score 0.09782608695652174 - nodes in this community are weakly interconnected._
- **Why does `Point` connect `Point` to `GroundItem`, `plugin.cpp`, `RouteCoverage`, `HudRotation`, `world_map_route.cpp`, `Pin`, `WorldMapNavigation`, `hud_layout.cpp`, `ControlsLayout`, `WorldMapCamera`, `preview.cpp`, `.Blit`, `TileKey`, `HudPinPlacement`, `MapRect`, `optional`, `InteriorTile`, `ItemSearch`, `interior_plan.hpp`, `.Blit`, `Region`, `MinimapRouteLayer`, `world_map.cpp`, `span`, `WorldMapTileId`, `World`?**
  _High betweenness centrality (0.057) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `log_line()` (e.g. with `begin_union_hud_load()` and `capture_minimap_frame()`) actually correct?**
  _`log_line()` has 59 INFERRED edges - model-reasoned connections that need verification._
- **Should `GroundItem` be split into smaller, more focused modules?**
  _Cohesion score 0.13333333333333333 - nodes in this community are weakly interconnected._