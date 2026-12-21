# Graph Report - Gothic Minimap - union plugin  (2026-12-22)

## Corpus Check
- 96 files · ~154,471 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 10 file(s) not represented in the graph (top: .bat 4, (none) 1, .vm 1)

## Summary
- 2655 nodes · 6004 edges · 256 communities (141 shown, 115 thin omitted)
- Extraction: 90% EXTRACTED · 10% INFERRED · 0% AMBIGUOUS · INFERRED: 598 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `d33021d1`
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
- update_world_map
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
- InteriorMapSnapshot
- AtlasDisk
- world_map_interior.cpp
- hud.cpp
- upload_world_map_argb
- Vec3
- Run
- world_map_npcs.cpp
- WorldMapNavigation
- world_map.cpp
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
- HudDimensions
- HudTiming
- visits::import_save_worlds
- unordered_map
- union_hud_probe.cpp
- ItemSearch
- main
- WorldMapRoute
- interior_plan.hpp
- WorldTextureCache
- TileKey
- ItemSource
- HudPinPlacement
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
- Language
- CachedHudTile
- plugin.cpp
- redraw_terrain
- map/exploration.hpp
- TileDiskCache
- world_map_npcs.hpp
- Pin
- ExplorationFade
- ram_overlay.hpp
- .Blit
- TileValidation
- time_point
- span
- ExplorationFogTile
- WorldMapInteriorTileRequest
- main
- TileLayers
- hud_tile.hpp
- ColorSample
- ItemPlacement
- TextureFormat
- route_stroke.hpp
- Rgb
- Point
- Portrait
- generate-pin-art.py
- .rasterize
- ram_counter.cpp
- CombatScriptInfo
- tile_disk_cache_tests.cpp
- NpcPortraitTexture
- Binding
- world_map_items.cpp
- TileHeader
- InteriorTileStamp
- windows
- HudDial
- FloorTile
- WorldMapLod
- Stage
- BetterMap on Steam Workshop
- WorldMapCamera
- engine/world_map.hpp
- MapVertex
- CreaturePortrait
- .Blit
- Triangle
- Sample
- Texture
- NpcSearch
- map/exploration.cpp
- WorldMapInterior
- InventoryRune
- tile_disk_cache.cpp
- world_map_portrait.cpp
- LegacyKey
- AtlasTile
- TextSource
- Instruction
- world_map_portrait.cpp
- render_portrait
- ExplorationBand
- DllMain
- NpcDestination
- DiskTileBatch
- NpcSearchHit
- ItemGroup
- ControlHelpLine
- Candidate
- CompassLabels
- HudLayout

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

## Communities (256 total, 115 thin omitted)

### Community 0 - "TileModels"
Cohesion: 0.09
Nodes (21): AtlasCapture, capture, models, terrain_done, TileModels, excluded, face, front_facing_canopy (+13 more)

### Community 1 - "GroundItem"
Cohesion: 0.13
Nodes (12): GroundItem, amount, empty_site, instance, key, kind, locked, meters (+4 more)

### Community 2 - "World"
Cohesion: 0.15
Nodes (13): read(), Registry, snapshot(), World, bounds, center, extra_levels, level (+5 more)

### Community 3 - "EnclosedFloorSurvey"
Cohesion: 0.07
Nodes (15): EnclosedFloorSurvey::take_plan(), EnclosedFloorSurvey, columns_, floor_count_, next_, next_column_, origin_, pending_ (+7 more)

### Community 4 - "WorldMapPyramid"
Cohesion: 0.11
Nodes (17): LiveMap, camera, enclosed, id, interior, pyramid, title, world_map_pyramid() (+9 more)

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
Cohesion: 0.11
Nodes (22): log_line(), begin_union_hud_load(), end_union_hud_load(), begin_exploration_save_load(), configure_hooks(), install_exploration_hooks(), remove_exploration_hooks(), reset_exploration() (+14 more)

### Community 10 - "WorldInteriorSurvey"
Cohesion: 0.10
Nodes (17): world_map_interior_epoch(), WorldInteriorSurvey, enclosed, enclosed_geometry_done, epoch, feet, floor_change, focused_floor (+9 more)

### Community 11 - "update_world_map"
Cohesion: 0.13
Nodes (25): world_map_interior_plan(), AtlasView, bottom_map_button_row(), can_open_map(), close_world_map(), confirm_pin_dialog(), controls_layout(), focused() (+17 more)

