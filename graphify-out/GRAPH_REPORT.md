# Graph Report - Gothic Minimap - union plugin  (2026-12-22)

## Corpus Check
- 96 files · ~156,625 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 10 file(s) not represented in the graph (top: .bat 4, (none) 1, .vm 1)

## Summary
- 2689 nodes · 6052 edges · 254 communities (136 shown, 118 thin omitted)
- Extraction: 90% EXTRACTED · 10% INFERRED · 0% AMBIGUOUS · INFERRED: 599 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `03728c3d`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- TileModels
- GroundItem
- World
- EnclosedFloorSurvey
- redraw_terrain
- world_map_route.cpp
- common.ps1
- TerrainTile
- InteriorPlan
- log_line
- plugin.cpp
- unordered_map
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
- ExplorationFogTile
- AtlasDisk
- texture.cpp
- Capture
- upload_world_map_argb
- hud.cpp
- WorldGeometry
- world_map_npcs.cpp
- WorldMapNavigation
- world_map.cpp
- map_installation_fingerprint
- interior_map.cpp
- ItemKind
- npc_services.hpp
- MapNpcId
- OceanCrop
- MapRect
- engine/exploration.cpp
- settings_menu_scroll.cpp
- TerrainRequest
- TextureFormat
- WorldMapRoute
- world_map.cpp
- texture_for
- TileDiskCache
- HudTiming
- AtlasDiskOperation
- WorldTextureCache
- union_hud_probe.cpp
- ItemSearch
- hud_tile.hpp
- Portrait
- interior_plan.hpp
- Texture
- Pixels
- ItemSource
- Pin
- ItemPlacement
- language.cpp
- bsp_capture.cpp
- FloorTile
- uint64_t
- Command
- Row
- array
- WorldMapTileId
- MinimapRouteLayer
- Region
- ArcholosMageLoadout
- InventoryRune
- HudDimensions
- ExplorationBand
- .add
- world_map_npcs.hpp
- world_map_pins.hpp
- tile_disk_cache.cpp
- ram_overlay.hpp
- Sample
- TileValidation
- time_point
- PolygonBounds
- CachedHudTile
- WorldMapPyramid
- TileLayers
- cstdint
- ColorSample
- TextSource
- NpcSearch
- route_stroke.hpp
- Binding
- .Blit
- .add_mesh
- generate-pin-art.py
- algorithm
- ram_counter.cpp
- CombatScriptInfo
- main
- NpcDestination
- PolygonSurface
- world_map_items.cpp
- TileHeader
- InteriorTileCapture
- windows
- item_search.hpp
- map/exploration.cpp
- WorldMapLod
- BetterMap on Steam Workshop
- WorldMapCamera
- Point
- Pixels
- .Blit
- tile_disk_cache.hpp
- optional
- FogView
- ReleasePrototype
- Language
- InteriorTile
- TileKey
- ULONGLONG
- CachedPortrait
- preview.hpp
- vector
- LegacyKey
- Edges
- istream
- ExplorationFade
- Stage
- Read
- world_archive.hpp
- MapNpcDamage
- NpcPortraitTexture
- npc_navigation.hpp
- DllMain
- MapNpcAttack
- MapNpcAttitude
- Candidate
- InventoryBehavior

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
- `main()` --calls--> `sun_blocker_name()`  [INFERRED]
  tests/map_preview_tests.cpp → src/engine/map_material.hpp

## Import Cycles
- None detected.

## Communities (254 total, 118 thin omitted)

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
Cohesion: 0.05
Nodes (25): Column, first, floors, EnclosedFloorSurvey::take_plan(), EnclosedFloorSurvey, columns_, floor_count_, next_ (+17 more)

### Community 4 - "redraw_terrain"
Cohesion: 0.15
Nodes (20): exploration_enabled(), exploration_revision(), hud_dimensions(), hud_terrain_radius(), HudFormat, dithered, full_color, layered (+12 more)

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
Cohesion: 0.09
Nodes (15): InteriorPlan, center_, default_reach, floors_, grid_center_, half_, InteriorPlan::InteriorPlan(), max_step (+7 more)

