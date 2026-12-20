# Graph Report - Gothic Minimap - union plugin  (2026-12-20)

## Corpus Check
- 96 files · ~151,968 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 10 file(s) not represented in the graph (top: .bat 4, (none) 1, .vm 1)

## Summary
- 2598 nodes · 5897 edges · 244 communities (134 shown, 110 thin omitted)
- Extraction: 90% EXTRACTED · 10% INFERRED · 0% AMBIGUOUS · INFERRED: 594 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `19444992`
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
- FloorTile
- InteriorPlan
- log_line
- ItemPlacement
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
- .submit
- Vec3
- Archive
- zoom_keys.cpp
- Preview
- Pixels
- AtlasDisk
- preview.cpp
- map/exploration.cpp
- InteriorTileCapture
- interior_map.cpp
- InteriorMapSnapshot
- world_map_npcs.cpp
- engine/world_map.hpp
- AtlasTile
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
- DecorationCapture
- .add
- .Blit
- texture_for
- world_map_portrait.cpp
- HudTiming
- .HandleEvent
- union_hud_probe.cpp
- InteriorTileCapture
- ItemSearch
- TileKey
- NpcAttitudeScripts
- interior_plan.hpp
- read_pointer
- HudRowFilter
- FloorTile
- Texel
- Capture
- language.cpp
- redraw_terrain
- Region
- world_map_disk.cpp
- Command
- Row
- ExplorationFogTile
- NpcLocation
- ExplorationFade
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
- .draw_mesh
- ExplorationBand
- time_point
- TileValidation
- upload_world_map_argb
- texture.cpp
- main
- TileLayers
- WorldMapTileId
- ColorSample
- World
- route_stroke.hpp
- map_script.hpp
- Point
- skin_positions
- generate-pin-art.py
- .HandleEvent
- ram_counter.cpp
- ItemFields
- main
- NpcPortraitTexture
- bsp_capture.cpp
- world_map_items.cpp
- TileHeader
- map_npc_services
- render_portrait
- map/world_map.hpp
- FogView
- WorldMapLod
- ItemSource
- BetterMap on Steam Workshop
- WorldMapCamera
- tile_disk_cache.hpp
- cstring
- CreaturePortrait
- .Blit
- Triangle
- item_search.hpp
- WorldMapRoute
- NpcSearch
- MapNpcAttack
- WorldMapInterior
- windows
- tile_disk_cache.cpp
- cstdint
- Sample
- InventoryBehavior
- interior_map.cpp
- ControlHelpLine
- AtlasCapture
- ReleasePrototype
- MapNpcAttitude
- Read
- LegacyKey
- NpcDestination
- ReleaseVisual

## God Nodes (most connected - your core abstractions)
1. `Vec3` - 116 edges
2. `main()` - 100 edges
3. `Point` - 80 edges
4. `log_line()` - 61 edges
5. `update_world_map()` - 53 edges
6. `MapNpc` - 53 edges
7. `span` - 50 edges
8. `MapRect` - 49 edges
9. `TileKey` - 48 edges
10. `Rgb` - 47 edges

## Surprising Connections (you probably didn't know these)
- `main()` --calls--> `world_map_detail_level()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/world_map.hpp
- `main()` --calls--> `interior_overlay_argb()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/world_map_interior.hpp
- `main()` --calls--> `sun_blocker_name()`  [INFERRED]
  tests/map_preview_tests.cpp → src/engine/map_material.hpp
- `main()` --calls--> `hud_filter_pixel()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/hud_tile.hpp
- `main()` --calls--> `hud_filter_radius()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/hud_tile.hpp

## Import Cycles
- None detected.

## Communities (244 total, 110 thin omitted)

### Community 0 - "TileModels"
Cohesion: 0.12
Nodes (17): TileModels, excluded, face, front_facing_canopy, leaf_index, node_index, node_visual_id, prop_base (+9 more)

### Community 1 - "GroundItem"
Cohesion: 0.10
Nodes (14): GroundItem, amount, empty_site, instance, key, kind, locked, meters (+6 more)

### Community 2 - "InteriorTile"
Cohesion: 0.08
Nodes (24): append_npc_combat(), level, InteriorOverviewPage, dirty, has_floor, next_upload, pixels, texture (+16 more)

