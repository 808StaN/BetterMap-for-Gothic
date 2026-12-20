# Graph Report - Gothic Minimap - union plugin  (2026-12-20)

## Corpus Check
- 96 files · ~152,330 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 10 file(s) not represented in the graph (top: .bat 4, (none) 1, .vm 1)

## Summary
- 2610 nodes · 5910 edges · 259 communities (132 shown, 127 thin omitted)
- Extraction: 90% EXTRACTED · 10% INFERRED · 0% AMBIGUOUS · INFERRED: 591 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `8ad6d72b`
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
- WorldGeometry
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
- .add_mesh
- interior_map.cpp
- InteriorMapSnapshot
- world_map_npcs.cpp
- engine/world_map.hpp
- NpcMarker
- map_installation_fingerprint
- TextureFormat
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
- bsp_capture.cpp
- AtlasDiskOperation
- ItemSearch
- TileKey
- interior_plan.hpp
- optional
- HudRowFilter
- FloorTile
- Texture
- InteriorTileCapture
- language.cpp
- union_hud_probe.cpp
- PolygonBounds
- world_map_disk.cpp
- Command
- Row
- array
- Stage
- read_union_hud_options
- settings_menu_scroll.cpp
- HudDial
- plugin.cpp
- redraw_terrain
- map/exploration.cpp
- TileDiskCache
- world_map_npcs.hpp
- Pin
- TileValidation
- ram_overlay.hpp
- Binding
- ExplorationBand
- time_point
- TileValidation
- texture.cpp
- main
- TileLayers
- WorldMapTileId
- ColorSample
- World
- world_map_pins.hpp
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
- ExplorationFogTile
- world_map_items.cpp
- TileHeader
- cache_directory.hpp
- ItemPlacement
- .project_sample
- WorldMapLod
- ItemSource
- BetterMap on Steam Workshop
- WorldMapCamera
- tile_disk_cache.hpp
- CreaturePortrait
- .Blit
- Triangle
- item_search.hpp
- WorldMapRoute
- NpcSearch
- WorldMapInterior
- visited_worlds.hpp
- tile_disk_cache.cpp
- cstdint
- Sample
- DialSample
- Vec3
- world_map_portrait.cpp
- Read
- AtlasCapture
- MapNpcAttitude
- HudPinPlacement
- FogTexture
- NpcDestination
- HudLayout
- map_window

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
- `main()` --calls--> `plant_instance()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/item_search.hpp
- `main()` --calls--> `read_exploration()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/exploration.cpp
- `main()` --calls--> `write_exploration()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/exploration.cpp
- `main()` --calls--> `arrow_pixel()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/hud_layout.cpp

## Import Cycles
- None detected.

## Communities (259 total, 127 thin omitted)

### Community 0 - "TileModels"
Cohesion: 0.09
Nodes (17): TileModels, excluded, face, front_facing_canopy, leaf_index, node_index, node_visual_id, prop_base (+9 more)

### Community 1 - "GroundItem"
Cohesion: 0.13
Nodes (12): GroundItem, amount, empty_site, instance, key, kind, locked, meters (+4 more)

### Community 2 - "MinimapRouteLayer"
Cohesion: 0.06
Nodes (32): MinimapRouteLayer, coverage, fog_revision, half, offset, pixels, projection, retry (+24 more)

### Community 3 - "EnclosedFloorSurvey"
Cohesion: 0.08
Nodes (15): EnclosedFloorSurvey::take_plan(), EnclosedFloorSurvey, columns_, floor_count_, next_, next_column_, origin_, pending_ (+7 more)

### Community 4 - "WorldMapPyramid"
Cohesion: 0.13
Nodes (13): LiveMap, camera, enclosed, id, interior, pyramid, title, world_map_pyramid() (+5 more)

### Community 5 - "world_map_route.cpp"
Cohesion: 0.23
Nodes (17): can_walk_connector(), closest_waypoints(), copy_position(), find_route(), find_world_map_floor_route(), find_world_map_item_route(), find_world_map_npc_route(), find_world_map_route() (+9 more)

