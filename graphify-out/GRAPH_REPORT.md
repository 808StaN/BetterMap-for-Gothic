# Graph Report - Gothic Minimap - union plugin  (2026-12-20)

## Corpus Check
- 96 files · ~153,020 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 10 file(s) not represented in the graph (top: .bat 4, (none) 1, .vm 1)

## Summary
- 2628 nodes · 5939 edges · 243 communities (127 shown, 116 thin omitted)
- Extraction: 90% EXTRACTED · 10% INFERRED · 0% AMBIGUOUS · INFERRED: 592 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `dcd3c533`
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
- update_union_hud_probe
- InteriorPlan
- log_line
- InteriorOverviewPage
- world_map.cpp
- Gothic Minimap
- hud_layout.cpp
- World-aligned tiled HUD runtime evidence
- texture.cpp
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
- Pixels
- AtlasDisk
- preview.cpp
- ExplorationFogTile
- InteriorTileCapture
- interior_map.cpp
- texture.hpp
- refresh_map_npcs
- engine/world_map.hpp
- ULONGLONG
- map_installation_fingerprint
- Capture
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
- map/exploration.hpp
- HudTiming
- Texture
- TextureFormat
- upload_world_map_argb
- ItemSearch
- TileKey
- WorldMapRoute
- interior_plan.hpp
- size_t
- HudRowFilter
- ItemSource
- HudPinPlacement
- tile_disk_cache.hpp
- language.cpp
- HudDial
- TileValidation
- uint64_t
- Command
- Row
- array
- istream
- MinimapRouteLayer
- settings_menu_scroll.cpp
- Read
- plugin.cpp
- redraw_terrain
- map/exploration.cpp
- TileDiskCache
- world_map_npcs.hpp
- Pin
- ExplorationFade
- ram_overlay.hpp
- ItemFields
- cstring
- time_point
- Texture
- DiskTileBatch
- union_hud_probe.cpp
- ItemPlacement
- TileLayers
- atlas_schedule.hpp
- ColorSample
- map_script.hpp
- item_search.hpp
- route_stroke.hpp
- skin_positions
- Point
- skin_positions
- generate-pin-art.py
- HudDimensions
- ram_counter.cpp
- CombatScriptInfo
- main
- NpcPortraitTexture
- Binding
- world_map_items.cpp
- TileHeader
- AtlasCapture
- windows
- FogView
- npc_navigation.hpp
- WorldMapLod
- Texel
- BetterMap on Steam Workshop
- WorldMapCamera
- MapNpcAttitude
- NpcLocation
- CreaturePortrait
- .Blit
- Triangle
- Sample
- NpcSearch
- Language
- WorldMapInterior
- tile_disk_cache.cpp
- LegacyKey
- world_map_portrait.cpp
- CachedHudTile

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

## Communities (243 total, 116 thin omitted)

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
Cohesion: 0.07
Nodes (18): Column, first, floors, EnclosedFloorSurvey::take_plan(), EnclosedFloorSurvey, columns_, floor_count_, next_ (+10 more)

### Community 4 - "WorldMapPyramid"
Cohesion: 0.08
Nodes (17): LiveMap, camera, enclosed, id, interior, pyramid, title, world_map_pyramid() (+9 more)

### Community 5 - "world_map_route.cpp"
Cohesion: 0.21
Nodes (17): can_walk_connector(), closest_waypoints(), copy_position(), find_route(), find_world_map_floor_route(), find_world_map_item_route(), find_world_map_npc_route(), find_world_map_route() (+9 more)

### Community 6 - "common.ps1"
Cohesion: 0.14
Nodes (11): Get-GameCandidates(), Get-RegistryValue(), Get-SteamLibraries(), Invoke-Tool(), Publish-StagedFile(), Resolve-GameRoot(), Test-UnionGame(), Assert-NoOtherMapPlugin() (+3 more)

### Community 7 - "update_union_hud_probe"
Cohesion: 0.11
Nodes (21): update_union_hud_probe(), DecorationTilePixels, has_union_hud_tile(), set_union_hud_decorations(), set_union_hud_detail(), set_union_hud_tile(), terrain_time_ms(), TerrainTile (+13 more)

