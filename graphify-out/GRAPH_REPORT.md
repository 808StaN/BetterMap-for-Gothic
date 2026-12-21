# Graph Report - Gothic Minimap - union plugin  (2026-12-22)

## Corpus Check
- 96 files · ~154,490 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 10 file(s) not represented in the graph (top: .bat 4, (none) 1, .vm 1)

## Summary
- 2659 nodes · 5999 edges · 264 communities (136 shown, 128 thin omitted)
- Extraction: 90% EXTRACTED · 10% INFERRED · 0% AMBIGUOUS · INFERRED: 593 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `d37535c5`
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
- vector
- .HandleEvent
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
- TerrainRequest
- AtlasDisk
- world_map_interior.cpp
- hud.cpp
- upload_world_map_argb
- interior_map.cpp
- Run
- world_map_npcs.cpp
- WorldMapNavigation
- world_map.cpp
- .add
- Capture
- ItemKind
- npc_services.hpp
- MapNpcId
- OceanCrop
- MapRect
- engine/exploration.cpp
- settings_menu_scroll.cpp
- TerrainRequest
- DecorationCapture
- PolygonSurface
- update_world_map
- texture_for
- HudDimensions
- HudTiming
- WorldGeometry
- union_hud_probe.cpp
- ItemSearch
- main
- WorldMapRoute
- interior_plan.hpp
- Texture
- FogView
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
- .Blit
- TileValidation
- time_point
- refresh_map_npcs
- map_script.hpp
- WorldMapInteriorTileRequest
- main
- TileLayers
- npc_navigation.hpp
- ColorSample
- RuneDamageLabel
- system_path
- route_stroke.hpp
- Point
- .add_mesh
- generate-pin-art.py
- .rasterize
- ram_counter.cpp
- CombatScriptInfo
- TestInstallation
- NpcPortraitTexture
- Binding
- world_map_items.cpp
- TileHeader
- InteriorTileStamp
- log.hpp
- item_search.hpp
- FloorTile
- WorldMapLod
- Stage
- BetterMap on Steam Workshop
- WorldMapCamera
- world_map
- Portrait
- CreaturePortrait
- .Blit
- Triangle
- ItemFields
- LiveMap
- optional
- filesystem
- Edges
- InventoryRune
- tile_disk_cache.cpp
- world_map_portrait.cpp
- LegacyKey
- uint64_t
- route_line_position
- treasure_script.hpp
- world_map_portrait.cpp
- NpcLocation
- InventoryBehavior
- ScriptedRunes
- map_material.hpp
- NpcDestination
- DiskTileBatch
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
- `restore()` --calls--> `request_disk_tiles()`  [INFERRED]
  tests/tile_disk_cache_tests.cpp → src/engine/tile_disk_cache.cpp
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

## Communities (264 total, 128 thin omitted)

### Community 0 - "TileModels"
Cohesion: 0.09
Nodes (18): draw_model_surface(), TileModels, excluded, face, front_facing_canopy, leaf_index, node_index, node_visual_id (+10 more)

### Community 1 - "GroundItem"
Cohesion: 0.10
Nodes (14): GroundItem, amount, empty_site, instance, key, kind, locked, meters (+6 more)

### Community 2 - "World"
Cohesion: 0.15
Nodes (13): read(), Registry, snapshot(), World, bounds, center, extra_levels, level (+5 more)

### Community 3 - "EnclosedFloorSurvey"
Cohesion: 0.06
Nodes (23): Column, first, floors, EnclosedFloorSurvey::take_plan(), EnclosedFloorSurvey, columns_, floor_count_, next_ (+15 more)

### Community 4 - "WorldMapPyramid"
Cohesion: 0.21
Nodes (6): world_map_pyramid(), WorldMapPyramid, base_levels, bounds, max_extra, overview_level

### Community 5 - "world_map_route.cpp"
Cohesion: 0.23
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
Cohesion: 0.13
Nodes (18): log_line(), begin_union_hud_load(), end_union_hud_load(), begin_exploration_save_load(), Trace, after, start_tile_disk_cache(), CApplication (+10 more)

### Community 10 - "vector"
Cohesion: 0.11
Nodes (18): InteriorOverviewPage, dirty, has_floor, next_upload, pixels, texture, InteriorTile, last_seen (+10 more)