### Community 3 - "EnclosedFloorSurvey"
Cohesion: 0.07
Nodes (18): Column, first, floors, EnclosedFloorSurvey::take_plan(), EnclosedFloorSurvey, columns_, floor_count_, next_ (+10 more)

### Community 4 - "WorldMapPyramid"
Cohesion: 0.12
Nodes (13): LiveMap, camera, enclosed, id, interior, pyramid, title, world_map_pyramid() (+5 more)

### Community 5 - "world_map_route.cpp"
Cohesion: 0.21
Nodes (17): can_walk_connector(), closest_waypoints(), copy_position(), find_route(), find_world_map_floor_route(), find_world_map_item_route(), find_world_map_npc_route(), find_world_map_route() (+9 more)

### Community 6 - "common.ps1"
Cohesion: 0.14
Nodes (11): Get-GameCandidates(), Get-RegistryValue(), Get-SteamLibraries(), Invoke-Tool(), Publish-StagedFile(), Resolve-GameRoot(), Test-UnionGame(), Assert-NoOtherMapPlugin() (+3 more)

### Community 7 - "FloorTile"
Cohesion: 0.22
Nodes (9): FloorTile, current, detail, detail_arrived, detail_ready, previous, previous_detail, previous_detail_arrived (+1 more)

### Community 8 - "InteriorPlan"
Cohesion: 0.08
Nodes (16): InteriorPlan, center_, default_reach, floors_, grid_center_, half_, InteriorPlan::InteriorPlan(), max_step (+8 more)

### Community 9 - "log_line"
Cohesion: 0.08
Nodes (32): log_line(), begin_union_hud_load(), end_union_hud_load(), update_union_hud_probe(), begin_exploration_save_load(), update_exploration(), Trace, after (+24 more)

### Community 10 - "ItemPlacement"
Cohesion: 0.25
Nodes (5): ItemPlacement, dont_render, hidden, item, y

### Community 11 - "world_map.cpp"
Cohesion: 0.08
Nodes (55): browse_exploration(), world_map_interior_plan(), AtlasKey, reset_world_map_autorun(), set_world_map_autorun_input_enabled(), baseline_level(), can_open_map(), can_route_to_pin() (+47 more)

### Community 12 - "Gothic Minimap"
Cohesion: 0.13
Nodes (11): Compatibility diagnostics, Geometry proof, Standalone geometry proof, Floor-aware local maps, Technical implementation plan, BSP leaf and polygon collections, Engine research, Win32 build and CTest evidence (+3 more)

### Community 13 - "hud_layout.cpp"
Cohesion: 0.08
Nodes (40): arrow_screen_size(), argb(), arrow_at(), arrow_pixel(), arrow_texture_pixel(), bezel_at(), bezel_pixel(), destination_pin_at() (+32 more)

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
Nodes (17): advance_enclosed_geometry(), world_map_interior_epoch(), WorldInteriorSurvey, enclosed, enclosed_geometry_done, epoch, feet, floor_change (+9 more)

### Community 40 - "world_map_autorun.cpp"
Cohesion: 0.06
Nodes (36): AutorunInput, can_run(), configure_hooks(), continue_running(), feet_position(), gameplay_available(), hold_world_map_enter(), InputState (+28 more)

### Community 41 - "MapNpc"
Cohesion: 0.07
Nodes (25): MapNpc, approximate, attacks, attitude, base_damage, can_talk, dexterity, guild (+17 more)

### Community 42 - ".submit"
Cohesion: 0.36
Nodes (6): publish_atlas_archive(), read_atlas_detail(), read_atlas_tiles(), read_visited_details(), read_visited_tiles(), stream_visited_map()

### Community 43 - "Vec3"
Cohesion: 0.29
Nodes (13): span, advance_world_map_route(), world_map_remaining_distance(), world_map_route_distance(), world_map_route_head(), world_map_segment_fraction(), world_map_segment_point(), world_map_walk_arrived() (+5 more)

### Community 44 - "Archive"
Cohesion: 0.13
Nodes (12): HudTilePixels, Archive, assets_, current_details_, header_, input_, output_, path_ (+4 more)

### Community 45 - "zoom_keys.cpp"
Cohesion: 0.13
Nodes (27): read_exploration_radius(), reset_settings_menu_scroll(), zCMenu, adjust_exploration_radius(), adjust_language(), Binding, default_index, label_item (+19 more)

