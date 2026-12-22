# Graph Report - Gothic Minimap - union plugin  (2026-12-22)

## Corpus Check
- 96 files · ~157,669 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 10 file(s) not represented in the graph (top: .bat 4, (none) 1, .vm 1)

## Summary
- 2703 nodes · 6094 edges · 230 communities (126 shown, 104 thin omitted)
- Extraction: 90% EXTRACTED · 10% INFERRED · 0% AMBIGUOUS · INFERRED: 622 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `7e3855d7`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- TileModels
- GroundItem
- World
- EnclosedFloorSurvey
- union_hud_probe.cpp
- world_map_route.cpp
- common.ps1
- TerrainTile
- InteriorPlan
- log_line
- plugin.cpp
- windows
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
- InteriorTileCapture
- world_map_autorun.cpp
- MapNpc
- world_map_disk.cpp
- Vec3
- Archive
- zoom_keys.cpp
- Preview
- .add_mesh
- AtlasDisk
- texture.cpp
- Capture
- ULONGLONG
- WorldMapInteriorTileRequest
- main
- refresh_map_npcs
- WorldMapNavigation
- world_map.cpp
- settings_menu_scroll.cpp
- interior_map.cpp
- ArcholosMagic
- npc_services.hpp
- world_map_portrait.cpp
- OceanCrop
- MapRect
- engine/exploration.cpp
- tile_disk_cache.cpp
- TerrainRequest
- TextureFormat
- CachedHudTile
- read_pointer
- texture_for
- rune_damage
- HudTiming
- engine/world_map.hpp
- WorldTextureCache
- update_union_hud_probe
- ItemSearch
- hud_tile.hpp
- Portrait
- interior_plan.hpp
- Texture
- Pixels
- .add
- Pin
- SpellChargeSymbols
- language.cpp
- bsp_capture.cpp
- FloorTile
- uint64_t
- Command
- Row
- array
- WorldMapTileId
- interior_map.hpp
- Region
- ArcholosMageLoadout
- InventoryRune
- HudDimensions
- DecorationCapture
- DiskTileBatch
- Read
- WorldInteriorSurvey
- TileDiskCache
- ram_overlay.hpp
- .HandleEvent
- TileValidation
- time_point
- AtlasTile
- PolygonBounds
- Candidate
- WorldMapPyramid
- TileLayers
- Run
- ColorSample
- Texel
- NpcSearch
- route_stroke.hpp
- Binding
- Point
- HudTile
- generate-pin-art.py
- algorithm
- ram_counter.cpp
- CombatScriptInfo
- main
- NpcDestination
- InteriorTileCapture
- world_map_items.cpp
- TileHeader
- NpcPortraitTexture
- LegacyKey
- WorldMapLod
- BetterMap on Steam Workshop
- WorldMapCamera
- .Blit
- world_map_npcs.cpp
- FogView
- .draw_mesh
- InteriorTile
- WorldMapInterior
- CreaturePortrait
- bsp_capture.cpp
- vector
- istream
- CompassLabels
- Triangle
- world_map_portrait.cpp
- NpcTooltipLine

## God Nodes (most connected - your core abstractions)
1. `main()` - 122 edges
2. `Vec3` - 116 edges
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
- `main()` --calls--> `cropped_level()`  [INFERRED]
  tests/map_preview_tests.cpp → src/engine/ocean_crop.hpp
- `main()` --calls--> `is_world_save()`  [INFERRED]
  tests/map_preview_tests.cpp → src/engine/world_archive.hpp
- `main()` --calls--> `read_world_geometry()`  [INFERRED]
  tests/map_preview_tests.cpp → src/engine/world_archive.hpp