### Community 11 - ".HandleEvent"
Cohesion: 0.29
Nodes (6): AtlasView, confirm_pin_dialog(), move_item_selection(), toggle_npc_search(), type_map_key(), type_npc_search_key()

### Community 12 - "Gothic Minimap"
Cohesion: 0.13
Nodes (11): Compatibility diagnostics, Geometry proof, Standalone geometry proof, Floor-aware local maps, Technical implementation plan, BSP leaf and polygon collections, Engine research, Win32 build and CTest evidence (+3 more)

### Community 13 - "hud_layout.cpp"
Cohesion: 0.09
Nodes (36): arrow_screen_size(), argb(), arrow_at(), arrow_pixel(), arrow_texture_pixel(), bezel_at(), bezel_pixel(), destination_pin_at() (+28 more)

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
Cohesion: 0.06
Nodes (31): MapNpc, approximate, attacks, attitude, base_damage, can_talk, dexterity, guild (+23 more)

### Community 42 - "world_map_disk.cpp"
Cohesion: 0.14
Nodes (19): stop_tile_disk_cache(), discard_atlas_disk_work(), discard_visited_atlas(), open_atlas_archive(), open_visited_atlas(), publish_atlas_archive(), read_atlas_detail(), read_atlas_tiles() (+11 more)

### Community 43 - "Vec3"
Cohesion: 0.19
Nodes (19): span, set_route(), update_navigation(), Vec3, x, y, z, advance_world_map_route() (+11 more)

### Community 44 - "Archive"
Cohesion: 0.15
Nodes (11): HudTilePixels, map_tile_checksum(), Archive, assets_, current_details_, header_, input_, output_ (+3 more)

### Community 45 - "zoom_keys.cpp"
Cohesion: 0.18
Nodes (21): read_exploration_radius(), reset_settings_menu_scroll(), zCMenu, adjust_exploration_radius(), adjust_language(), check_activation_key_released(), configure_hook(), consume_menu_key() (+13 more)

### Community 46 - "Preview"
Cohesion: 0.09
Nodes (15): Preview::bmp(), Preview::overlay_pixels(), Preview, detail_size, floor_, height_, interior_above_floor, interior_below_floor (+7 more)

### Community 47 - "TerrainRequest"
Cohesion: 0.16
Nodes (14): compose_terrain(), compose_terrain_frame(), terrain_mask(), TerrainRequest, detailed, exploration, first, mode (+6 more)

### Community 48 - "AtlasDisk"
Cohesion: 0.09
Nodes (18): AtlasDisk, changed_, generation_, mutex_, pending_, result_, stopped_, thread_ (+10 more)

### Community 49 - "world_map_interior.cpp"
Cohesion: 0.12
Nodes (8): EnclosedFloorSurvey::project_batch(), EnclosedFloorSurvey::rasterize_batch(), WorldMapInterior::WorldMapInterior(), WorldMapInterior, columns_, direction_, next_, pending_

### Community 50 - "hud.cpp"
Cohesion: 0.20
Nodes (14): can_draw(), clear_minimap_page(), copy_vector(), draw_map(), draw_minimap_hud(), draw_square(), release(), release_minimap_hud() (+6 more)

### Community 51 - "upload_world_map_argb"
Cohesion: 0.27
Nodes (13): pack_argb4444(), prepare_navigation_textures(), upload_arrow(), upload_bezel(), upload_dimming(), upload_surface(), upload_world_map_argb(), upload_world_map_rgb() (+5 more)

### Community 52 - "interior_map.cpp"
Cohesion: 0.05
Nodes (45): advance_enclosed_geometry(), begin_plan(), Clock, collect_interior_waypoints(), confirm_floor_change(), confirm_mode(), different_floor(), focus_world_interior() (+37 more)

### Community 53 - "Run"
Cohesion: 0.33
Nodes (3): Run, argb, count

### Community 54 - "world_map_npcs.cpp"
Cohesion: 0.25
Nodes (16): filter_option(), hidden_spell(), map_npc_services(), matches_script(), read_archolos_magic(), read_attitude_scripts(), read_combat_script_info(), read_inventory_rune() (+8 more)