### Community 46 - "Preview"
Cohesion: 0.09
Nodes (15): Preview::bmp(), Preview::overlay_pixels(), Preview, detail_size, floor_, height_, interior_above_floor, interior_below_floor (+7 more)

### Community 47 - "Pixels"
Cohesion: 0.23
Nodes (8): exact_portrait(), map_npc_portrait_key(), Pixels, argb, end_column, first_column, key, portrait_pixels()

### Community 48 - "AtlasDisk"
Cohesion: 0.09
Nodes (19): mutex, AtlasDisk, changed_, generation_, mutex_, pending_, result_, stopped_ (+11 more)

### Community 49 - "preview.cpp"
Cohesion: 0.21
Nodes (7): palette(), edge(), finite(), MapVertex, position, uv, slope_shade()

### Community 50 - "map/exploration.cpp"
Cohesion: 0.29
Nodes (6): cell_at(), ExplorationProgress, read_exploration(), read_value(), write_exploration(), write_value()

### Community 51 - "InteriorTileCapture"
Cohesion: 0.13
Nodes (12): interior_stamp(), InteriorTileEntry, pixels, stamp, InteriorTileStamp, cells, hash, PolygonStamp (+4 more)

### Community 52 - "interior_map.cpp"
Cohesion: 0.13
Nodes (21): begin_plan(), collect_interior_waypoints(), confirm_floor_change(), confirm_mode(), different_floor(), focus_world_interior(), has_roof(), InteriorTrace (+13 more)

### Community 53 - "InteriorMapSnapshot"
Cohesion: 0.18
Nodes (9): InteriorMapSnapshot, active, complete, layer, plan, InteriorPlan, oCNpc, oCWorld (+1 more)

### Community 54 - "world_map_npcs.cpp"
Cohesion: 0.20
Nodes (15): Attitude, attitude_to_hero(), copy_position(), engine_activation_position(), filter_option(), map_attitude(), map_npc_marker_fraction(), read_attitude_scripts() (+7 more)

### Community 55 - "engine/world_map.hpp"
Cohesion: 0.12
Nodes (13): oCWorld, WorldMapNavigation, custom_pin, destination, npc, remaining, route_head, route_revision (+5 more)

### Community 56 - "AtlasTile"
Cohesion: 0.29
Nodes (7): AtlasTile, fade_start, last_seen, pixels, retry_upload, texture, fading()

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
Cohesion: 0.12
Nodes (22): configure_hooks(), CopyToCurrent, current_tiles(), exploration_fog_tile(), exploration_tiles(), install_exploration_hooks(), on_copy_to_current(), on_save() (+14 more)

### Community 65 - "Layout"
Cohesion: 0.09
Nodes (15): draw_scrollbar(), Layout, back, back_y, bar_left, bar_width, bottom, count (+7 more)

### Community 66 - "TerrainRequest"
Cohesion: 0.06
Nodes (34): compose_terrain(), compose_terrain_frame(), elapsed_ms(), terrain_mask(), TerrainFrame, capacity, compose_ms, composed (+26 more)

### Community 67 - "DecorationCapture"
Cohesion: 0.29
Nodes (7): DecorationCapture, capture, complete, key, models, models_done, pixels

### Community 68 - ".add"
Cohesion: 0.24
Nodes (8): fingerprint_polygon(), is_baked_canopy_backface(), map_polygon(), PolygonSurface, bounds, have_uv, points, read_polygon_surface()

### Community 69 - ".Blit"
Cohesion: 0.18
Nodes (18): exploration_visible(), draw_compass_labels(), draw_minimap_pins(), hud_depth(), dial, add_pin_at(), destination_pin_contains(), marker_at() (+10 more)

### Community 70 - "texture_for"
Cohesion: 0.15
Nodes (13): texture_for(), invisible_ocean_helper(), classic_face(), compiled_texture_name(), compiled_world_texture_name(), read_compiled_world_texture(), read_world_texture(), Texture (+5 more)

### Community 71 - "world_map_portrait.cpp"
Cohesion: 0.31
Nodes (8): DetachedModel, has_compiled_visual(), load_detached_npc_model(), release_map_npc_portrait_texture(), reset_map_npc_portraits(), upload_map_npc_portrait(), upload_pixels(), upload_saved_portrait()

