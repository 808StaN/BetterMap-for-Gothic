# Graph Report - Gothic Minimap - union plugin  (2026-12-20)

## Corpus Check
- 96 files · ~153,413 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 10 file(s) not represented in the graph (top: .bat 4, (none) 1, .vm 1)

## Summary
- 2637 nodes · 5971 edges · 241 communities (135 shown, 106 thin omitted)
- Extraction: 90% EXTRACTED · 10% INFERRED · 0% AMBIGUOUS · INFERRED: 597 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `d93e742e`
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
- ExplorationFogTile
- read_union_hud_options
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
- bsp_capture.cpp
- update_world_map
- texture_for
- map/exploration.hpp
- HudTiming
- InteriorMapSnapshot
- texture.cpp
- union_hud_probe.cpp
- ItemSearch
- TileKey
- WorldMapRoute
- interior_plan.hpp
- optional
- HudRowFilter
- ItemSource
- HudRotation
- tile_disk_cache.hpp
- language.cpp
- Texture
- PolygonBounds
- uint64_t
- Command
- Row
- array
- TextureFormat
- MinimapRouteLayer
- world_map_interior.cpp
- Read
- plugin.cpp
- redraw_terrain
- map/exploration.cpp
- TileDiskCache
- world_map_npcs.hpp
- Pin
- ExplorationFade
- ram_overlay.hpp
- .Blit
- TileValidation
- time_point
- WorldTextureCache
- map_script.hpp
- update_union_hud_probe
- engine/world_map.hpp
- TileLayers
- WorldMapTileId
- ColorSample
- ItemPlacement
- item_search.hpp
- route_stroke.hpp
- .add_mesh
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
- ItemMarker
- windows
- ItemFields
- world_map_pins.hpp
- WorldMapLod
- LiveMap
- BetterMap on Steam Workshop
- WorldMapCamera
- MapNpcAttitude
- npc_navigation.hpp
- Pixels
- .Blit
- Triangle
- Sample
- .HandleEvent
- NpcSearch
- map_material.hpp
- WorldMapInterior
- Candidate
- tile_disk_cache.cpp
- ReleasePrototype
- LegacyKey
- refresh_map_npcs
- world_map_portrait.cpp
- sample_npc_combat
- CachedHudTile
- CompassLabels
- InventoryBehavior
- NpcDestination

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

## Communities (241 total, 106 thin omitted)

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
Cohesion: 0.08
Nodes (15): EnclosedFloorSurvey::take_plan(), EnclosedFloorSurvey, columns_, floor_count_, next_, next_column_, origin_, pending_ (+7 more)

### Community 4 - "WorldMapPyramid"
Cohesion: 0.17
Nodes (16): world_map_pyramid(), rasterize_route_segment(), clip_map_segment(), world_map_detail_level(), world_map_max_zoom(), world_map_parent(), world_map_reduce(), world_map_tile_at() (+8 more)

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
Cohesion: 0.11
Nodes (22): log_line(), begin_union_hud_load(), end_union_hud_load(), begin_exploration_save_load(), install_exploration_hooks(), Trace, after, start_tile_disk_cache() (+14 more)

### Community 10 - "WorldInteriorSurvey"
Cohesion: 0.10
Nodes (17): world_map_interior_epoch(), WorldInteriorSurvey, enclosed, enclosed_geometry_done, epoch, feet, floor_change, focused_floor (+9 more)

### Community 11 - "world_map.cpp"
Cohesion: 0.10
Nodes (40): upload_world_map_argb(), AtlasKey, baseline_level(), clear_interior_tiles(), clear_world_map_tiles(), close_world_map(), detail_level(), eviction_candidate() (+32 more)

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
Cohesion: 0.13
Nodes (13): ArcholosMagic, always, concussion, death_ball, fireball, ice_lance, special_casters, user_field (+5 more)

