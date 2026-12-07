#pragma once

#include "engine/world_map_npcs.hpp"

namespace Gothic_II_Addon {
// Called on the game thread while the map is open. The caller owns the texture.
zCTexture* upload_map_npc_portrait(oCWorld& world, MapNpcId id);
}
