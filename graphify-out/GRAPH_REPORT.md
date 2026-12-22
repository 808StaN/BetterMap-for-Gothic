# Graph Report - Gothic Minimap - union plugin  (2026-12-22)

## Corpus Check
- 96 files · ~156,429 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 10 file(s) not represented in the graph (top: .bat 4, (none) 1, .vm 1)

## Summary
- 2674 nodes · 6032 edges · 241 communities (124 shown, 117 thin omitted)
- Extraction: 90% EXTRACTED · 10% INFERRED · 0% AMBIGUOUS · INFERRED: 599 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `4e78ac96`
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
- WorldInteriorSurvey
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
- upload_surface
- plugin.cpp
- HudRowFilter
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
- TextureFormat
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
- MapVertex
- interior_plan.hpp
- Texture
- Pixels
- ItemSource
- Pin
- ItemPlacement
- language.cpp
- bsp_capture.cpp
- append_npc_combat
- DetailHeader
- Command
- Row
- array
- WorldMapTileId
- MinimapRouteLayer
- Region
- WorldMapInteriorTileRequest
- string_view
- Header
- ExplorationBand
- .add
- world_map_npcs.hpp
- map_preview_tests.cpp
- world_map_items.hpp
- ram_overlay.hpp
- Sample
- TileValidation
- time_point
- PolygonBounds
- DecorationCapture
- WorldMapPyramid
- TileLayers
- cstdint
- ColorSample
- TextSource
- NpcSearchHit
- route_stroke.hpp
- Binding
- .Blit
- .add_mesh
- generate-pin-art.py
- preview.cpp
- ram_counter.cpp
- CombatScriptInfo
- TestInstallation
- NpcDestination
- .HandleEvent
- world_map_items.cpp
- TileHeader
- InteriorTileCapture
- windows
- item_search.hpp
- .project_sample
- WorldMapLod
- BetterMap on Steam Workshop
- WorldMapCamera
- Point
- Pixels
- .Blit
- Triangle
- read_pointer
- TileKey
- ReleasePrototype
- Language
- InteriorTile
- world_map_interior.cpp
- ULONGLONG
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
- `main()` --calls--> `world_map_detail_level()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/world_map.hpp
- `main()` --calls--> `hud_pin_placement()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/hud_layout.cpp
- `main()` --calls--> `is_explored()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/exploration.cpp
- `restore()` --calls--> `take_disk_tiles()`  [INFERRED]
  tests/tile_disk_cache_tests.cpp → src/engine/tile_disk_cache.cpp
- `main()` --calls--> `rasterize_route_segment()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/route_stroke.hpp

## Import Cycles
- None detected.

## Communities (241 total, 117 thin omitted)

### Community 0 - "TileModels"
Cohesion: 0.12
Nodes (17): TileModels, excluded, face, front_facing_canopy, leaf_index, node_index, node_visual_id, prop_base (+9 more)

### Community 1 - "GroundItem"
Cohesion: 0.13
Nodes (12): GroundItem, amount, empty_site, instance, key, kind, locked, meters (+4 more)

### Community 2 - "World"
Cohesion: 0.11
Nodes (21): read(), Registry, snapshot(), World, bounds, center, extra_levels, level (+13 more)

### Community 3 - "EnclosedFloorSurvey"
Cohesion: 0.08
Nodes (15): EnclosedFloorSurvey::take_plan(), EnclosedFloorSurvey, columns_, floor_count_, next_, next_column_, origin_, pending_ (+7 more)

### Community 4 - "redraw_terrain"
Cohesion: 0.21
Nodes (15): exploration_enabled(), exploration_revision(), hud_dimensions(), hud_terrain_radius(), prepare_navigation_route(), redraw_terrain(), SurfaceDimming, from (+7 more)

### Community 5 - "world_map_route.cpp"
Cohesion: 0.19
Nodes (19): can_walk_connector(), closest_waypoints(), copy_position(), find_route(), find_world_map_floor_route(), find_world_map_item_route(), find_world_map_npc_route(), find_world_map_route() (+11 more)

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
Nodes (24): log_line(), begin_union_hud_load(), end_union_hud_load(), oCGame, begin_exploration_save_load(), Trace, after, start_tile_disk_cache() (+16 more)

