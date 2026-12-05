#pragma once

namespace minimap { class Preview; }

namespace Gothic_II_Addon {
void show_union_hud_probe(const minimap::Preview& preview) noexcept;
void __cdecl remove_union_hud_probe() noexcept;
}
