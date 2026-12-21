# Graph Report - Gothic Minimap - union plugin  (2026-12-22)

## Corpus Check
- 96 files · ~154,094 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 10 file(s) not represented in the graph (top: .bat 4, (none) 1, .vm 1)

## Summary
- 2653 nodes · 5996 edges · 244 communities (129 shown, 115 thin omitted)
- Extraction: 90% EXTRACTED · 10% INFERRED · 0% AMBIGUOUS · INFERRED: 598 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `687281ea`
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
- .HandleEvent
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
- engine/world_map.hpp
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
- AtlasTile
- FogView
- ItemSource
- HudRotation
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
- map/exploration.cpp
- TileDiskCache
- world_map_npcs.hpp
- Pin
- ExplorationFade
- ram_overlay.hpp
- .Blit
- TileValidation
- time_point
- Texture
- .project_sample
- WorldMapInteriorTileRequest
- main
- TileLayers
- map_preview_tests.cpp
- ColorSample
- ItemPlacement
- item_search.hpp
- route_stroke.hpp
- Point
- skin_positions
- generate-pin-art.py
- ram_counter.cpp
- CombatScriptInfo
- TestInstallation
- NpcPortraitTexture
- Binding
- world_map_items.cpp
- TileHeader
- InteriorTileCapture
- windows
- FloorTile
- WorldMapLod
- Stage
- BetterMap on Steam Workshop
- WorldMapCamera
- DecorationCapture
- CreaturePortrait
- .Blit
- Triangle
- Sample
- NpcSearch
- DllMain
- WorldMapInterior
- sample_npc_combat
- tile_disk_cache.cpp
- world_map_portrait.cpp
- LegacyKey
- NpcMarker
- TextSource
- Instruction
- world_map_portrait.cpp
- CachedHudTile
- DllMain
- NpcDestination
- NpcSearchHit
- ControlHelpLine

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
- `main()` --calls--> `plant_instance()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/item_search.hpp
- `restore()` --calls--> `request_disk_tiles()`  [INFERRED]
  tests/tile_disk_cache_tests.cpp → src/engine/tile_disk_cache.cpp
- `restore()` --calls--> `take_disk_tiles()`  [INFERRED]
  tests/tile_disk_cache_tests.cpp → src/engine/tile_disk_cache.cpp
- `main()` --calls--> `npc_marker_position()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/npc_navigation.hpp
- `main()` --calls--> `npc_route_target_moved()`  [INFERRED]
  tests/map_preview_tests.cpp → src/map/npc_navigation.hpp

## Import Cycles
- None detected.

## Communities (244 total, 115 thin omitted)

### Community 0 - "TileModels"
Cohesion: 0.12
Nodes (17): TileModels, excluded, face, front_facing_canopy, leaf_index, node_index, node_visual_id, prop_base (+9 more)

### Community 1 - "GroundItem"
Cohesion: 0.13
Nodes (12): GroundItem, amount, empty_site, instance, key, kind, locked, meters (+4 more)

### Community 2 - "World"
Cohesion: 0.11
Nodes (18): read(), Registry, snapshot(), World, bounds, center, extra_levels, level (+10 more)

### Community 3 - "EnclosedFloorSurvey"
Cohesion: 0.08
Nodes (15): EnclosedFloorSurvey::take_plan(), EnclosedFloorSurvey, columns_, floor_count_, next_, next_column_, origin_, pending_ (+7 more)

### Community 4 - "WorldMapPyramid"
Cohesion: 0.12
Nodes (13): LiveMap, camera, enclosed, id, interior, pyramid, title, world_map_pyramid() (+5 more)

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
Nodes (22): log_line(), system_path(), begin_union_hud_load(), end_union_hud_load(), begin_exploration_save_load(), read_stage(), Trace, after (+14 more)

### Community 10 - "WorldInteriorSurvey"
Cohesion: 0.10
Nodes (17): world_map_interior_epoch(), WorldInteriorSurvey, enclosed, enclosed_geometry_done, epoch, feet, floor_change, focused_floor (+9 more)

### Community 11 - ".HandleEvent"
Cohesion: 0.29
Nodes (6): AtlasView, confirm_pin_dialog(), move_item_selection(), toggle_npc_search(), type_map_key(), type_npc_search_key()

