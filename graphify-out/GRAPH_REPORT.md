# Graph Report - Gothic Minimap - union plugin  (2026-12-20)

## Corpus Check
- 96 files · ~152,878 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 10 file(s) not represented in the graph (top: .bat 4, (none) 1, .vm 1)

## Summary
- 2625 nodes · 5933 edges · 245 communities (125 shown, 120 thin omitted)
- Extraction: 90% EXTRACTED · 10% INFERRED · 0% AMBIGUOUS · INFERRED: 592 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `c2b1f5a9`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- TileModels
- GroundItem
- MinimapRouteLayer
- EnclosedFloorSurvey
- WorldMapPyramid
- world_map_route.cpp
- common.ps1
- update_union_hud_probe
- InteriorPlan
- log_line
- vector
- world_map.cpp
- Gothic Minimap
- hud_layout.cpp
- World-aligned tiled HUD runtime evidence
- texture.cpp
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
- ArcholosMagic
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
- PolygonSurface
- InteriorTileCapture
- interior_map.cpp
- Run
- refresh_map_npcs
- engine/world_map.hpp
- ULONGLONG
- map_installation_fingerprint
- WorldMapInteriorTileRequest
- ItemKind
- npc_services.hpp
- MapNpcId
- OceanCrop
- MapRect
- engine/exploration.cpp
- Layout
- TerrainRequest
- DecorationCapture
- bsp_capture.cpp
- update_world_map
- texture_for
- Capture
- HudTiming
- .HandleEvent
- TextureFormat
- upload_world_map_argb
- ItemSearch
- TileKey
- HudRotation
- interior_plan.hpp
- size_t
- HudRowFilter
- FloorTile
- HudPinPlacement
- engine/world_map.hpp
- language.cpp
- HudDial
- PolygonBounds
- DetailHeader
- Command
- Row
- array
- TileValidation
- FloorTile
- settings_menu_scroll.cpp
- Read
- plugin.cpp
- redraw_terrain
- map/exploration.cpp
- TileDiskCache
- world_map_npcs.hpp
- Pin
- .draw_mesh
- ram_overlay.hpp
- language.hpp
- InteriorTileCapture
- time_point
- Texture
- DiskTileBatch
- union_hud_probe.cpp
- ItemPlacement
- TileLayers
- WorldMapTileId
- ColorSample
- world_map_npcs.cpp
- hud_tile.hpp
- route_stroke.hpp
- skin_positions
- Point
- skin_positions
- generate-pin-art.py
- HudDimensions
- ram_counter.cpp
- CombatScriptInfo
- main
- NpcPortraitTexture
- Header
- world_map_items.cpp
- TileHeader
- Region
- windows
- FogView
- PortraitAppearance
- WorldMapLod
- ItemGroup
- BetterMap on Steam Workshop
- WorldMapCamera
- Candidate
- NpcLocation
- CreaturePortrait
- .Blit
- Triangle
- has_compiled_visual
- ReleasePrototype
- NpcSearch
- Language
- WorldMapInterior
- ReleaseVisual
- tile_disk_cache.cpp
- LegacyKey
- world_map_portrait.cpp
- CachedHudTile

## God Nodes (most connected - your core abstractions)
1. `Vec3` - 116 edges
2. `main()` - 100 edges
3. `Point` - 80 edges
4. `log_line()` - 61 edges
5. `MapNpc` - 54 edges
6. `update_world_map()` - 53 edges
7. `span` - 50 edges
8. `MapRect` - 49 edges
9. `TileKey` - 48 edges
10. `Rgb` - 47 edges

## Surprising Connections (you probably didn't know these)
- `main()` --calls--> `plant_instance()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/item_search.hpp
- `restore()` --calls--> `request_disk_tiles()`  [INFERRED]
  tests/tile_disk_cache_tests.cpp → src/engine/tile_disk_cache.cpp
- `main()` --calls--> `exploration_bit()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/exploration.hpp
- `main()` --calls--> `exploration_radius_meters()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/exploration.hpp
- `main()` --calls--> `explored_bands()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/exploration.cpp