### Community 8 - "InteriorPlan"
Cohesion: 0.08
Nodes (16): InteriorPlan, center_, default_reach, floors_, grid_center_, half_, InteriorPlan::InteriorPlan(), max_step (+8 more)

### Community 9 - "log_line"
Cohesion: 0.10
Nodes (25): log_line(), begin_union_hud_load(), end_union_hud_load(), begin_exploration_save_load(), configure_hooks(), install_exploration_hooks(), remove_exploration_hooks(), reset_exploration() (+17 more)

### Community 10 - "InteriorOverviewPage"
Cohesion: 0.20
Nodes (10): InteriorOverview, level, pages, revisions, InteriorOverviewPage, dirty, has_floor, next_upload (+2 more)

### Community 11 - "world_map.cpp"
Cohesion: 0.08
Nodes (43): AtlasKey, AtlasView, baseline_level(), clear_interior_tiles(), clear_world_map_tiles(), confirm_pin_dialog(), ControlHelpLine, action (+35 more)

### Community 12 - "Gothic Minimap"
Cohesion: 0.13
Nodes (11): Compatibility diagnostics, Geometry proof, Standalone geometry proof, Floor-aware local maps, Technical implementation plan, BSP leaf and polygon collections, Engine research, Win32 build and CTest evidence (+3 more)

### Community 13 - "hud_layout.cpp"
Cohesion: 0.18
Nodes (21): argb(), arrow_at(), arrow_pixel(), arrow_texture_pixel(), bezel_at(), bezel_pixel(), destination_pin_at(), destination_pin_texture_pixel() (+13 more)

### Community 14 - "World-aligned tiled HUD runtime evidence"
Cohesion: 0.40
Nodes (5): ARGB4444 ordered dithering fallback, HUD area filter and antialiasing, World-aligned tiled HUD runtime evidence, Union HUD runtime verification, Union tiled HUD probe

### Community 15 - "texture.cpp"
Cohesion: 0.35
Nodes (7): Byte, expand(), little16(), mix(), rgb565(), unpack(), unpack_block()

### Community 16 - "Pinned Gothic API"
Cohesion: 0.50
Nodes (3): Pinned Gothic API, GothicMinimap build target, map_preview static library

### Community 17 - "Union paired flat and textured BMP probe"
Cohesion: 0.67
Nodes (3): Union paired BMP runtime verification, Union flat BMP probe, Union paired flat and textured BMP probe

### Community 39 - "ArcholosMagic"
Cohesion: 0.12
Nodes (16): ArcholosMagic, always, concussion, death_ball, fireball, ice_lance, special_casters, user_field (+8 more)

### Community 40 - "world_map_autorun.cpp"
Cohesion: 0.06
Nodes (37): AutorunInput, can_run(), configure_hooks(), continue_running(), feet_position(), gameplay_available(), hold_world_map_enter(), InputState (+29 more)

### Community 41 - "MapNpc"
Cohesion: 0.07
Nodes (25): MapNpc, approximate, attacks, attitude, base_damage, can_talk, dexterity, guild (+17 more)

### Community 42 - "world_map_disk.cpp"
Cohesion: 0.16
Nodes (14): discard_atlas_disk_work(), discard_visited_atlas(), open_atlas_archive(), open_visited_atlas(), publish_atlas_archive(), read_atlas_detail(), read_atlas_tiles(), read_visited_details() (+6 more)

### Community 43 - "Vec3"
Cohesion: 0.23
Nodes (17): span, Vec3, x, y, z, advance_world_map_route(), world_map_remaining_distance(), world_map_route_distance() (+9 more)

### Community 44 - "Archive"
Cohesion: 0.15
Nodes (11): HudTilePixels, map_tile_checksum(), Archive, assets_, current_details_, header_, input_, output_ (+3 more)

### Community 45 - "zoom_keys.cpp"
Cohesion: 0.16
Nodes (21): read_exploration_radius(), reset_settings_menu_scroll(), zCMenu, adjust_exploration_radius(), adjust_language(), check_activation_key_released(), configure_hook(), consume_menu_key() (+13 more)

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

### Community 50 - "ExplorationFogTile"
Cohesion: 0.15
Nodes (8): FogTexture, fog, ready, texture, ExplorationFogTile::has_feather(), ExplorationFogTile, side, weights