### Community 12 - "Gothic Minimap"
Cohesion: 0.13
Nodes (11): Compatibility diagnostics, Geometry proof, Standalone geometry proof, Floor-aware local maps, Technical implementation plan, BSP leaf and polygon collections, Engine research, Win32 build and CTest evidence (+3 more)

### Community 13 - "hud_layout.cpp"
Cohesion: 0.11
Nodes (30): arrow_screen_size(), argb(), arrow_at(), arrow_pixel(), arrow_texture_pixel(), bezel_at(), bezel_pixel(), destination_pin_at() (+22 more)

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
Cohesion: 0.07
Nodes (26): MapNpc, approximate, attacks, attitude, base_damage, can_talk, dexterity, guild (+18 more)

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
Cohesion: 0.19
Nodes (19): read_exploration_radius(), reset_settings_menu_scroll(), zCMenu, adjust_exploration_radius(), adjust_language(), check_activation_key_released(), consume_menu_key(), is_keyboard_key() (+11 more)

### Community 46 - "Preview"
Cohesion: 0.07
Nodes (24): PendingPage, image, region, Preview::bmp(), Preview::overlay_pixels(), edge(), finite(), MapVertex (+16 more)

### Community 47 - "InteriorMapSnapshot"
Cohesion: 0.18
Nodes (9): InteriorMapSnapshot, active, complete, layer, plan, InteriorPlan, oCNpc, oCWorld (+1 more)

### Community 48 - "AtlasDisk"
Cohesion: 0.09
Nodes (18): AtlasDisk, changed_, generation_, mutex_, pending_, result_, stopped_, thread_ (+10 more)

### Community 50 - "hud.cpp"
Cohesion: 0.21
Nodes (13): can_draw(), clear_minimap_page(), copy_vector(), draw_map(), draw_minimap_hud(), draw_square(), oCGame, release() (+5 more)

### Community 51 - "upload_world_map_argb"
Cohesion: 0.20
Nodes (15): attach_panel(), pack_argb4444(), rebuild_panel(), upload_arrow(), upload_bezel(), upload_dimming(), upload_preview(), upload_surface() (+7 more)

### Community 52 - "Vec3"
Cohesion: 0.14
Nodes (19): advance_enclosed_geometry(), begin_plan(), Clock, collect_interior_waypoints(), confirm_floor_change(), confirm_mode(), different_floor(), focus_world_interior() (+11 more)

### Community 53 - "Run"
Cohesion: 0.40
Nodes (3): Run, argb, count

### Community 54 - "world_map_npcs.cpp"
Cohesion: 0.17
Nodes (20): Attitude, attitude_to_hero(), copy_position(), engine_activation_position(), filter_option(), map_attitude(), map_npc_services(), NpcLocation (+12 more)

### Community 55 - "engine/world_map.hpp"
Cohesion: 0.12
Nodes (13): oCWorld, WorldMapNavigation, custom_pin, destination, npc, remaining, route_head, route_revision (+5 more)

### Community 56 - "world_map.cpp"
Cohesion: 0.08
Nodes (56): browse_exploration(), world_map_interior_plan(), AtlasKey, baseline_level(), clear_interior_tiles(), clear_world_map_tiles(), close_world_map(), detail_level() (+48 more)

### Community 57 - "map_installation_fingerprint"
Cohesion: 0.21
Nodes (7): Candidate, cached, geometry, region, slot_path(), TileFingerprint, value

### Community 58 - "Capture"
Cohesion: 0.09
Nodes (16): Capture, decoded, detailed, faces, flat, forward, frames, leaf_index (+8 more)

### Community 59 - "ItemKind"
Cohesion: 0.13
Nodes (13): ItemKind, ammo, armor, chest, document, food, jewelry, other (+5 more)

### Community 60 - "npc_services.hpp"
Cohesion: 0.22
Nodes (22): available(), calls_teaching(), checks_unlearned(), Code, evaluate(), evaluate_guard(), Function, code (+14 more)

### Community 61 - "MapNpcId"
Cohesion: 0.25
Nodes (13): MapNpcId, instance, token, find_portrait_npc(), inspect_appearance(), log_portrait_status(), model_asset(), npc_model() (+5 more)

### Community 62 - "OceanCrop"
Cohesion: 0.07
Nodes (26): cropped_level(), Edges, east, north, south, west, OceanCrop, budget (+18 more)

### Community 63 - "MapRect"
Cohesion: 0.04
Nodes (51): ControlsLayout, button, column_gap, input_width, line_height, padding, panel, section_gap (+43 more)

