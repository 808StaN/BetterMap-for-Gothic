#include <Windows.h>
#include <ZenGin/zGothicAPI.h>

#include "core/log.hpp"
#include "engine/hud.hpp"
#include "map/hud_layout.hpp"

#include <array>
#include <cmath>
#include <cstdio>
#include <optional>
#include <utility>

namespace BETTERMAP_ENGINE_NAMESPACE {
namespace {

using minimap::Point;
using minimap::Vec3;

struct PendingPage { minimap::Preview image; minimap::Region region; };
std::optional<PendingPage> pending_page;
zCTexture* map_texture{};
zCTexture* bezel_texture{};
zCTexture* arrow_texture{};
minimap::Region current_region{};
bool attempted_art{};

void release(zCTexture*& texture) noexcept {
    if (auto* ptr = std::exchange(texture, nullptr)) ptr->Release();
}

template<class Pixel>
zCTexture* upload(zCRenderer& renderer, int size, bool alpha, Pixel pixel) {
    auto* texture = renderer.CreateTexture();
    if (!texture) return nullptr;
    zCTextureInfo info;
    // Stock ZenGin creates 16-bit surfaces for these formats. Never assume a 32-bit pitch.
    info.texFormat = alpha ? zRND_TEX_FORMAT_ARGB_4444 : zRND_TEX_FORMAT_RGB_565;
    info.sizeX = info.refSizeX = info.sizeY = info.refSizeY = size;
    info.numMipMap = 1;

    // The unnamed resource has no file backing; keep its single surface resident.
    texture->canBeCachedOut = false;
    texture->hasAlpha = alpha;
    if (!texture->Lock(zTEX_LOCK_WRITE)) {
        release(texture);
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
                const auto p = pixel(x, y);
                row[x] = static_cast<std::uint16_t>(alpha
                    ? ((p >> 16) & 0xf000) | ((p >> 12) & 0x0f00) | ((p >> 8) & 0x00f0) | ((p >> 4) & 0x000f)
                    : ((p >> 8) & 0xf800) | ((p >> 5) & 0x07e0) | ((p >> 3) & 0x001f));
            }
        }
    }
    const auto unlocked = texture->Unlock();
    if (!unlocked || !ready || texture->cacheState != zRES_CACHED_IN) {
        char message[128];
        std::snprintf(message, sizeof(message), "HUD texture %d upload failed (format=%d, pitch=%d, unlock=%d, cache=%u)",
            size, info.texFormat, pitch, unlocked, unsigned(texture->cacheState));
        log_line(message);
        release(texture);
    }
    return texture;
}

bool can_draw(oCGame& game) {
    if (game.inLoadSaveGame || game.inLevelChange || game.load_screen || game.save_screen ||
        game.IsOnPause() || !game.showPlayerStatus || zCMenu::GetActive() || zCCSCamera::playing) return false;
    const auto* world = game.GetGameWorld();
    return world && player && player->GetHomeWorld() == world && !player->inventory2.IsOpen() &&
        (!gameMan || !gameMan->videoPlayer || !gameMan->videoPlayer->IsPlaying()) &&
        (!world->csPlayer || !world->csPlayer->GetPlayingGlobalCutscene()) &&
        oCInformationManager::GetInformationManager().HasFinished();
}

Vec3 copy_vector(const zVEC3& v) { return {v[0], v[1], v[2]}; }

zTRndSimpleVertex vertex(Point p, Point uv) {
    return {zVEC2(float(p.x), float(p.y)), 1.0f, zVEC2(float(uv.x), float(uv.y)), zCOLOR(255, 255, 255, 255)};
}

void draw_square(zCRenderer& renderer, zCTexture* tex, Point center, float half, Point up) {
    constexpr Point uv[]{{0, 0}, {1, 0}, {1, 1}, {0, 1}};
    std::array<zTRndSimpleVertex, 4> quad;
    for (unsigned i = 0; i < quad.size(); ++i) {
        const auto x = (2 * uv[i].x - 1) * half, y = (1 - 2 * uv[i].y) * half;
        quad[i] = vertex({center.x - up.y * x + up.x * y, center.y + up.x * x + up.y * y}, uv[i]);
    }
    renderer.DrawPolySimple(tex, quad.data(), static_cast<int>(quad.size()));
}

