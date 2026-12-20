# Graph Report - Gothic Minimap - union plugin  (2026-12-20)

## Corpus Check
- 96 files · ~152,453 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 10 file(s) not represented in the graph (top: .bat 4, (none) 1, .vm 1)

## Summary
- 2610 nodes · 5911 edges · 247 communities (127 shown, 120 thin omitted)
- Extraction: 90% EXTRACTED · 10% INFERRED · 0% AMBIGUOUS · INFERRED: 591 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `c4763683`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- TileModels
- GroundItem
- MinimapRouteLayer
- EnclosedFloorSurvey
- WorldMapPyramid
- world_map_route.cpp
- common.ps1
- update_union_hud_probe
- InteriorPlan
- log_line
- hud.cpp
- world_map.cpp
- Gothic Minimap
- hud_layout.cpp
- World-aligned tiled HUD runtime evidence
- update_world_map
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
- WorldInteriorSurvey
- world_map_autorun.cpp
- MapNpc
- world_map_disk.cpp
- Vec3
- Archive
- zoom_keys.cpp
- Preview
- Pixels
- AtlasDisk
- preview.cpp
- world_map_interior.cpp
- InteriorTileCapture
- interior_map.cpp
- InteriorMapSnapshot
- world_map_npcs.cpp
- engine/world_map.hpp
- uint64_t
- map_installation_fingerprint
- unordered_map
- ItemKind
- npc_services.hpp
- MapNpcId
- OceanCrop
- MapRect
- engine/exploration.cpp
- Layout
- TerrainRequest
- Region
- bsp_capture.cpp
- update_world_map
- texture_for
- Capture
- HudTiming
- .HandleEvent
- TileKey
- upload_world_map_argb
- ItemSearch
- TileKey
- HudRotation
- interior_plan.hpp
- size_t
- HudRowFilter
- FloorTile
- hud_layout.hpp
- world_map
- language.cpp
- InventoryBehavior
- TileValidation
- DetailHeader
- Command
- Row
- array
- Stage
- FloorTile
- settings_menu_scroll.cpp
- Read
- plugin.cpp
- union_hud_probe.cpp
- map/exploration.cpp
- TileDiskCache
- world_map_npcs.hpp
- Pin
- texture.hpp
- ram_overlay.hpp
- Binding
- TestInstallation
- time_point
- Texture
- DiskTileBatch
- release_panel
- filesystem
- TileLayers
- WorldMapTileId
- ColorSample
- World
- map_preview_tests.cpp
- route_stroke.hpp
- map_script.hpp
- Point
- skin_positions
- generate-pin-art.py
- HudDimensions
- ram_counter.cpp
- CombatScriptInfo
- main
- NpcPortraitTexture
- ItemFields
- world_map_items.cpp
- TileHeader
- AtlasCapture
- windows
- FogView
- .project_sample
- WorldMapLod
- ItemSource
- BetterMap on Steam Workshop
- WorldMapCamera
- tile_disk_cache.hpp
- NpcLocation
- CreaturePortrait
- .Blit
- Triangle
- TextSource
- WorldMapRoute
- NpcSearch
- Language
- WorldMapInterior
- Instruction
- tile_disk_cache.cpp
- Sample
- world_map_portrait.cpp
- CachedHudTile
- NpcDestination
- optional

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
- `main()` --calls--> `exploration_bit()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/exploration.hpp
- `main()` --calls--> `exploration_radius_meters()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/exploration.hpp
- `main()` --calls--> `explored_bands()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/exploration.cpp
- `main()` --calls--> `is_explored()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/exploration.cpp

## Import Cycles
- None detected.

## Communities (247 total, 120 thin omitted)

### Community 0 - "TileModels"
Cohesion: 0.09
Nodes (18): draw_model_surface(), TileModels, excluded, face, front_facing_canopy, leaf_index, node_index, node_visual_id (+10 more)

### Community 1 - "GroundItem"
Cohesion: 0.10
Nodes (14): GroundItem, amount, empty_site, instance, key, kind, locked, meters (+6 more)