### Community 12 - "Gothic Minimap"
Cohesion: 0.13
Nodes (11): Compatibility diagnostics, Geometry proof, Standalone geometry proof, Floor-aware local maps, Technical implementation plan, BSP leaf and polygon collections, Engine research, Win32 build and CTest evidence (+3 more)

### Community 13 - "hud_layout.cpp"
Cohesion: 0.15
Nodes (24): argb(), arrow_at(), arrow_pixel(), arrow_texture_pixel(), bezel_at(), bezel_pixel(), destination_pin_at(), destination_pin_texture_pixel() (+16 more)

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
Cohesion: 0.14
Nodes (13): ArcholosMagic, always, concussion, death_ball, fireball, ice_lance, special_casters, user_field (+5 more)

### Community 40 - "world_map_autorun.cpp"
Cohesion: 0.06
Nodes (36): AutorunInput, can_run(), configure_hooks(), continue_running(), feet_position(), gameplay_available(), hold_world_map_enter(), InputState (+28 more)

### Community 41 - "MapNpc"
Cohesion: 0.06
Nodes (30): MapNpc, approximate, attacks, attitude, base_damage, can_talk, dexterity, guild (+22 more)

### Community 42 - "world_map_disk.cpp"
Cohesion: 0.24
Nodes (14): stop_tile_disk_cache(), discard_atlas_disk_work(), discard_visited_atlas(), open_atlas_archive(), open_visited_atlas(), publish_atlas_archive(), read_atlas_detail(), read_atlas_tiles() (+6 more)

### Community 43 - "Vec3"
Cohesion: 0.24
Nodes (16): Vec3, x, y, z, advance_world_map_route(), world_map_remaining_distance(), world_map_route_distance(), world_map_route_head() (+8 more)

### Community 44 - "Archive"
Cohesion: 0.14
Nodes (11): HudTilePixels, map_tile_checksum(), Archive, assets_, current_details_, header_, input_, output_ (+3 more)

### Community 45 - "zoom_keys.cpp"
Cohesion: 0.17
Nodes (21): read_exploration_radius(), reset_settings_menu_scroll(), zCMenu, adjust_exploration_radius(), adjust_language(), check_activation_key_released(), configure_hook(), consume_menu_key() (+13 more)

### Community 46 - "Preview"
Cohesion: 0.08
Nodes (18): PendingPage, image, region, Preview::bmp(), Preview::overlay_pixels(), Preview, detail_size, floor_ (+10 more)

### Community 47 - "InteriorMapSnapshot"
Cohesion: 0.11
Nodes (16): InteriorTileCapture, bsp_done, capture, keys, models, snapshot, stamp, InteriorMapSnapshot (+8 more)

### Community 48 - "AtlasDisk"
Cohesion: 0.09
Nodes (18): AtlasDisk, changed_, generation_, mutex_, pending_, result_, stopped_, thread_ (+10 more)

### Community 49 - "world_map_interior.cpp"
Cohesion: 0.22
Nodes (3): EnclosedFloorSurvey::project_batch(), EnclosedFloorSurvey::rasterize_batch(), WorldMapInterior::WorldMapInterior()

### Community 50 - "hud.cpp"
Cohesion: 0.27
Nodes (11): can_draw(), clear_minimap_page(), copy_vector(), draw_map(), draw_minimap_hud(), draw_square(), release(), release_minimap_hud() (+3 more)

### Community 51 - "upload_world_map_argb"
Cohesion: 0.18
Nodes (17): exploration_revision(), pack_argb4444(), prepare_navigation_route(), prepare_navigation_textures(), refresh_hud_textures(), upload_arrow(), upload_bezel(), upload_dimming() (+9 more)

### Community 52 - "Vec3"
Cohesion: 0.14
Nodes (19): advance_enclosed_geometry(), begin_plan(), Clock, collect_interior_waypoints(), confirm_floor_change(), confirm_mode(), different_floor(), focus_world_interior() (+11 more)

### Community 53 - "Run"
Cohesion: 0.40
Nodes (3): Run, argb, count

### Community 54 - "world_map_npcs.cpp"
Cohesion: 0.12
Nodes (28): Attitude, attitude_to_hero(), copy_position(), engine_activation_position(), filter_option(), hidden_spell(), map_attitude(), map_npc_marker_fraction() (+20 more)