### Community 51 - "InteriorTileCapture"
Cohesion: 0.12
Nodes (14): interior_stamp(), InteriorTileCapture, bsp_done, capture, keys, models, snapshot, stamp (+6 more)

### Community 52 - "interior_map.cpp"
Cohesion: 0.05
Nodes (45): advance_enclosed_geometry(), begin_plan(), Clock, collect_interior_waypoints(), confirm_floor_change(), confirm_mode(), different_floor(), focus_world_interior() (+37 more)

### Community 53 - "texture.hpp"
Cohesion: 0.13
Nodes (8): Run, argb, count, NpcLink, session, symbol, unique, zCTexture

### Community 54 - "refresh_map_npcs"
Cohesion: 0.19
Nodes (19): Attitude, attitude_to_hero(), copy_position(), engine_activation_position(), filter_option(), map_attitude(), map_npc_marker_fraction(), MapNpc::marker_position() (+11 more)

### Community 55 - "engine/world_map.hpp"
Cohesion: 0.12
Nodes (13): oCWorld, WorldMapNavigation, custom_pin, destination, npc, remaining, route_head, route_revision (+5 more)

### Community 56 - "ULONGLONG"
Cohesion: 0.09
Nodes (22): AtlasTile, fade_start, last_seen, pixels, retry_upload, texture, center_of(), draw_exploration_fog() (+14 more)

### Community 57 - "map_installation_fingerprint"
Cohesion: 0.31
Nodes (4): map_installation_fingerprint(), slot_path(), TileFingerprint, value

### Community 58 - "Capture"
Cohesion: 0.08
Nodes (25): Capture, decoded, detailed, faces, flat, forward, frames, leaf_index (+17 more)

### Community 59 - "ItemKind"
Cohesion: 0.13
Nodes (13): ItemKind, ammo, armor, chest, document, food, jewelry, other (+5 more)

### Community 60 - "npc_services.hpp"
Cohesion: 0.08
Nodes (45): available(), calls_teaching(), checks_unlearned(), Code, evaluate(), evaluate_guard(), Function, code (+37 more)

### Community 61 - "MapNpcId"
Cohesion: 0.18
Nodes (17): NpcDestination, id, routed_approximate, routed_position, MapNpcId, instance, token, find_portrait_npc() (+9 more)

### Community 62 - "OceanCrop"
Cohesion: 0.07
Nodes (26): cropped_level(), Edges, east, north, south, west, OceanCrop, budget (+18 more)

### Community 63 - "MapRect"
Cohesion: 0.04
Nodes (50): ControlsLayout, button, column_gap, input_width, line_height, padding, panel, section_gap (+42 more)

### Community 64 - "engine/exploration.cpp"
Cohesion: 0.15
Nodes (19): browse_exploration(), CopyToCurrent, current_tiles(), exploration_bands(), exploration_fog_tile(), exploration_revision(), exploration_tiles(), on_copy_to_current() (+11 more)

### Community 65 - "Layout"
Cohesion: 0.09
Nodes (15): draw_scrollbar(), Layout, back, back_y, bar_left, bar_width, bottom, count (+7 more)

### Community 66 - "TerrainRequest"
Cohesion: 0.06
Nodes (35): compose_terrain(), compose_terrain_frame(), elapsed_ms(), terrain_mask(), TerrainFrame, capacity, compose_ms, composed (+27 more)

### Community 67 - "Region"
Cohesion: 0.12
Nodes (15): DecorationCapture, capture, complete, key, models, models_done, pixels, PendingPage (+7 more)

### Community 68 - "bsp_capture.cpp"
Cohesion: 0.12
Nodes (22): begin_minimap_load(), capture_minimap_frame(), capture_union_bmp_once(), Clock, copy_vector(), fingerprint_polygon(), InteriorTileCache, invalidate() (+14 more)

### Community 69 - "update_world_map"
Cohesion: 0.08
Nodes (44): exploration_visible(), world_map_interior_plan(), add_pin_at(), reset_world_map_autorun(), set_world_map_autorun_input_enabled(), can_open_map(), can_route_to_pin(), choose_search_result() (+36 more)

