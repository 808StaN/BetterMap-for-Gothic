# Gothic Minimap

Native Union plugin for Gothic II: Night of the Raven 2.6 (fix), MSVC Win32. The project is developing a minimap based on the loaded world's geometry, without using inventory maps or hand-authored world coordinates.

**Current scope:** bootstrap DLL, G2A ABI guard, and startup logging. There is no HUD yet. See the [implementation plan](docs/plan.md) and [engine research](docs/research.md).

## Build and deploy

Requires Git, CMake 3.21+, Visual Studio 2022 or Build Tools 2022 with x86 C++ tools, a Windows SDK with x86 libraries, and an existing Union installation for testing. CMake downloads the pinned SDK sources on first configuration; no Visual Studio project or developer shell is needed.

```powershell
.\scripts\setup.ps1
.\scripts\build.ps1
.\scripts\deploy.ps1 -WhatIf
.\scripts\deploy.ps1
.\scripts\run.ps1
.\scripts\package.ps1
```

If discovery cannot pick one Union installation, pass `-GamePath` (the game root) or set `GOTHIC2_GAME_PATH` locally. Set `-GameArguments` on `run.ps1` to choose a mod profile when needed. Close Gothic before deployment. The deployment script writes only `System/Autorun/GothicMinimap.dll` in the game and refuses to replace an unknown DLL. Union is not bundled or installed by these scripts.

The build output is `build/g2a-x86/Release/GothicMinimap.dll`. Confirm the engine callback via a fresh `active: G2A oCGame::Init returned` entry in `System/GothicMinimap.log`. To uninstall, close Gothic and remove only the project's DLL and any project logs or map previews. No GD3D11 or mod support is claimed until tested separately.

The bootstrap was loaded and `oCGame::Init` logged in a local test copy with the official NoTR Primary Patch, Union 1.0m, and the original renderer. This is a startup smoke test, not a compatibility guarantee.
