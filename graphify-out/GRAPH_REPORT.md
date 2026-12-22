# Graph Report - Gothic Minimap - union plugin  (2026-12-22)

## Corpus Check
- 96 files · ~154,862 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 10 file(s) not represented in the graph (top: .bat 4, (none) 1, .vm 1)

## Summary
- 2661 nodes · 6002 edges · 263 communities (134 shown, 129 thin omitted)
- Extraction: 90% EXTRACTED · 10% INFERRED · 0% AMBIGUOUS · INFERRED: 593 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `afb7defc`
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
- Vec3
- texture.cpp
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
- WorldMapInterior
- WorldMapInteriorTileRequest
- upload_world_map_argb
- interior_map.cpp
- Run
- world_map_npcs.cpp
- engine/world_map.hpp
- world_map.cpp
- .add
- Texture
- ItemKind
- npc_services.hpp
- MapNpcId
- OceanCrop
- MapRect
- engine/exploration.cpp
- settings_menu_scroll.cpp
- TerrainRequest
- map/exploration.cpp
- WorldMapRoute
- update_world_map
- texture_for
- HudDimensions
- HudTiming
- world_map_interior.cpp
- union_hud_probe.cpp
- ItemSearch
- main
- TextureFormat
- interior_plan.hpp
- WorldTextureCache
- TileKey
- ItemSource
- Pin
- tile_disk_cache.hpp
- language.cpp
- bsp_capture.cpp
- PolygonBounds
- uint64_t
- Command
- Row
- array
- WorldMapTileId
- MinimapRouteLayer
- Region
- CachedHudTile
- plugin.cpp
- redraw_terrain
- map/exploration.cpp
- TileDiskCache
- world_map_npcs.hpp
- world_map_pins.hpp
- ExplorationFade
- ram_overlay.hpp
- ItemPlacement
- TileValidation
- time_point
- refresh_map_npcs
- ControlsLayout
- Capture
- main
- TileLayers
- map_preview_tests.cpp
- ColorSample
- RuneDamageLabel
- map/world_map.hpp
- route_stroke.hpp
- DiskTileBatch
- Point
- .add_mesh
- generate-pin-art.py
- preview.cpp
- ram_counter.cpp
- CombatScriptInfo
- main
- world_map_portrait.cpp
- .HandleEvent
- world_map_items.cpp
- TileHeader
- InteriorTileCapture
- log.hpp
- item_search.hpp
- FloorTile
- WorldMapLod
- Stage
- BetterMap on Steam Workshop
- WorldMapCamera
- Read
- Sample
- Pixels
- .Blit
- Triangle
- .project_sample
- ControlHelpLine
- optional
- LiveMap
- ReleaseVisual
- InventoryRune
- tile_disk_cache.cpp
- ReleasePrototype
- NpcPortraitTexture
- uint64_t
- Texel
- AtlasTile
- CachedPortrait
- NpcLocation
- Language
- ScriptedRunes
- LegacyKey
- NpcDestination
- NpcSearch
- CompassLabels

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
- `main()` --calls--> `world_map_detail_level()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/world_map.hpp
- `main()` --calls--> `save_disk_tile()`  [INFERRED]
  tests/tile_disk_cache_tests.cpp → src/engine/tile_disk_cache.cpp
- `main()` --calls--> `exploration_bit()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/exploration.hpp
- `main()` --calls--> `exploration_radius_meters()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/exploration.hpp
- `main()` --calls--> `explored_bands()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/exploration.cpp

## Import Cycles
- None detected.

## Communities (263 total, 129 thin omitted)

### Community 0 - "TileModels"
Cohesion: 0.09
Nodes (17): TileModels, excluded, face, front_facing_canopy, leaf_index, node_index, node_visual_id, prop_base (+9 more)

### Community 1 - "GroundItem"
Cohesion: 0.13
Nodes (12): GroundItem, amount, empty_site, instance, key, kind, locked, meters (+4 more)

### Community 2 - "World"
Cohesion: 0.11
Nodes (18): read(), Registry, snapshot(), World, bounds, center, extra_levels, level (+10 more)

### Community 3 - "EnclosedFloorSurvey"
Cohesion: 0.08
Nodes (15): EnclosedFloorSurvey::take_plan(), EnclosedFloorSurvey, columns_, floor_count_, next_, next_column_, origin_, pending_ (+7 more)

