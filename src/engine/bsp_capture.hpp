#pragma once

namespace Gothic_II_Addon {
class oCGame;

// Game-thread only; begin/end may nest when loading a different world from a save.
void begin_minimap_load() noexcept;
void end_minimap_load() noexcept;
bool minimap_is_loading() noexcept;
void reset_minimap_capture() noexcept;
void set_flat_minimap(bool flat) noexcept;
void capture_minimap_frame(oCGame& game) noexcept;
}