### Community 6 - "common.ps1"
Cohesion: 0.14
Nodes (11): Get-GameCandidates(), Get-RegistryValue(), Get-SteamLibraries(), Invoke-Tool(), Publish-StagedFile(), Resolve-GameRoot(), Test-UnionGame(), Assert-NoOtherMapPlugin() (+3 more)

### Community 7 - "update_union_hud_probe"
Cohesion: 0.09
Nodes (27): update_union_hud_probe(), DecorationTilePixels, floor_at_time(), FloorTile, current, detail, detail_arrived, detail_ready (+19 more)

### Community 8 - "InteriorPlan"
Cohesion: 0.09
Nodes (14): InteriorPlan, center_, default_reach, floors_, grid_center_, half_, max_step, side_ (+6 more)

### Community 9 - "log_line"
Cohesion: 0.09
Nodes (16): log_line(), system_path(), Trace, after, start_tile_disk_cache(), DllMain(), CApplication, on_g1_change_level() (+8 more)

### Community 10 - "hud.cpp"
Cohesion: 0.17
Nodes (16): can_draw(), clear_minimap_page(), copy_vector(), draw_map(), draw_minimap_hud(), draw_square(), oCGame, PendingPage (+8 more)

### Community 11 - "world_map.cpp"
Cohesion: 0.09
Nodes (45): upload_world_map_argb(), AtlasKey, baseline_level(), clear_interior_tiles(), clear_world_map_tiles(), close_world_map(), ControlHelpLine, action (+37 more)

### Community 12 - "Gothic Minimap"
Cohesion: 0.13
Nodes (11): Compatibility diagnostics, Geometry proof, Standalone geometry proof, Floor-aware local maps, Technical implementation plan, BSP leaf and polygon collections, Engine research, Win32 build and CTest evidence (+3 more)

### Community 13 - "hud_layout.cpp"
Cohesion: 0.27
Nodes (15): argb(), arrow_at(), arrow_pixel(), arrow_texture_pixel(), bezel_at(), bezel_pixel(), destination_pin_at(), destination_pin_texture_pixel() (+7 more)

### Community 14 - "World-aligned tiled HUD runtime evidence"
Cohesion: 0.40
Nodes (5): ARGB4444 ordered dithering fallback, HUD area filter and antialiasing, World-aligned tiled HUD runtime evidence, Union HUD runtime verification, Union tiled HUD probe

### Community 15 - "WorldGeometry"
Cohesion: 0.21
Nodes (10): cropped_level(), WorldGeometry, high, leaves, low, polygons, init_world(), surface_extent() (+2 more)

### Community 16 - "Pinned Gothic API"
Cohesion: 0.50
Nodes (3): Pinned Gothic API, GothicMinimap build target, map_preview static library

### Community 17 - "Union paired flat and textured BMP probe"
Cohesion: 0.67
Nodes (3): Union paired BMP runtime verification, Union flat BMP probe, Union paired flat and textured BMP probe

### Community 39 - "WorldInteriorSurvey"
Cohesion: 0.09
Nodes (17): advance_enclosed_geometry(), world_map_interior_epoch(), WorldInteriorSurvey, enclosed, enclosed_geometry_done, epoch, feet, floor_change (+9 more)

### Community 40 - "world_map_autorun.cpp"
Cohesion: 0.06
Nodes (37): AutorunInput, can_run(), configure_hooks(), continue_running(), feet_position(), gameplay_available(), hold_world_map_enter(), InputState (+29 more)

### Community 41 - "MapNpc"
Cohesion: 0.07
Nodes (25): MapNpc, approximate, attacks, attitude, base_damage, can_talk, dexterity, guild (+17 more)

### Community 42 - "world_map_disk.cpp"
Cohesion: 0.24
Nodes (14): stop_tile_disk_cache(), discard_atlas_disk_work(), discard_visited_atlas(), open_atlas_archive(), open_visited_atlas(), publish_atlas_archive(), read_atlas_detail(), read_atlas_tiles() (+6 more)

