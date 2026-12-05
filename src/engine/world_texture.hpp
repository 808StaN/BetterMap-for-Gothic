#pragma once

#include "map/texture.hpp"

namespace Gothic_II_Addon {

class zCTexture;

// Resolves the compiled asset in the mounted game data and copies a mip on the game thread.
minimap::Texture read_world_texture(const zCTexture& source);

}