### Community 55 - "WorldMapNavigation"
Cohesion: 0.22
Nodes (7): WorldMapNavigation, custom_pin, destination, npc, remaining, route_head, route_revision

### Community 56 - "world_map.cpp"
Cohesion: 0.08
Nodes (46): browse_exploration(), append_npc_combat(), AtlasKey, baseline_level(), clear_interior_tiles(), clear_world_map_tiles(), ControlHelpLine, action (+38 more)

### Community 57 - ".add"
Cohesion: 0.17
Nodes (8): Candidate, cached, geometry, region, slot_path(), TileFingerprint, value, pin_world_identity()

### Community 58 - "Capture"
Cohesion: 0.11
Nodes (18): AtlasCapture, capture, models, terrain_done, Capture, decoded, detailed, faces (+10 more)

### Community 59 - "ItemKind"
Cohesion: 0.15
Nodes (13): ItemKind, ammo, armor, chest, document, food, jewelry, other (+5 more)

### Community 60 - "npc_services.hpp"
Cohesion: 0.08
Nodes (45): available(), calls_teaching(), checks_unlearned(), Code, evaluate(), evaluate_guard(), Function, code (+37 more)

### Community 61 - "MapNpcId"
Cohesion: 0.26
Nodes (12): MapNpcId, instance, token, find_portrait_npc(), inspect_appearance(), log_portrait_status(), model_asset(), npc_model() (+4 more)

### Community 62 - "OceanCrop"
Cohesion: 0.14
Nodes (12): OceanCrop, budget, dry, land, left, north, right, side (+4 more)

### Community 63 - "MapRect"
Cohesion: 0.04
Nodes (49): ControlsLayout, button, column_gap, input_width, line_height, padding, panel, section_gap (+41 more)

### Community 64 - "engine/exploration.cpp"
Cohesion: 0.12
Nodes (23): configure_hooks(), CopyToCurrent, current_tiles(), exploration_fog_tile(), exploration_tiles(), install_exploration_hooks(), on_copy_to_current(), on_save() (+15 more)

### Community 65 - "settings_menu_scroll.cpp"
Cohesion: 0.29
Nodes (9): cursor_position(), drag_to(), font_height(), keep_selection_visible(), measure(), move_y(), render_settings_menu(), scroll_settings_menu() (+1 more)

### Community 66 - "TerrainRequest"
Cohesion: 0.08
Nodes (21): elapsed_ms(), TerrainFrame, capacity, compose_ms, composed, dimming, pixels, projection (+13 more)

### Community 67 - "DecorationCapture"
Cohesion: 0.25
Nodes (7): DecorationCapture, capture, complete, key, models, models_done, pixels

### Community 68 - "PolygonSurface"
Cohesion: 0.23
Nodes (9): fingerprint_polygon(), is_baked_canopy_backface(), map_polygon(), PolygonSurface, bounds, have_uv, points, read_polygon_surface() (+1 more)

### Community 69 - "update_world_map"
Cohesion: 0.10
Nodes (40): exploration_visible(), world_map_interior_plan(), draw_minimap_pins(), add_pin_at(), reset_world_map_autorun(), set_world_map_autorun_input_enabled(), can_open_map(), can_route_to_pin() (+32 more)

### Community 70 - "texture_for"
Cohesion: 0.30
Nodes (6): sample_scrollbar_colors(), invisible_ocean_helper(), compiled_texture_name(), compiled_world_texture_name(), read_compiled_world_texture(), read_world_texture()

### Community 71 - "HudDimensions"
Cohesion: 0.15
Nodes (7): HudDimensions, height, texture_size, width, MinimapView, RamView, world_map_is_open()

### Community 72 - "HudTiming"
Cohesion: 0.17
Nodes (10): HudTiming, capture, compose, latency, since, texture, Timing, count (+2 more)

### Community 74 - "WorldGeometry"
Cohesion: 0.25
Nodes (8): cropped_level(), WorldGeometry, high, leaves, low, polygons, init_world(), surface_extent()

### Community 75 - "union_hud_probe.cpp"
Cohesion: 0.09
Nodes (42): update_union_hud_probe(), renderer_surface_lost(), attach_panel(), clear_zoom_notice(), Clock, DecorationTilePixels, floor_at_time(), has_union_hud_tile() (+34 more)