### Community 43 - "Vec3"
Cohesion: 0.18
Nodes (17): span, inspect(), Instruction, op, value, advance_world_map_route(), world_map_remaining_distance(), world_map_route_distance() (+9 more)

### Community 44 - "Archive"
Cohesion: 0.14
Nodes (10): HudTilePixels, Archive, assets_, current_details_, header_, input_, output_, path_ (+2 more)

### Community 45 - "zoom_keys.cpp"
Cohesion: 0.15
Nodes (23): read_exploration_radius(), reset_settings_menu_scroll(), zCMenu, adjust_exploration_radius(), adjust_language(), check_activation_key_released(), configure_hook(), consume_menu_key() (+15 more)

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
Cohesion: 0.26
Nodes (6): edge(), finite(), MapVertex, position, uv, slope_shade()

### Community 51 - ".add_mesh"
Cohesion: 0.15
Nodes (6): classic_face(), portrait_texture(), skin_positions(), skin_texture_state(), standing_animation(), standing_bones()

### Community 52 - "interior_map.cpp"
Cohesion: 0.14
Nodes (19): begin_plan(), Clock, collect_interior_waypoints(), confirm_floor_change(), confirm_mode(), different_floor(), focus_world_interior(), has_roof() (+11 more)

### Community 53 - "InteriorMapSnapshot"
Cohesion: 0.18
Nodes (9): InteriorMapSnapshot, active, complete, layer, plan, InteriorPlan, oCNpc, oCWorld (+1 more)

### Community 54 - "world_map_npcs.cpp"
Cohesion: 0.17
Nodes (20): Attitude, attitude_to_hero(), copy_position(), engine_activation_position(), filter_option(), map_attitude(), map_npc_marker_fraction(), map_npc_services() (+12 more)

### Community 55 - "engine/world_map.hpp"
Cohesion: 0.12
Nodes (13): oCWorld, WorldMapNavigation, custom_pin, destination, npc, remaining, route_head, route_revision (+5 more)

### Community 56 - "NpcMarker"
Cohesion: 0.40
Nodes (5): NpcMarker, attitude, id, others, point

### Community 57 - "map_installation_fingerprint"
Cohesion: 0.17
Nodes (8): Candidate, cached, geometry, region, map_installation_fingerprint(), TileFingerprint, value, pin_world_identity()

### Community 58 - "TextureFormat"
Cohesion: 0.14
Nodes (14): TextureFormat, abgr8, argb1555, argb4444, argb8, bgr8, bgra8, dxt1 (+6 more)

### Community 59 - "ItemKind"
Cohesion: 0.13
Nodes (13): ItemKind, ammo, armor, chest, document, food, jewelry, other (+5 more)

### Community 60 - "npc_services.hpp"
Cohesion: 0.08
Nodes (45): available(), calls_teaching(), checks_unlearned(), Code, evaluate(), evaluate_guard(), Function, code (+37 more)

### Community 61 - "MapNpcId"
Cohesion: 0.26
Nodes (12): MapNpcId, instance, token, find_portrait_npc(), inspect_appearance(), log_portrait_status(), model_asset(), npc_model() (+4 more)

### Community 62 - "OceanCrop"
Cohesion: 0.10
Nodes (17): Edges, east, north, south, west, OceanCrop, budget, dry (+9 more)

### Community 63 - "MapRect"
Cohesion: 0.04
Nodes (49): ControlsLayout, button, column_gap, input_width, line_height, padding, panel, section_gap (+41 more)

### Community 64 - "engine/exploration.cpp"
Cohesion: 0.10
Nodes (27): browse_exploration(), configure_hooks(), CopyToCurrent, current_tiles(), exploration_bands(), exploration_fog_tile(), exploration_tiles(), install_exploration_hooks() (+19 more)

