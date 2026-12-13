#pragma once

#include <cstring>

namespace BETTERMAP_ENGINE_NAMESPACE {

// These helper meshes cap underground rooms. Their diffuse colour is not terrain.
inline bool sun_blocker_name(const char* name) noexcept {
    constexpr char prefix[] = "SUN_BLOCKER";
    constexpr auto length = sizeof(prefix) - 1;
    return name && _strnicmp(name, prefix, length) == 0 &&
        (name[length] == '\0' || name[length] == '_');
}

template<class Material>
bool sun_blocker(const Material* material) {
    return material && sun_blocker_name(material->GetName().ToChar());
}

}