### Community 4 - "WorldMapPyramid"
Cohesion: 0.24
Nodes (6): world_map_pyramid(), WorldMapPyramid, base_levels, bounds, max_extra, overview_level

### Community 5 - "world_map_route.cpp"
Cohesion: 0.22
Nodes (17): can_walk_connector(), closest_waypoints(), copy_position(), find_route(), find_world_map_floor_route(), find_world_map_item_route(), find_world_map_npc_route(), find_world_map_route() (+9 more)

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
Cohesion: 0.11
Nodes (22): log_line(), begin_union_hud_load(), end_union_hud_load(), begin_exploration_save_load(), Trace, after, start_tile_disk_cache(), remove_ram_overlay() (+14 more)

### Community 10 - "Vec3"
Cohesion: 0.14
Nodes (23): begin_plan(), Clock, collect_interior_waypoints(), confirm_floor_change(), confirm_mode(), different_floor(), focus_world_interior(), has_roof() (+15 more)

### Community 11 - "texture.cpp"
Cohesion: 0.34
Nodes (8): span, Byte, expand(), little16(), mix(), rgb565(), unpack(), unpack_block()

### Community 12 - "Gothic Minimap"
Cohesion: 0.13
Nodes (11): Compatibility diagnostics, Geometry proof, Standalone geometry proof, Floor-aware local maps, Technical implementation plan, BSP leaf and polygon collections, Engine research, Win32 build and CTest evidence (+3 more)

### Community 13 - "hud_layout.cpp"
Cohesion: 0.06
Nodes (54): can_draw(), clear_minimap_page(), copy_vector(), draw_map(), draw_minimap_hud(), draw_square(), PendingPage, image (+46 more)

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
Cohesion: 0.15
Nodes (13): ArcholosMagic, always, concussion, death_ball, fireball, ice_lance, special_casters, user_field (+5 more)

### Community 40 - "world_map_autorun.cpp"
Cohesion: 0.06
Nodes (36): AutorunInput, can_run(), configure_hooks(), continue_running(), feet_position(), gameplay_available(), hold_world_map_enter(), InputState (+28 more)

### Community 41 - "MapNpc"
Cohesion: 0.07
Nodes (26): MapNpc, approximate, attacks, attitude, base_damage, can_talk, dexterity, guild (+18 more)

### Community 42 - "world_map_disk.cpp"
Cohesion: 0.23
Nodes (15): stop_tile_disk_cache(), discard_atlas_disk_work(), discard_visited_atlas(), open_atlas_archive(), open_visited_atlas(), publish_atlas_archive(), read_atlas_detail(), read_atlas_tiles() (+7 more)

### Community 43 - "Vec3"
Cohesion: 0.27
Nodes (12): advance_world_map_route(), world_map_remaining_distance(), world_map_route_distance(), world_map_route_head(), world_map_segment_fraction(), world_map_segment_point(), world_map_walk_arrived(), world_map_walk_next() (+4 more)

### Community 44 - "Archive"
Cohesion: 0.14
Nodes (11): HudTilePixels, map_tile_checksum(), Archive, assets_, current_details_, header_, input_, output_ (+3 more)

### Community 45 - "zoom_keys.cpp"
Cohesion: 0.13
Nodes (27): read_exploration_radius(), reset_settings_menu_scroll(), zCMenu, adjust_exploration_radius(), adjust_language(), Binding, default_index, label_item (+19 more)

### Community 46 - "Preview"
Cohesion: 0.09
Nodes (15): Preview::bmp(), Preview::overlay_pixels(), Preview, detail_size, floor_, height_, interior_above_floor, interior_below_floor (+7 more)

### Community 47 - "ExplorationFogTile"
Cohesion: 0.15
Nodes (8): FogTexture, fog, ready, texture, ExplorationFogTile::has_feather(), ExplorationFogTile, side, weights

### Community 48 - "AtlasDisk"
Cohesion: 0.09
Nodes (18): AtlasDisk, changed_, generation_, mutex_, pending_, result_, stopped_, thread_ (+10 more)

### Community 49 - "WorldMapInterior"
Cohesion: 0.11
Nodes (8): Column, first, floors, WorldMapInterior, columns_, direction_, next_, pending_

