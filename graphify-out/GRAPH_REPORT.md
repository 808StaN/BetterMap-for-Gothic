# Graph Report - Gothic Minimap - union plugin  (2026-12-19)

## Corpus Check
- 96 files · ~149,432 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 10 file(s) not represented in the graph (top: .bat 4, (none) 1, .vm 1)

## Summary
- 2547 nodes · 5797 edges · 257 communities (136 shown, 121 thin omitted)
- Extraction: 90% EXTRACTED · 10% INFERRED · 0% AMBIGUOUS · INFERRED: 587 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `b5a40a80`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- TileModels
- GroundItem
- uint64_t
- EnclosedFloorSurvey
- WorldMapPyramid
- world_map_route.cpp
- common.ps1
- WorldMapInterior
- InteriorPlan
- log_line
- read_union_hud_options
- algorithm
- Gothic Minimap
- hud_layout.cpp
- World-aligned tiled HUD runtime evidence
- union_hud_probe.cpp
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
- Texture
- world_map_autorun.cpp
- redraw_terrain
- map_installation_fingerprint
- Vec3
- Archive
- zoom_keys.cpp
- Preview
- visited_worlds.hpp
- AtlasDisk
- preview.cpp
- array
- InteriorTileCapture
- world_map_interior.cpp
- TerrainTile
- language.cpp
- Capture
- uint64_t
- TileDiskCache
- TextureFormat
- ItemPlacement
- npc_services.hpp
- NpcSearch
- OceanCrop
- MapRect
- engine/exploration.cpp
- Layout
- TerrainRequest
- WorldInteriorSurvey
- bsp_capture.cpp
- MapNpc
- texture_for
- world_map_npcs.cpp
- HudTiming
- InteriorOverviewPage
- zCTexture
- InteriorTrace
- ItemSearch
- npc_navigation.hpp
- world_map_is_open
- interior_plan.hpp
- update_world_map
- HudRowFilter
- CreaturePortrait
- Pixels
- hud.cpp
- ItemKind
- Region
- world_map_disk.cpp
- Command
- Row
- read_pointer
- skin_positions
- interior_map.cpp
- settings_menu_scroll.cpp
- MinimapRouteLayer
- plugin.cpp
- world_map.cpp
- read_tile
- world_map_portrait.cpp
- WorldMapInteriorTileRequest
- Pin
- TileValidation
- ram_overlay.hpp
- PolygonBounds
- TileKey
- time_point
- TileValidation
- map_npc_services
- texture.cpp
- NpcPortraitTexture
- TileLayers
- WorldMapTileId
- ColorSample
- World
- world_map
- route_stroke.hpp
- system_path
- Point
- skin_positions
- generate-pin-art.py
- Stage
- ram_counter.cpp
- map/exploration.hpp
- TestInstallation
- tile_disk_cache.cpp
- WorldMapRoute
- world_map_items.cpp
- TileHeader
- InteriorPlanBuilder
- captures_map
- world_map_npcs.hpp
- NpcMarker
- WorldMapLod
- ItemSource
- BetterMap on Steam Workshop
- WorldMapCamera
- LiveMap
- DecorationCapture
- .Blit
- Triangle
- Read
- InventoryBehavior
- main
- log.hpp
- skin_positions
- tile_disk_cache.hpp
- ReleaseVisual
- FogView
- item_search.hpp
- Run
- ItemFields
- map_preview_tests.cpp
- Language
- Sample
- invalidate
- hud.hpp
- ReleasePrototype
- map_script.hpp
- MapNpcAttitude
- NpcDestination
- LegacyKey

## God Nodes (most connected - your core abstractions)
1. `Vec3` - 116 edges
2. `main()` - 100 edges
3. `Point` - 80 edges
4. `log_line()` - 61 edges
5. `update_world_map()` - 53 edges
6. `span` - 50 edges
7. `MapRect` - 49 edges
8. `TileKey` - 48 edges
9. `Rgb` - 47 edges
10. `EnclosedFloorSurvey` - 42 edges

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

## Communities (257 total, 121 thin omitted)

