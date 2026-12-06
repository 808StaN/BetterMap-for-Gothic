#pragma once

#include <array>

namespace Gothic_II_Addon {
// Zoom out, zoom in, world map, in the same order as the settings menu.
std::array<int, 3> read_map_keys();
void install_zoom_key_menu_hook() noexcept;
void remove_zoom_key_menu_hook() noexcept;
void update_zoom_key_menu();
}