### Community 50 - "WorldMapInteriorTileRequest"
Cohesion: 0.16
Nodes (10): WorldInteriorCapture, bsp_done, capture, models, request, WorldMapInteriorTileRequest, detail_level, key (+2 more)

### Community 51 - "upload_world_map_argb"
Cohesion: 0.15
Nodes (22): attach_panel(), pack_argb4444(), prepare_navigation_textures(), rebuild_panel(), upload_arrow(), upload_bezel(), upload_dimming(), upload_preview() (+14 more)

### Community 52 - "interior_map.cpp"
Cohesion: 0.09
Nodes (17): advance_enclosed_geometry(), world_map_interior_epoch(), WorldInteriorSurvey, enclosed, enclosed_geometry_done, epoch, feet, floor_change (+9 more)

### Community 53 - "Run"
Cohesion: 0.40
Nodes (3): Run, argb, count

### Community 54 - "world_map_npcs.cpp"
Cohesion: 0.25
Nodes (16): filter_option(), hidden_spell(), map_npc_services(), matches_script(), read_archolos_magic(), read_attitude_scripts(), read_combat_script_info(), read_inventory_rune() (+8 more)

### Community 55 - "engine/world_map.hpp"
Cohesion: 0.12
Nodes (13): oCWorld, WorldMapNavigation, custom_pin, destination, npc, remaining, route_head, route_revision (+5 more)

### Community 56 - "world_map.cpp"
Cohesion: 0.07
Nodes (59): browse_exploration(), world_map_interior_plan(), AtlasKey, baseline_level(), can_open_map(), clear_interior_tiles(), clear_world_map_tiles(), close_world_map() (+51 more)

### Community 58 - "Texture"
Cohesion: 0.20
Nodes (7): Texture::fully_transparent(), Texture, height_, max_mip_side, max_side, pixels_, width_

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
Nodes (42): cursor_over_map_ui(), PinsLayout, button, control_height, description_label, dialog, fields, gap (+34 more)

### Community 64 - "engine/exploration.cpp"
Cohesion: 0.12
Nodes (21): configure_hooks(), CopyToCurrent, exploration_fog_tile(), install_exploration_hooks(), on_copy_to_current(), on_save(), remove_exploration_hooks(), reset_exploration() (+13 more)

### Community 65 - "settings_menu_scroll.cpp"
Cohesion: 0.30
Nodes (10): cursor_position(), drag_to(), font_height(), keep_selection_visible(), measure(), move_y(), render_settings_menu(), sample_scrollbar_colors() (+2 more)

### Community 66 - "TerrainRequest"
Cohesion: 0.06
Nodes (35): compose_terrain(), compose_terrain_frame(), elapsed_ms(), terrain_mask(), TerrainFrame, capacity, compose_ms, composed (+27 more)

### Community 67 - "map/exploration.cpp"
Cohesion: 0.30
Nodes (7): cell_at(), is_explored(), read_exploration(), read_value(), valid_position(), write_exploration(), write_value()

### Community 68 - "WorldMapRoute"
Cohesion: 0.24
Nodes (7): oCNpc, oCWorld, WorldMapRoute, first_nonwalking_point, npc_target, points, reaches_pin

### Community 69 - "update_world_map"
Cohesion: 0.09
Nodes (36): exploration_visible(), draw_minimap_pins(), navigation_pin_size(), add_pin_at(), reset_world_map_autorun(), set_world_map_autorun_input_enabled(), can_route_to_pin(), choose_search_result() (+28 more)

### Community 70 - "texture_for"
Cohesion: 0.27
Nodes (7): texture_for(), invisible_ocean_helper(), classic_face(), compiled_texture_name(), compiled_world_texture_name(), read_compiled_world_texture(), read_world_texture()

### Community 71 - "HudDimensions"
Cohesion: 0.15
Nodes (7): HudDimensions, height, texture_size, width, MinimapView, RamView, world_map_is_open()

### Community 72 - "HudTiming"
Cohesion: 0.17
Nodes (10): HudTiming, capture, compose, latency, since, texture, Timing, count (+2 more)

### Community 75 - "union_hud_probe.cpp"
Cohesion: 0.09
Nodes (39): update_union_hud_probe(), renderer_surface_lost(), clear_zoom_notice(), Clock, DecorationTilePixels, has_union_hud_tile(), hud_x(), InteriorTilePixels (+31 more)