### Community 0 - "TileModels"
Cohesion: 0.12
Nodes (17): TileModels, excluded, face, front_facing_canopy, leaf_index, node_index, node_visual_id, prop_base (+9 more)

### Community 1 - "GroundItem"
Cohesion: 0.13
Nodes (12): GroundItem, amount, empty_site, instance, key, kind, locked, meters (+4 more)

### Community 2 - "uint64_t"
Cohesion: 0.10
Nodes (21): AtlasTile, fade_start, last_seen, pixels, retry_upload, texture, center_of(), init_world() (+13 more)

### Community 3 - "EnclosedFloorSurvey"
Cohesion: 0.07
Nodes (15): EnclosedFloorSurvey::take_plan(), EnclosedFloorSurvey, columns_, floor_count_, next_, next_column_, origin_, pending_ (+7 more)

### Community 4 - "WorldMapPyramid"
Cohesion: 0.23
Nodes (6): world_map_pyramid(), WorldMapPyramid, base_levels, bounds, max_extra, overview_level

### Community 5 - "world_map_route.cpp"
Cohesion: 0.22
Nodes (17): can_walk_connector(), closest_waypoints(), copy_position(), find_route(), find_world_map_floor_route(), find_world_map_item_route(), find_world_map_npc_route(), find_world_map_route() (+9 more)

### Community 6 - "common.ps1"
Cohesion: 0.14
Nodes (11): Get-GameCandidates(), Get-RegistryValue(), Get-SteamLibraries(), Invoke-Tool(), Publish-StagedFile(), Resolve-GameRoot(), Test-UnionGame(), Assert-NoOtherMapPlugin() (+3 more)

### Community 7 - "WorldMapInterior"
Cohesion: 0.11
Nodes (8): Column, first, floors, WorldMapInterior, columns_, direction_, next_, pending_

### Community 8 - "InteriorPlan"
Cohesion: 0.11
Nodes (16): InteriorPlan, center_, default_reach, floors_, grid_center_, half_, InteriorPlan::InteriorPlan(), max_step (+8 more)

### Community 9 - "log_line"
Cohesion: 0.11
Nodes (24): log_line(), begin_union_hud_load(), begin_exploration_save_load(), configure_hooks(), install_exploration_hooks(), remove_exploration_hooks(), reset_exploration(), Trace (+16 more)

### Community 10 - "read_union_hud_options"
Cohesion: 0.19
Nodes (13): exploration_enabled(), set_exploration_animations(), set_exploration_enabled(), set_exploration_radius(), prepare_navigation_route(), read_union_hud_options(), redraw_union_hud(), refresh_hud_textures() (+5 more)

### Community 11 - "algorithm"
Cohesion: 0.12
Nodes (13): oCWorld, WorldMapNavigation, custom_pin, destination, npc, remaining, route_head, route_revision (+5 more)

### Community 12 - "Gothic Minimap"
Cohesion: 0.13
Nodes (11): Compatibility diagnostics, Geometry proof, Standalone geometry proof, Floor-aware local maps, Technical implementation plan, BSP leaf and polygon collections, Engine research, Win32 build and CTest evidence (+3 more)

### Community 13 - "hud_layout.cpp"
Cohesion: 0.08
Nodes (40): arrow_screen_size(), argb(), arrow_at(), arrow_pixel(), arrow_texture_pixel(), bezel_at(), bezel_pixel(), destination_pin_at() (+32 more)

### Community 14 - "World-aligned tiled HUD runtime evidence"
Cohesion: 0.40
Nodes (5): ARGB4444 ordered dithering fallback, HUD area filter and antialiasing, World-aligned tiled HUD runtime evidence, Union HUD runtime verification, Union tiled HUD probe

### Community 15 - "union_hud_probe.cpp"
Cohesion: 0.07
Nodes (41): update_union_hud_probe(), clear_zoom_notice(), Clock, CompassLabels, all, none, north_only, DecorationTilePixels (+33 more)

### Community 16 - "Pinned Gothic API"
Cohesion: 0.50
Nodes (3): Pinned Gothic API, GothicMinimap build target, map_preview static library