### Community 2 - "MinimapRouteLayer"
Cohesion: 0.18
Nodes (11): MinimapRouteLayer, coverage, fog_revision, half, offset, pixels, projection, retry (+3 more)

### Community 3 - "EnclosedFloorSurvey"
Cohesion: 0.08
Nodes (15): EnclosedFloorSurvey::take_plan(), EnclosedFloorSurvey, columns_, floor_count_, next_, next_column_, origin_, pending_ (+7 more)

### Community 4 - "WorldMapPyramid"
Cohesion: 0.12
Nodes (13): LiveMap, camera, enclosed, id, interior, pyramid, title, world_map_pyramid() (+5 more)

### Community 5 - "world_map_route.cpp"
Cohesion: 0.19
Nodes (19): can_walk_connector(), closest_waypoints(), copy_position(), find_route(), find_world_map_floor_route(), find_world_map_item_route(), find_world_map_npc_route(), find_world_map_route() (+11 more)

### Community 6 - "common.ps1"
Cohesion: 0.14
Nodes (11): Get-GameCandidates(), Get-RegistryValue(), Get-SteamLibraries(), Invoke-Tool(), Publish-StagedFile(), Resolve-GameRoot(), Test-UnionGame(), Assert-NoOtherMapPlugin() (+3 more)

### Community 7 - "update_union_hud_probe"
Cohesion: 0.11
Nodes (26): update_union_hud_probe(), renderer_surface_lost(), DecorationTilePixels, has_union_hud_tile(), InteriorTilePixels, InteriorTileSet, needs_union_hud_floor_detail(), read_union_hud_options() (+18 more)

### Community 8 - "InteriorPlan"
Cohesion: 0.08
Nodes (16): InteriorPlan, center_, default_reach, floors_, grid_center_, half_, InteriorPlan::InteriorPlan(), max_step (+8 more)

### Community 9 - "log_line"
Cohesion: 0.09
Nodes (26): log_line(), begin_union_hud_load(), end_union_hud_load(), begin_exploration_save_load(), configure_hooks(), install_exploration_hooks(), remove_exploration_hooks(), reset_exploration() (+18 more)

### Community 10 - "hud.cpp"
Cohesion: 0.17
Nodes (16): can_draw(), clear_minimap_page(), copy_vector(), draw_map(), draw_minimap_hud(), draw_square(), oCGame, release() (+8 more)

### Community 11 - "world_map.cpp"
Cohesion: 0.07
Nodes (43): append_npc_combat(), AtlasKey, baseline_level(), center_of(), choose_search_result(), ControlHelpLine, action, input (+35 more)

### Community 12 - "Gothic Minimap"
Cohesion: 0.13
Nodes (11): Compatibility diagnostics, Geometry proof, Standalone geometry proof, Floor-aware local maps, Technical implementation plan, BSP leaf and polygon collections, Engine research, Win32 build and CTest evidence (+3 more)

### Community 13 - "hud_layout.cpp"
Cohesion: 0.13
Nodes (26): arrow_screen_size(), argb(), arrow_at(), arrow_pixel(), arrow_texture_pixel(), bezel_at(), bezel_pixel(), destination_pin_at() (+18 more)

### Community 14 - "World-aligned tiled HUD runtime evidence"
Cohesion: 0.40
Nodes (5): ARGB4444 ordered dithering fallback, HUD area filter and antialiasing, World-aligned tiled HUD runtime evidence, Union HUD runtime verification, Union tiled HUD probe

### Community 15 - "update_world_map"
Cohesion: 0.15
Nodes (26): world_map_interior_plan(), reset_world_map_autorun(), set_world_map_autorun_input_enabled(), can_open_map(), clear_interior_tiles(), clear_world_map_tiles(), close_world_map(), focused() (+18 more)

### Community 16 - "Pinned Gothic API"
Cohesion: 0.50
Nodes (3): Pinned Gothic API, GothicMinimap build target, map_preview static library