### Community 76 - "ItemSearch"
Cohesion: 0.10
Nodes (20): ItemGroup, center, count, index, ItemSearch, categories, counts, dirty (+12 more)

### Community 78 - "main"
Cohesion: 0.20
Nodes (9): hud_filter_axis(), hud_filter_pixel(), HudRowFilter, rows, source_rows, TileTap, local, tile (+1 more)

### Community 81 - "WorldMapRoute"
Cohesion: 0.22
Nodes (7): oCNpc, oCWorld, WorldMapRoute, first_nonwalking_point, npc_target, points, reaches_pin

### Community 82 - "interior_plan.hpp"
Cohesion: 0.12
Nodes (9): oCWorld, WorldMapTileRequest, keys, level, nearest, zCTexture, InteriorPlan, normalize_cached_background() (+1 more)

### Community 83 - "Texture"
Cohesion: 0.06
Nodes (40): Entry, position, texture, texture_for(), WorldTextureCache, budget, bytes, order (+32 more)

### Community 84 - "FogView"
Cohesion: 0.33
Nodes (5): FogView, fade_time, first, last, revision

### Community 85 - "ItemSource"
Cohesion: 0.22
Nodes (8): ItemTarget, instance, source, token, ItemSource, chest, ground, treasure

### Community 86 - "Pin"
Cohesion: 0.15
Nodes (13): NpcLink, session, symbol, unique, Pin, description, floor, hidden (+5 more)

### Community 88 - "tile_disk_cache.hpp"
Cohesion: 0.13
Nodes (9): HudTile, key, pixels, is_world_save(), read_world_geometry(), level, revision, mounted_geometry() (+1 more)

### Community 89 - "language.cpp"
Cohesion: 0.13
Nodes (14): catalog(), cycle(), display_name(), encode(), field(), identify(), initialize(), Language (+6 more)

### Community 91 - "bsp_capture.cpp"
Cohesion: 0.24
Nodes (10): begin_minimap_load(), capture_minimap_frame(), capture_union_bmp_once(), Clock, copy_vector(), InteriorTileCache, invalidate(), reset_minimap_capture() (+2 more)

### Community 93 - "PolygonBounds"
Cohesion: 0.18
Nodes (10): PolygonBounds, max_x, max_z, min_x, min_z, PolygonStamp, applied, bounds (+2 more)

### Community 94 - "uint64_t"
Cohesion: 0.14
Nodes (18): cache_portrait(), DetailHeader, assets, checksum, level, revision, version, x (+10 more)

### Community 95 - "Command"
Cohesion: 0.17
Nodes (12): Command, detail, details, operation, pixels, read_only, rebuild, requested (+4 more)

### Community 96 - "Row"
Cohesion: 0.11
Nodes (15): ItemPlacement, dont_render, hidden, item, y, Row, control, heading (+7 more)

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
Cohesion: 0.20
Nodes (9): PendingPage, image, region, set_minimap_page(), map_window(), Region, radius, x (+1 more)

### Community 103 - "CachedHudTile"
Cohesion: 0.18
Nodes (13): CachedHudTile, geometry, tile, Read, keys, serial, side, world (+5 more)

### Community 104 - "plugin.cpp"
Cohesion: 0.12
Nodes (18): end_minimap_load(), minimap_is_loading(), oCGame, set_flat_minimap(), oCGame, zCRnd_D3D, captures_map(), configure_hooks() (+10 more)

### Community 105 - "redraw_terrain"
Cohesion: 0.14
Nodes (22): exploration_enabled(), exploration_revision(), hud_dimensions(), hud_terrain_radius(), HudFormat, dithered, full_color, layered (+14 more)

### Community 106 - "map/exploration.cpp"
Cohesion: 0.10
Nodes (21): exploration_bands(), cell_at(), exploration_bit(), exploration_radius_meters(), ExplorationBand, bottom, spans, top (+13 more)

### Community 107 - "TileDiskCache"
Cohesion: 0.15
Nodes (10): discard_tile_disk_reads(), TileDiskCache, changed_, mutex_, pending_, ready_, serial_, stopped_ (+2 more)

