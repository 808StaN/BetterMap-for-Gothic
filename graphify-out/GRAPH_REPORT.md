# Graph Report - Gothic Minimap - union plugin  (2026-12-22)

## Corpus Check
- 96 files · ~155,204 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 10 file(s) not represented in the graph (top: .bat 4, (none) 1, .vm 1)

## Summary
- 2662 nodes · 6003 edges · 258 communities (133 shown, 125 thin omitted)
- Extraction: 90% EXTRACTED · 10% INFERRED · 0% AMBIGUOUS · INFERRED: 593 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `504149e5`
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
- interior_map.cpp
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
- Capture
- upload_world_map_argb
- Point
- .add_mesh
- world_map_npcs.cpp
- engine/world_map.hpp
- release_texture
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
- world_map.cpp
- texture_for
- HudDimensions
- HudTiming
- TileKey
- union_hud_probe.cpp
- ItemSearch
- main
- TextureFormat
- interior_plan.hpp
- WorldTextureCache
- map/exploration.hpp
- ItemSource
- Pin
- tile_disk_cache.hpp
- language.cpp
- bsp_capture.cpp
- PolygonBounds
- DetailHeader
- Command
- Row
- array
- WorldMapTileId
- MinimapRouteLayer
- Region
- world_map_tile_request
- plugin.cpp
- redraw_terrain
- ExplorationBand
- .add
- world_map_npcs.hpp
- world_map_pins.hpp
- ExplorationFade
- ram_overlay.hpp
- ItemPlacement
- TileValidation
- time_point
- refresh_map_npcs
- PolygonSurface
- DecorationCapture
- main
- TileLayers
- map_script.hpp
- ColorSample
- RuneDamageLabel
- ItemFields
- route_stroke.hpp
- Binding
- .Blit
- .add_mesh
- generate-pin-art.py
- preview.cpp
- ram_counter.cpp
- CombatScriptInfo
- TestInstallation
- world_map_portrait.cpp
- read_pointer
- world_map_items.cpp
- TileHeader
- InteriorTileCapture
- log.hpp
- item_search.hpp
- FloorTile
- WorldMapLod
- InventoryBehavior
- BetterMap on Steam Workshop
- WorldMapCamera
- draw_pin_sprite
- FogTexture
- Pixels
- .Blit
- Triangle
- ControlHelpLine
- optional
- InventoryRune
- tile_disk_cache.cpp
- ReleasePrototype
- NpcPortraitTexture
- uint64_t
- span
- AtlasTile
- CachedPortrait
- NpcLocation
- ScriptedRunes
- LegacyKey
- NpcDestination
- NpcSearch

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
- `main()` --calls--> `sun_blocker_name()`  [INFERRED]
  tests/map_preview_tests.cpp → src/engine/map_material.hpp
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

## Communities (258 total, 125 thin omitted)

### Community 0 - "TileModels"
Cohesion: 0.09
Nodes (18): draw_model_surface(), TileModels, excluded, face, front_facing_canopy, leaf_index, node_index, node_visual_id (+10 more)

### Community 1 - "GroundItem"
Cohesion: 0.13
Nodes (12): GroundItem, amount, empty_site, instance, key, kind, locked, meters (+4 more)

### Community 2 - "World"
Cohesion: 0.11
Nodes (18): read(), Registry, snapshot(), World, bounds, center, extra_levels, level (+10 more)

### Community 3 - "EnclosedFloorSurvey"
Cohesion: 0.07
Nodes (18): Column, first, floors, EnclosedFloorSurvey::take_plan(), EnclosedFloorSurvey, columns_, floor_count_, next_ (+10 more)

### Community 4 - "WorldMapPyramid"
Cohesion: 0.13
Nodes (13): LiveMap, camera, enclosed, id, interior, pyramid, title, world_map_pyramid() (+5 more)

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
Nodes (22): log_line(), begin_union_hud_load(), end_union_hud_load(), begin_exploration_save_load(), install_exploration_hooks(), Trace, after, start_tile_disk_cache() (+14 more)

