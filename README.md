# Better Map – World Map & Minimap

Click **World Map: …** at the top left of the full-screen map to browse worlds from the loaded save. The current world comes first. The gold diamond marks the displayed map. Reopening the map returns to the player. On another map, search centers on the last known NPC position; routing and autorun are available only in the current world.

The list comes from world `.SAV` archives in that slot and new visits during play. `BetterMap.worlds` stores per-save snapshots, including NPC positions and a terrain preview. Older saves can use matching cached atlases. If no exploration data exists for a previously visited world, the browser shows terrain only, without marking it explored. **Revisit** means the plugin needs another visit to capture terrain.

Zooming into a visited map loads previously cached detail tiles. New detail can only be captured in the active world. Generated NPC portraits are shared by image content in `System/BetterMapPortraits`; each saved NPC references its last available portrait. Snapshots from before portrait caching need another visit to populate those references.

Native Union plugin for Gothic I Classic (1.08k_mod) and Gothic II: Night of the Raven 2.6 (fix), including The Chronicles of Myrtana. The MP x2 build contains both engine adapters in one MSVC Win32 DLL. At startup only the matching adapter registers with Union. Check `System/BetterMap.log` for `registered G1` or `registered G2A`.

## Installation and upgrades

With Union installed, put the same `dist/BetterMap.vdf` in either game's `Data/Plugins` directory. On Steam, launch Gothic I through the Workshop launcher with Union enabled. When upgrading, close the game and move older variants (`BetterMap-G1.vdf`, `BetterMap-G2A.vdf`, `GothicMinimap-UnionHud.vdf` or diagnostics) out of `Data` and `Data/Plugins`. Move any loose `System/Autorun/GothicMinimap.dll` or `BetterMap.dll` out of the game directory as well. Keep just one plugin variant installed.

Open **Better Map** in the Union menu. The plugin stores settings and key bindings in `[BetterMap]`. To uninstall, close the game and remove `BetterMap.vdf`.

Use Left/Right on **Language** to switch the interface immediately. On first launch or when migrating from `Language=auto`, BetterMap selects `[CORE] Language` from `System/SystemPack.ini` and saves the result under `[BetterMap] Language`. Subsequent launches use the saved code (`en`, `pl`, `de`, `ru`, `uk`, `cs`, `es`, `it`, `fr`, `hu`). Unknown or missing game languages and untranslated entries fall back to English. All translations ship in the DLL. Gothic uses the installed game's fonts, so Cyrillic is transliterated on Latin installations and some accents may be simplified.

**Exploration Mode** is on by default. It hides unexplored terrain and NPCs on the world map and minimap. With **Map animations** enabled, fog over newly discovered terrain fades out over 250 ms. Use Left/Right on **Exploration Radius** in the Better Map menu to choose 10–100 m in 5 m steps (default 25 m, saved as `[BetterMap] ExplorationRadiusMeters`). A smaller radius never hides terrain already discovered. Turning Exploration Mode off shows the full map while discoveries continue in the background. Discoveries are tracked per world and stored in `BetterMap.exploration` inside the game's save slot. Loading an older save restores its discoveries; starting a new game starts a fresh map.

## Build and deploy

See the [implementation plan](docs/plan.md), [engine research](docs/research.md), and [verification record](docs/verification.md).

Requires Git, CMake 3.21+, Visual Studio 2022 or Build Tools 2022 with x86 C++ tools, a Windows SDK with x86 libraries, and an existing Union installation for testing. CMake downloads the pinned SDK sources on first configuration; no Visual Studio project or developer shell is needed.

```powershell
.\scripts\setup.ps1
.\scripts\build.ps1 -Game MP
.\scripts\package-vdf.ps1 -UnionHud -VdfsTool 'C:\path\to\GothicVDFS.exe'
```

All builds use `NB_UNION_PLUGIN_ALLOWED_03.dll` for New Balance compatibility. The release DLL is `build/mp-x86/union-hud/Release/NB_UNION_PLUGIN_ALLOWED_03.dll`. The `MP` preset checks the PE architecture, map logic and both games' disk caches. Verify registration and rendering in each game separately. For single-engine troubleshooting, build with `-Game G1` or `-Game G2A` and package with `-G1Hud` or `-G2AHud` respectively.

For the Gothic II standalone geometry proof, use:

```powershell
.\scripts\build.ps1 -Game G2A
.\scripts\deploy.ps1 -WhatIf
.\scripts\deploy.ps1
.\scripts\run.ps1
.\scripts\package.ps1
.\scripts\package-vdf.ps1 -VdfsTool 'C:\path\to\GothicVDFS.exe'
```

If discovery cannot pick one Union installation, pass `-GamePath` (the game root) or set `GOTHIC2_GAME_PATH` locally. Set `-GameArguments` on `run.ps1` to choose a mod profile when needed. Close Gothic before deployment. The deployment script writes only `System/Autorun/NB_UNION_PLUGIN_ALLOWED_03.dll` in the game and refuses to replace an unknown DLL. Union is not bundled or installed by these scripts.

