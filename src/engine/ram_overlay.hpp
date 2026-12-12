#pragma once

#include <cstddef>
#include <unordered_set>

std::size_t bettermap_live_bytes() noexcept;

namespace BETTERMAP_ENGINE_NAMESPACE {
struct RamTiles {
    std::unordered_set<const void*> seen;
    std::size_t bytes{};

    template<class P> void add(const P& pixels) {
        if (pixels && seen.insert(pixels.get()).second)
            bytes += pixels->capacity() * sizeof((*pixels)[0]);
    }
};

inline constexpr int ram_line_count = 5;
inline char ram_lines[ram_line_count][64]{};
inline bool debug_shortcut_held{};
inline std::size_t hd_disk_files{};
void count_atlas_pixels(RamTiles& result);
void update_ram_overlay(std::size_t texture_bytes) noexcept;
void remove_ram_overlay() noexcept;
}
