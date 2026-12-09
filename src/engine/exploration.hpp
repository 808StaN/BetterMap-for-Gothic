#pragma once

#include "map/exploration.hpp"

#include <span>

namespace Gothic_II_Addon {
void install_exploration_hooks() noexcept;
void remove_exploration_hooks() noexcept;
void reset_exploration() noexcept;
void begin_exploration_save_load() noexcept;
void set_exploration_enabled(bool enabled) noexcept;
bool exploration_enabled() noexcept;
void update_exploration(std::uint64_t world, minimap::Vec3 position, bool playing) noexcept;
std::uint64_t exploration_revision() noexcept;
std::uint64_t exploration_tile(minimap::TileKey key) noexcept;
bool exploration_visible(double x, double z) noexcept;
std::span<const minimap::ExplorationBand> exploration_bands();
}
