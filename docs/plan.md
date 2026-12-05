# Technical implementation plan

1. Done: pinned Win32 build, safe deployment, and startup smoke test on Union 1.0m.
2. Done: diagnostic BSP extraction, X/Z projection, height buffer, and player heading marker. Verified same-world reload and a round trip between Khorinis and Jharkendar on Union 1.0m.
3. First circular BSP HUD works on the original renderer. Finish in-game visibility, heading, round-trip transition and resolution checks. Keep GD3D11 compatibility a separate verification step.
4. Grow the local proof into cached outdoor tiles with an index and bounded CPU/texture memory. Budget extraction over frames, copy plain vertices/material classifications, and use workers only for owned data. Key persistent tiles by installation and mod namespace, effective loaded geometry fingerprint, generator/settings version, and tile coordinates. Test invalidation and corrupt/missing cache data. Do not reuse the world filename alone as a cache key.
5. Add floor-aware local maps: sector/portal hints, slope classification, local floor and ceiling samples, and connectivity from the player's floor. Test slopes, overlapping corridors, custom worlds without portals and explicit fallback behavior.
6. Only after the core is stable, consider exploration, optional markers, waypoints and a fullscreen map. Final packaging follows real runtime, renderer, resolution, transition and memory testing.
