#pragma once

namespace Gothic_II_Addon {
class zCMenu;

using SettingsMenuRender = void (__thiscall*)(zCMenu*);
void render_settings_menu(zCMenu& menu, SettingsMenuRender render);
bool scroll_settings_menu(zCMenu& menu, int key);
void reset_settings_menu_scroll() noexcept;
}