### Community 40 - "world_map_autorun.cpp"
Cohesion: 0.06
Nodes (36): AutorunInput, can_run(), configure_hooks(), continue_running(), feet_position(), gameplay_available(), hold_world_map_enter(), InputState (+28 more)

### Community 41 - "MapNpc"
Cohesion: 0.07
Nodes (27): MapNpc, approximate, attacks, attitude, base_damage, can_talk, dexterity, guild (+19 more)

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
Cohesion: 0.18
Nodes (21): read_exploration_radius(), reset_settings_menu_scroll(), zCMenu, adjust_exploration_radius(), adjust_language(), check_activation_key_released(), configure_hook(), consume_menu_key() (+13 more)

### Community 46 - "Preview"
Cohesion: 0.09
Nodes (15): Preview::bmp(), Preview::overlay_pixels(), Preview, detail_size, floor_, height_, interior_above_floor, interior_below_floor (+7 more)

### Community 47 - "CachedPortrait"
Cohesion: 0.18
Nodes (10): CachedPortrait, appearance, has_model, pixels, CreatureAppearance, details, instance, PortraitAppearance (+2 more)

### Community 48 - "AtlasDisk"
Cohesion: 0.09
Nodes (18): AtlasDisk, changed_, generation_, mutex_, pending_, result_, stopped_, thread_ (+10 more)

### Community 49 - "preview.cpp"
Cohesion: 0.20
Nodes (7): palette(), edge(), finite(), MapVertex, position, uv, slope_shade()

### Community 50 - "ExplorationFogTile"
Cohesion: 0.15
Nodes (8): FogTexture, fog, ready, texture, ExplorationFogTile::has_feather(), ExplorationFogTile, side, weights

### Community 51 - "read_union_hud_options"
Cohesion: 0.16
Nodes (13): renderer_surface_lost(), prepare_navigation_route(), prepare_navigation_textures(), read_union_hud_options(), redraw_union_hud(), refresh_hud_textures(), refresh_union_hud_presentation(), set_map_animations() (+5 more)

### Community 52 - "Vec3"
Cohesion: 0.15
Nodes (18): begin_plan(), Clock, collect_interior_waypoints(), confirm_floor_change(), confirm_mode(), different_floor(), focus_world_interior(), has_roof() (+10 more)

### Community 53 - "Run"
Cohesion: 0.40
Nodes (3): Run, argb, count

### Community 54 - "world_map_npcs.cpp"
Cohesion: 0.29
Nodes (12): Attitude, attitude_to_hero(), filter_option(), map_attitude(), map_npc_services(), read_archolos_magic(), read_attitude_scripts(), read_combat_script_info() (+4 more)

### Community 55 - "engine/world_map.hpp"
Cohesion: 0.22
Nodes (7): WorldMapNavigation, custom_pin, destination, npc, remaining, route_head, route_revision

### Community 56 - "InteriorTile"
Cohesion: 0.06
Nodes (35): AtlasTile, fade_start, last_seen, pixels, retry_upload, texture, center_of(), hovered_npc_group() (+27 more)

### Community 57 - "map_installation_fingerprint"
Cohesion: 0.33
Nodes (3): map_installation_fingerprint(), TileFingerprint, value

### Community 58 - "Capture"
Cohesion: 0.08
Nodes (25): Capture, decoded, detailed, faces, flat, forward, frames, leaf_index (+17 more)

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
Cohesion: 0.07
Nodes (28): cropped_level(), Edges, east, north, south, west, OceanCrop, budget (+20 more)

### Community 63 - "MapRect"
Cohesion: 0.04
Nodes (51): ControlsLayout, button, column_gap, input_width, line_height, padding, panel, section_gap (+43 more)

### Community 64 - "engine/exploration.cpp"
Cohesion: 0.11
Nodes (25): browse_exploration(), configure_hooks(), CopyToCurrent, current_tiles(), exploration_bands(), exploration_fog_tile(), exploration_revision(), on_copy_to_current() (+17 more)