### Community 70 - "texture_for"
Cohesion: 0.33
Nodes (7): texture_for(), sample_scrollbar_colors(), invisible_ocean_helper(), compiled_texture_name(), compiled_world_texture_name(), read_compiled_world_texture(), read_world_texture()

### Community 71 - "map/exploration.hpp"
Cohesion: 0.18
Nodes (8): exploration_radius_meters(), ExplorationBand, bottom, spans, top, ExplorationSpan, left, right

### Community 72 - "HudTiming"
Cohesion: 0.17
Nodes (10): HudTiming, capture, compose, latency, since, texture, Timing, count (+2 more)

### Community 73 - "Texture"
Cohesion: 0.22
Nodes (7): Texture::fully_transparent(), Texture, height_, max_mip_side, max_side, pixels_, width_

### Community 74 - "TextureFormat"
Cohesion: 0.14
Nodes (14): TextureFormat, abgr8, argb1555, argb4444, argb8, bgr8, bgra8, dxt1 (+6 more)

### Community 75 - "upload_world_map_argb"
Cohesion: 0.22
Nodes (16): attach_panel(), pack_argb4444(), prepare_navigation_textures(), rebuild_panel(), upload_arrow(), upload_bezel(), upload_dimming(), upload_preview() (+8 more)

### Community 76 - "ItemSearch"
Cohesion: 0.10
Nodes (20): ItemGroup, center, count, index, ItemSearch, categories, counts, dirty (+12 more)

### Community 78 - "TileKey"
Cohesion: 0.13
Nodes (27): hud_distance_to_tile(), hud_fade_weight(), hud_filter_radius(), hud_mix_overlay(), hud_mix_rgb(), hud_tile_at(), hud_tile_bounds(), hud_tile_region() (+19 more)

### Community 81 - "WorldMapRoute"
Cohesion: 0.24
Nodes (7): oCNpc, oCWorld, WorldMapRoute, first_nonwalking_point, npc_target, points, reaches_pin

### Community 83 - "size_t"
Cohesion: 0.13
Nodes (24): click_items(), click_map(), click_pins(), destination_custom_pin(), DestinationClick, pin, pixel, tick (+16 more)

### Community 84 - "HudRowFilter"
Cohesion: 0.20
Nodes (9): hud_filter_axis(), hud_filter_pixel(), HudRowFilter, rows, source_rows, TileTap, local, tile (+1 more)

### Community 85 - "ItemSource"
Cohesion: 0.22
Nodes (8): ItemTarget, instance, source, token, ItemSource, chest, ground, treasure

### Community 86 - "HudPinPlacement"
Cohesion: 0.40
Nodes (5): hud_pin_placement(), HudPinPlacement, edge_weight, outward, tip

### Community 88 - "tile_disk_cache.hpp"
Cohesion: 0.17
Nodes (4): HudTile, key, pixels, is_world_save()

### Community 89 - "language.cpp"
Cohesion: 0.19
Nodes (9): catalog(), cycle(), display_name(), encode(), field(), identify(), initialize(), refresh() (+1 more)

### Community 91 - "HudDial"
Cohesion: 0.19
Nodes (10): arrow_screen_size(), hud_bezel_argb4444(), hud_layout(), hud_rgb555(), hud_terrain_argb1555(), HudDial, scale, HudLayout (+2 more)

### Community 93 - "TileValidation"
Cohesion: 0.09
Nodes (20): PolygonBounds, max_x, max_z, min_x, min_z, PolygonStamp, applied, bounds (+12 more)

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

### Community 99 - "istream"
Cohesion: 0.36
Nodes (5): ExplorationProgress, read_exploration(), read_value(), write_exploration(), write_value()

### Community 100 - "MinimapRouteLayer"
Cohesion: 0.07
Nodes (27): floor_at_time(), FloorTile, current, detail, detail_arrived, detail_ready, previous, previous_detail (+19 more)

### Community 102 - "settings_menu_scroll.cpp"
Cohesion: 0.32
Nodes (9): cursor_position(), drag_to(), font_height(), keep_selection_visible(), measure(), move_y(), render_settings_menu(), scroll_settings_menu() (+1 more)