### Community 65 - "Layout"
Cohesion: 0.10
Nodes (15): draw_scrollbar(), Layout, back, back_y, bar_left, bar_width, bottom, count (+7 more)

### Community 66 - "TerrainRequest"
Cohesion: 0.06
Nodes (35): compose_terrain(), compose_terrain_frame(), elapsed_ms(), terrain_mask(), TerrainFrame, capacity, compose_ms, composed (+27 more)

### Community 67 - "Region"
Cohesion: 0.14
Nodes (12): DecorationCapture, capture, complete, key, models, models_done, pixels, overlaps_leaf() (+4 more)

### Community 68 - "bsp_capture.cpp"
Cohesion: 0.19
Nodes (10): fingerprint_polygon(), is_baked_canopy_backface(), map_polygon(), PolygonSurface, bounds, have_uv, points, read_polygon_surface() (+2 more)

### Community 69 - "update_world_map"
Cohesion: 0.08
Nodes (43): exploration_visible(), world_map_interior_plan(), renderer_surface_lost(), add_pin_at(), reset_world_map_autorun(), set_world_map_autorun_input_enabled(), can_open_map(), can_route_to_pin() (+35 more)

### Community 70 - "texture_for"
Cohesion: 0.33
Nodes (7): texture_for(), sample_scrollbar_colors(), invisible_ocean_helper(), compiled_texture_name(), compiled_world_texture_name(), read_compiled_world_texture(), read_world_texture()

### Community 71 - "Capture"
Cohesion: 0.08
Nodes (25): Capture, decoded, detailed, faces, flat, forward, frames, leaf_index (+17 more)

### Community 72 - "HudTiming"
Cohesion: 0.17
Nodes (10): HudTiming, capture, compose, latency, since, texture, Timing, count (+2 more)

### Community 73 - ".HandleEvent"
Cohesion: 0.33
Nodes (5): AtlasView, move_item_selection(), toggle_npc_search(), type_map_key(), type_npc_search_key()

### Community 74 - "bsp_capture.cpp"
Cohesion: 0.19
Nodes (12): begin_minimap_load(), capture_minimap_frame(), capture_union_bmp_once(), Clock, copy_vector(), end_union_hud_load(), InteriorTileCache, invalidate() (+4 more)

### Community 75 - "AtlasDiskOperation"
Cohesion: 0.20
Nodes (8): AtlasDiskOperation, discard, open, publish, read, read_detail, write, write_detail

### Community 76 - "ItemSearch"
Cohesion: 0.10
Nodes (20): ItemGroup, center, count, index, ItemSearch, categories, counts, dirty (+12 more)

### Community 78 - "TileKey"
Cohesion: 0.10
Nodes (24): needs_union_hud_decorations(), needs_union_hud_detail(), FogView, fade_time, first, last, revision, HudTileBounds (+16 more)

### Community 82 - "interior_plan.hpp"
Cohesion: 0.17
Nodes (3): InteriorPlan, normalize_cached_background(), interior_overlay_argb()

### Community 83 - "optional"
Cohesion: 0.13
Nodes (22): click_pins(), confirm_pin_dialog(), destination_custom_pin(), DestinationClick, pin, pixel, tick, draw_custom_pins() (+14 more)

### Community 84 - "HudRowFilter"
Cohesion: 0.21
Nodes (8): hud_filter_pixel(), HudRowFilter, rows, source_rows, TileTap, local, tile, weight

### Community 85 - "FloorTile"
Cohesion: 0.20
Nodes (10): TerrainTile, arrived, decorations, decorations_arrived, decorations_ready, detail_arrived, detail_ready, detailed_decorations (+2 more)

### Community 86 - "Texture"
Cohesion: 0.15
Nodes (10): Texture::fully_transparent(), Texel, alpha, color, Texture, height_, max_mip_side, max_side (+2 more)

### Community 88 - "InteriorTileCapture"
Cohesion: 0.17
Nodes (9): draw_model_surface(), InteriorTileCapture, bsp_done, capture, keys, models, snapshot, stamp (+1 more)