### Community 76 - "ItemSearch"
Cohesion: 0.10
Nodes (20): ItemGroup, center, count, index, ItemSearch, categories, counts, dirty (+12 more)

### Community 78 - "main"
Cohesion: 0.21
Nodes (7): HudRowFilter, rows, source_rows, TileTap, local, tile, weight

### Community 81 - "TextureFormat"
Cohesion: 0.14
Nodes (14): TextureFormat, abgr8, argb1555, argb4444, argb8, bgr8, bgra8, dxt1 (+6 more)

### Community 82 - "interior_plan.hpp"
Cohesion: 0.18
Nodes (3): InteriorPlan, normalize_cached_background(), interior_overlay_argb()

### Community 83 - "WorldTextureCache"
Cohesion: 0.14
Nodes (8): Entry, position, texture, WorldTextureCache, budget, bytes, order, textures

### Community 84 - "TileKey"
Cohesion: 0.12
Nodes (17): needs_union_hud_decorations(), needs_union_hud_detail(), FogView, fade_time, first, last, revision, HudTileBounds (+9 more)

### Community 85 - "ItemSource"
Cohesion: 0.22
Nodes (8): ItemTarget, instance, source, token, ItemSource, chest, ground, treasure

### Community 86 - "Pin"
Cohesion: 0.13
Nodes (14): NpcLink, session, symbol, unique, Pin, description, floor, hidden (+6 more)

### Community 88 - "tile_disk_cache.hpp"
Cohesion: 0.20
Nodes (3): HudTile, key, pixels

### Community 89 - "language.cpp"
Cohesion: 0.19
Nodes (9): catalog(), cycle(), display_name(), encode(), field(), identify(), initialize(), refresh() (+1 more)

### Community 91 - "bsp_capture.cpp"
Cohesion: 0.12
Nodes (21): begin_minimap_load(), capture_minimap_frame(), capture_union_bmp_once(), Clock, copy_vector(), fingerprint_polygon(), invalidate(), is_baked_canopy_backface() (+13 more)

### Community 93 - "PolygonBounds"
Cohesion: 0.10
Nodes (17): interior_stamp(), InteriorTileEntry, pixels, stamp, InteriorTileStamp, cells, hash, PolygonBounds (+9 more)

### Community 94 - "uint64_t"
Cohesion: 0.14
Nodes (18): cache_portrait(), DetailHeader, assets, checksum, level, revision, version, x (+10 more)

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
Cohesion: 0.12
Nodes (12): AtlasSchedule, leaves_, ready_, remaining_, AtlasWork, cost_, finished_, total_ (+4 more)

### Community 100 - "MinimapRouteLayer"
Cohesion: 0.18
Nodes (11): MinimapRouteLayer, coverage, fog_revision, half, offset, pixels, projection, retry (+3 more)

### Community 102 - "Region"
Cohesion: 0.11
Nodes (15): AtlasCapture, capture, models, terrain_done, DecorationCapture, capture, complete, key (+7 more)

### Community 103 - "CachedHudTile"
Cohesion: 0.20
Nodes (10): Candidate, cached, geometry, region, CachedHudTile, geometry, tile, save_disk_tile() (+2 more)

### Community 104 - "plugin.cpp"
Cohesion: 0.10
Nodes (20): end_minimap_load(), minimap_is_loading(), oCGame, set_flat_minimap(), oCGame, zCRnd_D3D, captures_map(), configure_hooks() (+12 more)

### Community 105 - "redraw_terrain"
Cohesion: 0.21
Nodes (16): exploration_enabled(), exploration_revision(), hud_dimensions(), hud_terrain_radius(), HudFormat, dithered, full_color, layered (+8 more)

### Community 106 - "map/exploration.cpp"
Cohesion: 0.12
Nodes (16): current_tiles(), exploration_bands(), exploration_tiles(), exploration_bit(), exploration_radius_meters(), ExplorationBand, bottom, spans (+8 more)

### Community 107 - "TileDiskCache"
Cohesion: 0.14
Nodes (10): discard_tile_disk_reads(), TileDiskCache, changed_, mutex_, pending_, ready_, serial_, stopped_ (+2 more)