## Import Cycles
- None detected.

## Communities (245 total, 120 thin omitted)

### Community 0 - "TileModels"
Cohesion: 0.12
Nodes (17): TileModels, excluded, face, front_facing_canopy, leaf_index, node_index, node_visual_id, prop_base (+9 more)

### Community 1 - "GroundItem"
Cohesion: 0.14
Nodes (12): GroundItem, amount, empty_site, instance, key, kind, locked, meters (+4 more)

### Community 2 - "MinimapRouteLayer"
Cohesion: 0.14
Nodes (12): MinimapRouteLayer, coverage, fog_revision, half, offset, pixels, projection, retry (+4 more)

### Community 3 - "EnclosedFloorSurvey"
Cohesion: 0.06
Nodes (23): Column, first, floors, EnclosedFloorSurvey::take_plan(), EnclosedFloorSurvey, columns_, floor_count_, next_ (+15 more)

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
Cohesion: 0.15
Nodes (21): update_union_hud_probe(), renderer_surface_lost(), DecorationTilePixels, has_union_hud_tile(), read_union_hud_options(), redraw_union_hud(), refresh_hud_textures(), refresh_union_hud_presentation() (+13 more)

### Community 8 - "InteriorPlan"
Cohesion: 0.08
Nodes (16): InteriorPlan, center_, default_reach, floors_, grid_center_, half_, InteriorPlan::InteriorPlan(), max_step (+8 more)

### Community 9 - "log_line"
Cohesion: 0.11
Nodes (21): log_line(), begin_union_hud_load(), end_union_hud_load(), begin_exploration_save_load(), Trace, after, start_tile_disk_cache(), remove_ram_overlay() (+13 more)

### Community 10 - "vector"
Cohesion: 0.09
Nodes (21): append_npc_combat(), hovered_npc_group(), hovered_portrait_key(), InteriorOverviewPage, dirty, has_floor, next_upload, pixels (+13 more)

### Community 11 - "world_map.cpp"
Cohesion: 0.09
Nodes (42): AtlasKey, baseline_level(), clear_interior_tiles(), clear_world_map_tiles(), ControlHelpLine, action, input, detail_level() (+34 more)

### Community 12 - "Gothic Minimap"
Cohesion: 0.13
Nodes (11): Compatibility diagnostics, Geometry proof, Standalone geometry proof, Floor-aware local maps, Technical implementation plan, BSP leaf and polygon collections, Engine research, Win32 build and CTest evidence (+3 more)

### Community 13 - "hud_layout.cpp"
Cohesion: 0.15
Nodes (24): argb(), arrow_at(), arrow_pixel(), arrow_texture_pixel(), bezel_at(), bezel_pixel(), destination_pin_at(), destination_pin_texture_pixel() (+16 more)

### Community 14 - "World-aligned tiled HUD runtime evidence"
Cohesion: 0.40
Nodes (5): ARGB4444 ordered dithering fallback, HUD area filter and antialiasing, World-aligned tiled HUD runtime evidence, Union HUD runtime verification, Union tiled HUD probe

### Community 15 - "texture.cpp"
Cohesion: 0.24
Nodes (10): Byte, expand(), little16(), mix(), rgb565(), Texel, alpha, color (+2 more)

### Community 16 - "Pinned Gothic API"
Cohesion: 0.50
Nodes (3): Pinned Gothic API, GothicMinimap build target, map_preview static library

### Community 17 - "Union paired flat and textured BMP probe"
Cohesion: 0.67
Nodes (3): Union paired BMP runtime verification, Union flat BMP probe, Union paired flat and textured BMP probe

### Community 39 - "ArcholosMagic"
Cohesion: 0.13
Nodes (14): ArcholosMagic, always, concussion, death_ball, fireball, heal, ice_lance, special_casters (+6 more)

### Community 40 - "world_map_autorun.cpp"
Cohesion: 0.05
Nodes (43): AutorunInput, can_run(), configure_hooks(), continue_running(), feet_position(), gameplay_available(), hold_world_map_enter(), InputState (+35 more)