### Community 72 - "HudTiming"
Cohesion: 0.17
Nodes (10): HudTiming, capture, compose, latency, since, texture, Timing, count (+2 more)

### Community 73 - ".HandleEvent"
Cohesion: 0.29
Nodes (6): AtlasView, confirm_pin_dialog(), move_item_selection(), toggle_npc_search(), type_map_key(), type_npc_search_key()

### Community 74 - "union_hud_probe.cpp"
Cohesion: 0.13
Nodes (13): clear_zoom_notice(), Clock, draw_navigation_pin(), hud_x(), InteriorTilePixels, InteriorTileSet, navigation_pin_size(), needs_union_hud_floor_detail() (+5 more)

### Community 75 - "InteriorTileCapture"
Cohesion: 0.20
Nodes (8): draw_model_surface(), InteriorTileCapture, bsp_done, capture, keys, models, snapshot, stamp

### Community 76 - "ItemSearch"
Cohesion: 0.10
Nodes (20): ItemGroup, center, count, index, ItemSearch, categories, counts, dirty (+12 more)

### Community 78 - "TileKey"
Cohesion: 0.16
Nodes (13): needs_union_hud_decorations(), needs_union_hud_detail(), HudTileBounds, first, last, TileKey, x, z (+5 more)

### Community 81 - "NpcAttitudeScripts"
Cohesion: 0.15
Nodes (12): NpcAttitudeScripts, addon_world, attack_state, bandit_armor, current_level, has_bandit_disguise, ignores_armor, ignores_fake_guild (+4 more)

### Community 82 - "interior_plan.hpp"
Cohesion: 0.17
Nodes (3): InteriorPlan, normalize_cached_background(), interior_overlay_argb()

### Community 83 - "read_pointer"
Cohesion: 0.18
Nodes (14): click_pins(), destination_custom_pin(), DestinationClick, pin, pixel, tick, draw_custom_pins(), pin_at() (+6 more)

### Community 84 - "HudRowFilter"
Cohesion: 0.21
Nodes (8): hud_filter_pixel(), HudRowFilter, rows, source_rows, TileTap, local, tile, weight

### Community 85 - "FloorTile"
Cohesion: 0.17
Nodes (12): DecorationTilePixels, set_union_hud_decorations(), TerrainTile, arrived, decorations, decorations_arrived, decorations_ready, detail_arrived (+4 more)

### Community 86 - "Texel"
Cohesion: 0.29
Nodes (4): Texture::fully_transparent(), Texel, alpha, color

### Community 88 - "Capture"
Cohesion: 0.08
Nodes (25): Capture, decoded, detailed, faces, flat, forward, frames, leaf_index (+17 more)

### Community 89 - "language.cpp"
Cohesion: 0.13
Nodes (14): catalog(), cycle(), display_name(), encode(), field(), identify(), initialize(), Language (+6 more)

### Community 91 - "redraw_terrain"
Cohesion: 0.12
Nodes (29): exploration_enabled(), exploration_revision(), renderer_surface_lost(), floor_at_time(), hud_dimensions(), hud_terrain_radius(), prepare_navigation_route(), read_union_hud_options() (+21 more)

### Community 93 - "Region"
Cohesion: 0.16
Nodes (10): overlaps_leaf(), PolygonBounds, max_x, max_z, min_x, min_z, Region, radius (+2 more)

### Community 94 - "world_map_disk.cpp"
Cohesion: 0.13
Nodes (22): cache_portrait(), DetailHeader, assets, checksum, level, revision, version, x (+14 more)

### Community 95 - "Command"
Cohesion: 0.10
Nodes (20): AtlasDiskOperation, discard, open, publish, read, read_detail, write, write_detail (+12 more)

### Community 96 - "Row"
Cohesion: 0.18
Nodes (10): Row, control, heading, heading_height, height, label, label_height, start (+2 more)

### Community 97 - "ExplorationFogTile"
Cohesion: 0.16
Nodes (8): FogTexture, fog, ready, texture, ExplorationFogTile::has_feather(), ExplorationFogTile, side, weights

### Community 99 - "NpcLocation"
Cohesion: 0.50
Nodes (3): NpcLocation, routine, spawn

