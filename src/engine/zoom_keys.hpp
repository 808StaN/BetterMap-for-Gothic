#pragma once

#include <array>

namespace Gothic_II_Addon {
// Out, then in, in the same order as the settings menu.
std::array<int, 2> read_zoom_keys();
void install_zoom_key_menu_hook() noexcept;
void remove_zoom_key_menu_hook() noexcept;
void update_zoom_key_menu(bool in_menu);
}