### Community 17 - "Union paired flat and textured BMP probe"
Cohesion: 0.67
Nodes (3): Union paired BMP runtime verification, Union flat BMP probe, Union paired flat and textured BMP probe

### Community 39 - "Texture"
Cohesion: 0.16
Nodes (10): Texture::fully_transparent(), Texel, alpha, color, Texture, height_, max_mip_side, max_side (+2 more)

### Community 40 - "world_map_autorun.cpp"
Cohesion: 0.06
Nodes (36): AutorunInput, can_run(), configure_hooks(), continue_running(), feet_position(), gameplay_available(), hold_world_map_enter(), InputState (+28 more)

### Community 41 - "redraw_terrain"
Cohesion: 0.15
Nodes (18): exploration_fades(), hud_dimensions(), hud_terrain_radius(), HudFormat, dithered, full_color, layered, square (+10 more)

### Community 42 - "map_installation_fingerprint"
Cohesion: 0.22
Nodes (7): Candidate, cached, geometry, region, map_installation_fingerprint(), TileFingerprint, value

### Community 43 - "Vec3"
Cohesion: 0.29
Nodes (13): span, advance_world_map_route(), world_map_remaining_distance(), world_map_route_distance(), world_map_route_head(), world_map_segment_fraction(), world_map_segment_point(), world_map_walk_arrived() (+5 more)

### Community 44 - "Archive"
Cohesion: 0.16
Nodes (11): HudTilePixels, map_tile_checksum(), Archive, assets_, current_details_, header_, input_, output_ (+3 more)

### Community 45 - "zoom_keys.cpp"
Cohesion: 0.13
Nodes (27): read_exploration_radius(), reset_settings_menu_scroll(), zCMenu, adjust_exploration_radius(), adjust_language(), Binding, default_index, label_item (+19 more)

### Community 46 - "Preview"
Cohesion: 0.08
Nodes (15): Preview::bmp(), Preview::overlay_pixels(), Preview, detail_size, floor_, height_, interior_above_floor, interior_below_floor (+7 more)

### Community 47 - "visited_worlds.hpp"
Cohesion: 0.26
Nodes (7): read(), Registry, write(), read_exploration(), read_value(), write_exploration(), write_value()

### Community 48 - "AtlasDisk"
Cohesion: 0.09
Nodes (18): AtlasDisk, changed_, generation_, mutex_, pending_, result_, stopped_, thread_ (+10 more)

### Community 49 - "preview.cpp"
Cohesion: 0.21
Nodes (7): palette(), edge(), finite(), MapVertex, position, uv, slope_shade()

### Community 50 - "array"
Cohesion: 0.14
Nodes (12): NpcAttitudeScripts, addon_world, attack_state, bandit_armor, current_level, has_bandit_disguise, ignores_armor, ignores_fake_guild (+4 more)

### Community 51 - "InteriorTileCapture"
Cohesion: 0.13
Nodes (12): InteriorTileCapture, bsp_done, capture, keys, models, snapshot, stamp, InteriorMapSnapshot (+4 more)

### Community 52 - "world_map_interior.cpp"
Cohesion: 0.25
Nodes (3): EnclosedFloorSurvey::project_batch(), EnclosedFloorSurvey::rasterize_batch(), WorldMapInterior::WorldMapInterior()

### Community 53 - "TerrainTile"
Cohesion: 0.20
Nodes (10): TerrainTile, arrived, decorations, decorations_arrived, decorations_ready, detail_arrived, detail_ready, detailed_decorations (+2 more)

### Community 54 - "language.cpp"
Cohesion: 0.19
Nodes (9): catalog(), cycle(), display_name(), encode(), field(), identify(), initialize(), refresh() (+1 more)

### Community 55 - "Capture"
Cohesion: 0.11
Nodes (15): Capture, decoded, detailed, faces, flat, forward, frames, leaf_index (+7 more)

### Community 56 - "uint64_t"
Cohesion: 0.13
Nodes (18): cache_portrait(), DetailHeader, assets, checksum, level, revision, version, x (+10 more)