### Community 10 - "interior_map.cpp"
Cohesion: 0.05
Nodes (45): advance_enclosed_geometry(), begin_plan(), Clock, collect_interior_waypoints(), confirm_floor_change(), confirm_mode(), different_floor(), focus_world_interior() (+37 more)

### Community 11 - "texture.cpp"
Cohesion: 0.35
Nodes (7): Byte, expand(), little16(), mix(), rgb565(), unpack(), unpack_block()

### Community 12 - "Gothic Minimap"
Cohesion: 0.13
Nodes (11): Compatibility diagnostics, Geometry proof, Standalone geometry proof, Floor-aware local maps, Technical implementation plan, BSP leaf and polygon collections, Engine research, Win32 build and CTest evidence (+3 more)

### Community 13 - "hud_layout.cpp"
Cohesion: 0.14
Nodes (25): arrow_screen_size(), argb(), arrow_at(), arrow_pixel(), arrow_texture_pixel(), bezel_at(), bezel_pixel(), destination_pin_at() (+17 more)

### Community 14 - "World-aligned tiled HUD runtime evidence"
Cohesion: 0.40
Nodes (5): ARGB4444 ordered dithering fallback, HUD area filter and antialiasing, World-aligned tiled HUD runtime evidence, Union HUD runtime verification, Union tiled HUD probe

### Community 15 - "Layout"
Cohesion: 0.12
Nodes (13): Layout, back, back_y, bar_left, bar_width, bottom, count, left (+5 more)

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
Cohesion: 0.16
Nodes (23): cache_portrait(), discard_atlas_disk_work(), discard_visited_atlas(), Header, assets, revision, slots, version (+15 more)

### Community 43 - "Vec3"
Cohesion: 0.24
Nodes (16): Vec3, x, y, z, advance_world_map_route(), world_map_remaining_distance(), world_map_route_distance(), world_map_route_head() (+8 more)

### Community 44 - "Archive"
Cohesion: 0.14
Nodes (11): HudTilePixels, map_tile_checksum(), Archive, assets_, current_details_, header_, input_, output_ (+3 more)

### Community 45 - "zoom_keys.cpp"
Cohesion: 0.18
Nodes (21): read_exploration_radius(), reset_settings_menu_scroll(), zCMenu, adjust_exploration_radius(), adjust_language(), check_activation_key_released(), configure_hook(), consume_menu_key() (+13 more)

### Community 46 - "Preview"
Cohesion: 0.08
Nodes (18): PendingPage, image, region, Preview::bmp(), Preview::overlay_pixels(), Preview, detail_size, floor_ (+10 more)

### Community 47 - "ExplorationFogTile"
Cohesion: 0.22
Nodes (4): ExplorationFogTile::has_feather(), ExplorationFogTile, side, weights

### Community 48 - "AtlasDisk"
Cohesion: 0.09
Nodes (18): AtlasDisk, changed_, generation_, mutex_, pending_, result_, stopped_, thread_ (+10 more)

### Community 49 - "WorldMapInterior"
Cohesion: 0.10
Nodes (10): Sample, key, position, queued, y, WorldMapInterior, columns_, direction_ (+2 more)

### Community 50 - "Capture"
Cohesion: 0.08
Nodes (24): Capture, decoded, detailed, faces, flat, forward, frames, leaf_index (+16 more)

### Community 51 - "upload_world_map_argb"
Cohesion: 0.16
Nodes (20): attach_panel(), pack_argb4444(), prepare_navigation_textures(), upload_arrow(), upload_bezel(), upload_dimming(), upload_surface(), upload_world_map_argb() (+12 more)

### Community 52 - "Point"
Cohesion: 0.09
Nodes (21): heading_on_map(), hud_layout(), hud_pin_placement(), hud_rgb555(), HudLayout, center, half, HudPinPlacement (+13 more)

### Community 53 - ".add_mesh"
Cohesion: 0.18
Nodes (5): portrait_texture(), skin_positions(), skin_texture_state(), standing_animation(), standing_bones()

