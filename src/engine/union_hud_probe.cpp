#include <Windows.h>
#include <ZenGin/zGothicAPI.h>

#include "core/log.hpp"
#include "engine/union_hud_probe.hpp"
#include "map/hud_layout.hpp"

#include <algorithm>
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
int terrain_size{};
ULONGLONG next_upload{};
enum class InventoryBehavior { move_left = 0, keep_position = 1, hide = 2 };
bool hud_enabled = true;
bool preferred_on_left{};
InventoryBehavior inventory_behavior = InventoryBehavior::move_left;
bool show_during_dialogue{};
bool hud_visible = true;
bool hud_on_left{};
int hud_size_percent = 100;

constexpr int screen_extent = 8192;
constexpr int hud_margin = 272;
constexpr int hud_height = 2304;
constexpr minimap::HudDial minimum_dial{0.25};

struct HudDimensions {
    int width{}, height{}, texture_size{};
    bool operator==(const HudDimensions&) const = default;

    minimap::HudDial dial() const {
        return {(double(height) / hud_height - (1.0 - minimap::dial_radius)) / minimap::dial_radius};
    }
};

HudDimensions attached_dimensions{};

HudDimensions hud_dimensions() {
    const minimap::HudDial requested{hud_size_percent / 100.0};
    const int available_width = screen->nax(screen_extent) - 2 * screen->nay(hud_margin);
    const int height = (std::min)(int(std::lround(hud_height * requested.canvas_scale())),
        screen->any(available_width));
    if (height <= hud_height * minimum_dial.canvas_scale()) return {};
    const int pixels = screen->nay(height);
    if (pixels <= 0) return {};
    // Choose the closest power of two in scale, with a bounded upload cost.
    const int size = pixels >= 724 ? 1024 : pixels >= 362 ? 512 : pixels >= 181 ? 256 : 128;
    return {screen->anx(pixels), height, size};
}

int hud_x(int width) {
    // Virtual X and Y units scale with different screen dimensions.
    const int horizontal_margin = screen->anx(screen->nay(hud_margin));
    return hud_on_left ? horizontal_margin : screen_extent - horizontal_margin - width;
}

void set_panel_visibility() {
    view->SetAlphaBlendFunc(hud_visible && format == HudFormat::square ?
        zRND_ALPHA_FUNC_NONE : zRND_ALPHA_FUNC_BLEND);
    view->SetTransparency(hud_visible ? 255 : 0);
    if (bezel) bezel->SetTransparency(hud_visible ? 255 : 0);
}

template<int Size>
void write_terrain(void* buffer, int pitch, minimap::Vec3 position, minimap::Point heading,
        HudFormat mode, minimap::HudDial dial) {
    // The face keeps the same world span. Only the space behind the fixed-width rim changes.
    const double radius = minimap::union_hud_radius_world *
        (mode == HudFormat::square ? 1.0 : dial.terrain_window_scale());
    const double step = 2 * radius / Size;
    // Scale with the map face, excluding the fixed padding around the rim.
    const double marker_scale = 0.5 / dial.terrain_window_scale();
    constexpr int filter_radius = Size >= 512 ? 1 : Size == 256 ? 2 : 3;
    constexpr auto padding = filter_radius * minimap::tile_texel_world;
    static_assert(2 * (minimap::union_hud_radius_world * minimum_dial.terrain_window_scale() + padding)
        < 3 * minimap::hud_tile_side);
    const auto first = minimap::hud_tile_at(position.x - radius - padding, position.z - radius - padding);
    // The view plus filter support spans at most four tiles on either axis.
    const minimap::Preview* visible[4][4]{};
    for (int z = 0; z < 4; ++z) {
        for (int x = 0; x < 4; ++x) {
            const auto it = tiles.find({first.x + x, first.z + z});
            if (it != tiles.end()) visible[z][x] = &it->second;
        }
    }
    const auto fetch = [&](minimap::TileKey key, int x, int y) {
        const int tx = key.x - first.x, tz = key.z - first.z;
        const auto* tile = tx >= 0 && tx < 4 && tz >= 0 && tz < 4 ? visible[tz][tx] : nullptr;
        return tile ? tile->pixel(x, y) : minimap::Rgb{22, 23, 24};
    };

    std::array<std::array<minimap::TileTap, 2 * filter_radius + 1>, Size> x_taps;
    for (int x = 0; x < Size; ++x) {
        x_taps[x] = minimap::hud_filter_axis<filter_radius>(position.x - radius + (x + 0.5) * step);
    }
    for (int y = 0; y < Size; ++y) {
        auto* row = static_cast<unsigned char*>(buffer) + y * pitch;
        const auto z_taps = minimap::hud_filter_axis<filter_radius>(position.z + radius - (y + 0.5) * step);
        for (int x = 0; x < Size; ++x) {
            const auto color = minimap::hud_filter_pixel(x_taps[x], z_taps, fetch);
            const auto marked = minimap::hud_marker_pixel(color, heading, x, y, Size, marker_scale);
            if (mode == HudFormat::square) {
                const auto [r, g, b] = marked;
                reinterpret_cast<std::uint16_t*>(row)[x] = static_cast<std::uint16_t>(((r & 0xf8) << 8) | ((g & 0xfc) << 3) | (b >> 3));
            } else if (mode == HudFormat::layered) {
                reinterpret_cast<std::uint16_t*>(row)[x] = minimap::hud_terrain_argb1555(marked, x, y, Size, dial);
            } else {
                const auto pixel = Size == 256 && dial.scale == 1.0
                    ? minimap::hud_dial_pixel_256(marked, x, y)
                    : minimap::hud_dial_pixel(marked, x, y, Size, dial);
                if (mode == HudFormat::full_color) reinterpret_cast<std::uint32_t*>(row)[x] = pixel;
                else reinterpret_cast<std::uint16_t*>(row)[x] = minimap::hud_argb4444(pixel, x, y);
            }
        }
    }
}

