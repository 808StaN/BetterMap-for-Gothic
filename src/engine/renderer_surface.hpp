#pragma once

#include <ZenGin/zGothicAPI.h>

namespace BETTERMAP_ENGINE_NAMESPACE {
inline bool renderer_surface_lost([[maybe_unused]] zCRenderer& renderer) {
#ifdef __G1
    // G1 has no renderer-level surface-loss query. Texture locks still report failure.
    return false;
#else
    return renderer.GetSurfaceLost() != 0;
#endif
}
}