### Community 41 - "MapNpc"
Cohesion: 0.07
Nodes (26): MapNpc, approximate, attacks, attitude, base_damage, can_talk, dexterity, guild (+18 more)

### Community 42 - "world_map_disk.cpp"
Cohesion: 0.21
Nodes (14): cache_portrait(), discard_atlas_disk_work(), discard_visited_atlas(), open_atlas_archive(), open_visited_atlas(), portrait_hash(), portrait_path(), publish_atlas_archive() (+6 more)

### Community 43 - "Vec3"
Cohesion: 0.16
Nodes (21): span, heading_on_map(), map_window(), npc_marker_position(), npc_route_target_moved(), Vec3, x, y (+13 more)

### Community 44 - "Archive"
Cohesion: 0.13
Nodes (12): HudTilePixels, map_tile_checksum(), Archive, assets_, current_details_, header_, input_, output_ (+4 more)

### Community 45 - "zoom_keys.cpp"
Cohesion: 0.13
Nodes (27): read_exploration_radius(), reset_settings_menu_scroll(), zCMenu, adjust_exploration_radius(), adjust_language(), Binding, default_index, label_item (+19 more)

### Community 46 - "Preview"
Cohesion: 0.08
Nodes (18): PendingPage, image, region, Preview::bmp(), Preview::overlay_pixels(), Preview, detail_size, floor_ (+10 more)

### Community 47 - "Pixels"
Cohesion: 0.20
Nodes (9): CachedPortrait, appearance, has_model, pixels, Pixels, argb, end_column, first_column (+1 more)

### Community 48 - "AtlasDisk"
Cohesion: 0.09
Nodes (18): AtlasDisk, changed_, generation_, mutex_, pending_, result_, stopped_, thread_ (+10 more)

### Community 49 - "preview.cpp"
Cohesion: 0.21
Nodes (7): palette(), edge(), finite(), MapVertex, position, uv, slope_shade()

### Community 50 - "PolygonSurface"
Cohesion: 0.24
Nodes (8): fingerprint_polygon(), is_baked_canopy_backface(), map_polygon(), PolygonSurface, bounds, have_uv, points, read_polygon_surface()

### Community 51 - "InteriorTileCapture"
Cohesion: 0.22
Nodes (7): interior_stamp(), InteriorTileEntry, pixels, stamp, InteriorTileStamp, cells, hash

### Community 52 - "interior_map.cpp"
Cohesion: 0.05
Nodes (45): advance_enclosed_geometry(), begin_plan(), Clock, collect_interior_waypoints(), confirm_floor_change(), confirm_mode(), different_floor(), focus_world_interior() (+37 more)

### Community 53 - "Run"
Cohesion: 0.40
Nodes (3): Run, argb, count

### Community 54 - "refresh_map_npcs"
Cohesion: 0.26
Nodes (9): copy_position(), engine_activation_position(), read_archolos_magic(), read_attitude_scripts(), refresh_map_npcs(), routine_position(), sample_npc_combat(), script_int() (+1 more)

### Community 55 - "engine/world_map.hpp"
Cohesion: 0.14
Nodes (11): NpcDestination, id, routed_approximate, routed_position, WorldMapNavigation, custom_pin, destination, npc (+3 more)

### Community 56 - "ULONGLONG"
Cohesion: 0.07
Nodes (30): AtlasTile, fade_start, last_seen, pixels, retry_upload, texture, center_of(), draw_exploration_fog() (+22 more)

### Community 57 - "map_installation_fingerprint"
Cohesion: 0.31
Nodes (4): map_installation_fingerprint(), slot_path(), TileFingerprint, value

### Community 58 - "WorldMapInteriorTileRequest"
Cohesion: 0.16
Nodes (11): WorldInteriorCapture, bsp_done, capture, models, request, set_world_map_interior_overview(), WorldMapInteriorTileRequest, detail_level (+3 more)