### Community 17 - "Union paired flat and textured BMP probe"
Cohesion: 0.67
Nodes (3): Union paired BMP runtime verification, Union flat BMP probe, Union paired flat and textured BMP probe

### Community 39 - "WorldInteriorSurvey"
Cohesion: 0.10
Nodes (17): world_map_interior_epoch(), WorldInteriorSurvey, enclosed, enclosed_geometry_done, epoch, feet, floor_change, focused_floor (+9 more)

### Community 40 - "world_map_autorun.cpp"
Cohesion: 0.06
Nodes (36): AutorunInput, can_run(), configure_hooks(), continue_running(), feet_position(), gameplay_available(), hold_world_map_enter(), InputState (+28 more)

### Community 41 - "MapNpc"
Cohesion: 0.07
Nodes (26): MapNpc, approximate, attacks, attitude, base_damage, can_talk, dexterity, guild (+18 more)

### Community 42 - "world_map_disk.cpp"
Cohesion: 0.20
Nodes (14): cache_portrait(), discard_atlas_disk_work(), discard_visited_atlas(), Header, assets, revision, slots, version (+6 more)

### Community 43 - "Vec3"
Cohesion: 0.25
Nodes (17): span, Vec3, x, y, z, advance_world_map_route(), world_map_remaining_distance(), world_map_route_distance() (+9 more)

### Community 44 - "Archive"
Cohesion: 0.14
Nodes (12): HudTilePixels, map_tile_checksum(), Archive, assets_, current_details_, header_, input_, output_ (+4 more)

### Community 45 - "zoom_keys.cpp"
Cohesion: 0.14
Nodes (22): read_exploration_radius(), reset_settings_menu_scroll(), adjust_exploration_radius(), adjust_language(), check_activation_key_released(), configure_hook(), consume_menu_key(), install_zoom_key_menu_hook() (+14 more)

### Community 46 - "Preview"
Cohesion: 0.09
Nodes (15): Preview::bmp(), Preview::overlay_pixels(), Preview, detail_size, floor_, height_, interior_above_floor, interior_below_floor (+7 more)

### Community 47 - "Pixels"
Cohesion: 0.11
Nodes (18): CachedPortrait, appearance, has_model, pixels, CreatureAppearance, details, instance, exact_portrait() (+10 more)

### Community 48 - "AtlasDisk"
Cohesion: 0.09
Nodes (18): AtlasDisk, changed_, generation_, mutex_, pending_, result_, stopped_, thread_ (+10 more)

### Community 49 - "preview.cpp"
Cohesion: 0.20
Nodes (7): palette(), edge(), finite(), MapVertex, position, uv, slope_shade()

### Community 51 - "InteriorTileCapture"
Cohesion: 0.12
Nodes (14): interior_stamp(), InteriorTileCapture, bsp_done, capture, keys, models, snapshot, stamp (+6 more)

### Community 52 - "interior_map.cpp"
Cohesion: 0.14
Nodes (19): advance_enclosed_geometry(), begin_plan(), Clock, collect_interior_waypoints(), confirm_floor_change(), confirm_mode(), different_floor(), focus_world_interior() (+11 more)

### Community 53 - "InteriorMapSnapshot"
Cohesion: 0.13
Nodes (12): InteriorMapSnapshot, active, complete, layer, plan, InteriorPlan, oCNpc, oCWorld (+4 more)

### Community 54 - "world_map_npcs.cpp"
Cohesion: 0.19
Nodes (19): Attitude, attitude_to_hero(), copy_position(), engine_activation_position(), filter_option(), map_attitude(), map_npc_services(), read_attitude_scripts() (+11 more)

### Community 55 - "engine/world_map.hpp"
Cohesion: 0.12
Nodes (13): oCWorld, WorldMapNavigation, custom_pin, destination, npc, remaining, route_head, route_revision (+5 more)

### Community 56 - "uint64_t"
Cohesion: 0.18
Nodes (11): AtlasTile, fade_start, last_seen, pixels, retry_upload, texture, pin_world_identity(), prepare_world_map() (+3 more)