### Community 108 - "world_map_npcs.hpp"
Cohesion: 0.09
Nodes (21): MapNpcAttack, base_spell_damage, damage, name, spell_levels, MapNpcDamage, by_type, maximum (+13 more)

### Community 109 - "world_map_pins.hpp"
Cohesion: 0.14
Nodes (6): follow(), read(), refresh_links(), unique_instance(), write(), zCTexture

### Community 110 - "ExplorationFade"
Cohesion: 0.29
Nodes (5): exploration_fades(), ExplorationFade, bands, start, tiles

### Community 112 - "ram_overlay.hpp"
Cohesion: 0.31
Nodes (5): RamTiles, bytes, seen, update_ram_overlay(), count_atlas_pixels()

### Community 113 - ".Blit"
Cohesion: 0.18
Nodes (14): draw_compass_labels(), draw_hud_quad(), draw_navigation_pin(), draw_player_arrow(), draw_square_fallback(), hud_depth(), hud_vertex(), navigation_pin_size() (+6 more)

### Community 115 - "TileValidation"
Cohesion: 0.18
Nodes (10): TileValidation, active, candidates, leaf_index, poly_index, polygons, read_ms, started (+2 more)

### Community 116 - "time_point"
Cohesion: 0.25
Nodes (5): overlaps(), overlaps_leaf(), prepare_world_interior(), step_tile(), update_interior_tiles()

### Community 117 - "refresh_map_npcs"
Cohesion: 0.33
Nodes (9): Attitude, attitude_to_hero(), copy_position(), engine_activation_position(), map_attitude(), refresh_map_npcs(), routine_position(), valid_ai_variable() (+1 more)

### Community 118 - "map_script.hpp"
Cohesion: 0.36
Nodes (7): instructions(), item_name(), literal_string(), symbol_at(), classify(), literal(), read_reward()

### Community 119 - "WorldMapInteriorTileRequest"
Cohesion: 0.16
Nodes (11): WorldInteriorCapture, bsp_done, capture, models, request, set_world_map_interior_overview(), WorldMapInteriorTileRequest, detail_level (+3 more)

### Community 120 - "main"
Cohesion: 0.11
Nodes (34): needs_union_hud_decorations(), needs_union_hud_detail(), hud_distance_to_tile(), hud_fade_weight(), hud_filter_radius(), hud_mix_overlay(), hud_mix_rgb(), hud_tile_at() (+26 more)

### Community 122 - "TileLayers"
Cohesion: 0.06
Nodes (26): TerrainPixels, TileLayers, decoration_weight, decorations, detail_weight, detailed_decorations, detailed_floor, detailed_previous_floor (+18 more)

### Community 123 - "npc_navigation.hpp"
Cohesion: 0.40
Nodes (3): npc_marker_position(), npc_route_target_moved(), npc_search_key()

### Community 125 - "ColorSample"
Cohesion: 0.17
Nodes (9): ColorSample, b, g, r, weight, ScrollbarColors, edge, thumb (+1 more)

### Community 126 - "RuneDamageLabel"
Cohesion: 0.22
Nodes (9): DamageBound, maximum, minimum, single, RuneDamageLabel, bound, display_type, text (+1 more)

### Community 127 - "system_path"
Cohesion: 0.25
Nodes (3): system_path(), DllMain(), read_stage()

### Community 130 - "route_stroke.hpp"
Cohesion: 0.22
Nodes (6): clip_route_pixel_to_circle(), round_route(), route_coverage_argb(), RouteCoverage, core, outline

### Community 132 - "Point"
Cohesion: 0.11
Nodes (26): cursor_position(), diamond(), draw_arrow(), draw_destination_pin(), draw_pin_icon(), draw_pin_sprite(), draw_route(), draw_triangle() (+18 more)

### Community 133 - ".add_mesh"
Cohesion: 0.15
Nodes (6): classic_face(), portrait_texture(), skin_positions(), skin_texture_state(), standing_animation(), standing_bones()

### Community 135 - ".rasterize"
Cohesion: 0.20
Nodes (7): palette(), edge(), finite(), MapVertex, position, uv, slope_shade()

### Community 136 - "ram_counter.cpp"
Cohesion: 0.28
Nodes (3): bettermap_live_bytes(), operator delete(), operator new()

