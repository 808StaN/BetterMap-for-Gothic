#include <Windows.h>
#include <ZenGin/zGothicAPI.h>

#include "core/log.hpp"
#include "engine/union_hud_probe.hpp"
#include "map/preview.hpp"

#include <utility>

namespace Gothic_II_Addon {
namespace {
zCView* view{};
zCView* parent{};

zCTexture* upload_preview(const minimap::Preview& preview) {
    auto* texture = zrenderer->CreateTexture();
    if (!texture) return nullptr;
    constexpr int size = minimap::Preview::size;
    zCTextureInfo info;
    info.texFormat = zRND_TEX_FORMAT_RGB_565;
    info.sizeX = info.refSizeX = info.sizeY = info.refSizeY = size;
    info.numMipMap = 1;
    texture->canBeCachedOut = false;
    texture->hasAlpha = false;
    if (!texture->Lock(zTEX_LOCK_WRITE)) {
        texture->Release();
        return nullptr;
    }
    void* buffer{};
    int pitch{};
    const bool ready = texture->SetTextureInfo(info) && texture->GetTextureBuffer(0, buffer, pitch) &&
        buffer && pitch >= size * 2 && texture->GetTextureInfo().texFormat == info.texFormat;
    if (ready) {
        for (int y = 0; y < size; ++y) {
            auto* row = reinterpret_cast<std::uint16_t*>(static_cast<unsigned char*>(buffer) + y * pitch);
            for (int x = 0; x < size; ++x) {
                const auto [r, g, b] = preview.pixel(x, y);
                row[x] = static_cast<std::uint16_t>(((r & 0xf8) << 8) | ((g & 0xfc) << 3) | (b >> 3));
            }
        }
    }
    if (texture->Unlock() && ready && texture->cacheState == zRES_CACHED_IN) return texture;
    texture->Release();
    return nullptr;
}
} // namespace

bool show_union_hud_probe(const minimap::Preview& preview) noexcept {
    if (!screen || !zrenderer) {
        log_line("union-hud: screen or renderer unavailable; view not attached");
        return false;
    }
    log_line("union-hud: starting preview texture upload");
    auto* texture = upload_preview(preview);
    if (!texture) {
        log_line("union-hud: preview texture upload failed");
        return false;
    }
    log_line("union-hud: texture uploaded; creating screen view");
    constexpr int edge = 7920;
    constexpr int height = 1536;
    // Scale X in the root view's virtual units so the panel stays square in pixels.
    const int width = screen->anx(screen->nay(height));
    zCView* panel{};
    try {
        if (width > 0 && width < edge) panel = new zCView(edge - width, 272, edge, 272 + height);
    } catch (...) {
        // The view uses the engine's class-specific allocator.
    }
    if (panel) {
        panel->InsertBack(texture);
        panel->SetColor(zCOLOR(255, 255, 255, 255));
        panel->SetTransparency(255);
        panel->SetAlphaBlendFunc(zRND_ALPHA_FUNC_NONE);
        const bool replacing = view != nullptr;
        remove_union_hud_probe();
        parent = screen;
        parent->InsertItem(panel);
        view = panel;
        log_line(replacing ? "union-hud: screen view refreshed" : "union-hud: screen view attached");
    } else {
        log_line("union-hud: could not create screen view");
    }
    texture->Release(); // InsertBack retains its own reference.
    return panel != nullptr;
}

void __cdecl remove_union_hud_probe() noexcept {
    auto* panel = std::exchange(view, nullptr);
    auto* root = std::exchange(parent, nullptr);
    if (!panel) return;
    if (root != screen) {
        log_line("union-hud: screen root changed; not touching the old view");
        return;
    }
    root->RemoveItem(panel);
    delete panel;
    log_line("union-hud: screen view removed");
}
} // namespace Gothic_II_Addon