### Community 10 - "WorldInteriorSurvey"
Cohesion: 0.10
Nodes (17): world_map_interior_epoch(), WorldInteriorSurvey, enclosed, enclosed_geometry_done, epoch, feet, floor_change, focused_floor (+9 more)

### Community 11 - "unordered_map"
Cohesion: 0.12
Nodes (13): GeneratedLabel, output, title, Label, needs_skill, text, Lessons, choices (+5 more)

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
Cohesion: 0.12
Nodes (13): Layout, back, back_y, bar_left, bar_width, bottom, count, left (+5 more)

### Community 16 - "Pinned Gothic API"
Cohesion: 0.50
Nodes (3): Pinned Gothic API, GothicMinimap build target, map_preview static library

### Community 17 - "Union paired flat and textured BMP probe"
Cohesion: 0.67
Nodes (3): Union paired BMP runtime verification, Union flat BMP probe, Union paired flat and textured BMP probe

### Community 39 - "ArcholosMagic"
Cohesion: 0.08
Nodes (24): ArcholosMagic, always, concussion, death_ball, fireball, ice_lance, special_casters, user_field (+16 more)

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
Cohesion: 0.25
Nodes (17): span, Vec3, x, y, z, advance_world_map_route(), world_map_remaining_distance(), world_map_route_distance() (+9 more)

### Community 44 - "Archive"
Cohesion: 0.14
Nodes (11): HudTilePixels, map_tile_checksum(), Archive, assets_, current_details_, header_, input_, output_ (+3 more)

### Community 45 - "zoom_keys.cpp"
Cohesion: 0.18
Nodes (21): read_exploration_radius(), reset_settings_menu_scroll(), zCMenu, adjust_exploration_radius(), adjust_language(), check_activation_key_released(), configure_hook(), consume_menu_key() (+13 more)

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
Cohesion: 0.11
Nodes (14): Capture, decoded, detailed, faces, flat, forward, frames, leaf_index (+6 more)

### Community 51 - "upload_surface"
Cohesion: 0.15
Nodes (17): attach_panel(), HudDimensions, height, texture_size, width, HudFormat, dithered, full_color (+9 more)

### Community 52 - "plugin.cpp"
Cohesion: 0.06
Nodes (41): end_minimap_load(), minimap_is_loading(), set_flat_minimap(), can_draw(), clear_minimap_page(), copy_vector(), draw_map(), draw_minimap_hud() (+33 more)

### Community 53 - "HudRowFilter"
Cohesion: 0.21
Nodes (7): HudRowFilter, rows, source_rows, TileTap, local, tile, weight

### Community 54 - "world_map_npcs.cpp"
Cohesion: 0.15
Nodes (25): Attitude, attitude_to_hero(), copy_position(), engine_activation_position(), filter_option(), map_attitude(), map_npc_services(), matches_script() (+17 more)

### Community 55 - "WorldMapNavigation"
Cohesion: 0.12
Nodes (13): oCWorld, WorldMapNavigation, custom_pin, destination, npc, remaining, route_head, route_revision (+5 more)

### Community 56 - "world_map.cpp"
Cohesion: 0.09
Nodes (47): browse_exploration(), world_map_interior_plan(), AtlasKey, baseline_level(), can_open_map(), clear_interior_tiles(), clear_world_map_tiles(), close_world_map() (+39 more)

### Community 57 - "map_installation_fingerprint"
Cohesion: 0.20
Nodes (7): Candidate, cached, geometry, region, TileFingerprint, value, pin_world_identity()

### Community 58 - "interior_map.cpp"
Cohesion: 0.14
Nodes (19): advance_enclosed_geometry(), begin_plan(), Clock, collect_interior_waypoints(), confirm_floor_change(), confirm_mode(), different_floor(), focus_world_interior() (+11 more)

### Community 59 - "ItemKind"
Cohesion: 0.13
Nodes (13): ItemKind, ammo, armor, chest, document, food, jewelry, other (+5 more)