### Community 100 - "ExplorationFade"
Cohesion: 0.20
Nodes (5): exploration_fades(), ExplorationFade, bands, start, tiles

### Community 102 - "settings_menu_scroll.cpp"
Cohesion: 0.30
Nodes (10): cursor_position(), drag_to(), font_height(), keep_selection_visible(), measure(), move_y(), render_settings_menu(), sample_scrollbar_colors() (+2 more)

### Community 103 - "MinimapRouteLayer"
Cohesion: 0.15
Nodes (11): MinimapRouteLayer, coverage, fog_revision, half, offset, pixels, projection, retry (+3 more)

### Community 104 - "plugin.cpp"
Cohesion: 0.05
Nodes (45): begin_minimap_load(), end_minimap_load(), invalidate(), minimap_is_loading(), oCGame, reset_minimap_capture(), set_flat_minimap(), can_draw() (+37 more)

### Community 105 - "redraw_terrain"
Cohesion: 0.15
Nodes (17): attach_panel(), HudDimensions, height, texture_size, width, HudFormat, dithered, full_color (+9 more)

### Community 106 - "CachedPortrait"
Cohesion: 0.18
Nodes (10): CachedPortrait, appearance, has_model, pixels, CreatureAppearance, details, instance, PortraitAppearance (+2 more)

### Community 107 - "TileDiskCache"
Cohesion: 0.11
Nodes (14): discard_tile_disk_reads(), DiskTileBatch, read_ms, tiles, take_disk_tiles(), TileDiskCache, changed_, mutex_ (+6 more)

### Community 108 - "world_map_npcs.hpp"
Cohesion: 0.13
Nodes (10): MapNpcService, kind, label, MapNpcServiceKind, trade, training, oCNpc, oCWorld (+2 more)

### Community 109 - "Pin"
Cohesion: 0.11
Nodes (19): follow(), NpcLink, session, symbol, unique, Pin, description, floor (+11 more)

### Community 110 - "TileValidation"
Cohesion: 0.17
Nodes (10): TileValidation, active, candidates, leaf_index, poly_index, polygons, read_ms, started (+2 more)

### Community 112 - "ram_overlay.hpp"
Cohesion: 0.31
Nodes (5): RamTiles, bytes, seen, update_ram_overlay(), count_atlas_pixels()

### Community 115 - "ExplorationBand"
Cohesion: 0.20
Nodes (8): exploration_bands(), ExplorationBand, bottom, spans, top, ExplorationSpan, left, right

### Community 116 - "time_point"
Cohesion: 0.30
Nodes (4): overlaps(), prepare_world_interior(), step_tile(), update_interior_tiles()

### Community 117 - "TileValidation"
Cohesion: 0.15
Nodes (8): Entry, position, texture, WorldTextureCache, budget, bytes, order, textures

### Community 118 - "upload_world_map_argb"
Cohesion: 0.09
Nodes (33): pack_argb4444(), prepare_navigation_textures(), upload_world_map_argb(), clear_interior_tiles(), clear_world_map_tiles(), draw_interior_atlas(), for_display_route_segment(), interior_overlay_available() (+25 more)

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
Cohesion: 0.13
Nodes (12): AtlasSchedule, leaves_, ready_, remaining_, AtlasWork, cost_, finished_, total_ (+4 more)

### Community 125 - "ColorSample"
Cohesion: 0.17
Nodes (9): ColorSample, b, g, r, weight, ScrollbarColors, edge, thumb (+1 more)

### Community 126 - "World"
Cohesion: 0.15
Nodes (13): read(), Registry, snapshot(), World, bounds, center, extra_levels, level (+5 more)

### Community 130 - "route_stroke.hpp"
Cohesion: 0.15
Nodes (12): clip_route_pixel_to_circle(), rasterize_route_segment(), round_route(), route_coverage_argb(), route_line_position(), RouteCoverage, core, outline (+4 more)

### Community 131 - "map_script.hpp"
Cohesion: 0.36
Nodes (7): instructions(), item_name(), literal_string(), symbol_at(), classify(), literal(), read_reward()

### Community 132 - "Point"
Cohesion: 0.09
Nodes (35): draw_hud_quad(), draw_player_arrow(), draw_square_fallback(), hud_vertex(), diamond(), draw_arrow(), draw_destination_pin(), draw_pin_icon() (+27 more)