### Community 57 - "TileDiskCache"
Cohesion: 0.13
Nodes (13): DiskTileBatch, read_ms, tiles, take_disk_tiles(), TileDiskCache, changed_, mutex_, pending_ (+5 more)

### Community 58 - "TextureFormat"
Cohesion: 0.14
Nodes (14): TextureFormat, abgr8, argb1555, argb4444, argb8, bgr8, bgra8, dxt1 (+6 more)

### Community 59 - "ItemPlacement"
Cohesion: 0.25
Nodes (5): ItemPlacement, dont_render, hidden, item, y

### Community 60 - "npc_services.hpp"
Cohesion: 0.11
Nodes (35): available(), calls_teaching(), checks_unlearned(), Code, evaluate(), Function, code, constant (+27 more)

### Community 61 - "NpcSearch"
Cohesion: 0.14
Nodes (14): NpcSearch, confirm, dirty, first, hits, length, open, selected (+6 more)

### Community 62 - "OceanCrop"
Cohesion: 0.06
Nodes (26): cropped_level(), Edges, east, north, south, west, OceanCrop, budget (+18 more)

### Community 63 - "MapRect"
Cohesion: 0.04
Nodes (50): ControlsLayout, button, column_gap, input_width, line_height, padding, panel, section_gap (+42 more)

### Community 64 - "engine/exploration.cpp"
Cohesion: 0.15
Nodes (18): CopyToCurrent, current_tiles(), exploration_bands(), exploration_fog_tile(), exploration_revision(), exploration_tiles(), on_copy_to_current(), on_save() (+10 more)

### Community 65 - "Layout"
Cohesion: 0.09
Nodes (15): draw_scrollbar(), Layout, back, back_y, bar_left, bar_width, bottom, count (+7 more)

### Community 66 - "TerrainRequest"
Cohesion: 0.06
Nodes (35): compose_terrain(), compose_terrain_frame(), elapsed_ms(), terrain_mask(), TerrainFrame, capacity, compose_ms, composed (+27 more)

### Community 67 - "WorldInteriorSurvey"
Cohesion: 0.09
Nodes (17): advance_enclosed_geometry(), world_map_interior_epoch(), WorldInteriorSurvey, enclosed, enclosed_geometry_done, epoch, feet, floor_change (+9 more)

### Community 68 - "bsp_capture.cpp"
Cohesion: 0.12
Nodes (19): capture_minimap_frame(), capture_union_bmp_once(), Clock, copy_vector(), end_union_hud_load(), fingerprint_polygon(), InteriorTileCache, is_baked_canopy_backface() (+11 more)

### Community 69 - "MapNpc"
Cohesion: 0.13
Nodes (13): MapNpc, approximate, attitude, can_talk, guild, id, max_hp, name (+5 more)

### Community 70 - "texture_for"
Cohesion: 0.27
Nodes (7): texture_for(), invisible_ocean_helper(), classic_face(), compiled_texture_name(), compiled_world_texture_name(), read_compiled_world_texture(), read_world_texture()

### Community 71 - "world_map_npcs.cpp"
Cohesion: 0.20
Nodes (15): copy_position(), engine_activation_position(), filter_option(), map_npc_marker_fraction(), MapNpc::marker_position(), NpcLocation, routine, spawn (+7 more)

### Community 72 - "HudTiming"
Cohesion: 0.17
Nodes (10): HudTiming, capture, compose, latency, since, texture, Timing, count (+2 more)

### Community 73 - "InteriorOverviewPage"
Cohesion: 0.20
Nodes (10): InteriorOverview, level, pages, revisions, InteriorOverviewPage, dirty, has_floor, next_upload (+2 more)

### Community 74 - "zCTexture"
Cohesion: 0.21
Nodes (16): attach_panel(), pack_argb4444(), prepare_navigation_textures(), rebuild_panel(), upload_arrow(), upload_bezel(), upload_dimming(), upload_preview() (+8 more)

### Community 75 - "InteriorTrace"
Cohesion: 0.14
Nodes (17): begin_plan(), collect_interior_waypoints(), confirm_floor_change(), confirm_mode(), different_floor(), focus_world_interior(), has_roof(), InteriorTrace (+9 more)