### Community 54 - "world_map_npcs.cpp"
Cohesion: 0.25
Nodes (16): filter_option(), hidden_spell(), map_npc_services(), matches_script(), read_archolos_magic(), read_attitude_scripts(), read_combat_script_info(), read_inventory_rune() (+8 more)

### Community 55 - "engine/world_map.hpp"
Cohesion: 0.12
Nodes (13): oCWorld, WorldMapNavigation, custom_pin, destination, npc, remaining, route_head, route_revision (+5 more)

### Community 56 - "release_texture"
Cohesion: 0.13
Nodes (26): browse_exploration(), clear_interior_tiles(), clear_world_map_tiles(), draw_exploration_fog(), draw_route(), for_display_route_segment(), InteriorOverview, level (+18 more)

### Community 57 - ".add"
Cohesion: 0.28
Nodes (3): TileFingerprint, value, pin_world_identity()

### Community 58 - "Texture"
Cohesion: 0.22
Nodes (7): Texture::fully_transparent(), Texture, height_, max_mip_side, max_side, pixels_, width_

### Community 59 - "ItemKind"
Cohesion: 0.11
Nodes (14): draw_item_icon(), ItemKind, ammo, armor, chest, document, food, jewelry (+6 more)

### Community 60 - "npc_services.hpp"
Cohesion: 0.08
Nodes (45): available(), calls_teaching(), checks_unlearned(), Code, evaluate(), evaluate_guard(), Function, code (+37 more)

### Community 61 - "MapNpcId"
Cohesion: 0.26
Nodes (12): MapNpcId, instance, token, find_portrait_npc(), inspect_appearance(), log_portrait_status(), model_asset(), npc_model() (+4 more)

### Community 62 - "OceanCrop"
Cohesion: 0.06
Nodes (27): cropped_level(), Edges, east, north, south, west, OceanCrop, budget (+19 more)

### Community 63 - "MapRect"
Cohesion: 0.04
Nodes (50): ControlsLayout, button, column_gap, input_width, line_height, padding, panel, section_gap (+42 more)

### Community 64 - "engine/exploration.cpp"
Cohesion: 0.11
Nodes (23): configure_hooks(), CopyToCurrent, current_tiles(), exploration_fades(), exploration_fog_tile(), exploration_revision(), exploration_tiles(), on_copy_to_current() (+15 more)

### Community 65 - "settings_menu_scroll.cpp"
Cohesion: 0.20
Nodes (11): cursor_position(), drag_to(), draw_scrollbar(), font_height(), keep_selection_visible(), measure(), move_y(), render_settings_menu() (+3 more)

### Community 66 - "TerrainRequest"
Cohesion: 0.06
Nodes (35): compose_terrain(), compose_terrain_frame(), elapsed_ms(), terrain_mask(), TerrainFrame, capacity, compose_ms, composed (+27 more)

### Community 67 - "map/exploration.cpp"
Cohesion: 0.38
Nodes (5): ExplorationProgress, read_exploration(), read_value(), write_exploration(), write_value()

### Community 68 - "WorldMapRoute"
Cohesion: 0.24
Nodes (7): oCNpc, oCWorld, WorldMapRoute, first_nonwalking_point, npc_target, points, reaches_pin

### Community 69 - "world_map.cpp"
Cohesion: 0.08
Nodes (57): exploration_visible(), world_map_interior_plan(), draw_minimap_pins(), add_pin_at(), reset_world_map_autorun(), set_world_map_autorun_input_enabled(), can_open_map(), can_route_to_pin() (+49 more)

### Community 70 - "texture_for"
Cohesion: 0.26
Nodes (8): texture_for(), sample_scrollbar_colors(), invisible_ocean_helper(), classic_face(), compiled_texture_name(), compiled_world_texture_name(), read_compiled_world_texture(), read_world_texture()

### Community 71 - "HudDimensions"
Cohesion: 0.15
Nodes (7): HudDimensions, height, texture_size, width, MinimapView, RamView, world_map_is_open()

### Community 72 - "HudTiming"
Cohesion: 0.17
Nodes (10): HudTiming, capture, compose, latency, since, texture, Timing, count (+2 more)

