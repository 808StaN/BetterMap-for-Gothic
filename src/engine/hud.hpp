#pragma once

#include "map/preview.hpp"

namespace Gothic_II_Addon {

class oCGame;
class zCRnd_D3D;

void set_minimap_page(minimap::Preview&& preview, minimap::Region region) noexcept;
void clear_minimap_page() noexcept;
void release_minimap_hud() noexcept;
void draw_minimap_hud(oCGame& game, zCRnd_D3D& renderer) noexcept;

} // namespace Gothic_II_Addon