### Community 55 - "WorldMapNavigation"
Cohesion: 0.25
Nodes (7): WorldMapNavigation, custom_pin, destination, npc, remaining, route_head, route_revision

### Community 56 - "world_map.cpp"
Cohesion: 0.13
Nodes (33): browse_exploration(), AtlasKey, baseline_level(), clear_interior_tiles(), clear_world_map_tiles(), detail_level(), draw_interior_atlas(), draw_surface_atlas() (+25 more)

### Community 57 - "map_installation_fingerprint"
Cohesion: 0.33
Nodes (3): map_installation_fingerprint(), TileFingerprint, value

### Community 58 - "Capture"
Cohesion: 0.10
Nodes (15): Capture, decoded, detailed, faces, flat, forward, frames, leaf_index (+7 more)

### Community 59 - "ItemKind"
Cohesion: 0.15
Nodes (13): ItemKind, ammo, armor, chest, document, food, jewelry, other (+5 more)

### Community 60 - "npc_services.hpp"
Cohesion: 0.21
Nodes (23): available(), calls_teaching(), checks_unlearned(), Code, evaluate(), evaluate_guard(), Function, code (+15 more)

### Community 61 - "MapNpcId"
Cohesion: 0.28
Nodes (11): MapNpcId, instance, token, find_portrait_npc(), inspect_appearance(), log_portrait_status(), model_asset(), npc_model() (+3 more)

### Community 62 - "OceanCrop"
Cohesion: 0.07
Nodes (26): cropped_level(), Edges, east, north, south, west, OceanCrop, budget (+18 more)

### Community 63 - "MapRect"
Cohesion: 0.04
Nodes (51): ControlsLayout, button, column_gap, input_width, line_height, padding, panel, section_gap (+43 more)

### Community 64 - "engine/exploration.cpp"
Cohesion: 0.14
Nodes (17): CopyToCurrent, exploration_fog_tile(), on_copy_to_current(), on_save(), Save, save_fingerprint(), save_stamp(), SaveStamp (+9 more)

### Community 65 - "settings_menu_scroll.cpp"
Cohesion: 0.32
Nodes (9): cursor_position(), drag_to(), font_height(), keep_selection_visible(), measure(), move_y(), render_settings_menu(), scroll_settings_menu() (+1 more)

### Community 66 - "TerrainRequest"
Cohesion: 0.06
Nodes (35): compose_terrain(), compose_terrain_frame(), elapsed_ms(), terrain_mask(), TerrainFrame, capacity, compose_ms, composed (+27 more)

### Community 67 - "Region"
Cohesion: 0.14
Nodes (12): DecorationCapture, capture, complete, key, models, models_done, pixels, overlaps_leaf() (+4 more)

### Community 68 - "PolygonSurface"
Cohesion: 0.18
Nodes (11): fingerprint_polygon(), is_baked_canopy_backface(), map_polygon(), PolygonSurface, bounds, have_uv, points, read_polygon_surface() (+3 more)

### Community 69 - "update_world_map"
Cohesion: 0.09
Nodes (38): current_tiles(), exploration_bands(), exploration_tiles(), exploration_visible(), add_pin_at(), reset_world_map_autorun(), set_world_map_autorun_input_enabled(), can_route_to_pin() (+30 more)

### Community 70 - "texture_for"
Cohesion: 0.33
Nodes (7): texture_for(), sample_scrollbar_colors(), invisible_ocean_helper(), compiled_texture_name(), compiled_world_texture_name(), read_compiled_world_texture(), read_world_texture()

### Community 71 - "HudDimensions"
Cohesion: 0.15
Nodes (7): HudDimensions, height, texture_size, width, MinimapView, RamView, world_map_is_open()

### Community 72 - "HudTiming"
Cohesion: 0.17
Nodes (10): HudTiming, capture, compose, latency, since, texture, Timing, count (+2 more)

### Community 73 - "visits::import_save_worlds"
Cohesion: 0.33
Nodes (6): append_npc_combat(), mounted_geometry(), npc_damage_label(), NpcTooltipLine, indent, text

### Community 74 - "unordered_map"
Cohesion: 0.12
Nodes (13): GeneratedLabel, output, title, Label, needs_skill, text, Lessons, choices (+5 more)

