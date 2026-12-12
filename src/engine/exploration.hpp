#pragma once

#include "map/exploration.hpp"

#include <optional>
#include <span>
#include <deque>

namespace BETTERMAP_ENGINE_NAMESPACE {
void install_exploration_hooks() noexcept;
void remove_exploration_hooks() noexcept;
void reset_exploration() noexcept;
void begin_exploration_save_load() noexcept;
void set_exploration_enabled(bool enabled) noexcept;
void set_exploration_radius(int meters) noexcept;
void set_exploration_animations(bool enabled) noexcept;
int read_exploration_radius();
bool exploration_enabled() noexcept;
void browse_exploration(std::optional<std::uint64_t> world) noexcept;
void update_exploration(std::uint64_t world, minimap::Vec3 position, bool playing) noexcept;
std::uint64_t exploration_revision() noexcept;
const minimap::ExplorationTiles* exploration_tiles() noexcept;
minimap::ExplorationFogTile exploration_fog_tile(minimap::TileKey key, std::uint64_t now) noexcept;
bool exploration_visible(double x, double z) noexcept;
std::span<const minimap::ExplorationBand> exploration_bands();

inline constexpr std::uint64_t exploration_fade_ms = 250;
struct ExplorationFade {
    std::uint64_t start;
    minimap::ExplorationTiles tiles;
    std::vector<minimap::ExplorationBand> bands;

    unsigned fog_weight(std::uint64_t now) const noexcept {
        return now <= start ? 255 : 255 - minimap::hud_fade_weight(now - start, exploration_fade_ms);
    }
};
const std::deque<ExplorationFade>& exploration_fades() noexcept;
}