### Community 9 - "log_line"
Cohesion: 0.11
Nodes (22): log_line(), system_path(), begin_union_hud_load(), end_union_hud_load(), begin_exploration_save_load(), read_stage(), Trace, after (+14 more)

### Community 10 - "plugin.cpp"
Cohesion: 0.13
Nodes (17): end_minimap_load(), minimap_is_loading(), oCGame, reset_minimap_capture(), set_flat_minimap(), captures_map(), configure_hooks(), first_call() (+9 more)

### Community 11 - "unordered_map"
Cohesion: 0.12
Nodes (13): GeneratedLabel, output, title, Label, needs_skill, text, Lessons, choices (+5 more)

### Community 12 - "Gothic Minimap"
Cohesion: 0.13
Nodes (11): Compatibility diagnostics, Geometry proof, Standalone geometry proof, Floor-aware local maps, Technical implementation plan, BSP leaf and polygon collections, Engine research, Win32 build and CTest evidence (+3 more)

### Community 13 - "hud_layout.cpp"
Cohesion: 0.08
Nodes (40): arrow_screen_size(), argb(), arrow_at(), arrow_pixel(), arrow_texture_pixel(), bezel_at(), bezel_pixel(), destination_pin_at() (+32 more)

### Community 14 - "World-aligned tiled HUD runtime evidence"
Cohesion: 0.40
Nodes (5): ARGB4444 ordered dithering fallback, HUD area filter and antialiasing, World-aligned tiled HUD runtime evidence, Union HUD runtime verification, Union tiled HUD probe

### Community 15 - "Layout"
Cohesion: 0.10
Nodes (15): draw_scrollbar(), Layout, back, back_y, bar_left, bar_width, bottom, count (+7 more)

### Community 16 - "Pinned Gothic API"
Cohesion: 0.50
Nodes (3): Pinned Gothic API, GothicMinimap build target, map_preview static library

### Community 17 - "Union paired flat and textured BMP probe"
Cohesion: 0.67
Nodes (3): Union paired BMP runtime verification, Union flat BMP probe, Union paired flat and textured BMP probe

### Community 39 - "ArcholosMagic"
Cohesion: 0.15
Nodes (13): ArcholosMagic, always, concussion, death_ball, fireball, ice_lance, special_casters, user_field (+5 more)

### Community 40 - "world_map_autorun.cpp"
Cohesion: 0.06
Nodes (36): AutorunInput, can_run(), configure_hooks(), continue_running(), feet_position(), gameplay_available(), hold_world_map_enter(), InputState (+28 more)

### Community 41 - "MapNpc"
Cohesion: 0.07
Nodes (26): MapNpc, approximate, attacks, attitude, base_damage, can_talk, dexterity, guild (+18 more)

### Community 42 - "world_map_disk.cpp"
Cohesion: 0.24
Nodes (9): discard_atlas_disk_work(), discard_visited_atlas(), open_atlas_archive(), open_visited_atlas(), publish_atlas_archive(), read_atlas_tiles(), read_visited_details(), read_visited_tiles() (+1 more)

### Community 43 - "Vec3"
Cohesion: 0.18
Nodes (18): span, Preview::Preview(), Vec3, x, y, z, advance_world_map_route(), world_map_remaining_distance() (+10 more)

### Community 44 - "Archive"
Cohesion: 0.15
Nodes (11): HudTilePixels, map_tile_checksum(), Archive, assets_, current_details_, header_, input_, output_ (+3 more)

### Community 45 - "zoom_keys.cpp"
Cohesion: 0.19
Nodes (19): read_exploration_radius(), reset_settings_menu_scroll(), zCMenu, adjust_exploration_radius(), adjust_language(), check_activation_key_released(), consume_menu_key(), is_keyboard_key() (+11 more)

### Community 46 - "Preview"
Cohesion: 0.08
Nodes (15): Preview::bmp(), Preview::overlay_pixels(), Preview, detail_size, floor_, height_, interior_above_floor, interior_below_floor (+7 more)