### Community 60 - "npc_services.hpp"
Cohesion: 0.18
Nodes (26): available(), calls_teaching(), checks_unlearned(), Code, evaluate(), evaluate_guard(), Function, code (+18 more)

### Community 61 - "MapNpcId"
Cohesion: 0.19
Nodes (15): MapNpcId, instance, token, DetachedModel, find_portrait_npc(), has_compiled_visual(), inspect_appearance(), load_detached_npc_model() (+7 more)

### Community 62 - "OceanCrop"
Cohesion: 0.07
Nodes (26): cropped_level(), Edges, east, north, south, west, OceanCrop, budget (+18 more)

### Community 63 - "MapRect"
Cohesion: 0.04
Nodes (51): ControlsLayout, button, column_gap, input_width, line_height, padding, panel, section_gap (+43 more)

### Community 64 - "engine/exploration.cpp"
Cohesion: 0.14
Nodes (18): configure_hooks(), CopyToCurrent, exploration_fog_tile(), install_exploration_hooks(), on_copy_to_current(), on_save(), remove_exploration_hooks(), reset_exploration() (+10 more)

### Community 65 - "settings_menu_scroll.cpp"
Cohesion: 0.20
Nodes (11): cursor_position(), drag_to(), draw_scrollbar(), font_height(), keep_selection_visible(), measure(), move_y(), render_settings_menu() (+3 more)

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
Cohesion: 0.10
Nodes (31): exploration_visible(), add_pin_at(), reset_world_map_autorun(), set_world_map_autorun_input_enabled(), can_route_to_pin(), choose_search_result(), destination_pin_contains(), displayed_npc() (+23 more)

### Community 70 - "texture_for"
Cohesion: 0.15
Nodes (12): texture_for(), WorldTextureCache, budget, bytes, order, textures, sample_scrollbar_colors(), invisible_ocean_helper() (+4 more)

### Community 71 - "tile_disk_cache.cpp"
Cohesion: 0.07
Nodes (36): CachedHudTile, geometry, tile, Clock, discard_tile_disk_reads(), DiskTileBatch, read_ms, tiles (+28 more)

### Community 72 - "HudTiming"
Cohesion: 0.17
Nodes (10): HudTiming, capture, compose, latency, since, texture, Timing, count (+2 more)

### Community 73 - "AtlasDiskOperation"
Cohesion: 0.13
Nodes (11): HudTile, key, pixels, AtlasDiskOperation, discard, open, publish, read (+3 more)

### Community 74 - "WorldMapInterior"
Cohesion: 0.12
Nodes (8): Column, first, floors, WorldMapInterior, columns_, direction_, next_, pending_

### Community 75 - "union_hud_probe.cpp"
Cohesion: 0.06
Nodes (57): update_union_hud_probe(), set_exploration_animations(), set_exploration_enabled(), set_exploration_radius(), renderer_surface_lost(), clear_zoom_notice(), Clock, CompassLabels (+49 more)

### Community 76 - "ItemSearch"
Cohesion: 0.10
Nodes (20): ItemGroup, center, count, index, ItemSearch, categories, counts, dirty (+12 more)

### Community 78 - "main"
Cohesion: 0.15
Nodes (19): exploration_bit(), exploration_radius_meters(), ExplorationTiles, explored_bands(), reveal_exploration(), hud_distance_to_tile(), hud_fade_weight(), hud_filter_axis() (+11 more)

### Community 81 - "MapVertex"
Cohesion: 0.22
Nodes (7): Face, color, points, texture, MapVertex, position, uv

### Community 82 - "interior_plan.hpp"
Cohesion: 0.19
Nodes (3): InteriorPlan, normalize_cached_background(), interior_overlay_argb()

### Community 83 - "Texture"
Cohesion: 0.10
Nodes (13): Entry, position, texture, Texture::fully_transparent(), Texel, alpha, color, Texture (+5 more)

### Community 84 - "Pixels"
Cohesion: 0.17
Nodes (9): CreaturePortrait, ambiguous, model_asset, pixels, Pixels, argb, end_column, first_column (+1 more)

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
Cohesion: 0.19
Nodes (9): catalog(), cycle(), display_name(), encode(), field(), identify(), initialize(), refresh() (+1 more)