### Community 59 - "ItemKind"
Cohesion: 0.15
Nodes (13): ItemKind, ammo, armor, chest, document, food, jewelry, other (+5 more)

### Community 60 - "npc_services.hpp"
Cohesion: 0.08
Nodes (45): available(), calls_teaching(), checks_unlearned(), Code, evaluate(), evaluate_guard(), Function, code (+37 more)

### Community 61 - "MapNpcId"
Cohesion: 0.23
Nodes (14): MapNpcId, instance, token, DetachedModel, find_portrait_npc(), inspect_appearance(), load_detached_npc_model(), log_portrait_status() (+6 more)

### Community 62 - "OceanCrop"
Cohesion: 0.07
Nodes (26): cropped_level(), Edges, east, north, south, west, OceanCrop, budget (+18 more)

### Community 63 - "MapRect"
Cohesion: 0.04
Nodes (49): ControlsLayout, button, column_gap, input_width, line_height, padding, panel, section_gap (+41 more)

### Community 64 - "engine/exploration.cpp"
Cohesion: 0.06
Nodes (39): browse_exploration(), configure_hooks(), CopyToCurrent, current_tiles(), exploration_bands(), exploration_fades(), exploration_fog_tile(), exploration_revision() (+31 more)

### Community 65 - "Layout"
Cohesion: 0.09
Nodes (15): draw_scrollbar(), Layout, back, back_y, bar_left, bar_width, bottom, count (+7 more)

### Community 66 - "TerrainRequest"
Cohesion: 0.06
Nodes (35): compose_terrain(), compose_terrain_frame(), elapsed_ms(), terrain_mask(), TerrainFrame, capacity, compose_ms, composed (+27 more)

### Community 67 - "DecorationCapture"
Cohesion: 0.25
Nodes (7): DecorationCapture, capture, complete, key, models, models_done, pixels

### Community 68 - "bsp_capture.cpp"
Cohesion: 0.22
Nodes (12): begin_minimap_load(), capture_minimap_frame(), capture_union_bmp_once(), Clock, copy_vector(), InteriorTileCache, invalidate(), reset_minimap_capture() (+4 more)

### Community 69 - "update_world_map"
Cohesion: 0.10
Nodes (43): exploration_visible(), world_map_interior_plan(), draw_minimap_pins(), add_pin_at(), reset_world_map_autorun(), set_world_map_autorun_input_enabled(), can_open_map(), can_route_to_pin() (+35 more)

### Community 70 - "texture_for"
Cohesion: 0.27
Nodes (7): texture_for(), invisible_ocean_helper(), classic_face(), compiled_texture_name(), compiled_world_texture_name(), read_compiled_world_texture(), read_world_texture()

### Community 71 - "Capture"
Cohesion: 0.13
Nodes (14): Capture, decoded, detailed, faces, flat, forward, frames, leaf_index (+6 more)

### Community 72 - "HudTiming"
Cohesion: 0.17
Nodes (10): HudTiming, capture, compose, latency, since, texture, Timing, count (+2 more)

### Community 73 - ".HandleEvent"
Cohesion: 0.29
Nodes (6): AtlasView, confirm_pin_dialog(), move_item_selection(), toggle_npc_search(), type_map_key(), type_npc_search_key()

### Community 74 - "TextureFormat"
Cohesion: 0.14
Nodes (14): TextureFormat, abgr8, argb1555, argb4444, argb8, bgr8, bgra8, dxt1 (+6 more)

### Community 75 - "upload_world_map_argb"
Cohesion: 0.24
Nodes (15): attach_panel(), pack_argb4444(), prepare_navigation_textures(), rebuild_panel(), upload_arrow(), upload_bezel(), upload_dimming(), upload_preview() (+7 more)

### Community 76 - "ItemSearch"
Cohesion: 0.11
Nodes (16): ItemSearch, categories, counts, dirty, first, grouped_scale, groups, hits (+8 more)