### Community 108 - "world_map_npcs.hpp"
Cohesion: 0.10
Nodes (20): MapNpcAttack, base_spell_damage, damage, name, spell_levels, MapNpcDamage, by_type, maximum (+12 more)

### Community 109 - "world_map_pins.hpp"
Cohesion: 0.24
Nodes (6): follow(), read(), refresh_links(), unique_instance(), write(), zCTexture

### Community 110 - "ExplorationFade"
Cohesion: 0.29
Nodes (5): exploration_fades(), ExplorationFade, bands, start, tiles

### Community 112 - "ram_overlay.hpp"
Cohesion: 0.31
Nodes (5): RamTiles, bytes, seen, update_ram_overlay(), count_atlas_pixels()

### Community 113 - "ItemPlacement"
Cohesion: 0.25
Nodes (5): ItemPlacement, dont_render, hidden, item, y

### Community 115 - "TileValidation"
Cohesion: 0.18
Nodes (10): TileValidation, active, candidates, leaf_index, poly_index, polygons, read_ms, started (+2 more)

### Community 116 - "time_point"
Cohesion: 0.22
Nodes (6): InteriorTileCache, overlaps(), overlaps_leaf(), prepare_world_interior(), step_tile(), update_interior_tiles()

### Community 117 - "refresh_map_npcs"
Cohesion: 0.33
Nodes (9): Attitude, attitude_to_hero(), copy_position(), engine_activation_position(), map_attitude(), refresh_map_npcs(), routine_position(), valid_ai_variable() (+1 more)

### Community 118 - "ControlsLayout"
Cohesion: 0.22
Nodes (8): ControlsLayout, button, column_gap, input_width, line_height, padding, panel, section_gap

### Community 119 - "Capture"
Cohesion: 0.12
Nodes (16): Capture, decoded, detailed, faces, flat, forward, frames, leaf_index (+8 more)

### Community 120 - "main"
Cohesion: 0.21
Nodes (16): hud_distance_to_tile(), hud_fade_weight(), hud_filter_axis(), hud_filter_pixel(), hud_filter_radius(), hud_mix_overlay(), hud_mix_rgb(), hud_tile_at() (+8 more)

### Community 122 - "TileLayers"
Cohesion: 0.11
Nodes (18): TerrainPixels, TileLayers, decoration_weight, decorations, detail_weight, detailed_decorations, detailed_floor, detailed_previous_floor (+10 more)

### Community 123 - "map_preview_tests.cpp"
Cohesion: 0.16
Nodes (3): npc_marker_position(), npc_route_target_moved(), npc_search_key()

### Community 125 - "ColorSample"
Cohesion: 0.17
Nodes (9): ColorSample, b, g, r, weight, ScrollbarColors, edge, thumb (+1 more)

### Community 126 - "RuneDamageLabel"
Cohesion: 0.22
Nodes (9): DamageBound, maximum, minimum, single, RuneDamageLabel, bound, display_type, text (+1 more)

### Community 127 - "map/world_map.hpp"
Cohesion: 0.33
Nodes (6): world_map_detail_level(), world_map_has_sharper_coverage(), world_map_tile_at(), world_map_tile_overlaps(), world_map_tile_region(), world_map_tile_side()

### Community 130 - "route_stroke.hpp"
Cohesion: 0.16
Nodes (10): clip_route_pixel_to_circle(), round_route(), route_coverage_argb(), route_line_position(), RouteCoverage, core, outline, RouteLinePosition (+2 more)

### Community 131 - "DiskTileBatch"
Cohesion: 0.32
Nodes (4): DiskTileBatch, read_ms, tiles, take_disk_tiles()

### Community 132 - "Point"
Cohesion: 0.09
Nodes (37): draw_compass_labels(), draw_hud_quad(), draw_player_arrow(), draw_square_fallback(), hud_depth(), hud_vertex(), dial, diamond() (+29 more)

### Community 133 - ".add_mesh"
Cohesion: 0.09
Nodes (15): Face, color, points, texture, Portrait, bottom, faces, left (+7 more)

### Community 135 - "preview.cpp"
Cohesion: 0.26
Nodes (6): edge(), finite(), MapVertex, position, uv, slope_shade()

### Community 136 - "ram_counter.cpp"
Cohesion: 0.28
Nodes (3): bettermap_live_bytes(), operator delete(), operator new()

