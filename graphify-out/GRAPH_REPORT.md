# Graph Report - Gothic Minimap - union plugin  (2026-12-20)

## Corpus Check
- 96 files · ~152,194 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 10 file(s) not represented in the graph (top: .bat 4, (none) 1, .vm 1)

## Summary
- 2601 nodes · 5902 edges · 240 communities (123 shown, 117 thin omitted)
- Extraction: 90% EXTRACTED · 10% INFERRED · 0% AMBIGUOUS · INFERRED: 595 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `3eda9c62`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- TileModels
- GroundItem
- InteriorTile
- EnclosedFloorSurvey
- WorldMapPyramid
- world_map_route.cpp
- common.ps1
- ULONGLONG
- InteriorPlan
- log_line
- hud.cpp
- world_map.cpp
- Gothic Minimap
- hud_layout.cpp
- World-aligned tiled HUD runtime evidence
- CompassLabels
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
- update_world_map
- map_installation_fingerprint
- TextureFormat
- ItemKind
- npc_services.hpp
- world_map_portrait.cpp
- OceanCrop
- MapRect
- engine/exploration.cpp
- Layout
- TerrainRequest
- Region
- bsp_capture.cpp
- .Blit
- texture_for
- WorldMapInteriorTileRequest
- HudTiming
- .HandleEvent
- HudRotation
- AtlasDiskOperation
- ItemSearch
- TileKey
- interior_plan.hpp
- read_pointer
- HudRowFilter
- FloorTile
- Texture
- Capture
- language.cpp
- union_hud_probe.cpp
- PolygonBounds
- world_map_disk.cpp
- Command
- Row
- DiskTileBatch
- Stage
- LiveMap
- settings_menu_scroll.cpp
- MinimapRouteLayer
- plugin.cpp
- redraw_terrain
- CachedPortrait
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
- visited_worlds.hpp
- TileLayers
- WorldMapTileId
- ColorSample
- World
- route_stroke.hpp
- map_script.hpp
- Point
- skin_positions
- generate-pin-art.py
- HudDimensions
- ram_counter.cpp
- ItemFields
- main
- NpcPortraitTexture
- Candidate
- world_map_items.cpp
- TileHeader
- cache_directory.hpp
- main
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
- MapNpcId
- WorldMapInterior
- windows
- tile_disk_cache.cpp
- cstdint
- Sample
- InventoryBehavior
- npc_navigation.hpp
- ReleasePrototype
- Read
- ReleaseVisual