### Community 103 - "Read"
Cohesion: 0.29
Nodes (6): Read, keys, serial, side, world, request_disk_tiles()

### Community 104 - "plugin.cpp"
Cohesion: 0.06
Nodes (42): end_minimap_load(), minimap_is_loading(), oCGame, set_flat_minimap(), can_draw(), clear_minimap_page(), copy_vector(), draw_map() (+34 more)

### Community 105 - "redraw_terrain"
Cohesion: 0.16
Nodes (18): hud_dimensions(), hud_terrain_radius(), HudFormat, dithered, full_color, layered, square, redraw_terrain() (+10 more)

### Community 106 - "map/exploration.cpp"
Cohesion: 0.31
Nodes (7): cell_at(), exploration_bit(), ExplorationTiles, explored_bands(), is_explored(), reveal_exploration(), valid_position()

### Community 107 - "TileDiskCache"
Cohesion: 0.14
Nodes (10): discard_tile_disk_reads(), TileDiskCache, changed_, mutex_, pending_, ready_, serial_, stopped_ (+2 more)

### Community 108 - "world_map_npcs.hpp"
Cohesion: 0.11
Nodes (18): MapNpcAttack, base_spell_damage, damage, name, spell_levels, MapNpcDamage, by_type, total (+10 more)

### Community 109 - "Pin"
Cohesion: 0.13
Nodes (15): follow(), Pin, description, floor, hidden, icon, npc, point (+7 more)

### Community 110 - "ExplorationFade"
Cohesion: 0.29
Nodes (5): exploration_fades(), ExplorationFade, bands, start, tiles

### Community 112 - "ram_overlay.hpp"
Cohesion: 0.31
Nodes (5): RamTiles, bytes, seen, update_ram_overlay(), count_atlas_pixels()

### Community 113 - "ItemFields"
Cohesion: 0.29
Nodes (6): ItemFields, base, category, description, flags, name

### Community 115 - "cstring"
Cohesion: 0.33
Nodes (4): inspect(), Instruction, op, value

### Community 116 - "time_point"
Cohesion: 0.24
Nodes (5): overlaps(), overlaps_leaf(), prepare_world_interior(), step_tile(), update_interior_tiles()

### Community 117 - "Texture"
Cohesion: 0.14
Nodes (8): Entry, position, texture, WorldTextureCache, budget, bytes, order, textures

### Community 118 - "DiskTileBatch"
Cohesion: 0.33
Nodes (4): DiskTileBatch, read_ms, tiles, take_disk_tiles()

### Community 119 - "union_hud_probe.cpp"
Cohesion: 0.09
Nodes (31): exploration_enabled(), set_exploration_animations(), set_exploration_enabled(), set_exploration_radius(), renderer_surface_lost(), clear_zoom_notice(), Clock, CompassLabels (+23 more)

### Community 120 - "ItemPlacement"
Cohesion: 0.25
Nodes (5): ItemPlacement, dont_render, hidden, item, y

### Community 122 - "TileLayers"
Cohesion: 0.11
Nodes (18): TerrainPixels, TileLayers, decoration_weight, decorations, detail_weight, detailed_decorations, detailed_floor, detailed_previous_floor (+10 more)

### Community 123 - "atlas_schedule.hpp"
Cohesion: 0.24
Nodes (5): AtlasSchedule, leaves_, ready_, remaining_, tile_distance_squared()

### Community 125 - "ColorSample"
Cohesion: 0.17
Nodes (9): ColorSample, b, g, r, weight, ScrollbarColors, edge, thumb (+1 more)

### Community 126 - "map_script.hpp"
Cohesion: 0.54
Nodes (5): instructions(), item_name(), literal_string(), symbol_at(), map_npc_services()

### Community 127 - "item_search.hpp"
Cohesion: 0.25
Nodes (5): oCWorld, zCRenderer, zCTexture, item_key(), plant_instance()

### Community 130 - "route_stroke.hpp"
Cohesion: 0.11
Nodes (9): clip_route_pixel_to_circle(), route_coverage_argb(), route_line_position(), RouteCoverage, core, outline, RouteLinePosition, head (+1 more)

### Community 131 - "skin_positions"
Cohesion: 0.33
Nodes (3): skin_positions(), standing_animation(), standing_bones()