- `main()` --calls--> `exploration_bit()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/exploration.hpp

## Import Cycles
- None detected.

## Communities (230 total, 104 thin omitted)

### Community 0 - "TileModels"
Cohesion: 0.12
Nodes (17): TileModels, excluded, face, front_facing_canopy, leaf_index, node_index, node_visual_id, prop_base (+9 more)

### Community 1 - "GroundItem"
Cohesion: 0.06
Nodes (27): GroundItem, amount, empty_site, instance, key, kind, locked, meters (+19 more)

### Community 2 - "World"
Cohesion: 0.14
Nodes (13): read(), Registry, snapshot(), World, bounds, center, extra_levels, level (+5 more)

### Community 3 - "EnclosedFloorSurvey"
Cohesion: 0.06
Nodes (23): Column, first, floors, EnclosedFloorSurvey::take_plan(), EnclosedFloorSurvey, columns_, floor_count_, next_ (+15 more)

### Community 4 - "union_hud_probe.cpp"
Cohesion: 0.10
Nodes (27): attach_panel(), clear_zoom_notice(), Clock, hud_x(), HudFormat, dithered, full_color, layered (+19 more)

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
Nodes (25): log_line(), begin_union_hud_load(), begin_exploration_save_load(), configure_hooks(), install_exploration_hooks(), remove_exploration_hooks(), reset_exploration(), Trace (+17 more)

### Community 10 - "plugin.cpp"
Cohesion: 0.05
Nodes (45): begin_minimap_load(), capture_minimap_frame(), end_minimap_load(), invalidate(), minimap_is_loading(), oCGame, reset_minimap_capture(), set_flat_minimap() (+37 more)

### Community 11 - "windows"
Cohesion: 0.10
Nodes (5): system_path(), migrate_cache_directory(), DllMain(), pin_path(), write_destination()

### Community 12 - "Gothic Minimap"
Cohesion: 0.13
Nodes (11): Compatibility diagnostics, Geometry proof, Standalone geometry proof, Floor-aware local maps, Technical implementation plan, BSP leaf and polygon collections, Engine research, Win32 build and CTest evidence (+3 more)

### Community 13 - "hud_layout.cpp"
Cohesion: 0.09
Nodes (35): arrow_screen_size(), argb(), arrow_at(), arrow_pixel(), arrow_texture_pixel(), bezel_at(), bezel_pixel(), destination_pin_at() (+27 more)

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

### Community 39 - "InteriorTileCapture"
Cohesion: 0.12
Nodes (13): draw_model_surface(), InteriorTileCapture, bsp_done, capture, keys, models, snapshot, stamp (+5 more)

### Community 40 - "world_map_autorun.cpp"
Cohesion: 0.05
Nodes (43): AutorunInput, can_run(), configure_hooks(), continue_running(), feet_position(), gameplay_available(), hold_world_map_enter(), InputState (+35 more)

### Community 41 - "MapNpc"
Cohesion: 0.04
Nodes (51): MapNpc, approximate, attacks, attitude, base_damage, can_talk, dexterity, guild (+43 more)

### Community 42 - "world_map_disk.cpp"
Cohesion: 0.24
Nodes (14): stop_tile_disk_cache(), discard_atlas_disk_work(), discard_visited_atlas(), open_atlas_archive(), open_visited_atlas(), publish_atlas_archive(), read_atlas_detail(), read_atlas_tiles() (+6 more)

### Community 43 - "Vec3"
Cohesion: 0.18
Nodes (18): npc_marker_position(), npc_route_target_moved(), Vec3, x, y, z, advance_world_map_route(), world_map_remaining_distance() (+10 more)

### Community 44 - "Archive"
Cohesion: 0.14
Nodes (11): HudTilePixels, map_tile_checksum(), Archive, assets_, current_details_, header_, input_, output_ (+3 more)

### Community 45 - "zoom_keys.cpp"
Cohesion: 0.18
Nodes (21): read_exploration_radius(), reset_settings_menu_scroll(), zCMenu, adjust_exploration_radius(), adjust_language(), check_activation_key_released(), configure_hook(), consume_menu_key() (+13 more)

### Community 46 - "Preview"
Cohesion: 0.08
Nodes (18): PendingPage, image, region, Preview::bmp(), Preview::overlay_pixels(), Preview, detail_size, floor_ (+10 more)

### Community 47 - ".add_mesh"
Cohesion: 0.15
Nodes (6): classic_face(), portrait_texture(), skin_positions(), skin_texture_state(), standing_animation(), standing_bones()

### Community 48 - "AtlasDisk"
Cohesion: 0.09
Nodes (18): AtlasDisk, changed_, generation_, mutex_, pending_, result_, stopped_, thread_ (+10 more)

### Community 49 - "texture.cpp"
Cohesion: 0.34
Nodes (8): span, Byte, expand(), little16(), mix(), rgb565(), unpack(), unpack_block()

### Community 50 - "Capture"
Cohesion: 0.14
Nodes (14): Capture, decoded, detailed, faces, flat, forward, frames, leaf_index (+6 more)

### Community 51 - "ULONGLONG"
Cohesion: 0.15
Nodes (17): renderer_surface_lost(), pack_argb4444(), prepare_navigation_textures(), SurfaceDimming, from, started, target, upload_world_map_argb() (+9 more)

### Community 52 - "WorldMapInteriorTileRequest"
Cohesion: 0.16
Nodes (10): WorldInteriorCapture, bsp_done, capture, models, request, WorldMapInteriorTileRequest, detail_level, key (+2 more)

### Community 53 - "main"
Cohesion: 0.10
Nodes (35): needs_union_hud_decorations(), needs_union_hud_detail(), hud_distance_to_tile(), hud_fade_weight(), hud_filter_radius(), hud_mix_overlay(), hud_mix_rgb(), hud_tile_at() (+27 more)

### Community 54 - "refresh_map_npcs"
Cohesion: 0.18
Nodes (12): Attitude, attitude_to_hero(), copy_position(), engine_activation_position(), map_attitude(), NpcLocation, routine, spawn (+4 more)

### Community 55 - "WorldMapNavigation"
Cohesion: 0.25
Nodes (7): WorldMapNavigation, custom_pin, destination, npc, remaining, route_head, route_revision

### Community 56 - "world_map.cpp"
Cohesion: 0.07
Nodes (57): world_map_interior_plan(), AtlasKey, baseline_level(), can_open_map(), clear_interior_tiles(), clear_world_map_tiles(), close_world_map(), ControlHelpLine (+49 more)

### Community 57 - "settings_menu_scroll.cpp"
Cohesion: 0.29
Nodes (9): cursor_position(), drag_to(), font_height(), keep_selection_visible(), measure(), move_y(), render_settings_menu(), scroll_settings_menu() (+1 more)

### Community 58 - "interior_map.cpp"
Cohesion: 0.13
Nodes (20): advance_enclosed_geometry(), begin_plan(), Clock, collect_interior_waypoints(), confirm_floor_change(), confirm_mode(), different_floor(), focus_world_interior() (+12 more)

### Community 59 - "ArcholosMagic"
Cohesion: 0.15
Nodes (13): ArcholosMagic, always, concussion, death_ball, fireball, ice_lance, special_casters, user_field (+5 more)

### Community 60 - "npc_services.hpp"
Cohesion: 0.08
Nodes (45): available(), calls_teaching(), checks_unlearned(), Code, evaluate(), evaluate_guard(), Function, code (+37 more)

### Community 61 - "world_map_portrait.cpp"
Cohesion: 0.26
Nodes (12): MapNpcId, instance, token, find_portrait_npc(), inspect_appearance(), log_portrait_status(), model_asset(), npc_model() (+4 more)

### Community 62 - "OceanCrop"
Cohesion: 0.07
Nodes (27): cropped_level(), Edges, east, north, south, west, OceanCrop, budget (+19 more)

### Community 63 - "MapRect"
Cohesion: 0.04
Nodes (51): ControlsLayout, button, column_gap, input_width, line_height, padding, panel, section_gap (+43 more)

### Community 64 - "engine/exploration.cpp"
Cohesion: 0.12
Nodes (22): browse_exploration(), CopyToCurrent, current_tiles(), exploration_bands(), exploration_enabled(), exploration_fades(), exploration_fog_tile(), exploration_revision() (+14 more)

### Community 65 - "tile_disk_cache.cpp"
Cohesion: 0.32
Nodes (7): Clock, map_installation_fingerprint(), staged_volume(), volume_header(), volume_name(), VolumeHeader, WorkshopSources

### Community 66 - "TerrainRequest"
Cohesion: 0.06
Nodes (35): compose_terrain(), compose_terrain_frame(), elapsed_ms(), terrain_mask(), TerrainFrame, capacity, compose_ms, composed (+27 more)

### Community 67 - "TextureFormat"
Cohesion: 0.14
Nodes (14): TextureFormat, abgr8, argb1555, argb4444, argb8, bgr8, bgra8, dxt1 (+6 more)

### Community 68 - "CachedHudTile"
Cohesion: 0.31
Nodes (8): CachedHudTile, geometry, tile, read_tile(), save_disk_tile(), Write, write_tile(), world

### Community 69 - "read_pointer"
Cohesion: 0.07
Nodes (54): exploration_visible(), add_pin_at(), reset_world_map_autorun(), set_world_map_autorun_input_enabled(), can_route_to_pin(), choose_search_result(), click_items(), click_map() (+46 more)

### Community 70 - "texture_for"
Cohesion: 0.40
Nodes (6): sample_scrollbar_colors(), invisible_ocean_helper(), compiled_texture_name(), compiled_world_texture_name(), read_compiled_world_texture(), read_world_texture()

### Community 71 - "rune_damage"
Cohesion: 0.17
Nodes (10): hidden_spell(), rune_damage(), rune_initializer_sources(), rune_label(), spell_display_name(), SpellPreviewData, damage_symbol, name (+2 more)

### Community 72 - "HudTiming"
Cohesion: 0.17
Nodes (10): HudTiming, capture, compose, latency, since, texture, Timing, count (+2 more)

### Community 73 - "engine/world_map.hpp"
Cohesion: 0.25
Nodes (6): oCWorld, WorldMapTileRequest, keys, level, nearest, zCTexture

### Community 74 - "WorldTextureCache"
Cohesion: 0.18
Nodes (8): Entry, position, texture, WorldTextureCache, budget, bytes, order, textures

### Community 75 - "update_union_hud_probe"
Cohesion: 0.11
Nodes (31): update_union_hud_probe(), set_exploration_animations(), set_exploration_enabled(), set_exploration_radius(), update_exploration(), DecorationTilePixels, has_union_hud_tile(), hud_dimensions() (+23 more)

### Community 76 - "ItemSearch"
Cohesion: 0.09
Nodes (20): ItemGroup, center, count, index, ItemSearch, categories, counts, dirty (+12 more)

### Community 78 - "hud_tile.hpp"
Cohesion: 0.20
Nodes (9): hud_filter_axis(), hud_filter_pixel(), HudRowFilter, rows, source_rows, TileTap, local, tile (+1 more)

### Community 81 - "Portrait"
Cohesion: 0.15
Nodes (11): Face, color, points, texture, Portrait, bottom, faces, left (+3 more)

### Community 82 - "interior_plan.hpp"
Cohesion: 0.18
Nodes (3): InteriorPlan, normalize_cached_background(), interior_overlay_argb()

### Community 83 - "Texture"
Cohesion: 0.14
Nodes (8): texture_for(), Texture::fully_transparent(), Texture, height_, max_mip_side, max_side, pixels_, width_

### Community 84 - "Pixels"
Cohesion: 0.16
Nodes (12): CachedPortrait, appearance, has_model, pixels, exact_portrait(), Pixels, argb, end_column (+4 more)

### Community 85 - ".add"
Cohesion: 0.33
Nodes (3): slot_path(), TileFingerprint, value

### Community 86 - "Pin"
Cohesion: 0.10
Nodes (19): follow(), NpcLink, session, symbol, unique, Pin, description, floor (+11 more)

### Community 88 - "SpellChargeSymbols"
Cohesion: 0.20
Nodes (10): SpellChargeSymbols, attribute, cast, debug, hero, instance_id, invest, log_category (+2 more)

### Community 89 - "language.cpp"
Cohesion: 0.13
Nodes (14): catalog(), cycle(), display_name(), encode(), field(), identify(), initialize(), Language (+6 more)

### Community 91 - "bsp_capture.cpp"
Cohesion: 0.22
Nodes (9): fingerprint_polygon(), is_baked_canopy_backface(), map_polygon(), PolygonSurface, bounds, have_uv, points, read_polygon_surface() (+1 more)

### Community 93 - "FloorTile"
Cohesion: 0.07
Nodes (27): floor_at_time(), FloorTile, current, detail, detail_arrived, detail_ready, previous, previous_detail (+19 more)

### Community 94 - "uint64_t"
Cohesion: 0.14
Nodes (18): cache_portrait(), DetailHeader, assets, checksum, level, revision, version, x (+10 more)

### Community 95 - "Command"
Cohesion: 0.10
Nodes (20): AtlasDiskOperation, discard, open, publish, read, read_detail, write, write_detail (+12 more)

### Community 96 - "Row"
Cohesion: 0.11
Nodes (15): ItemPlacement, dont_render, hidden, item, y, Row, control, heading (+7 more)

### Community 97 - "array"
Cohesion: 0.17
Nodes (12): NpcAttitudeScripts, addon_world, attack_state, bandit_armor, current_level, has_bandit_disguise, ignores_armor, ignores_fake_guild (+4 more)

### Community 99 - "WorldMapTileId"
Cohesion: 0.13
Nodes (12): AtlasSchedule, leaves_, ready_, remaining_, AtlasWork, cost_, finished_, total_ (+4 more)

### Community 100 - "interior_map.hpp"
Cohesion: 0.43
Nodes (4): InteriorPlan, oCNpc, oCWorld, WorldMapInterior

### Community 102 - "Region"
Cohesion: 0.18
Nodes (9): AtlasCapture, capture, models, terrain_done, overlaps_leaf(), Region, radius, x (+1 more)

### Community 103 - "ArcholosMageLoadout"
Cohesion: 0.14
Nodes (14): ArcholosMageLoadout, chapter, concussion, current_world, fire_guild, fireball, ice_lance, lightning (+6 more)

### Community 104 - "InventoryRune"
Cohesion: 0.33
Nodes (6): InventoryRune, damage_symbol, name, spell_id, type_label, types

### Community 105 - "HudDimensions"
Cohesion: 0.15
Nodes (7): HudDimensions, height, texture_size, width, MinimapView, RamView, world_map_is_open()

### Community 106 - "DecorationCapture"
Cohesion: 0.25
Nodes (7): DecorationCapture, capture, complete, key, models, models_done, pixels

### Community 107 - "DiskTileBatch"
Cohesion: 0.32
Nodes (4): DiskTileBatch, read_ms, tiles, take_disk_tiles()

### Community 108 - "Read"
Cohesion: 0.29
Nodes (6): Read, keys, serial, side, world, request_disk_tiles()

### Community 109 - "WorldInteriorSurvey"
Cohesion: 0.10
Nodes (16): world_map_interior_epoch(), WorldInteriorSurvey, enclosed, enclosed_geometry_done, epoch, feet, floor_change, focused_floor (+8 more)

### Community 110 - "TileDiskCache"
Cohesion: 0.15
Nodes (10): discard_tile_disk_reads(), TileDiskCache, changed_, mutex_, pending_, ready_, serial_, stopped_ (+2 more)

### Community 112 - "ram_overlay.hpp"
Cohesion: 0.21
Nodes (7): RamTiles, bytes, seen, draw_navigation_pin(), navigation_pin_size(), update_ram_overlay(), count_atlas_pixels()

### Community 113 - ".HandleEvent"
Cohesion: 0.29
Nodes (6): AtlasView, confirm_pin_dialog(), move_item_selection(), toggle_npc_search(), type_map_key(), type_npc_search_key()

### Community 115 - "TileValidation"
Cohesion: 0.18
Nodes (10): TileValidation, active, candidates, leaf_index, poly_index, polygons, read_ms, started (+2 more)

### Community 116 - "time_point"
Cohesion: 0.27
Nodes (5): InteriorTileCache, overlaps(), prepare_world_interior(), step_tile(), update_interior_tiles()

### Community 117 - "AtlasTile"
Cohesion: 0.33
Nodes (6): AtlasTile, fade_start, last_seen, pixels, retry_upload, texture

### Community 118 - "PolygonBounds"
Cohesion: 0.20
Nodes (10): PolygonBounds, max_x, max_z, min_x, min_z, PolygonStamp, applied, bounds (+2 more)

### Community 119 - "Candidate"
Cohesion: 0.50
Nodes (4): Candidate, cached, geometry, region

### Community 120 - "WorldMapPyramid"
Cohesion: 0.12
Nodes (13): LiveMap, camera, enclosed, id, interior, pyramid, title, world_map_pyramid() (+5 more)

### Community 122 - "TileLayers"
Cohesion: 0.06
Nodes (26): TerrainPixels, TileLayers, decoration_weight, decorations, detail_weight, detailed_decorations, detailed_floor, detailed_previous_floor (+18 more)

### Community 123 - "Run"
Cohesion: 0.40
Nodes (3): Run, argb, count

### Community 125 - "ColorSample"
Cohesion: 0.17
Nodes (9): ColorSample, b, g, r, weight, ScrollbarColors, edge, thumb (+1 more)

### Community 126 - "Texel"
Cohesion: 0.40
Nodes (4): set_world_map_interior_overview(), Texel, alpha, color

### Community 127 - "NpcSearch"
Cohesion: 0.14
Nodes (14): NpcSearch, confirm, dirty, first, hits, length, open, selected (+6 more)

### Community 130 - "route_stroke.hpp"
Cohesion: 0.19
Nodes (9): clip_route_pixel_to_circle(), route_coverage_argb(), route_line_position(), RouteCoverage, core, outline, RouteLinePosition, head (+1 more)

### Community 131 - "Binding"
Cohesion: 0.33
Nodes (6): Binding, default_index, label_item, legacy_option, scan_code_option, value_item

### Community 132 - "Point"
Cohesion: 0.07
Nodes (46): draw_compass_labels(), draw_hud_quad(), draw_minimap_pins(), draw_player_arrow(), draw_square_fallback(), hud_depth(), hud_vertex(), dial (+38 more)

### Community 133 - "HudTile"
Cohesion: 0.67
Nodes (3): HudTile, key, pixels

### Community 135 - "algorithm"
Cohesion: 0.22
Nodes (7): palette(), edge(), finite(), MapVertex, position, uv, slope_shade()

### Community 136 - "ram_counter.cpp"
Cohesion: 0.28
Nodes (3): bettermap_live_bytes(), operator delete(), operator new()

### Community 140 - "CombatScriptInfo"
Cohesion: 0.07
Nodes (28): CombatScriptInfo, fire_lizard_id, generic_rune_name, harmful_spell, has_immunity_marker, hidden_returning_spell, item_count_field, item_description_field (+20 more)

### Community 143 - "main"
Cohesion: 0.14
Nodes (10): await_atlas(), check(), restore(), system_path(), TestInstallation, root, source, staged (+2 more)

### Community 144 - "NpcDestination"
Cohesion: 0.50
Nodes (4): NpcDestination, id, routed_approximate, routed_position

### Community 147 - "InteriorTileCapture"
Cohesion: 0.22
Nodes (7): interior_stamp(), InteriorTileEntry, pixels, stamp, InteriorTileStamp, cells, hash

### Community 149 - "world_map_items.cpp"
Cohesion: 0.06
Nodes (42): instructions(), item_name(), literal_string(), symbol_at(), classify(), dig_site(), dig_site_is_buried(), distance_to() (+34 more)

### Community 158 - "TileHeader"
Cohesion: 0.25
Nodes (7): TileHeader, checksum, format_id, geometry, world, x, z

### Community 159 - "NpcPortraitTexture"
Cohesion: 0.16
Nodes (14): CreatureAppearance, details, instance, map_npc_portrait_key(), map_npc_portrait_texture(), NpcPortraitTexture, texture, uv (+6 more)

### Community 163 - "LegacyKey"
Cohesion: 0.67
Nodes (3): LegacyKey, code, name

### Community 169 - "WorldMapLod"
Cohesion: 0.36
Nodes (4): WorldMapLod, from, start, target

### Community 173 - "BetterMap on Steam Workshop"
Cohesion: 0.40
Nodes (4): BetterMap on Steam Workshop, First upload only, Prepare a release, Updates

### Community 175 - "WorldMapCamera"
Cohesion: 0.19
Nodes (6): WorldMapCamera, bounds, center, opening_focus, viewport, zoom

### Community 182 - ".Blit"
Cohesion: 0.19
Nodes (34): append_npc_combat(), append_npc_protection(), bottom_map_button_row(), controls_layout(), draw_checkbox(), draw_controls(), draw_interior_button(), draw_item_search() (+26 more)

### Community 186 - "world_map_npcs.cpp"
Cohesion: 0.25
Nodes (14): filter_option(), has_four_spell_levels(), map_npc_marker_fraction(), matches_script(), read_archolos_magic(), read_archolos_rune(), read_attitude_scripts(), read_combat_script_info() (+6 more)

### Community 191 - "FogView"
Cohesion: 0.33
Nodes (5): FogView, fade_time, first, last, revision

### Community 197 - ".draw_mesh"
Cohesion: 0.21
Nodes (3): copy_vector(), sun_blocker(), sun_blocker_name()

### Community 199 - "InteriorTile"
Cohesion: 0.10
Nodes (19): center_of(), InteriorOverview, level, pages, revisions, InteriorOverviewPage, dirty, has_floor (+11 more)

### Community 200 - "WorldMapInterior"
Cohesion: 0.13
Nodes (8): EnclosedFloorSurvey::project_batch(), EnclosedFloorSurvey::rasterize_batch(), WorldMapInterior::WorldMapInterior(), WorldMapInterior, columns_, direction_, next_, pending_

### Community 203 - "CreaturePortrait"
Cohesion: 0.33
Nodes (4): CreaturePortrait, ambiguous, model_asset, pixels

### Community 217 - "bsp_capture.cpp"
Cohesion: 0.09
Nodes (6): capture_union_bmp_once(), Clock, end_union_hud_load(), write_preview(), is_world_save(), npc_search_key()

### Community 233 - "vector"
Cohesion: 0.18
Nodes (13): Condition, field, negated, values, Preview, conditions, spell, ScriptedRunes (+5 more)

### Community 236 - "istream"
Cohesion: 0.09
Nodes (24): ExplorationFade, bands, start, tiles, cell_at(), exploration_bit(), exploration_radius_meters(), ExplorationBand (+16 more)

### Community 243 - "CompassLabels"
Cohesion: 0.50
Nodes (4): CompassLabels, all, none, north_only

### Community 252 - "Triangle"
Cohesion: 0.29
Nodes (7): Triangle, a, b, c, cursor, first, last

### Community 253 - "world_map_portrait.cpp"
Cohesion: 0.19
Nodes (7): DetachedModel, has_compiled_visual(), load_detached_npc_model(), release_map_npc_portrait_texture(), ReleasePrototype, ReleaseVisual, reset_map_npc_portraits()

### Community 254 - "NpcTooltipLine"
Cohesion: 0.40
Nodes (4): NpcTooltipLine, heading, indent, text

## Knowledge Gaps
- **913 isolated node(s):** `pixels`, `texture`, `last_seen`, `retry_upload`, `fade_start` (+908 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1238 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **104 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `Vec3` to `GroundItem`, `EnclosedFloorSurvey`, `union_hud_probe.cpp`, `world_map_route.cpp`, `algorithm`, `InteriorPlan`, `plugin.cpp`, `hud_layout.cpp`, `NpcDestination`, `world_map_items.cpp`, `world_map_autorun.cpp`, `MapNpc`, `.add_mesh`, `Capture`, `WorldMapInteriorTileRequest`, `main`, `refresh_map_npcs`, `world_map.cpp`, `interior_map.cpp`, `OceanCrop`, `TerrainRequest`, `.draw_mesh`, `WorldMapInterior`, `update_union_hud_probe`, `interior_plan.hpp`, `WorldInteriorSurvey`, `time_point`, `Triangle`?**
  _High betweenness centrality (0.130) - this node is a cross-community bridge._
- **Are the 115 inferred relationships involving `main()` (e.g. with `sun_blocker_name()` and `cropped_level()`) actually correct?**
  _`main()` has 115 INFERRED edges - model-reasoned connections that need verification._
- **What connects `pixels`, `texture`, `last_seen` to the rest of the system?**
  _913 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `TileModels` be split into smaller, more focused modules?**
  _Cohesion score 0.11764705882352941 - nodes in this community are weakly interconnected._
- **Why does `span` connect `texture.cpp` to `World`, `route_stroke.hpp`, `algorithm`, `world_map_items.cpp`, `InteriorTileCapture`, `MapNpc`, `Vec3`, `.add_mesh`, `ULONGLONG`, `main`, `WorldMapNavigation`, `npc_services.hpp`, `OceanCrop`, `engine/exploration.cpp`, `tile_disk_cache.cpp`, `.draw_mesh`, `read_pointer`, `engine/world_map.hpp`, `interior_plan.hpp`, `Texture`, `Pin`, `bsp_capture.cpp`, `bsp_capture.cpp`, `uint64_t`, `WorldMapTileId`, `TileValidation`, `WorldMapPyramid`, `Texel`?**
  _High betweenness centrality (0.046) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `log_line()` (e.g. with `begin_union_hud_load()` and `capture_minimap_frame()`) actually correct?**
  _`log_line()` has 59 INFERRED edges - model-reasoned connections that need verification._
- **Should `GroundItem` be split into smaller, more focused modules?**
  _Cohesion score 0.06386554621848739 - nodes in this community are weakly interconnected._