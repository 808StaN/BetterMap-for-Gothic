#pragma once

namespace Gothic_II_Addon {
class oCGame;

// Game-thread only; begin/end may nest when loading a different world from a save.
void begin_minimap_load() noexcept;
void end_minimap_load() noexcept;
void capture_minimap_frame(oCGame& game) noexcept;
}
