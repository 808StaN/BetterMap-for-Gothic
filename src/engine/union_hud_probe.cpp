#include <Windows.h>
#include <ZenGin/zGothicAPI.h>

#include "core/log.hpp"
#include "engine/union_hud_probe.hpp"
#include "map/hud_layout.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstdio>
#include <cstring>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <thread>
#include <utility>
#include <vector>

namespace Gothic_II_Addon {
namespace {
zCView* view{};
zCView* bezel{};
zCView* parent{};
zCView* zoom_notice{};
ULONGLONG zoom_notice_until{};
int zoom_notice_percent{};
zCTexture* front_texture{};
zCTexture* spare_texture{};
zCRenderer* texture_renderer{};
bool reuse_texture{};
using TerrainPixels = std::vector<minimap::Rgb>;
std::map<minimap::TileKey, std::shared_ptr<const TerrainPixels>> tiles;
std::uint64_t tiles_revision{};
minimap::Vec3 last_position{};
minimap::Point last_heading{};
minimap::HudRotation displayed_rotation{};
bool tiles_changed{};
bool upload_failed{};
enum class HudFormat { full_color, layered, dithered, square, bezel };
HudFormat format{};
int terrain_size{};
ULONGLONG next_upload{};
enum class InventoryBehavior { move_left = 0, keep_position = 1, hide = 2 };
enum class CompassLabels { north_only = 0, all = 1, none = 2 };
bool hud_enabled = true;
bool preferred_on_left{};
InventoryBehavior inventory_behavior = InventoryBehavior::move_left;
CompassLabels compass_labels = CompassLabels::north_only;
bool follow_heading = true;
bool show_during_dialogue{};
bool hud_visible = true;
bool hud_on_left{};
int hud_size_percent = 100;
double requested_zoom = minimap::hud_default_zoom_percent;
double terrain_zoom = minimap::hud_default_zoom_percent;
bool zoom_changed_since_save{};
ULONGLONG last_zoom_input{};
// Keep in the same order as the choice boxes in GothicMinimapMenu.d.
constexpr std::array zoom_keys{KEY_PGUP, KEY_PGDN, KEY_HOME, KEY_END, KEY_INSERT, KEY_DELETE, KEY_ADD, KEY_SUBTRACT, 0};
int zoom_out_key = zoom_keys[0];
int zoom_in_key = zoom_keys[1];
bool zoom_out_blocked{}, zoom_in_blocked{}, zoom_input_active{};
bool zoom_adjusting{};

using Clock = std::chrono::steady_clock;
double elapsed_ms(Clock::time_point start, Clock::time_point end) {
    return std::chrono::duration<double, std::milli>(end - start).count();
}

struct Timing {
    double total{}, peak{};
    unsigned count{};
    void add(double ms) {
        total += ms;
        peak = (std::max)(peak, ms);
        ++count;
    }
    double mean() const { return count ? total / count : 0; }
};

struct HudTiming {
    Timing capture, compose, texture, latency;
    ULONGLONG since{};
} timing;

constexpr int screen_extent = 8192;
constexpr int hud_margin = 272;
constexpr int hud_height = 2304;
constexpr minimap::HudDial minimum_dial{0.25};
constexpr int terrain_filter_radius(int size) { return size >= 512 ? 1 : size == 256 ? 2 : 3; }

constexpr double terrain_radius(double zoom, double window_scale) {
    return minimap::hud_world_radius(zoom) * window_scale;
}

constexpr double terrain_reach(double radius, int texture_size) {
    return radius + terrain_filter_radius(texture_size) * minimap::tile_texel_world;
}

constexpr auto max_terrain_reach = terrain_reach(
    terrain_radius(minimap::hud_min_zoom_percent, minimum_dial.terrain_window_scale()), 128);
// The interval can start just before a tile boundary and straddle both ends.
constexpr int terrain_tile_span = int(2 * max_terrain_reach / minimap::hud_tile_side) + 2;
static_assert(max_terrain_reach <= minimap::hud_tile_cache_radius * minimap::hud_tile_side);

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

void clear_zoom_notice() noexcept {
    auto* notice = std::exchange(zoom_notice, nullptr);
    if (!notice || !parent || parent != screen) return;
    parent->RemoveItem(notice);
    delete notice;
}

void show_zoom_notice(double zoom, ULONGLONG now) noexcept {
    if (!view || !hud_visible || parent != screen) return;
    zoom_notice_until = now + 1500;
    const int percent = int(std::lround(zoom));
    if (zoom_notice && zoom_notice_percent == percent) return;
    if (!zoom_notice) {
        try {
            zoom_notice = new zCView(0, 0, screen_extent, screen_extent);
        } catch (...) {
            return;
        }
        if (!zoom_notice) return;
        zoom_notice->SetFont(zSTRING("font_old_10_white.tga"));
        zoom_notice->SetFontColor(zCOLOR(255, 242, 207));
        parent->InsertItem(zoom_notice);
    }

    char label[32];
    std::snprintf(label, sizeof(label), "Zoom: %d%%", percent);
    const zSTRING text(label);
    auto* font = zoom_notice->GetFont();
    if (!font) {
        clear_zoom_notice();
        return;
    }
    const int width = (std::min)(screen_extent, screen->anx(font->GetFontX(text) + 8));
    const int map_center = hud_x(attached_dimensions.width) + attached_dimensions.width / 2;
    const int x = std::clamp(map_center - width / 2, 0, screen_extent - width);
    const int y = hud_margin + attached_dimensions.height + screen->any(6);
    zoom_notice->SetSize(width, screen->any(font->GetFontY() + 4));
    zoom_notice->SetPos(x, y);
    zoom_notice->ClrPrintwin();
    zoom_notice->PrintCX(0, text);
    zoom_notice_percent = percent;
}

void save_zoom_option() noexcept {
    if (!zoom_changed_since_save || !zoptions) return;
    const int hundredths = int(std::lround(requested_zoom * 100));
    zoptions->WriteInt(zSTRING("GothicMinimap"), "ZoomPercentHundredths", hundredths, 0);
    zoom_changed_since_save = false;
}

void set_panel_visibility() {
    view->SetAlphaBlendFunc(hud_visible && format == HudFormat::square ?
        zRND_ALPHA_FUNC_NONE : zRND_ALPHA_FUNC_BLEND);
    view->SetTransparency(hud_visible ? 255 : 0);
    if (bezel) bezel->SetTransparency(hud_visible ? 255 : 0);
}

void update_compass_labels() {
    view->ClrPrintwin();
    if (!hud_visible || compass_labels == CompassLabels::none) return;
    auto* font = view->GetFont();
    if (!font) return;

    constexpr int center = screen_extent / 2;
    const auto dial = attached_dimensions.dial();
    const int radius = format == HudFormat::square ? center :
        int(std::lround(dial.edge() * screen_extent / (minimap::bezel_size * dial.canvas_scale())));
    const zSTRING north("N"), east("E"), south("S"), west("W");
    const int font_height = font->GetFontY();
    const int font_width = (std::max)({font->GetFontX(north), font->GetFontX(east),
        font->GetFontX(south), font->GetFontX(west)});
    // Keep every letter the same distance from its tick. Allow room for the
    // longest inward tip of the brass tick and the largest glyph.
    const int tick_inset = format == HudFormat::square ? 0 :
        int(std::lround(7.0 * screen_extent / (minimap::bezel_size * dial.canvas_scale())));
    const int padding = ((std::max)(font_width, font_height) + 1) / 2 + 3;
    const int inset_x = (std::max)(0, radius - tick_inset - view->anx(padding));
    const int inset_y = (std::max)(0, radius - tick_inset - view->any(padding));
    const auto print = [&](minimap::Point direction, const zSTRING& letter) {
        const auto offset = displayed_rotation.to_screen(direction);
        const int x = center + int(std::lround(offset.x * inset_x));
        const int y = center + int(std::lround(offset.y * inset_y));
        view->Print(x - view->anx(font->GetFontX(letter)) / 2, y - view->any(font_height) / 2, letter);
    };

    print(minimap::hud_north, north);
    if (compass_labels == CompassLabels::all) {
        print({1, 0}, east);
        print({0, 1}, south);
        print({-1, 0}, west);
    }
}

void show_compass_rotation(minimap::HudRotation rotation) {
    if (std::exchange(displayed_rotation, rotation) != rotation &&
            hud_visible && compass_labels != CompassLabels::none) update_compass_labels();
}

template<int Size>
const auto& terrain_mask(minimap::HudDial dial) {
    static thread_local std::array<int, Size> first_opaque;
    static thread_local double scale{};
    if (scale != dial.scale) {
        scale = dial.scale;
        for (int y = 0; y < Size / 2; ++y) {
            int first = 0, end = Size / 2;
            while (first < end) {
                const int mid = first + (end - first) / 2;
                if (minimap::hud_terrain_argb1555({}, mid, y, Size, dial)) end = mid;
                else first = mid + 1;
            }
            first_opaque[y] = first_opaque[Size - 1 - y] = first;
        }
    }
    return first_opaque;
}

struct HudOrientation {
    minimap::Point marker{};
    minimap::HudRotation rotation{};
    bool follows_heading{};
};

struct TerrainRasterKey {
    double x, z, radius;
    int size;
    std::uint64_t revision;
    bool operator==(const TerrainRasterKey&) const = default;
};

struct TerrainRequest {
    TerrainRasterKey raster;
    HudOrientation orientation;
    HudFormat mode;
    minimap::HudDial dial;
    minimap::TileKey first;
    std::shared_ptr<const TerrainPixels> visible[terrain_tile_span][terrain_tile_span];
};

TerrainRequest terrain_request(minimap::Vec3 position, HudOrientation orientation,
        HudFormat mode, minimap::HudDial dial, int size) {
    // The face keeps the same world span. Only the space behind the fixed-width rim changes.
    const double radius = terrain_radius(terrain_zoom, mode == HudFormat::square ? 1.0 : dial.terrain_window_scale());
    const auto [first, last] = minimap::hud_tile_bounds(position, terrain_reach(radius, size));
    TerrainRequest request{{position.x, position.z, radius, size, tiles_revision}, orientation, mode, dial, first, {}};
    // Take ownership of the visible CPU tiles without making copies of their pixels.
    for (int z = first.z; z <= last.z; ++z) {
        for (int x = first.x; x <= last.x; ++x) {
            const auto it = tiles.find({x, z});
            if (it != tiles.end()) request.visible[z - first.z][x - first.x] = it->second;
        }
    }
    return request;
}

template<int Size>
const minimap::Rgb* terrain_raster(const TerrainRequest& request) {
    static thread_local std::unique_ptr<minimap::Rgb[]> pixels;
    static thread_local TerrainRasterKey cached{};
    if (request.raster == cached) return pixels.get();
    if (!pixels) pixels.reset(new (std::nothrow) minimap::Rgb[Size * Size]);
    if (!pixels) return nullptr;

    const auto& raster = request.raster;
    const auto [first_x, first_z] = request.first;
    const double step = 2 * raster.radius / Size;
    constexpr int filter_radius = terrain_filter_radius(Size);
    const auto fetch = [&](minimap::TileKey key, int x, int y) {
        const int tx = key.x - first_x, tz = key.z - first_z;
        const auto* tile = tx >= 0 && tx < terrain_tile_span && tz >= 0 && tz < terrain_tile_span ?
            request.visible[tz][tx].get() : nullptr;
        return tile ? (*tile)[y * minimap::Preview::size + x] : minimap::Rgb{22, 23, 24};
    };

    std::array<std::array<minimap::TileTap, 2 * filter_radius + 1>, Size> x_taps;
    for (int x = 0; x < Size; ++x) {
        x_taps[x] = minimap::hud_filter_axis<filter_radius>(raster.x - raster.radius + (x + 0.5) * step);
    }
    minimap::HudRowFilter<Size, 2 * filter_radius + 1> filter;
    for (int y = 0; y < Size; ++y) {
        const auto z_taps = minimap::hud_filter_axis<filter_radius>(raster.z + raster.radius - (y + 0.5) * step);
        const auto active = filter.prepare(x_taps, z_taps, fetch);
        for (int x = 0; x < Size; ++x) pixels[y * Size + x] = filter.pixel(active, z_taps, x);
    }
    cached = request.raster;
    return pixels.get();
}

template<int Size>
bool write_terrain(void* buffer, int pitch, const TerrainRequest& request) {
    const auto* raster = terrain_raster<Size>(request);
    if (!raster) return false;
    const auto& [marker, rotation, follows_heading] = request.orientation;
    const auto mode = request.mode;
    const auto dial = request.dial;
    const bool rotated = rotation != minimap::HudRotation{};
    const bool clip_square = mode == HudFormat::square && follows_heading;
    constexpr double center = (Size - 1) / 2.0;
    // Scale with the map face, excluding the fixed padding around the rim.
    const double marker_scale = 0.5 / dial.terrain_window_scale();
    const double marker_half = 18 * (0.85 * Size * marker_scale) / 128.0;
    const int marker_start = int(std::floor(Size / 2.0 - marker_half));
    const int marker_end = Size - marker_start;
    const auto* mask = mode == HudFormat::layered ? &terrain_mask<Size>(dial) : nullptr;
    for (int y = 0; y < Size; ++y) {
        auto* row = static_cast<unsigned char*>(buffer) + y * pitch;
        const int opaque = mask ? (*mask)[y] : 0;
        // Keep a one-texel color border around the mask for bilinear filtering.
        const int border = mask ? (std::min)({opaque, (*mask)[(std::max)(0, y - 1)],
            (*mask)[(std::min)(Size - 1, y + 1)]}) : 0;
        const int start = border > 0 ? border - 1 : 0;
        const int end = Size - start;
        if (start > 0) {
            auto* pixels = reinterpret_cast<std::uint16_t*>(row);
            std::fill(pixels, pixels + start, 0);
            std::fill(pixels + end, pixels + Size, 0);
        }
        // Rotate the filtered terrain before applying the fixed bezel and marker.
        auto source = rotation.to_world({start - center, y - center});
        source.x += center;
        source.y += center;
        for (int x = start; x < end; ++x) {
            auto color = rotated ? minimap::sample_hud_raster(raster, Size, source) : raster[y * Size + x];
            source.x += rotation.cosine;
            source.y += rotation.sine;
            // A rotation of the square fallback has no source data in its
            // corners. Limit its face to the circle that is always covered.
            if (clip_square && (x - center) * (x - center) + (y - center) * (y - center) > center * center)
                color = {22, 23, 24};
            const auto marked = x >= marker_start && x < marker_end && y >= marker_start && y < marker_end
                ? minimap::hud_marker_pixel(color, marker, x, y, Size, marker_scale) : color;
            if (mode == HudFormat::square) {
                const auto [r, g, b] = marked;
                reinterpret_cast<std::uint16_t*>(row)[x] = static_cast<std::uint16_t>(((r & 0xf8) << 8) | ((g & 0xfc) << 3) | (b >> 3));
            } else if (mode == HudFormat::layered) {
                const unsigned alpha = x >= opaque && x < Size - opaque ? 0x8000 : 0;
                reinterpret_cast<std::uint16_t*>(row)[x] = static_cast<std::uint16_t>(alpha | minimap::hud_rgb555(marked));
            } else {
                const auto pixel = Size == 256 && dial.scale == 1.0
                    ? minimap::hud_dial_pixel_256(marked, x, y)
                    : minimap::hud_dial_pixel(marked, x, y, Size, dial);
                if (mode == HudFormat::full_color) reinterpret_cast<std::uint32_t*>(row)[x] = pixel;
                else reinterpret_cast<std::uint16_t*>(row)[x] = minimap::hud_argb4444(pixel, x, y);
            }
        }
    }
    return true;
}

bool compose_terrain(void* buffer, int pitch, const TerrainRequest& request) {
    switch (request.raster.size) {
    case 1024: return write_terrain<1024>(buffer, pitch, request);
    case 512: return write_terrain<512>(buffer, pitch, request);
    case 256: return write_terrain<256>(buffer, pitch, request);
    case 128: return write_terrain<128>(buffer, pitch, request);
    default: return false;
    }
}

struct TerrainFrame {
    std::unique_ptr<unsigned char[]> pixels;
    std::size_t capacity{};
    bool composed{};
    minimap::HudRotation rotation{};
    Clock::time_point submitted{};
    double compose_ms{};
};

class TerrainWorker {
    std::mutex mutex;
    std::condition_variable_any wake;
    std::optional<TerrainRequest> pending;
    Clock::time_point submitted;
    TerrainFrame completed;
    bool ready{};
    unsigned generation{};
    std::jthread thread{[this](std::stop_token stop) { run(stop); }};