### Community 140 - "CombatScriptInfo"
Cohesion: 0.12
Nodes (17): CombatScriptInfo, generic_rune_name, harmful_spell, has_immunity_marker, hidden_returning_spell, item_count_field, item_description_field, item_flags_field (+9 more)

### Community 143 - "main"
Cohesion: 0.14
Nodes (10): await_atlas(), check(), restore(), system_path(), TestInstallation, root, source, staged (+2 more)

### Community 144 - "world_map_portrait.cpp"
Cohesion: 0.24
Nodes (12): DetachedModel, exact_portrait(), has_compiled_visual(), load_detached_npc_model(), map_npc_portrait_key(), portrait_pixels(), release_map_npc_portrait_texture(), reset_map_npc_portraits() (+4 more)

### Community 147 - ".HandleEvent"
Cohesion: 0.29
Nodes (6): AtlasView, confirm_pin_dialog(), move_item_selection(), toggle_npc_search(), type_map_key(), type_npc_search_key()

### Community 149 - "world_map_items.cpp"
Cohesion: 0.09
Nodes (30): instructions(), item_name(), literal_string(), symbol_at(), classify(), dig_site(), dig_site_is_buried(), distance_to() (+22 more)

### Community 158 - "TileHeader"
Cohesion: 0.25
Nodes (7): TileHeader, checksum, format_id, geometry, world, x, z

### Community 159 - "InteriorTileCapture"
Cohesion: 0.11
Nodes (16): InteriorTileCapture, bsp_done, capture, keys, models, snapshot, stamp, InteriorMapSnapshot (+8 more)

### Community 163 - "log.hpp"
Cohesion: 0.12
Nodes (3): system_path(), migrate_cache_directory(), DllMain()

### Community 166 - "item_search.hpp"
Cohesion: 0.25
Nodes (5): oCWorld, zCRenderer, zCTexture, item_key(), plant_instance()

### Community 167 - "FloorTile"
Cohesion: 0.13
Nodes (15): floor_at_time(), FloorTile, current, detail, detail_arrived, detail_ready, previous, previous_detail (+7 more)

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
Nodes (7): world_map_max_zoom(), WorldMapCamera, bounds, center, opening_focus, viewport, zoom

### Community 178 - "Read"
Cohesion: 0.31
Nodes (6): Read, keys, serial, side, world, request_disk_tiles()

### Community 179 - "Sample"
Cohesion: 0.40
Nodes (5): Sample, key, position, queued, y

### Community 180 - "Pixels"
Cohesion: 0.15
Nodes (9): CreaturePortrait, ambiguous, model_asset, pixels, Pixels, argb, end_column, first_column (+1 more)

### Community 182 - ".Blit"
Cohesion: 0.19
Nodes (34): append_npc_protection(), bottom_map_button_row(), controls_layout(), draw_checkbox(), draw_controls(), draw_exploration_fog(), draw_interior_button(), draw_item_search() (+26 more)

### Community 183 - "Triangle"
Cohesion: 0.29
Nodes (7): Triangle, a, b, c, cursor, first, last

### Community 186 - "ControlHelpLine"
Cohesion: 0.67
Nodes (3): ControlHelpLine, action, input

### Community 188 - "optional"
Cohesion: 0.13
Nodes (23): draw_navigation_pin(), click_items(), click_map(), click_pins(), cursor_position(), destination_custom_pin(), DestinationClick, pin (+15 more)

### Community 190 - "LiveMap"
Cohesion: 0.29
Nodes (7): LiveMap, camera, enclosed, id, interior, pyramid, title

### Community 192 - "InventoryRune"
Cohesion: 0.40
Nodes (5): InventoryRune, damage_symbol, name, spell_id, types

### Community 194 - "tile_disk_cache.cpp"
Cohesion: 0.26
Nodes (10): Clock, map_installation_fingerprint(), read_tile(), slot_path(), staged_volume(), volume_header(), volume_name(), VolumeHeader (+2 more)

### Community 196 - "NpcPortraitTexture"
Cohesion: 0.38
Nodes (5): map_npc_portrait_texture(), NpcPortraitTexture, texture, uv, uploaded_portrait()

### Community 199 - "uint64_t"
Cohesion: 0.09
Nodes (21): append_npc_combat(), center_of(), InteriorOverview, level, pages, revisions, InteriorTile, last_seen (+13 more)

