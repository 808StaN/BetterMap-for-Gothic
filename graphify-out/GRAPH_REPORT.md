# Graph Report - Gothic Minimap - union plugin  (2026-12-22)

## Corpus Check
- 96 files · ~156,318 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 10 file(s) not represented in the graph (top: .bat 4, (none) 1, .vm 1)

## Summary
- 2673 nodes · 6031 edges · 242 communities (132 shown, 110 thin omitted)
- Extraction: 90% EXTRACTED · 10% INFERRED · 0% AMBIGUOUS · INFERRED: 599 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `b464f69f`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- TileModels
- GroundItem
- World
- EnclosedFloorSurvey
- LiveMap
- world_map_route.cpp
- common.ps1
- TerrainTile
- InteriorPlan
- log_line
- WorldInteriorSurvey
- DiskTileBatch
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
- read_union_hud_options
- Capture
- upload_surface
- plugin.cpp
- ArcholosMagic
- world_map_npcs.cpp
- WorldMapNavigation
- world_map.cpp
- map_installation_fingerprint
- interior_map.cpp
- ItemKind
- npc_services.hpp
- MapNpcId
- OceanCrop
- MapRect
- engine/exploration.cpp
- settings_menu_scroll.cpp
- TerrainRequest
- InteriorMapSnapshot
- WorldMapRoute
- world_map.cpp
- texture_for
- tile_disk_cache.cpp
- HudTiming
- AtlasDiskOperation
- WorldMapInterior
- union_hud_probe.cpp
- ItemSearch
- main
- .column
- interior_plan.hpp
- Texture
- CreaturePortrait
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
- WorldMapInteriorTileRequest
- filesystem
- HudPinPlacement
- ExplorationBand
- .add
- world_map_npcs.hpp
- world_map_pins.hpp
- InteriorTrace
- ram_overlay.hpp
- Sample
- TileValidation
- time_point
- world_map_npcs.cpp
- PolygonBounds
- DecorationCapture
- main
- TileLayers
- cstdint
- ColorSample
- NpcLocation
- CompassLabels
- route_stroke.hpp
- Binding
- .Blit
- .add_mesh
- generate-pin-art.py
- preview.cpp
- ram_counter.cpp
- CombatScriptInfo
- TestInstallation
- MapNpcId
- .HandleEvent
- world_map_items.cpp
- TileHeader
- InteriorTileCapture
- log.hpp
- item_search.hpp
- uint64_t
- WorldMapLod
- InventoryBehavior
- BetterMap on Steam Workshop
- WorldMapCamera
- Point
- HudLayout
- Pixels
- .Blit
- Triangle
- map_window
- map_material.hpp
- optional
- algorithm
- CachedHudTile
- TileKey
- TileDiskCache
- ReleasePrototype
- NpcPortraitTexture
- Language
- NpcSearch
- world_map_interior.cpp
- AtlasTile
- CachedPortrait
- vector
- LegacyKey
- ReleaseVisual
- upload_world_map_argb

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
- `main()` --calls--> `hud_filter_radius()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/hud_tile.hpp
- `main()` --calls--> `hud_world_radius()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/hud_tile.hpp
- `main()` --calls--> `hud_zoom_after_hold()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/hud_tile.hpp
- `main()` --calls--> `legacy_hud_zoom_percent()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/hud_tile.hpp
- `main()` --calls--> `interior_overlay_argb()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/world_map_interior.hpp

## Import Cycles
- None detected.

## Communities (242 total, 110 thin omitted)

### Community 0 - "TileModels"
Cohesion: 0.12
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

### Community 4 - "LiveMap"
Cohesion: 0.29
Nodes (7): LiveMap, camera, enclosed, id, interior, pyramid, title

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
Nodes (16): InteriorPlan, center_, default_reach, floors_, grid_center_, half_, InteriorPlan::InteriorPlan(), max_step (+8 more)

### Community 9 - "log_line"
Cohesion: 0.10
Nodes (27): log_line(), begin_union_hud_load(), begin_exploration_save_load(), configure_hooks(), install_exploration_hooks(), remove_exploration_hooks(), reset_exploration(), Trace (+19 more)

### Community 10 - "WorldInteriorSurvey"
Cohesion: 0.10
Nodes (16): world_map_interior_epoch(), WorldInteriorSurvey, enclosed, enclosed_geometry_done, epoch, feet, floor_change, focused_floor (+8 more)

### Community 11 - "DiskTileBatch"
Cohesion: 0.28
Nodes (5): DiskTileBatch, read_ms, tiles, read_tile(), take_disk_tiles()

### Community 12 - "Gothic Minimap"
Cohesion: 0.13
Nodes (11): Compatibility diagnostics, Geometry proof, Standalone geometry proof, Floor-aware local maps, Technical implementation plan, BSP leaf and polygon collections, Engine research, Win32 build and CTest evidence (+3 more)

### Community 13 - "hud_layout.cpp"
Cohesion: 0.15
Nodes (23): argb(), arrow_at(), arrow_pixel(), arrow_texture_pixel(), bezel_at(), bezel_pixel(), destination_pin_at(), destination_pin_texture_pixel() (+15 more)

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
Cohesion: 0.12
Nodes (15): InventoryRune, damage_symbol, name, spell_id, type_label, types, Rune, damage_symbol (+7 more)

### Community 40 - "world_map_autorun.cpp"
Cohesion: 0.06
Nodes (37): AutorunInput, can_run(), configure_hooks(), continue_running(), feet_position(), gameplay_available(), hold_world_map_enter(), InputState (+29 more)

### Community 41 - "MapNpc"
Cohesion: 0.07
Nodes (25): MapNpc, approximate, attacks, attitude, base_damage, can_talk, dexterity, guild (+17 more)

### Community 42 - "world_map_disk.cpp"
Cohesion: 0.13
Nodes (20): stop_tile_disk_cache(), discard_atlas_disk_work(), discard_visited_atlas(), open_atlas_archive(), open_visited_atlas(), publish_atlas_archive(), read_atlas_detail(), read_atlas_tiles() (+12 more)

### Community 43 - "Vec3"
Cohesion: 0.25
Nodes (17): span, Vec3, x, y, z, advance_world_map_route(), world_map_remaining_distance(), world_map_route_distance() (+9 more)

### Community 44 - "Archive"
Cohesion: 0.15
Nodes (12): HudTilePixels, map_tile_checksum(), Archive, assets_, current_details_, header_, input_, output_ (+4 more)

### Community 45 - "zoom_keys.cpp"
Cohesion: 0.15
Nodes (21): read_exploration_radius(), reset_settings_menu_scroll(), zCMenu, adjust_exploration_radius(), adjust_language(), check_activation_key_released(), configure_hook(), consume_menu_key() (+13 more)

### Community 46 - "Preview"
Cohesion: 0.08
Nodes (18): PendingPage, image, region, Preview::bmp(), Preview::overlay_pixels(), Preview, detail_size, floor_ (+10 more)

### Community 47 - "ExplorationFogTile"
Cohesion: 0.11
Nodes (14): FogTexture, fog, ready, texture, cell_at(), ExplorationFogTile::has_feather(), ExplorationFogTile, side (+6 more)

### Community 48 - "AtlasDisk"
Cohesion: 0.09
Nodes (18): AtlasDisk, changed_, generation_, mutex_, pending_, result_, stopped_, thread_ (+10 more)

### Community 49 - "read_union_hud_options"
Cohesion: 0.15
Nodes (17): set_exploration_animations(), set_exploration_enabled(), set_exploration_radius(), clear_zoom_notice(), hud_x(), read_union_hud_options(), refresh_union_hud_presentation(), release_panel() (+9 more)

### Community 50 - "Capture"
Cohesion: 0.11
Nodes (15): Capture, decoded, detailed, faces, flat, forward, frames, leaf_index (+7 more)

### Community 51 - "upload_surface"
Cohesion: 0.11
Nodes (31): arrow_screen_size(), attach_panel(), Clock, compose_terrain(), compose_terrain_frame(), hud_dimensions(), hud_terrain_radius(), HudDimensions (+23 more)

### Community 52 - "plugin.cpp"
Cohesion: 0.06
Nodes (42): begin_minimap_load(), end_minimap_load(), invalidate(), minimap_is_loading(), oCGame, reset_minimap_capture(), set_flat_minimap(), can_draw() (+34 more)

### Community 53 - "ArcholosMagic"
Cohesion: 0.22
Nodes (9): ArcholosMagic, always, concussion, death_ball, fireball, ice_lance, special_casters, user_field (+1 more)

### Community 54 - "world_map_npcs.cpp"
Cohesion: 0.20
Nodes (16): filter_option(), hidden_spell(), map_npc_marker_fraction(), matches_script(), read_archolos_magic(), read_combat_script_info(), read_inventory_rune(), read_spell_selector() (+8 more)

### Community 55 - "WorldMapNavigation"
Cohesion: 0.22
Nodes (7): WorldMapNavigation, custom_pin, destination, npc, remaining, route_head, route_revision

### Community 56 - "world_map.cpp"
Cohesion: 0.08
Nodes (51): browse_exploration(), world_map_interior_plan(), AtlasKey, baseline_level(), can_open_map(), clear_interior_tiles(), clear_world_map_tiles(), ControlHelpLine (+43 more)

### Community 57 - "map_installation_fingerprint"
Cohesion: 0.31
Nodes (4): save_fingerprint(), map_installation_fingerprint(), TileFingerprint, value

### Community 58 - "interior_map.cpp"
Cohesion: 0.19
Nodes (16): advance_enclosed_geometry(), begin_plan(), Clock, collect_interior_waypoints(), confirm_floor_change(), confirm_mode(), focus_world_interior(), has_roof() (+8 more)

### Community 59 - "ItemKind"
Cohesion: 0.13
Nodes (13): ItemKind, ammo, armor, chest, document, food, jewelry, other (+5 more)

### Community 60 - "npc_services.hpp"
Cohesion: 0.08
Nodes (45): available(), calls_teaching(), checks_unlearned(), Code, evaluate(), evaluate_guard(), Function, code (+37 more)

### Community 61 - "MapNpcId"
Cohesion: 0.24
Nodes (15): DetachedModel, find_portrait_npc(), has_compiled_visual(), inspect_appearance(), load_detached_npc_model(), log_portrait_status(), model_asset(), npc_model() (+7 more)

### Community 62 - "OceanCrop"
Cohesion: 0.07
Nodes (24): cropped_level(), Edges, east, north, south, west, OceanCrop, budget (+16 more)

### Community 63 - "MapRect"
Cohesion: 0.04
Nodes (51): ControlsLayout, button, column_gap, input_width, line_height, padding, panel, section_gap (+43 more)

### Community 64 - "engine/exploration.cpp"
Cohesion: 0.11
Nodes (21): CopyToCurrent, current_tiles(), exploration_bands(), exploration_enabled(), exploration_fades(), exploration_fog_tile(), exploration_revision(), exploration_tiles() (+13 more)

### Community 65 - "settings_menu_scroll.cpp"
Cohesion: 0.32
Nodes (9): cursor_position(), drag_to(), font_height(), keep_selection_visible(), measure(), move_y(), render_settings_menu(), scroll_settings_menu() (+1 more)

### Community 66 - "TerrainRequest"
Cohesion: 0.06
Nodes (33): elapsed_ms(), terrain_mask(), TerrainFrame, capacity, compose_ms, composed, dimming, pixels (+25 more)

### Community 67 - "InteriorMapSnapshot"
Cohesion: 0.18
Nodes (9): InteriorMapSnapshot, active, complete, layer, plan, InteriorPlan, oCNpc, oCWorld (+1 more)

### Community 68 - "WorldMapRoute"
Cohesion: 0.24
Nodes (7): oCNpc, oCWorld, WorldMapRoute, first_nonwalking_point, npc_target, points, reaches_pin

### Community 69 - "world_map.cpp"
Cohesion: 0.08
Nodes (41): exploration_visible(), add_pin_at(), reset_world_map_autorun(), set_world_map_autorun_input_enabled(), can_route_to_pin(), choose_search_result(), click_items(), click_map() (+33 more)

### Community 70 - "texture_for"
Cohesion: 0.33
Nodes (7): texture_for(), sample_scrollbar_colors(), invisible_ocean_helper(), compiled_texture_name(), compiled_world_texture_name(), read_compiled_world_texture(), read_world_texture()

### Community 71 - "tile_disk_cache.cpp"
Cohesion: 0.28
Nodes (8): Clock, slot_path(), staged_volume(), volume_header(), volume_name(), VolumeHeader, WorkshopSources, write_tile()

### Community 72 - "HudTiming"
Cohesion: 0.17
Nodes (10): HudTiming, capture, compose, latency, since, texture, Timing, count (+2 more)

### Community 73 - "AtlasDiskOperation"
Cohesion: 0.20
Nodes (8): AtlasDiskOperation, discard, open, publish, read, read_detail, write, write_detail

### Community 74 - "WorldMapInterior"
Cohesion: 0.13
Nodes (8): Column, first, floors, WorldMapInterior, columns_, direction_, next_, pending_

### Community 75 - "union_hud_probe.cpp"
Cohesion: 0.09
Nodes (28): update_union_hud_probe(), DecorationTilePixels, floor_at_time(), FloorTile, current, detail, detail_arrived, detail_ready (+20 more)

### Community 76 - "ItemSearch"
Cohesion: 0.10
Nodes (20): ItemGroup, center, count, index, ItemSearch, categories, counts, dirty (+12 more)

### Community 78 - "main"
Cohesion: 0.12
Nodes (18): hud_distance_to_tile(), hud_fade_weight(), hud_filter_axis(), hud_filter_pixel(), hud_filter_radius(), hud_mix_overlay(), hud_mix_rgb(), hud_tile_region() (+10 more)

### Community 82 - "interior_plan.hpp"
Cohesion: 0.18
Nodes (3): InteriorPlan, normalize_cached_background(), interior_overlay_argb()

### Community 83 - "Texture"
Cohesion: 0.06
Nodes (39): Entry, position, texture, WorldTextureCache, budget, bytes, order, textures (+31 more)

### Community 84 - "CreaturePortrait"
Cohesion: 0.33
Nodes (4): CreaturePortrait, ambiguous, model_asset, pixels

### Community 85 - "ItemSource"
Cohesion: 0.22
Nodes (8): ItemTarget, instance, source, token, ItemSource, chest, ground, treasure

### Community 86 - "Pin"
Cohesion: 0.10
Nodes (19): oCWorld, NpcLink, session, symbol, unique, Pin, description, floor (+11 more)

### Community 88 - "tile_disk_cache.hpp"
Cohesion: 0.18
Nodes (5): HudTile, key, pixels, is_world_save(), read_world_geometry()

### Community 89 - "language.cpp"
Cohesion: 0.19
Nodes (9): catalog(), cycle(), display_name(), encode(), field(), identify(), initialize(), refresh() (+1 more)

### Community 91 - "bsp_capture.cpp"
Cohesion: 0.23
Nodes (9): capture_minimap_frame(), capture_union_bmp_once(), Clock, copy_vector(), end_union_hud_load(), InteriorTileCache, update(), write_preview() (+1 more)

### Community 93 - "PolygonBounds"
Cohesion: 0.22
Nodes (7): interior_stamp(), InteriorTileEntry, pixels, stamp, InteriorTileStamp, cells, hash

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
Nodes (14): NpcAttitudeScripts, addon_world, attack_state, bandit_armor, current_level, has_bandit_disguise, ignores_armor, ignores_fake_guild (+6 more)

### Community 99 - "WorldMapTileId"
Cohesion: 0.11
Nodes (12): AtlasSchedule, leaves_, ready_, remaining_, AtlasWork, cost_, finished_, total_ (+4 more)

### Community 100 - "MinimapRouteLayer"
Cohesion: 0.14
Nodes (11): MinimapRouteLayer, coverage, fog_revision, half, offset, pixels, projection, retry (+3 more)

### Community 102 - "Region"
Cohesion: 0.16
Nodes (9): AtlasCapture, capture, models, terrain_done, overlaps_leaf(), Region, radius, x (+1 more)

### Community 103 - "WorldMapInteriorTileRequest"
Cohesion: 0.16
Nodes (11): WorldInteriorCapture, bsp_done, capture, models, request, set_world_map_interior_overview(), WorldMapInteriorTileRequest, detail_level (+3 more)

### Community 105 - "HudPinPlacement"
Cohesion: 0.40
Nodes (5): hud_pin_placement(), HudPinPlacement, edge_weight, outward, tip

### Community 106 - "ExplorationBand"
Cohesion: 0.10
Nodes (20): ExplorationFade, bands, start, tiles, exploration_bit(), exploration_radius_meters(), ExplorationBand, bottom (+12 more)

### Community 107 - ".add"
Cohesion: 0.22
Nodes (9): fingerprint_polygon(), is_baked_canopy_backface(), map_polygon(), PolygonSurface, bounds, have_uv, points, read_polygon_surface() (+1 more)

### Community 108 - "world_map_npcs.hpp"
Cohesion: 0.09
Nodes (21): MapNpcAttack, base_spell_damage, damage, name, spell_levels, MapNpcDamage, by_type, maximum (+13 more)

### Community 109 - "world_map_pins.hpp"
Cohesion: 0.14
Nodes (6): follow(), read(), refresh_links(), unique_instance(), write(), zCTexture

### Community 110 - "InteriorTrace"
Cohesion: 0.26
Nodes (4): different_floor(), InteriorTrace, previous_, world_map_interior_feet()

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

### Community 117 - "world_map_npcs.cpp"
Cohesion: 0.27
Nodes (10): Attitude, attitude_to_hero(), copy_position(), engine_activation_position(), map_attitude(), map_npc_services(), refresh_map_npcs(), routine_position() (+2 more)

### Community 118 - "PolygonBounds"
Cohesion: 0.18
Nodes (10): PolygonBounds, max_x, max_z, min_x, min_z, PolygonStamp, applied, bounds (+2 more)

### Community 119 - "DecorationCapture"
Cohesion: 0.29
Nodes (7): DecorationCapture, capture, complete, key, models, models_done, pixels

### Community 120 - "main"
Cohesion: 0.16
Nodes (18): world_map_pyramid(), rasterize_route_segment(), clip_map_segment(), world_map_detail_level(), world_map_has_sharper_coverage(), world_map_max_zoom(), world_map_parent(), world_map_reduce() (+10 more)

### Community 122 - "TileLayers"
Cohesion: 0.11
Nodes (18): TerrainPixels, TileLayers, decoration_weight, decorations, detail_weight, detailed_decorations, detailed_floor, detailed_previous_floor (+10 more)

### Community 123 - "cstdint"
Cohesion: 0.33
Nodes (3): Run, argb, count

### Community 125 - "ColorSample"
Cohesion: 0.17
Nodes (9): ColorSample, b, g, r, weight, ScrollbarColors, edge, thumb (+1 more)

### Community 126 - "NpcLocation"
Cohesion: 0.50
Nodes (3): NpcLocation, routine, spawn

### Community 127 - "CompassLabels"
Cohesion: 0.50
Nodes (4): CompassLabels, all, none, north_only

### Community 130 - "route_stroke.hpp"
Cohesion: 0.16
Nodes (10): clip_route_pixel_to_circle(), round_route(), route_coverage_argb(), route_line_position(), RouteCoverage, core, outline, RouteLinePosition (+2 more)

### Community 131 - "Binding"
Cohesion: 0.33
Nodes (6): Binding, default_index, label_item, legacy_option, scan_code_option, value_item

### Community 132 - ".Blit"
Cohesion: 0.11
Nodes (17): draw_compass_labels(), draw_hud_quad(), draw_minimap_pins(), draw_navigation_pin(), draw_player_arrow(), draw_square_fallback(), hud_depth(), hud_vertex() (+9 more)

### Community 133 - ".add_mesh"
Cohesion: 0.10
Nodes (14): classic_face(), Face, color, points, texture, Portrait, bottom, faces (+6 more)

### Community 135 - "preview.cpp"
Cohesion: 0.22
Nodes (7): palette(), edge(), finite(), MapVertex, position, uv, slope_shade()

### Community 136 - "ram_counter.cpp"
Cohesion: 0.28
Nodes (3): bettermap_live_bytes(), operator delete(), operator new()

### Community 140 - "CombatScriptInfo"
Cohesion: 0.08
Nodes (26): CombatScriptInfo, generic_rune_name, harmful_spell, has_immunity_marker, hidden_returning_spell, item_count_field, item_description_field, item_flags_field (+18 more)

### Community 143 - "TestInstallation"
Cohesion: 0.25
Nodes (5): TestInstallation, root, source, staged, steamapps

### Community 144 - "MapNpcId"
Cohesion: 0.15
Nodes (11): NpcDestination, id, routed_approximate, routed_position, MapNpcId, instance, token, NpcSearchHit (+3 more)

### Community 147 - ".HandleEvent"
Cohesion: 0.33
Nodes (5): AtlasView, move_item_selection(), toggle_npc_search(), type_map_key(), type_npc_search_key()

### Community 149 - "world_map_items.cpp"
Cohesion: 0.09
Nodes (30): instructions(), item_name(), literal_string(), symbol_at(), classify(), dig_site(), dig_site_is_buried(), distance_to() (+22 more)

### Community 158 - "TileHeader"
Cohesion: 0.25
Nodes (7): TileHeader, checksum, format_id, geometry, world, x, z

### Community 159 - "InteriorTileCapture"
Cohesion: 0.25
Nodes (7): InteriorTileCapture, bsp_done, capture, keys, models, snapshot, stamp

### Community 166 - "item_search.hpp"
Cohesion: 0.25
Nodes (5): oCWorld, zCRenderer, zCTexture, item_key(), plant_instance()

### Community 167 - "uint64_t"
Cohesion: 0.31
Nodes (6): Read, keys, serial, side, world, request_disk_tiles()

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
Cohesion: 0.19
Nodes (6): WorldMapCamera, bounds, center, opening_focus, viewport, zoom

### Community 178 - "Point"
Cohesion: 0.11
Nodes (30): diamond(), draw_arrow(), draw_destination_pin(), draw_exploration_fog(), draw_interior_atlas(), draw_pin_icon(), draw_pin_sprite(), draw_route() (+22 more)

### Community 179 - "HudLayout"
Cohesion: 0.50
Nodes (4): hud_layout(), HudLayout, center, half

### Community 180 - "Pixels"
Cohesion: 0.17
Nodes (13): exact_portrait(), map_npc_portrait_key(), Pixels, argb, end_column, first_column, key, portrait_pixels() (+5 more)

### Community 182 - ".Blit"
Cohesion: 0.18
Nodes (33): append_npc_protection(), bottom_map_button_row(), controls_layout(), draw_checkbox(), draw_controls(), draw_interior_button(), draw_item_search(), draw_item_tooltip() (+25 more)

### Community 183 - "Triangle"
Cohesion: 0.29
Nodes (7): Triangle, a, b, c, cursor, first, last

### Community 184 - "map_window"
Cohesion: 0.50
Nodes (4): map_window(), TextureWindow, center, radius

### Community 188 - "optional"
Cohesion: 0.15
Nodes (17): destination_custom_pin(), DestinationClick, pin, pixel, tick, draw_custom_pins(), interior_overview_ready(), interior_tile_revision() (+9 more)

### Community 189 - "algorithm"
Cohesion: 0.33
Nodes (3): npc_marker_position(), npc_route_target_moved(), npc_search_key()

### Community 190 - "CachedHudTile"
Cohesion: 0.20
Nodes (10): Candidate, cached, geometry, region, CachedHudTile, geometry, tile, save_disk_tile() (+2 more)

### Community 191 - "TileKey"
Cohesion: 0.13
Nodes (13): needs_union_hud_decorations(), needs_union_hud_detail(), FogView, fade_time, first, last, revision, HudTileBounds (+5 more)

### Community 194 - "TileDiskCache"
Cohesion: 0.15
Nodes (10): discard_tile_disk_reads(), TileDiskCache, changed_, mutex_, pending_, ready_, serial_, stopped_ (+2 more)

### Community 196 - "NpcPortraitTexture"
Cohesion: 0.39
Nodes (6): map_npc_portrait_texture(), NpcPortraitTexture, texture, uv, saved_portrait_texture(), uploaded_portrait()

### Community 197 - "Language"
Cohesion: 0.33
Nodes (5): Language, code, iso, name, page

### Community 199 - "NpcSearch"
Cohesion: 0.05
Nodes (36): append_npc_combat(), center_of(), InteriorOverview, level, pages, revisions, InteriorOverviewPage, dirty (+28 more)

### Community 200 - "world_map_interior.cpp"
Cohesion: 0.23
Nodes (5): EnclosedFloorSurvey::project_batch(), EnclosedFloorSurvey::rasterize_batch(), interior_overview_level(), interior_overview_page(), write_interior_overview_patch()

### Community 203 - "AtlasTile"
Cohesion: 0.33
Nodes (6): AtlasTile, fade_start, last_seen, pixels, retry_upload, texture

### Community 217 - "CachedPortrait"
Cohesion: 0.18
Nodes (10): CachedPortrait, appearance, has_model, pixels, CreatureAppearance, details, instance, PortraitAppearance (+2 more)

### Community 233 - "vector"
Cohesion: 0.19
Nodes (12): Condition, field, values, Preview, conditions, spell, ScriptedRunes, guild (+4 more)

### Community 234 - "LegacyKey"
Cohesion: 0.67
Nodes (3): LegacyKey, code, name

### Community 244 - "upload_world_map_argb"
Cohesion: 0.13
Nodes (18): renderer_surface_lost(), pack_argb4444(), prepare_navigation_textures(), refresh_hud_textures(), SurfaceDimming, from, started, target (+10 more)

## Knowledge Gaps
- **888 isolated node(s):** `pixels`, `texture`, `last_seen`, `retry_upload`, `fade_start` (+883 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1209 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **110 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `Vec3` to `GroundItem`, `EnclosedFloorSurvey`, `.add_mesh`, `world_map_route.cpp`, `preview.cpp`, `InteriorPlan`, `WorldInteriorSurvey`, `hud_layout.cpp`, `MapNpcId`, `world_map_items.cpp`, `world_map_autorun.cpp`, `MapNpc`, `Capture`, `upload_surface`, `plugin.cpp`, `Triangle`, `world_map.cpp`, `map_window`, `interior_map.cpp`, `optional`, `algorithm`, `OceanCrop`, `engine/exploration.cpp`, `TerrainRequest`, `WorldMapRoute`, `world_map_interior.cpp`, `WorldMapInterior`, `union_hud_probe.cpp`, `main`, `.column`, `interior_plan.hpp`, `bsp_capture.cpp`, `WorldMapInteriorTileRequest`, `ExplorationBand`, `InteriorTrace`, `Sample`, `time_point`, `world_map_npcs.cpp`, `NpcLocation`?**
  _High betweenness centrality (0.117) - this node is a cross-community bridge._
- **Are the 93 inferred relationships involving `main()` (e.g. with `sun_blocker_name()` and `cropped_level()`) actually correct?**
  _`main()` has 93 INFERRED edges - model-reasoned connections that need verification._
- **What connects `pixels`, `texture`, `last_seen` to the rest of the system?**
  _888 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `TileModels` be split into smaller, more focused modules?**
  _Cohesion score 0.11764705882352941 - nodes in this community are weakly interconnected._
- **Why does `span` connect `Vec3` to `World`, `route_stroke.hpp`, `.add_mesh`, `preview.cpp`, `log_line`, `world_map_items.cpp`, `Capture`, `WorldMapNavigation`, `npc_services.hpp`, `OceanCrop`, `engine/exploration.cpp`, `world_map.cpp`, `texture_for`, `tile_disk_cache.cpp`, `world_map_interior.cpp`, `interior_plan.hpp`, `Texture`, `Pin`, `tile_disk_cache.hpp`, `bsp_capture.cpp`, `uint64_t`, `WorldMapTileId`, `WorldMapInteriorTileRequest`, `.add`, `world_map_npcs.hpp`, `world_map_pins.hpp`, `TileValidation`, `upload_world_map_argb`, `main`?**
  _High betweenness centrality (0.061) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `log_line()` (e.g. with `begin_union_hud_load()` and `capture_minimap_frame()`) actually correct?**
  _`log_line()` has 59 INFERRED edges - model-reasoned connections that need verification._
- **Should `GroundItem` be split into smaller, more focused modules?**
  _Cohesion score 0.13333333333333333 - nodes in this community are weakly interconnected._