### Community 47 - "ExplorationFogTile"
Cohesion: 0.15
Nodes (8): FogTexture, fog, ready, texture, ExplorationFogTile::has_feather(), ExplorationFogTile, side, weights

### Community 48 - "AtlasDisk"
Cohesion: 0.09
Nodes (18): AtlasDisk, changed_, generation_, mutex_, pending_, result_, stopped_, thread_ (+10 more)

### Community 49 - "texture.cpp"
Cohesion: 0.35
Nodes (7): Byte, expand(), little16(), mix(), rgb565(), unpack(), unpack_block()

### Community 50 - "Capture"
Cohesion: 0.08
Nodes (25): Capture, decoded, detailed, faces, flat, forward, frames, leaf_index (+17 more)

### Community 51 - "upload_world_map_argb"
Cohesion: 0.22
Nodes (15): attach_panel(), pack_argb4444(), prepare_navigation_textures(), rebuild_panel(), upload_arrow(), upload_bezel(), upload_dimming(), upload_preview() (+7 more)

### Community 52 - "hud.cpp"
Cohesion: 0.17
Nodes (16): can_draw(), clear_minimap_page(), copy_vector(), draw_map(), draw_minimap_hud(), draw_square(), oCGame, PendingPage (+8 more)

### Community 53 - "WorldGeometry"
Cohesion: 0.19
Nodes (8): cropped_level(), WorldGeometry, high, leaves, low, polygons, init_world(), surface_extent()

### Community 54 - "world_map_npcs.cpp"
Cohesion: 0.15
Nodes (25): Attitude, attitude_to_hero(), copy_position(), engine_activation_position(), filter_option(), map_attitude(), map_npc_services(), matches_script() (+17 more)

### Community 55 - "WorldMapNavigation"
Cohesion: 0.12
Nodes (13): oCWorld, WorldMapNavigation, custom_pin, destination, npc, remaining, route_head, route_revision (+5 more)

### Community 56 - "world_map.cpp"
Cohesion: 0.11
Nodes (37): browse_exploration(), AtlasKey, AtlasView, baseline_level(), clear_interior_tiles(), clear_world_map_tiles(), ControlHelpLine, action (+29 more)

### Community 57 - "map_installation_fingerprint"
Cohesion: 0.33
Nodes (3): map_installation_fingerprint(), TileFingerprint, value

### Community 58 - "interior_map.cpp"
Cohesion: 0.05
Nodes (45): advance_enclosed_geometry(), begin_plan(), Clock, collect_interior_waypoints(), confirm_floor_change(), confirm_mode(), different_floor(), focus_world_interior() (+37 more)

### Community 59 - "ItemKind"
Cohesion: 0.13
Nodes (13): ItemKind, ammo, armor, chest, document, food, jewelry, other (+5 more)

### Community 60 - "npc_services.hpp"
Cohesion: 0.18
Nodes (26): available(), calls_teaching(), checks_unlearned(), Code, evaluate(), evaluate_guard(), Function, code (+18 more)

### Community 61 - "MapNpcId"
Cohesion: 0.26
Nodes (12): MapNpcId, instance, token, find_portrait_npc(), inspect_appearance(), log_portrait_status(), model_asset(), npc_model() (+4 more)

### Community 62 - "OceanCrop"
Cohesion: 0.16
Nodes (12): OceanCrop, budget, dry, land, left, north, right, side (+4 more)

### Community 63 - "MapRect"
Cohesion: 0.04
Nodes (51): ControlsLayout, button, column_gap, input_width, line_height, padding, panel, section_gap (+43 more)

### Community 64 - "engine/exploration.cpp"
Cohesion: 0.11
Nodes (24): configure_hooks(), CopyToCurrent, current_tiles(), exploration_bands(), exploration_fog_tile(), exploration_tiles(), install_exploration_hooks(), on_copy_to_current() (+16 more)

### Community 65 - "settings_menu_scroll.cpp"
Cohesion: 0.32
Nodes (9): cursor_position(), drag_to(), font_height(), keep_selection_visible(), measure(), move_y(), render_settings_menu(), scroll_settings_menu() (+1 more)