### Community 57 - "map_installation_fingerprint"
Cohesion: 0.21
Nodes (7): Candidate, cached, geometry, region, slot_path(), TileFingerprint, value

### Community 58 - "unordered_map"
Cohesion: 0.12
Nodes (13): GeneratedLabel, output, title, Label, needs_skill, text, Lessons, choices (+5 more)

### Community 59 - "ItemKind"
Cohesion: 0.11
Nodes (16): oCWorld, zCRenderer, zCTexture, ItemKind, ammo, armor, chest, document (+8 more)

### Community 60 - "npc_services.hpp"
Cohesion: 0.21
Nodes (23): available(), calls_teaching(), checks_unlearned(), Code, evaluate(), evaluate_guard(), Function, code (+15 more)

### Community 61 - "MapNpcId"
Cohesion: 0.25
Nodes (13): MapNpcId, instance, token, find_portrait_npc(), inspect_appearance(), log_portrait_status(), model_asset(), npc_model() (+5 more)

### Community 62 - "OceanCrop"
Cohesion: 0.06
Nodes (27): cropped_level(), Edges, east, north, south, west, OceanCrop, budget (+19 more)

### Community 63 - "MapRect"
Cohesion: 0.04
Nodes (49): ControlsLayout, button, column_gap, input_width, line_height, padding, panel, section_gap (+41 more)

### Community 64 - "engine/exploration.cpp"
Cohesion: 0.09
Nodes (27): browse_exploration(), CopyToCurrent, current_tiles(), exploration_bands(), exploration_fades(), exploration_fog_tile(), exploration_revision(), exploration_tiles() (+19 more)

### Community 65 - "Layout"
Cohesion: 0.09
Nodes (15): draw_scrollbar(), Layout, back, back_y, bar_left, bar_width, bottom, count (+7 more)

### Community 66 - "TerrainRequest"
Cohesion: 0.08
Nodes (21): elapsed_ms(), TerrainFrame, capacity, compose_ms, composed, dimming, pixels, projection (+13 more)

### Community 67 - "Region"
Cohesion: 0.12
Nodes (15): DecorationCapture, capture, complete, key, models, models_done, pixels, PendingPage (+7 more)

### Community 68 - "bsp_capture.cpp"
Cohesion: 0.12
Nodes (22): begin_minimap_load(), capture_minimap_frame(), capture_union_bmp_once(), Clock, copy_vector(), fingerprint_polygon(), InteriorTileCache, invalidate() (+14 more)

### Community 69 - "update_world_map"
Cohesion: 0.12
Nodes (25): exploration_visible(), add_pin_at(), can_route_to_pin(), click_items(), click_map(), cursor_position(), destination_pin_contains(), marker_at() (+17 more)

### Community 70 - "texture_for"
Cohesion: 0.23
Nodes (7): invisible_ocean_helper(), classic_face(), portrait_texture(), compiled_texture_name(), compiled_world_texture_name(), read_compiled_world_texture(), read_world_texture()

### Community 71 - "Capture"
Cohesion: 0.08
Nodes (25): Capture, decoded, detailed, faces, flat, forward, frames, leaf_index (+17 more)

### Community 72 - "HudTiming"
Cohesion: 0.17
Nodes (10): HudTiming, capture, compose, latency, since, texture, Timing, count (+2 more)

### Community 73 - ".HandleEvent"
Cohesion: 0.33
Nodes (5): AtlasView, move_item_selection(), toggle_npc_search(), type_map_key(), type_npc_search_key()

### Community 74 - "TileKey"
Cohesion: 0.18
Nodes (11): needs_union_hud_decorations(), needs_union_hud_detail(), HudTileBounds, first, last, TileKey, x, z (+3 more)

### Community 75 - "upload_world_map_argb"
Cohesion: 0.24
Nodes (13): attach_panel(), pack_argb4444(), prepare_navigation_textures(), upload_arrow(), upload_bezel(), upload_dimming(), upload_surface(), upload_world_map_argb() (+5 more)

