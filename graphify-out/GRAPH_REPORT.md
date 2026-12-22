# Graph Report - Gothic Minimap - union plugin  (2026-12-22)

## Corpus Check
- 96 files · ~157,208 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 10 file(s) not represented in the graph (top: .bat 4, (none) 1, .vm 1)

## Summary
- 2702 nodes · 6069 edges · 249 communities (132 shown, 117 thin omitted)
- Extraction: 90% EXTRACTED · 10% INFERRED · 0% AMBIGUOUS · INFERRED: 600 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `1a161c44`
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
- world_map_pins.hpp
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
- AtlasDiskOperation
- interior_map.cpp
- ItemKind
- npc_services.hpp
- world_map_portrait.cpp
- OceanCrop
- MapRect
- engine/exploration.cpp
- WorldMapRoute
- TerrainRequest
- TextureFormat
- CachedPortrait
- update_world_map
- texture_for
- sample_npc_combat
- HudTiming
- engine/world_map.hpp
- WorldTextureCache
- union_hud_probe.cpp
- ItemSearch
- hud_tile.hpp
- Portrait
- interior_plan.hpp
- Texture
- Pixels
- ItemSource
- Pin
- SpellChargeSymbols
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
- algorithm
- treasure_box
- world_map_npcs.hpp
- WorldInteriorSurvey
- tile_disk_cache.cpp
- ram_overlay.hpp
- Sample
- TileValidation
- time_point
- PolygonBounds
- Candidate
- WorldMapPyramid
- TileLayers
- Run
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
- MapNpcId
- InteriorTileCapture
- world_map_items.cpp
- TileHeader
- NpcPortraitTexture
- Header
- Language
- ExplorationFade
- WorldMapLod
- BetterMap on Steam Workshop
- WorldMapCamera
- Rgb
- map_script.hpp
- .Blit
- AtlasCapture
- optional
- TileKey
- MapNpcAttitude
- bsp_capture.cpp
- ULONGLONG
- world_map_interior.cpp
- CreaturePortrait
- tile_disk_cache.hpp
- InventoryBehavior
- vector
- ItemFields
- istream
- Stage
- CompassLabels
- item_search.hpp
- .project_sample
- Triangle
- ReleasePrototype
- NpcTooltipLine
- ReleaseVisual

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
- `main()` --calls--> `map_installation_fingerprint()`  [INFERRED]
  tests/tile_disk_cache_tests.cpp → src/engine/tile_disk_cache.cpp
- `main()` --calls--> `save_disk_tile()`  [INFERRED]
  tests/tile_disk_cache_tests.cpp → src/engine/tile_disk_cache.cpp
