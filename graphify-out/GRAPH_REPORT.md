# Graph Report - Gothic Minimap - union plugin  (2026-12-20)

## Corpus Check
- 96 files · ~151,791 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 10 file(s) not represented in the graph (top: .bat 4, (none) 1, .vm 1)

## Summary
- 2599 nodes · 5880 edges · 251 communities (134 shown, 117 thin omitted)
- Extraction: 90% EXTRACTED · 10% INFERRED · 0% AMBIGUOUS · INFERRED: 589 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `3031b377`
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
- update_union_hud_probe
- InteriorPlan
- log_line
- ItemPlacement
- world_map.cpp
- Gothic Minimap
- hud_layout.cpp
- World-aligned tiled HUD runtime evidence
- CompassLabels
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
- WorldInteriorSurvey
- world_map_autorun.cpp
- MapNpc
- world_map_disk.cpp
- Vec3
- Archive
- zoom_keys.cpp
- Preview
- Pixels
- AtlasDisk
- preview.cpp
- map/exploration.cpp
- InteriorTileCapture
- interior_map.cpp
- InteriorMapSnapshot
- world_map_npcs.cpp
- engine/world_map.hpp
- InteriorTile
- map_installation_fingerprint
- TextureFormat
- ItemKind
- npc_services.hpp
- MapNpcId
- OceanCrop
- MapRect
- engine/exploration.cpp
- Layout
- TerrainRequest
- DecorationCapture
- .add
- draw_npc_tooltip
- texture_for
- world_map_portrait.cpp
- HudTiming
- .HandleEvent
- union_hud_probe.cpp
- InteriorTileCapture
- ItemSearch
- TileKey
- NpcAttitudeScripts
- interior_plan.hpp
- read_pointer
- HudRowFilter
- FloorTile
- Texture
- Capture
- language.cpp
- WorldMapInteriorTileRequest
- Region
- world_map_disk.cpp
- Command
- Row
- WorldMapInterior
- NpcLocation
- PolygonBounds
- settings_menu_scroll.cpp
- MinimapRouteLayer
- plugin.cpp
- redraw_terrain
- AtlasDiskOperation
- TileDiskCache
- world_map_npcs.hpp
- Pin
- TileValidation
- ram_overlay.hpp
- .draw_mesh
- TestInstallation
- time_point
- TileValidation
- read_union_hud_options
- texture.cpp
- main
- TileLayers
- WorldMapTileId
- ColorSample
- World
- world_map_pins.hpp
- route_stroke.hpp
- map_script.hpp
- Point
- skin_positions
- generate-pin-art.py
- .HandleEvent
- ram_counter.cpp
- ItemFields
- windows
- NpcPortraitTexture
- bsp_capture.cpp
- world_map_items.cpp
- TileHeader
- CombatScriptInfo
- NpcMarker
- .column
- FogView
- WorldMapLod
- ItemSource
- BetterMap on Steam Workshop
- WorldMapCamera
- CachedHudTile
- cstring
- CreaturePortrait
- .Blit
- Triangle
- item_search.hpp
- WorldMapRoute
- NpcSearch
- MapNpcAttack
- WorldMapInterior
- DllMain
- tile_disk_cache.cpp
- Language
- npc_navigation.hpp
- hud_layout.hpp
- AtlasCapture
- tile_disk_cache.hpp
- DiskTileBatch
- MapNpcAttitude
- Read
- LegacyKey
- NpcDestination
- treasure_box
- ReleaseVisual

## God Nodes (most connected - your core abstractions)
1. `Vec3` - 116 edges
2. `main()` - 100 edges
3. `Point` - 80 edges
4. `log_line()` - 61 edges
5. `update_world_map()` - 53 edges
6. `MapNpc` - 53 edges
7. `span` - 50 edges
8. `MapRect` - 49 edges
9. `TileKey` - 48 edges
10. `Rgb` - 47 edges