### Community 75 - "union_hud_probe.cpp"
Cohesion: 0.08
Nodes (38): update_union_hud_probe(), renderer_surface_lost(), attach_panel(), clear_zoom_notice(), Clock, DecorationTilePixels, has_union_hud_tile(), hud_x() (+30 more)

### Community 76 - "ItemSearch"
Cohesion: 0.11
Nodes (16): ItemSearch, categories, counts, dirty, first, grouped_scale, groups, hits (+8 more)

### Community 78 - "main"
Cohesion: 0.20
Nodes (9): hud_filter_axis(), hud_filter_pixel(), HudRowFilter, rows, source_rows, TileTap, local, tile (+1 more)

### Community 81 - "WorldMapRoute"
Cohesion: 0.24
Nodes (7): oCNpc, oCWorld, WorldMapRoute, first_nonwalking_point, npc_target, points, reaches_pin

### Community 83 - "WorldTextureCache"
Cohesion: 0.14
Nodes (8): Entry, position, texture, WorldTextureCache, budget, bytes, order, textures

### Community 84 - "TileKey"
Cohesion: 0.15
Nodes (12): needs_union_hud_decorations(), needs_union_hud_detail(), FogView, fade_time, first, last, revision, hud_distance_to_tile() (+4 more)

### Community 85 - "ItemSource"
Cohesion: 0.22
Nodes (8): ItemTarget, instance, source, token, ItemSource, chest, ground, treasure

### Community 86 - "HudPinPlacement"
Cohesion: 0.40
Nodes (5): hud_pin_placement(), HudPinPlacement, edge_weight, outward, tip

### Community 88 - "tile_disk_cache.hpp"
Cohesion: 0.15
Nodes (10): CachedHudTile, geometry, tile, HudTile, key, pixels, read_tile(), Write (+2 more)

### Community 89 - "language.cpp"
Cohesion: 0.19
Nodes (9): catalog(), cycle(), display_name(), encode(), field(), identify(), initialize(), refresh() (+1 more)

### Community 91 - "bsp_capture.cpp"
Cohesion: 0.24
Nodes (11): begin_minimap_load(), capture_minimap_frame(), capture_union_bmp_once(), Clock, copy_vector(), InteriorTileCache, invalidate(), reset_minimap_capture() (+3 more)

### Community 93 - "PolygonBounds"
Cohesion: 0.18
Nodes (10): PolygonBounds, max_x, max_z, min_x, min_z, PolygonStamp, applied, bounds (+2 more)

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
Cohesion: 0.17
Nodes (12): NpcAttitudeScripts, addon_world, attack_state, bandit_armor, current_level, has_bandit_disguise, ignores_armor, ignores_fake_guild (+4 more)

### Community 99 - "WorldMapTileId"
Cohesion: 0.13
Nodes (12): AtlasSchedule, leaves_, ready_, remaining_, AtlasWork, cost_, finished_, total_ (+4 more)

### Community 100 - "MinimapRouteLayer"
Cohesion: 0.18
Nodes (11): MinimapRouteLayer, coverage, fog_revision, half, offset, pixels, projection, retry (+3 more)

### Community 102 - "Language"
Cohesion: 0.33
Nodes (5): Language, code, iso, name, page

### Community 103 - "CachedHudTile"
Cohesion: 0.25
Nodes (7): Read, keys, serial, side, world, request_disk_tiles(), save_disk_tile()

### Community 104 - "plugin.cpp"
Cohesion: 0.10
Nodes (20): end_minimap_load(), minimap_is_loading(), oCGame, set_flat_minimap(), oCGame, zCRnd_D3D, captures_map(), configure_hooks() (+12 more)

### Community 105 - "redraw_terrain"
Cohesion: 0.16
Nodes (20): exploration_enabled(), hud_dimensions(), hud_terrain_radius(), HudFormat, dithered, full_color, layered, square (+12 more)

### Community 106 - "map/exploration.hpp"
Cohesion: 0.21
Nodes (10): cell_at(), exploration_bit(), exploration_radius_meters(), ExplorationProgress, ExplorationTiles, explored_bands(), is_explored(), reveal_exploration() (+2 more)

### Community 107 - "TileDiskCache"
Cohesion: 0.12
Nodes (10): discard_tile_disk_reads(), TileDiskCache, changed_, mutex_, pending_, ready_, serial_, stopped_ (+2 more)