### Community 133 - "skin_positions"
Cohesion: 0.12
Nodes (12): Face, color, points, texture, Portrait, bottom, faces, left (+4 more)

### Community 136 - "ram_counter.cpp"
Cohesion: 0.28
Nodes (3): bettermap_live_bytes(), operator delete(), operator new()

### Community 140 - "ItemFields"
Cohesion: 0.29
Nodes (6): ItemFields, base, category, description, flags, name

### Community 143 - "main"
Cohesion: 0.13
Nodes (13): stop_tile_disk_cache(), stop_atlas_disk(), await_atlas(), check(), main(), restore(), system_path(), TestInstallation (+5 more)

### Community 144 - "NpcPortraitTexture"
Cohesion: 0.39
Nodes (6): map_npc_portrait_texture(), NpcPortraitTexture, texture, uv, saved_portrait_texture(), uploaded_portrait()

### Community 147 - "bsp_capture.cpp"
Cohesion: 0.26
Nodes (9): capture_minimap_frame(), capture_union_bmp_once(), Clock, copy_vector(), InteriorTileCache, step(), update(), write_preview() (+1 more)

### Community 149 - "world_map_items.cpp"
Cohesion: 0.20
Nodes (13): dig_site(), dig_site_is_buried(), distance_to(), map_item_exists(), near_waypoint(), on_ground(), read_rewards(), RewardSite (+5 more)

### Community 158 - "TileHeader"
Cohesion: 0.29
Nodes (7): TileHeader, checksum, format_id, geometry, world, x, z

### Community 159 - "map_npc_services"
Cohesion: 0.15
Nodes (11): CombatScriptInfo, has_immunity_marker, piercing_protection, rune_damage_labels, separate_melee_protection, stock_wind_fist, map_npc_services(), read_combat_script_info() (+3 more)

### Community 163 - "render_portrait"
Cohesion: 0.31
Nodes (5): render_portrait(), skin_positions(), skin_texture_state(), standing_animation(), standing_bones()

### Community 166 - "map/world_map.hpp"
Cohesion: 0.36
Nodes (7): world_map_detail_level(), world_map_has_sharper_coverage(), world_map_max_zoom(), world_map_tile_at(), world_map_tile_overlaps(), world_map_tile_region(), world_map_tile_side()

### Community 167 - "FogView"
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
Nodes (7): for_visible_tiles(), WorldMapCamera, bounds, center, opening_focus, viewport, zoom

### Community 178 - "tile_disk_cache.hpp"
Cohesion: 0.12
Nodes (13): Candidate, cached, geometry, region, CachedHudTile, geometry, tile, HudTile (+5 more)

### Community 179 - "cstring"
Cohesion: 0.33
Nodes (4): inspect(), Instruction, op, value

### Community 180 - "CreaturePortrait"
Cohesion: 0.33
Nodes (4): CreaturePortrait, ambiguous, model_asset, pixels

### Community 182 - ".Blit"
Cohesion: 0.17
Nodes (35): bottom_map_button_row(), center_of(), controls_layout(), cursor_position(), draw_checkbox(), draw_controls(), draw_exploration_fog(), draw_interior_button() (+27 more)

### Community 183 - "Triangle"
Cohesion: 0.29
Nodes (7): Triangle, a, b, c, cursor, first, last

### Community 184 - "item_search.hpp"
Cohesion: 0.36
Nodes (3): oCWorld, zCRenderer, zCTexture

### Community 186 - "WorldMapRoute"
Cohesion: 0.24
Nodes (7): oCNpc, oCWorld, WorldMapRoute, first_nonwalking_point, npc_target, points, reaches_pin

### Community 188 - "NpcSearch"
Cohesion: 0.14
Nodes (14): NpcSearch, confirm, dirty, first, hits, length, open, selected (+6 more)

### Community 190 - "MapNpcAttack"
Cohesion: 0.20
Nodes (9): MapNpcAttack, base_spell_damage, damage, name, spell_levels, MapNpcDamage, by_type, total (+1 more)

### Community 191 - "WorldMapInterior"
Cohesion: 0.12
Nodes (8): EnclosedFloorSurvey::project_batch(), EnclosedFloorSurvey::rasterize_batch(), WorldMapInterior::WorldMapInterior(), WorldMapInterior, columns_, direction_, next_, pending_