### Community 74 - "TileKey"
Cohesion: 0.12
Nodes (16): needs_union_hud_decorations(), needs_union_hud_detail(), hud_distance_to_tile(), hud_tile_bounds(), hud_tile_region(), HudTileBounds, first, last (+8 more)

### Community 75 - "union_hud_probe.cpp"
Cohesion: 0.08
Nodes (42): update_union_hud_probe(), set_exploration_animations(), set_exploration_enabled(), set_exploration_radius(), renderer_surface_lost(), clear_zoom_notice(), Clock, CompassLabels (+34 more)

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
Cohesion: 0.14
Nodes (6): Run, argb, count, InteriorPlan, normalize_cached_background(), interior_overlay_argb()

### Community 83 - "WorldTextureCache"
Cohesion: 0.14
Nodes (8): Entry, position, texture, WorldTextureCache, budget, bytes, order, textures

### Community 84 - "map/exploration.hpp"
Cohesion: 0.23
Nodes (9): cell_at(), exploration_bit(), exploration_radius_meters(), ExplorationTiles, explored_bands(), is_explored(), reveal_exploration(), valid_position() (+1 more)

### Community 85 - "ItemSource"
Cohesion: 0.22
Nodes (8): ItemTarget, instance, source, token, ItemSource, chest, ground, treasure

### Community 86 - "Pin"
Cohesion: 0.13
Nodes (14): NpcLink, session, symbol, unique, Pin, description, floor, hidden (+6 more)

### Community 88 - "tile_disk_cache.hpp"
Cohesion: 0.13
Nodes (11): HudTile, key, pixels, AtlasDiskOperation, discard, open, publish, read (+3 more)

### Community 89 - "language.cpp"
Cohesion: 0.12
Nodes (14): catalog(), cycle(), display_name(), encode(), field(), identify(), initialize(), Language (+6 more)

### Community 91 - "bsp_capture.cpp"
Cohesion: 0.21
Nodes (11): begin_minimap_load(), capture_minimap_frame(), capture_union_bmp_once(), Clock, copy_vector(), InteriorTileCache, invalidate(), step() (+3 more)

### Community 93 - "PolygonBounds"
Cohesion: 0.13
Nodes (12): interior_stamp(), InteriorTileEntry, pixels, stamp, InteriorTileStamp, cells, hash, PolygonStamp (+4 more)

### Community 94 - "DetailHeader"
Cohesion: 0.25
Nodes (8): DetailHeader, assets, checksum, level, revision, version, x, z

### Community 95 - "Command"
Cohesion: 0.17
Nodes (12): Command, detail, details, operation, pixels, read_only, rebuild, requested (+4 more)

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
Cohesion: 0.16
Nodes (9): AtlasCapture, capture, models, terrain_done, overlaps_leaf(), Region, radius, x (+1 more)

### Community 103 - "world_map_tile_request"
Cohesion: 0.27
Nodes (12): AtlasKey, baseline_level(), detail_level(), eviction_candidate(), finest_level(), for_visible_tiles(), has_sharper_coverage(), set_world_map_tile() (+4 more)

### Community 104 - "plugin.cpp"
Cohesion: 0.06
Nodes (40): end_minimap_load(), minimap_is_loading(), oCGame, reset_minimap_capture(), set_flat_minimap(), can_draw(), clear_minimap_page(), copy_vector() (+32 more)

### Community 105 - "redraw_terrain"
Cohesion: 0.21
Nodes (16): exploration_enabled(), hud_dimensions(), hud_terrain_radius(), HudFormat, dithered, full_color, layered, square (+8 more)

### Community 106 - "ExplorationBand"
Cohesion: 0.20
Nodes (8): exploration_bands(), ExplorationBand, bottom, spans, top, ExplorationSpan, left, right

### Community 107 - ".add"
Cohesion: 0.35
Nodes (6): fingerprint_polygon(), is_baked_canopy_backface(), map_polygon(), read_polygon_surface(), sun_blocker(), sun_blocker_name()