### Community 200 - "Texel"
Cohesion: 0.29
Nodes (5): set_world_map_interior_overview(), Texel, alpha, color, write_interior_overview_patch()

### Community 203 - "AtlasTile"
Cohesion: 0.33
Nodes (6): AtlasTile, fade_start, last_seen, pixels, retry_upload, texture

### Community 217 - "CachedPortrait"
Cohesion: 0.18
Nodes (10): CachedPortrait, appearance, has_model, pixels, CreatureAppearance, details, instance, PortraitAppearance (+2 more)

### Community 222 - "NpcLocation"
Cohesion: 0.50
Nodes (3): NpcLocation, routine, spawn

### Community 232 - "Language"
Cohesion: 0.33
Nodes (5): Language, code, iso, name, page

### Community 233 - "ScriptedRunes"
Cohesion: 0.50
Nodes (4): ScriptedRunes, guild, items, requires_magic

### Community 234 - "LegacyKey"
Cohesion: 0.67
Nodes (3): LegacyKey, code, name

### Community 239 - "NpcDestination"
Cohesion: 0.50
Nodes (4): NpcDestination, id, routed_approximate, routed_position

### Community 248 - "NpcSearch"
Cohesion: 0.14
Nodes (14): NpcSearch, confirm, dirty, first, hits, length, open, selected (+6 more)

### Community 252 - "CompassLabels"
Cohesion: 0.50
Nodes (4): CompassLabels, all, none, north_only

## Knowledge Gaps
- **878 isolated node(s):** `pixels`, `texture`, `last_seen`, `retry_upload`, `fade_start` (+873 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1219 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **129 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `Vec3` to `GroundItem`, `EnclosedFloorSurvey`, `.add_mesh`, `world_map_route.cpp`, `preview.cpp`, `InteriorPlan`, `hud_layout.cpp`, `world_map_items.cpp`, `world_map_autorun.cpp`, `MapNpc`, `Vec3`, `WorldMapInterior`, `WorldMapInteriorTileRequest`, `upload_world_map_argb`, `interior_map.cpp`, `Sample`, `Triangle`, `world_map.cpp`, `OceanCrop`, `engine/exploration.cpp`, `TerrainRequest`, `WorldMapRoute`, `world_map_interior.cpp`, `union_hud_probe.cpp`, `interior_plan.hpp`, `bsp_capture.cpp`, `NpcLocation`, `redraw_terrain`, `NpcDestination`, `time_point`, `refresh_map_npcs`, `Capture`, `main`, `map_preview_tests.cpp`?**
  _High betweenness centrality (0.111) - this node is a cross-community bridge._
- **Are the 93 inferred relationships involving `main()` (e.g. with `sun_blocker_name()` and `cropped_level()`) actually correct?**
  _`main()` has 93 INFERRED edges - model-reasoned connections that need verification._
- **What connects `pixels`, `texture`, `last_seen` to the rest of the system?**
  _878 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `TileModels` be split into smaller, more focused modules?**
  _Cohesion score 0.09333333333333334 - nodes in this community are weakly interconnected._
- **Why does `span` connect `texture.cpp` to `TileModels`, `World`, `route_stroke.hpp`, `.add_mesh`, `preview.cpp`, `world_map_items.cpp`, `Vec3`, `upload_world_map_argb`, `engine/world_map.hpp`, `npc_services.hpp`, `OceanCrop`, `tile_disk_cache.cpp`, `update_world_map`, `texture_for`, `Texel`, `interior_plan.hpp`, `TileKey`, `tile_disk_cache.hpp`, `bsp_capture.cpp`, `uint64_t`, `WorldMapTileId`, `map/exploration.cpp`, `world_map_npcs.hpp`, `world_map_pins.hpp`, `TileValidation`, `Capture`, `map/world_map.hpp`?**
  _High betweenness centrality (0.060) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `log_line()` (e.g. with `begin_union_hud_load()` and `capture_minimap_frame()`) actually correct?**
  _`log_line()` has 59 INFERRED edges - model-reasoned connections that need verification._
- **Should `GroundItem` be split into smaller, more focused modules?**
  _Cohesion score 0.13333333333333333 - nodes in this community are weakly interconnected._