### Community 76 - "ItemSearch"
Cohesion: 0.10
Nodes (20): ItemGroup, center, count, index, ItemSearch, categories, counts, dirty (+12 more)

### Community 78 - "TileKey"
Cohesion: 0.17
Nodes (23): hud_distance_to_tile(), hud_fade_weight(), hud_filter_radius(), hud_mix_overlay(), hud_mix_rgb(), hud_tile_at(), hud_tile_bounds(), hud_tile_region() (+15 more)

### Community 81 - "HudRotation"
Cohesion: 0.17
Nodes (15): draw_compass_labels(), draw_hud_quad(), draw_minimap_pins(), draw_navigation_pin(), draw_player_arrow(), draw_square_fallback(), hud_depth(), hud_vertex() (+7 more)

### Community 82 - "interior_plan.hpp"
Cohesion: 0.19
Nodes (3): InteriorPlan, normalize_cached_background(), interior_overlay_argb()

### Community 83 - "size_t"
Cohesion: 0.08
Nodes (29): click_pins(), confirm_pin_dialog(), destination_custom_pin(), DestinationClick, pin, pixel, tick, draw_custom_pins() (+21 more)

### Community 84 - "HudRowFilter"
Cohesion: 0.20
Nodes (9): hud_filter_axis(), hud_filter_pixel(), HudRowFilter, rows, source_rows, TileTap, local, tile (+1 more)

### Community 85 - "FloorTile"
Cohesion: 0.20
Nodes (10): TerrainTile, arrived, decorations, decorations_arrived, decorations_ready, detail_arrived, detail_ready, detailed_decorations (+2 more)

### Community 86 - "hud_layout.hpp"
Cohesion: 0.17
Nodes (10): hud_layout(), hud_pin_placement(), hud_rgb555(), HudLayout, center, half, HudPinPlacement, edge_weight (+2 more)

### Community 88 - "world_map"
Cohesion: 0.20
Nodes (8): AtlasDiskOperation, discard, open, publish, read, read_detail, write, write_detail

### Community 89 - "language.cpp"
Cohesion: 0.20
Nodes (9): catalog(), cycle(), display_name(), encode(), field(), identify(), initialize(), refresh() (+1 more)

### Community 91 - "InventoryBehavior"
Cohesion: 0.50
Nodes (4): InventoryBehavior, hide, keep_position, move_left

### Community 93 - "TileValidation"
Cohesion: 0.09
Nodes (20): PolygonBounds, max_x, max_z, min_x, min_z, PolygonStamp, applied, bounds (+12 more)

### Community 94 - "DetailHeader"
Cohesion: 0.22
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

### Community 99 - "Stage"
Cohesion: 0.25
Nodes (8): Stage, AttachOnly, Capture, EndFrame, EndFrameWithoutRender, Hud, Loads, Render

### Community 100 - "FloorTile"
Cohesion: 0.12
Nodes (16): floor_at_time(), FloorTile, current, detail, detail_arrived, detail_ready, previous, previous_detail (+8 more)

### Community 102 - "settings_menu_scroll.cpp"
Cohesion: 0.28
Nodes (12): cursor_position(), drag_to(), font_height(), keep_selection_visible(), measure(), move_y(), render_settings_menu(), sample_scrollbar_colors() (+4 more)

### Community 103 - "Read"
Cohesion: 0.29
Nodes (6): Read, keys, serial, side, world, request_disk_tiles()

### Community 104 - "plugin.cpp"
Cohesion: 0.10
Nodes (19): system_path(), end_minimap_load(), minimap_is_loading(), oCGame, set_flat_minimap(), captures_map(), configure_hooks(), DllMain() (+11 more)

### Community 105 - "union_hud_probe.cpp"
Cohesion: 0.09
Nodes (35): exploration_enabled(), Clock, CompassLabels, all, none, north_only, compose_terrain(), compose_terrain_frame() (+27 more)

### Community 106 - "map/exploration.cpp"
Cohesion: 0.11
Nodes (20): cell_at(), exploration_bit(), exploration_radius_meters(), ExplorationBand, bottom, spans, top, ExplorationProgress (+12 more)