### Community 108 - "world_map_npcs.hpp"
Cohesion: 0.10
Nodes (20): MapNpcAttack, base_spell_damage, damage, name, spell_levels, MapNpcDamage, by_type, maximum (+12 more)

### Community 109 - "world_map_pins.hpp"
Cohesion: 0.12
Nodes (6): follow(), read(), refresh_links(), unique_instance(), write(), zCTexture

### Community 110 - "ExplorationFade"
Cohesion: 0.40
Nodes (4): ExplorationFade, bands, start, tiles

### Community 112 - "ram_overlay.hpp"
Cohesion: 0.31
Nodes (5): RamTiles, bytes, seen, update_ram_overlay(), count_atlas_pixels()

### Community 113 - "ItemPlacement"
Cohesion: 0.25
Nodes (5): ItemPlacement, dont_render, hidden, item, y

### Community 115 - "TileValidation"
Cohesion: 0.13
Nodes (14): Candidate, cached, geometry, region, TileValidation, active, candidates, leaf_index (+6 more)

### Community 116 - "time_point"
Cohesion: 0.30
Nodes (4): overlaps(), prepare_world_interior(), step_tile(), update_interior_tiles()

### Community 117 - "refresh_map_npcs"
Cohesion: 0.33
Nodes (9): Attitude, attitude_to_hero(), copy_position(), engine_activation_position(), map_attitude(), refresh_map_npcs(), routine_position(), valid_ai_variable() (+1 more)

### Community 118 - "PolygonSurface"
Cohesion: 0.18
Nodes (9): PolygonBounds, max_x, max_z, min_x, min_z, PolygonSurface, bounds, have_uv (+1 more)

### Community 119 - "DecorationCapture"
Cohesion: 0.29
Nodes (7): DecorationCapture, capture, complete, key, models, models_done, pixels

### Community 120 - "main"
Cohesion: 0.16
Nodes (21): hud_fade_weight(), hud_filter_axis(), hud_filter_pixel(), hud_filter_radius(), hud_mix_overlay(), hud_mix_rgb(), hud_world_radius(), hud_zoom_after_hold() (+13 more)

### Community 122 - "TileLayers"
Cohesion: 0.11
Nodes (18): TerrainPixels, TileLayers, decoration_weight, decorations, detail_weight, detailed_decorations, detailed_floor, detailed_previous_floor (+10 more)

### Community 123 - "map_script.hpp"
Cohesion: 0.62
Nodes (4): instructions(), item_name(), literal_string(), symbol_at()

### Community 125 - "ColorSample"
Cohesion: 0.17
Nodes (9): ColorSample, b, g, r, weight, ScrollbarColors, edge, thumb (+1 more)

### Community 126 - "RuneDamageLabel"
Cohesion: 0.22
Nodes (9): DamageBound, maximum, minimum, single, RuneDamageLabel, bound, display_type, text (+1 more)

### Community 127 - "ItemFields"
Cohesion: 0.29
Nodes (6): ItemFields, base, category, description, flags, name

### Community 130 - "route_stroke.hpp"
Cohesion: 0.17
Nodes (10): clip_route_pixel_to_circle(), round_route(), route_coverage_argb(), route_line_position(), RouteCoverage, core, outline, RouteLinePosition (+2 more)

### Community 131 - "Binding"
Cohesion: 0.33
Nodes (6): Binding, default_index, label_item, legacy_option, scan_code_option, value_item

### Community 132 - ".Blit"
Cohesion: 0.27
Nodes (11): draw_compass_labels(), draw_hud_quad(), draw_navigation_pin(), draw_player_arrow(), draw_square_fallback(), hud_depth(), hud_vertex(), navigation_pin_size() (+3 more)

### Community 133 - ".add_mesh"
Cohesion: 0.15
Nodes (11): Face, color, points, texture, Portrait, bottom, faces, left (+3 more)

### Community 135 - "preview.cpp"
Cohesion: 0.20
Nodes (7): palette(), edge(), finite(), MapVertex, position, uv, slope_shade()