### Community 132 - "Point"
Cohesion: 0.07
Nodes (47): draw_compass_labels(), draw_hud_quad(), draw_minimap_pins(), draw_navigation_pin(), draw_player_arrow(), draw_square_fallback(), hud_depth(), hud_vertex() (+39 more)

### Community 133 - "skin_positions"
Cohesion: 0.11
Nodes (13): classic_face(), Face, color, points, texture, Portrait, bottom, faces (+5 more)

### Community 135 - "HudDimensions"
Cohesion: 0.15
Nodes (7): HudDimensions, height, texture_size, width, MinimapView, RamView, world_map_is_open()

### Community 136 - "ram_counter.cpp"
Cohesion: 0.28
Nodes (3): bettermap_live_bytes(), operator delete(), operator new()

### Community 140 - "CombatScriptInfo"
Cohesion: 0.14
Nodes (11): CombatScriptInfo, harmful_spell, has_immunity_marker, item_count_field, piercing_protection, rune_damage_labels, separate_melee_protection, stock_wind_fist (+3 more)

### Community 143 - "main"
Cohesion: 0.14
Nodes (13): stop_tile_disk_cache(), stop_atlas_disk(), await_atlas(), check(), main(), restore(), system_path(), TestInstallation (+5 more)

### Community 144 - "NpcPortraitTexture"
Cohesion: 0.39
Nodes (6): map_npc_portrait_texture(), NpcPortraitTexture, texture, uv, saved_portrait_texture(), uploaded_portrait()

### Community 147 - "Binding"
Cohesion: 0.33
Nodes (6): Binding, default_index, label_item, legacy_option, scan_code_option, value_item

### Community 149 - "world_map_items.cpp"
Cohesion: 0.18
Nodes (16): classify(), dig_site(), dig_site_is_buried(), distance_to(), literal(), map_item_exists(), near_waypoint(), on_ground() (+8 more)

### Community 158 - "TileHeader"
Cohesion: 0.25
Nodes (7): TileHeader, checksum, format_id, geometry, world, x, z

### Community 159 - "AtlasCapture"
Cohesion: 0.40
Nodes (4): AtlasCapture, capture, models, terrain_done

### Community 163 - "windows"
Cohesion: 0.10
Nodes (6): system_path(), migrate_cache_directory(), DllMain(), load_destination(), pin_path(), write_destination()

### Community 166 - "FogView"
Cohesion: 0.33
Nodes (5): FogView, fade_time, first, last, revision

### Community 167 - "npc_navigation.hpp"
Cohesion: 0.40
Nodes (3): npc_marker_position(), npc_route_target_moved(), npc_search_key()

### Community 169 - "WorldMapLod"
Cohesion: 0.36
Nodes (4): WorldMapLod, from, start, target

### Community 172 - "Texel"
Cohesion: 0.33
Nodes (4): Texel, alpha, color, interior_overlay_argb()

### Community 173 - "BetterMap on Steam Workshop"
Cohesion: 0.40
Nodes (4): BetterMap on Steam Workshop, First upload only, Prepare a release, Updates

### Community 175 - "WorldMapCamera"
Cohesion: 0.19
Nodes (6): WorldMapCamera, bounds, center, opening_focus, viewport, zoom

### Community 178 - "MapNpcAttitude"
Cohesion: 0.40
Nodes (5): MapNpcAttitude, angry, friendly, hostile, neutral

### Community 179 - "NpcLocation"
Cohesion: 0.50
Nodes (3): NpcLocation, routine, spawn

### Community 180 - "CreaturePortrait"
Cohesion: 0.33
Nodes (4): CreaturePortrait, ambiguous, model_asset, pixels

### Community 182 - ".Blit"
Cohesion: 0.18
Nodes (36): append_npc_combat(), append_npc_protection(), bottom_map_button_row(), controls_layout(), draw_checkbox(), draw_controls(), draw_interior_button(), draw_item_search() (+28 more)

### Community 183 - "Triangle"
Cohesion: 0.29
Nodes (7): Triangle, a, b, c, cursor, first, last

### Community 184 - "Sample"
Cohesion: 0.40
Nodes (5): Sample, key, position, queued, y