### Community 64 - "engine/exploration.cpp"
Cohesion: 0.11
Nodes (24): configure_hooks(), CopyToCurrent, current_tiles(), exploration_bands(), exploration_fog_tile(), exploration_tiles(), install_exploration_hooks(), on_copy_to_current() (+16 more)

### Community 65 - "settings_menu_scroll.cpp"
Cohesion: 0.30
Nodes (10): cursor_position(), drag_to(), font_height(), keep_selection_visible(), measure(), move_y(), render_settings_menu(), sample_scrollbar_colors() (+2 more)

### Community 66 - "TerrainRequest"
Cohesion: 0.06
Nodes (35): compose_terrain(), compose_terrain_frame(), elapsed_ms(), terrain_mask(), TerrainFrame, capacity, compose_ms, composed (+27 more)

### Community 67 - "Region"
Cohesion: 0.15
Nodes (9): AtlasCapture, capture, models, terrain_done, interior_stamp(), Region, radius, x (+1 more)

### Community 68 - "PolygonSurface"
Cohesion: 0.18
Nodes (11): fingerprint_polygon(), is_baked_canopy_backface(), map_polygon(), PolygonSurface, bounds, have_uv, points, read_polygon_surface() (+3 more)

### Community 69 - "update_world_map"
Cohesion: 0.10
Nodes (41): exploration_visible(), add_pin_at(), reset_world_map_autorun(), set_world_map_autorun_input_enabled(), can_open_map(), can_route_to_pin(), choose_search_result(), click_items() (+33 more)

### Community 70 - "texture_for"
Cohesion: 0.23
Nodes (7): invisible_ocean_helper(), classic_face(), portrait_texture(), compiled_texture_name(), compiled_world_texture_name(), read_compiled_world_texture(), read_world_texture()

### Community 71 - "HudDimensions"
Cohesion: 0.15
Nodes (7): HudDimensions, height, texture_size, width, MinimapView, RamView, world_map_is_open()

### Community 72 - "HudTiming"
Cohesion: 0.17
Nodes (10): HudTiming, capture, compose, latency, since, texture, Timing, count (+2 more)

### Community 73 - "visits::import_save_worlds"
Cohesion: 0.20
Nodes (9): append_npc_combat(), center_of(), level, mounted_geometry(), npc_damage_label(), NpcTooltipLine, indent, text (+1 more)

### Community 74 - "unordered_map"
Cohesion: 0.12
Nodes (13): GeneratedLabel, output, title, Label, needs_skill, text, Lessons, choices (+5 more)

### Community 75 - "union_hud_probe.cpp"
Cohesion: 0.07
Nodes (49): update_union_hud_probe(), renderer_surface_lost(), clear_zoom_notice(), Clock, CompassLabels, all, none, north_only (+41 more)

### Community 76 - "ItemSearch"
Cohesion: 0.10
Nodes (20): ItemGroup, center, count, index, ItemSearch, categories, counts, dirty (+12 more)

### Community 78 - "main"
Cohesion: 0.20
Nodes (9): hud_filter_axis(), hud_filter_pixel(), HudRowFilter, rows, source_rows, TileTap, local, tile (+1 more)

### Community 81 - "WorldMapRoute"
Cohesion: 0.24
Nodes (7): oCNpc, oCWorld, WorldMapRoute, first_nonwalking_point, npc_target, points, reaches_pin

### Community 82 - "interior_plan.hpp"
Cohesion: 0.18
Nodes (3): InteriorPlan, normalize_cached_background(), interior_overlay_argb()

### Community 83 - "AtlasTile"
Cohesion: 0.33
Nodes (6): AtlasTile, fade_start, last_seen, pixels, retry_upload, texture

### Community 84 - "FogView"
Cohesion: 0.33
Nodes (5): FogView, fade_time, first, last, revision

### Community 85 - "ItemSource"
Cohesion: 0.22
Nodes (8): ItemTarget, instance, source, token, ItemSource, chest, ground, treasure

### Community 86 - "HudRotation"
Cohesion: 0.12
Nodes (14): hud_layout(), hud_pin_placement(), hud_rgb555(), HudLayout, center, half, HudPinPlacement, edge_weight (+6 more)

### Community 88 - "tile_disk_cache.hpp"
Cohesion: 0.25
Nodes (4): HudTile, key, pixels, is_world_save()