void draw_map(zCRenderer& renderer, minimap::HudLayout hud, minimap::TextureWindow window) {
    // Stock DrawPolySimple writes into a fixed transformed-vertex scratch buffer.
    constexpr int segments = 36;
    static_assert(segments + 2 <= zMAX_POLY_CLIP_VERTS);
    static const auto rim = [] {
        std::array<Point, segments> points;
        for (int i = 0; i < segments; ++i) {
            const auto theta = 6.283185307179586 * i / segments;
            points[i] = {std::cos(theta), std::sin(theta)};
        }
        return points;
    }();
    const auto radius = hud.half * minimap::dial_radius;
    std::array<zTRndSimpleVertex, segments + 2> fan;
    fan[0] = vertex(hud.center, window.center);
    for (int i = 0; i < segments; ++i) {
        const auto [x, y] = rim[i];
        fan[i + 1] = vertex({hud.center.x + x * radius, hud.center.y + y * radius},
            {window.center.x + x * window.radius, window.center.y + y * window.radius});
    }
    fan.back() = fan[1];
    renderer.DrawPolySimple(map_texture, fan.data(), static_cast<int>(fan.size()));
}

} // namespace

void set_minimap_page(minimap::Preview&& preview, minimap::Region region) noexcept {
    pending_page.emplace(PendingPage{std::move(preview), region});
}

void clear_minimap_page() noexcept {
    pending_page.reset();
    release(map_texture);
}

void release_minimap_hud() noexcept {
    clear_minimap_page();
    release(arrow_texture);
    release(bezel_texture);
    attempted_art = false;
}

void draw_minimap_hud(oCGame& game, zCRnd_D3D& renderer) noexcept {
    if (&renderer != zrenderer || (!pending_page && !map_texture) || renderer.GetSurfaceLost() || !can_draw(game)) return;
    if (pending_page) {
        auto* next = upload(renderer, minimap::Preview::size, false, [](int x, int y) {
            const auto [r, g, b] = pending_page->image.pixel(x, y);
            return 0xff000000u | (std::uint32_t(r) << 16) | (std::uint32_t(g) << 8) | b;
        });
        if (next) {
            release(map_texture);
            map_texture = next;
            current_region = pending_page->region;
        } else {
            log_line("HUD could not upload the BSP surface");
        }
        pending_page.reset();
    }
    if (!map_texture) return;
    if (!attempted_art) {
        attempted_art = true;
        bezel_texture = upload(renderer, minimap::bezel_size, true, minimap::bezel_pixel);
        arrow_texture = upload(renderer, minimap::arrow_size, true, minimap::arrow_pixel);
        if (!bezel_texture || !arrow_texture) log_line("HUD could not upload the bezel or arrow surface");
    }

    minimap::TextureWindow window;
    const auto layout = minimap::hud_layout(renderer.vid_xdim, renderer.vid_ydim);
    if (layout.half <= 0 || !minimap::map_window(current_region, copy_vector(player->GetPositionWorld()), window)) return;

    const auto alpha = renderer.GetAlphaBlendFunc();
    const auto alpha_source = renderer.GetAlphaBlendSource();
    const auto depth_compare = renderer.GetZBufferCompare();
    const auto depth_write = renderer.GetZBufferWriteEnabled();
    const auto fog = renderer.GetFog();
    renderer.SetZBufferWriteEnabled(false);
    renderer.SetZBufferCompare(zRND_ZBUFFER_CMP_ALWAYS);
    renderer.SetFog(false);
    renderer.SetAlphaBlendSource(zRND_ALPHA_SOURCE_MATERIAL);
    renderer.SetAlphaBlendFunc(zRND_ALPHA_FUNC_NONE);
    draw_map(renderer, layout, window);
    renderer.SetAlphaBlendFunc(zRND_ALPHA_FUNC_MAT_DEFAULT);
    if (bezel_texture) draw_square(renderer, bezel_texture, layout.center, layout.half, {0, -1});
    const auto up = minimap::heading_on_map(copy_vector(player->GetAtVectorWorld()));
    if (arrow_texture && (up.x != 0 || up.y != 0))
        draw_square(renderer, arrow_texture, layout.center, layout.half * 0.13f, up);
    renderer.SetAlphaBlendSource(alpha_source);
    renderer.SetAlphaBlendFunc(alpha);
    renderer.SetFog(fog);
    renderer.SetZBufferCompare(depth_compare);
    renderer.SetZBufferWriteEnabled(depth_write);
}

} // namespace BETTERMAP_ENGINE_NAMESPACE