### Community 66 - "TerrainRequest"
Cohesion: 0.06
Nodes (35): compose_terrain(), compose_terrain_frame(), elapsed_ms(), terrain_mask(), TerrainFrame, capacity, compose_ms, composed (+27 more)

### Community 67 - "TextureFormat"
Cohesion: 0.14
Nodes (14): TextureFormat, abgr8, argb1555, argb4444, argb8, bgr8, bgra8, dxt1 (+6 more)

### Community 68 - "WorldMapRoute"
Cohesion: 0.24
Nodes (7): oCNpc, oCWorld, WorldMapRoute, first_nonwalking_point, npc_target, points, reaches_pin

### Community 69 - "world_map.cpp"
Cohesion: 0.07
Nodes (52): exploration_visible(), world_map_interior_plan(), add_pin_at(), reset_world_map_autorun(), set_world_map_autorun_input_enabled(), can_open_map(), can_route_to_pin(), choose_search_result() (+44 more)

### Community 70 - "texture_for"
Cohesion: 0.26
Nodes (8): texture_for(), sample_scrollbar_colors(), invisible_ocean_helper(), classic_face(), compiled_texture_name(), compiled_world_texture_name(), read_compiled_world_texture(), read_world_texture()

### Community 71 - "TileDiskCache"
Cohesion: 0.13
Nodes (13): DiskTileBatch, read_ms, tiles, take_disk_tiles(), TileDiskCache, changed_, mutex_, pending_ (+5 more)

### Community 72 - "HudTiming"
Cohesion: 0.17
Nodes (10): HudTiming, capture, compose, latency, since, texture, Timing, count (+2 more)

### Community 73 - "AtlasDiskOperation"
Cohesion: 0.20
Nodes (8): AtlasDiskOperation, discard, open, publish, read, read_detail, write, write_detail

### Community 74 - "WorldTextureCache"
Cohesion: 0.14
Nodes (8): Entry, position, texture, WorldTextureCache, budget, bytes, order, textures

### Community 75 - "union_hud_probe.cpp"
Cohesion: 0.09
Nodes (38): update_union_hud_probe(), renderer_surface_lost(), clear_zoom_notice(), Clock, CompassLabels, all, none, north_only (+30 more)

### Community 76 - "ItemSearch"
Cohesion: 0.10
Nodes (20): ItemGroup, center, count, index, ItemSearch, categories, counts, dirty (+12 more)

### Community 78 - "hud_tile.hpp"
Cohesion: 0.10
Nodes (23): hud_distance_to_tile(), hud_fade_weight(), hud_filter_axis(), hud_filter_pixel(), hud_filter_radius(), hud_mix_overlay(), hud_mix_rgb(), hud_tile_at() (+15 more)

### Community 81 - "Portrait"
Cohesion: 0.15
Nodes (11): Face, color, points, texture, Portrait, bottom, faces, left (+3 more)

### Community 83 - "Texture"
Cohesion: 0.22
Nodes (7): Texture::fully_transparent(), Texture, height_, max_mip_side, max_side, pixels_, width_

### Community 84 - "Pixels"
Cohesion: 0.15
Nodes (9): CreaturePortrait, ambiguous, model_asset, pixels, Pixels, argb, end_column, first_column (+1 more)

### Community 85 - "ItemSource"
Cohesion: 0.22
Nodes (8): ItemTarget, instance, source, token, ItemSource, chest, ground, treasure

### Community 86 - "Pin"
Cohesion: 0.12
Nodes (14): NpcLink, session, symbol, unique, Pin, description, floor, hidden (+6 more)

### Community 88 - "ItemPlacement"
Cohesion: 0.22
Nodes (5): ItemPlacement, dont_render, hidden, item, y

### Community 89 - "language.cpp"
Cohesion: 0.19
Nodes (9): catalog(), cycle(), display_name(), encode(), field(), identify(), initialize(), refresh() (+1 more)

