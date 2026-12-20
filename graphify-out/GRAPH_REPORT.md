# Graph Report - Gothic Minimap - union plugin  (2026-12-20)

## Corpus Check
- 96 files · ~151,807 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 10 file(s) not represented in the graph (top: .bat 4, (none) 1, .vm 1)

## Summary
- 2595 nodes · 5885 edges · 239 communities (130 shown, 109 thin omitted)
- Extraction: 90% EXTRACTED · 10% INFERRED · 0% AMBIGUOUS · INFERRED: 594 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `9d1fdb2b`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- TileModels
- GroundItem
- InteriorOverviewPage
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
- world_map_portrait.cpp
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
- ExplorationFogTile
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
- union_hud_probe.cpp
- InteriorTileCapture
- ItemSearch
- hud.cpp
- NpcAttitudeScripts
- interior_plan.hpp
- read_pointer
- HudRowFilter
- FloorTile
- Texture
- Capture
- language.cpp
- map/exploration.cpp
- Region
- world_map_disk.cpp
- Command
- Row
- WorldMapInterior
- engine_activation_position
- PolygonSurface
- settings_menu_scroll.cpp
- MinimapRouteLayer
- plugin.cpp
- redraw_terrain
- AtlasDiskOperation
- TileDiskCache
- invalidate
- Pin
- TileValidation
- ram_overlay.hpp
- InventoryBehavior
- ExplorationFade
- time_point
- TileValidation
- upload_world_map_argb
- texture.cpp
- main
- TileLayers
- WorldMapTileId
- ColorSample
- World
- map_preview_tests.cpp
- route_stroke.hpp
- map_script.hpp
- Point
- skin_positions
- generate-pin-art.py
- HudDimensions
- ram_counter.cpp
- ItemFields
- tile_disk_cache_tests.cpp
- DllMain
- bsp_capture.cpp
- world_map_items.cpp
- TileHeader
- CombatScriptInfo
- Binding
- map_window
- FogView
- WorldMapLod
- ItemSource
- BetterMap on Steam Workshop
- WorldMapCamera
- tile_disk_cache.hpp
- hud.hpp
- PendingPage
- .Blit
- Triangle
- world_map_items.hpp
- WorldMapRoute
- NpcSearch
- MapNpcAttack
- WorldMapInterior
- windows
- tile_disk_cache.cpp
- Candidate
- HudLayout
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
6. `MapNpc` - 53 edges
7. `span` - 50 edges
8. `MapRect` - 49 edges
9. `TileKey` - 48 edges
10. `Rgb` - 47 edges