### Community 78 - "TileKey"
Cohesion: 0.12
Nodes (30): needs_union_hud_decorations(), needs_union_hud_detail(), hud_distance_to_tile(), hud_filter_radius(), hud_tile_bounds(), hud_tile_region(), hud_world_radius(), hud_zoom_after_hold() (+22 more)

### Community 81 - "HudRotation"
Cohesion: 0.17
Nodes (14): draw_compass_labels(), draw_hud_quad(), draw_navigation_pin(), draw_player_arrow(), draw_square_fallback(), hud_depth(), hud_vertex(), navigation_pin_size() (+6 more)

### Community 82 - "interior_plan.hpp"
Cohesion: 0.16
Nodes (3): InteriorPlan, normalize_cached_background(), interior_overlay_argb()

### Community 83 - "size_t"
Cohesion: 0.15
Nodes (16): destination_custom_pin(), DestinationClick, pin, pixel, tick, draw_custom_pins(), mounted_geometry(), pin_at() (+8 more)

### Community 84 - "HudRowFilter"
Cohesion: 0.20
Nodes (9): hud_filter_axis(), hud_filter_pixel(), HudRowFilter, rows, source_rows, TileTap, local, tile (+1 more)

### Community 85 - "FloorTile"
Cohesion: 0.20
Nodes (10): TerrainTile, arrived, decorations, decorations_arrived, decorations_ready, detail_arrived, detail_ready, detailed_decorations (+2 more)

### Community 86 - "HudPinPlacement"
Cohesion: 0.40
Nodes (5): hud_pin_placement(), HudPinPlacement, edge_weight, outward, tip

### Community 88 - "engine/world_map.hpp"
Cohesion: 0.10
Nodes (8): InteriorTileSet, is_world_save(), oCWorld, WorldMapTileRequest, keys, level, nearest, zCTexture

### Community 89 - "language.cpp"
Cohesion: 0.24
Nodes (9): catalog(), cycle(), display_name(), encode(), field(), identify(), initialize(), refresh() (+1 more)

### Community 91 - "HudDial"
Cohesion: 0.29
Nodes (6): arrow_screen_size(), hud_bezel_argb4444(), hud_rgb555(), hud_terrain_argb1555(), HudDial, scale

### Community 93 - "PolygonBounds"
Cohesion: 0.18
Nodes (10): PolygonBounds, max_x, max_z, min_x, min_z, PolygonStamp, applied, bounds (+2 more)

### Community 94 - "DetailHeader"
Cohesion: 0.25
Nodes (8): DetailHeader, assets, checksum, level, revision, version, x, z

### Community 95 - "Command"
Cohesion: 0.10
Nodes (20): AtlasDiskOperation, discard, open, publish, read, read_detail, write, write_detail (+12 more)

### Community 96 - "Row"
Cohesion: 0.18
Nodes (10): Row, control, heading, heading_height, height, label, label_height, start (+2 more)

### Community 97 - "array"
Cohesion: 0.17
Nodes (12): NpcAttitudeScripts, addon_world, attack_state, bandit_armor, current_level, has_bandit_disguise, ignores_armor, ignores_fake_guild (+4 more)

### Community 99 - "TileValidation"
Cohesion: 0.18
Nodes (10): TileValidation, active, candidates, leaf_index, poly_index, polygons, read_ms, started (+2 more)

### Community 100 - "FloorTile"
Cohesion: 0.14
Nodes (15): floor_at_time(), FloorTile, current, detail, detail_arrived, detail_ready, previous, previous_detail (+7 more)

### Community 102 - "settings_menu_scroll.cpp"
Cohesion: 0.30
Nodes (10): cursor_position(), drag_to(), font_height(), keep_selection_visible(), measure(), move_y(), render_settings_menu(), sample_scrollbar_colors() (+2 more)

### Community 103 - "Read"
Cohesion: 0.29
Nodes (6): Read, keys, serial, side, world, request_disk_tiles()

### Community 104 - "plugin.cpp"
Cohesion: 0.06
Nodes (42): end_minimap_load(), minimap_is_loading(), oCGame, set_flat_minimap(), can_draw(), clear_minimap_page(), copy_vector(), draw_map() (+34 more)