### Community 91 - "bsp_capture.cpp"
Cohesion: 0.26
Nodes (10): begin_minimap_load(), capture_minimap_frame(), capture_union_bmp_once(), Clock, copy_vector(), InteriorTileCache, invalidate(), update() (+2 more)

### Community 93 - "FloorTile"
Cohesion: 0.15
Nodes (14): floor_at_time(), FloorTile, current, detail, detail_arrived, detail_ready, previous, previous_detail (+6 more)

### Community 94 - "uint64_t"
Cohesion: 0.14
Nodes (18): cache_portrait(), DetailHeader, assets, checksum, level, revision, version, x (+10 more)

### Community 95 - "Command"
Cohesion: 0.17
Nodes (12): Command, detail, details, operation, pixels, read_only, rebuild, requested (+4 more)

### Community 96 - "Row"
Cohesion: 0.18
Nodes (10): Row, control, heading, heading_height, height, label, label_height, start (+2 more)

### Community 97 - "array"
Cohesion: 0.14
Nodes (12): NpcAttitudeScripts, addon_world, attack_state, bandit_armor, current_level, has_bandit_disguise, ignores_armor, ignores_fake_guild (+4 more)

### Community 99 - "WorldMapTileId"
Cohesion: 0.11
Nodes (14): read_atlas_detail(), write_atlas_detail(), AtlasSchedule, leaves_, ready_, remaining_, AtlasWork, cost_ (+6 more)

### Community 100 - "MinimapRouteLayer"
Cohesion: 0.13
Nodes (13): InteriorTileSet, MinimapRouteLayer, coverage, fog_revision, half, offset, pixels, projection (+5 more)

### Community 102 - "Region"
Cohesion: 0.10
Nodes (16): AtlasCapture, capture, models, terrain_done, DecorationCapture, capture, complete, key (+8 more)

### Community 103 - "ArcholosMageLoadout"
Cohesion: 0.14
Nodes (14): ArcholosMageLoadout, chapter, concussion, current_world, fire_guild, fireball, ice_lance, lightning (+6 more)

### Community 104 - "InventoryRune"
Cohesion: 0.11
Nodes (18): hidden_spell(), InventoryRune, damage_symbol, name, spell_id, type_label, types, read_inventory_rune() (+10 more)

### Community 105 - "HudDimensions"
Cohesion: 0.15
Nodes (7): HudDimensions, height, texture_size, width, MinimapView, RamView, world_map_is_open()

### Community 106 - "ExplorationBand"
Cohesion: 0.18
Nodes (8): exploration_radius_meters(), ExplorationBand, bottom, spans, top, ExplorationSpan, left, right

### Community 107 - ".add"
Cohesion: 0.30
Nodes (7): fingerprint_polygon(), is_baked_canopy_backface(), map_polygon(), read_polygon_surface(), step(), sun_blocker(), sun_blocker_name()

### Community 108 - "world_map_npcs.hpp"
Cohesion: 0.20
Nodes (9): MapNpcService, kind, label, MapNpcServiceKind, trade, training, oCNpc, oCWorld (+1 more)

### Community 109 - "world_map_pins.hpp"
Cohesion: 0.16
Nodes (6): follow(), read(), refresh_links(), unique_instance(), write(), zCTexture

### Community 110 - "tile_disk_cache.cpp"
Cohesion: 0.24
Nodes (7): Clock, discard_tile_disk_reads(), staged_volume(), volume_header(), volume_name(), VolumeHeader, WorkshopSources

### Community 112 - "ram_overlay.hpp"
Cohesion: 0.31
Nodes (5): RamTiles, bytes, seen, update_ram_overlay(), count_atlas_pixels()

### Community 113 - "Sample"
Cohesion: 0.40
Nodes (5): Sample, key, position, queued, y

### Community 115 - "TileValidation"
Cohesion: 0.18
Nodes (10): TileValidation, active, candidates, leaf_index, poly_index, polygons, read_ms, started (+2 more)

### Community 116 - "time_point"
Cohesion: 0.30
Nodes (4): overlaps(), prepare_world_interior(), step_tile(), update_interior_tiles()