### Community 108 - "world_map_npcs.hpp"
Cohesion: 0.09
Nodes (22): MapNpcAttack, base_spell_damage, damage, name, spell_levels, MapNpcDamage, by_type, maximum (+14 more)

### Community 109 - "Pin"
Cohesion: 0.10
Nodes (19): follow(), NpcLink, session, symbol, unique, Pin, description, floor (+11 more)

### Community 110 - "ExplorationFade"
Cohesion: 0.40
Nodes (4): ExplorationFade, bands, start, tiles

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
Cohesion: 0.30
Nodes (4): overlaps(), prepare_world_interior(), step_tile(), update_interior_tiles()

### Community 117 - "span"
Cohesion: 0.32
Nodes (8): span, Byte, expand(), little16(), mix(), rgb565(), unpack(), unpack_block()

### Community 118 - "ExplorationFogTile"
Cohesion: 0.15
Nodes (8): FogTexture, fog, ready, texture, ExplorationFogTile::has_feather(), ExplorationFogTile, side, weights

### Community 119 - "WorldMapInteriorTileRequest"
Cohesion: 0.16
Nodes (10): WorldInteriorCapture, bsp_done, capture, models, request, WorldMapInteriorTileRequest, detail_level, key (+2 more)

### Community 120 - "main"
Cohesion: 0.14
Nodes (23): heading_on_map(), hud_fade_weight(), hud_filter_radius(), hud_world_radius(), hud_zoom_after_hold(), legacy_hud_zoom_percent(), npc_marker_position(), npc_route_target_moved() (+15 more)

### Community 122 - "TileLayers"
Cohesion: 0.11
Nodes (18): TerrainPixels, TileLayers, decoration_weight, decorations, detail_weight, detailed_decorations, detailed_floor, detailed_previous_floor (+10 more)

### Community 123 - "hud_tile.hpp"
Cohesion: 0.15
Nodes (4): item_key(), plant_instance(), npc_search_key(), interior_overlay_argb()

### Community 125 - "ColorSample"
Cohesion: 0.17
Nodes (9): ColorSample, b, g, r, weight, ScrollbarColors, edge, thumb (+1 more)

### Community 126 - "ItemPlacement"
Cohesion: 0.25
Nodes (5): ItemPlacement, dont_render, hidden, item, y

### Community 127 - "TextureFormat"
Cohesion: 0.14
Nodes (14): TextureFormat, abgr8, argb1555, argb4444, argb8, bgr8, bgra8, dxt1 (+6 more)

### Community 130 - "route_stroke.hpp"
Cohesion: 0.16
Nodes (10): clip_route_pixel_to_circle(), round_route(), route_coverage_argb(), route_line_position(), RouteCoverage, core, outline, RouteLinePosition (+2 more)

### Community 131 - "Rgb"
Cohesion: 0.18
Nodes (10): set_world_map_interior_overview(), hud_mix_overlay(), hud_mix_rgb(), Rgb, b, g, r, Texel (+2 more)

### Community 132 - "Point"
Cohesion: 0.13
Nodes (20): cursor_position(), draw_arrow(), draw_pin_icon(), draw_pin_sprite(), draw_route(), for_display_route_segment(), item_at(), ItemMarker (+12 more)

### Community 133 - "Portrait"
Cohesion: 0.14
Nodes (9): classic_face(), Portrait, bottom, faces, left, right, portrait_texture(), textures (+1 more)

### Community 135 - ".rasterize"
Cohesion: 0.23
Nodes (4): palette(), edge(), finite(), slope_shade()

### Community 136 - "ram_counter.cpp"
Cohesion: 0.28
Nodes (3): bettermap_live_bytes(), operator delete(), operator new()

### Community 140 - "CombatScriptInfo"
Cohesion: 0.08
Nodes (26): CombatScriptInfo, generic_rune_name, harmful_spell, has_immunity_marker, hidden_returning_spell, item_count_field, item_description_field, item_flags_field (+18 more)

### Community 143 - "tile_disk_cache_tests.cpp"
Cohesion: 0.14
Nodes (10): await_atlas(), check(), restore(), system_path(), TestInstallation, root, source, staged (+2 more)

### Community 144 - "NpcPortraitTexture"
Cohesion: 0.16
Nodes (14): CreatureAppearance, details, instance, map_npc_portrait_key(), map_npc_portrait_texture(), NpcPortraitTexture, texture, uv (+6 more)