- `main()` --calls--> `arrow_pixel()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/hud_layout.cpp
- `main()` --calls--> `arrow_texture_pixel()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/hud_layout.cpp
- `main()` --calls--> `bezel_pixel()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/hud_layout.cpp

## Import Cycles
- None detected.

## Communities (249 total, 117 thin omitted)

### Community 0 - "TileModels"
Cohesion: 0.09
Nodes (18): draw_model_surface(), TileModels, excluded, face, front_facing_canopy, leaf_index, node_index, node_visual_id (+10 more)

### Community 1 - "GroundItem"
Cohesion: 0.13
Nodes (12): GroundItem, amount, empty_site, instance, key, kind, locked, meters (+4 more)

### Community 2 - "World"
Cohesion: 0.15
Nodes (13): read(), Registry, snapshot(), World, bounds, center, extra_levels, level (+5 more)

### Community 3 - "EnclosedFloorSurvey"
Cohesion: 0.08
Nodes (15): EnclosedFloorSurvey::take_plan(), EnclosedFloorSurvey, columns_, floor_count_, next_, next_column_, origin_, pending_ (+7 more)

### Community 4 - "redraw_terrain"
Cohesion: 0.16
Nodes (20): exploration_enabled(), hud_dimensions(), hud_terrain_radius(), HudFormat, dithered, full_color, layered, square (+12 more)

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
Cohesion: 0.08
Nodes (17): log_line(), system_path(), end_union_hud_load(), read_stage(), Trace, after, start_tile_disk_cache(), DllMain() (+9 more)

### Community 10 - "plugin.cpp"
Cohesion: 0.10
Nodes (19): end_minimap_load(), minimap_is_loading(), oCGame, set_flat_minimap(), oCGame, zCRnd_D3D, captures_map(), configure_hooks() (+11 more)

### Community 11 - "unordered_map"
Cohesion: 0.17
Nodes (10): GeneratedLabel, output, title, Label, needs_skill, text, MenuValues, integers (+2 more)

### Community 12 - "Gothic Minimap"
Cohesion: 0.13
Nodes (11): Compatibility diagnostics, Geometry proof, Standalone geometry proof, Floor-aware local maps, Technical implementation plan, BSP leaf and polygon collections, Engine research, Win32 build and CTest evidence (+3 more)

### Community 13 - "hud_layout.cpp"
Cohesion: 0.08
Nodes (40): arrow_screen_size(), argb(), arrow_at(), arrow_pixel(), arrow_texture_pixel(), bezel_at(), bezel_pixel(), destination_pin_at() (+32 more)

### Community 14 - "World-aligned tiled HUD runtime evidence"
Cohesion: 0.40
Nodes (5): ARGB4444 ordered dithering fallback, HUD area filter and antialiasing, World-aligned tiled HUD runtime evidence, Union HUD runtime verification, Union tiled HUD probe

### Community 15 - "Layout"
Cohesion: 0.09
Nodes (26): cursor_position(), drag_to(), draw_scrollbar(), font_height(), keep_selection_visible(), Layout, back, back_y (+18 more)

### Community 16 - "Pinned Gothic API"
Cohesion: 0.50
Nodes (3): Pinned Gothic API, GothicMinimap build target, map_preview static library

### Community 17 - "Union paired flat and textured BMP probe"
Cohesion: 0.67
Nodes (3): Union paired BMP runtime verification, Union flat BMP probe, Union paired flat and textured BMP probe

### Community 39 - "world_map_pins.hpp"
Cohesion: 0.16
Nodes (6): follow(), read(), refresh_links(), unique_instance(), write(), zCTexture

### Community 40 - "world_map_autorun.cpp"
Cohesion: 0.06
Nodes (36): AutorunInput, can_run(), configure_hooks(), continue_running(), feet_position(), gameplay_available(), hold_world_map_enter(), InputState (+28 more)

### Community 41 - "MapNpc"
Cohesion: 0.07
Nodes (26): MapNpc, approximate, attacks, attitude, base_damage, can_talk, dexterity, guild (+18 more)

### Community 42 - "world_map_disk.cpp"
Cohesion: 0.21
Nodes (18): stop_tile_disk_cache(), cache_portrait(), discard_atlas_disk_work(), discard_visited_atlas(), open_atlas_archive(), open_visited_atlas(), portrait_hash(), portrait_path() (+10 more)

### Community 43 - "Vec3"
Cohesion: 0.17
Nodes (21): span, Vec3, x, y, z, inspect(), Instruction, op (+13 more)

### Community 44 - "Archive"
Cohesion: 0.14
Nodes (11): HudTilePixels, map_tile_checksum(), Archive, assets_, current_details_, header_, input_, output_ (+3 more)

### Community 45 - "zoom_keys.cpp"
Cohesion: 0.15
Nodes (22): read_exploration_radius(), reset_settings_menu_scroll(), adjust_exploration_radius(), adjust_language(), check_activation_key_released(), configure_hook(), consume_menu_key(), install_zoom_key_menu_hook() (+14 more)

### Community 46 - "Preview"
Cohesion: 0.09
Nodes (15): Preview::bmp(), Preview::overlay_pixels(), Preview, detail_size, floor_, height_, interior_above_floor, interior_below_floor (+7 more)

### Community 47 - "ExplorationFogTile"
Cohesion: 0.15
Nodes (8): FogTexture, fog, ready, texture, ExplorationFogTile::has_feather(), ExplorationFogTile, side, weights

### Community 48 - "AtlasDisk"
Cohesion: 0.09
Nodes (19): mutex, AtlasDisk, changed_, generation_, mutex_, pending_, result_, stopped_ (+11 more)

### Community 49 - "texture.cpp"
Cohesion: 0.35
Nodes (7): Byte, expand(), little16(), mix(), rgb565(), unpack(), unpack_block()

### Community 50 - "Capture"
Cohesion: 0.08
Nodes (25): Capture, decoded, detailed, faces, flat, forward, frames, leaf_index (+17 more)

### Community 51 - "upload_world_map_argb"
Cohesion: 0.19
Nodes (17): exploration_revision(), pack_argb4444(), prepare_navigation_route(), prepare_navigation_textures(), refresh_hud_textures(), upload_arrow(), upload_bezel(), upload_dimming() (+9 more)

### Community 52 - "hud.cpp"
Cohesion: 0.27
Nodes (11): can_draw(), clear_minimap_page(), copy_vector(), draw_map(), draw_minimap_hud(), draw_square(), release(), release_minimap_hud() (+3 more)

### Community 53 - "main"
Cohesion: 0.18
Nodes (21): hud_distance_to_tile(), hud_fade_weight(), hud_filter_radius(), hud_mix_overlay(), hud_mix_rgb(), hud_tile_at(), hud_tile_bounds(), hud_tile_region() (+13 more)

### Community 54 - "world_map_npcs.cpp"
Cohesion: 0.14
Nodes (24): Attitude, attitude_to_hero(), copy_position(), engine_activation_position(), filter_option(), has_four_spell_levels(), map_attitude(), map_npc_marker_fraction() (+16 more)

### Community 55 - "WorldMapNavigation"
Cohesion: 0.22
Nodes (7): WorldMapNavigation, custom_pin, destination, npc, remaining, route_head, route_revision

### Community 56 - "world_map.cpp"
Cohesion: 0.09
Nodes (37): AtlasKey, AtlasView, baseline_level(), choose_search_result(), confirm_pin_dialog(), ControlHelpLine, action, input (+29 more)

### Community 57 - "AtlasDiskOperation"
Cohesion: 0.20
Nodes (8): AtlasDiskOperation, discard, open, publish, read, read_detail, write, write_detail

### Community 58 - "interior_map.cpp"
Cohesion: 0.15
Nodes (18): begin_plan(), Clock, collect_interior_waypoints(), confirm_floor_change(), confirm_mode(), different_floor(), focus_world_interior(), has_roof() (+10 more)

### Community 59 - "ItemKind"
Cohesion: 0.13
Nodes (13): ItemKind, ammo, armor, chest, document, food, jewelry, other (+5 more)

### Community 60 - "npc_services.hpp"
Cohesion: 0.15
Nodes (29): available(), calls_teaching(), checks_unlearned(), Code, evaluate(), evaluate_guard(), Function, code (+21 more)

### Community 61 - "world_map_portrait.cpp"
Cohesion: 0.24
Nodes (15): DetachedModel, find_portrait_npc(), has_compiled_visual(), inspect_appearance(), load_detached_npc_model(), log_portrait_status(), model_asset(), npc_model() (+7 more)

### Community 62 - "OceanCrop"
Cohesion: 0.06
Nodes (28): cropped_level(), Edges, east, north, south, west, OceanCrop, budget (+20 more)

### Community 63 - "MapRect"
Cohesion: 0.04
Nodes (50): ControlsLayout, button, column_gap, input_width, line_height, padding, panel, section_gap (+42 more)

### Community 64 - "engine/exploration.cpp"
Cohesion: 0.10
Nodes (27): begin_exploration_save_load(), configure_hooks(), CopyToCurrent, current_tiles(), exploration_bands(), exploration_fog_tile(), exploration_tiles(), install_exploration_hooks() (+19 more)

### Community 65 - "WorldMapRoute"
Cohesion: 0.24
Nodes (7): oCNpc, oCWorld, WorldMapRoute, first_nonwalking_point, npc_target, points, reaches_pin

### Community 66 - "TerrainRequest"
Cohesion: 0.06
Nodes (34): compose_terrain(), compose_terrain_frame(), elapsed_ms(), terrain_mask(), TerrainFrame, capacity, compose_ms, composed (+26 more)

### Community 67 - "TextureFormat"
Cohesion: 0.14
Nodes (14): TextureFormat, abgr8, argb1555, argb4444, argb8, bgr8, bgra8, dxt1 (+6 more)

### Community 68 - "CachedPortrait"
Cohesion: 0.18
Nodes (10): CachedPortrait, appearance, has_model, pixels, CreatureAppearance, details, instance, PortraitAppearance (+2 more)

### Community 69 - "update_world_map"
Cohesion: 0.08
Nodes (44): exploration_visible(), world_map_interior_plan(), add_pin_at(), reset_world_map_autorun(), set_world_map_autorun_input_enabled(), can_open_map(), can_route_to_pin(), click_items() (+36 more)

### Community 70 - "texture_for"
Cohesion: 0.40
Nodes (6): sample_scrollbar_colors(), invisible_ocean_helper(), compiled_texture_name(), compiled_world_texture_name(), read_compiled_world_texture(), read_world_texture()

### Community 71 - "sample_npc_combat"
Cohesion: 0.42
Nodes (7): hidden_spell(), read_inventory_rune(), rune_damage(), rune_label(), sample_npc_combat(), spell_display_name(), lesson_title()

### Community 72 - "HudTiming"
Cohesion: 0.17
Nodes (10): HudTiming, capture, compose, latency, since, texture, Timing, count (+2 more)

### Community 73 - "engine/world_map.hpp"
Cohesion: 0.25
Nodes (6): oCWorld, WorldMapTileRequest, keys, level, nearest, zCTexture

### Community 74 - "WorldTextureCache"
Cohesion: 0.13
Nodes (9): Entry, position, texture, texture_for(), WorldTextureCache, budget, bytes, order (+1 more)

### Community 75 - "union_hud_probe.cpp"
Cohesion: 0.10
Nodes (35): begin_union_hud_load(), update_union_hud_probe(), renderer_surface_lost(), attach_panel(), clear_zoom_notice(), Clock, DecorationTilePixels, has_union_hud_tile() (+27 more)

### Community 76 - "ItemSearch"
Cohesion: 0.10
Nodes (20): ItemGroup, center, count, index, ItemSearch, categories, counts, dirty (+12 more)

### Community 78 - "hud_tile.hpp"
Cohesion: 0.20
Nodes (9): hud_filter_axis(), hud_filter_pixel(), HudRowFilter, rows, source_rows, TileTap, local, tile (+1 more)

### Community 81 - "Portrait"
Cohesion: 0.10
Nodes (14): classic_face(), Face, color, points, texture, Portrait, bottom, faces (+6 more)

### Community 82 - "interior_plan.hpp"
Cohesion: 0.18
Nodes (3): InteriorPlan, normalize_cached_background(), interior_overlay_argb()

### Community 83 - "Texture"
Cohesion: 0.15
Nodes (10): Texture::fully_transparent(), Texel, alpha, color, Texture, height_, max_mip_side, max_side (+2 more)

### Community 84 - "Pixels"
Cohesion: 0.17
Nodes (13): exact_portrait(), map_npc_portrait_key(), Pixels, argb, end_column, first_column, key, portrait_pixels() (+5 more)

### Community 85 - "ItemSource"
Cohesion: 0.22
Nodes (8): ItemTarget, instance, source, token, ItemSource, chest, ground, treasure

### Community 86 - "Pin"
Cohesion: 0.15
Nodes (13): NpcLink, session, symbol, unique, Pin, description, floor, hidden (+5 more)

### Community 88 - "SpellChargeSymbols"
Cohesion: 0.20
Nodes (10): SpellChargeSymbols, attribute, cast, debug, hero, instance_id, invest, log_category (+2 more)

### Community 89 - "language.cpp"
Cohesion: 0.19
Nodes (9): catalog(), cycle(), display_name(), encode(), field(), identify(), initialize(), refresh() (+1 more)

### Community 91 - "bsp_capture.cpp"
Cohesion: 0.24
Nodes (8): fingerprint_polygon(), is_baked_canopy_backface(), map_polygon(), PolygonSurface, bounds, have_uv, points, read_polygon_surface()

### Community 93 - "FloorTile"
Cohesion: 0.12
Nodes (16): floor_at_time(), FloorTile, current, detail, detail_arrived, detail_ready, previous, previous_detail (+8 more)

### Community 94 - "DetailHeader"
Cohesion: 0.25
Nodes (8): DetailHeader, assets, checksum, level, revision, version, x, z

### Community 95 - "Command"
Cohesion: 0.17
Nodes (12): Command, detail, details, operation, pixels, read_only, rebuild, requested (+4 more)

### Community 96 - "Row"
Cohesion: 0.11
Nodes (15): ItemPlacement, dont_render, hidden, item, y, Row, control, heading (+7 more)

### Community 97 - "array"
Cohesion: 0.13
Nodes (13): NpcAttitudeScripts, addon_world, attack_state, bandit_armor, current_level, has_bandit_disguise, ignores_armor, ignores_fake_guild (+5 more)

### Community 99 - "WorldMapTileId"
Cohesion: 0.11
Nodes (12): AtlasSchedule, leaves_, ready_, remaining_, AtlasWork, cost_, finished_, total_ (+4 more)

### Community 100 - "MinimapRouteLayer"
Cohesion: 0.17
Nodes (11): MinimapRouteLayer, coverage, fog_revision, half, offset, pixels, projection, retry (+3 more)

### Community 102 - "Region"
Cohesion: 0.12
Nodes (15): DecorationCapture, capture, complete, key, models, models_done, pixels, overlaps_leaf() (+7 more)

### Community 103 - "ArcholosMageLoadout"
Cohesion: 0.14
Nodes (14): ArcholosMageLoadout, chapter, concussion, current_world, fire_guild, fireball, ice_lance, lightning (+6 more)

### Community 104 - "InventoryRune"
Cohesion: 0.12
Nodes (15): InventoryRune, damage_symbol, name, spell_id, type_label, types, Rune, damage_symbol (+7 more)

### Community 105 - "HudDimensions"
Cohesion: 0.15
Nodes (7): HudDimensions, height, texture_size, width, MinimapView, RamView, world_map_is_open()

### Community 106 - "algorithm"
Cohesion: 0.33
Nodes (3): npc_marker_position(), npc_route_target_moved(), npc_search_key()

### Community 108 - "world_map_npcs.hpp"
Cohesion: 0.09
Nodes (21): MapNpcAttack, base_spell_damage, damage, name, spell_levels, MapNpcDamage, by_type, maximum (+13 more)

### Community 109 - "WorldInteriorSurvey"
Cohesion: 0.08
Nodes (20): advance_enclosed_geometry(), world_map_interior_epoch(), WorldInteriorSurvey, enclosed, enclosed_geometry_done, epoch, feet, floor_change (+12 more)

### Community 110 - "tile_disk_cache.cpp"
Cohesion: 0.07
Nodes (35): CachedHudTile, geometry, tile, Clock, discard_tile_disk_reads(), map_installation_fingerprint(), Read, keys (+27 more)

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
Cohesion: 0.30
Nodes (4): overlaps(), prepare_world_interior(), step_tile(), update_interior_tiles()

### Community 118 - "PolygonBounds"
Cohesion: 0.18
Nodes (10): PolygonBounds, max_x, max_z, min_x, min_z, PolygonStamp, applied, bounds (+2 more)

### Community 119 - "Candidate"
Cohesion: 0.50
Nodes (4): Candidate, cached, geometry, region

### Community 120 - "WorldMapPyramid"
Cohesion: 0.13
Nodes (13): LiveMap, camera, enclosed, id, interior, pyramid, title, world_map_pyramid() (+5 more)

### Community 122 - "TileLayers"
Cohesion: 0.07
Nodes (27): InteriorMapSnapshot, active, complete, layer, plan, InteriorPlan, oCNpc, oCWorld (+19 more)

### Community 123 - "Run"
Cohesion: 0.40
Nodes (3): Run, argb, count

### Community 125 - "ColorSample"
Cohesion: 0.17
Nodes (9): ColorSample, b, g, r, weight, ScrollbarColors, edge, thumb (+1 more)

### Community 126 - "TextSource"
Cohesion: 0.40
Nodes (5): TextSource, dialogue, item, literal, talent

### Community 127 - "NpcSearch"
Cohesion: 0.08
Nodes (23): InteriorOverviewPage, dirty, has_floor, next_upload, pixels, texture, NpcMarker, attitude (+15 more)

### Community 130 - "route_stroke.hpp"
Cohesion: 0.16
Nodes (10): clip_route_pixel_to_circle(), round_route(), route_coverage_argb(), route_line_position(), RouteCoverage, core, outline, RouteLinePosition (+2 more)

### Community 131 - "Binding"
Cohesion: 0.33
Nodes (6): Binding, default_index, label_item, legacy_option, scan_code_option, value_item

### Community 132 - ".Blit"
Cohesion: 0.16
Nodes (18): draw_compass_labels(), draw_hud_quad(), draw_minimap_pins(), draw_navigation_pin(), draw_player_arrow(), draw_square_fallback(), hud_depth(), hud_vertex() (+10 more)

### Community 133 - "WorldMapInterior"
Cohesion: 0.12
Nodes (8): Column, first, floors, WorldMapInterior, columns_, direction_, next_, pending_

### Community 135 - "algorithm"
Cohesion: 0.22
Nodes (7): palette(), edge(), finite(), MapVertex, position, uv, slope_shade()

### Community 136 - "ram_counter.cpp"
Cohesion: 0.28
Nodes (3): bettermap_live_bytes(), operator delete(), operator new()

### Community 140 - "CombatScriptInfo"
Cohesion: 0.07
Nodes (29): CombatScriptInfo, fire_lizard_id, generic_rune_name, harmful_spell, has_immunity_marker, hidden_returning_spell, item_count_field, item_description_field (+21 more)

### Community 143 - "main"
Cohesion: 0.13
Nodes (10): await_atlas(), check(), restore(), system_path(), TestInstallation, root, source, staged (+2 more)

### Community 144 - "MapNpcId"
Cohesion: 0.15
Nodes (11): NpcDestination, id, routed_approximate, routed_position, MapNpcId, instance, token, NpcSearchHit (+3 more)

### Community 147 - "InteriorTileCapture"
Cohesion: 0.12
Nodes (14): interior_stamp(), InteriorTileCapture, bsp_done, capture, keys, models, snapshot, stamp (+6 more)

### Community 149 - "world_map_items.cpp"
Cohesion: 0.21
Nodes (15): classify(), dig_site(), dig_site_is_buried(), distance_to(), literal(), map_item_exists(), near_waypoint(), on_ground() (+7 more)

### Community 158 - "TileHeader"
Cohesion: 0.25
Nodes (7): TileHeader, checksum, format_id, geometry, world, x, z

### Community 159 - "NpcPortraitTexture"
Cohesion: 0.39
Nodes (6): map_npc_portrait_texture(), NpcPortraitTexture, texture, uv, saved_portrait_texture(), uploaded_portrait()

### Community 163 - "Header"
Cohesion: 0.29
Nodes (6): Header, assets, revision, slots, version, world

### Community 166 - "Language"
Cohesion: 0.33
Nodes (5): Language, code, iso, name, page

### Community 167 - "ExplorationFade"
Cohesion: 0.14
Nodes (11): ExplorationFade, bands, start, tiles, ExplorationBand, bottom, spans, top (+3 more)

### Community 169 - "WorldMapLod"
Cohesion: 0.36
Nodes (4): WorldMapLod, from, start, target

### Community 173 - "BetterMap on Steam Workshop"
Cohesion: 0.40
Nodes (4): BetterMap on Steam Workshop, First upload only, Prepare a release, Updates

### Community 175 - "WorldMapCamera"
Cohesion: 0.19
Nodes (6): WorldMapCamera, bounds, center, opening_focus, viewport, zoom

### Community 178 - "Rgb"
Cohesion: 0.13
Nodes (21): exploration_fades(), diamond(), draw_arrow(), draw_destination_pin(), draw_exploration_fog(), draw_interior_atlas(), draw_pin_sprite(), draw_route() (+13 more)

### Community 180 - "map_script.hpp"
Cohesion: 0.54
Nodes (5): instructions(), item_name(), literal_string(), symbol_at(), map_npc_services()

### Community 182 - ".Blit"
Cohesion: 0.19
Nodes (33): append_npc_protection(), bottom_map_button_row(), center_of(), controls_layout(), draw_checkbox(), draw_controls(), draw_interior_button(), draw_item_search() (+25 more)

### Community 183 - "AtlasCapture"
Cohesion: 0.40
Nodes (4): AtlasCapture, capture, models, terrain_done

### Community 188 - "optional"
Cohesion: 0.12
Nodes (22): click_pins(), destination_custom_pin(), DestinationClick, pin, pixel, tick, draw_custom_pins(), for_display_route_segment() (+14 more)

### Community 191 - "TileKey"
Cohesion: 0.11
Nodes (18): needs_union_hud_decorations(), needs_union_hud_detail(), FogView, fade_time, first, last, revision, HudTileBounds (+10 more)

### Community 195 - "MapNpcAttitude"
Cohesion: 0.40
Nodes (5): MapNpcAttitude, angry, friendly, hostile, neutral

### Community 197 - "bsp_capture.cpp"
Cohesion: 0.22
Nodes (12): begin_minimap_load(), capture_minimap_frame(), capture_union_bmp_once(), Clock, copy_vector(), InteriorTileCache, invalidate(), reset_minimap_capture() (+4 more)

### Community 199 - "ULONGLONG"
Cohesion: 0.08
Nodes (37): browse_exploration(), AtlasTile, fade_start, last_seen, pixels, retry_upload, texture, clear_interior_tiles() (+29 more)

### Community 203 - "CreaturePortrait"
Cohesion: 0.33
Nodes (4): CreaturePortrait, ambiguous, model_asset, pixels

### Community 217 - "tile_disk_cache.hpp"
Cohesion: 0.11
Nodes (7): migrate_cache_directory(), DiskTileBatch, read_ms, tiles, HudTile, key, pixels

### Community 232 - "InventoryBehavior"
Cohesion: 0.50
Nodes (4): InventoryBehavior, hide, keep_position, move_left

### Community 233 - "vector"
Cohesion: 0.10
Nodes (22): ArcholosMagic, always, concussion, death_ball, fireball, ice_lance, special_casters, user_field (+14 more)

### Community 235 - "ItemFields"
Cohesion: 0.29
Nodes (6): ItemFields, base, category, description, flags, name

### Community 236 - "istream"
Cohesion: 0.17
Nodes (13): cell_at(), exploration_bit(), exploration_radius_meters(), ExplorationProgress, ExplorationTiles, explored_bands(), is_explored(), read_exploration() (+5 more)

### Community 238 - "Stage"
Cohesion: 0.25
Nodes (8): Stage, AttachOnly, Capture, EndFrame, EndFrameWithoutRender, Hud, Loads, Render

### Community 243 - "CompassLabels"
Cohesion: 0.50
Nodes (4): CompassLabels, all, none, north_only

### Community 247 - "item_search.hpp"
Cohesion: 0.25
Nodes (5): oCWorld, zCRenderer, zCTexture, item_key(), plant_instance()

### Community 252 - "Triangle"
Cohesion: 0.29
Nodes (7): Triangle, a, b, c, cursor, first, last

### Community 254 - "NpcTooltipLine"
Cohesion: 0.29
Nodes (6): append_npc_combat(), npc_damage_label(), NpcTooltipLine, heading, indent, text

## Knowledge Gaps
- **913 isolated node(s):** `spell_id`, `damage_symbol`, `name`, `user_field`, `always` (+908 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1239 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **117 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `Vec3` to `GroundItem`, `EnclosedFloorSurvey`, `redraw_terrain`, `world_map_route.cpp`, `WorldMapInterior`, `algorithm`, `InteriorPlan`, `hud_layout.cpp`, `MapNpcId`, `world_map_items.cpp`, `world_map_autorun.cpp`, `MapNpc`, `Capture`, `hud.cpp`, `main`, `world_map_npcs.cpp`, `world_map.cpp`, `interior_map.cpp`, `optional`, `OceanCrop`, `engine/exploration.cpp`, `WorldMapRoute`, `TerrainRequest`, `bsp_capture.cpp`, `update_world_map`, `world_map_interior.cpp`, `union_hud_probe.cpp`, `Portrait`, `interior_plan.hpp`, `algorithm`, `WorldInteriorSurvey`, `Sample`, `time_point`, `Triangle`?**
  _High betweenness centrality (0.083) - this node is a cross-community bridge._
- **Are the 93 inferred relationships involving `main()` (e.g. with `sun_blocker_name()` and `cropped_level()`) actually correct?**
  _`main()` has 93 INFERRED edges - model-reasoned connections that need verification._
- **What connects `spell_id`, `damage_symbol`, `name` to the rest of the system?**
  _913 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `TileModels` be split into smaller, more focused modules?**
  _Cohesion score 0.09230769230769231 - nodes in this community are weakly interconnected._
- **Why does `span` connect `Vec3` to `TileModels`, `World`, `route_stroke.hpp`, `algorithm`, `world_map_pins.hpp`, `world_map_disk.cpp`, `texture.cpp`, `Capture`, `upload_world_map_argb`, `map_script.hpp`, `main`, `WorldMapNavigation`, `world_map.cpp`, `npc_services.hpp`, `OceanCrop`, `TileKey`, `engine/exploration.cpp`, `bsp_capture.cpp`, `update_world_map`, `engine/world_map.hpp`, `WorldTextureCache`, `Portrait`, `interior_plan.hpp`, `tile_disk_cache.hpp`, `bsp_capture.cpp`, `WorldMapTileId`, `world_map_npcs.hpp`, `tile_disk_cache.cpp`, `TileValidation`?**
  _High betweenness centrality (0.043) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `log_line()` (e.g. with `begin_union_hud_load()` and `capture_minimap_frame()`) actually correct?**
  _`log_line()` has 59 INFERRED edges - model-reasoned connections that need verification._
- **Should `GroundItem` be split into smaller, more focused modules?**
  _Cohesion score 0.13333333333333333 - nodes in this community are weakly interconnected._