### Community 89 - "language.cpp"
Cohesion: 0.13
Nodes (14): catalog(), cycle(), display_name(), encode(), field(), identify(), initialize(), Language (+6 more)

### Community 91 - "union_hud_probe.cpp"
Cohesion: 0.11
Nodes (25): attach_panel(), clear_zoom_notice(), Clock, CompassLabels, all, none, north_only, hud_x() (+17 more)

### Community 93 - "PolygonBounds"
Cohesion: 0.10
Nodes (17): interior_stamp(), InteriorTileEntry, pixels, stamp, InteriorTileStamp, cells, hash, PolygonBounds (+9 more)

### Community 94 - "world_map_disk.cpp"
Cohesion: 0.14
Nodes (18): cache_portrait(), DetailHeader, assets, checksum, level, revision, version, x (+10 more)

### Community 95 - "Command"
Cohesion: 0.17
Nodes (12): Command, detail, details, operation, pixels, read_only, rebuild, requested (+4 more)

### Community 96 - "Row"
Cohesion: 0.18
Nodes (10): Row, control, heading, heading_height, height, label, label_height, start (+2 more)

### Community 97 - "array"
Cohesion: 0.13
Nodes (13): NpcAttitudeScripts, addon_world, attack_state, bandit_armor, current_level, has_bandit_disguise, ignores_armor, ignores_fake_guild (+5 more)

### Community 99 - "Stage"
Cohesion: 0.25
Nodes (8): Stage, AttachOnly, Capture, EndFrame, EndFrameWithoutRender, Hud, Loads, Render

### Community 100 - "read_union_hud_options"
Cohesion: 0.17
Nodes (13): read_union_hud_options(), redraw_union_hud(), refresh_hud_textures(), refresh_union_hud_presentation(), set_map_animations(), SurfaceDimming, from, started (+5 more)

### Community 102 - "settings_menu_scroll.cpp"
Cohesion: 0.32
Nodes (9): cursor_position(), drag_to(), font_height(), keep_selection_visible(), measure(), move_y(), render_settings_menu(), scroll_settings_menu() (+1 more)

### Community 103 - "HudDial"
Cohesion: 0.29
Nodes (6): arrow_screen_size(), hud_bezel_argb4444(), hud_rgb555(), hud_terrain_argb1555(), HudDial, scale

### Community 104 - "plugin.cpp"
Cohesion: 0.10
Nodes (19): end_minimap_load(), minimap_is_loading(), oCGame, reset_minimap_capture(), set_flat_minimap(), captures_map(), configure_hooks(), DllMain() (+11 more)

### Community 105 - "redraw_terrain"
Cohesion: 0.21
Nodes (17): exploration_enabled(), exploration_revision(), hud_dimensions(), hud_terrain_radius(), HudFormat, dithered, full_color, layered (+9 more)

### Community 106 - "map/exploration.cpp"
Cohesion: 0.33
Nodes (6): cell_at(), ExplorationProgress, read_exploration(), read_value(), write_exploration(), write_value()

### Community 107 - "TileDiskCache"
Cohesion: 0.11
Nodes (14): discard_tile_disk_reads(), DiskTileBatch, read_ms, tiles, take_disk_tiles(), TileDiskCache, changed_, mutex_ (+6 more)

### Community 108 - "world_map_npcs.hpp"
Cohesion: 0.11
Nodes (18): MapNpcAttack, base_spell_damage, damage, name, spell_levels, MapNpcDamage, by_type, total (+10 more)

### Community 109 - "Pin"
Cohesion: 0.09
Nodes (19): PinDialog, deleting, description, draft, index, NpcLink, session, symbol (+11 more)

### Community 110 - "TileValidation"
Cohesion: 0.18
Nodes (10): TileValidation, active, candidates, leaf_index, poly_index, polygons, read_ms, started (+2 more)