### Community 89 - "language.cpp"
Cohesion: 0.19
Nodes (9): catalog(), cycle(), display_name(), encode(), field(), identify(), initialize(), refresh() (+1 more)

### Community 91 - "bsp_capture.cpp"
Cohesion: 0.22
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
Cohesion: 0.12
Nodes (13): NpcAttitudeScripts, addon_world, attack_state, bandit_armor, current_level, has_bandit_disguise, ignores_armor, ignores_fake_guild (+5 more)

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
Cohesion: 0.29
Nodes (6): Read, keys, serial, side, world, request_disk_tiles()

### Community 104 - "plugin.cpp"
Cohesion: 0.14
Nodes (16): end_minimap_load(), minimap_is_loading(), oCGame, set_flat_minimap(), captures_map(), configure_hooks(), first_call(), GameCall (+8 more)

### Community 105 - "redraw_terrain"
Cohesion: 0.20
Nodes (16): exploration_enabled(), exploration_revision(), hud_dimensions(), hud_terrain_radius(), HudFormat, dithered, full_color, layered (+8 more)

### Community 106 - "map/exploration.cpp"
Cohesion: 0.11
Nodes (20): cell_at(), exploration_bit(), exploration_radius_meters(), ExplorationBand, bottom, spans, top, ExplorationProgress (+12 more)

### Community 107 - "TileDiskCache"
Cohesion: 0.11
Nodes (14): discard_tile_disk_reads(), DiskTileBatch, read_ms, tiles, take_disk_tiles(), TileDiskCache, changed_, mutex_ (+6 more)

### Community 108 - "world_map_npcs.hpp"
Cohesion: 0.10
Nodes (20): MapNpcAttack, base_spell_damage, damage, name, spell_levels, MapNpcDamage, by_type, maximum (+12 more)

### Community 109 - "Pin"
Cohesion: 0.09
Nodes (20): follow(), NpcLink, session, symbol, unique, Pin, description, floor (+12 more)

### Community 110 - "ExplorationFade"
Cohesion: 0.20
Nodes (5): exploration_fades(), ExplorationFade, bands, start, tiles

### Community 112 - "ram_overlay.hpp"
Cohesion: 0.31
Nodes (5): RamTiles, bytes, seen, update_ram_overlay(), count_atlas_pixels()

### Community 113 - ".Blit"
Cohesion: 0.17
Nodes (15): draw_compass_labels(), draw_hud_quad(), draw_minimap_pins(), draw_navigation_pin(), draw_player_arrow(), draw_square_fallback(), hud_depth(), hud_vertex() (+7 more)

### Community 115 - "TileValidation"
Cohesion: 0.18
Nodes (10): TileValidation, active, candidates, leaf_index, poly_index, polygons, read_ms, started (+2 more)

### Community 116 - "time_point"
Cohesion: 0.25
Nodes (5): overlaps(), overlaps_leaf(), prepare_world_interior(), step_tile(), update_interior_tiles()

### Community 117 - "Texture"
Cohesion: 0.06
Nodes (40): Entry, position, texture, texture_for(), WorldTextureCache, budget, bytes, order (+32 more)

### Community 119 - "WorldMapInteriorTileRequest"
Cohesion: 0.16
Nodes (11): WorldInteriorCapture, bsp_done, capture, models, request, set_world_map_interior_overview(), WorldMapInteriorTileRequest, detail_level (+3 more)

### Community 120 - "main"
Cohesion: 0.11
Nodes (34): needs_union_hud_decorations(), needs_union_hud_detail(), hud_distance_to_tile(), hud_fade_weight(), hud_filter_radius(), hud_mix_overlay(), hud_mix_rgb(), hud_tile_at() (+26 more)

### Community 122 - "TileLayers"
Cohesion: 0.06
Nodes (26): TerrainPixels, TileLayers, decoration_weight, decorations, detail_weight, detailed_decorations, detailed_floor, detailed_previous_floor (+18 more)

### Community 123 - "map_preview_tests.cpp"
Cohesion: 0.11
Nodes (3): npc_marker_position(), npc_route_target_moved(), npc_search_key()

### Community 125 - "ColorSample"
Cohesion: 0.17
Nodes (9): ColorSample, b, g, r, weight, ScrollbarColors, edge, thumb (+1 more)

### Community 126 - "ItemPlacement"
Cohesion: 0.25
Nodes (5): ItemPlacement, dont_render, hidden, item, y