### Community 76 - "ItemSearch"
Cohesion: 0.10
Nodes (20): ItemGroup, center, count, index, ItemSearch, categories, counts, dirty (+12 more)

### Community 78 - "npc_navigation.hpp"
Cohesion: 0.40
Nodes (3): npc_marker_position(), npc_route_target_moved(), npc_search_key()

### Community 81 - "world_map_is_open"
Cohesion: 0.17
Nodes (6): HudDimensions, height, texture_size, width, MinimapView, RamView

### Community 82 - "interior_plan.hpp"
Cohesion: 0.17
Nodes (3): InteriorPlan, normalize_cached_background(), interior_overlay_argb()

### Community 83 - "update_world_map"
Cohesion: 0.09
Nodes (39): exploration_visible(), world_map_interior_plan(), add_pin_at(), pause_world_map_autorun(), reset_world_map_autorun(), set_world_map_autorun_input_enabled(), can_open_map(), can_route_to_pin() (+31 more)

### Community 84 - "HudRowFilter"
Cohesion: 0.20
Nodes (9): hud_filter_axis(), hud_filter_pixel(), HudRowFilter, rows, source_rows, TileTap, local, tile (+1 more)

### Community 86 - "CreaturePortrait"
Cohesion: 0.33
Nodes (4): CreaturePortrait, ambiguous, model_asset, pixels

### Community 88 - "Pixels"
Cohesion: 0.11
Nodes (18): CachedPortrait, appearance, has_model, pixels, CreatureAppearance, details, instance, exact_portrait() (+10 more)

### Community 89 - "hud.cpp"
Cohesion: 0.30
Nodes (9): can_draw(), copy_vector(), draw_map(), draw_minimap_hud(), draw_square(), release(), upload(), vertex() (+1 more)

### Community 91 - "ItemKind"
Cohesion: 0.13
Nodes (13): ItemKind, ammo, armor, chest, document, food, jewelry, other (+5 more)

### Community 93 - "Region"
Cohesion: 0.12
Nodes (12): AtlasCapture, capture, models, terrain_done, interior_stamp(), PendingPage, image, region (+4 more)

### Community 94 - "world_map_disk.cpp"
Cohesion: 0.13
Nodes (20): stop_tile_disk_cache(), discard_atlas_disk_work(), discard_visited_atlas(), open_atlas_archive(), open_visited_atlas(), publish_atlas_archive(), read_atlas_detail(), read_atlas_tiles() (+12 more)

### Community 95 - "Command"
Cohesion: 0.17
Nodes (12): Command, detail, details, operation, pixels, read_only, rebuild, requested (+4 more)

### Community 96 - "Row"
Cohesion: 0.18
Nodes (10): Row, control, heading, heading_height, height, label, label_height, start (+2 more)

### Community 97 - "read_pointer"
Cohesion: 0.13
Nodes (24): click_items(), click_map(), click_pins(), destination_custom_pin(), DestinationClick, pin, pixel, tick (+16 more)

### Community 99 - "skin_positions"
Cohesion: 0.25
Nodes (13): MapNpcId, instance, token, find_portrait_npc(), inspect_appearance(), log_portrait_status(), model_asset(), npc_model() (+5 more)

### Community 100 - "interior_map.cpp"
Cohesion: 0.24
Nodes (6): Clock, InteriorPlan, oCNpc, oCWorld, reset_interior_map(), WorldMapInterior

### Community 102 - "settings_menu_scroll.cpp"
Cohesion: 0.30
Nodes (10): cursor_position(), drag_to(), font_height(), keep_selection_visible(), measure(), move_y(), render_settings_menu(), sample_scrollbar_colors() (+2 more)

### Community 103 - "MinimapRouteLayer"
Cohesion: 0.18
Nodes (11): MinimapRouteLayer, coverage, fog_revision, half, offset, pixels, projection, retry (+3 more)

### Community 104 - "plugin.cpp"
Cohesion: 0.21
Nodes (9): oCGame, set_flat_minimap(), first_call(), GameCall, on_change_level(), on_init(), on_load_new(), on_load_save() (+1 more)