### Community 65 - "settings_menu_scroll.cpp"
Cohesion: 0.20
Nodes (11): cursor_position(), drag_to(), draw_scrollbar(), font_height(), keep_selection_visible(), measure(), move_y(), render_settings_menu() (+3 more)

### Community 66 - "TerrainRequest"
Cohesion: 0.06
Nodes (35): compose_terrain(), compose_terrain_frame(), elapsed_ms(), terrain_mask(), TerrainFrame, capacity, compose_ms, composed (+27 more)

### Community 67 - "Region"
Cohesion: 0.10
Nodes (18): AtlasCapture, capture, models, terrain_done, DecorationCapture, capture, complete, key (+10 more)

### Community 68 - "bsp_capture.cpp"
Cohesion: 0.13
Nodes (19): capture_minimap_frame(), capture_union_bmp_once(), Clock, copy_vector(), fingerprint_polygon(), InteriorTileCache, invalidate(), is_baked_canopy_backface() (+11 more)

### Community 69 - "update_world_map"
Cohesion: 0.10
Nodes (41): exploration_visible(), world_map_interior_plan(), add_pin_at(), reset_world_map_autorun(), set_world_map_autorun_input_enabled(), can_open_map(), can_route_to_pin(), choose_search_result() (+33 more)

### Community 70 - "texture_for"
Cohesion: 0.26
Nodes (8): texture_for(), sample_scrollbar_colors(), invisible_ocean_helper(), classic_face(), compiled_texture_name(), compiled_world_texture_name(), read_compiled_world_texture(), read_world_texture()

### Community 71 - "map/exploration.hpp"
Cohesion: 0.22
Nodes (7): ExplorationBand, bottom, spans, top, ExplorationSpan, left, right

### Community 72 - "HudTiming"
Cohesion: 0.17
Nodes (10): HudTiming, capture, compose, latency, since, texture, Timing, count (+2 more)

### Community 73 - "InteriorMapSnapshot"
Cohesion: 0.11
Nodes (16): InteriorTileCapture, bsp_done, capture, keys, models, snapshot, stamp, InteriorMapSnapshot (+8 more)

### Community 74 - "texture.cpp"
Cohesion: 0.35
Nodes (7): Byte, expand(), little16(), mix(), rgb565(), unpack(), unpack_block()

### Community 75 - "union_hud_probe.cpp"
Cohesion: 0.17
Nodes (17): attach_panel(), clear_zoom_notice(), Clock, hud_x(), rebuild_panel(), release_panel(), remove_union_hud_probe(), save_zoom_option() (+9 more)

### Community 76 - "ItemSearch"
Cohesion: 0.10
Nodes (20): ItemGroup, center, count, index, ItemSearch, categories, counts, dirty (+12 more)

### Community 78 - "TileKey"
Cohesion: 0.09
Nodes (24): needs_union_hud_decorations(), needs_union_hud_detail(), FogView, fade_time, first, last, revision, hud_distance_to_tile() (+16 more)

### Community 81 - "WorldMapRoute"
Cohesion: 0.24
Nodes (7): oCNpc, oCWorld, WorldMapRoute, first_nonwalking_point, npc_target, points, reaches_pin

### Community 82 - "interior_plan.hpp"
Cohesion: 0.18
Nodes (3): InteriorPlan, normalize_cached_background(), interior_overlay_argb()

### Community 83 - "optional"
Cohesion: 0.14
Nodes (20): destination_custom_pin(), DestinationClick, pin, pixel, tick, draw_custom_pins(), interior_overlay_available(), interior_overview_ready() (+12 more)

### Community 84 - "HudRowFilter"
Cohesion: 0.20
Nodes (9): hud_filter_axis(), hud_filter_pixel(), HudRowFilter, rows, source_rows, TileTap, local, tile (+1 more)

### Community 85 - "ItemSource"
Cohesion: 0.22
Nodes (8): ItemTarget, instance, source, token, ItemSource, chest, ground, treasure