### Community 112 - "ram_overlay.hpp"
Cohesion: 0.18
Nodes (10): begin_union_hud_load(), begin_exploration_save_load(), RamTiles, bytes, seen, remove_ram_overlay(), update_ram_overlay(), on_menu_loop() (+2 more)

### Community 113 - "Binding"
Cohesion: 0.33
Nodes (6): Binding, default_index, label_item, legacy_option, scan_code_option, value_item

### Community 115 - "ExplorationBand"
Cohesion: 0.12
Nodes (12): exploration_fades(), ExplorationFade, bands, start, tiles, ExplorationBand, bottom, spans (+4 more)

### Community 116 - "time_point"
Cohesion: 0.30
Nodes (4): overlaps(), prepare_world_interior(), step_tile(), update_interior_tiles()

### Community 117 - "TileValidation"
Cohesion: 0.14
Nodes (8): Entry, position, texture, WorldTextureCache, budget, bytes, order, textures

### Community 119 - "texture.cpp"
Cohesion: 0.35
Nodes (7): Byte, expand(), little16(), mix(), rgb565(), unpack(), unpack_block()

### Community 120 - "main"
Cohesion: 0.16
Nodes (20): exploration_bit(), exploration_radius_meters(), ExplorationTiles, explored_bands(), is_explored(), reveal_exploration(), valid_position(), hud_distance_to_tile() (+12 more)

### Community 122 - "TileLayers"
Cohesion: 0.11
Nodes (18): TerrainPixels, TileLayers, decoration_weight, decorations, detail_weight, detailed_decorations, detailed_floor, detailed_previous_floor (+10 more)

### Community 123 - "WorldMapTileId"
Cohesion: 0.12
Nodes (12): AtlasSchedule, leaves_, ready_, remaining_, AtlasWork, cost_, finished_, total_ (+4 more)

### Community 125 - "ColorSample"
Cohesion: 0.17
Nodes (9): ColorSample, b, g, r, weight, ScrollbarColors, edge, thumb (+1 more)

### Community 126 - "World"
Cohesion: 0.20
Nodes (9): World, bounds, center, extra_levels, level, name, npcs, preview (+1 more)

### Community 127 - "world_map_pins.hpp"
Cohesion: 0.16
Nodes (6): follow(), read(), refresh_links(), unique_instance(), write(), zCTexture

### Community 130 - "route_stroke.hpp"
Cohesion: 0.14
Nodes (12): clip_route_pixel_to_circle(), rasterize_route_segment(), round_route(), route_coverage_argb(), route_line_position(), RouteCoverage, core, outline (+4 more)

### Community 131 - "map_script.hpp"
Cohesion: 0.18
Nodes (13): instructions(), item_name(), literal_string(), symbol_at(), classify(), ItemFields, base, category (+5 more)

### Community 132 - "Point"
Cohesion: 0.08
Nodes (43): draw_compass_labels(), draw_hud_quad(), draw_minimap_pins(), draw_navigation_pin(), draw_player_arrow(), draw_square_fallback(), hud_depth(), hud_vertex() (+35 more)

### Community 133 - "skin_positions"
Cohesion: 0.15
Nodes (11): Face, color, points, texture, Portrait, bottom, faces, left (+3 more)

### Community 135 - "HudDimensions"
Cohesion: 0.17
Nodes (6): HudDimensions, height, texture_size, width, MinimapView, RamView

### Community 136 - "ram_counter.cpp"
Cohesion: 0.28
Nodes (3): bettermap_live_bytes(), operator delete(), operator new()

### Community 140 - "CombatScriptInfo"
Cohesion: 0.22
Nodes (11): CombatScriptInfo, has_immunity_marker, item_count_field, piercing_protection, rune_damage_labels, separate_melee_protection, stock_wind_fist, read_combat_script_info() (+3 more)

### Community 143 - "main"
Cohesion: 0.13
Nodes (10): await_atlas(), check(), restore(), system_path(), TestInstallation, root, source, staged (+2 more)

