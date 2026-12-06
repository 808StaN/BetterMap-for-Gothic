#include <Windows.h>
#include <ZenGin/zGothicAPI.h>

#include "core/log.hpp"
#include "engine/union_hud_probe.hpp"
#include "map/hud_layout.hpp"

#include <array>
#include <cmath>
#include <cstdio>
#include <map>
#include <utility>

namespace Gothic_II_Addon {
namespace {
zCView* view{};
zCView* bezel{};
zCView* parent{};
std::map<minimap::TileKey, minimap::Preview> tiles;
minimap::Vec3 last_position{};
minimap::Point last_heading{};
bool tiles_changed{};
bool upload_failed{};
enum class HudFormat { full_color, layered, dithered, square, bezel };
HudFormat format{};
ULONGLONG next_upload{};

zCTexture* upload_preview(minimap::Vec3 position, minimap::Point heading, HudFormat mode) {
    auto* texture = zrenderer->CreateTexture();
    if (!texture) return nullptr;
    constexpr int size = minimap::union_hud_terrain_size;
    constexpr int dial_size = 256;
    const bool dial = mode != HudFormat::square;
    const bool full_color = mode == HudFormat::full_color;
    const bool layered = mode == HudFormat::layered;
    const int upload_size = dial ? dial_size : 128;
    zCTextureInfo info;
    info.texFormat = full_color ? zRND_TEX_FORMAT_ARGB_8888 :
        layered ? zRND_TEX_FORMAT_ARGB_1555 :
        dial ? zRND_TEX_FORMAT_ARGB_4444 : zRND_TEX_FORMAT_RGB_565;
    info.sizeX = info.refSizeX = info.sizeY = info.refSizeY = upload_size;
    info.numMipMap = 1;
    texture->canBeCachedOut = false;
    texture->hasAlpha = dial;
    if (!texture->Lock(zTEX_LOCK_WRITE)) {
        texture->Release();
        return nullptr;
    }
    void* buffer{};
    int pitch{};
    const bool configured = texture->SetTextureInfo(info) != 0;
    const bool allocated = configured && texture->GetTextureBuffer(0, buffer, pitch);
    const auto actual = configured ? texture->GetTextureInfo() : info;
    const bool ready = allocated && buffer && pitch >= upload_size * (full_color ? 4 : 2) &&
        actual.texFormat == info.texFormat && actual.sizeX == upload_size && actual.sizeY == upload_size;
    if (ready && mode == HudFormat::bezel) {
        for (int y = 0; y < upload_size; ++y) {
            auto* row = reinterpret_cast<std::uint16_t*>(static_cast<unsigned char*>(buffer) + y * pitch);
            for (int x = 0; x < upload_size; ++x) row[x] = minimap::hud_bezel_argb4444(x, y);
        }
    } else if (ready) {
        constexpr double radius = minimap::union_hud_radius_world;
        constexpr double step = 2 * radius / size;
        static_assert(step == 3 * minimap::tile_texel_world);
        const auto first = minimap::hud_tile_at(position.x - radius, position.z - radius);
        // A 72 m view spans at most four 32 m tiles on either axis.
        const minimap::Preview* visible[4][4]{};
        for (int z = 0; z < 4; ++z) {
            for (int x = 0; x < 4; ++x) {
                const auto it = tiles.find({first.x + x, first.z + z});
                if (it != tiles.end()) visible[z][x] = &it->second;
            }
        }
        std::array<std::array<minimap::TileTap, 4>, size> x_taps;
        for (int x = 0; x < size; ++x) x_taps[x] = minimap::hud_filter_axis(position.x - radius + x * step);
        const auto fetch = [&](minimap::TileKey key, int x, int y) {
            const int tx = key.x - first.x, tz = key.z - first.z;
            const auto* tile = tx >= 0 && tx < 4 && tz >= 0 && tz < 4 ? visible[tz][tx] : nullptr;
            return tile ? tile->pixel(x, y) : minimap::Rgb{22, 23, 24};
        };
        std::array<minimap::Rgb, size * size> terrain;
        for (int y = 0; y < size; ++y) {
            const auto z_taps = minimap::hud_filter_axis(position.z + radius - (y + 1) * step);
            for (int x = 0; x < size; ++x) {
                terrain[y * size + x] = minimap::hud_filter_pixel(x_taps[x], z_taps, fetch);
            }
        }
        {
            // Resample the filtered terrain to the supported upload dimensions.
            for (int y = 0; y < upload_size; ++y) {
                auto* row = static_cast<unsigned char*>(buffer) + y * pitch;
                const double fy = (y + 0.5) * size / upload_size - 0.5;
                const int iy = std::clamp(int(std::floor(fy)), 0, size - 1), ny = std::clamp(int(std::floor(fy)) + 1, 0, size - 1);
                const double wy = fy - std::floor(fy);
                for (int x = 0; x < upload_size; ++x) {
                    const double fx = (x + 0.5) * size / upload_size - 0.5;
                    const int ix = std::clamp(int(std::floor(fx)), 0, size - 1), nx = std::clamp(int(std::floor(fx)) + 1, 0, size - 1);
                    const double wx = fx - std::floor(fx);
                    const auto a = terrain[iy * size + ix], b = terrain[iy * size + nx];
                    const auto c = terrain[ny * size + ix], d = terrain[ny * size + nx];
                    const auto mix = [&](auto channel) {
                        return std::uint8_t((1 - wy) * ((1 - wx) * (a.*channel) + wx * (b.*channel)) +
                            wy * ((1 - wx) * (c.*channel) + wx * (d.*channel)) + 0.5);
                    };
                    const minimap::Rgb color{mix(&minimap::Rgb::r), mix(&minimap::Rgb::g), mix(&minimap::Rgb::b)};
                    const auto marked = minimap::hud_marker_pixel(color, heading, x, y, upload_size, 2.0 / 3.0);
                    if (layered) {
                        reinterpret_cast<std::uint16_t*>(row)[x] = minimap::hud_terrain_argb1555(marked, x, y);
                    } else if (dial) {
                        const auto pixel = minimap::hud_dial_pixel_256(marked, x, y);
                        if (full_color) reinterpret_cast<std::uint32_t*>(row)[x] = pixel;
                        else reinterpret_cast<std::uint16_t*>(row)[x] = minimap::hud_argb4444(pixel, x, y);
                    } else {
                        const auto [r, g, b] = marked;
                        reinterpret_cast<std::uint16_t*>(row)[x] = static_cast<std::uint16_t>(((r & 0xf8) << 8) | ((g & 0xfc) << 3) | (b >> 3));
                    }
                }
            }
        }
    }
    const bool unlocked = texture->Unlock() != 0;
    if (unlocked && ready && texture->cacheState == zRES_CACHED_IN) return texture;
    if (dial) {
        char message[192];
        std::snprintf(message, sizeof(message), "union-hud: dial upload failed (format=%d actual=%d configured=%d buffer=%d pitch=%d unlock=%d cache=%u)",
            int(info.texFormat), configured ? int(actual.texFormat) : -1, int(configured), int(allocated && buffer),
            pitch, int(unlocked), unsigned(texture->cacheState));
        log_line(message);
    }
    texture->Release();
    return nullptr;
}
} // namespace

bool has_union_hud_tile(minimap::TileKey key) noexcept { return tiles.contains(key); }

void set_union_hud_tile(minimap::TileKey key, minimap::Preview&& preview) {
    tiles_changed |= tiles.try_emplace(key, std::move(preview)).second;
}

void trim_union_hud_tiles(minimap::TileKey center) noexcept {
    tiles_changed |= std::erase_if(tiles, [&](const auto& entry) {
        return std::abs(entry.first.x - center.x) > 3 || std::abs(entry.first.z - center.z) > 3;
    }) != 0;
}

void redraw_union_hud(minimap::Vec3 position, minimap::Vec3 direction) noexcept {
    if (tiles.empty() || !screen || !zrenderer) return;
    if (view && parent != screen) {
        view = bezel = parent = nullptr;
        log_line("union-hud: screen root changed; not touching the old view");
    }
    const auto now = GetTickCount64();
    if (now < next_upload) return;
    const auto heading = minimap::heading_on_map(direction);
    if (view && !tiles_changed && std::abs(position.x - last_position.x) < 8 &&
        std::abs(position.z - last_position.z) < 8 &&
        std::hypot(heading.x - last_heading.x, heading.y - last_heading.y) < 0.035) return;

    next_upload = now + 34;
    auto* texture = upload_preview(position, heading, format);
    if (!texture && !view && format == HudFormat::full_color) {
        format = HudFormat::layered;
        log_line("union-hud: ARGB8888 rejected; trying ARGB1555 terrain and ARGB4444 bezel");
        texture = upload_preview(position, heading, format);
    }
    zCTexture* rim_texture{};
    if (texture && !view && format == HudFormat::layered) {
        rim_texture = upload_preview({}, {}, HudFormat::bezel);
        if (!rim_texture) {
            texture->Release();
            texture = nullptr;
        }
    }
    if (!texture && !view && format == HudFormat::layered) {
        format = HudFormat::dithered;
        log_line("union-hud: layered upload rejected; trying dithered ARGB4444 dial");
        texture = upload_preview(position, heading, format);
    }
    if (!texture && !view && format == HudFormat::dithered) {
        format = HudFormat::square;
        log_line("union-hud: ARGB4444 dial rejected; trying RGB565 square fallback");
        texture = upload_preview(position, heading, format);
    }
    if (!texture) {
        if (!upload_failed) log_line("union-hud: live texture upload failed");
        upload_failed = true;
        next_upload = now + 750;
        return;
    }
    upload_failed = false;
    const bool square_fallback = format == HudFormat::square;
    if (view) {
        view->InsertBack(texture);
        view->SetAlphaBlendFunc(square_fallback ? zRND_ALPHA_FUNC_NONE : zRND_ALPHA_FUNC_BLEND);
    } else {
        constexpr int edge = 7920;
        constexpr int height = 2304;
        // Convert the height to horizontal virtual units to keep the view square.
        const int width = screen->anx(screen->nay(height));
        zCView* panel{};
        zCView* overlay{};
        try {
            if (width > 0 && width < edge) panel = new zCView(edge - width, 272, edge, 272 + height);
            if (panel && rim_texture) overlay = new zCView(0, 0, 8192, 8192);
        } catch (...) {
            // The view uses the engine's class-specific allocator.
        }
        if (rim_texture && !overlay) {
            delete std::exchange(panel, nullptr);
            format = HudFormat::dithered;
        }
        if (panel) {
            panel->InsertBack(texture);
            panel->SetColor(zCOLOR(255, 255, 255, 255));
            panel->SetTransparency(255);
            panel->SetAlphaBlendFunc(square_fallback ? zRND_ALPHA_FUNC_NONE : zRND_ALPHA_FUNC_BLEND);
            parent = screen;
            parent->InsertItem(panel);
            view = panel;
            if (overlay) {
                overlay->InsertBack(rim_texture);
                overlay->SetColor(zCOLOR(255, 255, 255, 255));
                overlay->SetTransparency(255);
                overlay->SetAlphaBlendFunc(zRND_ALPHA_FUNC_BLEND);
                panel->InsertItem(overlay);
                bezel = overlay;
            }
            log_line(square_fallback ? "union-hud: live screen view attached (RGB565 128)" :
                format == HudFormat::full_color ? "union-hud: live screen view attached (ARGB8888 256)" :
                overlay ? "union-hud: live screen view attached (ARGB1555 terrain + ARGB4444 bezel)" :
                "union-hud: live screen view attached (dithered ARGB4444 256; bezel sampled at 512)");
        } else {
            log_line("union-hud: could not create screen view");
            next_upload = now + 750;
        }
    }
    if (rim_texture) rim_texture->Release();
    texture->Release(); // InsertBack retains its own reference.
    if (view) {
        last_position = position;
        last_heading = heading;
        tiles_changed = false;
    }
}

void __cdecl remove_union_hud_probe() noexcept {
    tiles.clear();
    tiles_changed = false;
    next_upload = 0;
    upload_failed = false;
    format = HudFormat::full_color;
    auto* panel = std::exchange(view, nullptr);
    auto* overlay = std::exchange(bezel, nullptr);
    auto* root = std::exchange(parent, nullptr);
    if (!panel) return;
    if (root != screen) {
        log_line("union-hud: screen root changed; not touching the old view");
        return;
    }
    if (overlay) {
        panel->RemoveItem(overlay);
        delete overlay;
    }
    root->RemoveItem(panel);
    delete panel;
    log_line("union-hud: screen view removed");
}
} // namespace Gothic_II_Addon
