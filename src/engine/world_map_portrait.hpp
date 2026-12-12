#pragma once

#include "engine/world_map_npcs.hpp"
#include "engine/world_map_disk.hpp"
#include "map/world_map.hpp"

namespace BETTERMAP_ENGINE_NAMESPACE {
struct NpcPortraitTexture {
    zCTexture* texture;
    minimap::MapRect uv;
};

// The game thread samples appearance and prepares at most one portrait per step.
void observe_map_npc_portrait(oCNpc& npc, MapNpcId id);
void prepare_map_npc_portrait(oCWorld& world, std::optional<MapNpcId> preferred);
std::optional<NpcPortraitTexture> map_npc_portrait_texture(MapNpcId id) noexcept;
void upload_map_npc_portrait(MapNpcId id);
std::uint64_t map_npc_portrait_key(MapNpcId id) noexcept;
void upload_saved_portrait(std::uint64_t key);
std::optional<NpcPortraitTexture> saved_portrait_texture(std::uint64_t key) noexcept;
void release_map_npc_portrait_texture() noexcept;
void reset_map_npc_portraits() noexcept;
}