### Community 107 - "TileDiskCache"
Cohesion: 0.14
Nodes (10): discard_tile_disk_reads(), TileDiskCache, changed_, mutex_, pending_, ready_, serial_, stopped_ (+2 more)

### Community 108 - "world_map_npcs.hpp"
Cohesion: 0.09
Nodes (23): MapNpcAttack, base_spell_damage, damage, name, spell_levels, MapNpcAttitude, angry, friendly (+15 more)

### Community 109 - "Pin"
Cohesion: 0.11
Nodes (19): follow(), NpcLink, session, symbol, unique, Pin, description, floor (+11 more)

### Community 112 - "ram_overlay.hpp"
Cohesion: 0.31
Nodes (5): RamTiles, bytes, seen, update_ram_overlay(), count_atlas_pixels()

### Community 113 - "Binding"
Cohesion: 0.33
Nodes (6): Binding, default_index, label_item, legacy_option, scan_code_option, value_item

### Community 115 - "TestInstallation"
Cohesion: 0.25
Nodes (5): TestInstallation, root, source, staged, steamapps

### Community 116 - "time_point"
Cohesion: 0.24
Nodes (5): overlaps(), overlaps_leaf(), prepare_world_interior(), step_tile(), update_interior_tiles()

### Community 117 - "Texture"
Cohesion: 0.06
Nodes (40): Entry, position, texture, texture_for(), WorldTextureCache, budget, bytes, order (+32 more)

### Community 118 - "DiskTileBatch"
Cohesion: 0.32
Nodes (4): DiskTileBatch, read_ms, tiles, take_disk_tiles()

### Community 119 - "release_panel"
Cohesion: 0.32
Nodes (8): clear_zoom_notice(), hud_x(), release_panel(), remove_union_hud_probe(), save_zoom_option(), show_zoom_notice(), shutdown_union_hud(), update_union_hud_zoom_input()

### Community 122 - "TileLayers"
Cohesion: 0.06
Nodes (26): TerrainPixels, TileLayers, decoration_weight, decorations, detail_weight, detailed_decorations, detailed_floor, detailed_previous_floor (+18 more)

### Community 123 - "WorldMapTileId"
Cohesion: 0.13
Nodes (12): AtlasSchedule, leaves_, ready_, remaining_, AtlasWork, cost_, finished_, total_ (+4 more)

### Community 125 - "ColorSample"
Cohesion: 0.17
Nodes (9): ColorSample, b, g, r, weight, ScrollbarColors, edge, thumb (+1 more)

### Community 126 - "World"
Cohesion: 0.15
Nodes (13): read(), Registry, snapshot(), World, bounds, center, extra_levels, level (+5 more)

### Community 127 - "map_preview_tests.cpp"
Cohesion: 0.20
Nodes (3): npc_marker_position(), npc_route_target_moved(), npc_search_key()

### Community 130 - "route_stroke.hpp"
Cohesion: 0.16
Nodes (10): clip_route_pixel_to_circle(), round_route(), route_coverage_argb(), route_line_position(), RouteCoverage, core, outline, RouteLinePosition (+2 more)

### Community 131 - "map_script.hpp"
Cohesion: 0.27
Nodes (8): instructions(), item_name(), literal_string(), symbol_at(), inspect(), Instruction, op, value

### Community 132 - "Point"
Cohesion: 0.13
Nodes (26): diamond(), draw_arrow(), draw_destination_pin(), draw_pin_icon(), draw_pin_sprite(), draw_triangle(), item_at(), ItemMarker (+18 more)

### Community 133 - "skin_positions"
Cohesion: 0.10
Nodes (14): Face, color, points, texture, Portrait, bottom, faces, left (+6 more)

### Community 135 - "HudDimensions"
Cohesion: 0.15
Nodes (7): HudDimensions, height, texture_size, width, MinimapView, RamView, world_map_is_open()

### Community 136 - "ram_counter.cpp"
Cohesion: 0.28
Nodes (3): bettermap_live_bytes(), operator delete(), operator new()