### Community 105 - "world_map.cpp"
Cohesion: 0.07
Nodes (51): browse_exploration(), AtlasKey, AtlasView, baseline_level(), clear_interior_tiles(), clear_world_map_tiles(), confirm_pin_dialog(), ControlHelpLine (+43 more)

### Community 106 - "read_tile"
Cohesion: 0.38
Nodes (5): read_tile(), slot_path(), Write, write_tile(), world

### Community 107 - "world_map_portrait.cpp"
Cohesion: 0.25
Nodes (9): renderer_surface_lost(), DetachedModel, has_compiled_visual(), load_detached_npc_model(), release_map_npc_portrait_texture(), reset_map_npc_portraits(), upload_map_npc_portrait(), upload_pixels() (+1 more)

### Community 108 - "WorldMapInteriorTileRequest"
Cohesion: 0.16
Nodes (11): WorldInteriorCapture, bsp_done, capture, models, request, set_world_map_interior_overview(), WorldMapInteriorTileRequest, detail_level (+3 more)

### Community 109 - "Pin"
Cohesion: 0.11
Nodes (19): follow(), NpcLink, session, symbol, unique, Pin, description, floor (+11 more)

### Community 110 - "TileValidation"
Cohesion: 0.18
Nodes (10): TileValidation, active, candidates, leaf_index, poly_index, polygons, read_ms, started (+2 more)

### Community 112 - "ram_overlay.hpp"
Cohesion: 0.31
Nodes (5): RamTiles, bytes, seen, update_ram_overlay(), count_atlas_pixels()

### Community 113 - "PolygonBounds"
Cohesion: 0.11
Nodes (16): InteriorTileEntry, pixels, stamp, InteriorTileStamp, cells, hash, PolygonBounds, max_x (+8 more)

### Community 115 - "TileKey"
Cohesion: 0.17
Nodes (13): needs_union_hud_decorations(), needs_union_hud_detail(), HudTileBounds, first, last, TileKey, x, z (+5 more)

### Community 116 - "time_point"
Cohesion: 0.29
Nodes (4): overlaps_leaf(), prepare_world_interior(), step_tile(), update_interior_tiles()

### Community 117 - "TileValidation"
Cohesion: 0.14
Nodes (8): Entry, position, texture, WorldTextureCache, budget, bytes, order, textures

### Community 118 - "map_npc_services"
Cohesion: 0.32
Nodes (5): Attitude, attitude_to_hero(), map_attitude(), map_npc_services(), valid_ai_variable()

### Community 119 - "texture.cpp"
Cohesion: 0.35
Nodes (7): Byte, expand(), little16(), mix(), rgb565(), unpack(), unpack_block()

### Community 120 - "NpcPortraitTexture"
Cohesion: 0.39
Nodes (6): map_npc_portrait_texture(), NpcPortraitTexture, texture, uv, saved_portrait_texture(), uploaded_portrait()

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

### Community 127 - "world_map"
Cohesion: 0.20
Nodes (8): AtlasDiskOperation, discard, open, publish, read, read_detail, write, write_detail

### Community 130 - "route_stroke.hpp"
Cohesion: 0.17
Nodes (10): clip_route_pixel_to_circle(), round_route(), route_coverage_argb(), route_line_position(), RouteCoverage, core, outline, RouteLinePosition (+2 more)

### Community 131 - "system_path"
Cohesion: 0.25
Nodes (3): system_path(), DllMain(), read_stage()

### Community 132 - "Point"
Cohesion: 0.09
Nodes (39): draw_compass_labels(), draw_hud_quad(), draw_minimap_pins(), draw_navigation_pin(), draw_player_arrow(), draw_square_fallback(), hud_depth(), hud_vertex() (+31 more)

### Community 133 - "skin_positions"
Cohesion: 0.12
Nodes (12): Face, color, points, texture, Portrait, bottom, faces, left (+4 more)

### Community 135 - "Stage"
Cohesion: 0.25
Nodes (8): Stage, AttachOnly, Capture, EndFrame, EndFrameWithoutRender, Hud, Loads, Render

