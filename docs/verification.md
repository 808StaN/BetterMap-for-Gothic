# Verification

## Build and runtime

- Release Win32 build validated with MSVC 19.44, Windows SDK 10.0.26100.0 and CMake 3.30.4. CTest validates the DLL PE machine/type plus projection, winding, clipping, Y interpolation, direction and BMP encoding.
- Deployment dry run, DLL installation and replacement of a previously deployed build were exercised. Packaging includes only the DLL, instructions and applicable notices/licenses.
- Runtime: isolated copy of the Steam NoTR game data with the maintainer's [NoTR Primary Patch](https://worldofplayers.ru/threads/43922/) and [Union 1.0m](https://worldofplayers.ru/threads/43921/), both verified against the maintainer's archive. The menu showed Union 1.0m and `oCGame::Init` returned to our hook. The process used the original renderer (`DDRAW.dll` and `D3DIM700.dll` from Windows), not GD3D11. The copied install had additional Union plugins. No file in the source installation was replaced.
- New game: `NEWWORLD\NEWWORLD.ZEN`, 5,739 BSP leaves, starting player position `(29912.9, 5246.4, -15710.0)` and forward `(-0.556, 0, -0.831)`. One preview had 13,852 processed BSP polygons, 65,536 covered pixels, nine scan frames and 1.00 ms peak scan time. The 256 x 256 BMP was decoded and inspected; it included the initial heading arrow. These numbers are a single local measurement, not a performance guarantee.
- In one v0.2.0 process, starting a new game again produced capture #2. Loading a local save from the same world then produced capture #3 with a different player heading and its own BMP.

## Cross-world smoke test

Loaded the `test_jarkendar` save in Khorinis, walked through the portal to Jharkendar, and returned through the same portal without reloading the save or restarting Gothic. Union 1.0m and the original renderer were active. The plugin logged these three captures in order in the same process:

| Capture | Loaded ZEN | BSP leaves | Processed polygons | Covered pixels |
| --- | --- | ---: | ---: | ---: |
| 1. Load save | `NEWWORLD\NEWWORLD.ZEN` | 5,739 | 13,009 | 44,546 |
| 2. Enter Jharkendar | `ADDON\ADDONWORLD.ZEN` | 3,827 | 17,166 | 61,281 |
| 3. Return to Khorinis | `NEWWORLD\NEWWORLD.ZEN` | 5,739 | 13,009 | 44,314 |

All three BMPs decoded at 256 x 256 and had distinct SHA-256 hashes. The game remained responsive on return. The files in the original save slot had unchanged SHA-256 hashes before and after the test.

## First HUD (v0.3.0)

- On the original renderer, the circular HUD rendered in Khorinis and Jharkendar, scrolled under the player arrow and disappeared during dialogue and loading. The corrected build remained responsive for over two minutes. The test covered entering Jharkendar and separately loading a Khorinis save, not returning through the portal.
- The prototype uploads RGB565 for the opaque map and ARGB4444 for the bezel and arrow. The stock `DrawPolySimple` scratch capacity is enforced at compile time. The corrected fan has 38 vertices instead of the earlier 66 that exceeded the 42-vertex limit.
- Layout, UV, heading math and masks are covered by engine-independent tests. Pause and inventory visibility, heading during live turns and a portal round trip with the HUD still require in-game verification for this milestone.

## Textured HUD (v0.4.0)

