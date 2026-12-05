# Engine research

| Reference | Availability, license, result |
| --- | --- |
| [Patrix9999/union-plugin-template at 42a8a0c](https://github.com/Patrix9999/union-plugin-template/tree/42a8a0cb61a5390696cdbcfe1a918c9e1b25b6f8) | Cloned for reference; no repo license found. Modern SDK pins, MSVC/CMake, `System/Autorun` and lifecycle examples in `src/Plugin.ipp`. No template files redistributed. |
| [TieruYT/UnionMinimap at 8433077](https://github.com/TieruYT/UnionMinimap/tree/84330772e1faa6477cdbc381561f4052d4a8518b) | Public; README refers to community rules without a named license. Uses legacy Union callbacks/SDK and a `zCView` radar, not a generated BSP floor plan. No code or assets copied. |
| [Union API at 167c557](https://gitlab.com/union-framework/union-api/-/tree/167c5573653a8d89c1fee01865b1ac4502935e3f), [Gothic API at 6e554b0](https://gitlab.com/union-framework/gothic-api/-/tree/6e554b0acb199c9544037fb7136e07fad44a2fc4) | Public BSD-3-Clause SDK repos; pinned pair. Gothic API provides `__G2A`, version detection and `SIGNATURE_OF`. We use the pinned Detours dependency directly to check the transaction result; the Union API detour wrapper at this pin discards it. |
| [GothicKit/ZenKit v1.3.0](https://github.com/GothicKit/ZenKit/tree/v1.3.0) | Public MIT, logo separately licensed. Offline `.ZEN` decoding is useful for tooling, but not necessary if the loaded BSP is accessible. `src/Mesh.cc` filters the convenience triangle list; raw geometry is needed for portal research. |
| [SaiyansKing/GD3D11 at 3e1e8d4](https://github.com/SaiyansKing/GD3D11/tree/3e1e8d496ee69301c155acd3d8a5149db5338904) | Archived GPLv3 renderer fork, extra HBAO+ terms. `D3D11Engine/zCBspTree.h` uses BSP leaf polygon lists for rendered LOD0 geometry, independently of camera culling. Its known issues mention G2 `DrawLine` flicker. No renderer code copied. |
| [Katharsas/ZenRen v0.13](https://github.com/Katharsas/ZenRen/tree/v0.13) | Public AGPLv3 standalone DX11 viewer; its grid batches are a reference for spatial indexing, not live engine compatibility. |

## Verified entry points

In the pinned Gothic API under `ZenGin/Gothic_II_Addon`: `Signature/oGame.h` and `API/oGame.h` declare `oCGame::Init`, `Render`, `LoadGame`, `LoadSavegame`, `ChangeLevel`, and `GetGameWorld`. `Render` is a render boundary, not a documented simulation callback. `TriggerChangeLevel` is not a loaded-world signal. `API/oWorld.h` holds `worldFilename`; `API/zGlobal.h` declares `player`; `API/zVob.h` exposes `GetPositionWorld()` and `GetAtVectorWorld()`.

`API/zWorld.h` embeds `zCBspTree`. In `API/zBsp.h`, `leafList/numLeafs`, `treePolyList/numPolys`, and each leaf's `polyList/numPolys` are distinct collections. `API/z3d.h` exposes the original polygon vertex array, count, material and flags; do not use temporary clipped vertices. These are source-level findings, not runtime guarantees.

## Generation choices

**Orthographic engine render:** possible research route for texture fidelity, but requires offscreen render-target setup, isolation of renderer state, and two renderer integrations. Not selected for the proof.

**CPU top-down rasterization:** selected for the first proof. Uses loaded static polygons and deterministic X/Z projection with Y depth. Independent of game renderer; roofs and mountain surfaces still obscure things below.

**Walkable surface sampling:** later for stairs and caves. Raycast and slope filtering are useful, but samples alone miss narrow or overlapping floors. Treat sector/portal names as hints, not proof of connectivity. Outdoor BSPs can have interior sectors, and custom worlds can be missing them.

**Spatial tiles:** preferred production layout over a single large texture. Query by bounds, cap tile memory, and defer texture upload. BSP leaves can contain shared polygons; deduplicate within a build. Placed VOB visuals are distinct from the static BSP.