### Community 136 - "ram_counter.cpp"
Cohesion: 0.28
Nodes (3): bettermap_live_bytes(), operator delete(), operator new()

### Community 140 - "map/exploration.hpp"
Cohesion: 0.10
Nodes (20): ExplorationFade, bands, start, tiles, cell_at(), exploration_bit(), exploration_radius_meters(), ExplorationBand (+12 more)

### Community 143 - "TestInstallation"
Cohesion: 0.25
Nodes (5): TestInstallation, root, source, staged, steamapps

### Community 144 - "tile_disk_cache.cpp"
Cohesion: 0.18
Nodes (7): Clock, discard_tile_disk_reads(), staged_volume(), volume_header(), volume_name(), VolumeHeader, WorkshopSources

### Community 147 - "WorldMapRoute"
Cohesion: 0.24
Nodes (7): oCNpc, oCWorld, WorldMapRoute, first_nonwalking_point, npc_target, points, reaches_pin

### Community 149 - "world_map_items.cpp"
Cohesion: 0.18
Nodes (13): dig_site(), dig_site_is_buried(), distance_to(), map_item_exists(), near_waypoint(), on_ground(), read_rewards(), RewardSite (+5 more)

### Community 158 - "TileHeader"
Cohesion: 0.25
Nodes (7): TileHeader, checksum, format_id, geometry, world, x, z

### Community 159 - "InteriorPlanBuilder"
Cohesion: 0.25
Nodes (4): InteriorPlanBuilder, direction_, next_, pending_

### Community 163 - "captures_map"
Cohesion: 0.33
Nodes (5): begin_minimap_load(), end_minimap_load(), captures_map(), configure_hooks(), LoadScope

### Community 166 - "world_map_npcs.hpp"
Cohesion: 0.20
Nodes (4): oCNpc, oCWorld, zCTexture, zCTexture

### Community 167 - "NpcMarker"
Cohesion: 0.29
Nodes (7): hovered_npc_group(), hovered_portrait_key(), NpcMarker, attitude, id, others, point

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

### Community 178 - "LiveMap"
Cohesion: 0.29
Nodes (7): LiveMap, camera, enclosed, id, interior, pyramid, title

### Community 179 - "DecorationCapture"
Cohesion: 0.29
Nodes (7): DecorationCapture, capture, complete, key, models, models_done, pixels

### Community 182 - ".Blit"
Cohesion: 0.18
Nodes (34): bottom_map_button_row(), controls_layout(), draw_checkbox(), draw_controls(), draw_exploration_fog(), draw_interior_button(), draw_item_search(), draw_item_tooltip() (+26 more)

### Community 183 - "Triangle"
Cohesion: 0.29
Nodes (7): Triangle, a, b, c, cursor, first, last

### Community 184 - "Read"
Cohesion: 0.31
Nodes (6): Read, keys, serial, side, world, request_disk_tiles()

### Community 186 - "InventoryBehavior"
Cohesion: 0.50
Nodes (4): InventoryBehavior, hide, keep_position, move_left

### Community 187 - "main"
Cohesion: 0.18
Nodes (21): hud_distance_to_tile(), hud_fade_weight(), hud_filter_radius(), hud_mix_overlay(), hud_mix_rgb(), hud_tile_at(), hud_tile_bounds(), hud_tile_region() (+13 more)

### Community 189 - "skin_positions"
Cohesion: 0.33
Nodes (3): skin_positions(), standing_animation(), standing_bones()

### Community 190 - "tile_disk_cache.hpp"
Cohesion: 0.22
Nodes (7): CachedHudTile, geometry, tile, HudTile, key, pixels, save_disk_tile()

### Community 192 - "FogView"
Cohesion: 0.33
Nodes (5): FogView, fade_time, first, last, revision

### Community 194 - "item_search.hpp"
Cohesion: 0.25
Nodes (5): oCWorld, zCRenderer, zCTexture, item_key(), plant_instance()

### Community 195 - "Run"
Cohesion: 0.40
Nodes (3): Run, argb, count

### Community 196 - "ItemFields"
Cohesion: 0.29
Nodes (6): ItemFields, base, category, description, flags, name

