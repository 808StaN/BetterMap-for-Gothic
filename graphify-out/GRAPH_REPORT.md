# Graph Report - Gothic Minimap - union plugin  (2026-12-22)

## Corpus Check
- 96 files · ~156,913 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 10 file(s) not represented in the graph (top: .bat 4, (none) 1, .vm 1)

## Summary
- 2690 nodes · 6056 edges · 260 communities (145 shown, 115 thin omitted)
- Extraction: 90% EXTRACTED · 10% INFERRED · 0% AMBIGUOUS · INFERRED: 600 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `c5053e91`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- TileModels
- GroundItem
- World
- EnclosedFloorSurvey
- redraw_terrain
- world_map_route.cpp
- common.ps1
- TerrainTile
- InteriorPlan
- log_line
- plugin.cpp
- unordered_map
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
- ExplorationFogTile
- AtlasDisk
- texture.cpp
- Capture
- upload_world_map_argb
- hud.cpp
- main
- world_map_npcs.cpp
- WorldMapNavigation
- world_map.cpp
- map_installation_fingerprint
- interior_map.cpp
- ItemKind
- npc_services.hpp
- world_map_portrait.cpp
- OceanCrop
- MapRect
- engine/exploration.cpp
- settings_menu_scroll.cpp
- TerrainRequest
- TextureFormat
- WorldMapRoute
- world_map.cpp
- texture_for
- TileDiskCache
- HudTiming
- tile_disk_cache.hpp
- WorldTextureCache
- union_hud_probe.cpp
- ItemSearch
- hud_tile.hpp
- Portrait
- hud_tile.hpp
- Texture
- Pixels
- ItemSource
- Pin
- ItemPlacement
- language.cpp
- bsp_capture.cpp
- FloorTile
- DetailHeader
- Command
- Row
- array
- WorldMapTileId
- MinimapRouteLayer
- Region
- ArcholosMageLoadout
- InventoryRune
- HudDimensions
- ExplorationBand
- .draw_mesh
- world_map_npcs.hpp
- WorldInteriorSurvey
- tile_disk_cache.cpp
- ram_overlay.hpp
- Sample
- TileValidation
- time_point
- PolygonBounds
- CachedHudTile
- WorldMapPyramid
- TileLayers
- cstdint
- ColorSample
- TextSource
- NpcSearch
- route_stroke.hpp
- Binding
- .Blit
- WorldMapInterior
- generate-pin-art.py
- algorithm
- ram_counter.cpp
- CombatScriptInfo
- main
- NpcDestination
- InteriorMapSnapshot
- world_map_items.cpp
- TileHeader
- InteriorTileCapture
- windows
- world_map_items.hpp
- map/exploration.cpp
- WorldMapLod
- BetterMap on Steam Workshop
- WorldMapCamera
- Point
- map_script.hpp
- .Blit
- visited_worlds.hpp
- optional
- TileKey
- HudDial
- invalidate
- InteriorTile
- world_map_interior.cpp
- ULONGLONG
- DiskTileBatch
- Header
- vector
- LegacyKey
- ItemFields
- istream
- ExplorationFade
- Stage
- Read
- LiveMap
- MapNpcDamage
- Texel
- language.hpp
- DllMain
- MapNpcAttack
- MapNpcAttitude
- Candidate
- Triangle
- read_rewards
- NpcTooltipLine
- HudPinPlacement
- hud.hpp
- HudLayout
- TextureWindow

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
- `main()` --calls--> `exploration_radius_meters()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/exploration.hpp
- `main()` --calls--> `sun_blocker_name()`  [INFERRED]
  tests/map_preview_tests.cpp → src/engine/map_material.hpp
- `main()` --calls--> `save_disk_tile()`  [INFERRED]
  tests/tile_disk_cache_tests.cpp → src/engine/tile_disk_cache.cpp
- `main()` --calls--> `arrow_pixel()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/hud_layout.cpp
- `main()` --calls--> `arrow_texture_pixel()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/hud_layout.cpp

## Import Cycles
- None detected.

## Communities (260 total, 115 thin omitted)

### Community 0 - "TileModels"
Cohesion: 0.12
Nodes (17): TileModels, excluded, face, front_facing_canopy, leaf_index, node_index, node_visual_id, prop_base (+9 more)

### Community 1 - "GroundItem"
Cohesion: 0.13
Nodes (12): GroundItem, amount, empty_site, instance, key, kind, locked, meters (+4 more)

### Community 2 - "World"
Cohesion: 0.20
Nodes (9): World, bounds, center, extra_levels, level, name, npcs, preview (+1 more)

### Community 3 - "EnclosedFloorSurvey"
Cohesion: 0.07
Nodes (15): EnclosedFloorSurvey::take_plan(), EnclosedFloorSurvey, columns_, floor_count_, next_, next_column_, origin_, pending_ (+7 more)

### Community 4 - "redraw_terrain"
Cohesion: 0.21
Nodes (16): exploration_enabled(), exploration_revision(), hud_dimensions(), hud_terrain_radius(), HudFormat, dithered, full_color, layered (+8 more)

### Community 5 - "world_map_route.cpp"
Cohesion: 0.21
Nodes (17): can_walk_connector(), closest_waypoints(), copy_position(), find_route(), find_world_map_floor_route(), find_world_map_item_route(), find_world_map_npc_route(), find_world_map_route() (+9 more)

### Community 6 - "common.ps1"
Cohesion: 0.14
Nodes (11): Get-GameCandidates(), Get-RegistryValue(), Get-SteamLibraries(), Invoke-Tool(), Publish-StagedFile(), Resolve-GameRoot(), Test-UnionGame(), Assert-NoOtherMapPlugin() (+3 more)

### Community 7 - "TerrainTile"
Cohesion: 0.20
Nodes (10): TerrainTile, arrived, decorations, decorations_arrived, decorations_ready, detail_arrived, detail_ready, detailed_decorations (+2 more)

### Community 8 - "InteriorPlan"
Cohesion: 0.08
Nodes (14): InteriorPlan, center_, default_reach, floors_, grid_center_, half_, max_step, side_ (+6 more)

### Community 9 - "log_line"
Cohesion: 0.11
Nodes (22): log_line(), begin_union_hud_load(), end_union_hud_load(), begin_exploration_save_load(), Trace, after, start_tile_disk_cache(), remove_ram_overlay() (+14 more)

### Community 10 - "plugin.cpp"
Cohesion: 0.18
Nodes (13): minimap_is_loading(), oCGame, set_flat_minimap(), captures_map(), configure_hooks(), first_call(), GameCall, on_change_level() (+5 more)

### Community 11 - "unordered_map"
Cohesion: 0.12
Nodes (13): GeneratedLabel, output, title, Label, needs_skill, text, Lessons, choices (+5 more)

### Community 12 - "Gothic Minimap"
Cohesion: 0.13
Nodes (11): Compatibility diagnostics, Geometry proof, Standalone geometry proof, Floor-aware local maps, Technical implementation plan, BSP leaf and polygon collections, Engine research, Win32 build and CTest evidence (+3 more)

### Community 13 - "hud_layout.cpp"
Cohesion: 0.19
Nodes (20): argb(), arrow_at(), arrow_pixel(), arrow_texture_pixel(), bezel_at(), bezel_pixel(), destination_pin_at(), destination_pin_texture_pixel() (+12 more)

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
Cohesion: 0.22
Nodes (9): ArcholosMagic, always, concussion, death_ball, fireball, ice_lance, special_casters, user_field (+1 more)

### Community 40 - "world_map_autorun.cpp"
Cohesion: 0.06
Nodes (36): AutorunInput, can_run(), configure_hooks(), continue_running(), feet_position(), gameplay_available(), hold_world_map_enter(), InputState (+28 more)

### Community 41 - "MapNpc"
Cohesion: 0.07
Nodes (26): MapNpc, approximate, attacks, attitude, base_damage, can_talk, dexterity, guild (+18 more)

### Community 42 - "world_map_disk.cpp"
Cohesion: 0.21
Nodes (14): cache_portrait(), discard_atlas_disk_work(), discard_visited_atlas(), open_atlas_archive(), open_visited_atlas(), portrait_hash(), portrait_path(), publish_atlas_archive() (+6 more)

### Community 43 - "Vec3"
Cohesion: 0.16
Nodes (20): InteriorPlan::InteriorPlan(), InteriorPlanBuilder::InteriorPlanBuilder(), npc_marker_position(), npc_route_target_moved(), Vec3, x, y, z (+12 more)

### Community 44 - "Archive"
Cohesion: 0.14
Nodes (12): HudTilePixels, map_tile_checksum(), Archive, assets_, current_details_, header_, input_, output_ (+4 more)

### Community 45 - "zoom_keys.cpp"
Cohesion: 0.17
Nodes (21): read_exploration_radius(), reset_settings_menu_scroll(), zCMenu, adjust_exploration_radius(), adjust_language(), check_activation_key_released(), configure_hook(), consume_menu_key() (+13 more)

### Community 46 - "Preview"
Cohesion: 0.08
Nodes (18): PendingPage, image, region, Preview::bmp(), Preview::overlay_pixels(), Preview, detail_size, floor_ (+10 more)

### Community 47 - "ExplorationFogTile"
Cohesion: 0.15
Nodes (8): FogTexture, fog, ready, texture, ExplorationFogTile::has_feather(), ExplorationFogTile, side, weights

### Community 48 - "AtlasDisk"
Cohesion: 0.09
Nodes (19): mutex, AtlasDisk, changed_, generation_, mutex_, pending_, result_, stopped_ (+11 more)

### Community 49 - "texture.cpp"
Cohesion: 0.34
Nodes (8): span, Byte, expand(), little16(), mix(), rgb565(), unpack(), unpack_block()

### Community 50 - "Capture"
Cohesion: 0.08
Nodes (24): Capture, decoded, detailed, faces, flat, forward, frames, leaf_index (+16 more)

### Community 51 - "upload_world_map_argb"
Cohesion: 0.22
Nodes (15): attach_panel(), pack_argb4444(), rebuild_panel(), upload_arrow(), upload_bezel(), upload_dimming(), upload_preview(), upload_surface() (+7 more)

### Community 52 - "hud.cpp"
Cohesion: 0.27
Nodes (11): can_draw(), clear_minimap_page(), copy_vector(), draw_map(), draw_minimap_hud(), draw_square(), release(), release_minimap_hud() (+3 more)

### Community 53 - "main"
Cohesion: 0.14
Nodes (22): heading_on_map(), hud_layout(), map_window(), hud_fade_weight(), hud_filter_radius(), hud_mix_overlay(), hud_mix_rgb(), hud_world_radius() (+14 more)

### Community 54 - "world_map_npcs.cpp"
Cohesion: 0.13
Nodes (31): Attitude, attitude_to_hero(), copy_position(), engine_activation_position(), filter_option(), has_four_spell_levels(), hidden_spell(), map_attitude() (+23 more)

### Community 55 - "WorldMapNavigation"
Cohesion: 0.12
Nodes (13): oCWorld, WorldMapNavigation, custom_pin, destination, npc, remaining, route_head, route_revision (+5 more)

### Community 56 - "world_map.cpp"
Cohesion: 0.09
Nodes (42): browse_exploration(), AtlasKey, AtlasView, baseline_level(), clear_interior_tiles(), clear_world_map_tiles(), ControlHelpLine, action (+34 more)

### Community 57 - "map_installation_fingerprint"
Cohesion: 0.31
Nodes (4): map_installation_fingerprint(), slot_path(), TileFingerprint, value

### Community 58 - "interior_map.cpp"
Cohesion: 0.13
Nodes (20): advance_enclosed_geometry(), begin_plan(), Clock, collect_interior_waypoints(), confirm_floor_change(), confirm_mode(), different_floor(), focus_world_interior() (+12 more)

### Community 59 - "ItemKind"
Cohesion: 0.13
Nodes (13): ItemKind, ammo, armor, chest, document, food, jewelry, other (+5 more)

### Community 60 - "npc_services.hpp"
Cohesion: 0.17
Nodes (27): available(), calls_teaching(), checks_unlearned(), Code, evaluate(), evaluate_guard(), Function, code (+19 more)

### Community 61 - "world_map_portrait.cpp"
Cohesion: 0.11
Nodes (23): MapNpcId, instance, token, DetachedModel, find_portrait_npc(), has_compiled_visual(), inspect_appearance(), load_detached_npc_model() (+15 more)

### Community 62 - "OceanCrop"
Cohesion: 0.07
Nodes (27): cropped_level(), Edges, east, north, south, west, OceanCrop, budget (+19 more)

### Community 63 - "MapRect"
Cohesion: 0.04
Nodes (50): ControlsLayout, button, column_gap, input_width, line_height, padding, panel, section_gap (+42 more)

### Community 64 - "engine/exploration.cpp"
Cohesion: 0.12
Nodes (21): configure_hooks(), CopyToCurrent, exploration_fog_tile(), install_exploration_hooks(), on_copy_to_current(), on_save(), remove_exploration_hooks(), reset_exploration() (+13 more)

### Community 65 - "settings_menu_scroll.cpp"
Cohesion: 0.32
Nodes (9): cursor_position(), drag_to(), font_height(), keep_selection_visible(), measure(), move_y(), render_settings_menu(), scroll_settings_menu() (+1 more)

### Community 66 - "TerrainRequest"
Cohesion: 0.06
Nodes (34): compose_terrain(), compose_terrain_frame(), elapsed_ms(), terrain_mask(), TerrainFrame, capacity, compose_ms, composed (+26 more)

### Community 67 - "TextureFormat"
Cohesion: 0.14
Nodes (14): TextureFormat, abgr8, argb1555, argb4444, argb8, bgr8, bgra8, dxt1 (+6 more)

### Community 68 - "WorldMapRoute"
Cohesion: 0.24
Nodes (7): oCNpc, oCWorld, WorldMapRoute, first_nonwalking_point, npc_target, points, reaches_pin

### Community 69 - "world_map.cpp"
Cohesion: 0.09
Nodes (45): exploration_visible(), world_map_interior_plan(), add_pin_at(), reset_world_map_autorun(), set_world_map_autorun_input_enabled(), can_open_map(), can_route_to_pin(), choose_search_result() (+37 more)

### Community 70 - "texture_for"
Cohesion: 0.40
Nodes (6): sample_scrollbar_colors(), invisible_ocean_helper(), compiled_texture_name(), compiled_world_texture_name(), read_compiled_world_texture(), read_world_texture()

### Community 71 - "TileDiskCache"
Cohesion: 0.12
Nodes (10): discard_tile_disk_reads(), TileDiskCache, changed_, mutex_, pending_, ready_, serial_, stopped_ (+2 more)

### Community 72 - "HudTiming"
Cohesion: 0.17
Nodes (10): HudTiming, capture, compose, latency, since, texture, Timing, count (+2 more)

### Community 73 - "tile_disk_cache.hpp"
Cohesion: 0.16
Nodes (5): is_world_save(), inspect(), Instruction, op, value

### Community 74 - "WorldTextureCache"
Cohesion: 0.13
Nodes (9): Entry, position, texture, texture_for(), WorldTextureCache, budget, bytes, order (+1 more)

### Community 75 - "union_hud_probe.cpp"
Cohesion: 0.08
Nodes (40): update_union_hud_probe(), renderer_surface_lost(), clear_zoom_notice(), Clock, CompassLabels, all, none, north_only (+32 more)

### Community 76 - "ItemSearch"
Cohesion: 0.09
Nodes (20): ItemGroup, center, count, index, ItemSearch, categories, counts, dirty (+12 more)

### Community 78 - "hud_tile.hpp"
Cohesion: 0.20
Nodes (9): hud_filter_axis(), hud_filter_pixel(), HudRowFilter, rows, source_rows, TileTap, local, tile (+1 more)

### Community 81 - "Portrait"
Cohesion: 0.11
Nodes (13): classic_face(), Face, color, points, texture, Portrait, bottom, faces (+5 more)

### Community 82 - "hud_tile.hpp"
Cohesion: 0.11
Nodes (3): InteriorPlan, normalize_cached_background(), interior_overlay_argb()

### Community 83 - "Texture"
Cohesion: 0.22
Nodes (7): Texture::fully_transparent(), Texture, height_, max_mip_side, max_side, pixels_, width_

### Community 84 - "Pixels"
Cohesion: 0.07
Nodes (31): CachedPortrait, appearance, has_model, pixels, CreatureAppearance, details, instance, CreaturePortrait (+23 more)

### Community 85 - "ItemSource"
Cohesion: 0.22
Nodes (8): ItemTarget, instance, source, token, ItemSource, chest, ground, treasure

### Community 86 - "Pin"
Cohesion: 0.11
Nodes (19): follow(), NpcLink, session, symbol, unique, Pin, description, floor (+11 more)

### Community 88 - "ItemPlacement"
Cohesion: 0.25
Nodes (5): ItemPlacement, dont_render, hidden, item, y

### Community 89 - "language.cpp"
Cohesion: 0.16
Nodes (14): catalog(), cycle(), display_name(), encode(), field(), identify(), initialize(), Language (+6 more)

### Community 91 - "bsp_capture.cpp"
Cohesion: 0.16
Nodes (16): capture_minimap_frame(), capture_union_bmp_once(), Clock, copy_vector(), fingerprint_polygon(), InteriorTileCache, is_baked_canopy_backface(), map_polygon() (+8 more)

### Community 93 - "FloorTile"
Cohesion: 0.12
Nodes (18): floor_at_time(), FloorTile, current, detail, detail_arrived, detail_ready, previous, previous_detail (+10 more)

### Community 94 - "DetailHeader"
Cohesion: 0.22
Nodes (8): DetailHeader, assets, checksum, level, revision, version, x, z

### Community 95 - "Command"
Cohesion: 0.10
Nodes (20): AtlasDiskOperation, discard, open, publish, read, read_detail, write, write_detail (+12 more)

### Community 96 - "Row"
Cohesion: 0.18
Nodes (10): Row, control, heading, heading_height, height, label, label_height, start (+2 more)

### Community 97 - "array"
Cohesion: 0.13
Nodes (13): NpcAttitudeScripts, addon_world, attack_state, bandit_armor, current_level, has_bandit_disguise, ignores_armor, ignores_fake_guild (+5 more)

### Community 99 - "WorldMapTileId"
Cohesion: 0.13
Nodes (12): AtlasSchedule, leaves_, ready_, remaining_, AtlasWork, cost_, finished_, total_ (+4 more)

### Community 100 - "MinimapRouteLayer"
Cohesion: 0.13
Nodes (13): InteriorTileSet, MinimapRouteLayer, coverage, fog_revision, half, offset, pixels, projection (+5 more)

### Community 102 - "Region"
Cohesion: 0.11
Nodes (16): AtlasCapture, capture, models, terrain_done, DecorationCapture, capture, complete, key (+8 more)

### Community 103 - "ArcholosMageLoadout"
Cohesion: 0.14
Nodes (14): ArcholosMageLoadout, chapter, concussion, current_world, fire_guild, fireball, ice_lance, lightning (+6 more)

### Community 104 - "InventoryRune"
Cohesion: 0.12
Nodes (15): InventoryRune, damage_symbol, name, spell_id, type_label, types, Rune, damage_symbol (+7 more)

### Community 105 - "HudDimensions"
Cohesion: 0.15
Nodes (7): HudDimensions, height, texture_size, width, MinimapView, RamView, world_map_is_open()

### Community 106 - "ExplorationBand"
Cohesion: 0.20
Nodes (8): exploration_bands(), ExplorationBand, bottom, spans, top, ExplorationSpan, left, right

### Community 108 - "world_map_npcs.hpp"
Cohesion: 0.16
Nodes (10): MapNpcService, kind, label, MapNpcServiceKind, trade, training, oCNpc, oCWorld (+2 more)

### Community 109 - "WorldInteriorSurvey"
Cohesion: 0.10
Nodes (16): world_map_interior_epoch(), WorldInteriorSurvey, enclosed, enclosed_geometry_done, epoch, feet, floor_change, focused_floor (+8 more)

### Community 110 - "tile_disk_cache.cpp"
Cohesion: 0.36
Nodes (6): Clock, staged_volume(), volume_header(), volume_name(), VolumeHeader, WorkshopSources

### Community 112 - "ram_overlay.hpp"
Cohesion: 0.31
Nodes (5): RamTiles, bytes, seen, update_ram_overlay(), count_atlas_pixels()

### Community 113 - "Sample"
Cohesion: 0.40
Nodes (5): Sample, key, position, queued, y

### Community 115 - "TileValidation"
Cohesion: 0.18
Nodes (10): TileValidation, active, candidates, leaf_index, poly_index, polygons, read_ms, started (+2 more)

### Community 116 - "time_point"
Cohesion: 0.24
Nodes (5): overlaps(), overlaps_leaf(), prepare_world_interior(), step_tile(), update_interior_tiles()

### Community 118 - "PolygonBounds"
Cohesion: 0.10
Nodes (17): interior_stamp(), InteriorTileEntry, pixels, stamp, InteriorTileStamp, cells, hash, PolygonBounds (+9 more)

### Community 119 - "CachedHudTile"
Cohesion: 0.23
Nodes (11): CachedHudTile, geometry, tile, HudTile, key, pixels, read_tile(), save_disk_tile() (+3 more)

### Community 120 - "WorldMapPyramid"
Cohesion: 0.23
Nodes (6): world_map_pyramid(), WorldMapPyramid, base_levels, bounds, max_extra, overview_level

### Community 122 - "TileLayers"
Cohesion: 0.11
Nodes (18): TerrainPixels, TileLayers, decoration_weight, decorations, detail_weight, detailed_decorations, detailed_floor, detailed_previous_floor (+10 more)

### Community 123 - "cstdint"
Cohesion: 0.40
Nodes (3): Run, argb, count

### Community 125 - "ColorSample"
Cohesion: 0.17
Nodes (9): ColorSample, b, g, r, weight, ScrollbarColors, edge, thumb (+1 more)

### Community 126 - "TextSource"
Cohesion: 0.40
Nodes (5): TextSource, dialogue, item, literal, talent

### Community 127 - "NpcSearch"
Cohesion: 0.14
Nodes (14): NpcSearch, confirm, dirty, first, hits, length, open, selected (+6 more)

### Community 130 - "route_stroke.hpp"
Cohesion: 0.16
Nodes (10): clip_route_pixel_to_circle(), round_route(), route_coverage_argb(), route_line_position(), RouteCoverage, core, outline, RouteLinePosition (+2 more)

### Community 131 - "Binding"
Cohesion: 0.33
Nodes (6): Binding, default_index, label_item, legacy_option, scan_code_option, value_item

### Community 132 - ".Blit"
Cohesion: 0.17
Nodes (15): draw_compass_labels(), draw_hud_quad(), draw_minimap_pins(), draw_navigation_pin(), draw_player_arrow(), draw_square_fallback(), hud_depth(), hud_vertex() (+7 more)

### Community 133 - "WorldMapInterior"
Cohesion: 0.12
Nodes (8): Column, first, floors, WorldMapInterior, columns_, direction_, next_, pending_

### Community 135 - "algorithm"
Cohesion: 0.17
Nodes (7): palette(), edge(), finite(), MapVertex, position, uv, slope_shade()

### Community 136 - "ram_counter.cpp"
Cohesion: 0.28
Nodes (3): bettermap_live_bytes(), operator delete(), operator new()

### Community 140 - "CombatScriptInfo"
Cohesion: 0.08
Nodes (26): CombatScriptInfo, generic_rune_name, harmful_spell, has_immunity_marker, hidden_returning_spell, item_count_field, item_description_field, item_flags_field (+18 more)

### Community 143 - "main"
Cohesion: 0.13
Nodes (13): stop_tile_disk_cache(), stop_atlas_disk(), await_atlas(), check(), main(), restore(), system_path(), TestInstallation (+5 more)

### Community 144 - "NpcDestination"
Cohesion: 0.50
Nodes (4): NpcDestination, id, routed_approximate, routed_position

### Community 147 - "InteriorMapSnapshot"
Cohesion: 0.18
Nodes (9): InteriorMapSnapshot, active, complete, layer, plan, InteriorPlan, oCNpc, oCWorld (+1 more)

### Community 149 - "world_map_items.cpp"
Cohesion: 0.28
Nodes (9): dig_site(), dig_site_is_buried(), distance_to(), map_item_exists(), near_waypoint(), on_ground(), scan_map_items(), treasure_box() (+1 more)

### Community 158 - "TileHeader"
Cohesion: 0.25
Nodes (7): TileHeader, checksum, format_id, geometry, world, x, z

### Community 159 - "InteriorTileCapture"
Cohesion: 0.20
Nodes (8): draw_model_surface(), InteriorTileCapture, bsp_done, capture, keys, models, snapshot, stamp

### Community 163 - "windows"
Cohesion: 0.12
Nodes (3): system_path(), migrate_cache_directory(), DllMain()

### Community 166 - "world_map_items.hpp"
Cohesion: 0.60
Nodes (3): oCWorld, zCRenderer, zCTexture

### Community 167 - "map/exploration.cpp"
Cohesion: 0.18
Nodes (12): current_tiles(), exploration_tiles(), cell_at(), exploration_bit(), exploration_radius_meters(), ExplorationProgress, ExplorationTiles, explored_bands() (+4 more)

### Community 169 - "WorldMapLod"
Cohesion: 0.36
Nodes (4): WorldMapLod, from, start, target

### Community 173 - "BetterMap on Steam Workshop"
Cohesion: 0.40
Nodes (4): BetterMap on Steam Workshop, First upload only, Prepare a release, Updates

### Community 175 - "WorldMapCamera"
Cohesion: 0.18
Nodes (7): for_visible_tiles(), WorldMapCamera, bounds, center, opening_focus, viewport, zoom

### Community 178 - "Point"
Cohesion: 0.11
Nodes (30): diamond(), draw_arrow(), draw_destination_pin(), draw_exploration_fog(), draw_interior_atlas(), draw_pin_icon(), draw_pin_sprite(), draw_surface_atlas() (+22 more)

### Community 180 - "map_script.hpp"
Cohesion: 0.36
Nodes (7): instructions(), item_name(), literal_string(), symbol_at(), classify(), literal(), read_reward()

### Community 182 - ".Blit"
Cohesion: 0.18
Nodes (34): append_npc_combat(), append_npc_protection(), bottom_map_button_row(), controls_layout(), draw_checkbox(), draw_controls(), draw_interior_button(), draw_item_search() (+26 more)

### Community 183 - "visited_worlds.hpp"
Cohesion: 0.36
Nodes (4): read(), Registry, snapshot(), write()

### Community 188 - "optional"
Cohesion: 0.13
Nodes (22): click_pins(), confirm_pin_dialog(), destination_custom_pin(), DestinationClick, pin, pixel, tick, draw_custom_pins() (+14 more)

### Community 191 - "TileKey"
Cohesion: 0.11
Nodes (18): needs_union_hud_decorations(), needs_union_hud_detail(), FogView, fade_time, first, last, revision, hud_distance_to_tile() (+10 more)

### Community 195 - "HudDial"
Cohesion: 0.31
Nodes (6): arrow_screen_size(), hud_bezel_argb4444(), hud_rgb555(), hud_terrain_argb1555(), HudDial, scale

### Community 197 - "invalidate"
Cohesion: 0.25
Nodes (6): begin_minimap_load(), end_minimap_load(), invalidate(), reset_minimap_capture(), LoadScope, on_done()

### Community 199 - "InteriorTile"
Cohesion: 0.07
Nodes (26): center_of(), InteriorOverview, level, pages, revisions, InteriorOverviewPage, dirty, has_floor (+18 more)

### Community 200 - "world_map_interior.cpp"
Cohesion: 0.23
Nodes (3): EnclosedFloorSurvey::project_batch(), EnclosedFloorSurvey::rasterize_batch(), WorldMapInterior::WorldMapInterior()

### Community 203 - "ULONGLONG"
Cohesion: 0.18
Nodes (11): AtlasTile, fade_start, last_seen, pixels, retry_upload, texture, pin_world_identity(), prepare_world_map() (+3 more)

### Community 217 - "DiskTileBatch"
Cohesion: 0.32
Nodes (4): DiskTileBatch, read_ms, tiles, take_disk_tiles()

### Community 232 - "Header"
Cohesion: 0.29
Nodes (6): Header, assets, revision, slots, version, world

### Community 233 - "vector"
Cohesion: 0.18
Nodes (13): Condition, field, negated, values, Preview, conditions, spell, ScriptedRunes (+5 more)

### Community 234 - "LegacyKey"
Cohesion: 0.67
Nodes (3): LegacyKey, code, name

### Community 235 - "ItemFields"
Cohesion: 0.29
Nodes (6): ItemFields, base, category, description, flags, name

### Community 236 - "istream"
Cohesion: 0.42
Nodes (4): read_exploration(), read_value(), write_exploration(), write_value()

### Community 237 - "ExplorationFade"
Cohesion: 0.29
Nodes (5): exploration_fades(), ExplorationFade, bands, start, tiles

### Community 238 - "Stage"
Cohesion: 0.25
Nodes (8): Stage, AttachOnly, Capture, EndFrame, EndFrameWithoutRender, Hud, Loads, Render

### Community 239 - "Read"
Cohesion: 0.29
Nodes (6): Read, keys, serial, side, world, request_disk_tiles()

### Community 241 - "LiveMap"
Cohesion: 0.29
Nodes (7): LiveMap, camera, enclosed, id, interior, pyramid, title

### Community 243 - "MapNpcDamage"
Cohesion: 0.29
Nodes (6): MapNpcDamage, by_type, maximum, total, type_label, types

### Community 244 - "Texel"
Cohesion: 0.29
Nodes (5): set_world_map_interior_overview(), Texel, alpha, color, write_interior_overview_patch()

### Community 247 - "language.hpp"
Cohesion: 0.22
Nodes (3): item_key(), plant_instance(), npc_search_key()

### Community 249 - "MapNpcAttack"
Cohesion: 0.40
Nodes (5): MapNpcAttack, base_spell_damage, damage, name, spell_levels

### Community 250 - "MapNpcAttitude"
Cohesion: 0.40
Nodes (5): MapNpcAttitude, angry, friendly, hostile, neutral

### Community 251 - "Candidate"
Cohesion: 0.50
Nodes (4): Candidate, cached, geometry, region

### Community 252 - "Triangle"
Cohesion: 0.29
Nodes (7): Triangle, a, b, c, cursor, first, last

### Community 253 - "read_rewards"
Cohesion: 0.50
Nodes (4): read_rewards(), RewardSite, instances, position

### Community 254 - "NpcTooltipLine"
Cohesion: 0.40
Nodes (4): NpcTooltipLine, heading, indent, text

### Community 255 - "HudPinPlacement"
Cohesion: 0.40
Nodes (5): hud_pin_placement(), HudPinPlacement, edge_weight, outward, tip

### Community 258 - "HudLayout"
Cohesion: 0.67
Nodes (3): HudLayout, center, half

### Community 259 - "TextureWindow"
Cohesion: 0.67
Nodes (3): TextureWindow, center, radius

## Knowledge Gaps
- **902 isolated node(s):** `spell_id`, `damage_symbol`, `name`, `user_field`, `always` (+897 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1228 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **115 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `Vec3` to `GroundItem`, `EnclosedFloorSurvey`, `redraw_terrain`, `world_map_route.cpp`, `WorldMapInterior`, `algorithm`, `InteriorPlan`, `NpcDestination`, `world_map_items.cpp`, `world_map_autorun.cpp`, `MapNpc`, `Capture`, `upload_world_map_argb`, `hud.cpp`, `main`, `world_map_npcs.cpp`, `world_map.cpp`, `interior_map.cpp`, `optional`, `OceanCrop`, `TileKey`, `engine/exploration.cpp`, `TerrainRequest`, `WorldMapRoute`, `world_map.cpp`, `world_map_interior.cpp`, `union_hud_probe.cpp`, `Portrait`, `hud_tile.hpp`, `bsp_capture.cpp`, `WorldInteriorSurvey`, `Sample`, `time_point`, `Triangle`, `read_rewards`?**
  _High betweenness centrality (0.107) - this node is a cross-community bridge._
- **Are the 93 inferred relationships involving `main()` (e.g. with `sun_blocker_name()` and `cropped_level()`) actually correct?**
  _`main()` has 93 INFERRED edges - model-reasoned connections that need verification._
- **What connects `spell_id`, `damage_symbol`, `name` to the rest of the system?**
  _902 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `TileModels` be split into smaller, more focused modules?**
  _Cohesion score 0.11764705882352941 - nodes in this community are weakly interconnected._
- **Why does `Point` connect `Point` to `GroundItem`, `World`, `HudLayout`, `.Blit`, `world_map_route.cpp`, `TextureWindow`, `algorithm`, `InteriorPlan`, `route_stroke.hpp`, `hud_layout.cpp`, `WorldMapCamera`, `hud.cpp`, `main`, `.Blit`, `WorldMapNavigation`, `optional`, `MapRect`, `world_map.cpp`, `InteriorTile`, `ItemSearch`, `hud_tile.hpp`, `Pin`, `WorldMapTileId`, `MinimapRouteLayer`, `HudPinPlacement`?**
  _High betweenness centrality (0.032) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `log_line()` (e.g. with `begin_union_hud_load()` and `capture_minimap_frame()`) actually correct?**
  _`log_line()` has 59 INFERRED edges - model-reasoned connections that need verification._
- **Should `GroundItem` be split into smaller, more focused modules?**
  _Cohesion score 0.13333333333333333 - nodes in this community are weakly interconnected._