### Community 147 - "Binding"
Cohesion: 0.33
Nodes (6): Binding, default_index, label_item, legacy_option, scan_code_option, value_item

### Community 149 - "world_map_items.cpp"
Cohesion: 0.07
Nodes (34): instructions(), item_name(), literal_string(), symbol_at(), classify(), dig_site(), dig_site_is_buried(), distance_to() (+26 more)

### Community 158 - "TileHeader"
Cohesion: 0.25
Nodes (7): TileHeader, checksum, format_id, geometry, world, x, z

### Community 159 - "InteriorTileStamp"
Cohesion: 0.22
Nodes (7): interior_stamp(), InteriorTileEntry, pixels, stamp, InteriorTileStamp, cells, hash

### Community 166 - "HudDial"
Cohesion: 0.31
Nodes (6): arrow_screen_size(), hud_bezel_argb4444(), hud_rgb555(), hud_terrain_argb1555(), HudDial, scale

### Community 167 - "FloorTile"
Cohesion: 0.12
Nodes (16): floor_at_time(), FloorTile, current, detail, detail_arrived, detail_ready, previous, previous_detail (+8 more)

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

### Community 178 - "engine/world_map.hpp"
Cohesion: 0.20
Nodes (6): oCWorld, WorldMapTileRequest, keys, level, nearest, zCTexture

### Community 179 - "MapVertex"
Cohesion: 0.22
Nodes (7): Face, color, points, texture, MapVertex, position, uv

### Community 180 - "CreaturePortrait"
Cohesion: 0.33
Nodes (4): CreaturePortrait, ambiguous, model_asset, pixels

### Community 182 - ".Blit"
Cohesion: 0.15
Nodes (35): exploration_fades(), append_npc_protection(), center_of(), diamond(), draw_checkbox(), draw_controls(), draw_destination_pin(), draw_exploration_fog() (+27 more)

### Community 183 - "Triangle"
Cohesion: 0.29
Nodes (7): Triangle, a, b, c, cursor, first, last

### Community 184 - "Sample"
Cohesion: 0.40
Nodes (5): Sample, key, position, queued, y

### Community 186 - "Texture"
Cohesion: 0.22
Nodes (7): Texture::fully_transparent(), Texture, height_, max_mip_side, max_side, pixels_, width_

### Community 188 - "NpcSearch"
Cohesion: 0.05
Nodes (45): click_pins(), destination_custom_pin(), DestinationClick, pin, pixel, tick, draw_custom_pins(), interior_overview_ready() (+37 more)

### Community 190 - "map/exploration.cpp"
Cohesion: 0.42
Nodes (4): read_exploration(), read_value(), write_exploration(), write_value()

### Community 191 - "WorldMapInterior"
Cohesion: 0.13
Nodes (8): Column, first, floors, WorldMapInterior, columns_, direction_, next_, pending_

### Community 192 - "InventoryRune"
Cohesion: 0.20
Nodes (9): InventoryRune, damage_symbol, name, spell_id, types, Rune, damage_symbol, name (+1 more)

### Community 194 - "tile_disk_cache.cpp"
Cohesion: 0.32
Nodes (8): Clock, slot_path(), staged_volume(), volume_header(), volume_name(), VolumeHeader, WorkshopSources, write_tile()

### Community 195 - "world_map_portrait.cpp"
Cohesion: 0.17
Nodes (9): DetachedModel, has_compiled_visual(), load_detached_npc_model(), release_map_npc_portrait_texture(), ReleasePrototype, ReleaseVisual, reset_map_npc_portraits(), upload_map_npc_portrait() (+1 more)

### Community 196 - "LegacyKey"
Cohesion: 0.67
Nodes (3): LegacyKey, code, name

### Community 199 - "AtlasTile"
Cohesion: 0.09
Nodes (20): AtlasTile, fade_start, last_seen, pixels, retry_upload, texture, hovered_npc_group(), hovered_portrait_key() (+12 more)

### Community 200 - "TextSource"
Cohesion: 0.40
Nodes (5): TextSource, dialogue, item, literal, talent

### Community 203 - "Instruction"
Cohesion: 0.50
Nodes (4): Instruction, arg, index, op

