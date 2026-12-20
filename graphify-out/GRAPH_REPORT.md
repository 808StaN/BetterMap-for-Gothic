# Graph Report - Gothic Minimap - union plugin  (2026-12-20)

## Corpus Check
- 96 files · ~151,282 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 10 file(s) not represented in the graph (top: .bat 4, (none) 1, .vm 1)

## Summary
- 2577 nodes · 5868 edges · 239 communities (131 shown, 108 thin omitted)
- Extraction: 90% EXTRACTED · 10% INFERRED · 0% AMBIGUOUS · INFERRED: 594 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `d93b438a`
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
- engine/world_map.hpp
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
- map_installation_fingerprint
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
- Capture
- DetailHeader
- TileDiskCache
- TextureFormat
- ItemPlacement
- npc_services.hpp
- world_map_portrait.cpp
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
- Vec3
- ItemSearch
- item_search.hpp
- world_map_is_open
- interior_plan.hpp
- read_pointer
- HudRowFilter
- update_union_hud_probe
- Texture
- CachedPortrait
- language.cpp
- ItemKind
- Region
- world_map_disk.cpp
- Command
- Row
- WorldMapInterior
- hud.cpp
- NpcSearch
- settings_menu_scroll.cpp
- MinimapRouteLayer
- plugin.cpp
- world_map.cpp
- CachedHudTile
- WorldMapInteriorTileRequest
- world_map_interior.cpp
- world_map_pins.hpp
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
- bsp_capture.cpp
- route_stroke.hpp
- NpcAttitudeScripts
- Point
- skin_positions
- generate-pin-art.py
- DiskTileBatch
- ram_counter.cpp
- .add_mesh
- main
- tile_disk_cache.cpp
- copy_vector
- world_map_items.cpp
- TileHeader
- .HandleEvent
- HudDial
- MapNpcService
- TileKey
- WorldMapLod
- ItemSource
- BetterMap on Steam Workshop
- WorldMapCamera
- Stage
- Pixels
- .Blit
- Triangle
- Read
- WorldMapRoute
- DecorationCapture
- log.hpp
- DllMain
- .column
- Sample
- DllMain
- ItemGroup
- cstdint
- NpcLocation
- cstring
- Candidate
- HudPinPlacement
- NpcDestination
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
10. `MapNpc` - 45 edges