### Community 86 - "HudRotation"
Cohesion: 0.12
Nodes (14): hud_layout(), hud_pin_placement(), hud_rgb555(), HudLayout, center, half, HudPinPlacement, edge_weight (+6 more)

### Community 88 - "tile_disk_cache.hpp"
Cohesion: 0.20
Nodes (3): HudTile, key, pixels

### Community 89 - "language.cpp"
Cohesion: 0.13
Nodes (14): catalog(), cycle(), display_name(), encode(), field(), identify(), initialize(), Language (+6 more)

### Community 91 - "Texture"
Cohesion: 0.16
Nodes (10): Texture::fully_transparent(), Texel, alpha, color, Texture, height_, max_mip_side, max_side (+2 more)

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
Cohesion: 0.13
Nodes (13): NpcAttitudeScripts, addon_world, attack_state, bandit_armor, current_level, has_bandit_disguise, ignores_armor, ignores_fake_guild (+5 more)

### Community 99 - "TextureFormat"
Cohesion: 0.14
Nodes (14): TextureFormat, abgr8, argb1555, argb4444, argb8, bgr8, bgra8, dxt1 (+6 more)

### Community 100 - "MinimapRouteLayer"
Cohesion: 0.14
Nodes (12): MinimapRouteLayer, coverage, fog_revision, half, offset, pixels, projection, retry (+4 more)

### Community 102 - "world_map_interior.cpp"
Cohesion: 0.17
Nodes (6): EnclosedFloorSurvey::project_batch(), EnclosedFloorSurvey::rasterize_batch(), WorldMapInterior::WorldMapInterior(), interior_overview_level(), interior_overview_page(), write_interior_overview_patch()

### Community 103 - "Read"
Cohesion: 0.29
Nodes (6): Read, keys, serial, side, world, request_disk_tiles()

### Community 104 - "plugin.cpp"
Cohesion: 0.06
Nodes (40): begin_minimap_load(), end_minimap_load(), minimap_is_loading(), oCGame, set_flat_minimap(), can_draw(), clear_minimap_page(), copy_vector() (+32 more)

### Community 105 - "redraw_terrain"
Cohesion: 0.16
Nodes (18): exploration_enabled(), hud_dimensions(), hud_terrain_radius(), HudFormat, dithered, full_color, layered, square (+10 more)

### Community 106 - "map/exploration.cpp"
Cohesion: 0.16
Nodes (14): exploration_tiles(), cell_at(), exploration_bit(), exploration_radius_meters(), ExplorationProgress, ExplorationTiles, explored_bands(), is_explored() (+6 more)

### Community 107 - "TileDiskCache"
Cohesion: 0.13
Nodes (13): DiskTileBatch, read_ms, tiles, take_disk_tiles(), TileDiskCache, changed_, mutex_, pending_ (+5 more)

### Community 108 - "world_map_npcs.hpp"
Cohesion: 0.09
Nodes (21): MapNpcAttack, base_spell_damage, damage, name, spell_levels, MapNpcDamage, by_type, maximum (+13 more)

### Community 109 - "Pin"
Cohesion: 0.15
Nodes (13): NpcLink, session, symbol, unique, Pin, description, floor, hidden (+5 more)

### Community 110 - "ExplorationFade"
Cohesion: 0.29
Nodes (5): exploration_fades(), ExplorationFade, bands, start, tiles

### Community 112 - "ram_overlay.hpp"
Cohesion: 0.31
Nodes (5): RamTiles, bytes, seen, update_ram_overlay(), count_atlas_pixels()

### Community 113 - ".Blit"
Cohesion: 0.18
Nodes (14): draw_compass_labels(), draw_hud_quad(), draw_minimap_pins(), draw_navigation_pin(), draw_player_arrow(), draw_square_fallback(), hud_depth(), hud_vertex() (+6 more)

### Community 115 - "TileValidation"
Cohesion: 0.18
Nodes (10): TileValidation, active, candidates, leaf_index, poly_index, polygons, read_ms, started (+2 more)