### Community 105 - "redraw_terrain"
Cohesion: 0.16
Nodes (18): exploration_enabled(), hud_dimensions(), hud_terrain_radius(), HudFormat, dithered, full_color, layered, square (+10 more)

### Community 106 - "map/exploration.cpp"
Cohesion: 0.17
Nodes (14): cell_at(), exploration_bit(), exploration_radius_meters(), ExplorationProgress, ExplorationTiles, explored_bands(), is_explored(), read_exploration() (+6 more)

### Community 107 - "TileDiskCache"
Cohesion: 0.12
Nodes (10): discard_tile_disk_reads(), TileDiskCache, changed_, mutex_, pending_, ready_, serial_, stopped_ (+2 more)

### Community 108 - "world_map_npcs.hpp"
Cohesion: 0.08
Nodes (24): MapNpcAttack, base_spell_damage, damage, name, spell_levels, MapNpcAttitude, angry, friendly (+16 more)

### Community 109 - "Pin"
Cohesion: 0.11
Nodes (19): follow(), NpcLink, session, symbol, unique, Pin, description, floor (+11 more)

### Community 112 - "ram_overlay.hpp"
Cohesion: 0.31
Nodes (5): RamTiles, bytes, seen, update_ram_overlay(), count_atlas_pixels()

### Community 115 - "InteriorTileCapture"
Cohesion: 0.20
Nodes (8): draw_model_surface(), InteriorTileCapture, bsp_done, capture, keys, models, snapshot, stamp

### Community 116 - "time_point"
Cohesion: 0.30
Nodes (4): overlaps(), prepare_world_interior(), step_tile(), update_interior_tiles()

### Community 117 - "Texture"
Cohesion: 0.09
Nodes (15): Entry, position, texture, WorldTextureCache, budget, bytes, order, textures (+7 more)

### Community 118 - "DiskTileBatch"
Cohesion: 0.32
Nodes (4): DiskTileBatch, read_ms, tiles, take_disk_tiles()

### Community 119 - "union_hud_probe.cpp"
Cohesion: 0.13
Nodes (17): clear_zoom_notice(), Clock, CompassLabels, all, none, north_only, hud_x(), InventoryBehavior (+9 more)

### Community 120 - "ItemPlacement"
Cohesion: 0.25
Nodes (5): ItemPlacement, dont_render, hidden, item, y

### Community 122 - "TileLayers"
Cohesion: 0.06
Nodes (26): TerrainPixels, TileLayers, decoration_weight, decorations, detail_weight, detailed_decorations, detailed_floor, detailed_previous_floor (+18 more)

### Community 123 - "WorldMapTileId"
Cohesion: 0.13
Nodes (12): AtlasSchedule, leaves_, ready_, remaining_, AtlasWork, cost_, finished_, total_ (+4 more)

### Community 125 - "ColorSample"
Cohesion: 0.17
Nodes (9): ColorSample, b, g, r, weight, ScrollbarColors, edge, thumb (+1 more)

### Community 126 - "world_map_npcs.cpp"
Cohesion: 0.39
Nodes (8): Attitude, attitude_to_hero(), filter_option(), map_attitude(), map_npc_services(), reset_map_npcs(), set_map_npc_category_visible(), valid_ai_variable()

### Community 127 - "hud_tile.hpp"
Cohesion: 0.11
Nodes (7): oCWorld, zCRenderer, zCTexture, hud_fade_weight(), hud_mix_overlay(), hud_mix_rgb(), npc_search_key()

### Community 130 - "route_stroke.hpp"
Cohesion: 0.17
Nodes (10): clip_route_pixel_to_circle(), round_route(), route_coverage_argb(), route_line_position(), RouteCoverage, core, outline, RouteLinePosition (+2 more)

### Community 131 - "skin_positions"
Cohesion: 0.29
Nodes (4): skin_positions(), skin_texture_state(), standing_animation(), standing_bones()