### Community 91 - "bsp_capture.cpp"
Cohesion: 0.20
Nodes (12): begin_minimap_load(), capture_minimap_frame(), capture_union_bmp_once(), Clock, copy_vector(), InteriorTileCache, invalidate(), reset_minimap_capture() (+4 more)

### Community 93 - "append_npc_combat"
Cohesion: 0.25
Nodes (7): append_npc_combat(), mounted_geometry(), npc_damage_label(), NpcTooltipLine, heading, indent, text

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
Cohesion: 0.17
Nodes (12): NpcAttitudeScripts, addon_world, attack_state, bandit_armor, current_level, has_bandit_disguise, ignores_armor, ignores_fake_guild (+4 more)

### Community 99 - "WorldMapTileId"
Cohesion: 0.10
Nodes (19): AtlasSchedule, leaves_, ready_, remaining_, AtlasWork, cost_, finished_, total_ (+11 more)

### Community 100 - "MinimapRouteLayer"
Cohesion: 0.13
Nodes (12): MinimapRouteLayer, coverage, fog_revision, half, offset, pixels, projection, retry (+4 more)

### Community 102 - "Region"
Cohesion: 0.14
Nodes (10): AtlasCapture, capture, models, terrain_done, interior_stamp(), overlaps_leaf(), Region, radius (+2 more)

### Community 103 - "WorldMapInteriorTileRequest"
Cohesion: 0.16
Nodes (11): WorldInteriorCapture, bsp_done, capture, models, request, set_world_map_interior_overview(), WorldMapInteriorTileRequest, detail_level (+3 more)

### Community 104 - "string_view"
Cohesion: 0.48
Nodes (5): hidden_spell(), rune_damage(), rune_label(), spell_display_name(), lesson_title()

### Community 105 - "Header"
Cohesion: 0.29
Nodes (6): Header, assets, revision, slots, version, world

### Community 106 - "ExplorationBand"
Cohesion: 0.14
Nodes (11): ExplorationFade, bands, start, tiles, ExplorationBand, bottom, spans, top (+3 more)

### Community 107 - ".add"
Cohesion: 0.19
Nodes (10): fingerprint_polygon(), is_baked_canopy_backface(), map_polygon(), PolygonSurface, bounds, have_uv, points, read_polygon_surface() (+2 more)

### Community 108 - "world_map_npcs.hpp"
Cohesion: 0.08
Nodes (26): MapNpcAttack, base_spell_damage, damage, name, spell_levels, MapNpcAttitude, angry, friendly (+18 more)

### Community 110 - "world_map_items.hpp"
Cohesion: 0.60
Nodes (3): oCWorld, zCRenderer, zCTexture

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
Cohesion: 0.33
Nodes (4): overlaps(), prepare_world_interior(), step_tile(), update_interior_tiles()

### Community 118 - "PolygonBounds"
Cohesion: 0.11
Nodes (16): InteriorTileEntry, pixels, stamp, InteriorTileStamp, cells, hash, PolygonBounds, max_x (+8 more)

### Community 119 - "DecorationCapture"
Cohesion: 0.29
Nodes (7): DecorationCapture, capture, complete, key, models, models_done, pixels

### Community 120 - "WorldMapPyramid"
Cohesion: 0.13
Nodes (13): LiveMap, camera, enclosed, id, interior, pyramid, title, world_map_pyramid() (+5 more)

### Community 122 - "TileLayers"
Cohesion: 0.07
Nodes (27): InteriorMapSnapshot, active, complete, layer, plan, InteriorPlan, oCNpc, oCWorld (+19 more)

### Community 123 - "cstdint"
Cohesion: 0.33
Nodes (3): Run, argb, count

### Community 125 - "ColorSample"
Cohesion: 0.17
Nodes (9): ColorSample, b, g, r, weight, ScrollbarColors, edge, thumb (+1 more)

### Community 126 - "TextSource"
Cohesion: 0.40
Nodes (5): TextSource, dialogue, item, literal, talent

### Community 127 - "NpcSearchHit"
Cohesion: 0.50
Nodes (4): NpcSearchHit, id, meters, rank