### Community 116 - "time_point"
Cohesion: 0.24
Nodes (5): overlaps(), overlaps_leaf(), prepare_world_interior(), step_tile(), update_interior_tiles()

### Community 117 - "WorldTextureCache"
Cohesion: 0.14
Nodes (8): Entry, position, texture, WorldTextureCache, budget, bytes, order, textures

### Community 118 - "map_script.hpp"
Cohesion: 0.24
Nodes (8): instructions(), item_name(), literal_string(), symbol_at(), inspect(), Instruction, op, value

### Community 119 - "update_union_hud_probe"
Cohesion: 0.09
Nodes (27): update_union_hud_probe(), DecorationTilePixels, floor_at_time(), FloorTile, current, detail, detail_arrived, detail_ready (+19 more)

### Community 120 - "engine/world_map.hpp"
Cohesion: 0.20
Nodes (6): oCWorld, WorldMapTileRequest, keys, level, nearest, zCTexture

### Community 122 - "TileLayers"
Cohesion: 0.11
Nodes (18): TerrainPixels, TileLayers, decoration_weight, decorations, detail_weight, detailed_decorations, detailed_floor, detailed_previous_floor (+10 more)

### Community 123 - "WorldMapTileId"
Cohesion: 0.10
Nodes (14): AtlasSchedule, leaves_, ready_, remaining_, AtlasWork, cost_, finished_, total_ (+6 more)

### Community 125 - "ColorSample"
Cohesion: 0.17
Nodes (9): ColorSample, b, g, r, weight, ScrollbarColors, edge, thumb (+1 more)

### Community 126 - "ItemPlacement"
Cohesion: 0.25
Nodes (5): ItemPlacement, dont_render, hidden, item, y

### Community 127 - "item_search.hpp"
Cohesion: 0.36
Nodes (3): oCWorld, zCRenderer, zCTexture

### Community 130 - "route_stroke.hpp"
Cohesion: 0.16
Nodes (10): clip_route_pixel_to_circle(), round_route(), route_coverage_argb(), route_line_position(), RouteCoverage, core, outline, RouteLinePosition (+2 more)

### Community 131 - ".add_mesh"
Cohesion: 0.18
Nodes (5): portrait_texture(), skin_positions(), skin_texture_state(), standing_animation(), standing_bones()

### Community 132 - "Point"
Cohesion: 0.14
Nodes (22): diamond(), draw_arrow(), draw_destination_pin(), draw_exploration_fog(), draw_interior_atlas(), draw_pin_icon(), draw_pin_sprite(), draw_route() (+14 more)

### Community 133 - "skin_positions"
Cohesion: 0.15
Nodes (11): Face, color, points, texture, Portrait, bottom, faces, left (+3 more)

### Community 135 - "HudDimensions"
Cohesion: 0.15
Nodes (7): HudDimensions, height, texture_size, width, MinimapView, RamView, world_map_is_open()

### Community 136 - "ram_counter.cpp"
Cohesion: 0.28
Nodes (3): bettermap_live_bytes(), operator delete(), operator new()

### Community 140 - "CombatScriptInfo"
Cohesion: 0.11
Nodes (20): CombatScriptInfo, generic_rune_name, harmful_spell, has_immunity_marker, hidden_returning_spell, item_count_field, paladin_spells, piercing_protection (+12 more)

### Community 143 - "tile_disk_cache_tests.cpp"
Cohesion: 0.14
Nodes (10): await_atlas(), check(), restore(), system_path(), TestInstallation, root, source, staged (+2 more)

### Community 144 - "NpcPortraitTexture"
Cohesion: 0.38
Nodes (5): map_npc_portrait_texture(), NpcPortraitTexture, texture, uv, uploaded_portrait()

### Community 147 - "Binding"
Cohesion: 0.33
Nodes (6): Binding, default_index, label_item, legacy_option, scan_code_option, value_item