### Community 217 - "world_map_portrait.cpp"
Cohesion: 0.19
Nodes (11): CachedPortrait, appearance, has_model, pixels, exact_portrait(), Pixels, argb, end_column (+3 more)

### Community 222 - "render_portrait"
Cohesion: 0.31
Nodes (5): render_portrait(), skin_positions(), skin_texture_state(), standing_animation(), standing_bones()

### Community 233 - "ExplorationBand"
Cohesion: 0.22
Nodes (7): ExplorationBand, bottom, spans, top, ExplorationSpan, left, right

### Community 239 - "NpcDestination"
Cohesion: 0.50
Nodes (4): NpcDestination, id, routed_approximate, routed_position

### Community 247 - "DiskTileBatch"
Cohesion: 0.32
Nodes (4): DiskTileBatch, read_ms, tiles, take_disk_tiles()

### Community 248 - "NpcSearchHit"
Cohesion: 0.50
Nodes (4): NpcSearchHit, id, meters, rank

### Community 249 - "ItemGroup"
Cohesion: 0.40
Nodes (4): ItemGroup, center, count, index

### Community 250 - "ControlHelpLine"
Cohesion: 0.67
Nodes (3): ControlHelpLine, action, input

### Community 251 - "Candidate"
Cohesion: 0.50
Nodes (4): Candidate, cached, geometry, region

### Community 252 - "CompassLabels"
Cohesion: 0.50
Nodes (4): CompassLabels, all, none, north_only

### Community 253 - "HudLayout"
Cohesion: 0.50
Nodes (4): hud_layout(), HudLayout, center, half

## Knowledge Gaps
- **877 isolated node(s):** `spell_id`, `damage_symbol`, `name`, `user_field`, `always` (+872 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1201 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **115 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `Vec3` to `GroundItem`, `EnclosedFloorSurvey`, `WorldMapPyramid`, `Portrait`, `world_map_route.cpp`, `.rasterize`, `InteriorPlan`, `WorldInteriorSurvey`, `update_world_map`, `hud_layout.cpp`, `world_map_items.cpp`, `world_map_autorun.cpp`, `MapNpc`, `world_map_interior.cpp`, `hud.cpp`, `MapVertex`, `Vec3`, `world_map_npcs.cpp`, `Triangle`, `world_map.cpp`, `Sample`, `Capture`, `NpcSearch`, `OceanCrop`, `WorldMapInterior`, `engine/exploration.cpp`, `TerrainRequest`, `update_world_map`, `union_hud_probe.cpp`, `WorldMapRoute`, `interior_plan.hpp`, `TileKey`, `bsp_capture.cpp`, `redraw_terrain`, `NpcDestination`, `time_point`, `WorldMapInteriorTileRequest`, `main`?**
  _High betweenness centrality (0.082) - this node is a cross-community bridge._
- **Are the 93 inferred relationships involving `main()` (e.g. with `sun_blocker_name()` and `cropped_level()`) actually correct?**
  _`main()` has 93 INFERRED edges - model-reasoned connections that need verification._
- **What connects `spell_id`, `damage_symbol`, `name` to the rest of the system?**
  _877 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `TileModels` be split into smaller, more focused modules?**
  _Cohesion score 0.09090909090909091 - nodes in this community are weakly interconnected._
- **Why does `span` connect `span` to `World`, `Rgb`, `route_stroke.hpp`, `Portrait`, `.rasterize`, `world_map_items.cpp`, `Vec3`, `engine/world_map.hpp`, `upload_world_map_argb`, `MapVertex`, `WorldMapNavigation`, `Capture`, `npc_services.hpp`, `OceanCrop`, `tile_disk_cache.cpp`, `PolygonSurface`, `update_world_map`, `texture_for`, `interior_plan.hpp`, `bsp_capture.cpp`, `uint64_t`, `render_portrait`, `WorldMapTileId`, `TileDiskCache`, `world_map_npcs.hpp`, `Pin`, `TileValidation`, `main`, `hud_tile.hpp`?**
  _High betweenness centrality (0.045) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `log_line()` (e.g. with `begin_union_hud_load()` and `capture_minimap_frame()`) actually correct?**
  _`log_line()` has 59 INFERRED edges - model-reasoned connections that need verification._
- **Should `GroundItem` be split into smaller, more focused modules?**
  _Cohesion score 0.13333333333333333 - nodes in this community are weakly interconnected._