### Community 188 - "NpcSearch"
Cohesion: 0.14
Nodes (14): NpcSearch, confirm, dirty, first, hits, length, open, selected (+6 more)

### Community 190 - "Language"
Cohesion: 0.33
Nodes (5): Language, code, iso, name, page

### Community 191 - "WorldMapInterior"
Cohesion: 0.09
Nodes (16): needs_union_hud_decorations(), needs_union_hud_detail(), TileKey, x, z, EnclosedFloorSurvey::project_batch(), EnclosedFloorSurvey::rasterize_batch(), WorldMapInterior::WorldMapInterior() (+8 more)

### Community 194 - "tile_disk_cache.cpp"
Cohesion: 0.32
Nodes (7): Clock, read_tile(), staged_volume(), volume_header(), volume_name(), VolumeHeader, WorkshopSources

### Community 196 - "LegacyKey"
Cohesion: 0.67
Nodes (3): LegacyKey, code, name

### Community 217 - "world_map_portrait.cpp"
Cohesion: 0.17
Nodes (10): DetachedModel, has_compiled_visual(), load_detached_npc_model(), release_map_npc_portrait_texture(), ReleasePrototype, ReleaseVisual, reset_map_npc_portraits(), upload_map_npc_portrait() (+2 more)

### Community 233 - "CachedHudTile"
Cohesion: 0.22
Nodes (11): Candidate, cached, geometry, region, CachedHudTile, geometry, tile, save_disk_tile() (+3 more)

## Knowledge Gaps
- **854 isolated node(s):** `spell_id`, `damage_symbol`, `name`, `user_field`, `always` (+849 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1185 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **116 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `Vec3` to `GroundItem`, `EnclosedFloorSurvey`, `skin_positions`, `world_map_route.cpp`, `InteriorPlan`, `world_map.cpp`, `hud_layout.cpp`, `world_map_items.cpp`, `npc_navigation.hpp`, `world_map_autorun.cpp`, `MapNpc`, `preview.cpp`, `NpcLocation`, `interior_map.cpp`, `refresh_map_npcs`, `Triangle`, `Sample`, `Capture`, `MapNpcId`, `OceanCrop`, `WorldMapInterior`, `engine/exploration.cpp`, `TerrainRequest`, `Region`, `bsp_capture.cpp`, `update_world_map`, `upload_world_map_argb`, `TileKey`, `WorldMapRoute`, `interior_plan.hpp`, `size_t`, `plugin.cpp`, `redraw_terrain`, `time_point`?**
  _High betweenness centrality (0.150) - this node is a cross-community bridge._
- **Are the 93 inferred relationships involving `main()` (e.g. with `sun_blocker_name()` and `cropped_level()`) actually correct?**
  _`main()` has 93 INFERRED edges - model-reasoned connections that need verification._
- **What connects `spell_id`, `damage_symbol`, `name` to the rest of the system?**
  _854 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `TileModels` be split into smaller, more focused modules?**
  _Cohesion score 0.08831908831908832 - nodes in this community are weakly interconnected._
- **Why does `span` connect `Vec3` to `TileModels`, `World`, `skin_positions`, `WorldMapPyramid`, `skin_positions`, `route_stroke.hpp`, `texture.cpp`, `preview.cpp`, `texture.hpp`, `engine/world_map.hpp`, `Capture`, `npc_services.hpp`, `OceanCrop`, `WorldMapInterior`, `engine/exploration.cpp`, `tile_disk_cache.cpp`, `bsp_capture.cpp`, `update_world_map`, `texture_for`, `upload_world_map_argb`, `TileKey`, `interior_plan.hpp`, `tile_disk_cache.hpp`, `TileValidation`, `uint64_t`, `world_map_npcs.hpp`, `Pin`, `cstring`, `map_script.hpp`?**
  _High betweenness centrality (0.046) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `log_line()` (e.g. with `begin_union_hud_load()` and `capture_minimap_frame()`) actually correct?**
  _`log_line()` has 59 INFERRED edges - model-reasoned connections that need verification._
- **Should `GroundItem` be split into smaller, more focused modules?**
  _Cohesion score 0.13333333333333333 - nodes in this community are weakly interconnected._