### Community 132 - "Point"
Cohesion: 0.12
Nodes (28): diamond(), draw_arrow(), draw_destination_pin(), draw_pin_icon(), draw_pin_sprite(), draw_route(), draw_terrain_tile(), draw_triangle() (+20 more)

### Community 133 - "skin_positions"
Cohesion: 0.11
Nodes (12): Face, color, points, texture, Portrait, bottom, faces, left (+4 more)

### Community 135 - "HudDimensions"
Cohesion: 0.15
Nodes (7): HudDimensions, height, texture_size, width, MinimapView, RamView, world_map_is_open()

### Community 136 - "ram_counter.cpp"
Cohesion: 0.28
Nodes (3): bettermap_live_bytes(), operator delete(), operator new()

### Community 140 - "CombatScriptInfo"
Cohesion: 0.20
Nodes (10): CombatScriptInfo, has_immunity_marker, item_count_field, piercing_protection, rune_damage_labels, separate_melee_protection, stock_wind_fist, read_combat_script_info() (+2 more)

### Community 143 - "main"
Cohesion: 0.14
Nodes (13): stop_tile_disk_cache(), stop_atlas_disk(), await_atlas(), check(), main(), restore(), system_path(), TestInstallation (+5 more)

### Community 144 - "NpcPortraitTexture"
Cohesion: 0.38
Nodes (5): map_npc_portrait_texture(), NpcPortraitTexture, texture, uv, uploaded_portrait()

### Community 147 - "Header"
Cohesion: 0.29
Nodes (6): Header, assets, revision, slots, version, world

### Community 149 - "world_map_items.cpp"
Cohesion: 0.06
Nodes (38): instructions(), item_name(), literal_string(), symbol_at(), classify(), dig_site(), dig_site_is_buried(), distance_to() (+30 more)

### Community 158 - "TileHeader"
Cohesion: 0.25
Nodes (7): TileHeader, checksum, format_id, geometry, world, x, z

### Community 159 - "Region"
Cohesion: 0.18
Nodes (9): AtlasCapture, capture, models, terrain_done, overlaps_leaf(), Region, radius, x (+1 more)

### Community 163 - "windows"
Cohesion: 0.12
Nodes (3): system_path(), migrate_cache_directory(), DllMain()

### Community 166 - "FogView"
Cohesion: 0.33
Nodes (5): FogView, fade_time, first, last, revision

### Community 167 - "PortraitAppearance"
Cohesion: 0.29
Nodes (6): CreatureAppearance, details, instance, PortraitAppearance, creature, exact

### Community 169 - "WorldMapLod"
Cohesion: 0.36
Nodes (4): WorldMapLod, from, start, target

### Community 172 - "ItemGroup"
Cohesion: 0.40
Nodes (4): ItemGroup, center, count, index

### Community 173 - "BetterMap on Steam Workshop"
Cohesion: 0.40
Nodes (4): BetterMap on Steam Workshop, First upload only, Prepare a release, Updates

### Community 175 - "WorldMapCamera"
Cohesion: 0.09
Nodes (19): read(), Registry, snapshot(), World, bounds, center, extra_levels, level (+11 more)

### Community 178 - "Candidate"
Cohesion: 0.50
Nodes (4): Candidate, cached, geometry, region

### Community 179 - "NpcLocation"
Cohesion: 0.50
Nodes (3): NpcLocation, routine, spawn

### Community 180 - "CreaturePortrait"
Cohesion: 0.33
Nodes (4): CreaturePortrait, ambiguous, model_asset, pixels

### Community 182 - ".Blit"
Cohesion: 0.19
Nodes (33): append_npc_protection(), bottom_map_button_row(), controls_layout(), draw_checkbox(), draw_controls(), draw_interior_button(), draw_item_search(), draw_item_tooltip() (+25 more)

### Community 183 - "Triangle"
Cohesion: 0.29
Nodes (7): Triangle, a, b, c, cursor, first, last

### Community 188 - "NpcSearch"
Cohesion: 0.14
Nodes (14): NpcSearch, confirm, dirty, first, hits, length, open, selected (+6 more)