### Community 130 - "route_stroke.hpp"
Cohesion: 0.17
Nodes (10): clip_route_pixel_to_circle(), round_route(), route_coverage_argb(), route_line_position(), RouteCoverage, core, outline, RouteLinePosition (+2 more)

### Community 131 - "Binding"
Cohesion: 0.33
Nodes (6): Binding, default_index, label_item, legacy_option, scan_code_option, value_item

### Community 132 - ".Blit"
Cohesion: 0.12
Nodes (18): draw_compass_labels(), draw_hud_quad(), draw_minimap_pins(), draw_navigation_pin(), draw_player_arrow(), draw_square_fallback(), hud_depth(), hud_vertex() (+10 more)

### Community 133 - ".add_mesh"
Cohesion: 0.10
Nodes (13): classic_face(), Portrait, bottom, faces, left, right, portrait_texture(), textures (+5 more)

### Community 135 - "preview.cpp"
Cohesion: 0.40
Nodes (3): edge(), finite(), slope_shade()

### Community 136 - "ram_counter.cpp"
Cohesion: 0.28
Nodes (3): bettermap_live_bytes(), operator delete(), operator new()

### Community 140 - "CombatScriptInfo"
Cohesion: 0.08
Nodes (26): CombatScriptInfo, generic_rune_name, harmful_spell, has_immunity_marker, hidden_returning_spell, item_count_field, item_description_field, item_flags_field (+18 more)

### Community 143 - "TestInstallation"
Cohesion: 0.25
Nodes (5): TestInstallation, root, source, staged, steamapps

### Community 144 - "NpcDestination"
Cohesion: 0.50
Nodes (4): NpcDestination, id, routed_approximate, routed_position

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
Cohesion: 0.17
Nodes (9): draw_model_surface(), InteriorTileCapture, bsp_done, capture, keys, models, snapshot, stamp (+1 more)

### Community 163 - "windows"
Cohesion: 0.11
Nodes (7): system_path(), migrate_cache_directory(), await_atlas(), check(), restore(), system_path(), wait_until()

### Community 166 - "item_search.hpp"
Cohesion: 0.21
Nodes (5): item_key(), plant_instance(), npc_marker_position(), npc_route_target_moved(), npc_search_key()

### Community 169 - "WorldMapLod"
Cohesion: 0.36
Nodes (4): WorldMapLod, from, start, target

### Community 173 - "BetterMap on Steam Workshop"
Cohesion: 0.40
Nodes (4): BetterMap on Steam Workshop, First upload only, Prepare a release, Updates

### Community 175 - "WorldMapCamera"
Cohesion: 0.19
Nodes (6): WorldMapCamera, bounds, center, opening_focus, viewport, zoom

### Community 178 - "Point"
Cohesion: 0.11
Nodes (29): cursor_position(), diamond(), draw_arrow(), draw_destination_pin(), draw_pin_icon(), draw_pin_sprite(), draw_route(), draw_triangle() (+21 more)

### Community 180 - "Pixels"
Cohesion: 0.22
Nodes (14): exact_portrait(), map_npc_portrait_key(), map_npc_portrait_texture(), NpcPortraitTexture, texture, uv, portrait_pixels(), release_map_npc_portrait_texture() (+6 more)

### Community 182 - ".Blit"
Cohesion: 0.21
Nodes (32): append_npc_protection(), bottom_map_button_row(), controls_layout(), draw_checkbox(), draw_controls(), draw_interior_button(), draw_item_search(), draw_item_tooltip() (+24 more)

### Community 183 - "Triangle"
Cohesion: 0.29
Nodes (7): Triangle, a, b, c, cursor, first, last

### Community 188 - "read_pointer"
Cohesion: 0.09
Nodes (31): click_items(), click_map(), click_pins(), destination_custom_pin(), DestinationClick, pin, pixel, tick (+23 more)

### Community 191 - "TileKey"
Cohesion: 0.11
Nodes (18): needs_union_hud_decorations(), needs_union_hud_detail(), FogView, fade_time, first, last, revision, HudTileBounds (+10 more)