    void run(std::stop_token stop) {
        TerrainFrame frame;
        for (;;) {
            std::unique_lock lock(mutex);
            if (!wake.wait(lock, stop, [&] { return pending.has_value(); }) || stop.stop_requested()) return;
            auto request = std::move(*pending);
            pending.reset();
            const auto request_generation = generation;
            frame.submitted = submitted;
            lock.unlock();

            const auto start = Clock::now();
            try {
                const int size = request.raster.size;
                const int pitch = size * (request.mode == HudFormat::full_color ? 4 : 2);
                const auto bytes = static_cast<std::size_t>(pitch) * size;
                if (frame.capacity < bytes) {
                    frame.pixels = std::make_unique_for_overwrite<unsigned char[]>(bytes);
                    frame.capacity = bytes;
                }
                frame.composed = compose_terrain(frame.pixels.get(), pitch, request);
                frame.rotation = request.orientation.rotation;
            } catch (...) {
                frame.composed = false;
            }
            frame.compose_ms = elapsed_ms(start, Clock::now());

            lock.lock();
            if (request_generation == generation) {
                std::swap(completed, frame);
                ready = true;
            }
            lock.unlock();
        }
    }

public:
    void submit(TerrainRequest request) {
        {
            std::lock_guard lock(mutex);
            pending = std::move(request);
            submitted = Clock::now();
        }
        wake.notify_one();
    }