### Community 190 - "Language"
Cohesion: 0.33
Nodes (5): Language, code, iso, name, page

### Community 191 - "WorldMapInterior"
Cohesion: 0.12
Nodes (8): EnclosedFloorSurvey::project_batch(), EnclosedFloorSurvey::rasterize_batch(), WorldMapInterior::WorldMapInterior(), WorldMapInterior, columns_, direction_, next_, pending_

### Community 194 - "tile_disk_cache.cpp"
Cohesion: 0.31
Nodes (6): Clock, staged_volume(), volume_header(), volume_name(), VolumeHeader, WorkshopSources

### Community 196 - "LegacyKey"
Cohesion: 0.67
Nodes (3): LegacyKey, code, name

### Community 217 - "world_map_portrait.cpp"
Cohesion: 0.36
Nodes (9): exact_portrait(), map_npc_portrait_key(), portrait_pixels(), release_map_npc_portrait_texture(), reset_map_npc_portraits(), saved_portrait_texture(), upload_map_npc_portrait(), upload_pixels() (+1 more)

### Community 233 - "CachedHudTile"
Cohesion: 0.23
Nodes (11): CachedHudTile, geometry, tile, HudTile, key, pixels, read_tile(), save_disk_tile() (+3 more)

## Knowledge Gaps
- **852 isolated node(s):** `spell_id`, `damage_symbol`, `name`, `user_field`, `always` (+847 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1183 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **120 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `Vec3` to `GroundItem`, `EnclosedFloorSurvey`, `skin_positions`, `world_map_route.cpp`, `update_union_hud_probe`, `InteriorPlan`, `world_map.cpp`, `world_map_items.cpp`, `world_map_autorun.cpp`, `MapNpc`, `preview.cpp`, `NpcLocation`, `interior_map.cpp`, `refresh_map_npcs`, `engine/world_map.hpp`, `Triangle`, `WorldMapInteriorTileRequest`, `OceanCrop`, `WorldMapInterior`, `engine/exploration.cpp`, `TerrainRequest`, `bsp_capture.cpp`, `update_world_map`, `Capture`, `upload_world_map_argb`, `TileKey`, `interior_plan.hpp`, `plugin.cpp`, `redraw_terrain`, `time_point`?**
  _High betweenness centrality (0.109) - this node is a cross-community bridge._
- **Are the 93 inferred relationships involving `main()` (e.g. with `sun_blocker_name()` and `cropped_level()`) actually correct?**
  _`main()` has 93 INFERRED edges - model-reasoned connections that need verification._
- **What connects `spell_id`, `damage_symbol`, `name` to the rest of the system?**
  _852 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `TileModels` be split into smaller, more focused modules?**
  _Cohesion score 0.11764705882352941 - nodes in this community are weakly interconnected._
- **Why does `span` connect `Vec3` to `route_stroke.hpp`, `skin_positions`, `skin_positions`, `texture.cpp`, `world_map_items.cpp`, `world_map_disk.cpp`, `WorldMapCamera`, `preview.cpp`, `PolygonSurface`, `engine/world_map.hpp`, `WorldMapInteriorTileRequest`, `npc_services.hpp`, `OceanCrop`, `engine/exploration.cpp`, `tile_disk_cache.cpp`, `bsp_capture.cpp`, `update_world_map`, `texture_for`, `upload_world_map_argb`, `TileKey`, `interior_plan.hpp`, `engine/world_map.hpp`, `TileValidation`, `TileDiskCache`, `world_map_npcs.hpp`, `Pin`, `.draw_mesh`, `InteriorTileCapture`, `WorldMapTileId`?**
  _High betweenness centrality (0.052) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `log_line()` (e.g. with `begin_union_hud_load()` and `capture_minimap_frame()`) actually correct?**
  _`log_line()` has 59 INFERRED edges - model-reasoned connections that need verification._
- **Should `GroundItem` be split into smaller, more focused modules?**
  _Cohesion score 0.14285714285714285 - nodes in this community are weakly interconnected._