### Community 197 - "map_preview_tests.cpp"
Cohesion: 0.16
Nodes (6): sun_blocker(), sun_blocker_name(), inspect(), Instruction, op, value

### Community 199 - "Language"
Cohesion: 0.33
Nodes (5): Language, code, iso, name, page

### Community 200 - "Sample"
Cohesion: 0.40
Nodes (5): Sample, key, position, queued, y

### Community 217 - "invalidate"
Cohesion: 0.50
Nodes (5): invalidate(), reset_minimap_capture(), clear_minimap_page(), release_minimap_hud(), on_done()

### Community 222 - "hud.hpp"
Cohesion: 0.40
Nodes (4): minimap_is_loading(), oCGame, zCRnd_D3D, on_end_frame()

### Community 233 - "map_script.hpp"
Cohesion: 0.36
Nodes (7): instructions(), item_name(), literal_string(), symbol_at(), classify(), literal(), read_reward()

### Community 234 - "MapNpcAttitude"
Cohesion: 0.40
Nodes (5): MapNpcAttitude, angry, friendly, hostile, neutral

### Community 235 - "NpcDestination"
Cohesion: 0.50
Nodes (4): NpcDestination, id, routed_approximate, routed_position

### Community 236 - "LegacyKey"
Cohesion: 0.67
Nodes (3): LegacyKey, code, name

## Knowledge Gaps
- **803 isolated node(s):** `last_player_reason`, `attack_state`, `ignores_armor`, `ignores_fake_guild`, `current_level` (+798 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1138 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **121 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `InteriorPlan` to `GroundItem`, `EnclosedFloorSurvey`, `skin_positions`, `world_map_route.cpp`, `WorldMapInterior`, `read_union_hud_options`, `hud_layout.cpp`, `WorldMapRoute`, `world_map_items.cpp`, `world_map_autorun.cpp`, `redraw_terrain`, `Vec3`, `preview.cpp`, `world_map_interior.cpp`, `Capture`, `Triangle`, `main`, `OceanCrop`, `engine/exploration.cpp`, `TerrainRequest`, `WorldInteriorSurvey`, `bsp_capture.cpp`, `MapNpc`, `world_map_npcs.cpp`, `Sample`, `zCTexture`, `InteriorTrace`, `npc_navigation.hpp`, `interior_plan.hpp`, `update_world_map`, `hud.cpp`, `read_pointer`, `world_map.cpp`, `NpcDestination`, `WorldMapInteriorTileRequest`, `time_point`?**
  _High betweenness centrality (0.138) - this node is a cross-community bridge._
- **Are the 93 inferred relationships involving `main()` (e.g. with `sun_blocker_name()` and `cropped_level()`) actually correct?**
  _`main()` has 93 INFERRED edges - model-reasoned connections that need verification._
- **What connects `last_player_reason`, `attack_state`, `ignores_armor` to the rest of the system?**
  _803 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `TileModels` be split into smaller, more focused modules?**
  _Cohesion score 0.11764705882352941 - nodes in this community are weakly interconnected._
- **Why does `main()` connect `main` to `route_stroke.hpp`, `Point`, `WorldMapPyramid`, `InteriorPlan`, `map/exploration.hpp`, `hud_layout.cpp`, `InteriorPlanBuilder`, `WorldMapLod`, `Vec3`, `visited_worlds.hpp`, `WorldMapCamera`, `OceanCrop`, `MapRect`, `item_search.hpp`, `map_preview_tests.cpp`, `ItemSearch`, `npc_navigation.hpp`, `interior_plan.hpp`, `HudRowFilter`, `ItemKind`, `TileKey`, `texture.cpp`, `WorldMapTileId`?**
  _High betweenness centrality (0.041) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `log_line()` (e.g. with `begin_union_hud_load()` and `capture_minimap_frame()`) actually correct?**
  _`log_line()` has 59 INFERRED edges - model-reasoned connections that need verification._
- **Should `GroundItem` be split into smaller, more focused modules?**
  _Cohesion score 0.13333333333333333 - nodes in this community are weakly interconnected._