    bool take(TerrainFrame& frame) {
        std::lock_guard lock(mutex);
        if (!ready) return false;
        std::swap(frame, completed);
        ready = false;
        return true;
    }

    void discard() {
        std::lock_guard lock(mutex);
        ++generation;
        pending.reset();
        ready = false;
    }
};

// Joined by Union's Game_Exit callback, outside the DLL loader lock.
TerrainWorker* terrain_worker{};
TerrainFrame terrain_frame;
bool worker_start_failed{};

zCTexture* upload_preview(minimap::Vec3 position, HudOrientation orientation, HudFormat mode,
        int upload_size, minimap::HudDial geometry, zCTexture* reusable = nullptr,
        const TerrainFrame* frame = nullptr, double* compose_ms = nullptr) {
    auto* texture = reusable ? reusable : zrenderer->CreateTexture();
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
    const bool configured = reusable || texture->SetTextureInfo(info) != 0;
    const bool allocated = configured && texture->GetTextureBuffer(0, buffer, pitch);
    const auto actual = configured ? texture->GetTextureInfo() : info;
    bool ready = allocated && buffer && pitch >= upload_size * (full_color ? 4 : 2) &&
        actual.texFormat == info.texFormat && actual.sizeX == upload_size && actual.sizeY == upload_size;
    if (ready && mode == HudFormat::bezel) {
        for (int y = 0; y < upload_size; ++y) {
            auto* row = reinterpret_cast<std::uint16_t*>(static_cast<unsigned char*>(buffer) + y * pitch);
            for (int x = 0; x < upload_size; ++x) row[x] = minimap::hud_bezel_argb4444(x, y, upload_size, geometry);
        }
    } else if (ready && frame) {
        const int row_bytes = upload_size * (full_color ? 4 : 2);
        const auto* pixels = frame->pixels.get();
        for (int y = 0; y < upload_size; ++y) {
            std::memcpy(static_cast<unsigned char*>(buffer) + y * pitch, pixels + y * row_bytes, row_bytes);
        }
    } else if (ready) {
        const auto start = compose_ms ? Clock::now() : Clock::time_point{};
        ready = compose_terrain(buffer, pitch, terrain_request(position, orientation, mode, geometry, upload_size));
        if (compose_ms) *compose_ms += elapsed_ms(start, Clock::now());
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
    if (terrain_worker) terrain_worker->discard();
    clear_zoom_notice();
    auto* panel = std::exchange(view, nullptr);
    auto* overlay = std::exchange(bezel, nullptr);
    auto* root = std::exchange(parent, nullptr);
    if (auto* texture = std::exchange(front_texture, nullptr)) texture->Release();
    if (auto* texture = std::exchange(spare_texture, nullptr)) texture->Release();
    texture_renderer = nullptr;
    timing = {};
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

bool attach_panel(HudDimensions dimensions, HudFormat mode, zCTexture* texture, zCTexture* rim_texture,
        minimap::HudRotation rotation) {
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
    panel->SetFont(zSTRING("font_old_10_white.tga"));
    panel->SetFontColor(zCOLOR(255, 242, 207));
    // The view holds its own reference. Keep ours so the retired surface can
    // be updated while the last successful image stays attached to the view.
    texture->AddRef();
    front_texture = texture;
    texture_renderer = zrenderer;
    reuse_texture = true;
    format = mode;
    attached_dimensions = dimensions;
    displayed_rotation = rotation;
    set_panel_visibility();
    update_compass_labels();
    return true;
}

bool rebuild_panel(HudDimensions dimensions, minimap::Vec3 position, HudOrientation orientation) {
    const auto geometry = dimensions.dial();
    const auto try_upload = [&](HudFormat mode, int size) {
        auto* texture = upload_preview(position, orientation, mode, size, geometry);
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
        const bool attached = (mode != HudFormat::layered || rim) &&
            attach_panel(dimensions, mode, texture, rim, orientation.rotation);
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
    if (tiles.contains(key)) return;
    tiles.emplace(key, std::make_shared<const TerrainPixels>(std::move(preview).take_pixels()));
    ++tiles_revision;
    tiles_changed = true;
}

void trim_union_hud_tiles(minimap::TileKey center, double reach) noexcept {
    const int cache_radius = (std::max)(3, int(std::ceil(reach / minimap::hud_tile_side)));
    if (std::erase_if(tiles, [&](const auto& entry) {
        return std::abs(entry.first.x - center.x) > cache_radius ||
            std::abs(entry.first.z - center.z) > cache_radius;
    })) {
        ++tiles_revision;
        tiles_changed = true;
    }
}

double union_hud_capture_radius() noexcept {
    const auto dimensions = attached_dimensions.width ? attached_dimensions : hud_dimensions();
    const auto scale = dimensions.width ? (std::max)(1.0, dimensions.dial().terrain_window_scale()) :
        minimum_dial.terrain_window_scale();
    return terrain_reach(terrain_radius((std::min)(terrain_zoom, requested_zoom), scale), 128);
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
        if (view && parent == screen) {
            set_panel_visibility();
            update_compass_labels();
        }
        if (!visible && terrain_worker) terrain_worker->discard();
        if (visible) {
            tiles_changed = true;
            next_upload = 0;
        }
    }
    return visible;
}

void read_union_hud_options(bool menu_preview) {
    if (!zoptions) return;
    if (!menu_preview) save_zoom_option();
    const zSTRING section("GothicMinimap");
    // The menu edits the temporary values; gameplay uses the committed ones.
    const int previous_read_mode = std::exchange(zoptions->m_bReadTemp, menu_preview ? 1 : 0);
    hud_enabled = zoptions->ReadInt(section, "ShowMinimap", 1) != 0;
    preferred_on_left = zoptions->ReadInt(section, "Position", 0) == 1;
    const int inventory = zoptions->ReadInt(section, "InventoryBehavior", 0);
    show_during_dialogue = zoptions->ReadInt(section, "DialogueBehavior", 0) == 1;
    const int size_index = zoptions->ReadInt(section, "MinimapSize", 2);
    const int compass_index = zoptions->ReadInt(section, "CompassLabels", 0);
    const bool new_follow_heading = zoptions->ReadInt(section, "Orientation", 0) != 1;
    if (!menu_preview) {
        const auto read_key = [&](const char* option, int fallback) {
            const int index = zoptions->ReadInt(section, option, fallback);
            return zoom_keys[index >= 0 && index < int(zoom_keys.size()) ? index : fallback];
        };
        zoom_out_key = read_key("ZoomOutKey", 0);
        zoom_in_key = read_key("ZoomInKey", 1);
        const char* zoom_option = "ZoomPercentHundredths";
        const double saved_zoom = zoptions->EntryExists(section, zoom_option) ?
            zoptions->ReadInt(section, zoom_option, 0) / 100.0 : 0;
        requested_zoom = saved_zoom >= minimap::hud_min_zoom_percent && saved_zoom <= minimap::hud_max_zoom_percent ?
            saved_zoom : minimap::legacy_hud_zoom_percent(zoptions->ReadInt(section, "ZoomLevel", 2));
    }
    zoptions->m_bReadTemp = previous_read_mode;
    if (std::exchange(follow_heading, new_follow_heading) != new_follow_heading) {
        if (terrain_worker) terrain_worker->discard();
        tiles_changed = true;
        next_upload = 0;
    }

    hud_size_percent = size_index >= 0 && size_index <= 6 ? 50 + 25 * size_index : 100;
    switch (inventory) {
    case 1: inventory_behavior = InventoryBehavior::keep_position; break;
    case 2: inventory_behavior = InventoryBehavior::hide; break;
    default: inventory_behavior = InventoryBehavior::move_left; break;
    }

    if (menu_preview && view && parent == screen) refresh_union_hud_presentation();
    const auto previous_labels = compass_labels;
    switch (compass_index) {
    case 1: compass_labels = CompassLabels::all; break;
    case 2: compass_labels = CompassLabels::none; break;
    default: compass_labels = CompassLabels::north_only; break;
    }
    if (compass_labels != previous_labels && view && parent == screen) update_compass_labels();
}

void update_union_hud_zoom_input(bool gameplay) noexcept {
    const bool focused = hWndApp && GetForegroundWindow() == hWndApp;
    const bool out = focused && zinput && zoom_out_key && zinput->KeyPressed(zoom_out_key);
    const bool in = focused && zinput && zoom_in_key && zinput->KeyPressed(zoom_in_key);
    const bool active = gameplay && focused && hud_enabled && !ogame->IsOnPause() &&
        !zCMenu::GetActive() && !player->inventory2.IsOpen() &&
        oCInformationManager::GetInformationManager().HasFinished();
    const auto now = GetTickCount64();
    const auto elapsed = now - std::exchange(last_zoom_input, now);
    const bool was_active = std::exchange(zoom_input_active, active);
    if (!active || !was_active) {
        // A key held while returning from a menu or regaining focus needs a fresh press.
        zoom_out_blocked = out;
        zoom_in_blocked = in;
        zoom_adjusting = false;
        clear_zoom_notice();
        save_zoom_option();
        return;
    }

    zoom_out_blocked &= out;
    zoom_in_blocked &= in;
    const int direction = int(in && !zoom_in_blocked) - int(out && !zoom_out_blocked);
    if (direction == 0) {
        if (std::exchange(zoom_adjusting, false)) zoom_notice_until = now + 1500;
        if (zoom_notice && now >= zoom_notice_until) clear_zoom_notice();
        save_zoom_option();
        return;
    }

    zoom_adjusting = true;
    // Avoid a large zoom jump if the game stops updating briefly.
    const double seconds = (std::min)(elapsed, ULONGLONG{100}) / 1000.0;
    const double zoom = minimap::hud_zoom_after_hold(requested_zoom, direction, seconds);
    zoom_changed_since_save |= zoom != requested_zoom;
    requested_zoom = zoom;
    show_zoom_notice(zoom, now);
}

void redraw_union_hud(minimap::Vec3 position, minimap::Vec3 direction, double capture_ms) noexcept {
    if (tiles.empty() || !screen || !zrenderer) return;
    if (view && parent != screen) release_panel();
    const auto dimensions = hud_dimensions();
    if (dimensions.width <= 0) return;
    const bool rebuild = !view || dimensions != attached_dimensions || texture_renderer != zrenderer;
    const auto now = GetTickCount64();
    // Follow the latest requested zoom at the terrain refresh rate. Let in-flight
    // frames finish so a held key cannot continually invalidate the worker.
    if (now >= next_upload && requested_zoom != terrain_zoom) {
        const double scale = rebuild ? (std::max)(1.0, dimensions.dial().terrain_window_scale()) :
            format == HudFormat::square ? 1.0 : dimensions.dial().terrain_window_scale();
        const int size = rebuild ? 128 : terrain_size;
        const double reach = terrain_reach(terrain_radius(requested_zoom, scale), size);
        const auto [first, last] = minimap::hud_tile_bounds(position, reach);
        // Widen up to the nearest missing tile while the rest of the terrain loads.
        double ready_reach = reach;
        for (int z = first.z; z <= last.z; ++z) {
            for (int x = first.x; x <= last.x; ++x) {
                if (!has_union_hud_tile({x, z})) {
                    // The filter must stop just inside the tile boundary.
                    ready_reach = (std::min)(ready_reach, minimap::hud_distance_to_tile(position, {x, z}) - 0.01);
                }
            }
        }
        double next_zoom = terrain_zoom;
        if (ready_reach == reach) {
            next_zoom = requested_zoom;
        } else if (requested_zoom < terrain_zoom && ready_reach > terrain_reach(0, size)) {
            const double radius = ready_reach - terrain_reach(0, size);
            next_zoom = std::clamp(minimap::hud_default_zoom_percent *
                terrain_radius(minimap::hud_default_zoom_percent, scale) / radius, requested_zoom, terrain_zoom);
        }
        if (next_zoom != terrain_zoom) {
            terrain_zoom = next_zoom;
            tiles_changed = true;
        }
    }
    if (!timing.since) timing.since = now;
    timing.capture.add(capture_ms);
    auto heading = minimap::heading_on_map(direction);
    if (follow_heading && heading.x == 0 && heading.y == 0) {
        heading = last_heading.x == 0 && last_heading.y == 0 ? minimap::hud_north : last_heading;
    }
    const HudOrientation orientation = follow_heading
        ? HudOrientation{minimap::hud_north, minimap::HudRotation::following(heading), true}
        : HudOrientation{heading};
    const double heading_threshold = follow_heading ? 0.006 : 0.035;
    const bool changed = tiles_changed || std::abs(position.x - last_position.x) >= 8 ||
        std::abs(position.z - last_position.z) >= 8 ||
        std::hypot(heading.x - last_heading.x, heading.y - last_heading.y) >= heading_threshold;

    const auto schedule_next = [&] {
        next_upload = now + 34;
        last_position = position;
        last_heading = heading;
        tiles_changed = false;
    };
    const auto retry_later = [&] {
        if (!upload_failed) log_line("union-hud: live texture update failed");
        upload_failed = true;
        tiles_changed = true;
        next_upload = now + 750;
        if (terrain_worker) terrain_worker->discard();
    };

    // Panel construction and format negotiation are infrequent and stay on
    // the game thread. The worker handles recurring movement updates.
    if (rebuild) {
        if (now < next_upload) return;
        if (terrain_worker) terrain_worker->discard();
        if (rebuild_panel(dimensions, position, orientation)) {
            upload_failed = false;
            schedule_next();
        } else retry_later();
        return;
    }

    if (!terrain_worker && !worker_start_failed && changed && now >= next_upload) {
        try {
            terrain_worker = new TerrainWorker;
        } catch (...) {
            worker_start_failed = true;
            log_line("union-hud: terrain worker unavailable; using synchronous updates");
        }
    }

    const TerrainFrame* frame = nullptr;
    if (terrain_worker) {
        if (terrain_worker->take(terrain_frame)) {
            if (!terrain_frame.composed) {
                retry_later();
                return;
            }
            frame = &terrain_frame;
        }
        if (changed && now >= next_upload) {
            terrain_worker->submit(terrain_request(position, orientation, format, dimensions.dial(), terrain_size));
            schedule_next();
        }
        if (!frame) return;
    } else {
        if (!changed || now < next_upload) return;
        schedule_next();
    }

    const auto start = Clock::now();
    double compose_ms{};
    auto* reusable = std::exchange(spare_texture, nullptr);
    auto* texture = upload_preview(position, orientation, format, terrain_size, dimensions.dial(), reusable, frame, &compose_ms);
    if (!texture && reusable) {
        reuse_texture = false;
        log_line("union-hud: reusable surface rejected; switching to new textures");
        texture = upload_preview(position, orientation, format, terrain_size, dimensions.dial(), nullptr, frame, &compose_ms);
    }
    if (!texture) {
        retry_later();
        return;
    }
    view->InsertBack(texture);
    set_panel_visibility();
    show_compass_rotation(frame ? frame->rotation : orientation.rotation);
    auto* previous = std::exchange(front_texture, texture);
    if (reuse_texture) spare_texture = previous;
    else previous->Release();
    upload_failed = false;

    const auto finish = Clock::now();
    timing.compose.add(frame ? frame->compose_ms : compose_ms);
    timing.texture.add((std::max)(0.0, elapsed_ms(start, finish) - compose_ms));
    if (frame) timing.latency.add(elapsed_ms(frame->submitted, finish));
    if (now - timing.since >= 3000 && timing.compose.count >= 10) {
        char message[384];
        std::snprintf(message, sizeof(message),
            "union-hud: perf size=%d%% terrain=%d frames=%u updates=%u reuse=%d async=%d "
            "capture=%.2f/%.2fms compose=%.2f/%.2fms texture=%.2f/%.2fms latency=%.2f/%.2fms (mean/peak)",
            hud_size_percent, terrain_size, timing.capture.count, timing.compose.count, int(reuse_texture), int(frame != nullptr),
            timing.capture.mean(), timing.capture.peak, timing.compose.mean(), timing.compose.peak,
            timing.texture.mean(), timing.texture.peak, timing.latency.mean(), timing.latency.peak);
        log_line(message);
        timing = {};
    }
}

void __cdecl remove_union_hud_probe() noexcept {
    tiles.clear();
    ++tiles_revision;
    last_heading = {};
    attached_dimensions = {};
    terrain_zoom = requested_zoom;
    tiles_changed = false;
    next_upload = 0;
    upload_failed = false;
    release_panel();
}

void __cdecl shutdown_union_hud() noexcept {
    save_zoom_option();
    delete std::exchange(terrain_worker, nullptr);
    terrain_frame = {};
    remove_union_hud_probe();
}
} // namespace Gothic_II_Addon
