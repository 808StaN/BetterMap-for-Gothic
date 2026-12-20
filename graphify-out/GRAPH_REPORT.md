# Graph Report - Gothic Minimap - union plugin  (2026-12-20)

## Corpus Check
- 96 files · ~153,428 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 10 file(s) not represented in the graph (top: .bat 4, (none) 1, .vm 1)

## Summary
- 2637 nodes · 5971 edges · 248 communities (130 shown, 118 thin omitted)
- Extraction: 90% EXTRACTED · 10% INFERRED · 0% AMBIGUOUS · INFERRED: 597 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `b2ee5148`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- TileModels
- GroundItem
- World
- EnclosedFloorSurvey
- WorldMapPyramid
- world_map_route.cpp
- common.ps1
- TerrainTile
- InteriorPlan
- log_line
- WorldInteriorSurvey
- world_map.cpp
- Gothic Minimap
- hud_layout.cpp
- World-aligned tiled HUD runtime evidence
- Layout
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
- CachedPortrait
- AtlasDisk
- preview.cpp
- hud.cpp
- upload_world_map_argb
- Vec3
- Run
- world_map_npcs.cpp
- engine/world_map.hpp
- InteriorTile
- map_installation_fingerprint
- Capture
- ItemKind
- npc_services.hpp
- MapNpcId
- OceanCrop
- MapRect
- engine/exploration.cpp
- settings_menu_scroll.cpp
- TerrainRequest
- Region
- PolygonSurface
- update_world_map
- texture_for
- TerrainRequest
- HudTiming
- InteriorMapSnapshot
- unordered_map
- union_hud_probe.cpp
- ItemSearch
- main
- WorldMapRoute
- interior_plan.hpp
- optional
- HudRowFilter
- ItemSource
- HudRotation
- language.cpp
- bsp_capture.cpp
- PolygonBounds
- DetailHeader
- Command
- Row
- array
- WorldMapTileId
- MinimapRouteLayer
- world_map_interior.cpp
- CachedHudTile
- plugin.cpp
- redraw_terrain
- map/exploration.cpp
- TileDiskCache
- string
- Pin
- ExplorationFade
- ram_overlay.hpp
- .Blit
- TileValidation
- time_point
- Texture
- map_script.hpp
- update_union_hud_probe
- TileKey
- TileLayers
- map_preview_tests.cpp
- ColorSample
- ItemPlacement
- item_search.hpp
- route_stroke.hpp
- InteriorTileStamp
- Point
- skin_positions
- generate-pin-art.py
- HudDimensions
- ram_counter.cpp
- CombatScriptInfo
- tile_disk_cache_tests.cpp
- NpcPortraitTexture
- Binding
- world_map_items.cpp
- TileHeader
- InteriorTileCapture
- windows
- ItemFields
- FloorTile
- WorldMapLod
- Stage
- BetterMap on Steam Workshop
- WorldMapCamera
- DecorationCapture
- init_world
- CreaturePortrait
- .Blit
- Triangle
- Sample
- FogView
- NpcSearch
- DllMain
- WorldMapInterior
- Candidate
- tile_disk_cache.cpp
- ReleasePrototype
- LegacyKey
- NpcMarker
- TextSource
- Instruction
- world_map_portrait.cpp
- sample_npc_combat
- .project_sample
- ReleaseVisual
- MapNpcId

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
- `main()` --calls--> `interior_overview_level()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/world_map_interior.cpp
- `main()` --calls--> `interior_overview_page()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/world_map_interior.cpp
- `main()` --calls--> `write_interior_overview_patch()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/world_map_interior.cpp
- `restore()` --calls--> `request_disk_tiles()`  [INFERRED]
  tests/tile_disk_cache_tests.cpp → src/engine/tile_disk_cache.cpp

## Import Cycles
- None detected.

## Communities (248 total, 118 thin omitted)

### Community 0 - "TileModels"
Cohesion: 0.09
Nodes (17): TileModels, excluded, face, front_facing_canopy, leaf_index, node_index, node_visual_id, prop_base (+9 more)

### Community 1 - "GroundItem"
Cohesion: 0.09
Nodes (14): GroundItem, amount, empty_site, instance, key, kind, locked, meters (+6 more)

### Community 2 - "World"
Cohesion: 0.14
Nodes (13): read(), Registry, snapshot(), World, bounds, center, extra_levels, level (+5 more)

### Community 3 - "EnclosedFloorSurvey"
Cohesion: 0.08
Nodes (15): EnclosedFloorSurvey::take_plan(), EnclosedFloorSurvey, columns_, floor_count_, next_, next_column_, origin_, pending_ (+7 more)

### Community 4 - "WorldMapPyramid"
Cohesion: 0.13
Nodes (13): LiveMap, camera, enclosed, id, interior, pyramid, title, world_map_pyramid() (+5 more)

### Community 5 - "world_map_route.cpp"
Cohesion: 0.24
Nodes (16): can_walk_connector(), closest_waypoints(), copy_position(), find_route(), find_world_map_floor_route(), find_world_map_item_route(), find_world_map_npc_route(), find_world_map_route() (+8 more)

### Community 6 - "common.ps1"
Cohesion: 0.14
Nodes (11): Get-GameCandidates(), Get-RegistryValue(), Get-SteamLibraries(), Invoke-Tool(), Publish-StagedFile(), Resolve-GameRoot(), Test-UnionGame(), Assert-NoOtherMapPlugin() (+3 more)

### Community 7 - "TerrainTile"
Cohesion: 0.20
Nodes (10): TerrainTile, arrived, decorations, decorations_arrived, decorations_ready, detail_arrived, detail_ready, detailed_decorations (+2 more)

### Community 8 - "InteriorPlan"
Cohesion: 0.08
Nodes (16): InteriorPlan, center_, default_reach, floors_, grid_center_, half_, InteriorPlan::InteriorPlan(), max_step (+8 more)

### Community 9 - "log_line"
Cohesion: 0.13
Nodes (17): log_line(), system_path(), end_union_hud_load(), read_stage(), Trace, after, start_tile_disk_cache(), CApplication (+9 more)

### Community 10 - "WorldInteriorSurvey"
Cohesion: 0.10
Nodes (16): world_map_interior_epoch(), WorldInteriorSurvey, enclosed, enclosed_geometry_done, epoch, feet, floor_change, focused_floor (+8 more)

### Community 11 - "world_map.cpp"
Cohesion: 0.09
Nodes (39): AtlasKey, AtlasView, baseline_level(), choose_search_result(), confirm_pin_dialog(), ControlHelpLine, action, input (+31 more)

### Community 12 - "Gothic Minimap"
Cohesion: 0.13
Nodes (11): Compatibility diagnostics, Geometry proof, Standalone geometry proof, Floor-aware local maps, Technical implementation plan, BSP leaf and polygon collections, Engine research, Win32 build and CTest evidence (+3 more)

### Community 13 - "hud_layout.cpp"
Cohesion: 0.13
Nodes (26): arrow_screen_size(), argb(), arrow_at(), arrow_pixel(), arrow_texture_pixel(), bezel_at(), bezel_pixel(), destination_pin_at() (+18 more)

### Community 14 - "World-aligned tiled HUD runtime evidence"
Cohesion: 0.40
Nodes (5): ARGB4444 ordered dithering fallback, HUD area filter and antialiasing, World-aligned tiled HUD runtime evidence, Union HUD runtime verification, Union tiled HUD probe

### Community 15 - "Layout"
Cohesion: 0.09
Nodes (15): draw_scrollbar(), Layout, back, back_y, bar_left, bar_width, bottom, count (+7 more)

### Community 16 - "Pinned Gothic API"
Cohesion: 0.50
Nodes (3): Pinned Gothic API, GothicMinimap build target, map_preview static library

### Community 17 - "Union paired flat and textured BMP probe"
Cohesion: 0.67
Nodes (3): Union paired BMP runtime verification, Union flat BMP probe, Union paired flat and textured BMP probe

### Community 39 - "ArcholosMagic"
Cohesion: 0.20
Nodes (9): ArcholosMagic, always, concussion, death_ball, fireball, ice_lance, special_casters, user_field (+1 more)

### Community 40 - "world_map_autorun.cpp"
Cohesion: 0.06
Nodes (36): AutorunInput, can_run(), configure_hooks(), continue_running(), feet_position(), gameplay_available(), hold_world_map_enter(), InputState (+28 more)

### Community 41 - "MapNpc"
Cohesion: 0.05
Nodes (44): MapNpc, approximate, attacks, attitude, base_damage, can_talk, dexterity, guild (+36 more)

### Community 42 - "world_map_disk.cpp"
Cohesion: 0.14
Nodes (20): cache_portrait(), discard_atlas_disk_work(), discard_visited_atlas(), Header, assets, revision, slots, version (+12 more)

### Community 43 - "Vec3"
Cohesion: 0.21
Nodes (17): map_window(), Vec3, x, y, z, advance_world_map_route(), world_map_remaining_distance(), world_map_route_distance() (+9 more)

### Community 44 - "Archive"
Cohesion: 0.15
Nodes (11): HudTilePixels, map_tile_checksum(), Archive, assets_, current_details_, header_, input_, output_ (+3 more)

### Community 45 - "zoom_keys.cpp"
Cohesion: 0.18
Nodes (20): read_exploration_radius(), reset_settings_menu_scroll(), zCMenu, adjust_exploration_radius(), adjust_language(), check_activation_key_released(), configure_hook(), consume_menu_key() (+12 more)

### Community 46 - "Preview"
Cohesion: 0.08
Nodes (18): PendingPage, image, region, Preview::bmp(), Preview::overlay_pixels(), Preview, detail_size, floor_ (+10 more)

### Community 47 - "CachedPortrait"
Cohesion: 0.18
Nodes (10): CachedPortrait, appearance, has_model, pixels, CreatureAppearance, details, instance, PortraitAppearance (+2 more)

### Community 48 - "AtlasDisk"
Cohesion: 0.09
Nodes (19): mutex, AtlasDisk, changed_, generation_, mutex_, pending_, result_, stopped_ (+11 more)

### Community 49 - "preview.cpp"
Cohesion: 0.14
Nodes (13): draw_model_surface(), palette(), span, edge(), finite(), MapVertex, position, uv (+5 more)

### Community 50 - "hud.cpp"
Cohesion: 0.17
Nodes (16): can_draw(), clear_minimap_page(), copy_vector(), draw_map(), draw_minimap_hud(), draw_square(), oCGame, release() (+8 more)

### Community 51 - "upload_world_map_argb"
Cohesion: 0.21
Nodes (13): attach_panel(), pack_argb4444(), upload_arrow(), upload_bezel(), upload_dimming(), upload_surface(), upload_world_map_argb(), upload_world_map_rgb() (+5 more)

### Community 52 - "Vec3"
Cohesion: 0.14
Nodes (19): advance_enclosed_geometry(), begin_plan(), Clock, collect_interior_waypoints(), confirm_floor_change(), confirm_mode(), different_floor(), focus_world_interior() (+11 more)

### Community 53 - "Run"
Cohesion: 0.40
Nodes (3): Run, argb, count

### Community 54 - "world_map_npcs.cpp"
Cohesion: 0.16
Nodes (20): Attitude, attitude_to_hero(), copy_position(), engine_activation_position(), filter_option(), map_attitude(), MapNpc::marker_position(), NpcLocation (+12 more)

### Community 55 - "engine/world_map.hpp"
Cohesion: 0.12
Nodes (13): oCWorld, WorldMapNavigation, custom_pin, destination, npc, remaining, route_head, route_revision (+5 more)

### Community 56 - "InteriorTile"
Cohesion: 0.06
Nodes (45): browse_exploration(), AtlasTile, fade_start, last_seen, pixels, retry_upload, texture, center_of() (+37 more)

### Community 57 - "map_installation_fingerprint"
Cohesion: 0.26
Nodes (6): map_installation_fingerprint(), read_tile(), slot_path(), TileFingerprint, value, write_tile()

### Community 58 - "Capture"
Cohesion: 0.08
Nodes (25): Capture, decoded, detailed, faces, flat, forward, frames, leaf_index (+17 more)

### Community 59 - "ItemKind"
Cohesion: 0.15
Nodes (13): ItemKind, ammo, armor, chest, document, food, jewelry, other (+5 more)

### Community 60 - "npc_services.hpp"
Cohesion: 0.22
Nodes (22): available(), calls_teaching(), checks_unlearned(), Code, evaluate(), evaluate_guard(), Function, code (+14 more)

### Community 61 - "MapNpcId"
Cohesion: 0.29
Nodes (13): DetachedModel, find_portrait_npc(), has_compiled_visual(), inspect_appearance(), load_detached_npc_model(), log_portrait_status(), model_asset(), npc_model() (+5 more)

### Community 62 - "OceanCrop"
Cohesion: 0.06
Nodes (27): cropped_level(), Edges, east, north, south, west, OceanCrop, budget (+19 more)

### Community 63 - "MapRect"
Cohesion: 0.04
Nodes (51): ControlsLayout, button, column_gap, input_width, line_height, padding, panel, section_gap (+43 more)

### Community 64 - "engine/exploration.cpp"
Cohesion: 0.13
Nodes (21): configure_hooks(), CopyToCurrent, current_tiles(), exploration_fog_tile(), exploration_revision(), exploration_tiles(), install_exploration_hooks(), on_copy_to_current() (+13 more)

### Community 65 - "settings_menu_scroll.cpp"
Cohesion: 0.30
Nodes (10): cursor_position(), drag_to(), font_height(), keep_selection_visible(), measure(), move_y(), render_settings_menu(), sample_scrollbar_colors() (+2 more)

### Community 66 - "TerrainRequest"
Cohesion: 0.08
Nodes (20): elapsed_ms(), TerrainFrame, capacity, compose_ms, composed, dimming, pixels, projection (+12 more)

### Community 67 - "Region"
Cohesion: 0.16
Nodes (9): AtlasCapture, capture, models, terrain_done, overlaps_leaf(), Region, radius, x (+1 more)

### Community 68 - "PolygonSurface"
Cohesion: 0.18
Nodes (11): fingerprint_polygon(), is_baked_canopy_backface(), map_polygon(), PolygonSurface, bounds, have_uv, points, read_polygon_surface() (+3 more)

### Community 69 - "update_world_map"
Cohesion: 0.10
Nodes (39): exploration_visible(), world_map_interior_plan(), on_menu_loop(), add_pin_at(), pause_world_map_autorun(), reset_world_map_autorun(), set_world_map_autorun_input_enabled(), can_open_map() (+31 more)

### Community 70 - "texture_for"
Cohesion: 0.23
Nodes (7): invisible_ocean_helper(), classic_face(), portrait_texture(), compiled_texture_name(), compiled_world_texture_name(), read_compiled_world_texture(), read_world_texture()

### Community 71 - "TerrainRequest"
Cohesion: 0.16
Nodes (14): compose_terrain(), compose_terrain_frame(), terrain_mask(), TerrainRequest, detailed, exploration, first, mode (+6 more)

### Community 72 - "HudTiming"
Cohesion: 0.17
Nodes (10): HudTiming, capture, compose, latency, since, texture, Timing, count (+2 more)

### Community 73 - "InteriorMapSnapshot"
Cohesion: 0.18
Nodes (9): InteriorMapSnapshot, active, complete, layer, plan, InteriorPlan, oCNpc, oCWorld (+1 more)

### Community 74 - "unordered_map"
Cohesion: 0.12
Nodes (13): GeneratedLabel, output, title, Label, needs_skill, text, Lessons, choices (+5 more)

### Community 75 - "union_hud_probe.cpp"
Cohesion: 0.10
Nodes (27): set_exploration_animations(), set_exploration_enabled(), set_exploration_radius(), clear_zoom_notice(), Clock, CompassLabels, all, none (+19 more)

### Community 76 - "ItemSearch"
Cohesion: 0.09
Nodes (20): ItemGroup, center, count, index, ItemSearch, categories, counts, dirty (+12 more)

### Community 78 - "main"
Cohesion: 0.11
Nodes (30): exploration_radius_meters(), reveal_exploration(), hud_distance_to_tile(), hud_fade_weight(), hud_filter_axis(), hud_filter_pixel(), hud_filter_radius(), hud_mix_overlay() (+22 more)

### Community 81 - "WorldMapRoute"
Cohesion: 0.24
Nodes (7): oCNpc, oCWorld, WorldMapRoute, first_nonwalking_point, npc_target, points, reaches_pin

### Community 82 - "interior_plan.hpp"
Cohesion: 0.18
Nodes (3): InteriorPlan, normalize_cached_background(), interior_overlay_argb()

### Community 83 - "optional"
Cohesion: 0.12
Nodes (21): prepare_navigation_route(), prepare_navigation_textures(), refresh_hud_textures(), destination_custom_pin(), DestinationClick, pin, pixel, tick (+13 more)

### Community 84 - "HudRowFilter"
Cohesion: 0.21
Nodes (7): HudRowFilter, rows, source_rows, TileTap, local, tile, weight

### Community 85 - "ItemSource"
Cohesion: 0.22
Nodes (8): ItemTarget, instance, source, token, ItemSource, chest, ground, treasure

### Community 86 - "HudRotation"
Cohesion: 0.17
Nodes (10): hud_layout(), hud_pin_placement(), hud_rgb555(), HudLayout, center, half, HudPinPlacement, edge_weight (+2 more)

### Community 89 - "language.cpp"
Cohesion: 0.15
Nodes (14): catalog(), cycle(), display_name(), encode(), field(), identify(), initialize(), Language (+6 more)

### Community 91 - "bsp_capture.cpp"
Cohesion: 0.24
Nodes (11): begin_minimap_load(), capture_minimap_frame(), capture_union_bmp_once(), Clock, copy_vector(), InteriorTileCache, invalidate(), reset_minimap_capture() (+3 more)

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
Cohesion: 0.12
Nodes (13): NpcAttitudeScripts, addon_world, attack_state, bandit_armor, current_level, has_bandit_disguise, ignores_armor, ignores_fake_guild (+5 more)

### Community 99 - "WorldMapTileId"
Cohesion: 0.19
Nodes (8): write_atlas_detail(), AtlasWork, cost_, finished_, total_, WorldMapTileId, key, level

### Community 100 - "MinimapRouteLayer"
Cohesion: 0.18
Nodes (11): MinimapRouteLayer, coverage, fog_revision, half, offset, pixels, projection, retry (+3 more)

### Community 103 - "CachedHudTile"
Cohesion: 0.17
Nodes (12): CachedHudTile, geometry, tile, Read, keys, serial, side, world (+4 more)

### Community 104 - "plugin.cpp"
Cohesion: 0.14
Nodes (16): end_minimap_load(), minimap_is_loading(), oCGame, set_flat_minimap(), captures_map(), configure_hooks(), first_call(), GameCall (+8 more)

### Community 105 - "redraw_terrain"
Cohesion: 0.16
Nodes (20): exploration_enabled(), hud_dimensions(), hud_terrain_radius(), HudFormat, dithered, full_color, layered, square (+12 more)

### Community 106 - "map/exploration.cpp"
Cohesion: 0.10
Nodes (19): exploration_bands(), cell_at(), exploration_bit(), ExplorationBand, bottom, spans, top, ExplorationProgress (+11 more)

### Community 107 - "TileDiskCache"
Cohesion: 0.13
Nodes (13): DiskTileBatch, read_ms, tiles, take_disk_tiles(), TileDiskCache, changed_, mutex_, pending_ (+5 more)

### Community 108 - "string"
Cohesion: 0.20
Nodes (7): MapNpcService, kind, label, MapNpcServiceKind, trade, training, zCTexture

### Community 109 - "Pin"
Cohesion: 0.11
Nodes (19): follow(), NpcLink, session, symbol, unique, Pin, description, floor (+11 more)

### Community 110 - "ExplorationFade"
Cohesion: 0.29
Nodes (5): exploration_fades(), ExplorationFade, bands, start, tiles

### Community 112 - "ram_overlay.hpp"
Cohesion: 0.16
Nodes (11): begin_union_hud_load(), begin_exploration_save_load(), RamTiles, bytes, seen, remove_ram_overlay(), update_ram_overlay(), on_game_exit() (+3 more)

### Community 113 - ".Blit"
Cohesion: 0.18
Nodes (14): draw_compass_labels(), draw_hud_quad(), draw_minimap_pins(), draw_navigation_pin(), draw_player_arrow(), draw_square_fallback(), hud_depth(), hud_vertex() (+6 more)

### Community 115 - "TileValidation"
Cohesion: 0.18
Nodes (10): TileValidation, active, candidates, leaf_index, poly_index, polygons, read_ms, started (+2 more)

### Community 116 - "time_point"
Cohesion: 0.30
Nodes (4): overlaps(), prepare_world_interior(), step_tile(), update_interior_tiles()

### Community 117 - "Texture"
Cohesion: 0.06
Nodes (40): Entry, position, texture, texture_for(), WorldTextureCache, budget, bytes, order (+32 more)

### Community 118 - "map_script.hpp"
Cohesion: 0.54
Nodes (5): instructions(), item_name(), literal_string(), symbol_at(), map_npc_services()

### Community 119 - "update_union_hud_probe"
Cohesion: 0.11
Nodes (23): update_union_hud_probe(), reset_interior_map(), HudTile, key, pixels, DecorationTilePixels, floor_at_time(), has_union_hud_tile() (+15 more)

### Community 120 - "TileKey"
Cohesion: 0.22
Nodes (8): needs_union_hud_decorations(), needs_union_hud_detail(), TileKey, x, z, interior_overview_level(), interior_overview_page(), write_interior_overview_patch()

### Community 122 - "TileLayers"
Cohesion: 0.06
Nodes (26): TerrainPixels, TileLayers, decoration_weight, decorations, detail_weight, detailed_decorations, detailed_floor, detailed_previous_floor (+18 more)

### Community 123 - "map_preview_tests.cpp"
Cohesion: 0.09
Nodes (8): AtlasSchedule, leaves_, ready_, remaining_, tile_distance_squared(), npc_marker_position(), npc_route_target_moved(), npc_search_key()

### Community 125 - "ColorSample"
Cohesion: 0.17
Nodes (9): ColorSample, b, g, r, weight, ScrollbarColors, edge, thumb (+1 more)

### Community 126 - "ItemPlacement"
Cohesion: 0.25
Nodes (5): ItemPlacement, dont_render, hidden, item, y

### Community 127 - "item_search.hpp"
Cohesion: 0.60
Nodes (3): oCWorld, zCRenderer, zCTexture

### Community 130 - "route_stroke.hpp"
Cohesion: 0.16
Nodes (10): clip_route_pixel_to_circle(), round_route(), route_coverage_argb(), route_line_position(), RouteCoverage, core, outline, RouteLinePosition (+2 more)

### Community 131 - "InteriorTileStamp"
Cohesion: 0.22
Nodes (7): interior_stamp(), InteriorTileEntry, pixels, stamp, InteriorTileStamp, cells, hash

### Community 132 - "Point"
Cohesion: 0.11
Nodes (31): diamond(), draw_arrow(), draw_destination_pin(), draw_exploration_fog(), draw_interior_atlas(), draw_pin_icon(), draw_pin_sprite(), draw_route() (+23 more)

### Community 133 - "skin_positions"
Cohesion: 0.10
Nodes (14): Face, color, points, texture, Portrait, bottom, faces, left (+6 more)

### Community 135 - "HudDimensions"
Cohesion: 0.15
Nodes (7): HudDimensions, height, texture_size, width, MinimapView, RamView, world_map_is_open()

### Community 136 - "ram_counter.cpp"
Cohesion: 0.28
Nodes (3): bettermap_live_bytes(), operator delete(), operator new()

### Community 140 - "CombatScriptInfo"
Cohesion: 0.09
Nodes (24): CombatScriptInfo, generic_rune_name, harmful_spell, has_immunity_marker, hidden_returning_spell, item_count_field, paladin_spells, piercing_protection (+16 more)

### Community 143 - "tile_disk_cache_tests.cpp"
Cohesion: 0.13
Nodes (13): stop_tile_disk_cache(), stop_atlas_disk(), await_atlas(), check(), main(), restore(), system_path(), TestInstallation (+5 more)

### Community 144 - "NpcPortraitTexture"
Cohesion: 0.38
Nodes (5): map_npc_portrait_texture(), NpcPortraitTexture, texture, uv, uploaded_portrait()

### Community 147 - "Binding"
Cohesion: 0.33
Nodes (6): Binding, default_index, label_item, legacy_option, scan_code_option, value_item

### Community 149 - "world_map_items.cpp"
Cohesion: 0.18
Nodes (16): classify(), dig_site(), dig_site_is_buried(), distance_to(), literal(), map_item_exists(), near_waypoint(), on_ground() (+8 more)

### Community 158 - "TileHeader"
Cohesion: 0.25
Nodes (7): TileHeader, checksum, format_id, geometry, world, x, z

### Community 159 - "InteriorTileCapture"
Cohesion: 0.22
Nodes (7): InteriorTileCapture, bsp_done, capture, keys, models, snapshot, stamp

### Community 166 - "ItemFields"
Cohesion: 0.29
Nodes (6): ItemFields, base, category, description, flags, name

### Community 167 - "FloorTile"
Cohesion: 0.22
Nodes (9): FloorTile, current, detail, detail_arrived, detail_ready, previous, previous_detail, previous_detail_arrived (+1 more)

### Community 169 - "WorldMapLod"
Cohesion: 0.36
Nodes (4): WorldMapLod, from, start, target

### Community 172 - "Stage"
Cohesion: 0.25
Nodes (8): Stage, AttachOnly, Capture, EndFrame, EndFrameWithoutRender, Hud, Loads, Render

### Community 173 - "BetterMap on Steam Workshop"
Cohesion: 0.40
Nodes (4): BetterMap on Steam Workshop, First upload only, Prepare a release, Updates

### Community 175 - "WorldMapCamera"
Cohesion: 0.19
Nodes (6): WorldMapCamera, bounds, center, opening_focus, viewport, zoom

### Community 178 - "DecorationCapture"
Cohesion: 0.29
Nodes (7): DecorationCapture, capture, complete, key, models, models_done, pixels

### Community 179 - "init_world"
Cohesion: 0.60
Nodes (5): init_world(), pin_world_identity(), prepare_world_map(), world_file_basename(), world_map_identity_for()

### Community 180 - "CreaturePortrait"
Cohesion: 0.33
Nodes (4): CreaturePortrait, ambiguous, model_asset, pixels

### Community 182 - ".Blit"
Cohesion: 0.16
Nodes (37): append_npc_combat(), append_npc_protection(), bottom_map_button_row(), controls_layout(), draw_checkbox(), draw_controls(), draw_interior_button(), draw_item_search() (+29 more)

### Community 183 - "Triangle"
Cohesion: 0.29
Nodes (7): Triangle, a, b, c, cursor, first, last

### Community 184 - "Sample"
Cohesion: 0.40
Nodes (5): Sample, key, position, queued, y

### Community 186 - "FogView"
Cohesion: 0.33
Nodes (5): FogView, fade_time, first, last, revision

### Community 188 - "NpcSearch"
Cohesion: 0.14
Nodes (14): NpcSearch, confirm, dirty, first, hits, length, open, selected (+6 more)

### Community 191 - "WorldMapInterior"
Cohesion: 0.12
Nodes (8): Column, first, floors, WorldMapInterior, columns_, direction_, next_, pending_

### Community 192 - "Candidate"
Cohesion: 0.50
Nodes (4): Candidate, cached, geometry, region

### Community 194 - "tile_disk_cache.cpp"
Cohesion: 0.22
Nodes (7): Clock, discard_tile_disk_reads(), staged_volume(), volume_header(), volume_name(), VolumeHeader, WorkshopSources

### Community 196 - "LegacyKey"
Cohesion: 0.67
Nodes (3): LegacyKey, code, name

### Community 199 - "NpcMarker"
Cohesion: 0.40
Nodes (5): NpcMarker, attitude, id, others, point

### Community 200 - "TextSource"
Cohesion: 0.40
Nodes (5): TextSource, dialogue, item, literal, talent

### Community 203 - "Instruction"
Cohesion: 0.50
Nodes (4): Instruction, arg, index, op

### Community 217 - "world_map_portrait.cpp"
Cohesion: 0.14
Nodes (15): renderer_surface_lost(), exact_portrait(), map_npc_portrait_key(), Pixels, argb, end_column, first_column, key (+7 more)

### Community 222 - "sample_npc_combat"
Cohesion: 0.46
Nodes (6): hidden_spell(), rune_damage(), rune_label(), sample_npc_combat(), spell_display_name(), lesson_title()

### Community 239 - "MapNpcId"
Cohesion: 0.22
Nodes (7): NpcDestination, id, routed_approximate, routed_position, MapNpcId, instance, token

## Knowledge Gaps
- **864 isolated node(s):** `spell_id`, `damage_symbol`, `name`, `user_field`, `always` (+859 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1188 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **118 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `Vec3` to `GroundItem`, `EnclosedFloorSurvey`, `skin_positions`, `world_map_route.cpp`, `InteriorPlan`, `WorldInteriorSurvey`, `world_map.cpp`, `hud_layout.cpp`, `world_map_items.cpp`, `world_map_autorun.cpp`, `MapNpc`, `preview.cpp`, `hud.cpp`, `Vec3`, `world_map_npcs.cpp`, `Triangle`, `Sample`, `Capture`, `OceanCrop`, `WorldMapInterior`, `engine/exploration.cpp`, `TerrainRequest`, `update_world_map`, `TerrainRequest`, `main`, `WorldMapRoute`, `interior_plan.hpp`, `optional`, `bsp_capture.cpp`, `world_map_interior.cpp`, `redraw_terrain`, `MapNpcId`, `time_point`, `update_union_hud_probe`, `map_preview_tests.cpp`?**
  _High betweenness centrality (0.105) - this node is a cross-community bridge._
- **Are the 93 inferred relationships involving `main()` (e.g. with `sun_blocker_name()` and `cropped_level()`) actually correct?**
  _`main()` has 93 INFERRED edges - model-reasoned connections that need verification._
- **What connects `spell_id`, `damage_symbol`, `name` to the rest of the system?**
  _864 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `TileModels` be split into smaller, more focused modules?**
  _Cohesion score 0.09333333333333334 - nodes in this community are weakly interconnected._
- **Why does `span` connect `preview.cpp` to `TileModels`, `World`, `route_stroke.hpp`, `skin_positions`, `world_map.cpp`, `MapNpc`, `world_map_disk.cpp`, `Vec3`, `upload_world_map_argb`, `engine/world_map.hpp`, `Capture`, `npc_services.hpp`, `OceanCrop`, `tile_disk_cache.cpp`, `PolygonSurface`, `update_world_map`, `main`, `interior_plan.hpp`, `tile_disk_cache.hpp`, `bsp_capture.cpp`, `WorldMapTileId`, `map/exploration.cpp`, `Pin`, `TileValidation`, `Texture`, `map_script.hpp`, `TileKey`?**
  _High betweenness centrality (0.058) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `log_line()` (e.g. with `begin_union_hud_load()` and `capture_minimap_frame()`) actually correct?**
  _`log_line()` has 59 INFERRED edges - model-reasoned connections that need verification._
- **Should `GroundItem` be split into smaller, more focused modules?**
  _Cohesion score 0.09420289855072464 - nodes in this community are weakly interconnected._