## Surprising Connections (you probably didn't know these)
- `main()` --calls--> `interior_overlay_argb()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/world_map_interior.hpp
- `main()` --calls--> `hud_filter_radius()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/hud_tile.hpp
- `main()` --calls--> `hud_world_radius()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/hud_tile.hpp
- `main()` --calls--> `hud_zoom_after_hold()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/hud_tile.hpp
- `main()` --calls--> `legacy_hud_zoom_percent()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/hud_tile.hpp

## Import Cycles
- None detected.

## Communities (239 total, 109 thin omitted)

### Community 0 - "TileModels"
Cohesion: 0.09
Nodes (17): TileModels, excluded, face, front_facing_canopy, leaf_index, node_index, node_visual_id, prop_base (+9 more)

### Community 1 - "GroundItem"
Cohesion: 0.09
Nodes (14): GroundItem, amount, empty_site, instance, key, kind, locked, meters (+6 more)

### Community 2 - "InteriorOverviewPage"
Cohesion: 0.15
Nodes (11): InteriorOverview, level, pages, revisions, InteriorOverviewPage, dirty, has_floor, next_upload (+3 more)

### Community 3 - "EnclosedFloorSurvey"
Cohesion: 0.07
Nodes (15): EnclosedFloorSurvey::take_plan(), EnclosedFloorSurvey, columns_, floor_count_, next_, next_column_, origin_, pending_ (+7 more)

### Community 4 - "WorldMapPyramid"
Cohesion: 0.11
Nodes (16): LiveMap, camera, enclosed, id, interior, pyramid, title, world_map_pyramid() (+8 more)

### Community 5 - "world_map_route.cpp"
Cohesion: 0.19
Nodes (19): can_walk_connector(), closest_waypoints(), copy_position(), find_route(), find_world_map_floor_route(), find_world_map_item_route(), find_world_map_npc_route(), find_world_map_route() (+11 more)

### Community 6 - "common.ps1"
Cohesion: 0.14
Nodes (11): Get-GameCandidates(), Get-RegistryValue(), Get-SteamLibraries(), Invoke-Tool(), Publish-StagedFile(), Resolve-GameRoot(), Test-UnionGame(), Assert-NoOtherMapPlugin() (+3 more)

### Community 7 - ".Blit"
Cohesion: 0.16
Nodes (12): draw_compass_labels(), draw_hud_quad(), draw_navigation_pin(), draw_player_arrow(), draw_square_fallback(), hud_depth(), hud_vertex(), navigation_pin_size() (+4 more)

### Community 8 - "InteriorPlan"
Cohesion: 0.08
Nodes (16): InteriorPlan, center_, default_reach, floors_, grid_center_, half_, InteriorPlan::InteriorPlan(), max_step (+8 more)

### Community 9 - "log_line"
Cohesion: 0.10
Nodes (25): log_line(), begin_union_hud_load(), end_union_hud_load(), begin_exploration_save_load(), configure_hooks(), install_exploration_hooks(), remove_exploration_hooks(), reset_exploration() (+17 more)

### Community 10 - "ItemPlacement"
Cohesion: 0.25
Nodes (5): ItemPlacement, dont_render, hidden, item, y

### Community 11 - "world_map.cpp"
Cohesion: 0.09
Nodes (55): browse_exploration(), world_map_interior_plan(), AtlasKey, reset_world_map_autorun(), set_world_map_autorun_input_enabled(), baseline_level(), can_open_map(), choose_search_result() (+47 more)

### Community 12 - "Gothic Minimap"
Cohesion: 0.13
Nodes (11): Compatibility diagnostics, Geometry proof, Standalone geometry proof, Floor-aware local maps, Technical implementation plan, BSP leaf and polygon collections, Engine research, Win32 build and CTest evidence (+3 more)

### Community 13 - "hud_layout.cpp"
Cohesion: 0.10
Nodes (32): arrow_screen_size(), argb(), arrow_at(), arrow_pixel(), arrow_texture_pixel(), bezel_at(), bezel_pixel(), destination_pin_at() (+24 more)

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
Cohesion: 0.10
Nodes (16): world_map_interior_epoch(), WorldInteriorSurvey, enclosed, enclosed_geometry_done, epoch, feet, floor_change, focused_floor (+8 more)

### Community 40 - "world_map_autorun.cpp"
Cohesion: 0.06
Nodes (37): AutorunInput, can_run(), configure_hooks(), continue_running(), feet_position(), gameplay_available(), hold_world_map_enter(), InputState (+29 more)

### Community 41 - "MapNpc"
Cohesion: 0.07
Nodes (25): MapNpc, approximate, attacks, attitude, base_damage, can_talk, dexterity, guild (+17 more)

### Community 42 - "world_map_disk.cpp"
Cohesion: 0.24
Nodes (14): stop_tile_disk_cache(), discard_atlas_disk_work(), discard_visited_atlas(), open_atlas_archive(), open_visited_atlas(), publish_atlas_archive(), read_atlas_detail(), read_atlas_tiles() (+6 more)

### Community 43 - "Vec3"
Cohesion: 0.25
Nodes (17): span, Vec3, x, y, z, advance_world_map_route(), world_map_remaining_distance(), world_map_route_distance() (+9 more)

### Community 44 - "Archive"
Cohesion: 0.14
Nodes (11): HudTilePixels, map_tile_checksum(), Archive, assets_, current_details_, header_, input_, output_ (+3 more)

### Community 45 - "zoom_keys.cpp"
Cohesion: 0.17
Nodes (21): read_exploration_radius(), reset_settings_menu_scroll(), zCMenu, adjust_exploration_radius(), adjust_language(), check_activation_key_released(), configure_hook(), consume_menu_key() (+13 more)

### Community 46 - "Preview"
Cohesion: 0.09
Nodes (15): Preview::bmp(), Preview::overlay_pixels(), Preview, detail_size, floor_, height_, interior_above_floor, interior_below_floor (+7 more)

### Community 47 - "world_map_portrait.cpp"
Cohesion: 0.05
Nodes (58): NpcDestination, id, routed_approximate, routed_position, MapNpcId, instance, token, CachedPortrait (+50 more)

### Community 48 - "AtlasDisk"
Cohesion: 0.09
Nodes (18): AtlasDisk, changed_, generation_, mutex_, pending_, result_, stopped_, thread_ (+10 more)

### Community 49 - "preview.cpp"
Cohesion: 0.24
Nodes (6): edge(), finite(), MapVertex, position, uv, slope_shade()

### Community 50 - "map/exploration.cpp"
Cohesion: 0.12
Nodes (16): current_tiles(), exploration_bands(), exploration_tiles(), exploration_bit(), exploration_radius_meters(), ExplorationBand, bottom, spans (+8 more)

### Community 51 - "InteriorTileCapture"
Cohesion: 0.13
Nodes (12): interior_stamp(), InteriorTileEntry, pixels, stamp, InteriorTileStamp, cells, hash, PolygonStamp (+4 more)

### Community 52 - "interior_map.cpp"
Cohesion: 0.13
Nodes (20): advance_enclosed_geometry(), begin_plan(), Clock, collect_interior_waypoints(), confirm_floor_change(), confirm_mode(), different_floor(), focus_world_interior() (+12 more)

### Community 53 - "InteriorMapSnapshot"
Cohesion: 0.18
Nodes (9): InteriorMapSnapshot, active, complete, layer, plan, InteriorPlan, oCNpc, oCWorld (+1 more)

### Community 54 - "world_map_npcs.cpp"
Cohesion: 0.24
Nodes (13): Attitude, attitude_to_hero(), filter_option(), map_attitude(), map_npc_marker_fraction(), map_npc_services(), read_attitude_scripts(), read_combat_script_info() (+5 more)

### Community 55 - "engine/world_map.hpp"
Cohesion: 0.12
Nodes (13): oCWorld, WorldMapNavigation, custom_pin, destination, npc, remaining, route_head, route_revision (+5 more)

### Community 56 - "InteriorTile"
Cohesion: 0.08
Nodes (25): AtlasTile, fade_start, last_seen, pixels, retry_upload, texture, center_of(), draw_exploration_fog() (+17 more)

### Community 57 - "map_installation_fingerprint"
Cohesion: 0.33
Nodes (3): map_installation_fingerprint(), TileFingerprint, value

### Community 58 - "TextureFormat"
Cohesion: 0.14
Nodes (14): TextureFormat, abgr8, argb1555, argb4444, argb8, bgr8, bgra8, dxt1 (+6 more)

### Community 59 - "ItemKind"
Cohesion: 0.15
Nodes (13): ItemKind, ammo, armor, chest, document, food, jewelry, other (+5 more)

### Community 60 - "npc_services.hpp"
Cohesion: 0.08
Nodes (45): available(), calls_teaching(), checks_unlearned(), Code, evaluate(), evaluate_guard(), Function, code (+37 more)

### Community 61 - "ExplorationFogTile"
Cohesion: 0.15
Nodes (8): FogTexture, fog, ready, texture, ExplorationFogTile::has_feather(), ExplorationFogTile, side, weights

### Community 62 - "OceanCrop"
Cohesion: 0.07
Nodes (26): cropped_level(), Edges, east, north, south, west, OceanCrop, budget (+18 more)

### Community 63 - "MapRect"
Cohesion: 0.04
Nodes (49): ControlsLayout, button, column_gap, input_width, line_height, padding, panel, section_gap (+41 more)

### Community 64 - "engine/exploration.cpp"
Cohesion: 0.17
Nodes (15): CopyToCurrent, exploration_fog_tile(), exploration_revision(), on_copy_to_current(), on_save(), Save, save_fingerprint(), save_stamp() (+7 more)

### Community 65 - "Layout"
Cohesion: 0.09
Nodes (15): draw_scrollbar(), Layout, back, back_y, bar_left, bar_width, bottom, count (+7 more)

### Community 66 - "TerrainRequest"
Cohesion: 0.06
Nodes (35): compose_terrain(), compose_terrain_frame(), elapsed_ms(), terrain_mask(), TerrainFrame, capacity, compose_ms, composed (+27 more)

### Community 67 - "DecorationCapture"
Cohesion: 0.29
Nodes (7): DecorationCapture, capture, complete, key, models, models_done, pixels

### Community 68 - ".add"
Cohesion: 0.30
Nodes (7): fingerprint_polygon(), is_baked_canopy_backface(), map_polygon(), read_polygon_surface(), step(), sun_blocker(), sun_blocker_name()

### Community 69 - "draw_npc_tooltip"
Cohesion: 0.10
Nodes (31): exploration_visible(), draw_minimap_pins(), add_pin_at(), can_route_to_pin(), destination_pin_contains(), displayed_npc(), displayed_npcs(), draw_npc_service_icon() (+23 more)

### Community 70 - "texture_for"
Cohesion: 0.33
Nodes (7): texture_for(), sample_scrollbar_colors(), invisible_ocean_helper(), compiled_texture_name(), compiled_world_texture_name(), read_compiled_world_texture(), read_world_texture()

### Community 72 - "HudTiming"
Cohesion: 0.17
Nodes (10): HudTiming, capture, compose, latency, since, texture, Timing, count (+2 more)

### Community 73 - ".HandleEvent"
Cohesion: 0.29
Nodes (6): AtlasView, confirm_pin_dialog(), move_item_selection(), toggle_npc_search(), type_map_key(), type_npc_search_key()

### Community 74 - "union_hud_probe.cpp"
Cohesion: 0.10
Nodes (36): update_union_hud_probe(), set_exploration_animations(), set_exploration_enabled(), set_exploration_radius(), renderer_surface_lost(), clear_zoom_notice(), Clock, DecorationTilePixels (+28 more)

### Community 75 - "InteriorTileCapture"
Cohesion: 0.17
Nodes (9): draw_model_surface(), InteriorTileCapture, bsp_done, capture, keys, models, snapshot, stamp (+1 more)

### Community 76 - "ItemSearch"
Cohesion: 0.09
Nodes (20): ItemGroup, center, count, index, ItemSearch, categories, counts, dirty (+12 more)

### Community 78 - "hud.cpp"
Cohesion: 0.27
Nodes (11): can_draw(), clear_minimap_page(), copy_vector(), draw_map(), draw_minimap_hud(), draw_square(), release(), release_minimap_hud() (+3 more)

### Community 81 - "NpcAttitudeScripts"
Cohesion: 0.15
Nodes (12): NpcAttitudeScripts, addon_world, attack_state, bandit_armor, current_level, has_bandit_disguise, ignores_armor, ignores_fake_guild (+4 more)

### Community 82 - "interior_plan.hpp"
Cohesion: 0.14
Nodes (6): Run, argb, count, InteriorPlan, normalize_cached_background(), interior_overlay_argb()

### Community 83 - "read_pointer"
Cohesion: 0.10
Nodes (29): append_npc_combat(), click_items(), click_map(), click_pins(), destination_custom_pin(), DestinationClick, pin, pixel (+21 more)

### Community 84 - "HudRowFilter"
Cohesion: 0.31
Nodes (3): HudRowFilter, rows, source_rows

### Community 85 - "FloorTile"
Cohesion: 0.07
Nodes (29): floor_at_time(), FloorTile, current, detail, detail_arrived, detail_ready, previous, previous_detail (+21 more)

### Community 86 - "Texture"
Cohesion: 0.16
Nodes (10): Texture::fully_transparent(), Texel, alpha, color, Texture, height_, max_mip_side, max_side (+2 more)

### Community 88 - "Capture"
Cohesion: 0.08
Nodes (25): Capture, decoded, detailed, faces, flat, forward, frames, leaf_index (+17 more)

### Community 89 - "language.cpp"
Cohesion: 0.15
Nodes (14): catalog(), cycle(), display_name(), encode(), field(), identify(), initialize(), Language (+6 more)

### Community 91 - "map/exploration.cpp"
Cohesion: 0.30
Nodes (7): cell_at(), is_explored(), read_exploration(), read_value(), valid_position(), write_exploration(), write_value()

### Community 93 - "Region"
Cohesion: 0.16
Nodes (9): AtlasCapture, capture, models, terrain_done, overlaps_leaf(), Region, radius, x (+1 more)

### Community 94 - "world_map_disk.cpp"
Cohesion: 0.14
Nodes (18): cache_portrait(), DetailHeader, assets, checksum, level, revision, version, x (+10 more)

### Community 95 - "Command"
Cohesion: 0.17
Nodes (12): Command, detail, details, operation, pixels, read_only, rebuild, requested (+4 more)

### Community 96 - "Row"
Cohesion: 0.18
Nodes (10): Row, control, heading, heading_height, height, label, label_height, start (+2 more)

### Community 97 - "WorldMapInterior"
Cohesion: 0.15
Nodes (11): needs_union_hud_decorations(), needs_union_hud_detail(), TileKey, x, z, EnclosedFloorSurvey::project_batch(), EnclosedFloorSurvey::rasterize_batch(), WorldMapInterior::WorldMapInterior() (+3 more)

### Community 99 - "engine_activation_position"
Cohesion: 0.21
Nodes (7): copy_position(), engine_activation_position(), NpcLocation, routine, spawn, routine_position(), valid_location()

### Community 100 - "PolygonSurface"
Cohesion: 0.18
Nodes (9): PolygonBounds, max_x, max_z, min_x, min_z, PolygonSurface, bounds, have_uv (+1 more)

### Community 102 - "settings_menu_scroll.cpp"
Cohesion: 0.32
Nodes (9): cursor_position(), drag_to(), font_height(), keep_selection_visible(), measure(), move_y(), render_settings_menu(), scroll_settings_menu() (+1 more)

### Community 103 - "MinimapRouteLayer"
Cohesion: 0.12
Nodes (13): InteriorTileSet, MinimapRouteLayer, coverage, fog_revision, half, offset, pixels, projection (+5 more)

### Community 104 - "plugin.cpp"
Cohesion: 0.17
Nodes (13): minimap_is_loading(), oCGame, set_flat_minimap(), captures_map(), configure_hooks(), first_call(), GameCall, on_change_level() (+5 more)

### Community 105 - "redraw_terrain"
Cohesion: 0.17
Nodes (19): exploration_enabled(), attach_panel(), hud_terrain_radius(), HudFormat, dithered, full_color, layered, square (+11 more)

### Community 106 - "AtlasDiskOperation"
Cohesion: 0.20
Nodes (8): AtlasDiskOperation, discard, open, publish, read, read_detail, write, write_detail

### Community 107 - "TileDiskCache"
Cohesion: 0.12
Nodes (10): discard_tile_disk_reads(), TileDiskCache, changed_, mutex_, pending_, ready_, serial_, stopped_ (+2 more)

### Community 108 - "invalidate"
Cohesion: 0.25
Nodes (6): begin_minimap_load(), end_minimap_load(), invalidate(), reset_minimap_capture(), LoadScope, on_done()

### Community 109 - "Pin"
Cohesion: 0.07
Nodes (29): MapNpcService, kind, label, MapNpcServiceKind, trade, training, oCNpc, oCWorld (+21 more)

### Community 110 - "TileValidation"
Cohesion: 0.18
Nodes (10): TileValidation, active, candidates, leaf_index, poly_index, polygons, read_ms, started (+2 more)

### Community 112 - "ram_overlay.hpp"
Cohesion: 0.31
Nodes (5): RamTiles, bytes, seen, update_ram_overlay(), count_atlas_pixels()

### Community 113 - "InventoryBehavior"
Cohesion: 0.50
Nodes (4): InventoryBehavior, hide, keep_position, move_left

### Community 115 - "ExplorationFade"
Cohesion: 0.29
Nodes (5): exploration_fades(), ExplorationFade, bands, start, tiles

### Community 116 - "time_point"
Cohesion: 0.30
Nodes (4): overlaps(), prepare_world_interior(), step_tile(), update_interior_tiles()

### Community 117 - "TileValidation"
Cohesion: 0.14
Nodes (8): Entry, position, texture, WorldTextureCache, budget, bytes, order, textures

### Community 118 - "upload_world_map_argb"
Cohesion: 0.36
Nodes (5): pack_argb4444(), prepare_navigation_textures(), upload_world_map_argb(), upload_item_icons(), upload_map_npc_marker()

### Community 119 - "texture.cpp"
Cohesion: 0.35
Nodes (7): Byte, expand(), little16(), mix(), rgb565(), unpack(), unpack_block()

### Community 120 - "main"
Cohesion: 0.13
Nodes (29): hud_distance_to_tile(), hud_fade_weight(), hud_filter_axis(), hud_filter_pixel(), hud_filter_radius(), hud_mix_overlay(), hud_mix_rgb(), hud_tile_at() (+21 more)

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
Cohesion: 0.10
Nodes (7): npc_marker_position(), npc_route_target_moved(), npc_search_key(), inspect(), Instruction, op, value

### Community 130 - "route_stroke.hpp"
Cohesion: 0.16
Nodes (10): clip_route_pixel_to_circle(), round_route(), route_coverage_argb(), route_line_position(), RouteCoverage, core, outline, RouteLinePosition (+2 more)

### Community 131 - "map_script.hpp"
Cohesion: 0.62
Nodes (4): instructions(), item_name(), literal_string(), symbol_at()

### Community 132 - "Point"
Cohesion: 0.11
Nodes (28): cursor_position(), diamond(), draw_arrow(), draw_destination_pin(), draw_pin_icon(), draw_pin_sprite(), draw_route(), draw_triangle() (+20 more)

### Community 133 - "skin_positions"
Cohesion: 0.11
Nodes (13): classic_face(), Face, color, points, texture, Portrait, bottom, faces (+5 more)

### Community 135 - "HudDimensions"
Cohesion: 0.17
Nodes (6): HudDimensions, height, texture_size, width, MinimapView, RamView

### Community 136 - "ram_counter.cpp"
Cohesion: 0.28
Nodes (3): bettermap_live_bytes(), operator delete(), operator new()

### Community 140 - "ItemFields"
Cohesion: 0.29
Nodes (6): ItemFields, base, category, description, flags, name

### Community 143 - "tile_disk_cache_tests.cpp"
Cohesion: 0.13
Nodes (10): await_atlas(), check(), restore(), system_path(), TestInstallation, root, source, staged (+2 more)

### Community 147 - "bsp_capture.cpp"
Cohesion: 0.29
Nodes (8): capture_minimap_frame(), capture_union_bmp_once(), Clock, copy_vector(), InteriorTileCache, update(), write_preview(), set_minimap_page()

### Community 149 - "world_map_items.cpp"
Cohesion: 0.17
Nodes (16): classify(), dig_site(), dig_site_is_buried(), distance_to(), literal(), map_item_exists(), near_waypoint(), on_ground() (+8 more)

### Community 158 - "TileHeader"
Cohesion: 0.25
Nodes (7): TileHeader, checksum, format_id, geometry, world, x, z

### Community 159 - "CombatScriptInfo"
Cohesion: 0.40
Nodes (5): CombatScriptInfo, has_immunity_marker, piercing_protection, separate_melee_protection, stock_wind_fist

### Community 163 - "Binding"
Cohesion: 0.33
Nodes (6): Binding, default_index, label_item, legacy_option, scan_code_option, value_item

### Community 166 - "map_window"
Cohesion: 0.50
Nodes (4): map_window(), TextureWindow, center, radius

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
Cohesion: 0.18
Nodes (7): for_visible_tiles(), WorldMapCamera, bounds, center, opening_focus, viewport, zoom

### Community 178 - "tile_disk_cache.hpp"
Cohesion: 0.15
Nodes (10): CachedHudTile, geometry, tile, HudTile, key, pixels, read_tile(), Write (+2 more)

### Community 180 - "PendingPage"
Cohesion: 0.67
Nodes (3): PendingPage, image, region

### Community 182 - ".Blit"
Cohesion: 0.18
Nodes (32): bottom_map_button_row(), controls_layout(), draw_checkbox(), draw_controls(), draw_interior_button(), draw_item_search(), draw_item_tooltip(), draw_map_panel() (+24 more)

### Community 183 - "Triangle"
Cohesion: 0.29
Nodes (7): Triangle, a, b, c, cursor, first, last

### Community 184 - "world_map_items.hpp"
Cohesion: 0.60
Nodes (3): oCWorld, zCRenderer, zCTexture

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
Cohesion: 0.09
Nodes (13): Column, first, floors, Sample, key, position, queued, y (+5 more)

### Community 192 - "windows"
Cohesion: 0.12
Nodes (3): system_path(), migrate_cache_directory(), DllMain()

### Community 194 - "tile_disk_cache.cpp"
Cohesion: 0.32
Nodes (8): Clock, slot_path(), staged_volume(), volume_header(), volume_name(), VolumeHeader, WorkshopSources, write_tile()

### Community 199 - "Candidate"
Cohesion: 0.50
Nodes (4): Candidate, cached, geometry, region

### Community 200 - "HudLayout"
Cohesion: 0.50
Nodes (4): hud_layout(), HudLayout, center, half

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
- **836 isolated node(s):** `pixels`, `texture`, `last_seen`, `retry_upload`, `fade_start` (+831 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1158 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **109 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `Vec3` to `GroundItem`, `EnclosedFloorSurvey`, `skin_positions`, `world_map_route.cpp`, `InteriorPlan`, `world_map.cpp`, `hud_layout.cpp`, `bsp_capture.cpp`, `world_map_items.cpp`, `map_window`, `WorldInteriorSurvey`, `world_map_autorun.cpp`, `MapNpc`, `world_map_portrait.cpp`, `preview.cpp`, `interior_map.cpp`, `world_map_npcs.cpp`, `Triangle`, `WorldMapRoute`, `OceanCrop`, `WorldMapInterior`, `engine/exploration.cpp`, `TerrainRequest`, `hud.cpp`, `interior_plan.hpp`, `read_pointer`, `Capture`, `WorldMapInterior`, `engine_activation_position`, `redraw_terrain`, `time_point`, `main`, `map_preview_tests.cpp`?**
  _High betweenness centrality (0.109) - this node is a cross-community bridge._
- **Are the 93 inferred relationships involving `main()` (e.g. with `sun_blocker_name()` and `cropped_level()`) actually correct?**
  _`main()` has 93 INFERRED edges - model-reasoned connections that need verification._
- **What connects `pixels`, `texture`, `last_seen` to the rest of the system?**
  _836 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `TileModels` be split into smaller, more focused modules?**
  _Cohesion score 0.09333333333333334 - nodes in this community are weakly interconnected._
- **Why does `Point` connect `Point` to `GroundItem`, `route_stroke.hpp`, `world_map_route.cpp`, `.Blit`, `hud_layout.cpp`, `map_window`, `WorldMapCamera`, `preview.cpp`, `.Blit`, `engine/world_map.hpp`, `InteriorTile`, `MapRect`, `draw_npc_tooltip`, `HudLayout`, `ItemSearch`, `hud.cpp`, `interior_plan.hpp`, `read_pointer`, `MinimapRouteLayer`, `Pin`, `main`, `WorldMapTileId`, `World`?**
  _High betweenness centrality (0.055) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `log_line()` (e.g. with `begin_union_hud_load()` and `capture_minimap_frame()`) actually correct?**
  _`log_line()` has 59 INFERRED edges - model-reasoned connections that need verification._
- **Should `GroundItem` be split into smaller, more focused modules?**
  _Cohesion score 0.09420289855072464 - nodes in this community are weakly interconnected._