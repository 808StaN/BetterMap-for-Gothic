# BetterMap – World Map and Minimap for Gothic I & II

BetterMap is a Union plugin that adds a dynamic world map and minimap to Gothic I & II. Navigate the world with ease using built-in route planning, character search, and customizable map markers. Maps are generated automatically, without the need for in-game maps or additional map files.

For a more immersive experience, we recommend leaving **Exploration Mode** on. You'll uncover the map step by step as you travel. Prefer to see the entire world map from the start? Turn it off in **Union → Better Map**.

[Installation](#installation) · [Compatibility](#compatibility) · [Features](#features) · [Controls](#controls) · [Settings](#settings) · [FAQ](#faq)

![A route winding through the countryside outside Khorinis on the Gothic II world map](docs/screenshots/Gothic2_RouteWorldmap.jpg)

## Installation

1. Make sure **Union** is installed and enabled for the game or mod you want to play. On Steam, launch Gothic I through the Workshop launcher with Union enabled.
2. Close the game and copy **`BetterMap.vdf`** into `Data/Plugins/` inside the game's installation folder. Both games use the same file.
3. Start a new game or load a save. Press **F7** to open the world map. Open **Union → Better Map** to change the language, key bindings or minimap layout.

## Compatibility

BetterMap works with **Gothic I** and **Gothic II: Night of the Raven** and requires **Union**.

It has been tested with a wide range of mods and total conversions, including **Returning: New Balance**, **The Chronicles of Myrtana: Archolos**, and **Golden Gate**.

Since BetterMap generates maps directly from the game world, it should work with most mods out of the box, without any additional configuration or custom map files.

If you encounter any compatibility issues, please leave a comment on the **BetterMap Steam Workshop page** or [open an issue on GitHub](https://github.com/808StaN/BetterMap-for-Gothic/issues). Please include the mod name and version.

| Gothic I · Valley of Mines | The Chronicles of Myrtana · Archolos |
| :---: | :---: |
| [![The Colony with its camps, rivers and mountain paths](docs/screenshots/Gothic1_Worldmap.jpg)](docs/screenshots/Gothic1_Worldmap.jpg) | [![The coast, city and surrounding forests of Archolos](docs/screenshots/Archolos_Worldmap.jpg)](docs/screenshots/Archolos_Worldmap.jpg) |

## Features

### Automatic Map Generation & Caching

The first time you visit a world (ZEN), BetterMap generates its map and saves it to disk. On later visits, it loads the saved map instead of generating it again, even after you restart the game.

If BetterMap detects changes to the world or installed mods that make the saved map outdated, it automatically rebuilds the map.

### Find items

Open **Find items** on the world map. Select one or more categories, such as **Plants** and **Chests**, to mark them on the map. To find a specific item, type part of its inventory name or the shorter name you see in the world. Results show distance, quantity and whether a container is locked.

| Filter by category | Search by name |
| :---: | :---: |
| [![Plant and chest markers on the Gothic II map with both categories selected](docs/screenshots/Gothic2_ItemCategories.jpg)](docs/screenshots/Gothic2_ItemCategories.jpg) | [![Dragonroot search results listed by distance, with the closest plant 130 m away](docs/screenshots/Gothic2_ItemSearch.jpg)](docs/screenshots/Gothic2_ItemSearch.jpg) |

Search covers items on the ground and inside containers. With **Exploration Mode** enabled, results and category counts only include areas you've discovered.

Select **Chests** on its own to find non-empty containers. Hover over a chest or **Buried treasures** marker to preview its contents. Fixed dig rewards from Gothic II and the linked treasure chest in Archolos can be searched by name. Sites with no known reward show **Contents unknown**, distinct from confirmed empty sites.

Click a group to zoom in. Double-click an item marker, click a search result, or choose **Nearest** to plan a route. **Show on minimap** also displays matching items while you play. **Done** keeps your filters active; **Clear** removes them.

### Plan a route and follow it on the minimap

Press **F7** to open the map centered on your character. Drag to look around and scroll to zoom in. **Double-click** your destination, then close the map. The route appears on the minimap so you can follow it while playing.

When autorun is available, press **Enter** during gameplay to follow the route automatically. To clear the route, right-click on the world map.

![The circular minimap showing the active route while walking through Khorinis](docs/screenshots/Gothic2_RouteMinimap.jpg)

### Explore at your own pace

**Exploration Mode** starts enabled. It hides unexplored terrain and characters on both maps. You uncover the world as you travel, starting with a **25 m** discovery radius. You can adjust it from **10 to 100 m** in 5 m steps. Reducing the radius keeps everything you've already discovered.

Prefer to see the whole world? Turn Exploration Mode off. BetterMap keeps tracking your travels in the background, so you can switch back at any time.

| Exploration Mode | Interior view |
| :---: | :---: |
| [![Only the stretch of road already explored is visible](docs/screenshots/Gothic2_ExploreMode.jpg)](docs/screenshots/Gothic2_ExploreMode.jpg) | [![Interior rooms and corridors stand out against dimmed outdoor terrain](docs/screenshots/Gothic2_Interiors.jpg)](docs/screenshots/Gothic2_Interiors.jpg) |

Indoors, you can dim the surrounding terrain to make rooms and passages easier to read. Adjust the effect under **Appearance**.

### Find a character

Open **Find a character** or press **Ctrl + F** on the map. Type part of a name, then click a result or press **Enter** to plan a route in your current world. Use the **Non-enemies** and **Enemies** filters to reduce clutter.

Hover over a character marker to see their portrait, guild, health, and available trade and training options. Hold **Shift** to show expanded stats, including attack damage, spells, and protection.

| Search by name | Inspect a character |
| :---: | :---: |
| [![Character search results with distances and a route shortcut](docs/screenshots/Gothic2_CharacterSearch.jpg)](docs/screenshots/Gothic2_CharacterSearch.jpg) | [![Bennet's tooltip showing his portrait, guild, health, trade, smithing lesson, and expanded stats](docs/screenshots/Gothic2_BennetCharacterDetails.jpg)](docs/screenshots/Gothic2_BennetCharacterDetails.jpg) |

### Mark places worth revisiting

**Shift + left-click** a location to drop a pin. Pick an icon, give it a title and add a note, such as “Come back with a lockpick.” Open **Pins** to browse your markers. Pins appear on both maps and stay visible when you change floors.

![The Add pin window with a choice of icons, a title and a description](docs/screenshots/Gothic2_Pins.jpg)

### Browse worlds you've visited

Click **World Map** in the upper-left corner to switch between worlds visited in your current save. The current world comes first, and a gold diamond marks the map you're viewing.

On another world's map, character search takes you to the character's **last known position**. Routes and autorun are available only in the world you're in. Close and reopen the map to return to your character.

![The world selector with NEWWORLD and OLDWORLD available in the same Gothic II save](docs/screenshots/Gothic2_ZenSwap.jpg)

## Controls

Click **Controls** in the lower-left corner of the world map for a quick reminder.

| Default input | Action |
| --- | --- |
| **F7** | Open or close the world map |
| **Page Down / Page Up** | Zoom the minimap in / out |
| **Left-drag** | Pan the world map |
| **Mouse wheel** | Zoom the world map |
| **Double left-click** | Set a destination |
| **Right-click** | Clear the route |
| **Enter** during gameplay | Start autorun when available |
| **Ctrl + F** | Find a character |
| **Hover** over a marker | Show character or pin details |
| **Shift + left-click** | Add a pin or edit an existing one |
| **Shift + right-click** | Delete a pin |
| **Esc** | Close the current panel or map |

## Settings

Open **Union → Better Map**. Use **Left / Right** to change a setting. You can preview minimap size and Exploration Mode changes while the menu is open.

| Exploration and minimap | Controls and appearance |
| :---: | :---: |
| [![Language, exploration radius, minimap position, size and orientation settings](docs/screenshots/Gothic2_Settings1.jpg)](docs/screenshots/Gothic2_Settings1.jpg) | [![Key bindings, map animations and indoor darkening settings](docs/screenshots/Gothic2_Settings2.jpg)](docs/screenshots/Gothic2_Settings2.jpg) |

- **Minimap:** change its position, size and orientation. Choose how it behaves during combat, looting and dialogue.
- **Controls:** rebind the world map and minimap zoom keys if another mod uses the same shortcuts.
- **Appearance:** toggle map animations and adjust how much the surroundings darken indoors.
- **Language:** choose English, Polish, German, Russian, Ukrainian, Czech, Spanish, Italian, French or Hungarian. BetterMap uses the game's language on first launch and falls back to English. Available fonts may affect accents and Cyrillic text.

## FAQ

**Do I need to start a new game?**

No. You can load an existing save. BetterMap stores discoveries separately for each world in your save slot. Loading an earlier save restores the exploration progress from that save.

**Why does a world say “Revisit”?**

Your save lists the world, but BetterMap still needs to capture its terrain. Visit it again to fill in the map. When browsing another world, you can only zoom into details that were previously recorded there.

**Why does the map take time to appear on the first visit?**

BetterMap generates terrain as you play and caches it on disk for later sessions. Changing game or mod assets can trigger a rebuild.

**What if the minimap or settings are missing?**

Check that Union is active for the profile you launched and that `BetterMap.vdf` is in that installation's `Data/Plugins/` folder. Look for `registered G1` or `registered G2A` in `System/BetterMap.log`. If you report a problem, include your game and mod versions, renderer, the steps to reproduce it and the relevant log lines.

**How do I uninstall BetterMap?**

Close the game and remove `Data/Plugins/BetterMap.vdf`.

<details>
<summary><strong>For developers: build, package and verify</strong></summary>

On Windows, install Git, CMake 3.21+, Visual Studio 2022 or Build Tools 2022 with x86 C++ tools, and a Windows SDK with x86 libraries. CMake downloads the pinned SDK sources on first configuration. Use GothicVDFS to package the plugin and an existing Union installation for in-game testing.

```powershell
.\scripts\setup.ps1
.\scripts\build.ps1 -Game MP
.\scripts\package-vdf.ps1 -UnionHud -VdfsTool 'C:\path\to\GothicVDFS.exe'
```

The `MP` build combines both engine adapters in `NB_UNION_PLUGIN_ALLOWED_03.dll`. The package script produces `dist/BetterMap.vdf`. Automated checks cover map logic, language handling, disk caches and the PE32 x86 binary. Verify registration and rendering in each game separately.

For single-engine troubleshooting, use `-Game G1` or `-Game G2A` and package with `-G1Hud` or `-G2AHud`, respectively.

[Diagnostic builds](docs/diagnostics.md) · [Verification record](docs/verification.md) · [Engine research](docs/research.md) · [Implementation plan](docs/plan.md)

</details>
