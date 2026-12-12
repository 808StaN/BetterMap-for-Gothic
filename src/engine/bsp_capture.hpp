#pragma once

namespace BETTERMAP_ENGINE_NAMESPACE {
#ifdef GOTHIC_MINIMAP_UNION_BMP
void capture_union_bmp_once() noexcept;
#else
class oCGame;

// Game-thread only; begin/end may nest when loading a different world from a save.
void begin_minimap_load() noexcept;
void end_minimap_load() noexcept;
bool minimap_is_loading() noexcept;
void reset_minimap_capture() noexcept;
void set_flat_minimap(bool flat) noexcept;
void capture_minimap_frame(oCGame& game) noexcept;
#endif
}