### Community 144 - "NpcPortraitTexture"
Cohesion: 0.39
Nodes (6): map_npc_portrait_texture(), NpcPortraitTexture, texture, uv, saved_portrait_texture(), uploaded_portrait()

### Community 147 - "ExplorationFogTile"
Cohesion: 0.22
Nodes (4): ExplorationFogTile::has_feather(), ExplorationFogTile, side, weights

### Community 149 - "world_map_items.cpp"
Cohesion: 0.19
Nodes (13): dig_site(), dig_site_is_buried(), distance_to(), map_item_exists(), near_waypoint(), on_ground(), read_rewards(), RewardSite (+5 more)

### Community 158 - "TileHeader"
Cohesion: 0.29
Nodes (7): TileHeader, checksum, format_id, geometry, world, x, z

### Community 166 - "ItemPlacement"
Cohesion: 0.22
Nodes (5): ItemPlacement, dont_render, hidden, item, y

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
Cohesion: 0.18
Nodes (7): world_map_max_zoom(), WorldMapCamera, bounds, center, opening_focus, viewport, zoom

### Community 178 - "tile_disk_cache.hpp"
Cohesion: 0.12
Nodes (9): HudTile, key, pixels, is_world_save(), read_world_geometry(), level, revision, mounted_geometry() (+1 more)

### Community 180 - "CreaturePortrait"
Cohesion: 0.33
Nodes (4): CreaturePortrait, ambiguous, model_asset, pixels

### Community 182 - ".Blit"
Cohesion: 0.15
Nodes (41): append_npc_combat(), append_npc_protection(), bottom_map_button_row(), center_of(), controls_layout(), displayed_npc(), draw_checkbox(), draw_controls() (+33 more)

### Community 183 - "Triangle"
Cohesion: 0.29
Nodes (7): Triangle, a, b, c, cursor, first, last

### Community 184 - "item_search.hpp"
Cohesion: 0.25
Nodes (5): oCWorld, zCRenderer, zCTexture, item_key(), plant_instance()

### Community 186 - "WorldMapRoute"
Cohesion: 0.24
Nodes (7): oCNpc, oCWorld, WorldMapRoute, first_nonwalking_point, npc_target, points, reaches_pin

### Community 188 - "NpcSearch"
Cohesion: 0.14
Nodes (14): NpcSearch, confirm, dirty, first, hits, length, open, selected (+6 more)

### Community 191 - "WorldMapInterior"
Cohesion: 0.11
Nodes (8): Column, first, floors, WorldMapInterior, columns_, direction_, next_, pending_

### Community 192 - "visited_worlds.hpp"
Cohesion: 0.43
Nodes (4): read(), Registry, snapshot(), write()

### Community 194 - "tile_disk_cache.cpp"
Cohesion: 0.22
Nodes (10): Clock, map_tile_checksum(), read_tile(), slot_path(), staged_volume(), volume_header(), volume_name(), VolumeHeader (+2 more)

### Community 195 - "cstdint"
Cohesion: 0.33
Nodes (3): Run, argb, count

### Community 196 - "Sample"
Cohesion: 0.40
Nodes (5): Sample, key, position, queued, y

### Community 197 - "DialSample"
Cohesion: 0.33
Nodes (6): DialSample, b, g, map_weight, opacity, r

### Community 199 - "Vec3"
Cohesion: 0.15
Nodes (11): set_route(), update_navigation(), InteriorPlan::InteriorPlan(), InteriorPlanBuilder::InteriorPlanBuilder(), npc_marker_position(), npc_route_target_moved(), npc_search_key(), Vec3 (+3 more)

### Community 217 - "world_map_portrait.cpp"
Cohesion: 0.17
Nodes (10): DetachedModel, has_compiled_visual(), load_detached_npc_model(), release_map_npc_portrait_texture(), ReleasePrototype, ReleaseVisual, reset_map_npc_portraits(), upload_map_npc_portrait() (+2 more)