### Community 140 - "CombatScriptInfo"
Cohesion: 0.22
Nodes (7): CombatScriptInfo, has_immunity_marker, item_count_field, piercing_protection, rune_damage_labels, separate_melee_protection, stock_wind_fist

### Community 143 - "main"
Cohesion: 0.16
Nodes (14): stop_tile_disk_cache(), publish_atlas_archive(), read_atlas_detail(), read_atlas_tiles(), read_visited_details(), read_visited_tiles(), stop_atlas_disk(), write_atlas_detail() (+6 more)

### Community 144 - "NpcPortraitTexture"
Cohesion: 0.39
Nodes (6): map_npc_portrait_texture(), NpcPortraitTexture, texture, uv, saved_portrait_texture(), uploaded_portrait()

### Community 147 - "ItemFields"
Cohesion: 0.29
Nodes (6): ItemFields, base, category, description, flags, name

### Community 149 - "world_map_items.cpp"
Cohesion: 0.17
Nodes (16): classify(), dig_site(), dig_site_is_buried(), distance_to(), literal(), map_item_exists(), near_waypoint(), on_ground() (+8 more)

### Community 158 - "TileHeader"
Cohesion: 0.25
Nodes (7): TileHeader, checksum, format_id, geometry, world, x, z

### Community 159 - "AtlasCapture"
Cohesion: 0.40
Nodes (4): AtlasCapture, capture, models, terrain_done

### Community 166 - "FogView"
Cohesion: 0.33
Nodes (5): FogView, fade_time, first, last, revision

### Community 169 - "WorldMapLod"
Cohesion: 0.36
Nodes (4): WorldMapLod, from, start, target

### Community 172 - "ItemSource"
Cohesion: 0.22
Nodes (8): ItemTarget, instance, source, token, ItemSource, chest, ground, treasure

### Community 173 - "BetterMap on Steam Workshop"
Cohesion: 0.40
Nodes (4): BetterMap on Steam Workshop, First upload only, Prepare a release, Updates

### Community 175 - "WorldMapCamera"
Cohesion: 0.19
Nodes (6): WorldMapCamera, bounds, center, opening_focus, viewport, zoom

### Community 178 - "tile_disk_cache.hpp"
Cohesion: 0.22
Nodes (3): HudTile, key, pixels

### Community 179 - "NpcLocation"
Cohesion: 0.50
Nodes (3): NpcLocation, routine, spawn

### Community 180 - "CreaturePortrait"
Cohesion: 0.33
Nodes (4): CreaturePortrait, ambiguous, model_asset, pixels

### Community 182 - ".Blit"
Cohesion: 0.20
Nodes (32): append_npc_protection(), bottom_map_button_row(), controls_layout(), draw_checkbox(), draw_controls(), draw_exploration_fog(), draw_interior_button(), draw_item_search() (+24 more)

### Community 183 - "Triangle"
Cohesion: 0.29
Nodes (7): Triangle, a, b, c, cursor, first, last

### Community 184 - "TextSource"
Cohesion: 0.40
Nodes (5): TextSource, dialogue, item, literal, talent

### Community 186 - "WorldMapRoute"
Cohesion: 0.22
Nodes (7): oCNpc, oCWorld, WorldMapRoute, first_nonwalking_point, npc_target, points, reaches_pin

### Community 188 - "NpcSearch"
Cohesion: 0.14
Nodes (14): NpcSearch, confirm, dirty, first, hits, length, open, selected (+6 more)

### Community 190 - "Language"
Cohesion: 0.33
Nodes (5): Language, code, iso, name, page

### Community 191 - "WorldMapInterior"
Cohesion: 0.11
Nodes (8): Column, first, floors, WorldMapInterior, columns_, direction_, next_, pending_

### Community 192 - "Instruction"
Cohesion: 0.50
Nodes (4): Instruction, arg, index, op