### Community 140 - "CombatScriptInfo"
Cohesion: 0.12
Nodes (17): CombatScriptInfo, generic_rune_name, harmful_spell, has_immunity_marker, hidden_returning_spell, item_count_field, item_description_field, item_flags_field (+9 more)

### Community 143 - "TestInstallation"
Cohesion: 0.25
Nodes (5): TestInstallation, root, source, staged, steamapps

### Community 144 - "NpcPortraitTexture"
Cohesion: 0.39
Nodes (6): map_npc_portrait_texture(), NpcPortraitTexture, texture, uv, saved_portrait_texture(), uploaded_portrait()

### Community 147 - "Binding"
Cohesion: 0.33
Nodes (6): Binding, default_index, label_item, legacy_option, scan_code_option, value_item

### Community 149 - "world_map_items.cpp"
Cohesion: 0.20
Nodes (13): dig_site(), dig_site_is_buried(), distance_to(), map_item_exists(), near_waypoint(), on_ground(), read_rewards(), RewardSite (+5 more)

### Community 158 - "TileHeader"
Cohesion: 0.25
Nodes (7): TileHeader, checksum, format_id, geometry, world, x, z

### Community 159 - "InteriorTileStamp"
Cohesion: 0.12
Nodes (14): interior_stamp(), InteriorTileCapture, bsp_done, capture, keys, models, snapshot, stamp (+6 more)

### Community 166 - "item_search.hpp"
Cohesion: 0.36
Nodes (3): oCWorld, zCRenderer, zCTexture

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
Cohesion: 0.21
Nodes (6): WorldMapCamera, bounds, center, opening_focus, viewport, zoom

### Community 178 - "world_map"
Cohesion: 0.20
Nodes (8): AtlasDiskOperation, discard, open, publish, read, read_detail, write, write_detail

### Community 179 - "Portrait"
Cohesion: 0.15
Nodes (11): Face, color, points, texture, Portrait, bottom, faces, left (+3 more)

### Community 180 - "CreaturePortrait"
Cohesion: 0.33
Nodes (4): CreaturePortrait, ambiguous, model_asset, pixels

### Community 182 - ".Blit"
Cohesion: 0.17
Nodes (38): append_npc_protection(), bottom_map_button_row(), center_of(), controls_layout(), displayed_npc(), draw_checkbox(), draw_controls(), draw_interior_button() (+30 more)

### Community 183 - "Triangle"
Cohesion: 0.29
Nodes (7): Triangle, a, b, c, cursor, first, last

### Community 184 - "ItemFields"
Cohesion: 0.29
Nodes (6): ItemFields, base, category, description, flags, name

### Community 186 - "LiveMap"
Cohesion: 0.29
Nodes (7): LiveMap, camera, enclosed, id, interior, pyramid, title

### Community 188 - "optional"
Cohesion: 0.11
Nodes (25): destination_custom_pin(), DestinationClick, pin, pixel, tick, draw_custom_pins(), draw_interior_atlas(), for_display_route_segment() (+17 more)

### Community 191 - "Edges"
Cohesion: 0.40
Nodes (5): Edges, east, north, south, west

### Community 192 - "InventoryRune"
Cohesion: 0.40
Nodes (5): InventoryRune, damage_symbol, name, spell_id, types

### Community 194 - "tile_disk_cache.cpp"
Cohesion: 0.24
Nodes (8): Clock, map_installation_fingerprint(), read_tile(), staged_volume(), volume_header(), volume_name(), VolumeHeader, WorkshopSources

### Community 195 - "world_map_portrait.cpp"
Cohesion: 0.17
Nodes (10): DetachedModel, has_compiled_visual(), load_detached_npc_model(), release_map_npc_portrait_texture(), ReleasePrototype, ReleaseVisual, reset_map_npc_portraits(), upload_map_npc_portrait() (+2 more)

### Community 196 - "LegacyKey"
Cohesion: 0.67
Nodes (3): LegacyKey, code, name

### Community 199 - "uint64_t"
Cohesion: 0.15
Nodes (12): AtlasTile, fade_start, last_seen, pixels, retry_upload, texture, draw_exploration_fog(), fill_map_background() (+4 more)