### Community 149 - "world_map_items.cpp"
Cohesion: 0.17
Nodes (16): classify(), dig_site(), dig_site_is_buried(), distance_to(), literal(), map_item_exists(), near_waypoint(), on_ground() (+8 more)

### Community 158 - "TileHeader"
Cohesion: 0.25
Nodes (7): TileHeader, checksum, format_id, geometry, world, x, z

### Community 159 - "ItemMarker"
Cohesion: 0.21
Nodes (8): ControlHelpLine, action, input, item_at(), ItemMarker, count, index, pixel

### Community 163 - "windows"
Cohesion: 0.12
Nodes (3): system_path(), migrate_cache_directory(), DllMain()

### Community 166 - "ItemFields"
Cohesion: 0.29
Nodes (6): ItemFields, base, category, description, flags, name

### Community 167 - "world_map_pins.hpp"
Cohesion: 0.16
Nodes (5): read(), refresh_links(), unique_instance(), write(), zCTexture

### Community 169 - "WorldMapLod"
Cohesion: 0.36
Nodes (4): WorldMapLod, from, start, target

### Community 172 - "LiveMap"
Cohesion: 0.29
Nodes (7): LiveMap, camera, enclosed, id, interior, pyramid, title

### Community 173 - "BetterMap on Steam Workshop"
Cohesion: 0.40
Nodes (4): BetterMap on Steam Workshop, First upload only, Prepare a release, Updates

### Community 175 - "WorldMapCamera"
Cohesion: 0.14
Nodes (11): cursor_position(), hud_marker_pixel(), Point, x, y, WorldMapCamera, bounds, center (+3 more)

### Community 178 - "MapNpcAttitude"
Cohesion: 0.40
Nodes (5): MapNpcAttitude, angry, friendly, hostile, neutral

### Community 179 - "npc_navigation.hpp"
Cohesion: 0.40
Nodes (3): npc_marker_position(), npc_route_target_moved(), npc_search_key()

### Community 180 - "Pixels"
Cohesion: 0.15
Nodes (9): CreaturePortrait, ambiguous, model_asset, pixels, Pixels, argb, end_column, first_column (+1 more)

### Community 182 - ".Blit"
Cohesion: 0.14
Nodes (40): append_npc_combat(), append_npc_protection(), bottom_map_button_row(), controls_layout(), draw_checkbox(), draw_controls(), draw_interior_button(), draw_item_search() (+32 more)

### Community 183 - "Triangle"
Cohesion: 0.29
Nodes (7): Triangle, a, b, c, cursor, first, last

### Community 184 - "Sample"
Cohesion: 0.40
Nodes (5): Sample, key, position, queued, y

### Community 186 - ".HandleEvent"
Cohesion: 0.29
Nodes (6): AtlasView, confirm_pin_dialog(), move_item_selection(), toggle_npc_search(), type_map_key(), type_npc_search_key()

### Community 188 - "NpcSearch"
Cohesion: 0.14
Nodes (14): NpcSearch, confirm, dirty, first, hits, length, open, selected (+6 more)

### Community 190 - "map_material.hpp"
Cohesion: 0.50
Nodes (3): advance_enclosed_geometry(), sun_blocker(), sun_blocker_name()

### Community 191 - "WorldMapInterior"
Cohesion: 0.13
Nodes (8): Column, first, floors, WorldMapInterior, columns_, direction_, next_, pending_

### Community 192 - "Candidate"
Cohesion: 0.50
Nodes (4): Candidate, cached, geometry, region

### Community 194 - "tile_disk_cache.cpp"
Cohesion: 0.24
Nodes (7): Clock, discard_tile_disk_reads(), staged_volume(), volume_header(), volume_name(), VolumeHeader, WorkshopSources

### Community 196 - "LegacyKey"
Cohesion: 0.67
Nodes (3): LegacyKey, code, name

### Community 197 - "refresh_map_npcs"
Cohesion: 0.26
Nodes (8): copy_position(), engine_activation_position(), NpcLocation, routine, spawn, refresh_map_npcs(), routine_position(), valid_location()

