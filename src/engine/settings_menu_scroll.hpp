#pragma once

namespace BETTERMAP_ENGINE_NAMESPACE {
class zCMenu;

using SettingsMenuRender = void (__thiscall*)(zCMenu*);
void render_settings_menu(zCMenu& menu, SettingsMenuRender render);
bool scroll_settings_menu(zCMenu& menu, int key);
void install_settings_scrollbar_draw() noexcept;
void remove_settings_scrollbar_draw() noexcept;
void reset_settings_menu_scroll() noexcept;
}