zCTexture* upload_preview(minimap::Vec3 position, minimap::Point heading, HudFormat mode,
        int upload_size, minimap::HudDial geometry) {
    auto* texture = zrenderer->CreateTexture();
    if (!texture) return nullptr;
    const bool dial = mode != HudFormat::square;
    const bool full_color = mode == HudFormat::full_color;
    const bool layered = mode == HudFormat::layered;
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
            for (int x = 0; x < upload_size; ++x) row[x] = minimap::hud_bezel_argb4444(x, y, upload_size, geometry);
        }
    } else if (ready) {
        switch (upload_size) {
        case 1024: write_terrain<1024>(buffer, pitch, position, heading, mode, geometry); break;
        case 512: write_terrain<512>(buffer, pitch, position, heading, mode, geometry); break;
        case 256: write_terrain<256>(buffer, pitch, position, heading, mode, geometry); break;
        case 128: write_terrain<128>(buffer, pitch, position, heading, mode, geometry); break;
        }
    }
    const bool unlocked = texture->Unlock() != 0;
    if (unlocked && ready && texture->cacheState == zRES_CACHED_IN) return texture;
    if (dial) {
        char message[192];
        std::snprintf(message, sizeof(message), "union-hud: dial upload failed (size=%d format=%d actual=%d configured=%d buffer=%d pitch=%d unlock=%d cache=%u)",
            upload_size, int(info.texFormat), configured ? int(actual.texFormat) : -1, int(configured), int(allocated && buffer),
            pitch, int(unlocked), unsigned(texture->cacheState));
        log_line(message);
    }
    texture->Release();
    return nullptr;
}

void release_panel() noexcept {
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
}

bool attach_panel(HudDimensions dimensions, HudFormat mode, zCTexture* texture, zCTexture* rim_texture) {
    const int x = hud_x(dimensions.width);
    zCView* panel{};
    zCView* overlay{};
    try {
        panel = new zCView(x, hud_margin, x + dimensions.width, hud_margin + dimensions.height);
        if (rim_texture) overlay = new zCView(0, 0, screen_extent, screen_extent);
    } catch (...) {
        // The view uses the engine's class-specific allocator.
    }
    if (!panel || (rim_texture && !overlay)) {
        delete panel;
        log_line("union-hud: could not create screen view");
        return false;
    }
    panel->InsertBack(texture);
    panel->SetColor(zCOLOR(255, 255, 255, 255));
    if (overlay) {
        overlay->InsertBack(rim_texture);
        overlay->SetColor(zCOLOR(255, 255, 255, 255));
        overlay->SetAlphaBlendFunc(zRND_ALPHA_FUNC_BLEND);
    }
    release_panel();
    parent = screen;
    parent->InsertItem(panel);
    if (overlay) panel->InsertItem(overlay);
    view = panel;
    bezel = overlay;
    format = mode;
    attached_dimensions = dimensions;
    set_panel_visibility();
    return true;
}