### Community 197 - "Language"
Cohesion: 0.33
Nodes (5): Language, code, iso, name, page

### Community 199 - "InteriorTile"
Cohesion: 0.09
Nodes (20): center_of(), InteriorOverview, level, pages, revisions, InteriorOverviewPage, dirty, has_floor (+12 more)

### Community 203 - "ULONGLONG"
Cohesion: 0.10
Nodes (25): current_tiles(), exploration_bands(), exploration_fades(), exploration_tiles(), AtlasTile, fade_start, last_seen, pixels (+17 more)

### Community 217 - "CachedPortrait"
Cohesion: 0.18
Nodes (10): CachedPortrait, appearance, has_model, pixels, CreatureAppearance, details, instance, PortraitAppearance (+2 more)

### Community 233 - "vector"
Cohesion: 0.18
Nodes (13): Condition, field, negated, values, Preview, conditions, spell, ScriptedRunes (+5 more)

### Community 234 - "LegacyKey"
Cohesion: 0.67
Nodes (3): LegacyKey, code, name

### Community 244 - "upload_world_map_argb"
Cohesion: 0.29
Nodes (9): pack_argb4444(), prepare_navigation_textures(), upload_world_map_argb(), upload_item_icons(), map_pins::upload_art(), upload_map_npc_marker(), upload_map_art(), upload_search_icon() (+1 more)

## Knowledge Gaps
- **889 isolated node(s):** `spell_id`, `damage_symbol`, `name`, `user_field`, `always` (+884 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1215 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **117 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `Vec3` to `GroundItem`, `EnclosedFloorSurvey`, `redraw_terrain`, `.add_mesh`, `world_map_route.cpp`, `preview.cpp`, `InteriorPlan`, `WorldInteriorSurvey`, `hud_layout.cpp`, `NpcDestination`, `world_map_items.cpp`, `item_search.hpp`, `world_map_autorun.cpp`, `MapNpc`, `Capture`, `upload_surface`, `plugin.cpp`, `world_map_npcs.cpp`, `Triangle`, `world_map.cpp`, `interior_map.cpp`, `OceanCrop`, `engine/exploration.cpp`, `TerrainRequest`, `WorldMapRoute`, `world_map_interior.cpp`, `WorldMapInterior`, `union_hud_probe.cpp`, `ULONGLONG`, `main`, `MapVertex`, `interior_plan.hpp`, `bsp_capture.cpp`, `WorldMapInteriorTileRequest`, `Sample`, `time_point`?**
  _High betweenness centrality (0.114) - this node is a cross-community bridge._
- **Are the 93 inferred relationships involving `main()` (e.g. with `sun_blocker_name()` and `cropped_level()`) actually correct?**
  _`main()` has 93 INFERRED edges - model-reasoned connections that need verification._
- **What connects `spell_id`, `damage_symbol`, `name` to the rest of the system?**
  _889 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `TileModels` be split into smaller, more focused modules?**
  _Cohesion score 0.11764705882352941 - nodes in this community are weakly interconnected._
- **Why does `span` connect `Vec3` to `World`, `route_stroke.hpp`, `.add_mesh`, `world_map_items.cpp`, `InteriorTileCapture`, `world_map_disk.cpp`, `texture.cpp`, `Capture`, `WorldMapNavigation`, `npc_services.hpp`, `OceanCrop`, `TileKey`, `world_map.cpp`, `texture_for`, `tile_disk_cache.cpp`, `ULONGLONG`, `MapVertex`, `interior_plan.hpp`, `Pin`, `bsp_capture.cpp`, `WorldMapTileId`, `WorldMapInteriorTileRequest`, `.add`, `world_map_npcs.hpp`, `TileValidation`, `upload_world_map_argb`?**
  _High betweenness centrality (0.052) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `log_line()` (e.g. with `begin_union_hud_load()` and `capture_minimap_frame()`) actually correct?**
  _`log_line()` has 59 INFERRED edges - model-reasoned connections that need verification._
- **Should `GroundItem` be split into smaller, more focused modules?**
  _Cohesion score 0.13333333333333333 - nodes in this community are weakly interconnected._