### Community 127 - "item_search.hpp"
Cohesion: 0.25
Nodes (5): oCWorld, zCRenderer, zCTexture, item_key(), plant_instance()

### Community 130 - "route_stroke.hpp"
Cohesion: 0.17
Nodes (10): clip_route_pixel_to_circle(), round_route(), route_coverage_argb(), route_line_position(), RouteCoverage, core, outline, RouteLinePosition (+2 more)

### Community 132 - "Point"
Cohesion: 0.18
Nodes (20): diamond(), draw_arrow(), draw_destination_pin(), draw_pin_icon(), draw_pin_sprite(), draw_route(), draw_triangle(), item_at() (+12 more)

### Community 133 - "skin_positions"
Cohesion: 0.10
Nodes (14): Face, color, points, texture, Portrait, bottom, faces, left (+6 more)

### Community 136 - "ram_counter.cpp"
Cohesion: 0.28
Nodes (3): bettermap_live_bytes(), operator delete(), operator new()

### Community 140 - "CombatScriptInfo"
Cohesion: 0.07
Nodes (30): CombatScriptInfo, generic_rune_name, harmful_spell, has_immunity_marker, hidden_returning_spell, item_count_field, item_description_field, item_flags_field (+22 more)

### Community 143 - "TestInstallation"
Cohesion: 0.25
Nodes (5): TestInstallation, root, source, staged, steamapps

### Community 144 - "NpcPortraitTexture"
Cohesion: 0.39
Nodes (6): map_npc_portrait_texture(), NpcPortraitTexture, texture, uv, saved_portrait_texture(), uploaded_portrait()

### Community 147 - "Binding"
Cohesion: 0.33
Nodes (6): Binding, default_index, label_item, legacy_option, scan_code_option, value_item

### Community 149 - "world_map_items.cpp"
Cohesion: 0.09
Nodes (30): instructions(), item_name(), literal_string(), symbol_at(), classify(), dig_site(), dig_site_is_buried(), distance_to() (+22 more)

### Community 158 - "TileHeader"
Cohesion: 0.25
Nodes (7): TileHeader, checksum, format_id, geometry, world, x, z

### Community 159 - "InteriorTileCapture"
Cohesion: 0.13
Nodes (13): InteriorTileCapture, bsp_done, capture, keys, models, snapshot, stamp, InteriorTileEntry (+5 more)

### Community 163 - "windows"
Cohesion: 0.13
Nodes (6): migrate_cache_directory(), await_atlas(), check(), restore(), system_path(), wait_until()

### Community 167 - "FloorTile"
Cohesion: 0.13
Nodes (15): floor_at_time(), FloorTile, current, detail, detail_arrived, detail_ready, previous, previous_detail (+7 more)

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

### Community 178 - "DecorationCapture"
Cohesion: 0.29
Nodes (7): DecorationCapture, capture, complete, key, models, models_done, pixels

### Community 180 - "CreaturePortrait"
Cohesion: 0.33
Nodes (4): CreaturePortrait, ambiguous, model_asset, pixels

### Community 182 - ".Blit"
Cohesion: 0.19
Nodes (34): append_npc_protection(), bottom_map_button_row(), controls_layout(), draw_checkbox(), draw_controls(), draw_interior_button(), draw_item_search(), draw_item_tooltip() (+26 more)

### Community 183 - "Triangle"
Cohesion: 0.29
Nodes (7): Triangle, a, b, c, cursor, first, last

### Community 184 - "Sample"
Cohesion: 0.40
Nodes (5): Sample, key, position, queued, y

### Community 188 - "NpcSearch"
Cohesion: 0.06
Nodes (38): click_pins(), destination_custom_pin(), DestinationClick, pin, pixel, tick, draw_custom_pins(), InteriorOverviewPage (+30 more)

### Community 191 - "WorldMapInterior"
Cohesion: 0.12
Nodes (8): Column, first, floors, WorldMapInterior, columns_, direction_, next_, pending_

### Community 192 - "sample_npc_combat"
Cohesion: 0.22
Nodes (12): hidden_spell(), InventoryRune, damage_symbol, name, spell_id, types, read_inventory_rune(), rune_damage() (+4 more)

### Community 194 - "tile_disk_cache.cpp"
Cohesion: 0.32
Nodes (7): Clock, map_installation_fingerprint(), staged_volume(), volume_header(), volume_name(), VolumeHeader, WorkshopSources