The build output is `build/g2a-x86/Release/NB_UNION_PLUGIN_ALLOWED_03.dll`. Confirm the engine callback via a fresh `active: G2A oCGame::Init returned` entry in `System/BetterMapStandalone.log`. To uninstall the loose DLL version, close Gothic and remove only the project's DLL. The VDF packages the same binary; it does not change engine compatibility. No GD3D11 or mod support is claimed until tested separately.

## Geometry proof

Start a new game or load a save. The first valid gameplay frame in each load starts a local capture. Check `System/BetterMapStandalone.log` for the ZEN name, player position and direction, and scan statistics. Check `System/GothicMinimap/bsp-*.bmp` for a 256 x 256 preview covering an 80 m square around the initial position. Image right is +X and image top is +Z (a coordinate convention, not a claim about geographic north). The gold arrow shows the player's initial heading. No paper map or INI change is needed.

The preview shows the highest static BSP surface in each pixel, using its original compiled texture and fixed slope shading. Missing or unsupported textures use a fallback color. Roofs and terrain can hide the interior, and separately placed VOBs are not rendered. The BMP is written once per load. The HUD scrolls under the live heading arrow and refreshes its local capture as you move. Pass `-GothicMinimapFlat` to compare against the original material-group colors, or `-NoGothicMinimapHud` to hide the HUD while keeping diagnostics.

## Compatibility diagnostics

`package-vdf.ps1 -Diagnostic -VdfsTool <path>` produces `dist/BetterMap-Diagnostic.vdf`. It replaces, not supplements, the regular VDF or loose DLL in a test installation. It has the same internal DLL name and logs to `System/BetterMapDiag.log`.

Start with mode 0, with no hooks or HUD. The diagnostic build reads `System/GothicMinimapDiag.mode` at process startup. This optional ASCII file contains one digit, with an optional newline. A missing or invalid file selects mode 0. Modes 0 through 5 are cumulative; mode 6 is an independent probe:

| Mode | Additional behavior |
| --- | --- |
| 0 | Records DLL attach only; does not check the engine or install hooks |
| 1 | Checks the engine, hooks initialization and world loading |
| 2 | Hooks `oCGame::Render`, without capturing the map |
| 3 | Hooks D3D `EndFrame`, without drawing |
| 4 | Enables BSP capture and cleanup, without drawing |
| 5 | Enables the full minimap HUD |
| 6 | Mode 1 plus the D3D `EndFrame` hook only; no `oCGame::Render` hook, capture or HUD |

Restart the same mod with the same launcher and renderer for each mode and repeat the same menu or world-loading steps. Stop at the first mode that fails and report it with the latest log entries or note that no log was produced. A missing log alone does not distinguish an early crash, loader rejection, and inability to write the log. This is a diagnostic build, not a compatibility fix.

`package-vdf.ps1 -UnionLoop -VdfsTool <path>` produces `dist/BetterMap-UnionLoop.vdf`, a separate Union 1.0m probe. Use it instead of the regular plugin or mode-based diagnostic VDF. It does not read a mode file or install any plugin detours. Load a save, check `System/BetterMapUnionLoop.log` for `first Game_Loop callback` in the current process, and exit normally. This checks callback delivery only; there is no BSP capture or HUD.

`package-vdf.ps1 -UnionBsp -VdfsTool <path>` produces `dist/BetterMap-UnionBsp.vdf`. Use it as the only minimap variant. It reads a bounded sample once after the callback sees a player in a world with BSP: up to 64 leaves and eight polygon references per leaf. Check `System/BetterMapUnionBsp.log` for `union-bsp: sample readable`. The counts are references, not unique polygons. It does not generate an image or use the renderer.

`package-vdf.ps1 -UnionBmp -VdfsTool <path>` produces `dist/BetterMap-UnionBmp.vdf`. Use it as the only minimap variant. Once per process it attempts a 256 x 256 flat-color preview around the player in one `Game_Loop` callback, without texture reads or renderer calls. The scan has a soft 25 ms limit plus the usual work caps; writing the BMP is outside that budget. Check `System/BetterMapUnionBmp.log` and `System/GothicMinimap/union-bsp-*.bmp`.

`package-vdf.ps1 -UnionPair -VdfsTool <path>` produces `dist/BetterMap-UnionPair.vdf`. It writes a flat `union-bsp-*.bmp` first, then attempts a `union-textured-*.bmp` from the same player position in a separate scan. Each scan has its own soft 25 ms limit and may be truncated independently. The second scan reuses the game's mounted VDFS and attempts up to 32 textures. Check `System/BetterMapUnionPair.log` for each scan's coverage, truncation and the texture counts. Neither scan installs render hooks or draws a HUD.

`deploy-union-pair.ps1 -GamePath <path> -VdfsTool <path>` builds, tests, packages and deploys this variant. Use `-Plugins` for `Data/Plugins`, and provide `-PreviousVdf <name> -PreviousSha256 <trusted-hash>` when replacing an installed variant. The script keeps a verified backup outside the game and prints its path. Close Gothic before deploying; `-WhatIf` checks the deployment target without changing it.

Pass `-UnionHud` to the deploy or package script for the main `BetterMap.vdf` release. Check `System/BetterMap.log` for per-tile coverage, texture reads and scan stop reasons.