bool rebuild_panel(HudDimensions dimensions, minimap::Vec3 position, minimap::Point heading) {
    const auto geometry = dimensions.dial();
    const auto try_upload = [&](HudFormat mode, int size) {
        auto* texture = upload_preview(position, heading, mode, size, geometry);
        if (!texture) return false;
        zCTexture* rim{};
        int rim_size = 0;
        if (mode == HudFormat::layered) {
            for (rim_size = std::clamp(dimensions.texture_size * 2, 256, 1024);
                    rim_size >= 256; rim_size /= 2) {
                rim = upload_preview({}, {}, HudFormat::bezel, rim_size, geometry);
                if (rim) break;
            }
        }
        const bool attached = (mode != HudFormat::layered || rim) && attach_panel(dimensions, mode, texture, rim);
        if (rim) rim->Release();
        texture->Release(); // InsertBack retains its own reference.
        if (attached) {
            terrain_size = size;
            char message[192];
            std::snprintf(message, sizeof(message), "union-hud: live screen view attached (size=%d%%, side=%dpx, terrain=%d, format=%d, bezel=%d)",
                hud_size_percent, screen->nay(dimensions.height), size, int(mode), rim_size);
            log_line(message);
        }
        return attached;
    };

    for (int size = dimensions.texture_size; size >= 128; size /= 2) {
        for (auto mode : {HudFormat::full_color, HudFormat::layered, HudFormat::dithered}) {
            if (try_upload(mode, size)) return true;
        }
    }
    return try_upload(HudFormat::square, 128);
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

bool refresh_union_hud_presentation() noexcept {
    const bool in_game = ogame && player;
    const bool in_inventory = in_game && player->inventory2.IsOpen();
    const bool hide_for_dialogue = in_game && !show_during_dialogue &&
        !oCInformationManager::GetInformationManager().HasFinished();
    const bool visible = hud_enabled && !hide_for_dialogue &&
        !(in_inventory && inventory_behavior == InventoryBehavior::hide);
    const bool on_left = preferred_on_left ||
        (in_inventory && inventory_behavior == InventoryBehavior::move_left);

    if (hud_on_left != on_left) {
        hud_on_left = on_left;
        if (view && parent == screen) {
            int width{}, height{};
            view->GetSize(width, height);
            view->SetPos(hud_x(width), hud_margin);
        }
    }
    if (hud_visible != visible) {
        hud_visible = visible;
        if (view && parent == screen) set_panel_visibility();
        if (visible) {
            tiles_changed = true;
            next_upload = 0;
        }
    }
    return visible;
}

void read_union_hud_options(bool menu_preview) {
    if (!zoptions) return;
    const zSTRING section("GothicMinimap");
    // The menu edits the temporary values; gameplay uses the committed ones.
    const int previous_read_mode = std::exchange(zoptions->m_bReadTemp, menu_preview ? 1 : 0);
    hud_enabled = zoptions->ReadInt(section, "ShowMinimap", 1) != 0;
    preferred_on_left = zoptions->ReadInt(section, "Position", 0) == 1;
    const int inventory = zoptions->ReadInt(section, "InventoryBehavior", 0);
    show_during_dialogue = zoptions->ReadInt(section, "DialogueBehavior", 0) == 1;
    const int size_index = zoptions->ReadInt(section, "MinimapSize", 2);
    zoptions->m_bReadTemp = previous_read_mode;

    hud_size_percent = size_index >= 0 && size_index <= 6 ? 50 + 25 * size_index : 100;
    switch (inventory) {
    case 1: inventory_behavior = InventoryBehavior::keep_position; break;
    case 2: inventory_behavior = InventoryBehavior::hide; break;
    default: inventory_behavior = InventoryBehavior::move_left; break;
    }

    if (menu_preview && view && parent == screen) refresh_union_hud_presentation();
}

void redraw_union_hud(minimap::Vec3 position, minimap::Vec3 direction) noexcept {
    if (tiles.empty() || !screen || !zrenderer) return;
    if (view && parent != screen) release_panel();
    const auto dimensions = hud_dimensions();
    if (dimensions.width <= 0) return;
    const bool rebuild = !view || dimensions != attached_dimensions;
    const auto now = GetTickCount64();
    if (now < next_upload) return;
    const auto heading = minimap::heading_on_map(direction);
    if (!rebuild && !tiles_changed && std::abs(position.x - last_position.x) < 8 &&
        std::abs(position.z - last_position.z) < 8 &&
        std::hypot(heading.x - last_heading.x, heading.y - last_heading.y) < 0.035) return;

    bool updated = false;
    if (rebuild) {
        updated = rebuild_panel(dimensions, position, heading);
    } else if (auto* texture = upload_preview(position, heading, format, terrain_size, dimensions.dial())) {
        view->InsertBack(texture);
        set_panel_visibility();
        texture->Release();
        updated = true;
    }
    if (!updated) {
        if (!upload_failed) log_line("union-hud: live texture upload failed");
        upload_failed = true;
        next_upload = now + 750;
        return;
    }
    upload_failed = false;
    next_upload = now + 34;
    last_position = position;
    last_heading = heading;
    tiles_changed = false;
}

void __cdecl remove_union_hud_probe() noexcept {
    tiles.clear();
    tiles_changed = false;
    next_upload = 0;
    upload_failed = false;
    release_panel();
}
} // namespace Gothic_II_Addon