### Community 136 - "ram_counter.cpp"
Cohesion: 0.28
Nodes (3): bettermap_live_bytes(), operator delete(), operator new()

### Community 140 - "CombatScriptInfo"
Cohesion: 0.12
Nodes (17): CombatScriptInfo, generic_rune_name, harmful_spell, has_immunity_marker, hidden_returning_spell, item_count_field, item_description_field, item_flags_field (+9 more)

### Community 143 - "TestInstallation"
Cohesion: 0.20
Nodes (6): stop_tile_disk_cache(), TestInstallation, root, source, staged, steamapps

### Community 144 - "world_map_portrait.cpp"
Cohesion: 0.18
Nodes (13): DetachedModel, exact_portrait(), has_compiled_visual(), load_detached_npc_model(), map_npc_portrait_key(), portrait_pixels(), release_map_npc_portrait_texture(), ReleaseVisual (+5 more)

### Community 147 - "read_pointer"
Cohesion: 0.13
Nodes (13): AtlasView, click_pins(), confirm_pin_dialog(), cursor_position(), ItemMarker, count, index, pixel (+5 more)

### Community 149 - "world_map_items.cpp"
Cohesion: 0.18
Nodes (16): classify(), dig_site(), dig_site_is_buried(), distance_to(), literal(), map_item_exists(), near_waypoint(), on_ground() (+8 more)

### Community 158 - "TileHeader"
Cohesion: 0.25
Nodes (7): TileHeader, checksum, format_id, geometry, world, x, z

### Community 159 - "InteriorTileCapture"
Cohesion: 0.25
Nodes (7): InteriorTileCapture, bsp_done, capture, keys, models, snapshot, stamp

### Community 163 - "log.hpp"
Cohesion: 0.09
Nodes (8): system_path(), migrate_cache_directory(), DllMain(), await_atlas(), check(), restore(), system_path(), wait_until()

### Community 166 - "item_search.hpp"
Cohesion: 0.16
Nodes (8): oCWorld, zCRenderer, zCTexture, item_key(), plant_instance(), npc_marker_position(), npc_route_target_moved(), npc_search_key()

### Community 167 - "FloorTile"
Cohesion: 0.13
Nodes (15): floor_at_time(), FloorTile, current, detail, detail_arrived, detail_ready, previous, previous_detail (+7 more)

### Community 169 - "WorldMapLod"
Cohesion: 0.36
Nodes (4): WorldMapLod, from, start, target

### Community 172 - "InventoryBehavior"
Cohesion: 0.50
Nodes (4): InventoryBehavior, hide, keep_position, move_left

### Community 173 - "BetterMap on Steam Workshop"
Cohesion: 0.40
Nodes (4): BetterMap on Steam Workshop, First upload only, Prepare a release, Updates

### Community 175 - "WorldMapCamera"
Cohesion: 0.21
Nodes (6): WorldMapCamera, bounds, center, opening_focus, viewport, zoom

### Community 178 - "draw_pin_sprite"
Cohesion: 0.67
Nodes (3): draw_pin_sprite(), map_pins::draw_icon(), map_pins::draw_marker()

### Community 179 - "FogTexture"
Cohesion: 0.50
Nodes (4): FogTexture, fog, ready, texture

### Community 180 - "Pixels"
Cohesion: 0.15
Nodes (9): CreaturePortrait, ambiguous, model_asset, pixels, Pixels, argb, end_column, first_column (+1 more)

### Community 182 - ".Blit"
Cohesion: 0.12
Nodes (48): append_npc_protection(), bottom_map_button_row(), center_of(), controls_layout(), diamond(), draw_arrow(), draw_checkbox(), draw_controls() (+40 more)

### Community 183 - "Triangle"
Cohesion: 0.14
Nodes (12): FogView, fade_time, first, last, revision, Triangle, a, b (+4 more)

### Community 186 - "ControlHelpLine"
Cohesion: 0.67
Nodes (3): ControlHelpLine, action, input

### Community 188 - "optional"
Cohesion: 0.14
Nodes (18): destination_custom_pin(), DestinationClick, pin, pixel, tick, draw_custom_pins(), interior_overview_ready(), interior_tile_revision() (+10 more)

