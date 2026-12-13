# BetterMap on Steam Workshop

Run these commands from the repository root in Windows PowerShell. The two
games share a VDF but have separate Workshop items. Both already exist;
use **Updates** for future releases.

| Game | Workshop ID |
| --- | --- |
| Gothic I | [3855509298](https://steamcommunity.com/sharedfiles/filedetails/?id=3855509298) |
| Gothic II | [3855509413](https://steamcommunity.com/sharedfiles/filedetails/?id=3855509413) |

## Prepare a release

Set the project version in `CMakeLists.txt`, then run:

```powershell
.\scripts\prepare-release.ps1
```

The script runs the MP build and tests, checks the DLL version, packages
`dist/BetterMap.vdf`, stages it under `workshop/content/Data/Plugins/` and
previews both uploads. It looks for GothicVDFS on PATH and in the Gothic II
Steam tools directory. Use `-VdfsTool` or `GOTHIC_VDFS_TOOL` for another location.

## First upload only

Sign in to Steam and accept the Workshop agreement. Run the scripts without
`-Upload` to check paths and arguments locally. **Adding `-Upload` creates a
new item.** If the result is unclear, check your Workshop files before retrying.

```powershell
.\workshop\publish-g1.bat
.\workshop\publish-g2.bat
```

Record each item ID from its Steam URL. Keep both items hidden during testing.
The uploader sets a short description and `graphics/preview.png`. Add the
localized BBCode from `descriptions/` and screenshots from `docs/screenshots/`
on Steam. Set the required item to [Union for G1](https://steamcommunity.com/sharedfiles/filedetails/?id=2787491081)
or [Union for G2](https://steamcommunity.com/sharedfiles/filedetails/?id=2787458679).

Subscribe and test each game through its Workshop launcher without a second
manual installation. Check the Union menu, F7, navigation, saving and reloading,
and map reuse after a restart before making the items public.

## Updates

Prepare the new release, then supply the existing item ID for each game.
Preview first and append `-Upload` to send the update. Updates replace the
content and preview, leaving the page title and localized descriptions alone.

```powershell
.\workshop\update-g1.bat -ModId 3855509298 -ChangeNote "Map fixes"
.\workshop\update-g2.bat -ModId 3855509413 -ChangeNote "Map fixes"
```

Use `-TagsOnly` to sync categories, search tags and interface languages from
`scripts/workshop.ps1` without sending the VDF or preview. Steam lists these
languages separately from translated descriptions. Append `-Upload` to apply.

```powershell
.\workshop\update-g1.bat -ModId 3855509298 -TagsOnly
.\workshop\update-g2.bat -ModId 3855509413 -TagsOnly
```