- The first implementation failed to read resident renderer textures. An intermediate `zFILE_VDFS::Open` implementation resolved a compiled texture against `TEXTURES\DESKTOP` and blocked loading with a modal VFILE error. The replacement uses the mounted `Vdfs32g.dll` file API without an engine directory change or a renderer texture lock. The CPU decoder follows the [ZTEX format reference](https://zk.gothickit.dev/engine/formats/texture/). Missing and unsupported assets fall back to color.
- Original renderer, Union 1.0m: started a new game, loaded `test_jarkendar` in Khorinis and entered Jharkendar in the same process, without the VFILE popup. The HUD displayed textures in both worlds and was absent when paused. SHA-256 hashes of all ten files in the sandbox's `test_jarkendar` slot matched the pre-test hashes.
- Diagnostic captures read 34/34 textures at the new-game start, 43/43 in Khorinis at the portal, and 102/116 at the Jharkendar arrival. Every covered pixel in those three captures had a texture. Peak measured scan times were 1.16, 1.52 and 3.34 ms respectively (soft 1 ms frame budget). These are local observations, not a sustained performance benchmark.
- Engine-independent tests cover UV interpolation and repeat, RGB565 pitch, DXT1/3/5 decoding, alpha cutout, ZTEX mip order and rejection of malformed input. Tilt, outdoor readability comparison, full HUD portal round trip and GD3D11 remain unverified.

## VDF packaging

- `GothicVDFS.exe` built `Data/GothicMinimap.vdf` with a single payload at `SYSTEM/AUTORUN/GOTHICMINIMAP.DLL`. The payload SHA-256 matched the loose v0.4.0 build.
- In the isolated NoTR copy with Union 1.0m and the original renderer, the loose DLL was outside the game directory. With only the VDF installed, a fresh process logged the v0.4.0 engine callback and displayed the textured HUD after loading Khorinis. The capture logged 43/43 textures read. This verifies VDF loading, not compatibility with Archolos or Returning.

## Compatibility diagnostics

- Archolos: mode 0 entered gameplay; mode 1 initialized and loaded the same save. Mode 2 logged a completed `LoadSavegame` but crashed before the first `Render` checkpoint. Adding the `oCGame::Render` detour is the observed difference; the exact conflict is not established.
- The independent mode 6 probe (mode 1 plus D3D `EndFrame`, without `oCGame::Render`) loaded a save on the original NoTR renderer. Archolos logged `EndFrame` on startup and completed `LoadSavegame`, then crashed in world rendering. These observations preceded a clean Archolos reinstall.

- CTest verifies the regular and diagnostic DLLs are PE32 x86. In the isolated NoTR copy with Union 1.0m, only the diagnostic VDF was installed. Mode 0 logged attach with no hooks and entered gameplay without a HUD. Mode 5 logged the hook transaction, save load, rendering, capture and HUD checkpoints, captured 34/34 textures and displayed the HUD. Returning remains untested with the diagnostic VDF.

- After a clean Archolos reinstall and manual Union 1.0m installation, the diagnostic VDF under `Data/Plugins` logged mode 0 and the user confirmed entering the world from a save.
- The separate `Game_Loop` probe passed the PE32 x86 check and imports the verified 21-argument `CreateRefApplication` overload from `Shw32.dll`. In NoTR the first version delivered the callback but crashed twice in the debug-print exception path of `OutputDebugStringA` (`0xc0000409`, `FAST_FAIL_INVALID_EXCEPTION_CHAIN`). The mode 0 control entered the same world and could open the pause menu. With file-only logging, the probe registered, delivered its first callback, and remained responsive in the world with no fresh Windows crash event. This isolates an observed debug-output trigger, not the underlying cause of the exception-chain failure.
- The same file-only probe, deployed as the only minimap VDF under `Data/Plugins` in the Steam Archolos installation, logged registration and a first `Game_Loop` callback in the same process. The user confirmed gameplay after loading a save and a normal exit. The probe installs no plugin detours and does not access the world or renderer. Safe BSP access and HUD timing remain unverified.
- The separate `UnionBsp` probe passed the PE32 x86 check. In two NoTR runs it reported `leaves=64/5739 references=490 valid_polygon_refs=490` after loading a saved world, which was visible in both runs. No new Windows crash event was observed; normal menu exit was not verified in NoTR.
- The same probe in Steam Archolos reported `leaves=64/12392 references=512 valid_polygon_refs=512` from `Game_Loop` after loading a save. The user confirmed the game remained playable and exited normally. This verifies a bounded read of BSP geometry without render detours, not a full map capture, world transitions or HUD rendering.
- The separate `UnionBmp` probe passed the PE32 x86 check. In NoTR it loaded a save, logged `leaves=5739/5739 faces=9666 pixels=65536 scan=7.46 ms` and emitted a decodable 256 x 256 BMP. The world was visible and no new Windows crash event was observed. Normal menu exit was not verified in NoTR. The measured scan excludes allocation and BMP output and is not a performance guarantee.
- In Steam Archolos the probe wrote two decodable 256 x 256 BMPs in separate runs. One completed the scan (`12392/12392` leaves, 412 faces, 65536 covered pixels, 1.87 ms). The other was marked budget-truncated (`908/2634` leaves, 10726 faces, 16627 covered pixels, 4.57 ms); the log does not identify which work cap was reached. The user confirmed normal gameplay and exit. This verifies flat BMP output without render hooks, not texture reads, world transitions within one process or HUD rendering.
- The paired `UnionPair` probe builds and passes the PE32 x86 check. The deployment script built, ran all seven CTest tests, packaged the VDF and replaced only the prior diagnostic archive after verifying and backing it up. NoTR runtime verification was unavailable because the previous sandbox lacked the executable and game archives.
- In Steam Archolos, both passes from the same `Game_Loop` invocation wrote distinct, decodable 256 x 256 BMPs. Both were budget-truncated at 908/2634 leaves, with 10726 faces and 16627 covered pixels each. The textured pass decoded 32/32 attempted textures (the probe limit), texturing 6868 of the covered pixels. The user confirmed normal gameplay and exit. This verifies texture access via mounted VDFS without renderer hooks, not full coverage, repeated capture, or HUD rendering.
- The separate `UnionHud` probe built and passed all eight CTest checks. In Steam Archolos, two runs logged a successful texture upload and attachment of a `zCView` to the screen; the second run also logged view removal. The user confirmed that the static map was visible and the game did not crash. The probe installs no render detours. Live tracking, menu and inventory visibility, and recreation after a world load remain unverified.
- The updated `UnionHud` probe passed all eight CTest checks and was deployed to Steam Archolos with the static VDF backed up. In one game process, the log recorded 11 movement refreshes, removal and recreation of the view when reloading the same save, and final view removal on exit. The first capture after reloading used the same logged coordinates as the initial capture. The user confirmed the map updated while walking and returned to the saved position. All captures in this run were budget-truncated; transitions between different worlds and continuous scrolling remain unverified.

## Implementation limits and next checks

- `LoadGame`, `LoadSavegame` and `ChangeLevel` clear in-progress work before calling the engine. A nesting counter prevents capture during those calls. Post-render sampling additionally requires a player whose home world matches the session world and a nonempty leaf array. No worker reads engine memory or retains engine objects through loads.
- Each scan uses leaf X/Z bounds and deduplicates polygon addresses within one capture. It skips portal and ghost-occluder flags, fans engine polygons, and caps work at 250,000 scan steps and 20,000 distinct eligible polygons. The 1 ms scan deadline is soft: a single polygon can overrun it. Preview allocation, BMP serialization and disk writes are outside the timed scan. A truncated capture is marked in the log.
- Other world transitions, custom worlds, GD3D11, sustained performance and production HUD behavior are not verified. The current Y buffer selects the topmost surface; it does not select walkable interiors. Generated images are local diagnostics and are not distributed.