### Community 192 - "InventoryRune"
Cohesion: 0.33
Nodes (6): InventoryRune, damage_symbol, name, spell_id, type_label, types

### Community 194 - "tile_disk_cache.cpp"
Cohesion: 0.07
Nodes (36): CachedHudTile, geometry, tile, Clock, discard_tile_disk_reads(), DiskTileBatch, read_ms, tiles (+28 more)

### Community 196 - "NpcPortraitTexture"
Cohesion: 0.38
Nodes (5): map_npc_portrait_texture(), NpcPortraitTexture, texture, uv, uploaded_portrait()

### Community 199 - "uint64_t"
Cohesion: 0.09
Nodes (21): append_npc_combat(), InteriorTile, last_seen, pixels, retry_upload, revision, texture, mounted_geometry() (+13 more)

### Community 200 - "span"
Cohesion: 0.16
Nodes (10): span, set_world_map_interior_overview(), Texel, alpha, color, inspect(), Instruction, op (+2 more)

### Community 203 - "AtlasTile"
Cohesion: 0.33
Nodes (6): AtlasTile, fade_start, last_seen, pixels, retry_upload, texture

### Community 217 - "CachedPortrait"
Cohesion: 0.18
Nodes (10): CachedPortrait, appearance, has_model, pixels, CreatureAppearance, details, instance, PortraitAppearance (+2 more)

### Community 222 - "NpcLocation"
Cohesion: 0.50
Nodes (3): NpcLocation, routine, spawn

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

## Knowledge Gaps
- **879 isolated node(s):** `spell_id`, `damage_symbol`, `name`, `user_field`, `always` (+874 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1220 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **125 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `Vec3` to `GroundItem`, `EnclosedFloorSurvey`, `world_map_route.cpp`, `preview.cpp`, `InteriorPlan`, `interior_map.cpp`, `world_map_items.cpp`, `item_search.hpp`, `world_map_autorun.cpp`, `MapNpc`, `WorldMapInterior`, `Capture`, `Point`, `.add_mesh`, `Triangle`, `optional`, `OceanCrop`, `engine/exploration.cpp`, `TerrainRequest`, `WorldMapRoute`, `world_map.cpp`, `TileKey`, `union_hud_probe.cpp`, `interior_plan.hpp`, `bsp_capture.cpp`, `NpcLocation`, `world_map_tile_request`, `plugin.cpp`, `redraw_terrain`, `NpcDestination`, `time_point`, `refresh_map_npcs`?**
  _High betweenness centrality (0.109) - this node is a cross-community bridge._
- **Are the 93 inferred relationships involving `main()` (e.g. with `sun_blocker_name()` and `cropped_level()`) actually correct?**
  _`main()` has 93 INFERRED edges - model-reasoned connections that need verification._
- **What connects `spell_id`, `damage_symbol`, `name` to the rest of the system?**
  _879 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `TileModels` be split into smaller, more focused modules?**
  _Cohesion score 0.08831908831908832 - nodes in this community are weakly interconnected._
- **Why does `main()` connect `main` to `route_stroke.hpp`, `WorldMapPyramid`, `InteriorPlan`, `texture.cpp`, `hud_layout.cpp`, `item_search.hpp`, `WorldMapLod`, `Vec3`, `WorldMapCamera`, `Point`, `ItemKind`, `OceanCrop`, `map/exploration.cpp`, `span`, `TileKey`, `ItemSearch`, `interior_plan.hpp`, `map/exploration.hpp`, `WorldMapTileId`, `.add`, `world_map_pins.hpp`?**
  _High betweenness centrality (0.048) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `log_line()` (e.g. with `begin_union_hud_load()` and `capture_minimap_frame()`) actually correct?**
  _`log_line()` has 59 INFERRED edges - model-reasoned connections that need verification._
- **Should `GroundItem` be split into smaller, more focused modules?**
  _Cohesion score 0.13333333333333333 - nodes in this community are weakly interconnected._