### Community 118 - "PolygonBounds"
Cohesion: 0.13
Nodes (12): interior_stamp(), InteriorTileEntry, pixels, stamp, InteriorTileStamp, cells, hash, PolygonStamp (+4 more)

### Community 119 - "CachedHudTile"
Cohesion: 0.30
Nodes (9): CachedHudTile, geometry, tile, read_tile(), save_disk_tile(), slot_path(), Write, write_tile() (+1 more)

### Community 120 - "WorldMapPyramid"
Cohesion: 0.12
Nodes (13): LiveMap, camera, enclosed, id, interior, pyramid, title, world_map_pyramid() (+5 more)

### Community 122 - "TileLayers"
Cohesion: 0.11
Nodes (18): TerrainPixels, TileLayers, decoration_weight, decorations, detail_weight, detailed_decorations, detailed_floor, detailed_previous_floor (+10 more)

### Community 123 - "cstdint"
Cohesion: 0.40
Nodes (3): Run, argb, count

### Community 125 - "ColorSample"
Cohesion: 0.12
Nodes (12): ColorSample, b, g, r, weight, ScrollbarColors, edge, thumb (+4 more)

### Community 126 - "TextSource"
Cohesion: 0.40
Nodes (5): TextSource, dialogue, item, literal, talent

### Community 127 - "NpcSearch"
Cohesion: 0.14
Nodes (14): NpcSearch, confirm, dirty, first, hits, length, open, selected (+6 more)

### Community 130 - "route_stroke.hpp"
Cohesion: 0.17
Nodes (10): clip_route_pixel_to_circle(), round_route(), route_coverage_argb(), route_line_position(), RouteCoverage, core, outline, RouteLinePosition (+2 more)

### Community 131 - "Binding"
Cohesion: 0.33
Nodes (6): Binding, default_index, label_item, legacy_option, scan_code_option, value_item

### Community 132 - ".Blit"
Cohesion: 0.17
Nodes (15): draw_compass_labels(), draw_hud_quad(), draw_minimap_pins(), draw_navigation_pin(), draw_player_arrow(), draw_square_fallback(), hud_depth(), hud_vertex() (+7 more)

### Community 133 - ".add_mesh"
Cohesion: 0.18
Nodes (5): portrait_texture(), skin_positions(), skin_texture_state(), standing_animation(), standing_bones()

### Community 135 - "algorithm"
Cohesion: 0.20
Nodes (7): palette(), edge(), finite(), MapVertex, position, uv, slope_shade()

### Community 136 - "ram_counter.cpp"
Cohesion: 0.28
Nodes (3): bettermap_live_bytes(), operator delete(), operator new()

### Community 140 - "CombatScriptInfo"
Cohesion: 0.08
Nodes (26): CombatScriptInfo, generic_rune_name, harmful_spell, has_immunity_marker, hidden_returning_spell, item_count_field, item_description_field, item_flags_field (+18 more)

### Community 143 - "main"
Cohesion: 0.13
Nodes (13): stop_tile_disk_cache(), stop_atlas_disk(), await_atlas(), check(), main(), restore(), system_path(), TestInstallation (+5 more)

### Community 144 - "NpcDestination"
Cohesion: 0.50
Nodes (4): NpcDestination, id, routed_approximate, routed_position

### Community 147 - "PolygonSurface"
Cohesion: 0.18
Nodes (9): PolygonBounds, max_x, max_z, min_x, min_z, PolygonSurface, bounds, have_uv (+1 more)

### Community 149 - "world_map_items.cpp"
Cohesion: 0.09
Nodes (30): instructions(), item_name(), literal_string(), symbol_at(), classify(), dig_site(), dig_site_is_buried(), distance_to() (+22 more)

### Community 158 - "TileHeader"
Cohesion: 0.25
Nodes (7): TileHeader, checksum, format_id, geometry, world, x, z

### Community 159 - "InteriorTileCapture"
Cohesion: 0.25
Nodes (7): InteriorTileCapture, bsp_done, capture, keys, models, snapshot, stamp