### Community 194 - "tile_disk_cache.cpp"
Cohesion: 0.36
Nodes (7): Clock, map_installation_fingerprint(), staged_volume(), volume_header(), volume_name(), VolumeHeader, WorkshopSources

### Community 196 - "Sample"
Cohesion: 0.40
Nodes (5): Sample, key, position, queued, y

### Community 217 - "world_map_portrait.cpp"
Cohesion: 0.17
Nodes (10): DetachedModel, has_compiled_visual(), load_detached_npc_model(), release_map_npc_portrait_texture(), ReleasePrototype, ReleaseVisual, reset_map_npc_portraits(), upload_map_npc_portrait() (+2 more)

### Community 233 - "CachedHudTile"
Cohesion: 0.31
Nodes (8): CachedHudTile, geometry, tile, read_tile(), save_disk_tile(), Write, write_tile(), world

### Community 238 - "NpcDestination"
Cohesion: 0.50
Nodes (4): NpcDestination, id, routed_approximate, routed_position

### Community 257 - "optional"
Cohesion: 0.14
Nodes (18): draw_interior_atlas(), draw_surface_atlas(), draw_terrain_tile(), interior_overlay_available(), interior_overview_ready(), interior_tile_revision(), next_interior_overview_patch(), PinDialog (+10 more)

## Knowledge Gaps
- **840 isolated node(s):** `has_immunity_marker`, `stock_wind_fist`, `separate_melee_protection`, `piercing_protection`, `item_count_field` (+835 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1172 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **120 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `Vec3` to `optional`, `GroundItem`, `EnclosedFloorSurvey`, `skin_positions`, `world_map_route.cpp`, `update_union_hud_probe`, `InteriorPlan`, `hud.cpp`, `world_map.cpp`, `hud_layout.cpp`, `update_world_map`, `world_map_items.cpp`, `WorldInteriorSurvey`, `world_map_autorun.cpp`, `MapNpc`, `preview.cpp`, `world_map_interior.cpp`, `NpcLocation`, `interior_map.cpp`, `world_map_npcs.cpp`, `Triangle`, `WorldMapRoute`, `OceanCrop`, `WorldMapInterior`, `engine/exploration.cpp`, `TerrainRequest`, `Region`, `bsp_capture.cpp`, `Sample`, `Capture`, `TileKey`, `interior_plan.hpp`, `union_hud_probe.cpp`, `NpcDestination`, `time_point`, `map_preview_tests.cpp`?**
  _High betweenness centrality (0.114) - this node is a cross-community bridge._
- **Are the 93 inferred relationships involving `main()` (e.g. with `sun_blocker_name()` and `cropped_level()`) actually correct?**
  _`main()` has 93 INFERRED edges - model-reasoned connections that need verification._
- **What connects `has_immunity_marker`, `stock_wind_fist`, `separate_melee_protection` to the rest of the system?**
  _840 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `TileModels` be split into smaller, more focused modules?**
  _Cohesion score 0.08831908831908832 - nodes in this community are weakly interconnected._
- **Why does `span` connect `Vec3` to `TileModels`, `route_stroke.hpp`, `map_script.hpp`, `WorldMapPyramid`, `skin_positions`, `world_map.cpp`, `world_map_disk.cpp`, `preview.cpp`, `tile_disk_cache.hpp`, `engine/world_map.hpp`, `npc_services.hpp`, `OceanCrop`, `engine/exploration.cpp`, `tile_disk_cache.cpp`, `bsp_capture.cpp`, `update_world_map`, `Capture`, `TileKey`, `upload_world_map_argb`, `TileKey`, `interior_plan.hpp`, `TileValidation`, `world_map_npcs.hpp`, `Pin`, `texture.hpp`, `Texture`, `World`?**
  _High betweenness centrality (0.060) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `log_line()` (e.g. with `begin_union_hud_load()` and `capture_minimap_frame()`) actually correct?**
  _`log_line()` has 59 INFERRED edges - model-reasoned connections that need verification._
- **Should `GroundItem` be split into smaller, more focused modules?**
  _Cohesion score 0.1038961038961039 - nodes in this community are weakly interconnected._