### Community 195 - "world_map_portrait.cpp"
Cohesion: 0.17
Nodes (10): DetachedModel, has_compiled_visual(), load_detached_npc_model(), release_map_npc_portrait_texture(), ReleasePrototype, ReleaseVisual, reset_map_npc_portraits(), upload_map_npc_portrait() (+2 more)

### Community 196 - "LegacyKey"
Cohesion: 0.67
Nodes (3): LegacyKey, code, name

### Community 199 - "NpcMarker"
Cohesion: 0.29
Nodes (7): hovered_npc_group(), hovered_portrait_key(), NpcMarker, attitude, id, others, point

### Community 200 - "TextSource"
Cohesion: 0.40
Nodes (5): TextSource, dialogue, item, literal, talent

### Community 203 - "Instruction"
Cohesion: 0.50
Nodes (4): Instruction, arg, index, op

### Community 217 - "world_map_portrait.cpp"
Cohesion: 0.11
Nodes (18): CachedPortrait, appearance, has_model, pixels, CreatureAppearance, details, instance, exact_portrait() (+10 more)

### Community 233 - "CachedHudTile"
Cohesion: 0.31
Nodes (8): CachedHudTile, geometry, tile, read_tile(), save_disk_tile(), Write, write_tile(), world

### Community 239 - "NpcDestination"
Cohesion: 0.50
Nodes (4): NpcDestination, id, routed_approximate, routed_position

### Community 248 - "NpcSearchHit"
Cohesion: 0.50
Nodes (4): NpcSearchHit, id, meters, rank

### Community 250 - "ControlHelpLine"
Cohesion: 0.67
Nodes (3): ControlHelpLine, action, input

## Knowledge Gaps
- **877 isolated node(s):** `spell_id`, `damage_symbol`, `name`, `user_field`, `always` (+872 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1201 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **115 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `Vec3` to `GroundItem`, `EnclosedFloorSurvey`, `skin_positions`, `world_map_route.cpp`, `InteriorPlan`, `WorldInteriorSurvey`, `hud_layout.cpp`, `world_map_items.cpp`, `world_map_autorun.cpp`, `MapNpc`, `Preview`, `world_map_interior.cpp`, `hud.cpp`, `upload_world_map_argb`, `Vec3`, `world_map_npcs.cpp`, `Triangle`, `world_map.cpp`, `Sample`, `Capture`, `OceanCrop`, `WorldMapInterior`, `engine/exploration.cpp`, `TerrainRequest`, `update_world_map`, `union_hud_probe.cpp`, `WorldMapRoute`, `interior_plan.hpp`, `HudRotation`, `bsp_capture.cpp`, `redraw_terrain`, `NpcDestination`, `time_point`, `WorldMapInteriorTileRequest`, `main`, `map_preview_tests.cpp`?**
  _High betweenness centrality (0.113) - this node is a cross-community bridge._
- **Are the 93 inferred relationships involving `main()` (e.g. with `sun_blocker_name()` and `cropped_level()`) actually correct?**
  _`main()` has 93 INFERRED edges - model-reasoned connections that need verification._
- **What connects `spell_id`, `damage_symbol`, `name` to the rest of the system?**
  _877 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `TileModels` be split into smaller, more focused modules?**
  _Cohesion score 0.11764705882352941 - nodes in this community are weakly interconnected._
- **Why does `main()` connect `main` to `route_stroke.hpp`, `WorldMapPyramid`, `InteriorPlan`, `hud_layout.cpp`, `WorldMapLod`, `Vec3`, `WorldMapCamera`, `ItemKind`, `OceanCrop`, `MapRect`, `PolygonSurface`, `ItemSearch`, `main`, `interior_plan.hpp`, `HudRotation`, `tile_disk_cache.hpp`, `WorldMapTileId`, `map/exploration.cpp`, `.Blit`, `Texture`, `map_preview_tests.cpp`, `item_search.hpp`?**
  _High betweenness centrality (0.040) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `log_line()` (e.g. with `begin_union_hud_load()` and `capture_minimap_frame()`) actually correct?**
  _`log_line()` has 59 INFERRED edges - model-reasoned connections that need verification._
- **Should `GroundItem` be split into smaller, more focused modules?**
  _Cohesion score 0.13333333333333333 - nodes in this community are weakly interconnected._