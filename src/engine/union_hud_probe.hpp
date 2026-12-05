#pragma once

namespace minimap { class Preview; }

namespace Gothic_II_Addon {
bool show_union_hud_probe(const minimap::Preview& preview) noexcept;
void __cdecl remove_union_hud_probe() noexcept;
void update_union_hud_probe() noexcept;
void __cdecl begin_union_hud_load() noexcept;
void __cdecl end_union_hud_load() noexcept;
}