### Community 217 - "world_map_portrait.cpp"
Cohesion: 0.18
Nodes (13): DetachedModel, exact_portrait(), has_compiled_visual(), load_detached_npc_model(), map_npc_portrait_key(), portrait_pixels(), release_map_npc_portrait_texture(), ReleaseVisual (+5 more)

### Community 222 - "sample_npc_combat"
Cohesion: 0.57
Nodes (5): hidden_spell(), rune_damage(), rune_label(), sample_npc_combat(), spell_display_name()

### Community 233 - "CachedHudTile"
Cohesion: 0.30
Nodes (9): CachedHudTile, geometry, tile, read_tile(), save_disk_tile(), slot_path(), Write, write_tile() (+1 more)

### Community 237 - "CompassLabels"
Cohesion: 0.50
Nodes (4): CompassLabels, all, none, north_only

### Community 238 - "InventoryBehavior"
Cohesion: 0.50
Nodes (4): InventoryBehavior, hide, keep_position, move_left

### Community 239 - "NpcDestination"
Cohesion: 0.50
Nodes (4): NpcDestination, id, routed_approximate, routed_position

## Knowledge Gaps
- **864 isolated node(s):** `pixels`, `texture`, `last_seen`, `retry_upload`, `fade_start` (+859 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1183 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **106 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `Vec3` to `GroundItem`, `.add_mesh`, `EnclosedFloorSurvey`, `world_map_route.cpp`, `InteriorPlan`, `WorldInteriorSurvey`, `world_map.cpp`, `hud_layout.cpp`, `world_map_items.cpp`, `world_map_autorun.cpp`, `MapNpc`, `preview.cpp`, `read_union_hud_options`, `Vec3`, `npc_navigation.hpp`, `Triangle`, `Sample`, `Capture`, `OceanCrop`, `WorldMapInterior`, `engine/exploration.cpp`, `TerrainRequest`, `bsp_capture.cpp`, `refresh_map_npcs`, `update_world_map`, `union_hud_probe.cpp`, `TileKey`, `WorldMapRoute`, `interior_plan.hpp`, `optional`, `HudRotation`, `world_map_interior.cpp`, `plugin.cpp`, `redraw_terrain`, `NpcDestination`, `time_point`?**
  _High betweenness centrality (0.118) - this node is a cross-community bridge._
- **Are the 93 inferred relationships involving `main()` (e.g. with `sun_blocker_name()` and `cropped_level()`) actually correct?**
  _`main()` has 93 INFERRED edges - model-reasoned connections that need verification._
- **What connects `pixels`, `texture`, `last_seen` to the rest of the system?**
  _864 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `TileModels` be split into smaller, more focused modules?**
  _Cohesion score 0.09230769230769231 - nodes in this community are weakly interconnected._
- **Why does `span` connect `Vec3` to `TileModels`, `World`, `.add_mesh`, `route_stroke.hpp`, `WorldMapPyramid`, `world_map.cpp`, `world_map_pins.hpp`, `preview.cpp`, `engine/world_map.hpp`, `Capture`, `npc_services.hpp`, `engine/exploration.cpp`, `tile_disk_cache.cpp`, `bsp_capture.cpp`, `update_world_map`, `texture_for`, `texture.cpp`, `interior_plan.hpp`, `tile_disk_cache.hpp`, `uint64_t`, `world_map_interior.cpp`, `world_map_npcs.hpp`, `TileValidation`, `map_script.hpp`, `engine/world_map.hpp`, `WorldMapTileId`?**
  _High betweenness centrality (0.051) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `log_line()` (e.g. with `begin_union_hud_load()` and `capture_minimap_frame()`) actually correct?**
  _`log_line()` has 59 INFERRED edges - model-reasoned connections that need verification._
- **Should `GroundItem` be split into smaller, more focused modules?**
  _Cohesion score 0.1038961038961039 - nodes in this community are weakly interconnected._