### Community 233 - "Read"
Cohesion: 0.17
Nodes (12): CachedHudTile, geometry, tile, Read, keys, serial, side, world (+4 more)

### Community 234 - "AtlasCapture"
Cohesion: 0.40
Nodes (4): AtlasCapture, capture, models, terrain_done

### Community 235 - "MapNpcAttitude"
Cohesion: 0.40
Nodes (5): MapNpcAttitude, angry, friendly, hostile, neutral

### Community 236 - "HudPinPlacement"
Cohesion: 0.40
Nodes (5): hud_pin_placement(), HudPinPlacement, edge_weight, outward, tip

### Community 237 - "FogTexture"
Cohesion: 0.50
Nodes (4): FogTexture, fog, ready, texture

### Community 238 - "NpcDestination"
Cohesion: 0.50
Nodes (4): NpcDestination, id, routed_approximate, routed_position

### Community 239 - "HudLayout"
Cohesion: 0.50
Nodes (4): hud_layout(), HudLayout, center, half

### Community 240 - "map_window"
Cohesion: 0.50
Nodes (4): map_window(), TextureWindow, center, radius

## Knowledge Gaps
- **840 isolated node(s):** `pixels`, `texture`, `last_seen`, `retry_upload`, `fade_start` (+835 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1180 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **127 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `Vec3` to `GroundItem`, `EnclosedFloorSurvey`, `world_map_route.cpp`, `InteriorPlan`, `hud.cpp`, `world_map.cpp`, `hud_layout.cpp`, `WorldGeometry`, `world_map_items.cpp`, `WorldInteriorSurvey`, `world_map_autorun.cpp`, `MapNpc`, `Vec3`, `preview.cpp`, `world_map_interior.cpp`, `.add_mesh`, `interior_map.cpp`, `world_map_npcs.cpp`, `Triangle`, `WorldMapRoute`, `OceanCrop`, `WorldMapInterior`, `engine/exploration.cpp`, `TerrainRequest`, `Sample`, `update_world_map`, `Capture`, `bsp_capture.cpp`, `interior_plan.hpp`, `optional`, `union_hud_probe.cpp`, `read_union_hud_options`, `redraw_terrain`, `NpcDestination`, `map_window`, `time_point`, `main`?**
  _High betweenness centrality (0.109) - this node is a cross-community bridge._
- **Are the 93 inferred relationships involving `main()` (e.g. with `sun_blocker_name()` and `cropped_level()`) actually correct?**
  _`main()` has 93 INFERRED edges - model-reasoned connections that need verification._
- **What connects `pixels`, `texture`, `last_seen` to the rest of the system?**
  _840 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `TileModels` be split into smaller, more focused modules?**
  _Cohesion score 0.09333333333333334 - nodes in this community are weakly interconnected._
- **Why does `span` connect `Vec3` to `TileModels`, `route_stroke.hpp`, `map_script.hpp`, `world_map.cpp`, `preview.cpp`, `tile_disk_cache.hpp`, `.add_mesh`, `engine/world_map.hpp`, `map_installation_fingerprint`, `npc_services.hpp`, `engine/exploration.cpp`, `visited_worlds.hpp`, `tile_disk_cache.cpp`, `bsp_capture.cpp`, `update_world_map`, `texture_for`, `Capture`, `bsp_capture.cpp`, `TileKey`, `interior_plan.hpp`, `InteriorTileCapture`, `world_map_disk.cpp`, `world_map_npcs.hpp`, `Pin`, `TileValidation`, `texture.cpp`, `WorldMapTileId`, `world_map_pins.hpp`?**
  _High betweenness centrality (0.046) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `log_line()` (e.g. with `begin_union_hud_load()` and `capture_minimap_frame()`) actually correct?**
  _`log_line()` has 59 INFERRED edges - model-reasoned connections that need verification._
- **Should `GroundItem` be split into smaller, more focused modules?**
  _Cohesion score 0.13333333333333333 - nodes in this community are weakly interconnected._