## Surprising Connections (you probably didn't know these)
- `main()` --calls--> `plant_instance()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/item_search.hpp
- `main()` --calls--> `hud_distance_to_tile()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/hud_tile.hpp
- `main()` --calls--> `hud_filter_radius()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/hud_tile.hpp
- `main()` --calls--> `hud_tile_region()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/hud_tile.hpp
- `main()` --calls--> `hud_world_radius()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/hud_tile.hpp

## Import Cycles
- None detected.

## Communities (251 total, 117 thin omitted)

### Community 0 - "TileModels"
Cohesion: 0.12
Nodes (17): TileModels, excluded, face, front_facing_canopy, leaf_index, node_index, node_visual_id, prop_base (+9 more)

### Community 1 - "GroundItem"
Cohesion: 0.13
Nodes (12): GroundItem, amount, empty_site, instance, key, kind, locked, meters (+4 more)

### Community 2 - "InteriorTile"
Cohesion: 0.09
Nodes (23): append_npc_combat(), center_of(), InteriorOverview, level, pages, revisions, InteriorOverviewPage, dirty (+15 more)

### Community 3 - "EnclosedFloorSurvey"
Cohesion: 0.08
Nodes (15): EnclosedFloorSurvey::take_plan(), EnclosedFloorSurvey, columns_, floor_count_, next_, next_column_, origin_, pending_ (+7 more)

### Community 4 - "WorldMapPyramid"
Cohesion: 0.13
Nodes (13): LiveMap, camera, enclosed, id, interior, pyramid, title, world_map_pyramid() (+5 more)

### Community 5 - "world_map_route.cpp"
Cohesion: 0.21
Nodes (17): can_walk_connector(), closest_waypoints(), copy_position(), find_route(), find_world_map_floor_route(), find_world_map_item_route(), find_world_map_npc_route(), find_world_map_route() (+9 more)

### Community 6 - "common.ps1"
Cohesion: 0.14
Nodes (11): Get-GameCandidates(), Get-RegistryValue(), Get-SteamLibraries(), Invoke-Tool(), Publish-StagedFile(), Resolve-GameRoot(), Test-UnionGame(), Assert-NoOtherMapPlugin() (+3 more)

### Community 7 - "update_union_hud_probe"
Cohesion: 0.10
Nodes (26): update_union_hud_probe(), DecorationTilePixels, floor_at_time(), FloorTile, current, detail, detail_arrived, detail_ready (+18 more)

### Community 8 - "InteriorPlan"
Cohesion: 0.09
Nodes (15): InteriorPlan, center_, default_reach, floors_, grid_center_, half_, InteriorPlan::InteriorPlan(), max_step (+7 more)

### Community 9 - "log_line"
Cohesion: 0.11
Nodes (21): log_line(), begin_union_hud_load(), end_union_hud_load(), begin_exploration_save_load(), Trace, after, start_tile_disk_cache(), remove_ram_overlay() (+13 more)

### Community 10 - "ItemPlacement"
Cohesion: 0.25
Nodes (5): ItemPlacement, dont_render, hidden, item, y

### Community 11 - "world_map.cpp"
Cohesion: 0.09
Nodes (48): world_map_interior_plan(), AtlasKey, baseline_level(), can_open_map(), clear_interior_tiles(), clear_world_map_tiles(), close_world_map(), ControlHelpLine (+40 more)

### Community 12 - "Gothic Minimap"
Cohesion: 0.13
Nodes (11): Compatibility diagnostics, Geometry proof, Standalone geometry proof, Floor-aware local maps, Technical implementation plan, BSP leaf and polygon collections, Engine research, Win32 build and CTest evidence (+3 more)

### Community 13 - "hud_layout.cpp"
Cohesion: 0.13
Nodes (26): arrow_screen_size(), argb(), arrow_at(), arrow_pixel(), arrow_texture_pixel(), bezel_at(), bezel_pixel(), destination_pin_at() (+18 more)

### Community 14 - "World-aligned tiled HUD runtime evidence"
Cohesion: 0.40
Nodes (5): ARGB4444 ordered dithering fallback, HUD area filter and antialiasing, World-aligned tiled HUD runtime evidence, Union HUD runtime verification, Union tiled HUD probe

### Community 15 - "CompassLabels"
Cohesion: 0.50
Nodes (4): CompassLabels, all, none, north_only

### Community 16 - "Pinned Gothic API"
Cohesion: 0.50
Nodes (3): Pinned Gothic API, GothicMinimap build target, map_preview static library

### Community 17 - "Union paired flat and textured BMP probe"
Cohesion: 0.67
Nodes (3): Union paired BMP runtime verification, Union flat BMP probe, Union paired flat and textured BMP probe

### Community 39 - "WorldInteriorSurvey"
Cohesion: 0.09
Nodes (17): advance_enclosed_geometry(), world_map_interior_epoch(), WorldInteriorSurvey, enclosed, enclosed_geometry_done, epoch, feet, floor_change (+9 more)

### Community 40 - "world_map_autorun.cpp"
Cohesion: 0.06
Nodes (36): AutorunInput, can_run(), configure_hooks(), continue_running(), feet_position(), gameplay_available(), hold_world_map_enter(), InputState (+28 more)

### Community 41 - "MapNpc"
Cohesion: 0.07
Nodes (26): MapNpc, approximate, attacks, attitude, base_damage, can_talk, dexterity, guild (+18 more)

### Community 42 - "world_map_disk.cpp"
Cohesion: 0.24
Nodes (12): stop_tile_disk_cache(), discard_atlas_disk_work(), discard_visited_atlas(), open_atlas_archive(), open_visited_atlas(), publish_atlas_archive(), read_atlas_tiles(), read_visited_details() (+4 more)

### Community 43 - "Vec3"
Cohesion: 0.25
Nodes (17): span, Vec3, x, y, z, advance_world_map_route(), world_map_remaining_distance(), world_map_route_distance() (+9 more)

### Community 44 - "Archive"
Cohesion: 0.15
Nodes (11): HudTilePixels, map_tile_checksum(), Archive, assets_, current_details_, header_, input_, output_ (+3 more)

### Community 45 - "zoom_keys.cpp"
Cohesion: 0.13
Nodes (27): read_exploration_radius(), reset_settings_menu_scroll(), zCMenu, adjust_exploration_radius(), adjust_language(), Binding, default_index, label_item (+19 more)

### Community 46 - "Preview"
Cohesion: 0.09
Nodes (15): Preview::bmp(), Preview::overlay_pixels(), Preview, detail_size, floor_, height_, interior_above_floor, interior_below_floor (+7 more)

### Community 47 - "Pixels"
Cohesion: 0.11
Nodes (18): CachedPortrait, appearance, has_model, pixels, CreatureAppearance, details, instance, exact_portrait() (+10 more)

### Community 48 - "AtlasDisk"
Cohesion: 0.09
Nodes (18): AtlasDisk, changed_, generation_, mutex_, pending_, result_, stopped_, thread_ (+10 more)

### Community 49 - "preview.cpp"
Cohesion: 0.23
Nodes (7): palette(), edge(), finite(), MapVertex, position, uv, slope_shade()

### Community 50 - "map/exploration.cpp"
Cohesion: 0.09
Nodes (23): read(), Registry, write(), cell_at(), exploration_bit(), exploration_radius_meters(), ExplorationBand, bottom (+15 more)

### Community 51 - "InteriorTileCapture"
Cohesion: 0.22
Nodes (7): interior_stamp(), InteriorTileEntry, pixels, stamp, InteriorTileStamp, cells, hash

### Community 52 - "interior_map.cpp"
Cohesion: 0.14
Nodes (19): begin_plan(), Clock, collect_interior_waypoints(), confirm_floor_change(), confirm_mode(), different_floor(), focus_world_interior(), has_roof() (+11 more)

### Community 53 - "InteriorMapSnapshot"
Cohesion: 0.13
Nodes (12): InteriorMapSnapshot, active, complete, layer, plan, InteriorPlan, oCNpc, oCWorld (+4 more)

### Community 54 - "world_map_npcs.cpp"
Cohesion: 0.19
Nodes (17): Attitude, attitude_to_hero(), copy_position(), engine_activation_position(), filter_option(), map_attitude(), map_npc_marker_fraction(), read_attitude_scripts() (+9 more)

### Community 55 - "engine/world_map.hpp"
Cohesion: 0.12
Nodes (13): oCWorld, WorldMapNavigation, custom_pin, destination, npc, remaining, route_head, route_revision (+5 more)

### Community 56 - "InteriorTile"
Cohesion: 0.12
Nodes (17): AtlasTile, fade_start, last_seen, pixels, retry_upload, texture, draw_exploration_fog(), draw_interior_atlas() (+9 more)

### Community 57 - "map_installation_fingerprint"
Cohesion: 0.21
Nodes (7): Candidate, cached, geometry, region, slot_path(), TileFingerprint, value

### Community 58 - "TextureFormat"
Cohesion: 0.14
Nodes (14): TextureFormat, abgr8, argb1555, argb4444, argb8, bgr8, bgra8, dxt1 (+6 more)

### Community 59 - "ItemKind"
Cohesion: 0.13
Nodes (13): ItemKind, ammo, armor, chest, document, food, jewelry, other (+5 more)

### Community 60 - "npc_services.hpp"
Cohesion: 0.08
Nodes (45): available(), calls_teaching(), checks_unlearned(), Code, evaluate(), evaluate_guard(), Function, code (+37 more)

### Community 61 - "MapNpcId"
Cohesion: 0.25
Nodes (13): MapNpcId, instance, token, find_portrait_npc(), inspect_appearance(), log_portrait_status(), model_asset(), npc_model() (+5 more)

### Community 62 - "OceanCrop"
Cohesion: 0.06
Nodes (27): cropped_level(), Edges, east, north, south, west, OceanCrop, budget (+19 more)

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
Cohesion: 0.06
Nodes (35): compose_terrain(), compose_terrain_frame(), elapsed_ms(), terrain_mask(), TerrainFrame, capacity, compose_ms, composed (+27 more)

### Community 67 - "DecorationCapture"
Cohesion: 0.25
Nodes (7): DecorationCapture, capture, complete, key, models, models_done, pixels

### Community 68 - ".add"
Cohesion: 0.23
Nodes (9): fingerprint_polygon(), is_baked_canopy_backface(), map_polygon(), PolygonSurface, bounds, have_uv, points, read_polygon_surface() (+1 more)

### Community 69 - "draw_npc_tooltip"
Cohesion: 0.11
Nodes (33): exploration_visible(), add_pin_at(), reset_world_map_autorun(), set_world_map_autorun_input_enabled(), can_route_to_pin(), choose_search_result(), click_items(), click_map() (+25 more)

### Community 70 - "texture_for"
Cohesion: 0.23
Nodes (7): texture_for(), invisible_ocean_helper(), classic_face(), compiled_texture_name(), compiled_world_texture_name(), read_compiled_world_texture(), read_world_texture()

### Community 71 - "world_map_portrait.cpp"
Cohesion: 0.19
Nodes (9): DetachedModel, has_compiled_visual(), load_detached_npc_model(), release_map_npc_portrait_texture(), ReleasePrototype, reset_map_npc_portraits(), upload_map_npc_portrait(), upload_pixels() (+1 more)

### Community 72 - "HudTiming"
Cohesion: 0.17
Nodes (10): HudTiming, capture, compose, latency, since, texture, Timing, count (+2 more)

### Community 73 - ".HandleEvent"
Cohesion: 0.33
Nodes (5): AtlasView, move_item_selection(), toggle_npc_search(), type_map_key(), type_npc_search_key()

### Community 74 - "union_hud_probe.cpp"
Cohesion: 0.13
Nodes (22): clear_zoom_notice(), Clock, draw_compass_labels(), draw_hud_quad(), draw_minimap_pins(), draw_navigation_pin(), draw_player_arrow(), draw_square_fallback() (+14 more)

### Community 75 - "InteriorTileCapture"
Cohesion: 0.20
Nodes (8): draw_model_surface(), InteriorTileCapture, bsp_done, capture, keys, models, snapshot, stamp

### Community 76 - "ItemSearch"
Cohesion: 0.10
Nodes (20): ItemGroup, center, count, index, ItemSearch, categories, counts, dirty (+12 more)

### Community 78 - "TileKey"
Cohesion: 0.13
Nodes (15): needs_union_hud_decorations(), needs_union_hud_detail(), hud_distance_to_tile(), hud_tile_region(), HudTileBounds, first, last, TileKey (+7 more)

### Community 81 - "NpcAttitudeScripts"
Cohesion: 0.15
Nodes (12): NpcAttitudeScripts, addon_world, attack_state, bandit_armor, current_level, has_bandit_disguise, ignores_armor, ignores_fake_guild (+4 more)

### Community 82 - "interior_plan.hpp"
Cohesion: 0.19
Nodes (3): InteriorPlan, normalize_cached_background(), interior_overlay_argb()

### Community 83 - "read_pointer"
Cohesion: 0.13
Nodes (20): click_pins(), confirm_pin_dialog(), destination_custom_pin(), DestinationClick, pin, pixel, tick, draw_custom_pins() (+12 more)

### Community 84 - "HudRowFilter"
Cohesion: 0.21
Nodes (7): HudRowFilter, rows, source_rows, TileTap, local, tile, weight

### Community 85 - "FloorTile"
Cohesion: 0.12
Nodes (16): prepare_navigation_route(), redraw_union_hud(), SurfaceDimming, from, started, target, TerrainTile, arrived (+8 more)

### Community 86 - "Texture"
Cohesion: 0.15
Nodes (10): Texture::fully_transparent(), Texel, alpha, color, Texture, height_, max_mip_side, max_side (+2 more)

### Community 88 - "Capture"
Cohesion: 0.14
Nodes (14): Capture, decoded, detailed, faces, flat, forward, frames, leaf_index (+6 more)

### Community 89 - "language.cpp"
Cohesion: 0.19
Nodes (9): catalog(), cycle(), display_name(), encode(), field(), identify(), initialize(), refresh() (+1 more)

### Community 91 - "WorldMapInteriorTileRequest"
Cohesion: 0.16
Nodes (11): WorldInteriorCapture, bsp_done, capture, models, request, set_world_map_interior_overview(), WorldMapInteriorTileRequest, detail_level (+3 more)

### Community 93 - "Region"
Cohesion: 0.16
Nodes (9): PendingPage, image, region, map_window(), Preview::Preview(), Region, radius, x (+1 more)

### Community 94 - "world_map_disk.cpp"
Cohesion: 0.12
Nodes (19): system_path(), cache_portrait(), DetailHeader, assets, checksum, level, revision, version (+11 more)

### Community 95 - "Command"
Cohesion: 0.17
Nodes (12): Command, detail, details, operation, pixels, read_only, rebuild, requested (+4 more)

### Community 96 - "Row"
Cohesion: 0.18
Nodes (10): Row, control, heading, heading_height, height, label, label_height, start (+2 more)

### Community 97 - "WorldMapInterior"
Cohesion: 0.23
Nodes (5): EnclosedFloorSurvey::project_batch(), EnclosedFloorSurvey::rasterize_batch(), interior_overview_level(), interior_overview_page(), write_interior_overview_patch()

### Community 99 - "NpcLocation"
Cohesion: 0.50
Nodes (3): NpcLocation, routine, spawn

### Community 100 - "PolygonBounds"
Cohesion: 0.18
Nodes (10): PolygonBounds, max_x, max_z, min_x, min_z, PolygonStamp, applied, bounds (+2 more)

### Community 102 - "settings_menu_scroll.cpp"
Cohesion: 0.30
Nodes (10): cursor_position(), drag_to(), font_height(), keep_selection_visible(), measure(), move_y(), render_settings_menu(), sample_scrollbar_colors() (+2 more)

### Community 103 - "MinimapRouteLayer"
Cohesion: 0.17
Nodes (11): MinimapRouteLayer, coverage, fog_revision, half, offset, pixels, projection, retry (+3 more)

### Community 104 - "plugin.cpp"
Cohesion: 0.05
Nodes (45): begin_minimap_load(), end_minimap_load(), invalidate(), minimap_is_loading(), oCGame, reset_minimap_capture(), set_flat_minimap(), can_draw() (+37 more)

### Community 105 - "redraw_terrain"
Cohesion: 0.11
Nodes (27): exploration_enabled(), attach_panel(), has_union_hud_tile(), hud_dimensions(), hud_terrain_radius(), HudDimensions, height, texture_size (+19 more)

### Community 106 - "AtlasDiskOperation"
Cohesion: 0.20
Nodes (8): AtlasDiskOperation, discard, open, publish, read, read_detail, write, write_detail

### Community 107 - "TileDiskCache"
Cohesion: 0.12
Nodes (10): discard_tile_disk_reads(), TileDiskCache, changed_, mutex_, pending_, ready_, serial_, stopped_ (+2 more)

### Community 108 - "world_map_npcs.hpp"
Cohesion: 0.20
Nodes (9): MapNpcService, kind, label, MapNpcServiceKind, trade, training, oCNpc, oCWorld (+1 more)

### Community 109 - "Pin"
Cohesion: 0.13
Nodes (14): NpcLink, session, symbol, unique, Pin, description, floor, hidden (+6 more)

### Community 110 - "TileValidation"
Cohesion: 0.17
Nodes (10): TileValidation, active, candidates, leaf_index, poly_index, polygons, read_ms, started (+2 more)

### Community 112 - "ram_overlay.hpp"
Cohesion: 0.31
Nodes (5): RamTiles, bytes, seen, update_ram_overlay(), count_atlas_pixels()

### Community 115 - "TestInstallation"
Cohesion: 0.25
Nodes (5): TestInstallation, root, source, staged, steamapps

### Community 116 - "time_point"
Cohesion: 0.29
Nodes (4): overlaps_leaf(), prepare_world_interior(), step_tile(), update_interior_tiles()

### Community 117 - "TileValidation"
Cohesion: 0.15
Nodes (8): Entry, position, texture, WorldTextureCache, budget, bytes, order, textures

### Community 118 - "read_union_hud_options"
Cohesion: 0.14
Nodes (19): renderer_surface_lost(), hud_x(), pack_argb4444(), prepare_navigation_textures(), read_union_hud_options(), refresh_hud_textures(), refresh_union_hud_presentation(), set_map_animations() (+11 more)

### Community 119 - "texture.cpp"
Cohesion: 0.35
Nodes (7): Byte, expand(), little16(), mix(), rgb565(), unpack(), unpack_block()

### Community 120 - "main"
Cohesion: 0.15
Nodes (23): hud_fade_weight(), hud_filter_axis(), hud_filter_pixel(), hud_filter_radius(), hud_mix_overlay(), hud_mix_rgb(), hud_tile_at(), hud_tile_bounds() (+15 more)

### Community 122 - "TileLayers"
Cohesion: 0.06
Nodes (26): TerrainPixels, TileLayers, decoration_weight, decorations, detail_weight, detailed_decorations, detailed_floor, detailed_previous_floor (+18 more)

### Community 123 - "WorldMapTileId"
Cohesion: 0.11
Nodes (14): read_atlas_detail(), write_atlas_detail(), AtlasSchedule, leaves_, ready_, remaining_, AtlasWork, cost_ (+6 more)

### Community 125 - "ColorSample"
Cohesion: 0.17
Nodes (9): ColorSample, b, g, r, weight, ScrollbarColors, edge, thumb (+1 more)

### Community 126 - "World"
Cohesion: 0.18
Nodes (10): snapshot(), World, bounds, center, extra_levels, level, name, npcs (+2 more)

### Community 127 - "world_map_pins.hpp"
Cohesion: 0.13
Nodes (6): follow(), read(), refresh_links(), unique_instance(), write(), zCTexture

### Community 130 - "route_stroke.hpp"
Cohesion: 0.17
Nodes (10): clip_route_pixel_to_circle(), round_route(), route_coverage_argb(), route_line_position(), RouteCoverage, core, outline, RouteLinePosition (+2 more)

### Community 131 - "map_script.hpp"
Cohesion: 0.44
Nodes (5): instructions(), item_name(), literal_string(), symbol_at(), map_npc_services()

### Community 132 - "Point"
Cohesion: 0.11
Nodes (27): diamond(), draw_arrow(), draw_destination_pin(), draw_pin_icon(), draw_pin_sprite(), draw_route(), draw_triangle(), item_at() (+19 more)

### Community 133 - "skin_positions"
Cohesion: 0.09
Nodes (15): Face, color, points, texture, Portrait, bottom, faces, left (+7 more)

### Community 135 - ".HandleEvent"
Cohesion: 0.25
Nodes (3): MinimapView, RamView, world_map_is_open()

### Community 136 - "ram_counter.cpp"
Cohesion: 0.28
Nodes (3): bettermap_live_bytes(), operator delete(), operator new()

### Community 140 - "ItemFields"
Cohesion: 0.29
Nodes (6): ItemFields, base, category, description, flags, name

### Community 143 - "windows"
Cohesion: 0.12
Nodes (6): migrate_cache_directory(), await_atlas(), check(), restore(), system_path(), wait_until()

### Community 144 - "NpcPortraitTexture"
Cohesion: 0.39
Nodes (6): map_npc_portrait_texture(), NpcPortraitTexture, texture, uv, saved_portrait_texture(), uploaded_portrait()

### Community 147 - "bsp_capture.cpp"
Cohesion: 0.23
Nodes (9): capture_minimap_frame(), capture_union_bmp_once(), Clock, copy_vector(), InteriorTileCache, overlaps(), update(), write_preview() (+1 more)

### Community 149 - "world_map_items.cpp"
Cohesion: 0.20
Nodes (15): classify(), dig_site(), dig_site_is_buried(), distance_to(), literal(), map_item_exists(), near_waypoint(), on_ground() (+7 more)

### Community 158 - "TileHeader"
Cohesion: 0.25
Nodes (7): TileHeader, checksum, format_id, geometry, world, x, z

### Community 159 - "CombatScriptInfo"
Cohesion: 0.40
Nodes (5): CombatScriptInfo, has_immunity_marker, piercing_protection, separate_melee_protection, stock_wind_fist

### Community 163 - "NpcMarker"
Cohesion: 0.29
Nodes (7): hovered_npc_group(), hovered_portrait_key(), NpcMarker, attitude, id, others, point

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

### Community 178 - "CachedHudTile"
Cohesion: 0.31
Nodes (8): CachedHudTile, geometry, tile, read_tile(), save_disk_tile(), Write, write_tile(), world

### Community 179 - "cstring"
Cohesion: 0.33
Nodes (4): inspect(), Instruction, op, value

### Community 180 - "CreaturePortrait"
Cohesion: 0.33
Nodes (4): CreaturePortrait, ambiguous, model_asset, pixels

### Community 182 - ".Blit"
Cohesion: 0.17
Nodes (34): bottom_map_button_row(), controls_layout(), draw_checkbox(), draw_controls(), draw_interior_button(), draw_item_search(), draw_item_tooltip(), draw_map_panel() (+26 more)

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
Cohesion: 0.14
Nodes (14): NpcSearch, confirm, dirty, first, hits, length, open, selected (+6 more)

### Community 190 - "MapNpcAttack"
Cohesion: 0.20
Nodes (9): MapNpcAttack, damage, name, spell, spell_levels, MapNpcDamage, by_type, total (+1 more)

### Community 191 - "WorldMapInterior"
Cohesion: 0.12
Nodes (8): Column, first, floors, WorldMapInterior, columns_, direction_, next_, pending_

### Community 194 - "tile_disk_cache.cpp"
Cohesion: 0.36
Nodes (7): Clock, map_installation_fingerprint(), staged_volume(), volume_header(), volume_name(), VolumeHeader, WorkshopSources

### Community 197 - "Language"
Cohesion: 0.33
Nodes (5): Language, code, iso, name, page

### Community 199 - "npc_navigation.hpp"
Cohesion: 0.40
Nodes (3): npc_marker_position(), npc_route_target_moved(), npc_search_key()

### Community 200 - "hud_layout.hpp"
Cohesion: 0.17
Nodes (10): hud_layout(), hud_pin_placement(), hud_rgb555(), HudLayout, center, half, HudPinPlacement, edge_weight (+2 more)

### Community 203 - "AtlasCapture"
Cohesion: 0.40
Nodes (4): AtlasCapture, capture, models, terrain_done

### Community 217 - "tile_disk_cache.hpp"
Cohesion: 0.40
Nodes (3): HudTile, key, pixels

### Community 222 - "DiskTileBatch"
Cohesion: 0.32
Nodes (4): DiskTileBatch, read_ms, tiles, take_disk_tiles()

### Community 232 - "MapNpcAttitude"
Cohesion: 0.40
Nodes (5): MapNpcAttitude, angry, friendly, hostile, neutral

### Community 233 - "Read"
Cohesion: 0.29
Nodes (6): Read, keys, serial, side, world, request_disk_tiles()

### Community 236 - "LegacyKey"
Cohesion: 0.67
Nodes (3): LegacyKey, code, name

### Community 237 - "NpcDestination"
Cohesion: 0.50
Nodes (4): NpcDestination, id, routed_approximate, routed_position

## Knowledge Gaps
- **836 isolated node(s):** `pixels`, `texture`, `last_seen`, `retry_upload`, `fade_start` (+831 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1165 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **117 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `Vec3` to `GroundItem`, `EnclosedFloorSurvey`, `skin_positions`, `world_map_route.cpp`, `InteriorPlan`, `world_map.cpp`, `hud_layout.cpp`, `bsp_capture.cpp`, `world_map_items.cpp`, `.column`, `WorldInteriorSurvey`, `world_map_autorun.cpp`, `MapNpc`, `preview.cpp`, `interior_map.cpp`, `world_map_npcs.cpp`, `Triangle`, `WorldMapRoute`, `OceanCrop`, `WorldMapInterior`, `engine/exploration.cpp`, `TerrainRequest`, `npc_navigation.hpp`, `TileKey`, `interior_plan.hpp`, `read_pointer`, `FloorTile`, `Capture`, `WorldMapInteriorTileRequest`, `Region`, `WorldMapInterior`, `NpcLocation`, `plugin.cpp`, `redraw_terrain`, `NpcDestination`, `time_point`, `main`?**
  _High betweenness centrality (0.115) - this node is a cross-community bridge._
- **Are the 93 inferred relationships involving `main()` (e.g. with `sun_blocker_name()` and `cropped_level()`) actually correct?**
  _`main()` has 93 INFERRED edges - model-reasoned connections that need verification._
- **What connects `pixels`, `texture`, `last_seen` to the rest of the system?**
  _836 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `TileModels` be split into smaller, more focused modules?**
  _Cohesion score 0.11764705882352941 - nodes in this community are weakly interconnected._
- **Why does `span` connect `Vec3` to `route_stroke.hpp`, `map_script.hpp`, `skin_positions`, `bsp_capture.cpp`, `preview.cpp`, `cstring`, `engine/world_map.hpp`, `npc_services.hpp`, `OceanCrop`, `engine/exploration.cpp`, `tile_disk_cache.cpp`, `.add`, `draw_npc_tooltip`, `texture_for`, `InteriorTileCapture`, `interior_plan.hpp`, `WorldMapInteriorTileRequest`, `world_map_disk.cpp`, `WorldMapInterior`, `TileDiskCache`, `world_map_npcs.hpp`, `TileValidation`, `.draw_mesh`, `read_union_hud_options`, `texture.cpp`, `main`, `WorldMapTileId`, `World`, `world_map_pins.hpp`?**
  _High betweenness centrality (0.068) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `log_line()` (e.g. with `begin_union_hud_load()` and `capture_minimap_frame()`) actually correct?**
  _`log_line()` has 59 INFERRED edges - model-reasoned connections that need verification._
- **Should `GroundItem` be split into smaller, more focused modules?**
  _Cohesion score 0.13333333333333333 - nodes in this community are weakly interconnected._