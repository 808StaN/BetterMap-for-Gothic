#pragma once

#include "engine/world_map_npcs.hpp"

namespace Gothic_II_Addon {
inline constexpr int npc_portrait_size = 128;

// The game thread samples appearance and prepares at most one portrait per step.
void observe_map_npc_portrait(oCNpc& npc, MapNpcId id);
void prepare_map_npc_portrait(oCWorld& world, std::optional<MapNpcId> preferred);
zCTexture* map_npc_portrait_texture(MapNpcId id) noexcept;
void upload_map_npc_portrait(MapNpcId id);
void release_map_npc_portrait_texture() noexcept;
void reset_map_npc_portraits() noexcept;
}
