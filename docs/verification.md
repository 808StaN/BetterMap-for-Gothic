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

## Implementation limits and next checks

- `LoadGame`, `LoadSavegame` and `ChangeLevel` clear in-progress work before calling the engine. A nesting counter prevents capture during those calls. Post-render sampling additionally requires a player whose home world matches the session world and a nonempty leaf array. No worker reads engine memory or retains engine objects through loads.
- Each scan uses leaf X/Z bounds and deduplicates polygon addresses within one capture. It skips portal and ghost-occluder flags, fans engine polygons, and caps work at 250,000 scan steps and 20,000 distinct eligible polygons. The 1 ms scan deadline is soft: a single polygon can overrun it. Preview allocation, BMP serialization and disk writes are outside the timed scan. A truncated capture is marked in the log.
- Other world transitions, custom worlds, GD3D11, sustained performance and production HUD behavior are not verified. The current Y buffer selects the topmost surface; it does not select walkable interiors. Generated images are local diagnostics and are not distributed.