## Surprising Connections (you probably didn't know these)
- `main()` --calls--> `interior_overlay_argb()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/world_map_interior.hpp
- `main()` --calls--> `save_disk_tile()`  [INFERRED]
  tests/tile_disk_cache_tests.cpp → src/engine/tile_disk_cache.cpp
- `main()` --calls--> `is_world_save()`  [INFERRED]
  tests/map_preview_tests.cpp → src/engine/world_archive.hpp
- `main()` --calls--> `interior_overview_level()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/world_map_interior.cpp
- `main()` --calls--> `interior_overview_page()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/world_map_interior.cpp

## Import Cycles
- None detected.

## Communities (239 total, 108 thin omitted)

### Community 0 - "TileModels"
Cohesion: 0.09
Nodes (18): draw_model_surface(), TileModels, excluded, face, front_facing_canopy, leaf_index, node_index, node_visual_id (+10 more)

### Community 1 - "GroundItem"
Cohesion: 0.13
Nodes (12): GroundItem, amount, empty_site, instance, key, kind, locked, meters (+4 more)

### Community 2 - "InteriorTile"
Cohesion: 0.07
Nodes (29): append_npc_combat(), center_of(), InteriorOverview, level, pages, revisions, InteriorOverviewPage, dirty (+21 more)

### Community 3 - "EnclosedFloorSurvey"
Cohesion: 0.08
Nodes (15): EnclosedFloorSurvey::take_plan(), EnclosedFloorSurvey, columns_, floor_count_, next_, next_column_, origin_, pending_ (+7 more)

### Community 4 - "WorldMapPyramid"
Cohesion: 0.13
Nodes (13): LiveMap, camera, enclosed, id, interior, pyramid, title, world_map_pyramid() (+5 more)

### Community 5 - "world_map_route.cpp"
Cohesion: 0.23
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
Cohesion: 0.13
Nodes (15): log_line(), end_union_hud_load(), oCGame, Trace, after, start_tile_disk_cache(), CApplication, on_g1_change_level() (+7 more)

### Community 10 - "world_map_npcs.hpp"
Cohesion: 0.12
Nodes (16): MapNpcAttack, damage, name, per_spell_level, MapNpcAttitude, angry, friendly, hostile (+8 more)

### Community 11 - "engine/world_map.hpp"
Cohesion: 0.12
Nodes (13): oCWorld, WorldMapNavigation, custom_pin, destination, npc, remaining, route_head, route_revision (+5 more)

### Community 12 - "Gothic Minimap"
Cohesion: 0.13
Nodes (11): Compatibility diagnostics, Geometry proof, Standalone geometry proof, Floor-aware local maps, Technical implementation plan, BSP leaf and polygon collections, Engine research, Win32 build and CTest evidence (+3 more)

### Community 13 - "hud_layout.cpp"
Cohesion: 0.14
Nodes (25): argb(), arrow_at(), arrow_pixel(), arrow_texture_pixel(), bezel_at(), bezel_pixel(), destination_pin_at(), destination_pin_texture_pixel() (+17 more)

### Community 14 - "World-aligned tiled HUD runtime evidence"
Cohesion: 0.40
Nodes (5): ARGB4444 ordered dithering fallback, HUD area filter and antialiasing, World-aligned tiled HUD runtime evidence, Union HUD runtime verification, Union tiled HUD probe

### Community 15 - "union_hud_probe.cpp"
Cohesion: 0.08
Nodes (33): begin_union_hud_load(), renderer_surface_lost(), clear_zoom_notice(), Clock, CompassLabels, all, none, north_only (+25 more)

### Community 16 - "Pinned Gothic API"
Cohesion: 0.50
Nodes (3): Pinned Gothic API, GothicMinimap build target, map_preview static library

### Community 17 - "Union paired flat and textured BMP probe"
Cohesion: 0.67
Nodes (3): Union paired BMP runtime verification, Union flat BMP probe, Union paired flat and textured BMP probe

### Community 39 - "redraw_terrain"
Cohesion: 0.13
Nodes (26): exploration_enabled(), attach_panel(), hud_dimensions(), hud_terrain_radius(), HudFormat, dithered, full_color, layered (+18 more)

### Community 40 - "world_map_autorun.cpp"
Cohesion: 0.06
Nodes (37): AutorunInput, can_run(), configure_hooks(), continue_running(), feet_position(), gameplay_available(), hold_world_map_enter(), InputState (+29 more)

### Community 41 - "MapNpc"
Cohesion: 0.11
Nodes (17): MapNpc, approximate, attacks, attitude, base_damage, can_talk, guild, has_weapon (+9 more)

### Community 42 - "map_installation_fingerprint"
Cohesion: 0.29
Nodes (5): map_installation_fingerprint(), slot_path(), TileFingerprint, value, pin_world_identity()

### Community 43 - "Vec3"
Cohesion: 0.29
Nodes (13): span, advance_world_map_route(), world_map_remaining_distance(), world_map_route_distance(), world_map_route_head(), world_map_segment_fraction(), world_map_segment_point(), world_map_walk_arrived() (+5 more)

### Community 44 - "Archive"
Cohesion: 0.14
Nodes (11): HudTilePixels, map_tile_checksum(), Archive, assets_, current_details_, header_, input_, output_ (+3 more)

### Community 45 - "zoom_keys.cpp"
Cohesion: 0.13
Nodes (27): read_exploration_radius(), reset_settings_menu_scroll(), zCMenu, adjust_exploration_radius(), adjust_language(), Binding, default_index, label_item (+19 more)

### Community 46 - "Preview"
Cohesion: 0.09
Nodes (15): Preview::bmp(), Preview::overlay_pixels(), Preview, detail_size, floor_, height_, interior_above_floor, interior_below_floor (+7 more)

### Community 47 - "MapNpcId"
Cohesion: 0.26
Nodes (12): MapNpcId, instance, token, find_portrait_npc(), inspect_appearance(), log_portrait_status(), model_asset(), npc_model() (+4 more)

### Community 48 - "AtlasDisk"
Cohesion: 0.09
Nodes (18): AtlasDisk, changed_, generation_, mutex_, pending_, result_, stopped_, thread_ (+10 more)

### Community 49 - "preview.cpp"
Cohesion: 0.21
Nodes (7): palette(), edge(), finite(), MapVertex, position, uv, slope_shade()

### Community 50 - "map/exploration.cpp"
Cohesion: 0.08
Nodes (24): cell_at(), ExplorationFogTile::has_feather(), exploration_bit(), exploration_radius_meters(), ExplorationBand, bottom, spans, top (+16 more)

### Community 51 - "InteriorTileCapture"
Cohesion: 0.22
Nodes (7): interior_stamp(), InteriorTileEntry, pixels, stamp, InteriorTileStamp, cells, hash

### Community 52 - "interior_map.cpp"
Cohesion: 0.16
Nodes (18): advance_enclosed_geometry(), begin_plan(), Clock, collect_interior_waypoints(), confirm_floor_change(), confirm_mode(), different_floor(), focus_world_interior() (+10 more)

### Community 53 - "TerrainTile"
Cohesion: 0.20
Nodes (10): TerrainTile, arrived, decorations, decorations_arrived, decorations_ready, detail_arrived, detail_ready, detailed_decorations (+2 more)

### Community 54 - "world_map_npcs.cpp"
Cohesion: 0.23
Nodes (14): Attitude, attitude_to_hero(), copy_position(), engine_activation_position(), filter_option(), map_attitude(), read_attitude_scripts(), refresh_map_npcs() (+6 more)

### Community 55 - "Capture"
Cohesion: 0.14
Nodes (14): Capture, decoded, detailed, faces, flat, forward, frames, leaf_index (+6 more)

### Community 56 - "DetailHeader"
Cohesion: 0.25
Nodes (8): DetailHeader, assets, checksum, level, revision, version, x, z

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

### Community 61 - "world_map_portrait.cpp"
Cohesion: 0.18
Nodes (13): DetachedModel, exact_portrait(), has_compiled_visual(), load_detached_npc_model(), map_npc_portrait_key(), portrait_pixels(), release_map_npc_portrait_texture(), ReleaseVisual (+5 more)

### Community 62 - "OceanCrop"
Cohesion: 0.07
Nodes (25): cropped_level(), Edges, east, north, south, west, OceanCrop, budget (+17 more)

### Community 63 - "MapRect"
Cohesion: 0.04
Nodes (51): ControlsLayout, button, column_gap, input_width, line_height, padding, panel, section_gap (+43 more)

### Community 64 - "engine/exploration.cpp"
Cohesion: 0.09
Nodes (30): begin_exploration_save_load(), browse_exploration(), configure_hooks(), CopyToCurrent, current_tiles(), exploration_bands(), exploration_fades(), exploration_fog_tile() (+22 more)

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
Cohesion: 0.23
Nodes (9): fingerprint_polygon(), is_baked_canopy_backface(), map_polygon(), PolygonSurface, bounds, have_uv, points, read_polygon_surface() (+1 more)

### Community 69 - "MapNpc"
Cohesion: 0.11
Nodes (34): exploration_visible(), add_pin_at(), reset_world_map_autorun(), set_world_map_autorun_input_enabled(), can_route_to_pin(), choose_search_result(), click_items(), click_map() (+26 more)

### Community 70 - "texture_for"
Cohesion: 0.23
Nodes (7): texture_for(), invisible_ocean_helper(), classic_face(), compiled_texture_name(), compiled_world_texture_name(), read_compiled_world_texture(), read_world_texture()

### Community 72 - "HudTiming"
Cohesion: 0.17
Nodes (10): HudTiming, capture, compose, latency, since, texture, Timing, count (+2 more)

### Community 73 - "ExplorationFade"
Cohesion: 0.40
Nodes (4): ExplorationFade, bands, start, tiles

### Community 74 - "zCTexture"
Cohesion: 0.27
Nodes (7): upload_world_map_argb(), draw_item_icon(), upload_item_icons(), map_pins::upload_art(), upload_map_npc_marker(), upload_map_art(), upload_search_icon()

### Community 75 - "Vec3"
Cohesion: 0.23
Nodes (7): world_map_interior_feet(), set_route(), update_navigation(), Vec3, x, y, z

### Community 76 - "ItemSearch"
Cohesion: 0.11
Nodes (16): ItemSearch, categories, counts, dirty, first, grouped_scale, groups, hits (+8 more)

### Community 78 - "item_search.hpp"
Cohesion: 0.18
Nodes (5): item_key(), plant_instance(), npc_marker_position(), npc_route_target_moved(), npc_search_key()

### Community 81 - "world_map_is_open"
Cohesion: 0.15
Nodes (7): HudDimensions, height, texture_size, width, MinimapView, RamView, world_map_is_open()

### Community 82 - "interior_plan.hpp"
Cohesion: 0.19
Nodes (3): InteriorPlan, normalize_cached_background(), interior_overlay_argb()

### Community 83 - "read_pointer"
Cohesion: 0.13
Nodes (23): click_pins(), confirm_pin_dialog(), destination_custom_pin(), DestinationClick, pin, pixel, tick, draw_custom_pins() (+15 more)

### Community 84 - "HudRowFilter"
Cohesion: 0.21
Nodes (7): HudRowFilter, rows, source_rows, TileTap, local, tile, weight

### Community 85 - "update_union_hud_probe"
Cohesion: 0.08
Nodes (28): update_union_hud_probe(), DecorationTilePixels, floor_at_time(), FloorTile, current, detail, detail_arrived, detail_ready (+20 more)

### Community 86 - "Texture"
Cohesion: 0.15
Nodes (10): Texture::fully_transparent(), Texel, alpha, color, Texture, height_, max_mip_side, max_side (+2 more)

### Community 88 - "CachedPortrait"
Cohesion: 0.18
Nodes (10): CachedPortrait, appearance, has_model, pixels, CreatureAppearance, details, instance, PortraitAppearance (+2 more)

### Community 89 - "language.cpp"
Cohesion: 0.13
Nodes (14): catalog(), cycle(), display_name(), encode(), field(), identify(), initialize(), Language (+6 more)

### Community 91 - "ItemKind"
Cohesion: 0.13
Nodes (13): ItemKind, ammo, armor, chest, document, food, jewelry, other (+5 more)

### Community 93 - "Region"
Cohesion: 0.12
Nodes (15): AtlasCapture, capture, models, terrain_done, PendingPage, image, region, map_window() (+7 more)

### Community 94 - "world_map_disk.cpp"
Cohesion: 0.14
Nodes (21): cache_portrait(), discard_atlas_disk_work(), discard_visited_atlas(), Header, assets, revision, slots, version (+13 more)

### Community 95 - "Command"
Cohesion: 0.10
Nodes (20): AtlasDiskOperation, discard, open, publish, read, read_detail, write, write_detail (+12 more)

### Community 96 - "Row"
Cohesion: 0.18
Nodes (10): Row, control, heading, heading_height, height, label, label_height, start (+2 more)

### Community 97 - "WorldMapInterior"
Cohesion: 0.13
Nodes (8): Column, first, floors, WorldMapInterior, columns_, direction_, next_, pending_

### Community 99 - "hud.cpp"
Cohesion: 0.21
Nodes (13): can_draw(), clear_minimap_page(), copy_vector(), draw_map(), draw_minimap_hud(), draw_square(), oCGame, release() (+5 more)

### Community 100 - "NpcSearch"
Cohesion: 0.14
Nodes (14): NpcSearch, confirm, dirty, first, hits, length, open, selected (+6 more)

### Community 102 - "settings_menu_scroll.cpp"
Cohesion: 0.30
Nodes (10): cursor_position(), drag_to(), font_height(), keep_selection_visible(), measure(), move_y(), render_settings_menu(), sample_scrollbar_colors() (+2 more)

### Community 103 - "MinimapRouteLayer"
Cohesion: 0.14
Nodes (12): MinimapRouteLayer, coverage, fog_revision, half, offset, pixels, projection, retry (+4 more)

### Community 104 - "plugin.cpp"
Cohesion: 0.13
Nodes (18): begin_minimap_load(), end_minimap_load(), invalidate(), minimap_is_loading(), reset_minimap_capture(), set_flat_minimap(), captures_map(), configure_hooks() (+10 more)

### Community 105 - "world_map.cpp"
Cohesion: 0.07
Nodes (58): world_map_interior_plan(), AtlasKey, AtlasTile, fade_start, last_seen, pixels, retry_upload, texture (+50 more)

### Community 106 - "CachedHudTile"
Cohesion: 0.23
Nodes (11): CachedHudTile, geometry, tile, HudTile, key, pixels, read_tile(), save_disk_tile() (+3 more)

### Community 107 - "WorldMapInteriorTileRequest"
Cohesion: 0.16
Nodes (11): WorldInteriorCapture, bsp_done, capture, models, request, set_world_map_interior_overview(), WorldMapInteriorTileRequest, detail_level (+3 more)

### Community 108 - "world_map_interior.cpp"
Cohesion: 0.23
Nodes (5): EnclosedFloorSurvey::project_batch(), EnclosedFloorSurvey::rasterize_batch(), interior_overview_level(), interior_overview_page(), write_interior_overview_patch()

### Community 109 - "world_map_pins.hpp"
Cohesion: 0.10
Nodes (20): follow(), NpcLink, session, symbol, unique, Pin, description, floor (+12 more)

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
Cohesion: 0.25
Nodes (7): InteriorTileCapture, bsp_done, capture, keys, models, snapshot, stamp

### Community 116 - "time_point"
Cohesion: 0.22
Nodes (6): InteriorTileCache, overlaps(), overlaps_leaf(), prepare_world_interior(), step_tile(), update_interior_tiles()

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
Cohesion: 0.13
Nodes (26): hud_distance_to_tile(), hud_fade_weight(), hud_filter_axis(), hud_filter_pixel(), hud_filter_radius(), hud_mix_overlay(), hud_mix_rgb(), hud_tile_at() (+18 more)

### Community 122 - "TileLayers"
Cohesion: 0.07
Nodes (27): InteriorMapSnapshot, active, complete, layer, plan, InteriorPlan, oCNpc, oCWorld (+19 more)

### Community 123 - "WorldMapTileId"
Cohesion: 0.13
Nodes (12): AtlasSchedule, leaves_, ready_, remaining_, AtlasWork, cost_, finished_, total_ (+4 more)

### Community 125 - "ColorSample"
Cohesion: 0.17
Nodes (9): ColorSample, b, g, r, weight, ScrollbarColors, edge, thumb (+1 more)

### Community 126 - "World"
Cohesion: 0.15
Nodes (13): read(), Registry, snapshot(), World, bounds, center, extra_levels, level (+5 more)

### Community 127 - "bsp_capture.cpp"
Cohesion: 0.12
Nodes (3): Clock, is_world_save(), read_world_geometry()

### Community 130 - "route_stroke.hpp"
Cohesion: 0.21
Nodes (9): clip_route_pixel_to_circle(), route_coverage_argb(), route_line_position(), RouteCoverage, core, outline, RouteLinePosition, head (+1 more)

### Community 131 - "NpcAttitudeScripts"
Cohesion: 0.15
Nodes (12): NpcAttitudeScripts, addon_world, attack_state, bandit_armor, current_level, has_bandit_disguise, ignores_armor, ignores_fake_guild (+4 more)

### Community 132 - "Point"
Cohesion: 0.12
Nodes (29): diamond(), draw_arrow(), draw_destination_pin(), draw_pin_icon(), draw_pin_sprite(), draw_route(), draw_terrain_tile(), draw_triangle() (+21 more)

### Community 133 - "skin_positions"
Cohesion: 0.15
Nodes (11): Face, color, points, texture, Portrait, bottom, faces, left (+3 more)

### Community 135 - "DiskTileBatch"
Cohesion: 0.32
Nodes (4): DiskTileBatch, read_ms, tiles, take_disk_tiles()

### Community 136 - "ram_counter.cpp"
Cohesion: 0.28
Nodes (3): bettermap_live_bytes(), operator delete(), operator new()

### Community 140 - ".add_mesh"
Cohesion: 0.18
Nodes (5): portrait_texture(), skin_positions(), skin_texture_state(), standing_animation(), standing_bones()

### Community 143 - "main"
Cohesion: 0.13
Nodes (13): stop_tile_disk_cache(), stop_atlas_disk(), await_atlas(), check(), main(), restore(), system_path(), TestInstallation (+5 more)

### Community 144 - "tile_disk_cache.cpp"
Cohesion: 0.31
Nodes (6): Clock, staged_volume(), volume_header(), volume_name(), VolumeHeader, WorkshopSources

### Community 147 - "copy_vector"
Cohesion: 0.32
Nodes (6): capture_minimap_frame(), capture_union_bmp_once(), copy_vector(), update(), write_preview(), set_minimap_page()

### Community 149 - "world_map_items.cpp"
Cohesion: 0.08
Nodes (30): instructions(), item_name(), literal_string(), symbol_at(), classify(), dig_site(), dig_site_is_buried(), distance_to() (+22 more)

### Community 158 - "TileHeader"
Cohesion: 0.25
Nodes (7): TileHeader, checksum, format_id, geometry, world, x, z

### Community 159 - ".HandleEvent"
Cohesion: 0.33
Nodes (5): AtlasView, move_item_selection(), toggle_npc_search(), type_map_key(), type_npc_search_key()

### Community 163 - "HudDial"
Cohesion: 0.31
Nodes (6): arrow_screen_size(), hud_bezel_argb4444(), hud_rgb555(), hud_terrain_argb1555(), HudDial, scale

### Community 166 - "MapNpcService"
Cohesion: 0.33
Nodes (6): MapNpcService, kind, label, MapNpcServiceKind, trade, training

### Community 167 - "TileKey"
Cohesion: 0.13
Nodes (13): needs_union_hud_decorations(), needs_union_hud_detail(), FogView, fade_time, first, last, revision, HudTileBounds (+5 more)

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

### Community 179 - "Pixels"
Cohesion: 0.15
Nodes (9): CreaturePortrait, ambiguous, model_asset, pixels, Pixels, argb, end_column, first_column (+1 more)

### Community 182 - ".Blit"
Cohesion: 0.19
Nodes (33): bottom_map_button_row(), controls_layout(), draw_checkbox(), draw_controls(), draw_interior_button(), draw_item_search(), draw_item_tooltip(), draw_map_panel() (+25 more)

### Community 183 - "Triangle"
Cohesion: 0.29
Nodes (7): Triangle, a, b, c, cursor, first, last

### Community 184 - "Read"
Cohesion: 0.29
Nodes (6): Read, keys, serial, side, world, request_disk_tiles()

### Community 186 - "WorldMapRoute"
Cohesion: 0.24
Nodes (7): oCNpc, oCWorld, WorldMapRoute, first_nonwalking_point, npc_target, points, reaches_pin

### Community 187 - "DecorationCapture"
Cohesion: 0.25
Nodes (7): DecorationCapture, capture, complete, key, models, models_done, pixels

### Community 189 - "DllMain"
Cohesion: 0.25
Nodes (3): system_path(), DllMain(), read_stage()

### Community 191 - "Sample"
Cohesion: 0.40
Nodes (5): Sample, key, position, queued, y

### Community 194 - "ItemGroup"
Cohesion: 0.40
Nodes (4): ItemGroup, center, count, index

### Community 195 - "cstdint"
Cohesion: 0.25
Nodes (3): Run, argb, count

### Community 196 - "NpcLocation"
Cohesion: 0.50
Nodes (3): NpcLocation, routine, spawn

### Community 197 - "cstring"
Cohesion: 0.25
Nodes (6): sun_blocker(), sun_blocker_name(), inspect(), Instruction, op, value

### Community 199 - "Candidate"
Cohesion: 0.50
Nodes (4): Candidate, cached, geometry, region

### Community 200 - "HudPinPlacement"
Cohesion: 0.40
Nodes (5): hud_pin_placement(), HudPinPlacement, edge_weight, outward, tip

### Community 203 - "NpcDestination"
Cohesion: 0.50
Nodes (4): NpcDestination, id, routed_approximate, routed_position

### Community 236 - "LegacyKey"
Cohesion: 0.67
Nodes (3): LegacyKey, code, name

## Knowledge Gaps
- **823 isolated node(s):** `pixels`, `texture`, `last_seen`, `retry_upload`, `fade_start` (+818 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1142 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **108 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `Vec3` to `GroundItem`, `EnclosedFloorSurvey`, `world_map_route.cpp`, `InteriorPlan`, `.add_mesh`, `hud_layout.cpp`, `copy_vector`, `world_map_items.cpp`, `redraw_terrain`, `world_map_autorun.cpp`, `MapNpc`, `Vec3`, `preview.cpp`, `interior_map.cpp`, `world_map_npcs.cpp`, `Capture`, `Triangle`, `WorldMapRoute`, `OceanCrop`, `.column`, `engine/exploration.cpp`, `Sample`, `TerrainRequest`, `WorldInteriorSurvey`, `NpcLocation`, `NpcDestination`, `item_search.hpp`, `interior_plan.hpp`, `read_pointer`, `update_union_hud_probe`, `Region`, `WorldMapInterior`, `hud.cpp`, `world_map.cpp`, `WorldMapInteriorTileRequest`, `world_map_interior.cpp`, `time_point`, `main`?**
  _High betweenness centrality (0.119) - this node is a cross-community bridge._
- **Are the 93 inferred relationships involving `main()` (e.g. with `sun_blocker_name()` and `cropped_level()`) actually correct?**
  _`main()` has 93 INFERRED edges - model-reasoned connections that need verification._
- **What connects `pixels`, `texture`, `last_seen` to the rest of the system?**
  _823 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `TileModels` be split into smaller, more focused modules?**
  _Cohesion score 0.08831908831908832 - nodes in this community are weakly interconnected._
- **Why does `main()` connect `main` to `route_stroke.hpp`, `WorldMapPyramid`, `.Blit`, `InteriorPlan`, `hud_layout.cpp`, `HudDial`, `WorldMapLod`, `Vec3`, `WorldMapCamera`, `map/exploration.cpp`, `OceanCrop`, `MapRect`, `ItemGroup`, `cstring`, `HudPinPlacement`, `item_search.hpp`, `interior_plan.hpp`, `ItemKind`, `Region`, `world_map_interior.cpp`, `texture.cpp`, `WorldMapTileId`, `bsp_capture.cpp`?**
  _High betweenness centrality (0.050) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `log_line()` (e.g. with `begin_union_hud_load()` and `capture_minimap_frame()`) actually correct?**
  _`log_line()` has 59 INFERRED edges - model-reasoned connections that need verification._
- **Should `GroundItem` be split into smaller, more focused modules?**
  _Cohesion score 0.13333333333333333 - nodes in this community are weakly interconnected._