### Community 200 - "route_line_position"
Cohesion: 0.50
Nodes (4): route_line_position(), RouteLinePosition, head, next

### Community 203 - "treasure_script.hpp"
Cohesion: 0.40
Nodes (4): inspect(), Instruction, op, value

### Community 217 - "world_map_portrait.cpp"
Cohesion: 0.11
Nodes (18): CachedPortrait, appearance, has_model, pixels, CreatureAppearance, details, instance, exact_portrait() (+10 more)

### Community 222 - "NpcLocation"
Cohesion: 0.50
Nodes (3): NpcLocation, routine, spawn

### Community 232 - "InventoryBehavior"
Cohesion: 0.50
Nodes (4): InventoryBehavior, hide, keep_position, move_left

### Community 233 - "ScriptedRunes"
Cohesion: 0.50
Nodes (4): ScriptedRunes, guild, items, requires_magic

### Community 239 - "NpcDestination"
Cohesion: 0.50
Nodes (4): NpcDestination, id, routed_approximate, routed_position

### Community 247 - "DiskTileBatch"
Cohesion: 0.33
Nodes (4): DiskTileBatch, read_ms, tiles, take_disk_tiles()

### Community 248 - "NpcSearch"
Cohesion: 0.14
Nodes (14): NpcSearch, confirm, dirty, first, hits, length, open, selected (+6 more)

### Community 252 - "CompassLabels"
Cohesion: 0.50
Nodes (4): CompassLabels, all, none, north_only

## Knowledge Gaps
- **877 isolated node(s):** `pixels`, `texture`, `last_seen`, `retry_upload`, `fade_start` (+872 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1217 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **128 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `Vec3` to `GroundItem`, `.raster`, `EnclosedFloorSurvey`, `.add_mesh`, `world_map_route.cpp`, `.rasterize`, `InteriorPlan`, `hud_layout.cpp`, `world_map_items.cpp`, `world_map_autorun.cpp`, `MapNpc`, `TerrainRequest`, `world_map_interior.cpp`, `hud.cpp`, `interior_map.cpp`, `Triangle`, `world_map.cpp`, `Capture`, `optional`, `engine/exploration.cpp`, `TerrainRequest`, `update_world_map`, `WorldGeometry`, `union_hud_probe.cpp`, `WorldMapRoute`, `interior_plan.hpp`, `bsp_capture.cpp`, `NpcLocation`, `Region`, `redraw_terrain`, `NpcDestination`, `time_point`, `refresh_map_npcs`, `WorldMapInteriorTileRequest`, `main`, `npc_navigation.hpp`?**
  _High betweenness centrality (0.103) - this node is a cross-community bridge._
- **Are the 93 inferred relationships involving `main()` (e.g. with `sun_blocker_name()` and `cropped_level()`) actually correct?**
  _`main()` has 93 INFERRED edges - model-reasoned connections that need verification._
- **What connects `pixels`, `texture`, `last_seen` to the rest of the system?**
  _877 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `TileModels` be split into smaller, more focused modules?**
  _Cohesion score 0.08831908831908832 - nodes in this community are weakly interconnected._
- **Why does `span` connect `Vec3` to `TileModels`, `World`, `WorldMapPyramid`, `.add_mesh`, `.rasterize`, `upload_world_map_argb`, `WorldMapNavigation`, `.add`, `npc_services.hpp`, `tile_disk_cache.cpp`, `PolygonSurface`, `update_world_map`, `route_line_position`, `treasure_script.hpp`, `interior_plan.hpp`, `Texture`, `tile_disk_cache.hpp`, `bsp_capture.cpp`, `uint64_t`, `WorldMapTileId`, `map/exploration.cpp`, `world_map_npcs.hpp`, `world_map_pins.hpp`, `TileValidation`, `map_script.hpp`, `WorldMapInteriorTileRequest`, `main`?**
  _High betweenness centrality (0.047) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `log_line()` (e.g. with `begin_union_hud_load()` and `capture_minimap_frame()`) actually correct?**
  _`log_line()` has 59 INFERRED edges - model-reasoned connections that need verification._
- **Should `GroundItem` be split into smaller, more focused modules?**
  _Cohesion score 0.1038961038961039 - nodes in this community are weakly interconnected._