# Technical implementation plan

1. Establish a pinned Win32 build and prove Union loads the DLL. Record exact runtime evidence and deployment steps.
2. Read the loaded BSP and player transform on the game thread. Produce an image of a local X/Z region, with a height buffer and diagnostic player marker. Test projection on synthetic geometry, then validate real output and level changes before building the HUD.
3. Prototype a 2D engine HUD that consumes CPU map tiles, independently of map generation. Verify dynamic texture upload, alpha masking, clipping, view lifetime, round aspect ratio, hide conditions and input on the original renderer and GD3D11 before committing to a render path.
4. Grow the local proof into cached outdoor tiles with an index and bounded CPU/texture memory. Budget extraction over frames, copy plain vertices/material classifications, and use workers only for owned data. Key persistent tiles by installation and mod namespace, effective loaded geometry fingerprint, generator/settings version, and tile coordinates. Test invalidation and corrupt/missing cache data. Do not reuse the world filename alone as a cache key.
5. Add floor-aware local maps: sector/portal hints, slope classification, local floor and ceiling samples, and connectivity from the player's floor. Test slopes, overlapping corridors, custom worlds without portals and explicit fallback behavior.
6. Only after the core is stable, consider exploration, optional markers, waypoints and a fullscreen map. Final packaging follows real runtime, renderer, resolution, transition and memory testing.