### Community 166 - "item_search.hpp"
Cohesion: 0.25
Nodes (5): oCWorld, zCRenderer, zCTexture, item_key(), plant_instance()

### Community 167 - "map/exploration.cpp"
Cohesion: 0.31
Nodes (7): cell_at(), exploration_bit(), ExplorationTiles, explored_bands(), is_explored(), reveal_exploration(), valid_position()

### Community 169 - "WorldMapLod"
Cohesion: 0.36
Nodes (4): WorldMapLod, from, start, target

### Community 173 - "BetterMap on Steam Workshop"
Cohesion: 0.40
Nodes (4): BetterMap on Steam Workshop, First upload only, Prepare a release, Updates

### Community 175 - "WorldMapCamera"
Cohesion: 0.14
Nodes (18): rasterize_route_segment(), clip_map_segment(), world_map_detail_level(), world_map_has_sharper_coverage(), world_map_max_zoom(), world_map_parent(), world_map_reduce(), world_map_tile_at() (+10 more)

### Community 178 - "Point"
Cohesion: 0.14
Nodes (26): diamond(), draw_arrow(), draw_destination_pin(), draw_pin_icon(), draw_pin_sprite(), draw_route(), draw_terrain_tile(), draw_triangle() (+18 more)

### Community 180 - "Pixels"
Cohesion: 0.18
Nodes (13): DetachedModel, exact_portrait(), has_compiled_visual(), load_detached_npc_model(), map_npc_portrait_key(), portrait_pixels(), release_map_npc_portrait_texture(), ReleaseVisual (+5 more)

### Community 182 - ".Blit"
Cohesion: 0.19
Nodes (34): append_npc_protection(), bottom_map_button_row(), controls_layout(), draw_checkbox(), draw_controls(), draw_interior_button(), draw_item_search(), draw_item_tooltip() (+26 more)

### Community 183 - "tile_disk_cache.hpp"
Cohesion: 0.20
Nodes (3): HudTile, key, pixels

### Community 188 - "optional"
Cohesion: 0.12
Nodes (24): click_pins(), confirm_pin_dialog(), destination_custom_pin(), DestinationClick, pin, pixel, tick, draw_custom_pins() (+16 more)

### Community 191 - "FogView"
Cohesion: 0.33
Nodes (5): FogView, fade_time, first, last, revision

### Community 197 - "Language"
Cohesion: 0.33
Nodes (5): Language, code, iso, name, page

### Community 199 - "InteriorTile"
Cohesion: 0.07
Nodes (28): append_npc_combat(), center_of(), InteriorOverview, level, pages, revisions, InteriorOverviewPage, dirty (+20 more)

### Community 200 - "TileKey"
Cohesion: 0.10
Nodes (16): needs_union_hud_decorations(), needs_union_hud_detail(), TileKey, x, z, EnclosedFloorSurvey::project_batch(), EnclosedFloorSurvey::rasterize_batch(), WorldMapInterior::WorldMapInterior() (+8 more)

### Community 203 - "ULONGLONG"
Cohesion: 0.13
Nodes (16): AtlasTile, fade_start, last_seen, pixels, retry_upload, texture, draw_exploration_fog(), draw_surface_atlas() (+8 more)

### Community 217 - "CachedPortrait"
Cohesion: 0.18
Nodes (10): CachedPortrait, appearance, has_model, pixels, CreatureAppearance, details, instance, PortraitAppearance (+2 more)

### Community 233 - "vector"
Cohesion: 0.18
Nodes (13): Condition, field, negated, values, Preview, conditions, spell, ScriptedRunes (+5 more)

### Community 234 - "LegacyKey"
Cohesion: 0.67
Nodes (3): LegacyKey, code, name

### Community 235 - "Edges"
Cohesion: 0.22
Nodes (5): Edges, east, north, south, west

### Community 236 - "istream"
Cohesion: 0.36
Nodes (5): ExplorationProgress, read_exploration(), read_value(), write_exploration(), write_value()

