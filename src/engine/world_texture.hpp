#pragma once

#include "map/texture.hpp"
#include <string>

namespace BETTERMAP_ENGINE_NAMESPACE {

class zCTexture;

// Resolves the compiled asset in the mounted game data and copies a mip on the game thread.
minimap::Texture read_world_texture(const zCTexture& source);
std::string compiled_world_texture_name(const zCTexture& source);
std::string compiled_texture_name(const char* name);
minimap::Texture read_compiled_world_texture(const std::string& compiled, const char** failure = nullptr,
    unsigned target_side = 32);

}