### Community 192 - "windows"
Cohesion: 0.12
Nodes (3): system_path(), migrate_cache_directory(), DllMain()

### Community 194 - "tile_disk_cache.cpp"
Cohesion: 0.21
Nodes (11): Clock, map_tile_checksum(), read_tile(), slot_path(), staged_volume(), volume_header(), volume_name(), VolumeHeader (+3 more)

### Community 195 - "cstdint"
Cohesion: 0.33
Nodes (3): Run, argb, count

### Community 196 - "Sample"
Cohesion: 0.40
Nodes (5): Sample, key, position, queued, y

### Community 197 - "InventoryBehavior"
Cohesion: 0.50
Nodes (4): InventoryBehavior, hide, keep_position, move_left

### Community 199 - "interior_map.cpp"
Cohesion: 0.18
Nodes (5): Clock, reset_interior_map(), npc_marker_position(), npc_route_target_moved(), npc_search_key()

### Community 200 - "ControlHelpLine"
Cohesion: 0.67
Nodes (3): ControlHelpLine, action, input

### Community 203 - "AtlasCapture"
Cohesion: 0.40
Nodes (4): AtlasCapture, capture, models, terrain_done

### Community 232 - "MapNpcAttitude"
Cohesion: 0.40
Nodes (5): MapNpcAttitude, angry, friendly, hostile, neutral

### Community 233 - "Read"
Cohesion: 0.25
Nodes (7): Read, keys, serial, side, world, request_disk_tiles(), save_disk_tile()

### Community 236 - "LegacyKey"
Cohesion: 0.67
Nodes (3): LegacyKey, code, name

### Community 237 - "NpcDestination"
Cohesion: 0.50
Nodes (4): NpcDestination, id, routed_approximate, routed_position

## Knowledge Gaps
- **837 isolated node(s):** `pixels`, `texture`, `last_seen`, `retry_upload`, `fade_start` (+832 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1156 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **110 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `interior_map.cpp` to `GroundItem`, `EnclosedFloorSurvey`, `skin_positions`, `world_map_route.cpp`, `InteriorPlan`, `log_line`, `world_map.cpp`, `hud_layout.cpp`, `bsp_capture.cpp`, `world_map_items.cpp`, `WorldInteriorSurvey`, `world_map_autorun.cpp`, `MapNpc`, `Vec3`, `preview.cpp`, `world_map_npcs.cpp`, `Triangle`, `WorldMapRoute`, `OceanCrop`, `WorldMapInterior`, `TerrainRequest`, `Sample`, `interior_map.cpp`, `interior_plan.hpp`, `Capture`, `redraw_terrain`, `NpcLocation`, `plugin.cpp`, `redraw_terrain`, `NpcDestination`, `time_point`, `upload_world_map_argb`, `main`?**
  _High betweenness centrality (0.123) - this node is a cross-community bridge._
- **Are the 93 inferred relationships involving `main()` (e.g. with `sun_blocker_name()` and `cropped_level()`) actually correct?**
  _`main()` has 93 INFERRED edges - model-reasoned connections that need verification._
- **What connects `pixels`, `texture`, `last_seen` to the rest of the system?**
  _837 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `TileModels` be split into smaller, more focused modules?**
  _Cohesion score 0.11764705882352941 - nodes in this community are weakly interconnected._
- **Why does `Point` connect `Point` to `GroundItem`, `InteriorTile`, `route_stroke.hpp`, `world_map_route.cpp`, `world_map.cpp`, `hud_layout.cpp`, `WorldMapCamera`, `preview.cpp`, `.Blit`, `engine/world_map.hpp`, `MapRect`, `.Blit`, `union_hud_probe.cpp`, `ItemSearch`, `interior_plan.hpp`, `read_pointer`, `MinimapRouteLayer`, `plugin.cpp`, `Pin`, `WorldMapTileId`, `World`?**
  _High betweenness centrality (0.044) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `log_line()` (e.g. with `begin_union_hud_load()` and `capture_minimap_frame()`) actually correct?**
  _`log_line()` has 59 INFERRED edges - model-reasoned connections that need verification._
- **Should `GroundItem` be split into smaller, more focused modules?**
  _Cohesion score 0.1038961038961039 - nodes in this community are weakly interconnected._