### Community 237 - "ExplorationFade"
Cohesion: 0.29
Nodes (5): exploration_fades(), ExplorationFade, bands, start, tiles

### Community 238 - "Stage"
Cohesion: 0.25
Nodes (8): Stage, AttachOnly, Capture, EndFrame, EndFrameWithoutRender, Hud, Loads, Render

### Community 239 - "Read"
Cohesion: 0.29
Nodes (6): Read, keys, serial, side, world, request_disk_tiles()

### Community 243 - "MapNpcDamage"
Cohesion: 0.29
Nodes (6): MapNpcDamage, by_type, maximum, total, type_label, types

### Community 244 - "NpcPortraitTexture"
Cohesion: 0.38
Nodes (5): map_npc_portrait_texture(), NpcPortraitTexture, texture, uv, uploaded_portrait()

### Community 247 - "npc_navigation.hpp"
Cohesion: 0.40
Nodes (3): npc_marker_position(), npc_route_target_moved(), npc_search_key()

### Community 249 - "MapNpcAttack"
Cohesion: 0.40
Nodes (5): MapNpcAttack, base_spell_damage, damage, name, spell_levels

### Community 250 - "MapNpcAttitude"
Cohesion: 0.40
Nodes (5): MapNpcAttitude, angry, friendly, hostile, neutral

### Community 251 - "Candidate"
Cohesion: 0.50
Nodes (4): Candidate, cached, geometry, region

### Community 252 - "InventoryBehavior"
Cohesion: 0.50
Nodes (4): InventoryBehavior, hide, keep_position, move_left

## Knowledge Gaps
- **902 isolated node(s):** `spell_id`, `damage_symbol`, `name`, `user_field`, `always` (+897 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1228 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **118 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `Vec3` to `GroundItem`, `EnclosedFloorSurvey`, `redraw_terrain`, `.add_mesh`, `world_map_route.cpp`, `algorithm`, `InteriorPlan`, `hud_layout.cpp`, `NpcDestination`, `world_map_items.cpp`, `world_map_autorun.cpp`, `MapNpc`, `Capture`, `upload_world_map_argb`, `hud.cpp`, `WorldGeometry`, `world_map_npcs.cpp`, `world_map.cpp`, `interior_map.cpp`, `optional`, `OceanCrop`, `engine/exploration.cpp`, `TerrainRequest`, `WorldMapRoute`, `world_map.cpp`, `TileKey`, `union_hud_probe.cpp`, `hud_tile.hpp`, `bsp_capture.cpp`, `preview.hpp`, `Sample`, `time_point`, `npc_navigation.hpp`?**
  _High betweenness centrality (0.106) - this node is a cross-community bridge._
- **Are the 93 inferred relationships involving `main()` (e.g. with `sun_blocker_name()` and `cropped_level()`) actually correct?**
  _`main()` has 93 INFERRED edges - model-reasoned connections that need verification._
- **What connects `spell_id`, `damage_symbol`, `name` to the rest of the system?**
  _902 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `TileModels` be split into smaller, more focused modules?**
  _Cohesion score 0.08831908831908832 - nodes in this community are weakly interconnected._
- **Why does `TileKey` connect `TileKey` to `EnclosedFloorSurvey`, `main`, `InteriorTileCapture`, `WorldMapCamera`, `Capture`, `WorldMapNavigation`, `tile_disk_cache.hpp`, `FogView`, `engine/exploration.cpp`, `TerrainRequest`, `InteriorTile`, `union_hud_probe.cpp`, `hud_tile.hpp`, `FloorTile`, `WorldMapTileId`, `Region`, `Read`, `Sample`, `CachedHudTile`?**
  _High betweenness centrality (0.044) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `log_line()` (e.g. with `begin_union_hud_load()` and `capture_minimap_frame()`) actually correct?**
  _`log_line()` has 59 INFERRED edges - model-reasoned connections that need verification._
- **Should `GroundItem` be split into smaller, more focused modules?**
  _Cohesion score 0.13333333333333333 - nodes in this community are weakly interconnected._