## God Nodes (most connected - your core abstractions)
1. `Vec3` - 116 edges
2. `main()` - 100 edges
3. `Point` - 80 edges
4. `log_line()` - 61 edges
5. `MapNpc` - 53 edges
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
- `main()` --calls--> `plant_instance()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/item_search.hpp

## Import Cycles
- None detected.

## Communities (240 total, 117 thin omitted)

### Community 0 - "TileModels"
Cohesion: 0.12
Nodes (17): TileModels, excluded, face, front_facing_canopy, leaf_index, node_index, node_visual_id, prop_base (+9 more)

### Community 1 - "GroundItem"
Cohesion: 0.10
Nodes (14): GroundItem, amount, empty_site, instance, key, kind, locked, meters (+6 more)

### Community 2 - "InteriorTile"
Cohesion: 0.08
Nodes (22): append_npc_combat(), center_of(), InteriorOverview, level, pages, revisions, InteriorOverviewPage, dirty (+14 more)

### Community 3 - "EnclosedFloorSurvey"
Cohesion: 0.08
Nodes (15): EnclosedFloorSurvey::take_plan(), EnclosedFloorSurvey, columns_, floor_count_, next_, next_column_, origin_, pending_ (+7 more)

### Community 4 - "WorldMapPyramid"
Cohesion: 0.21
Nodes (6): world_map_pyramid(), WorldMapPyramid, base_levels, bounds, max_extra, overview_level

### Community 5 - "world_map_route.cpp"
Cohesion: 0.21
Nodes (17): can_walk_connector(), closest_waypoints(), copy_position(), find_route(), find_world_map_floor_route(), find_world_map_item_route(), find_world_map_npc_route(), find_world_map_route() (+9 more)

### Community 6 - "common.ps1"
Cohesion: 0.14
Nodes (11): Get-GameCandidates(), Get-RegistryValue(), Get-SteamLibraries(), Invoke-Tool(), Publish-StagedFile(), Resolve-GameRoot(), Test-UnionGame(), Assert-NoOtherMapPlugin() (+3 more)

### Community 7 - "ULONGLONG"
Cohesion: 0.12
Nodes (18): floor_at_time(), FloorTile, current, detail, detail_arrived, detail_ready, previous, previous_detail (+10 more)

### Community 8 - "InteriorPlan"
Cohesion: 0.08
Nodes (16): InteriorPlan, center_, default_reach, floors_, grid_center_, half_, InteriorPlan::InteriorPlan(), max_step (+8 more)

### Community 9 - "log_line"
Cohesion: 0.13
Nodes (16): log_line(), begin_union_hud_load(), begin_exploration_save_load(), Trace, after, start_tile_disk_cache(), CApplication, on_g1_change_level() (+8 more)

### Community 10 - "hud.cpp"
Cohesion: 0.21
Nodes (13): can_draw(), clear_minimap_page(), copy_vector(), draw_map(), draw_minimap_hud(), draw_square(), oCGame, release() (+5 more)

### Community 11 - "world_map.cpp"
Cohesion: 0.09
Nodes (48): world_map_interior_plan(), AtlasKey, set_world_map_autorun_input_enabled(), baseline_level(), clear_interior_tiles(), clear_world_map_tiles(), close_world_map(), ControlHelpLine (+40 more)

### Community 12 - "Gothic Minimap"
Cohesion: 0.13
Nodes (11): Compatibility diagnostics, Geometry proof, Standalone geometry proof, Floor-aware local maps, Technical implementation plan, BSP leaf and polygon collections, Engine research, Win32 build and CTest evidence (+3 more)

### Community 13 - "hud_layout.cpp"
Cohesion: 0.09
Nodes (36): arrow_screen_size(), argb(), arrow_at(), arrow_pixel(), arrow_texture_pixel(), bezel_at(), bezel_pixel(), destination_pin_at() (+28 more)

### Community 14 - "World-aligned tiled HUD runtime evidence"
Cohesion: 0.40
Nodes (5): ARGB4444 ordered dithering fallback, HUD area filter and antialiasing, World-aligned tiled HUD runtime evidence, Union HUD runtime verification, Union tiled HUD probe

### Community 15 - "CompassLabels"
Cohesion: 0.50
Nodes (4): CompassLabels, all, none, north_only

### Community 16 - "Pinned Gothic API"
Cohesion: 0.50
Nodes (3): Pinned Gothic API, GothicMinimap build target, map_preview static library

### Community 17 - "Union paired flat and textured BMP probe"
Cohesion: 0.67
Nodes (3): Union paired BMP runtime verification, Union flat BMP probe, Union paired flat and textured BMP probe

### Community 39 - "WorldInteriorSurvey"
Cohesion: 0.09
Nodes (18): advance_enclosed_geometry(), world_map_interior_epoch(), WorldInteriorSurvey, enclosed, enclosed_geometry_done, epoch, feet, floor_change (+10 more)

### Community 40 - "world_map_autorun.cpp"
Cohesion: 0.06
Nodes (36): AutorunInput, can_run(), configure_hooks(), continue_running(), feet_position(), gameplay_available(), hold_world_map_enter(), InputState (+28 more)

### Community 41 - "MapNpc"
Cohesion: 0.07
Nodes (26): MapNpc, approximate, attacks, attitude, base_damage, can_talk, dexterity, guild (+18 more)

### Community 42 - "world_map_disk.cpp"
Cohesion: 0.20
Nodes (12): discard_atlas_disk_work(), discard_visited_atlas(), open_atlas_archive(), open_visited_atlas(), publish_atlas_archive(), read_atlas_detail(), read_atlas_tiles(), read_visited_details() (+4 more)

### Community 43 - "Vec3"
Cohesion: 0.18
Nodes (17): span, inspect(), Instruction, op, value, advance_world_map_route(), world_map_remaining_distance(), world_map_route_distance() (+9 more)

### Community 44 - "Archive"
Cohesion: 0.16
Nodes (11): HudTilePixels, map_tile_checksum(), Archive, assets_, current_details_, header_, input_, output_ (+3 more)

### Community 45 - "zoom_keys.cpp"
Cohesion: 0.15
Nodes (21): read_exploration_radius(), reset_settings_menu_scroll(), adjust_exploration_radius(), adjust_language(), check_activation_key_released(), configure_hook(), consume_menu_key(), is_keyboard_key() (+13 more)

### Community 46 - "Preview"
Cohesion: 0.08
Nodes (18): PendingPage, image, region, Preview::bmp(), Preview::overlay_pixels(), Preview, detail_size, floor_ (+10 more)

### Community 47 - "Pixels"
Cohesion: 0.18
Nodes (12): renderer_surface_lost(), exact_portrait(), map_npc_portrait_key(), Pixels, argb, end_column, first_column, key (+4 more)

### Community 48 - "AtlasDisk"
Cohesion: 0.09
Nodes (18): AtlasDisk, changed_, generation_, mutex_, pending_, result_, stopped_, thread_ (+10 more)

### Community 49 - "preview.cpp"
Cohesion: 0.15
Nodes (11): palette(), map_window(), TextureWindow, center, radius, edge(), finite(), MapVertex (+3 more)

### Community 51 - "InteriorTileCapture"
Cohesion: 0.22
Nodes (7): interior_stamp(), InteriorTileEntry, pixels, stamp, InteriorTileStamp, cells, hash

### Community 52 - "interior_map.cpp"
Cohesion: 0.15
Nodes (22): begin_plan(), Clock, collect_interior_waypoints(), confirm_floor_change(), confirm_mode(), different_floor(), focus_world_interior(), has_roof() (+14 more)

### Community 53 - "InteriorMapSnapshot"
Cohesion: 0.11
Nodes (16): InteriorTileCapture, bsp_done, capture, keys, models, snapshot, stamp, InteriorMapSnapshot (+8 more)

### Community 54 - "world_map_npcs.cpp"
Cohesion: 0.07
Nodes (43): Attitude, attitude_to_hero(), CombatScriptInfo, has_immunity_marker, item_count_field, piercing_protection, rune_damage_labels, separate_melee_protection (+35 more)

### Community 55 - "engine/world_map.hpp"
Cohesion: 0.12
Nodes (13): oCWorld, WorldMapNavigation, custom_pin, destination, npc, remaining, route_head, route_revision (+5 more)

### Community 56 - "update_world_map"
Cohesion: 0.10
Nodes (26): AtlasTile, fade_start, last_seen, pixels, retry_upload, texture, can_open_map(), focused() (+18 more)

### Community 57 - "map_installation_fingerprint"
Cohesion: 0.33
Nodes (3): map_installation_fingerprint(), TileFingerprint, value

### Community 58 - "TextureFormat"
Cohesion: 0.14
Nodes (14): TextureFormat, abgr8, argb1555, argb4444, argb8, bgr8, bgra8, dxt1 (+6 more)

### Community 59 - "ItemKind"
Cohesion: 0.15
Nodes (13): ItemKind, ammo, armor, chest, document, food, jewelry, other (+5 more)

### Community 60 - "npc_services.hpp"
Cohesion: 0.08
Nodes (45): available(), calls_teaching(), checks_unlearned(), Code, evaluate(), evaluate_guard(), Function, code (+37 more)

### Community 61 - "world_map_portrait.cpp"
Cohesion: 0.21
Nodes (17): DetachedModel, find_portrait_npc(), has_compiled_visual(), inspect_appearance(), load_detached_npc_model(), log_portrait_status(), model_asset(), npc_model() (+9 more)

### Community 62 - "OceanCrop"
Cohesion: 0.06
Nodes (25): cropped_level(), Edges, east, north, south, west, OceanCrop, budget (+17 more)

### Community 63 - "MapRect"
Cohesion: 0.04
Nodes (51): ControlsLayout, button, column_gap, input_width, line_height, padding, panel, section_gap (+43 more)

### Community 64 - "engine/exploration.cpp"
Cohesion: 0.08
Nodes (32): browse_exploration(), configure_hooks(), CopyToCurrent, current_tiles(), exploration_bands(), exploration_fades(), exploration_fog_tile(), exploration_revision() (+24 more)

### Community 65 - "Layout"
Cohesion: 0.09
Nodes (15): draw_scrollbar(), Layout, back, back_y, bar_left, bar_width, bottom, count (+7 more)

### Community 66 - "TerrainRequest"
Cohesion: 0.06
Nodes (35): compose_terrain(), compose_terrain_frame(), elapsed_ms(), terrain_mask(), TerrainFrame, capacity, compose_ms, composed (+27 more)

### Community 67 - "Region"
Cohesion: 0.11
Nodes (16): AtlasCapture, capture, models, terrain_done, DecorationCapture, capture, complete, key (+8 more)

### Community 68 - "bsp_capture.cpp"
Cohesion: 0.13
Nodes (19): capture_minimap_frame(), capture_union_bmp_once(), Clock, copy_vector(), end_union_hud_load(), fingerprint_polygon(), InteriorTileCache, is_baked_canopy_backface() (+11 more)

### Community 69 - ".Blit"
Cohesion: 0.13
Nodes (25): exploration_visible(), draw_minimap_pins(), add_pin_at(), reset_world_map_autorun(), can_route_to_pin(), choose_search_result(), destination_pin_contains(), displayed_npc() (+17 more)

### Community 70 - "texture_for"
Cohesion: 0.33
Nodes (7): texture_for(), sample_scrollbar_colors(), invisible_ocean_helper(), compiled_texture_name(), compiled_world_texture_name(), read_compiled_world_texture(), read_world_texture()

### Community 71 - "WorldMapInteriorTileRequest"
Cohesion: 0.16
Nodes (11): WorldInteriorCapture, bsp_done, capture, models, request, set_world_map_interior_overview(), WorldMapInteriorTileRequest, detail_level (+3 more)

### Community 72 - "HudTiming"
Cohesion: 0.17
Nodes (10): HudTiming, capture, compose, latency, since, texture, Timing, count (+2 more)

### Community 73 - ".HandleEvent"
Cohesion: 0.29
Nodes (6): AtlasView, confirm_pin_dialog(), move_item_selection(), toggle_npc_search(), type_map_key(), type_npc_search_key()

### Community 74 - "HudRotation"
Cohesion: 0.18
Nodes (11): draw_compass_labels(), draw_hud_quad(), draw_navigation_pin(), draw_player_arrow(), draw_square_fallback(), hud_depth(), hud_vertex(), navigation_pin_size() (+3 more)

### Community 75 - "AtlasDiskOperation"
Cohesion: 0.20
Nodes (8): AtlasDiskOperation, discard, open, publish, read, read_detail, write, write_detail

### Community 76 - "ItemSearch"
Cohesion: 0.10
Nodes (20): ItemGroup, center, count, index, ItemSearch, categories, counts, dirty (+12 more)

### Community 78 - "TileKey"
Cohesion: 0.12
Nodes (16): needs_union_hud_decorations(), needs_union_hud_detail(), FogView, fade_time, first, last, revision, hud_distance_to_tile() (+8 more)

### Community 82 - "interior_plan.hpp"
Cohesion: 0.18
Nodes (3): InteriorPlan, normalize_cached_background(), interior_overlay_argb()

### Community 83 - "read_pointer"
Cohesion: 0.09
Nodes (32): click_items(), click_map(), click_pins(), cursor_position(), destination_custom_pin(), DestinationClick, pin, pixel (+24 more)

### Community 84 - "HudRowFilter"
Cohesion: 0.13
Nodes (16): hud_fade_weight(), hud_filter_axis(), hud_filter_pixel(), hud_filter_radius(), hud_mix_overlay(), hud_mix_rgb(), hud_world_radius(), hud_zoom_after_hold() (+8 more)

### Community 85 - "FloorTile"
Cohesion: 0.20
Nodes (10): TerrainTile, arrived, decorations, decorations_arrived, decorations_ready, detail_arrived, detail_ready, detailed_decorations (+2 more)

### Community 86 - "Texture"
Cohesion: 0.15
Nodes (10): Texture::fully_transparent(), Texel, alpha, color, Texture, height_, max_mip_side, max_side (+2 more)

### Community 88 - "Capture"
Cohesion: 0.10
Nodes (15): Capture, decoded, detailed, faces, flat, forward, frames, leaf_index (+7 more)

### Community 89 - "language.cpp"
Cohesion: 0.13
Nodes (14): catalog(), cycle(), display_name(), encode(), field(), identify(), initialize(), Language (+6 more)

### Community 91 - "union_hud_probe.cpp"
Cohesion: 0.10
Nodes (44): update_union_hud_probe(), exploration_enabled(), clear_zoom_notice(), Clock, DecorationTilePixels, has_union_hud_tile(), hud_dimensions(), hud_terrain_radius() (+36 more)

### Community 93 - "PolygonBounds"
Cohesion: 0.18
Nodes (10): PolygonBounds, max_x, max_z, min_x, min_z, PolygonStamp, applied, bounds (+2 more)

### Community 94 - "world_map_disk.cpp"
Cohesion: 0.13
Nodes (18): cache_portrait(), DetailHeader, assets, checksum, level, revision, version, x (+10 more)

### Community 95 - "Command"
Cohesion: 0.17
Nodes (12): Command, detail, details, operation, pixels, read_only, rebuild, requested (+4 more)

### Community 96 - "Row"
Cohesion: 0.11
Nodes (15): ItemPlacement, dont_render, hidden, item, y, Row, control, heading (+7 more)

### Community 97 - "DiskTileBatch"
Cohesion: 0.32
Nodes (4): DiskTileBatch, read_ms, tiles, take_disk_tiles()

### Community 99 - "Stage"
Cohesion: 0.25
Nodes (8): Stage, AttachOnly, Capture, EndFrame, EndFrameWithoutRender, Hud, Loads, Render

### Community 100 - "LiveMap"
Cohesion: 0.29
Nodes (7): LiveMap, camera, enclosed, id, interior, pyramid, title

### Community 102 - "settings_menu_scroll.cpp"
Cohesion: 0.28
Nodes (11): cursor_position(), drag_to(), font_height(), keep_selection_visible(), measure(), move_y(), render_settings_menu(), scroll_settings_menu() (+3 more)

### Community 103 - "MinimapRouteLayer"
Cohesion: 0.13
Nodes (13): InteriorTileSet, MinimapRouteLayer, coverage, fog_revision, half, offset, pixels, projection (+5 more)

### Community 104 - "plugin.cpp"
Cohesion: 0.10
Nodes (20): begin_minimap_load(), end_minimap_load(), invalidate(), minimap_is_loading(), oCGame, reset_minimap_capture(), set_flat_minimap(), captures_map() (+12 more)

### Community 105 - "redraw_terrain"
Cohesion: 0.16
Nodes (20): attach_panel(), HudFormat, dithered, full_color, layered, square, pack_argb4444(), prepare_navigation_textures() (+12 more)

### Community 106 - "CachedPortrait"
Cohesion: 0.18
Nodes (10): CachedPortrait, appearance, has_model, pixels, CreatureAppearance, details, instance, PortraitAppearance (+2 more)

### Community 107 - "TileDiskCache"
Cohesion: 0.12
Nodes (10): discard_tile_disk_reads(), TileDiskCache, changed_, mutex_, pending_, ready_, serial_, stopped_ (+2 more)

### Community 108 - "world_map_npcs.hpp"
Cohesion: 0.08
Nodes (24): MapNpcAttack, base_spell_damage, damage, name, spell_levels, MapNpcAttitude, angry, friendly (+16 more)

### Community 109 - "Pin"
Cohesion: 0.10
Nodes (19): follow(), NpcLink, session, symbol, unique, Pin, description, floor (+11 more)

### Community 110 - "TileValidation"
Cohesion: 0.18
Nodes (10): TileValidation, active, candidates, leaf_index, poly_index, polygons, read_ms, started (+2 more)

### Community 112 - "ram_overlay.hpp"
Cohesion: 0.31
Nodes (5): RamTiles, bytes, seen, update_ram_overlay(), count_atlas_pixels()

### Community 113 - "Binding"
Cohesion: 0.33
Nodes (6): Binding, default_index, label_item, legacy_option, scan_code_option, value_item

### Community 115 - "ExplorationBand"
Cohesion: 0.22
Nodes (7): ExplorationBand, bottom, spans, top, ExplorationSpan, left, right

### Community 116 - "time_point"
Cohesion: 0.24
Nodes (5): overlaps(), overlaps_leaf(), prepare_world_interior(), step_tile(), update_interior_tiles()

### Community 117 - "TileValidation"
Cohesion: 0.14
Nodes (8): Entry, position, texture, WorldTextureCache, budget, bytes, order, textures

### Community 119 - "texture.cpp"
Cohesion: 0.35
Nodes (7): Byte, expand(), little16(), mix(), rgb565(), unpack(), unpack_block()

### Community 120 - "visited_worlds.hpp"
Cohesion: 0.13
Nodes (17): read(), Registry, write(), cell_at(), exploration_bit(), exploration_radius_meters(), ExplorationProgress, ExplorationTiles (+9 more)

### Community 122 - "TileLayers"
Cohesion: 0.06
Nodes (26): TerrainPixels, TileLayers, decoration_weight, decorations, detail_weight, detailed_decorations, detailed_floor, detailed_previous_floor (+18 more)

### Community 123 - "WorldMapTileId"
Cohesion: 0.12
Nodes (12): AtlasSchedule, leaves_, ready_, remaining_, AtlasWork, cost_, finished_, total_ (+4 more)

### Community 125 - "ColorSample"
Cohesion: 0.17
Nodes (9): ColorSample, b, g, r, weight, ScrollbarColors, edge, thumb (+1 more)

### Community 126 - "World"
Cohesion: 0.18
Nodes (10): snapshot(), World, bounds, center, extra_levels, level, name, npcs (+2 more)

### Community 130 - "route_stroke.hpp"
Cohesion: 0.16
Nodes (10): clip_route_pixel_to_circle(), round_route(), route_coverage_argb(), route_line_position(), RouteCoverage, core, outline, RouteLinePosition (+2 more)

### Community 131 - "map_script.hpp"
Cohesion: 0.36
Nodes (7): instructions(), item_name(), literal_string(), symbol_at(), classify(), literal(), read_reward()

### Community 132 - "Point"
Cohesion: 0.12
Nodes (30): diamond(), draw_arrow(), draw_destination_pin(), draw_exploration_fog(), draw_interior_atlas(), draw_pin_icon(), draw_pin_sprite(), draw_route() (+22 more)

### Community 133 - "skin_positions"
Cohesion: 0.10
Nodes (14): classic_face(), Face, color, points, texture, Portrait, bottom, faces (+6 more)

### Community 135 - "HudDimensions"
Cohesion: 0.17
Nodes (6): HudDimensions, height, texture_size, width, MinimapView, RamView

### Community 136 - "ram_counter.cpp"
Cohesion: 0.28
Nodes (3): bettermap_live_bytes(), operator delete(), operator new()

### Community 140 - "ItemFields"
Cohesion: 0.29
Nodes (6): ItemFields, base, category, description, flags, name

### Community 143 - "main"
Cohesion: 0.14
Nodes (13): stop_tile_disk_cache(), stop_atlas_disk(), await_atlas(), check(), main(), restore(), system_path(), TestInstallation (+5 more)

### Community 144 - "NpcPortraitTexture"
Cohesion: 0.39
Nodes (6): map_npc_portrait_texture(), NpcPortraitTexture, texture, uv, saved_portrait_texture(), uploaded_portrait()

### Community 147 - "Candidate"
Cohesion: 0.50
Nodes (4): Candidate, cached, geometry, region

### Community 149 - "world_map_items.cpp"
Cohesion: 0.19
Nodes (13): dig_site(), dig_site_is_buried(), distance_to(), map_item_exists(), near_waypoint(), on_ground(), read_rewards(), RewardSite (+5 more)

### Community 158 - "TileHeader"
Cohesion: 0.25
Nodes (7): TileHeader, checksum, format_id, geometry, world, x, z

### Community 166 - "main"
Cohesion: 0.26
Nodes (15): rasterize_route_segment(), clip_map_segment(), interior_overview_level(), interior_overview_page(), write_interior_overview_patch(), world_map_detail_level(), world_map_has_sharper_coverage(), world_map_max_zoom() (+7 more)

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
Nodes (7): for_visible_tiles(), WorldMapCamera, bounds, center, opening_focus, viewport, zoom

### Community 178 - "tile_disk_cache.hpp"
Cohesion: 0.15
Nodes (10): CachedHudTile, geometry, tile, HudTile, key, pixels, read_tile(), Write (+2 more)

### Community 180 - "CreaturePortrait"
Cohesion: 0.33
Nodes (4): CreaturePortrait, ambiguous, model_asset, pixels

### Community 182 - ".Blit"
Cohesion: 0.18
Nodes (34): bottom_map_button_row(), controls_layout(), draw_checkbox(), draw_controls(), draw_interior_button(), draw_item_search(), draw_item_tooltip(), draw_map_panel() (+26 more)

### Community 183 - "Triangle"
Cohesion: 0.29
Nodes (7): Triangle, a, b, c, cursor, first, last

### Community 184 - "item_search.hpp"
Cohesion: 0.36
Nodes (3): oCWorld, zCRenderer, zCTexture

### Community 186 - "WorldMapRoute"
Cohesion: 0.24
Nodes (7): oCNpc, oCWorld, WorldMapRoute, first_nonwalking_point, npc_target, points, reaches_pin

### Community 188 - "MapNpcId"
Cohesion: 0.15
Nodes (11): NpcDestination, id, routed_approximate, routed_position, MapNpcId, instance, token, NpcSearchHit (+3 more)

### Community 191 - "WorldMapInterior"
Cohesion: 0.12
Nodes (8): Column, first, floors, WorldMapInterior, columns_, direction_, next_, pending_

### Community 192 - "windows"
Cohesion: 0.12
Nodes (4): system_path(), read_stage(), DllMain(), install_zoom_key_menu_hook()

### Community 194 - "tile_disk_cache.cpp"
Cohesion: 0.32
Nodes (8): Clock, slot_path(), staged_volume(), volume_header(), volume_name(), VolumeHeader, WorkshopSources, write_tile()

### Community 195 - "cstdint"
Cohesion: 0.33
Nodes (3): Run, argb, count

### Community 196 - "Sample"
Cohesion: 0.40
Nodes (5): Sample, key, position, queued, y

### Community 197 - "InventoryBehavior"
Cohesion: 0.50
Nodes (4): InventoryBehavior, hide, keep_position, move_left

### Community 199 - "npc_navigation.hpp"
Cohesion: 0.40
Nodes (3): npc_marker_position(), npc_route_target_moved(), npc_search_key()

### Community 233 - "Read"
Cohesion: 0.25
Nodes (7): Read, keys, serial, side, world, request_disk_tiles(), save_disk_tile()

## Knowledge Gaps
- **838 isolated node(s):** `has_immunity_marker`, `stock_wind_fist`, `separate_melee_protection`, `piercing_protection`, `item_count_field` (+833 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1162 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **117 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `interior_map.cpp` to `GroundItem`, `EnclosedFloorSurvey`, `skin_positions`, `world_map_route.cpp`, `InteriorPlan`, `hud.cpp`, `world_map.cpp`, `hud_layout.cpp`, `world_map_items.cpp`, `WorldInteriorSurvey`, `world_map_autorun.cpp`, `MapNpc`, `Vec3`, `preview.cpp`, `world_map_interior.cpp`, `world_map_npcs.cpp`, `Triangle`, `update_world_map`, `WorldMapRoute`, `MapNpcId`, `OceanCrop`, `WorldMapInterior`, `engine/exploration.cpp`, `TerrainRequest`, `bsp_capture.cpp`, `Sample`, `WorldMapInteriorTileRequest`, `npc_navigation.hpp`, `TileKey`, `interior_plan.hpp`, `Capture`, `union_hud_probe.cpp`, `redraw_terrain`, `time_point`?**
  _High betweenness centrality (0.113) - this node is a cross-community bridge._
- **Are the 93 inferred relationships involving `main()` (e.g. with `sun_blocker_name()` and `cropped_level()`) actually correct?**
  _`main()` has 93 INFERRED edges - model-reasoned connections that need verification._
- **What connects `has_immunity_marker`, `stock_wind_fist`, `separate_melee_protection` to the rest of the system?**
  _838 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `TileModels` be split into smaller, more focused modules?**
  _Cohesion score 0.11764705882352941 - nodes in this community are weakly interconnected._
- **Why does `span` connect `Vec3` to `route_stroke.hpp`, `map_script.hpp`, `WorldMapPyramid`, `skin_positions`, `main`, `preview.cpp`, `engine/world_map.hpp`, `npc_services.hpp`, `OceanCrop`, `engine/exploration.cpp`, `tile_disk_cache.cpp`, `bsp_capture.cpp`, `.Blit`, `texture_for`, `WorldMapInteriorTileRequest`, `interior_plan.hpp`, `Capture`, `world_map_disk.cpp`, `redraw_terrain`, `TileDiskCache`, `world_map_npcs.hpp`, `Pin`, `TileValidation`, `texture.cpp`, `WorldMapTileId`, `World`?**
  _High betweenness centrality (0.065) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `log_line()` (e.g. with `begin_union_hud_load()` and `capture_minimap_frame()`) actually correct?**
  _`log_line()` has 59 INFERRED edges - model-reasoned connections that need verification._
- **Should `GroundItem` be split into smaller, more focused modules?**
  _Cohesion score 0.1038961038961039 - nodes in this community are weakly interconnected._