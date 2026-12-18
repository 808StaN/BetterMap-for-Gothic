#include <Windows.h>
#include <ZenGin/zGothicAPI.h>

#include "core/log.hpp"
#include "localization/language.hpp"
#include "engine/exploration.hpp"
#include "engine/interior_map.hpp"
#include "engine/renderer_surface.hpp"
#include "engine/union_hud_probe.hpp"
#include "engine/ram_overlay.hpp"
#include "engine/world_map.hpp"
#include "engine/world_map_disk.hpp"
#include "engine/world_map_npcs.hpp"
#include "engine/world_map_items.hpp"
#include "engine/world_map_pins.hpp"
#include "engine/zoom_keys.hpp"
#include "map/hud_layout.hpp"
#include "map/route_stroke.hpp"
#include "map/world_map_interior.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <thread>
#include <utility>
#include <vector>

namespace BETTERMAP_ENGINE_NAMESPACE {
namespace {
zCView* view{};
zCView* parent{};
zCView* zoom_notice{};
ULONGLONG zoom_notice_until{};
int zoom_notice_percent{};
zCTexture* front_texture{};
zCTexture* spare_texture{};
zCTexture* dimming_texture{};
zCTexture* spare_dimming_texture{};
ULONGLONG dimming_retry{};
zCTexture* bezel_texture{};
zCTexture* arrow_texture{};
zCTexture* navigation_pin{};
zCTexture* navigation_ink{};
zCTexture* hud_item_icons{};
zCTexture* custom_pin_art{};
zCTexture* npc_marker{};
bool navigation_textures_tried{};
bool solid_arrow{};
zCRenderer* texture_renderer{};
bool reuse_texture{};
using TerrainPixels = std::vector<minimap::Rgb>;
constexpr ULONGLONG terrain_fade_ms = 300;
constexpr ULONGLONG floor_fade_ms = 500;
struct TerrainTile {
    HudTilePixels pixels;
    ULONGLONG arrived;
    DecorationTilePixels decorations{};
    ULONGLONG decorations_arrived{};
    bool decorations_ready{};
    HudTilePixels detailed_terrain;
    DecorationTilePixels detailed_decorations;
    ULONGLONG detail_arrived{};
    bool detail_ready{};
};
struct FloorTile {
    InteriorTilePixels previous, current;
    ULONGLONG started{};
    InteriorTilePixels detail;
    ULONGLONG detail_arrived{};
    bool detail_ready{};
    InteriorTilePixels previous_detail;
    ULONGLONG previous_detail_arrived{};
};
std::map<minimap::TileKey, TerrainTile> tiles;
std::map<minimap::TileKey, FloorTile> interior_tiles;
std::uint64_t pins_world{};
bool floor_available{};
unsigned minimap_dimming{};
struct SurfaceDimming {
    unsigned from{}, target{};
    ULONGLONG started{};

    unsigned at(ULONGLONG now) const noexcept {
        if (!started) return target;
        const auto weight = minimap::hud_fade_weight(now - started, floor_fade_ms);
        return (from * (255 - weight) + target * weight + 127) / 255;
    }
} surface_dimming;
ULONGLONG fade_until{};
bool last_upload_fading{};
std::uint64_t last_upload_exploration{};
bool animations_enabled = true;
minimap::Vec3 last_position{};
minimap::Vec3 live_position{};
minimap::Point live_heading{};
bool tiles_changed{};
bool upload_failed{};
enum class HudFormat { full_color, layered, dithered, square };
HudFormat format{};
struct TerrainProjection {
    minimap::Vec3 position;
    double radius;
} front_projection{};
struct MinimapRouteLayer {
    zCTexture* texture{};
    int side{};
    minimap::Point offset{};
    double half{};
    std::uint64_t revision{};
    std::uint64_t fog_revision{};
    std::optional<std::array<double, 7>> projection;
    ULONGLONG retry{};
    std::vector<minimap::RouteCoverage> coverage;
    std::vector<std::uint32_t> pixels;
} route_layer;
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
int zoom_out_key = KEY_PGUP;
int zoom_in_key = KEY_PGDN;
bool zoom_out_blocked{}, zoom_in_blocked{}, zoom_input_active{};
bool zoom_adjusting{};

using Clock = std::chrono::steady_clock;
ULONGLONG terrain_time_ms() noexcept {
    return std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now().time_since_epoch()).count();
}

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
constexpr double terrain_radius(double zoom, double window_scale) {
    return minimap::hud_world_radius(zoom) * window_scale;
}

constexpr double terrain_reach(double radius, int texture_size) {
    return radius + minimap::hud_filter_radius(2 * radius / texture_size) * minimap::tile_texel_world;
}

constexpr auto max_terrain_radius = terrain_radius(minimap::hud_min_zoom_percent, minimum_dial.terrain_window_scale());
constexpr auto max_detail_radius = terrain_radius(minimap::hud_detail_zoom_percent, minimum_dial.terrain_window_scale());
constexpr auto max_terrain_reach = terrain_reach(max_terrain_radius, 128);
// The interval can start just before a tile boundary and straddle both ends.
constexpr int terrain_tile_span = int(2 * max_terrain_reach / minimap::hud_tile_side) + 2;
static_assert(max_terrain_reach <= minimap::hud_tile_cache_radius * minimap::hud_tile_side);
static_assert(terrain_reach(max_detail_radius, 128) < minimap::hud_tile_side);

struct HudDimensions {
    int width{}, height{}, texture_size{};
    bool operator==(const HudDimensions&) const = default;

    minimap::HudDial dial() const {
        return {(double(height) / hud_height - (1.0 - minimap::dial_radius)) / minimap::dial_radius};
    }
};

double arrow_screen_size(double panel_height, minimap::HudDial dial) {
    return panel_height * (0.85 * 0.5 / 4) / dial.terrain_window_scale();
}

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
    std::snprintf(label, sizeof(label), "%s: %d%%", bettermap::language::tr("Zoom"), percent);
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
    zoptions->WriteInt(zSTRING("BetterMap"), "ZoomPercentHundredths", hundredths, 0);
    zoom_changed_since_save = false;
}

using minimap::HudRotation;
using minimap::Point;

float hud_depth() noexcept {
    // Use G2A's foreground depth on both engines. G1's native views use 1.0.
    if (const auto* camera = zCCamera::activeCam) return camera->nearClipZ + 1.0f;
    return 1.0f;
}

zTRndSimpleVertex hud_vertex(Point position, Point uv, zCOLOR color = zCOLOR(255, 255, 255, 255)) {
    return {zVEC2(float(position.x), float(position.y)), hud_depth(), zVEC2(float(uv.x), float(uv.y)), color};
}

void draw_hud_quad(zCRenderer& renderer, zCTexture* texture, Point center, double half, HudRotation rotation) {
    constexpr Point uv[]{{0, 0}, {1, 0}, {1, 1}, {0, 1}};
    std::array<zTRndSimpleVertex, 4> quad;
    for (unsigned i = 0; i < quad.size(); ++i) {
        const auto offset = rotation.to_screen({(2 * uv[i].x - 1) * half, (2 * uv[i].y - 1) * half});
        quad[i] = hud_vertex({center.x + offset.x, center.y + offset.y}, uv[i]);
    }
    renderer.DrawPolySimple(texture, quad.data(), static_cast<int>(quad.size()));
}

void draw_square_fallback(zCRenderer& renderer, zCTexture* texture, Point center, double half, HudRotation rotation) {
    // Clip the opaque fallback to the circle that is covered at every heading.
    constexpr int sides = 36;
    static_assert(sides + 2 <= zMAX_POLY_CLIP_VERTS);
    static const auto perimeter = [] {
        std::array<Point, sides> points;
        for (int i = 0; i < sides; ++i) {
            const double angle = 6.283185307179586 * i / sides;
            points[i] = {std::cos(angle), std::sin(angle)};
        }
        return points;
    }();
    std::array<zTRndSimpleVertex, sides + 2> fan;
    fan[0] = hud_vertex(center, {0.5, 0.5});
    for (int i = 0; i < sides; ++i) {
        const auto direction = perimeter[i];
        const auto source = rotation.to_world(direction);
        fan[i + 1] = hud_vertex({center.x + direction.x * half, center.y + direction.y * half},
            {0.5 + source.x * 0.5, 0.5 + source.y * 0.5});
    }
    fan.back() = fan[1];
    renderer.DrawPolySimple(texture, fan.data(), static_cast<int>(fan.size()));
}

void draw_player_arrow(zCRenderer& renderer, Point center, double half, HudRotation rotation) {
    if (!arrow_texture) return;
    if (!solid_arrow) {
        draw_hud_quad(renderer, arrow_texture, center, half, rotation);
        return;
    }
    // A renderer that only accepts opaque textures can still draw the arrow silhouette.
    constexpr Point shape[]{{0, -0.875}, {0.625, 0.6875}, {0, 0.375},
        {0, -0.875}, {0, 0.375}, {-0.625, 0.6875}};
    std::array<zTRndSimpleVertex, 6> vertices;
    for (unsigned i = 0; i < vertices.size(); ++i) {
        const auto offset = rotation.to_screen({shape[i].x * half, shape[i].y * half});
        vertices[i] = hud_vertex({center.x + offset.x, center.y + offset.y}, {0.5, 0.5});
    }
    renderer.DrawPolySimple(arrow_texture, vertices.data(), 3);
    renderer.DrawPolySimple(arrow_texture, vertices.data() + 3, 3);
}

void draw_compass_labels(zCRenderer& renderer, zCFont* font, Point center, double half, HudRotation rotation) {
    if (!font || compass_labels == CompassLabels::none) return;
    auto* texture = font->GetFontTexture();
    if (!texture) return;
    constexpr unsigned char letters[]{'N', 'E', 'S', 'W'};
    constexpr Point directions[]{minimap::hud_north, {1, 0}, {0, 1}, {-1, 0}};
    const int font_height = font->GetFontY();
    const auto dial = attached_dimensions.dial();
    const double inside_ticks = format == HudFormat::square ? half :
        2 * half * (dial.edge() - 7) / (minimap::bezel_size * dial.canvas_scale());
    const double radius = (std::max)(0.0, inside_ticks - font_height / 2.0 - 4.0);
    const int count = compass_labels == CompassLabels::all ? 4 : 1;
    for (int i = 0; i < count; ++i) {
        int width{};
        zVEC2 uv1, uv2;
        if (!font->GetFontData(letters[i], width, uv1, uv2) || width <= 0) continue;
        const auto direction = rotation.to_screen(directions[i]);
        const double x = center.x + direction.x * radius - width / 2.0;
        const double y = center.y + direction.y * radius - font_height / 2.0;
        renderer.DrawTile(texture, zVEC2(float(x), float(y)),
            zVEC2(float(x + width), float(y + font_height)), hud_depth(), uv1, uv2, zCOLOR(255, 242, 207, 255));
    }
}

double hud_terrain_radius(HudFormat mode, minimap::HudDial dial) {
    return terrain_radius(terrain_zoom, mode == HudFormat::square ? 1.0 : dial.terrain_window_scale());
}

double navigation_pin_size(double edge) {
    return 2 * std::clamp(edge * 0.25, 16.0, 28.0);
}

void draw_navigation_pin(zCRenderer& renderer, Point target, Point center, double edge,
        std::optional<std::size_t> custom_pin) {
    const double canvas = navigation_pin_size(edge);
    const auto [tip, outward, weight] = minimap::hud_pin_placement(target, edge, canvas);
    if (custom_pin && custom_pin_art) {
        // Turn one marker toward the rim instead of crossfading two copies.
        const double turn = weight * std::atan2(outward.sine, outward.cosine);
        map_pins::draw_marker(custom_pin_art, {center.x + tip.x, center.y + tip.y},
            map_pins::current[*custom_pin].icon, canvas, true, {std::cos(turn), std::sin(turn)});
        return;
    }
    if (!navigation_pin && !navigation_ink) return;
    const auto draw = [&](HudRotation rotation, double opacity) {
        if (opacity <= 0) return;
        const auto vertex = [&](Point offset, Point uv, zCOLOR color) {
            const auto delta = rotation.to_screen(offset);
            color.alpha = static_cast<unsigned char>(std::lround(255 * opacity));
            return hud_vertex({center.x + tip.x + delta.x, center.y + tip.y + delta.y}, uv, color);
        };
        if (navigation_pin) {
            const double bottom = canvas * minimap::destination_pin_tip_inset / minimap::destination_pin_canvas;
            constexpr Point corners[]{{0, 0}, {1, 0}, {1, 1}, {0, 1}};
            std::array<zTRndSimpleVertex, 4> quad;
            for (std::size_t i = 0; i < quad.size(); ++i) {
                const auto uv = corners[i];
                quad[i] = vertex({canvas * (uv.x - 0.5), bottom + canvas * (uv.y - 1)}, uv, zCOLOR(255, 255, 255));
            }
            renderer.DrawPolySimple(navigation_pin, quad.data(), int(quad.size()));
            return;
        }
        const auto shape = [&](std::initializer_list<Point> points, zCOLOR color) {
            std::array<zTRndSimpleVertex, 4> vertices;
            std::size_t i{};
            for (const auto point : points) vertices[i++] = vertex({point.x * canvas, point.y * canvas}, {0.5, 0.5}, color);
            renderer.DrawPolySimple(navigation_ink, vertices.data(), int(i));
        };
        shape({{0, -0.86}, {0.27, -0.57}, {0, 0}, {-0.27, -0.57}}, zCOLOR(168, 130, 77));
        shape({{0, -0.74}, {0.15, -0.57}, {0, -0.39}, {-0.15, -0.57}}, zCOLOR(134, 59, 49));
    };
    draw({}, 1 - weight);
    draw(outward, weight);
}

void draw_minimap_pins(Point center, double edge, double pixels_per_unit, HudRotation rotation,
        std::optional<std::size_t> custom_pin, double marker_fraction) {
    if (!custom_pin_art || map_pins::current.empty()) return;
    const double size = navigation_pin_size(edge);
    for (std::size_t i = 0; i < map_pins::current.size(); ++i) {
        if (custom_pin == i) continue;
        const auto& pin = map_pins::current[i];
        if (pin.hidden || pin.world != pins_world) continue;
        auto point = pin.point;
        auto origin = front_projection.position;
        if (pin.npc && pin.npc->session) {
            if (const auto* npc = find_map_npc(*pin.npc->session); npc && npc->script_instance == pin.npc->symbol) {
                const auto position = npc->marker_position(marker_fraction);
                point = {position.x, -position.z};
                origin = live_position;
            }
        }
        const auto offset = rotation.to_screen({(point.x - origin.x) * pixels_per_unit,
            (point.y + origin.z) * pixels_per_unit});
        // Leave room inside the dial for the shield above its anchor.
        if (std::hypot(offset.x, offset.y - size / 2) + size * 0.6 > edge) continue;
        if (!exploration_visible(point.x, -point.y)) continue;
        map_pins::draw_marker(custom_pin_art, {center.x + offset.x, center.y + offset.y}, pin.icon, size);
    }
}

class MinimapView final : public zCView {
public:
    MinimapView(int x, HudDimensions dimensions) :
        zCView(x, hud_margin, x + dimensions.width, hud_margin + dimensions.height) {}

    void Blit() override {
        if (this != view || !hud_visible || parent != screen || !front_texture || world_map_is_open() ||
                !zrenderer || texture_renderer != zrenderer || renderer_surface_lost(*zrenderer)) return;

        Point heading = live_heading;
        const bool has_heading = heading.x != 0 || heading.y != 0;
        if (!has_heading) heading = minimap::hud_north;
        const auto rotation = follow_heading ? HudRotation::following(heading) : HudRotation{};
        const Point center{pposx + psizex * 0.5, pposy + psizey * 0.5};
        const double half = psizey * 0.5;

        auto& renderer = *zrenderer;
        const auto alpha = renderer.GetAlphaBlendFunc();
        const auto alpha_source = renderer.GetAlphaBlendSource();
        const auto alpha_factor = renderer.GetAlphaBlendFactor();
        const auto depth_compare = renderer.GetZBufferCompare();
        const auto depth_write = renderer.GetZBufferWriteEnabled();
        const auto fog = renderer.GetFog();
        const auto bilinear = renderer.GetBilerpFilterEnabled();
        renderer.SetZBufferWriteEnabled(false);
        renderer.SetZBufferCompare(zRND_ZBUFFER_CMP_ALWAYS);
        renderer.SetFog(false);
        renderer.SetBilerpFilterEnabled(true);
        renderer.SetAlphaBlendSource(zRND_ALPHA_SOURCE_MATERIAL);
        renderer.SetAlphaBlendFactor(1.0f);
        renderer.SetAlphaBlendFunc(format == HudFormat::square ? zRND_ALPHA_FUNC_NONE : zRND_ALPHA_FUNC_BLEND);
        if (format == HudFormat::square && follow_heading)
            draw_square_fallback(renderer, front_texture, center, half, rotation);
        else
            draw_hud_quad(renderer, front_texture, center, half, rotation);

        renderer.SetAlphaBlendFunc(zRND_ALPHA_FUNC_BLEND);
        if (dimming_texture && surface_dimming.at(terrain_time_ms())) {
            if (format == HudFormat::square && follow_heading)
                draw_square_fallback(renderer, dimming_texture, center, half, rotation);
            else
                draw_hud_quad(renderer, dimming_texture, center, half, rotation);
        }
        const auto navigation = world_map_navigation();
        const auto dial = attached_dimensions.dial();
        const double edge = format == HudFormat::square ? half :
            2 * half * (dial.edge() - 7) / (minimap::bezel_size * dial.canvas_scale());
        const double pixels_per_unit = half / front_projection.radius;
        if (route_layer.texture && route_layer.half > 0) {
            const auto offset = rotation.to_screen(route_layer.offset);
            draw_hud_quad(renderer, route_layer.texture, {center.x + offset.x, center.y + offset.y}, route_layer.half, rotation);
        }
        // The terrain texture is composed asynchronously. Project NPCs from the actual
        // hero position so motion between texture uploads does not step their markers.
        const auto marker_fraction = animations_enabled ? map_npc_marker_fraction() : 1.0;
        if (navigation_ink) {
            constexpr float radius = 8;
            const auto reach = (std::max)(0.0, edge - radius - 2) / pixels_per_unit;
            if (item_search.minimap && hud_item_icons) {
                for (int index : item_search.locations) {
                    const auto& p = item_search.items[index];
                    const double dx = p.position.x - live_position.x, dy = live_position.z - p.position.z;
                    if (dx * dx + dy * dy > reach * reach || !exploration_visible(p.position.x, p.position.z)) continue;
                    const auto offset = rotation.to_screen({dx * pixels_per_unit, dy * pixels_per_unit});
                    draw_item_icon(renderer, hud_item_icons, p.icon(), {center.x + offset.x, center.y + offset.y}, 6, hud_depth());
                }
            }
            for (const auto& npc : map_npcs()) {
                if (!map_npc_category_visible(npc.hostile()) ||
                        (navigation.npc == npc.id && !navigation.custom_pin)) continue;
                if (std::abs(npc.position.x - live_position.x) > reach + 160 ||
                        std::abs(npc.position.z - live_position.z) > reach + 160) continue;
                const auto point = npc.marker_position(marker_fraction);
                if (!exploration_visible(point.x, point.z)) continue;
                const double dx = point.x - live_position.x, dy = live_position.z - point.z;
                if (dx * dx + dy * dy > reach * reach) continue;
                const auto offset = rotation.to_screen({dx * pixels_per_unit, dy * pixels_per_unit});
                draw_map_npc(renderer, *navigation_ink, npc_marker, {center.x + offset.x, center.y + offset.y}, radius,
                    npc.attitude, hud_depth());
            }
        }
        draw_minimap_pins(center, edge, pixels_per_unit, rotation, navigation.custom_pin, marker_fraction);
        if (bezel_texture) draw_hud_quad(renderer, bezel_texture, center, half, rotation);
        draw_compass_labels(renderer, GetFont(), center, half, rotation);
        if (navigation.destination) {
            auto origin = front_projection.position;
            auto pin = *navigation.destination;
            if (navigation.npc) {
                if (const auto* npc = find_map_npc(*navigation.npc)) {
                    const auto point = npc->marker_position(marker_fraction);
                    origin = live_position;
                    pin = {point.x, -point.z};
                }
            }
            if (exploration_visible(pin.x, -pin.y))
                draw_navigation_pin(renderer, rotation.to_screen({(pin.x - origin.x) * pixels_per_unit,
                    (pin.y + origin.z) * pixels_per_unit}), center, edge, navigation.custom_pin);
        }
        if (follow_heading || has_heading) {
            const double arrow_half = arrow_screen_size(psizey, attached_dimensions.dial()) * 0.5;
            if (solid_arrow) renderer.SetAlphaBlendFunc(zRND_ALPHA_FUNC_NONE);
            const auto arrow_rotation = follow_heading ? HudRotation{} : HudRotation{-heading.y, -heading.x};
            draw_player_arrow(renderer, center, arrow_half, arrow_rotation);
            if (solid_arrow) renderer.SetAlphaBlendFunc(zRND_ALPHA_FUNC_BLEND);
        }

        renderer.SetAlphaBlendFactor(alpha_factor);
        renderer.SetAlphaBlendSource(alpha_source);
        renderer.SetAlphaBlendFunc(alpha);
        renderer.SetBilerpFilterEnabled(bilinear);
        renderer.SetFog(fog);
        renderer.SetZBufferCompare(depth_compare);
        renderer.SetZBufferWriteEnabled(depth_write);
    }
};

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

struct TerrainRequest {
    minimap::Vec3 position;
    HudFormat mode;
    minimap::HudDial dial;
    int size;
    double radius;
    minimap::TileKey first;
    struct TileLayers {
        std::shared_ptr<const TerrainPixels> terrain;
        DecorationTilePixels decorations;
        InteriorTilePixels previous_floor, floor;
        unsigned terrain_weight{}, decoration_weight{}, floor_weight{255};
        HudTilePixels detailed_terrain;
        DecorationTilePixels detailed_decorations;
        InteriorTilePixels detailed_floor;
        unsigned detail_weight{}, floor_detail_weight{};
        InteriorTilePixels detailed_previous_floor;
        unsigned previous_floor_detail_weight{};
        minimap::ExplorationFogTile fog{};
        bool feather_fog{};
    };
    TileLayers visible[terrain_tile_span][terrain_tile_span];
    bool detailed{};
    unsigned surface_dimming{};
    bool exploration{};
};

TerrainRequest terrain_request(minimap::Vec3 position, HudFormat mode, minimap::HudDial dial, int size) {
    // The face keeps the same world span. Only the space behind the fixed-width rim changes.
    const double radius = hud_terrain_radius(mode, dial);
    const auto now = terrain_time_ms();
    std::erase_if(interior_tiles, [now](const auto& entry) {
        const auto& tile = entry.second;
        return !tile.current && (!tile.started || now - tile.started >= floor_fade_ms);
    });
    const auto [first, last] = minimap::hud_tile_bounds(position, terrain_reach(radius, size));
    TerrainRequest request{position, mode, dial, size, radius, first, {}};
    request.surface_dimming = surface_dimming.at(now);
    request.exploration = exploration_enabled();
    const auto fog_time = GetTickCount64();
    const double detail_blend = std::clamp((terrain_zoom - minimap::hud_detail_zoom_percent) /
        (minimap::hud_full_detail_zoom_percent - minimap::hud_detail_zoom_percent), 0.0, 1.0);
    const auto detail_weight = [&](ULONGLONG arrived) {
        return unsigned(std::lround(detail_blend * (arrived ? minimap::hud_fade_weight(now - arrived, terrain_fade_ms) : 255)));
    };
    // Take ownership of the visible CPU tiles without making copies of their pixels.
    for (int z = first.z; z <= last.z; ++z) {
        for (int x = first.x; x <= last.x; ++x) {
            auto& layers = request.visible[z - first.z][x - first.x];
            if (request.exploration) {
                layers.fog = exploration_fog_tile({x, z}, fog_time);
                layers.feather_fog = layers.fog.has_feather();
            }
            const auto base = tiles.find({x, z});
            if (base != tiles.end()) {
                layers.terrain = base->second.pixels;
                layers.terrain_weight = base->second.arrived ?
                    minimap::hud_fade_weight(now - base->second.arrived, terrain_fade_ms) : 255;
                layers.decorations = base->second.decorations;
                layers.decoration_weight = base->second.decorations_arrived ?
                    minimap::hud_fade_weight(now - base->second.decorations_arrived, terrain_fade_ms) : 255;
                layers.detailed_terrain = base->second.detailed_terrain;
                layers.detailed_decorations = base->second.detailed_decorations;
                if (layers.detailed_terrain) layers.detail_weight = detail_weight(base->second.detail_arrived);
            }
            auto floor = interior_tiles.find({x, z});
            if (floor != interior_tiles.end()) {
                layers.floor = floor->second.current;
                layers.floor_weight = floor->second.started ?
                    minimap::hud_fade_weight(now - floor->second.started, floor_fade_ms) : 255;
                if (layers.floor_weight < 255) {
                    layers.previous_floor = floor->second.previous;
                    layers.detailed_previous_floor = floor->second.previous_detail;
                    if (layers.detailed_previous_floor)
                        layers.previous_floor_detail_weight = detail_weight(floor->second.previous_detail_arrived);
                } else {
                    floor->second.previous.reset();
                    floor->second.previous_detail.reset();
                }
                layers.detailed_floor = floor->second.detail;
                if (layers.detailed_floor) layers.floor_detail_weight = detail_weight(floor->second.detail_arrived);
            }
            request.detailed |= layers.detail_weight || layers.floor_detail_weight || layers.previous_floor_detail_weight;
        }
    }
    return request;
}

template<int Size, int TileSize>
void write_terrain(void* buffer, int pitch, const TerrainRequest& request, std::uint16_t* dimming_pixels) {
    constexpr bool detailed = TileSize == minimap::Preview::detail_size;
    constexpr int FilterRadius = int(minimap::hud_filter_radius(
        2 * (detailed ? max_detail_radius : max_terrain_radius) / Size, TileSize) + 1);
    const auto& [position, mode, dial, size, radius, first, visible, use_detail, surface_dimming, exploration] = request;
    const double step = 2 * radius / Size;
    const double filter_radius = minimap::hud_filter_radius(step, TileSize);
    constexpr auto background = minimap::map_background;
    const auto tile_at = [&](minimap::TileKey key) -> const TerrainRequest::TileLayers* {
        const int tx = key.x - first.x, tz = key.z - first.z;
        if (tx < 0 || tx >= terrain_tile_span || tz < 0 || tz >= terrain_tile_span) return nullptr;
        return &visible[tz][tx];
    };
    const auto floor_sample = [&](const TerrainRequest::TileLayers& layer, int x, int y) {
        constexpr int ratio = TileSize / minimap::Preview::size;
        const int index = (y / ratio) * minimap::Preview::size + x / ratio;
        const int detail_index = y * TileSize + x;
        const auto sample = [&](const InteriorTilePixels& normal, const InteriorTilePixels& high, unsigned weight) {
            const auto texel = normal ? (*normal)[index] : minimap::Texel{};
            if constexpr (detailed) {
                if (weight) return minimap::hud_mix_overlay(texel, (*high)[detail_index], weight);
            }
            return texel;
        };
        const auto current = sample(layer.floor, layer.detailed_floor, layer.floor_detail_weight);
        if (layer.floor_weight == 255) return current;
        const auto previous = sample(layer.previous_floor, layer.detailed_previous_floor, layer.previous_floor_detail_weight);
        return minimap::hud_mix_overlay(previous, current, layer.floor_weight);
    };
    const auto terrain_color = [&](const TerrainRequest::TileLayers& layers, int x, int y) {
        const auto* layer = &layers;
        const auto floor = floor_sample(layers, x, y);
        // Composite at source resolution so the same filter smooths the seam.
        if (floor.alpha == 255) return floor.color;
        constexpr int ratio = TileSize / minimap::Preview::size;
        const int index = (y / ratio) * minimap::Preview::size + x / ratio;
        const int detail_index = y * TileSize + x;
        const auto outdoor = [&](minimap::Rgb base, const DecorationTilePixels& overlay, int i) {
            return overlay && (*overlay)[i].alpha ?
                minimap::hud_mix_rgb(base, (*overlay)[i].color, layer->decoration_weight) : base;
        };
        auto base = outdoor(layer->terrain ? (*layer->terrain)[index] : background, layer->decorations, index);
        if constexpr (detailed) {
            if (layer->detail_weight) {
                const auto sharper = outdoor((*layer->detailed_terrain)[detail_index], layer->detailed_decorations, detail_index);
                base = minimap::hud_mix_rgb(base, sharper, layer->detail_weight);
            }
        }
        if (layer->terrain) base = minimap::hud_mix_rgb(background, base, layer->terrain_weight);
        return minimap::hud_mix_rgb(base, floor.color, floor.alpha);
    };
    const auto fog_weight = [&](const TerrainRequest::TileLayers& layer, int x, int y) {
        if (!exploration) return 0u;
        constexpr int cell_pixels = TileSize / minimap::exploration_cells_per_tile;
        const int column = x / cell_pixels, row = y / cell_pixels;
        const auto own = layer.fog.at(column, row);
        if (own == 255) return own;
        const auto edge = layer.feather_fog ? layer.fog.feather(column, row,
            (x % cell_pixels + 0.5) / cell_pixels, (y % cell_pixels + 0.5) / cell_pixels) : 0;
        return own + ((255 - own) * edge + 127) / 255;
    };
    const auto fetch = [&](minimap::TileKey key, int x, int y) {
        const auto* layer = tile_at(key);
        if (!layer) return background;
        const auto weight = fog_weight(*layer, x, y);
        if (weight == 255) return background;
        const auto terrain = terrain_color(*layer, x, y);
        return weight ? minimap::hud_mix_rgb(terrain, background, weight) : terrain;
    };
    const auto outdoor_coverage = [&](minimap::TileKey key, int x, int y) {
        const auto* layer = tile_at(key);
        // Dim only exposed terrain, never the fog or empty margins.
        if (!layer || !layer->terrain) return minimap::Rgb{};
        const auto visible = 255 - fog_weight(*layer, x, y);
        const auto outdoor = 255 - floor_sample(*layer, x, y).alpha;
        return minimap::Rgb{std::uint8_t((outdoor * visible + 127) / 255), 0, 0};
    };

    using AxisTaps = std::array<minimap::TileTap, 2 * FilterRadius + 1>;
    std::array<AxisTaps, Size> x_taps;
    for (int x = 0; x < Size; ++x) {
        x_taps[x] = minimap::hud_filter_axis<FilterRadius, TileSize>(
            position.x - radius + (x + 0.5) * step, filter_radius);
    }
    using RowFilter = minimap::HudRowFilter<Size, 2 * FilterRadius + 1, TileSize>;
    RowFilter filter;
    std::optional<RowFilter> coverage_filter;
    if (dimming_pixels) coverage_filter.emplace();
    const auto* mask = mode == HudFormat::layered ? &terrain_mask<Size>(dial) : nullptr;
    const double canvas_step = minimap::bezel_size * dial.canvas_scale() / Size;
    const double dial_inner = dial.edge() - 3.2; // The baked bezel starts here.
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
        const double world_z = position.z + radius - (y + 0.5) * step;
        const auto z_taps = minimap::hud_filter_axis<FilterRadius, TileSize>(world_z, filter_radius);
        const auto active = filter.prepare(x_taps, z_taps, fetch);
        if (coverage_filter) {
            const auto coverage = coverage_filter->prepare(x_taps, z_taps, outdoor_coverage);
            auto* dimming_row = dimming_pixels + y * Size;
            const double dy = (y + 0.5 - Size / 2.0) * canvas_step;
            constexpr unsigned alpha_threshold[2][2]{{2, 10}, {14, 6}};
            for (int x = 0; x < Size; ++x) {
                const double dx = (x + 0.5 - Size / 2.0) * canvas_step;
                const bool on_face = mask ? x >= opaque && x < Size - opaque :
                    mode == HudFormat::square || (dx * dx + dy * dy < dial_inner * dial_inner &&
                        !((std::min)(std::abs(dx), std::abs(dy)) < 1.7 &&
                            (std::max)(std::abs(dx), std::abs(dy)) > dial.edge() - 7));
                const unsigned alpha = on_face ? (surface_dimming * RowFilter::pixel(coverage, z_taps, x).r + 127) / 255 : 0;
                // Dither only the overlay opacity; the underlying terrain keeps its full RGB range.
                const unsigned packed_alpha = alpha / 17 + (alpha % 17 > alpha_threshold[y & 1][x & 1]);
                dimming_row[x] = static_cast<std::uint16_t>(packed_alpha << 12);
            }
        }
        for (int x = start; x < end; ++x) {
            const auto color = filter.pixel(active, z_taps, x);
            if (mode == HudFormat::square) {
                const auto [r, g, b] = color;
                reinterpret_cast<std::uint16_t*>(row)[x] = static_cast<std::uint16_t>(((r & 0xf8) << 8) | ((g & 0xfc) << 3) | (b >> 3));
            } else if (mode == HudFormat::layered) {
                const unsigned alpha = x >= opaque && x < Size - opaque ? 0x8000 : 0;
                reinterpret_cast<std::uint16_t*>(row)[x] = static_cast<std::uint16_t>(alpha | minimap::hud_rgb555(color));
            } else {
                const auto pixel = Size == 256 && dial.scale == 1.0
                    ? minimap::hud_dial_pixel_256(color, x, y)
                    : minimap::hud_dial_pixel(color, x, y, Size, dial);
                if (mode == HudFormat::full_color) reinterpret_cast<std::uint32_t*>(row)[x] = pixel;
                else reinterpret_cast<std::uint16_t*>(row)[x] = minimap::hud_argb4444(pixel, x, y);
            }
        }
    }
}

template<int Size>
void write_terrain_at_size(void* buffer, int pitch, const TerrainRequest& request, std::uint16_t* dimming_pixels) {
    if (request.detailed) write_terrain<Size, minimap::Preview::detail_size>(buffer, pitch, request, dimming_pixels);
    else write_terrain<Size, minimap::Preview::size>(buffer, pitch, request, dimming_pixels);
}

void compose_terrain(void* buffer, int pitch, const TerrainRequest& request, std::uint16_t* dimming_pixels = nullptr) {
    switch (request.size) {
    case 1024: write_terrain_at_size<1024>(buffer, pitch, request, dimming_pixels); break;
    case 512: write_terrain_at_size<512>(buffer, pitch, request, dimming_pixels); break;
    case 256: write_terrain_at_size<256>(buffer, pitch, request, dimming_pixels); break;
    case 128: write_terrain_at_size<128>(buffer, pitch, request, dimming_pixels); break;
    }
}

struct TerrainFrame {
    std::unique_ptr<unsigned char[]> pixels;
    std::size_t capacity{};
    std::vector<std::uint16_t> dimming;
    bool composed{};
    Clock::time_point submitted{};
    double compose_ms{};
    TerrainProjection projection{};
};

void compose_terrain_frame(TerrainFrame& frame, const TerrainRequest& request) {
    const int size = request.size;
    const int pitch = size * (request.mode == HudFormat::full_color ? 4 : 2);
    const auto bytes = static_cast<std::size_t>(pitch) * size;
    if (frame.capacity < bytes) {
        frame.pixels = std::make_unique_for_overwrite<unsigned char[]>(bytes);
        frame.capacity = bytes;
    }
    frame.dimming.resize(request.surface_dimming ? static_cast<std::size_t>(size) * size : 0);
    compose_terrain(frame.pixels.get(), pitch, request, frame.dimming.empty() ? nullptr : frame.dimming.data());
    frame.projection = {request.position, request.radius};
}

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
                compose_terrain_frame(frame, request);
                frame.composed = true;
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

template<class Write>
zCTexture* upload_surface(zTRnd_TextureFormat pixel_format, int size, zCTexture* reusable, Write write,
        int* accepted_pitch = nullptr) {
    auto* texture = reusable ? reusable : zrenderer->CreateTexture();
    if (!texture) return nullptr;
    const bool alpha = pixel_format != zRND_TEX_FORMAT_RGB_565;
    const int row_bytes = size * (pixel_format == zRND_TEX_FORMAT_ARGB_8888 ? 4 : 2);
    zCTextureInfo info;
    info.texFormat = pixel_format;
    info.sizeX = info.refSizeX = info.sizeY = info.refSizeY = size;
    info.numMipMap = 1;
#ifdef __G1
    texture->cacheOutLock = true;
#else
    texture->canBeCachedOut = false;
#endif
    texture->hasAlpha = alpha;
    if (!texture->Lock(zTEX_LOCK_WRITE)) {
        texture->Release();
        return nullptr;
    }
    void* buffer{};
    int pitch{};
    const bool configured = reusable || texture->SetTextureInfo(info) != 0;
    const bool allocated = configured && texture->GetTextureBuffer(0, buffer, pitch);
    const auto actual = configured ? texture->GetTextureInfo() : info;
    const bool ready = allocated && buffer && pitch >= row_bytes &&
        actual.texFormat == pixel_format && actual.sizeX == size && actual.sizeY == size;
    if (ready) write(static_cast<unsigned char*>(buffer), pitch, row_bytes);
    const bool unlocked = texture->Unlock() != 0;
    if (unlocked && ready && texture->cacheState == zRES_CACHED_IN) {
        if (accepted_pitch) *accepted_pitch = pitch;
        return texture;
    }
    if (alpha) {
        char message[192];
        std::snprintf(message, sizeof(message),
            "union-hud: texture upload failed (size=%d format=%d actual=%d configured=%d buffer=%d pitch=%d need=%d unlock=%d cache=%u)",
            size, int(pixel_format), configured ? int(actual.texFormat) : -1, int(configured), int(allocated && buffer),
            pitch, row_bytes, int(unlocked), unsigned(texture->cacheState));
        log_line(message);
    }
    texture->Release();
    return nullptr;
}

zCTexture* upload_preview(minimap::Vec3 position, HudFormat mode, int size, minimap::HudDial geometry,
        zCTexture* reusable = nullptr, const TerrainFrame* frame = nullptr, int* accepted_pitch = nullptr) {
    const auto pixel_format = mode == HudFormat::full_color ? zRND_TEX_FORMAT_ARGB_8888 :
        mode == HudFormat::layered ? zRND_TEX_FORMAT_ARGB_1555 :
        mode == HudFormat::dithered ? zRND_TEX_FORMAT_ARGB_4444 : zRND_TEX_FORMAT_RGB_565;
    return upload_surface(pixel_format, size, reusable, [&](unsigned char* buffer, int pitch, int row_bytes) {
        if (frame) {
            const auto* pixels = frame->pixels.get();
            for (int y = 0; y < size; ++y) std::memcpy(buffer + y * pitch, pixels + y * row_bytes, row_bytes);
        } else {
            compose_terrain(buffer, pitch, terrain_request(position, mode, geometry, size));
        }
    }, accepted_pitch);
}

zCTexture* upload_dimming(const TerrainFrame& frame, int side, zCTexture* reusable) {
    return upload_surface(zRND_TEX_FORMAT_ARGB_4444, side, reusable,
        [&](unsigned char* buffer, int pitch, int row_bytes) {
            for (int y = 0; y < side; ++y)
                std::memcpy(buffer + y * pitch, frame.dimming.data() + y * side, row_bytes);
        });
}

zCTexture* upload_bezel(int size, minimap::HudDial geometry) {
    return upload_surface(zRND_TEX_FORMAT_ARGB_4444, size, nullptr, [&](unsigned char* buffer, int pitch, int) {
        for (int y = 0; y < size; ++y) {
            auto* row = reinterpret_cast<std::uint16_t*>(buffer + y * pitch);
            for (int x = 0; x < size; ++x) row[x] = minimap::hud_bezel_argb4444(x, y, size, geometry);
        }
    });
}

std::uint16_t pack_argb4444(std::uint32_t pixel) {
    // Round without dithering, retaining edge color at zero alpha.
    const auto channel = [pixel](int shift) { return (((pixel >> shift) & 255) + 8) / 17; };
    return static_cast<std::uint16_t>((channel(24) << 12) | (channel(16) << 8) | (channel(8) << 4) | channel(0));
}

void prepare_navigation_textures() {
    if (navigation_textures_tried || (!world_map_navigation().destination && map_npcs().empty() &&
            !(item_search.minimap && item_search.active()))) return;
    navigation_textures_tried = true;
    hud_item_icons = upload_item_icons();
    npc_marker = upload_map_npc_marker();
    navigation_ink = upload_surface(zRND_TEX_FORMAT_RGB_565, 16, nullptr,
        [](unsigned char* buffer, int pitch, int row_bytes) {
            for (int y = 0; y < 16; ++y) std::memset(buffer + y * pitch, 255, row_bytes);
        });
    const auto upload_pin = []<class Pixel>(zTRnd_TextureFormat pixel_format) {
        constexpr int size = minimap::destination_pin_texture_size;
        return upload_surface(pixel_format, size, nullptr, [&](unsigned char* buffer, int pitch, int) {
            for (int y = 0; y < size; ++y) {
                auto* row = reinterpret_cast<Pixel*>(buffer + y * pitch);
                for (int x = 0; x < size; ++x) {
                    const auto pixel = minimap::destination_pin_texture_pixel(x, y);
                    if constexpr (sizeof(Pixel) == 4) row[x] = pixel;
                    else row[x] = pack_argb4444(pixel);
                }
            }
        });
    };
    if (format == HudFormat::full_color)
        navigation_pin = upload_pin.operator()<std::uint32_t>(zRND_TEX_FORMAT_ARGB_8888);
    if (!navigation_pin)
        navigation_pin = upload_pin.operator()<std::uint16_t>(zRND_TEX_FORMAT_ARGB_4444);
}

void prepare_navigation_route(const WorldMapNavigation& navigation, int height, ULONGLONG now) {
    if (navigation.remaining.empty() || height <= 0 || front_projection.radius <= 0) {
        route_layer.half = 0;
        route_layer.projection.reset();
        return;
    }

    // Keep the stroke in screen pixels and rotate it with the displayed terrain.
    // The small reduction only applies to minimaps that exceed the texture limit.
    const double sample_scale = (std::min)(1.0, 1020.0 / height);
    const double map_half = height * 0.5 * sample_scale;
    const auto dial = attached_dimensions.dial();
    const double edge = format == HudFormat::square ? map_half :
        2 * map_half * (dial.edge() - 0.6) / (minimap::bezel_size * dial.canvas_scale());
    const auto& position = front_projection.position;
    const double pixels_per_unit = map_half / front_projection.radius;
    const auto project = [&](Point point) {
        return Point{(point.x - position.x) * pixels_per_unit, (point.y + position.z) * pixels_per_unit};
    };
    auto from = project(navigation.route_head);
    const std::array<double, 7> projection{position.x, position.z, front_projection.radius, double(height),
        std::round(from.x * 4), std::round(from.y * 4), double(navigation.remaining.size())};
    const auto fog_revision = exploration_enabled() ? exploration_revision() : 0;
    if (navigation.route_revision == route_layer.revision && route_layer.fog_revision == fog_revision &&
            route_layer.projection == projection) return;
    route_layer.half = 0;
    if (now < route_layer.retry) return;
    route_layer.projection.reset();
    route_layer.revision = navigation.route_revision;
    route_layer.fog_revision = fog_revision;

    // Cut coverage at the circular rim rather than pulling each segment's
    // centerline inward by its stroke radius. Preserve all re-entering segments.
    const int limit = int(std::ceil(edge));
    const int stride = 2 * limit;
    const minimap::MapRect clip{-double(limit), -double(limit), double(limit), double(limit)};
    route_layer.coverage.assign(std::size_t(stride) * stride, {});
    int left = limit, top = limit, right = -limit, bottom = -limit;
    const auto add = [&](int x, int y, minimap::RouteCoverage sample) {
        sample = minimap::clip_route_pixel_to_circle(sample, {double(x), double(y)}, edge);
        if (!sample.outline) return;
        auto& pixel = route_layer.coverage[(y + limit) * stride + x + limit];
        pixel.outline |= sample.outline;
        pixel.core |= sample.core;
        left = (std::min)(left, x);
        top = (std::min)(top, y);
        right = (std::max)(right, x);
        bottom = (std::max)(bottom, y);
    };
    for (const auto point : navigation.remaining) {
        const auto to = project(point);
        minimap::rasterize_route_segment(from, to, clip, add, sample_scale);
        from = to;
    }
    if (right < left) {
        route_layer.projection = projection;
        return;
    }

    // Use one transparent texel of padding for bilinear filtering. Upload the
    // bounds of the line, which are generally much smaller than the dial.
    const int side = int(std::bit_ceil(unsigned((std::max)({16, right - left + 3, bottom - top + 3}))));
    constexpr auto shadow = minimap::route_shadow;
    constexpr auto transparent = std::uint32_t((shadow.r << 16) | (shadow.g << 8) | shadow.b);
    route_layer.pixels.assign(std::size_t(side) * side, transparent);
    for (int y = top; y <= bottom; ++y) {
        for (int x = left; x <= right; ++x) {
            const auto pixel = route_layer.coverage[(y + limit) * stride + x + limit];
            if (pixel.outline && exploration_visible(position.x + (x + 0.5) / pixels_per_unit,
                    position.z - (y + 0.5) / pixels_per_unit))
                route_layer.pixels[(y - top + 1) * side + x - left + 1] =
                    minimap::route_coverage_argb(pixel, shadow, minimap::route_gold);
        }
    }

    auto* texture = std::exchange(route_layer.texture, nullptr);
    if (texture && route_layer.side != side) {
        texture->Release();
        texture = nullptr;
    }
    route_layer.texture = upload_world_map_argb(route_layer.pixels, side, texture);
    if (!route_layer.texture && texture)
        route_layer.texture = upload_world_map_argb(route_layer.pixels, side);
    if (!route_layer.texture) {
        route_layer.retry = now + 1000;
        return;
    }
    route_layer.side = side;
    route_layer.offset = {(left - 1 + side * 0.5) / sample_scale, (top - 1 + side * 0.5) / sample_scale};
    route_layer.half = side * 0.5 / sample_scale;
    route_layer.projection = projection;
}

zCTexture* upload_arrow(zTRnd_TextureFormat pixel_format, int size, double screen_size) {
    return upload_surface(pixel_format, size, nullptr, [&](unsigned char* buffer, int pitch, int) {
        for (int y = 0; y < size; ++y) {
            for (int x = 0; x < size; ++x) {
                if (pixel_format == zRND_TEX_FORMAT_RGB_565) {
                    reinterpret_cast<std::uint16_t*>(buffer + y * pitch)[x] = 0xf6b3;
                    continue;
                }
                const auto pixel = minimap::arrow_texture_pixel(x, y, size, screen_size);
                if (pixel_format == zRND_TEX_FORMAT_ARGB_8888) {
                    reinterpret_cast<std::uint32_t*>(buffer + y * pitch)[x] = pixel;
                } else {
                    reinterpret_cast<std::uint16_t*>(buffer + y * pitch)[x] = pack_argb4444(pixel);
                }
            }
        }
    });
}

void release_panel() noexcept {
    if (terrain_worker) terrain_worker->discard();
    clear_zoom_notice();
    auto* panel = std::exchange(view, nullptr);
    auto* root = std::exchange(parent, nullptr);
    if (auto* texture = std::exchange(front_texture, nullptr)) texture->Release();
    if (auto* texture = std::exchange(spare_texture, nullptr)) texture->Release();
    if (auto* texture = std::exchange(dimming_texture, nullptr)) texture->Release();
    if (auto* texture = std::exchange(spare_dimming_texture, nullptr)) texture->Release();
    dimming_retry = 0;
    if (auto* texture = std::exchange(bezel_texture, nullptr)) texture->Release();
    if (auto* texture = std::exchange(arrow_texture, nullptr)) texture->Release();
    if (auto* texture = std::exchange(navigation_pin, nullptr)) texture->Release();
    if (auto* texture = std::exchange(navigation_ink, nullptr)) texture->Release();
    if (auto* texture = std::exchange(hud_item_icons, nullptr)) texture->Release();
    if (auto* texture = std::exchange(custom_pin_art, nullptr)) texture->Release();
    if (auto* texture = std::exchange(npc_marker, nullptr)) texture->Release();
    if (route_layer.texture) route_layer.texture->Release();
    route_layer = {};
    navigation_textures_tried = false;
    texture_renderer = nullptr;
    timing = {};
    if (!panel) return;
    if (root != screen) {
        log_line("union-hud: screen root changed; not touching the old view");
        return;
    }
    root->RemoveItem(panel);
    delete panel;
}

bool attach_panel(HudDimensions dimensions, HudFormat mode, zCTexture* texture, zCTexture* rim_texture) {
    const int x = hud_x(dimensions.width);
    zCView* panel{};
    try {
        panel = new MinimapView(x, dimensions);
    } catch (...) {
        // The view uses the engine's class-specific allocator.
    }
    if (!panel) {
        log_line("union-hud: could not create screen view");
        return false;
    }
    release_panel();
    parent = screen;
    parent->InsertItem(panel);
    view = panel;
    panel->SetFont(zSTRING("font_old_10_white.tga"));
    // Keep ownership of the surfaces while the view uses them for drawing.
    texture->AddRef();
    front_texture = texture;
    if (rim_texture) rim_texture->AddRef();
    bezel_texture = rim_texture;
    const auto arrow_format = mode == HudFormat::full_color ? zRND_TEX_FORMAT_ARGB_8888 : zRND_TEX_FORMAT_ARGB_4444;
    const auto arrow_size = arrow_screen_size(screen->nay(dimensions.height), dimensions.dial());
    arrow_texture = upload_arrow(arrow_format, minimap::arrow_texture_size, arrow_size);
    if (!arrow_texture && arrow_format == zRND_TEX_FORMAT_ARGB_8888)
        arrow_texture = upload_arrow(zRND_TEX_FORMAT_ARGB_4444, minimap::arrow_texture_size, arrow_size);
    if (!arrow_texture) arrow_texture = upload_arrow(zRND_TEX_FORMAT_ARGB_4444, minimap::arrow_size, arrow_size);
    solid_arrow = !arrow_texture;
    if (solid_arrow) arrow_texture = upload_arrow(zRND_TEX_FORMAT_RGB_565, minimap::arrow_size, arrow_size);
    if (!arrow_texture) log_line("union-hud: could not create arrow texture");
    custom_pin_art = map_pins::upload_art();
    texture_renderer = zrenderer;
    reuse_texture = true;
    format = mode;
    attached_dimensions = dimensions;
    return true;
}

bool rebuild_panel(HudDimensions dimensions, minimap::Vec3 position) {
    const auto geometry = dimensions.dial();
    const auto try_upload = [&](HudFormat mode, int size) {
        int pitch{};
        auto* texture = upload_preview(position, mode, size, geometry, nullptr, nullptr, &pitch);
        if (!texture) return false;
        zCTexture* rim{};
        int rim_size = 0;
        if (mode == HudFormat::layered) {
            for (rim_size = std::clamp(dimensions.texture_size * 2, 256, 1024);
                    rim_size >= 256; rim_size /= 2) {
                rim = upload_bezel(rim_size, geometry);
                if (rim) break;
            }
        }
        const bool attached = (mode != HudFormat::layered || rim) && attach_panel(dimensions, mode, texture, rim);
        if (rim) rim->Release();
        if (attached) {
            terrain_size = size;
            char message[192];
            std::snprintf(message, sizeof(message),
                "union-hud: live screen view attached (size=%d%%, side=%dpx, terrain=%d, format=%d, textureFormat=%d, pitch=%d, bezel=%d)",
                hud_size_percent, screen->nay(dimensions.height), size, int(mode),
                int(texture->GetTextureInfo().texFormat), pitch, rim_size);
            log_line(message);
        }
        texture->Release(); // The panel keeps its own reference.
        return attached;
    };

    for (int size = dimensions.texture_size; size >= 128; size /= 2) {
        if (try_upload(HudFormat::full_color, size) || try_upload(HudFormat::layered, size) ||
                try_upload(HudFormat::dithered, size)) return true;
    }
    return try_upload(HudFormat::square, 128);
}
} // namespace

namespace {
class RamView final : public zCView {
public:
    RamView() : zCView(0, 0, 8192, 8192) {}
    void Blit() override {
        if (!world_map_is_open()) zCView::Blit();
    }
};
RamView* ram_panel{};
zCView* ram_root{};
ULONGLONG ram_next{};
bool ram_enabled{}, f7_down{};
}

void remove_ram_overlay() noexcept {
    ram_lines[0][0] = '\0';
    auto* panel = std::exchange(ram_panel, nullptr);
    auto* root = std::exchange(ram_root, nullptr);
    ram_next = 0;
    if (!panel || !root || root != screen) return;
    root->RemoveItem(panel);
    delete panel;
}

void update_ram_overlay(std::size_t texture_bytes) noexcept {
    // Keep F7 reserved until release, even if Shift is released first.
    const bool down = hWndApp && GetForegroundWindow() == hWndApp && zinput && zinput->KeyPressed(KEY_F7);
    if (!down) debug_shortcut_held = false;
    if (down && !f7_down && GetAsyncKeyState(VK_SHIFT) < 0) {
        debug_shortcut_held = true;
        ram_enabled = !ram_enabled;
        if (!ram_enabled) remove_ram_overlay();
    }
    f7_down = down;
    if (!ram_enabled) return;
    if (ram_root != screen) remove_ram_overlay();
    const auto now = GetTickCount64();
    if (!screen || now < ram_next) return;
    ram_next = now + 1000;
    try {
        const auto total = bettermap_live_bytes();
        RamTiles result;
        for (const auto& [key, tile] : tiles) {
            result.add(tile.pixels);
            result.add(tile.decorations);
            result.add(tile.detailed_terrain);
            result.add(tile.detailed_decorations);
        }
        for (const auto& [key, tile] : interior_tiles) {
            result.add(tile.previous);
            result.add(tile.current);
            result.add(tile.detail);
            result.add(tile.previous_detail);
        }
        count_atlas_pixels(result);
        const auto known = texture_bytes + result.bytes;
        constexpr double mib = 1024 * 1024;
        std::snprintf(ram_lines[0], 64, "BetterMap RAM: ~%.1f MiB", total / mib);
        std::snprintf(ram_lines[1], 64, "Textures: %.1f / 40 MiB", texture_bytes / mib);
        std::snprintf(ram_lines[2], 64, "Map tiles: %.1f MiB", result.bytes / mib);
        std::snprintf(ram_lines[3], 64, "Other: %.1f MiB", (total > known ? total - known : 0) / mib);
        std::snprintf(ram_lines[4], 64, "HD disk: %zu / %zu", hd_disk_files, detail_slots);
        if (!ram_panel) {
            ram_panel = new RamView;
            if (!ram_panel) return;
            ram_root = screen;
            ram_root->InsertItem(ram_panel);
            ram_panel->SetFont(zSTRING("font_old_10_white.tga"));
            ram_panel->SetFontColor(zCOLOR(255, 242, 207));
        }
        auto* font = ram_panel->GetFont();
        if (!font) return;
        ram_panel->ClrPrintwin();
        const int row = font->GetFontY() + 2;
        int width = 0;
        for (const auto& line : ram_lines) width = (std::max)(width, font->GetFontX(zSTRING(line)));
        ram_panel->SetSize(screen->anx(width + 12), screen->any(ram_line_count * row + 6));
        ram_panel->SetPos(screen->anx(12), screen->any(12));
        for (int i = 0; i < ram_line_count; ++i) ram_panel->Print(0, ram_panel->any(i * row), zSTRING(ram_lines[i]));
    } catch (...) {
        remove_ram_overlay();
    }
}

bool has_union_hud_tile(minimap::TileKey key) noexcept { return tiles.contains(key); }
bool union_hud_enabled() noexcept { return hud_enabled; }
bool union_hud_surface_ready() noexcept {
    return view && front_texture && parent == screen && texture_renderer == zrenderer;
}

zCTexture* upload_world_map_rgb(const minimap::Rgb* pixels, int side, zCTexture* format_source) {
    const auto upload = [&](zTRnd_TextureFormat pixel_format) {
        return upload_surface(pixel_format, side, nullptr, [&](unsigned char* buffer, int pitch, int) {
            for (int y = 0; y < side; ++y) {
                const auto* source = pixels + y * side;
                auto* row = buffer + y * pitch;
                for (int x = 0; x < side; ++x) {
                    const auto [r, g, b] = source[x];
                    if (pixel_format == zRND_TEX_FORMAT_ARGB_8888)
                        reinterpret_cast<std::uint32_t*>(row)[x] = 0xff000000u | (r << 16) | (g << 8) | b;
                    else
                        reinterpret_cast<std::uint16_t*>(row)[x] =
                            static_cast<std::uint16_t>(((r & 0xf8) << 8) | ((g & 0xfc) << 3) | (b >> 3));
                }
            }
        });
    };
    if (format_source) return upload(format_source->GetTextureInfo().texFormat);
    if (zrenderer->SupportsTextureFormatHardware(zRND_TEX_FORMAT_ARGB_8888)) {
        if (auto* texture = upload(zRND_TEX_FORMAT_ARGB_8888)) return texture;
    }
    return upload(zRND_TEX_FORMAT_RGB_565);
}

zCTexture* upload_world_map_argb(std::span<const std::uint32_t> pixels, int side,
        zCTexture* reusable, bool binary_alpha) {
    const auto upload = [&](zTRnd_TextureFormat format) {
        return upload_surface(format, side, reusable, [&](unsigned char* buffer, int pitch, int row_bytes) {
            for (int y = 0; y < side; ++y) {
                const auto* source = pixels.data() + y * side;
                if (format == zRND_TEX_FORMAT_ARGB_8888) {
                    std::memcpy(buffer + y * pitch, source, row_bytes);
                } else if (format == zRND_TEX_FORMAT_ARGB_1555) {
                    auto* row = reinterpret_cast<std::uint16_t*>(buffer + y * pitch);
                    for (int x = 0; x < side; ++x) {
                        const auto pixel = source[x];
                        row[x] = static_cast<std::uint16_t>(((pixel >> 16) & 0x8000u) |
                            ((pixel >> 9) & 0x7c00u) | ((pixel >> 6) & 0x03e0u) | ((pixel >> 3) & 0x001fu));
                    }
                } else {
                    auto* row = reinterpret_cast<std::uint16_t*>(buffer + y * pitch);
                    for (int x = 0; x < side; ++x) row[x] = pack_argb4444(source[x]);
                }
            }
        });
    };
    if (reusable) return upload(reusable->GetTextureInfo().texFormat);
    if (zrenderer->SupportsTextureFormatHardware(zRND_TEX_FORMAT_ARGB_8888)) {
        if (auto* texture = upload(zRND_TEX_FORMAT_ARGB_8888)) return texture;
    }
    // Interior texels are either opaque or transparent. Use the extra bits for RGB.
    if (binary_alpha && zrenderer->SupportsTextureFormatHardware(zRND_TEX_FORMAT_ARGB_1555)) {
        if (auto* texture = upload(zRND_TEX_FORMAT_ARGB_1555)) return texture;
    }
    return upload(zRND_TEX_FORMAT_ARGB_4444);
}

bool set_union_hud_tile(const HudTile& tile) {
    const auto now = animations_enabled ? terrain_time_ms() : 0;
    const bool inserted = tiles.try_emplace(tile.key, TerrainTile{tile.pixels, now}).second;
    if (inserted) {
        tiles_changed = true;
        if (now) fade_until = (std::max)(fade_until, now + terrain_fade_ms);
    }
    return inserted;
}

bool needs_union_hud_decorations(minimap::TileKey key) noexcept {
    const auto tile = tiles.find(key);
    return tile != tiles.end() && !tile->second.decorations_ready;
}

bool needs_union_hud_detail(minimap::TileKey key) noexcept {
    const auto tile = tiles.find(key);
    return tile != tiles.end() && tile->second.decorations_ready && !tile->second.detail_ready;
}

bool needs_union_hud_floor_detail(minimap::TileKey key, const InteriorTilePixels& floor) noexcept {
    const auto tile = interior_tiles.find(key);
    return floor && tile != interior_tiles.end() && tile->second.current == floor && !tile->second.detail_ready;
}

void set_union_hud_detail(minimap::TileKey key, HudTilePixels terrain, DecorationTilePixels decorations) {
    const auto found = tiles.find(key);
    if (found == tiles.end()) return;
    auto& tile = found->second;
    tile.detail_ready = true;
    if (!terrain) return;
    tile.detailed_terrain = std::move(terrain);
    tile.detailed_decorations = std::move(decorations);
    tile.detail_arrived = animations_enabled ? terrain_time_ms() : 0;
    if (tile.detail_arrived) fade_until = (std::max)(fade_until, tile.detail_arrived + terrain_fade_ms);
    tiles_changed = true;
    char message[96];
    std::snprintf(message, sizeof(message), "union-hud: detailed terrain tile=%d,%d size=%d", key.x, key.z,
        minimap::Preview::detail_size);
    log_line(message);
}

void set_union_hud_floor_detail(minimap::TileKey key, InteriorTilePixels floor, InteriorTilePixels detail) {
    const auto found = interior_tiles.find(key);
    if (found == interior_tiles.end() || found->second.current != floor) return;
    auto& tile = found->second;
    tile.detail_ready = true;
    if (!detail) return;
    tile.detail = std::move(detail);
    tile.detail_arrived = animations_enabled ? terrain_time_ms() : 0;
    if (tile.detail_arrived) fade_until = (std::max)(fade_until, tile.detail_arrived + terrain_fade_ms);
    tiles_changed = true;
    char message[96];
    std::snprintf(message, sizeof(message), "union-hud: detailed interior tile=%d,%d size=%d", key.x, key.z,
        minimap::Preview::detail_size);
    log_line(message);
}

void set_union_hud_decorations(minimap::TileKey key, DecorationTilePixels pixels) {
    const auto found = tiles.find(key);
    if (found == tiles.end()) return;
    auto& tile = found->second;
    tile.decorations_ready = true;
    if (!pixels) return;
    tile.decorations = std::move(pixels);
    tile.decorations_arrived = animations_enabled ? terrain_time_ms() : 0;
    if (tile.decorations_arrived)
        fade_until = (std::max)(fade_until, tile.decorations_arrived + terrain_fade_ms);
    tiles_changed = true;
}

static InteriorTilePixels floor_at_time(const FloorTile& tile, ULONGLONG now) {
    if (!tile.started) return tile.current;
    const auto weight = minimap::hud_fade_weight(now - tile.started, floor_fade_ms);
    if (!weight) return tile.previous;
    if (weight == 255) return tile.current;
    // Only an interrupted transition needs a snapshot. Keep the terrain
    // transparent underneath so its own fade can continue independently.
    auto mixed = std::make_shared<std::vector<minimap::Texel>>(minimap::Preview::size * minimap::Preview::size);
    for (std::size_t i = 0; i < mixed->size(); ++i) {
        const auto from = tile.previous ? (*tile.previous)[i] : minimap::Texel{};
        const auto to = tile.current ? (*tile.current)[i] : minimap::Texel{};
        (*mixed)[i] = minimap::hud_mix_overlay(from, to, weight);
    }
    return mixed;
}

void set_union_hud_interior(std::optional<InteriorTileSet> next, bool switch_floor) {
    floor_available = next && !next->empty();
    const auto now = animations_enabled ? terrain_time_ms() : 0;
    bool changed{};
    const auto transition = [&](FloorTile& tile, const InteriorTilePixels& target) {
        if (tile.current == target) return;
        InteriorTilePixels previous;
        try {
            if (now) previous = floor_at_time(tile, now);
        } catch (const std::bad_alloc&) {
            previous = tile.current;
        }
        // A settled floor keeps its detail while fading out. Interrupted
        // transitions already use the snapshot of both standard floor layers.
        auto detail = now && previous && previous == tile.current ? std::move(tile.detail) : nullptr;
        const auto detail_arrived = tile.detail_arrived;
        tile = {std::move(previous), target, now};
        tile.previous_detail = std::move(detail);
        tile.previous_detail_arrived = detail_arrived;
        changed = true;
    };
    for (auto& [key, tile] : interior_tiles)
        if (!next || !next->contains(key)) transition(tile, nullptr);
    if (next)
        for (const auto& [key, target] : *next) transition(interior_tiles[key], target);
    if (!changed) return;
    tiles_changed = true;
    if (now) fade_until = (std::max)(fade_until, now + floor_fade_ms);
    if (switch_floor) {
        if (terrain_worker) terrain_worker->discard();
        next_upload = 0;
    }
}

void trim_union_hud_tiles(minimap::TileKey center, double reach) noexcept {
    const int cache_radius = (std::max)(3, int(std::ceil(reach / minimap::hud_tile_side)));
    tiles_changed |= std::erase_if(tiles, [&](const auto& entry) {
        return std::abs(entry.first.x - center.x) > cache_radius ||
            std::abs(entry.first.z - center.z) > cache_radius;
    }) != 0;
    const auto outside_detail = [center](minimap::TileKey key) {
        return std::abs(key.x - center.x) > 1 || std::abs(key.z - center.z) > 1;
    };
    for (auto& [key, tile] : tiles) {
        if (!tile.detail_ready || !outside_detail(key)) continue;
        tile.detailed_terrain.reset();
        tile.detailed_decorations.reset();
        tile.detail_ready = false;
        tiles_changed = true;
    }
    for (auto& [key, tile] : interior_tiles) {
        if (!tile.detail_ready || !outside_detail(key)) continue;
        tile.detail.reset();
        tile.detail_ready = false;
        tiles_changed = true;
    }
}

double union_hud_capture_radius() noexcept {
    const auto dimensions = attached_dimensions.width ? attached_dimensions : hud_dimensions();
    const auto scale = dimensions.width ? (std::max)(1.0, dimensions.dial().terrain_window_scale()) :
        minimum_dial.terrain_window_scale();
    return terrain_reach(terrain_radius((std::min)(terrain_zoom, requested_zoom), scale), 128);
}

double union_hud_detail_radius() noexcept {
    if (requested_zoom <= minimap::hud_detail_zoom_percent) return 0;
    const auto dimensions = attached_dimensions.width ? attached_dimensions : hud_dimensions();
    const auto scale = dimensions.width ? (std::max)(1.0, dimensions.dial().terrain_window_scale()) :
        minimum_dial.terrain_window_scale();
    return terrain_reach(terrain_radius(requested_zoom, scale), 128);
}

bool refresh_union_hud_presentation() noexcept {
    const bool in_game = ogame && player;
    const bool in_inventory = in_game && player->inventory2.IsOpen();
    const auto* mob = in_game ? player->GetInteractMob() : nullptr;
    const auto* chest = mob && zCObject::CheckInheritance(oCMobContainer::classDef, mob->_GetClassDef())
        ? static_cast<const oCMobContainer*>(mob) : nullptr;
    const bool chest_open = chest && chest->items && chest->items->IsOpen();

    auto* dialogue = in_game ? &oCInformationManager::GetInformationManager() : nullptr;
    const bool in_dialogue = dialogue && !dialogue->HasFinished();
    const bool trading = in_dialogue && dialogue->Mode == oCInformationManager::INFO_MGR_MODE_TRADE;
    const bool hide_for_panels = chest_open || trading;
    const bool visible = hud_enabled && !hide_for_panels && !(in_dialogue && !show_during_dialogue) &&
        !(in_inventory && inventory_behavior == InventoryBehavior::hide);
    const bool on_left = preferred_on_left ||
        (!hide_for_panels && in_inventory && inventory_behavior == InventoryBehavior::move_left);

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
        if (!visible && terrain_worker) terrain_worker->discard();
        if (visible) {
            tiles_changed = true;
            next_upload = 0;
        }
    }
    return visible;
}

static void set_map_animations(bool enabled) {
    if (animations_enabled == enabled) return;
    animations_enabled = enabled;
    if (!enabled) {
        for (auto& entry : tiles) {
            entry.second.arrived = 0;
            entry.second.decorations_arrived = 0;
        }
        std::erase_if(interior_tiles, [](const auto& entry) { return !entry.second.current; });
        for (auto& entry : interior_tiles) {
            entry.second.previous.reset();
            entry.second.started = 0;
        }
        surface_dimming.started = 0;
        fade_until = 0;
        last_upload_fading = false;
        if (terrain_worker) terrain_worker->discard();
        tiles_changed = true;
        next_upload = 0;
    }
}

static void refresh_hud_textures(double capture_ms, bool menu_preview) noexcept;

void read_union_hud_options(bool menu_preview) {
    if (!zoptions) return;
    if (!menu_preview) save_zoom_option();
    const zSTRING section("BetterMap");
    // The menu edits the temporary values; gameplay uses the committed ones.
    const int previous_read_mode = std::exchange(zoptions->m_bReadTemp, menu_preview ? 1 : 0);
    hud_enabled = zoptions->ReadInt(section, "ShowMinimap", 1) != 0;
    preferred_on_left = zoptions->ReadInt(section, "Position", 0) == 1;
    const int inventory = zoptions->ReadInt(section, "InventoryBehavior", 0);
    show_during_dialogue = zoptions->ReadInt(section, "DialogueBehavior", 0) == 1;
    const int size_index = zoptions->ReadInt(section, "MinimapSize", 2);
    const int compass_index = zoptions->ReadInt(section, "CompassLabels", 0);
    follow_heading = zoptions->ReadInt(section, "Orientation", 0) != 1;
    const int dimming_mode = zoptions->ReadInt(section, "InteriorDimmingMode", 0);
    const float dimming = zoptions->ReadReal(section, "InteriorDimming", 0.75f);
    const auto dimming_weight = unsigned(std::lround((std::isfinite(dimming) ? std::clamp(dimming, 0.0f, 1.0f) : 0.75f) * 255));
    minimap_dimming = dimming_mode == 1 || dimming_mode == 2 ? dimming_weight : 0;
    set_world_map_surface_dimming(dimming_mode != 1 && dimming_mode != 3 ? dimming_weight : 0);
    const bool exploration = zoptions->ReadInt(section, "ExplorationMode", 1) != 0;
    const bool fog_changed = exploration_enabled() != exploration;
    if (fog_changed) set_exploration_enabled(exploration);
    if (!menu_preview) {
        set_map_animations(zoptions->ReadInt(section, "MapAnimations", 1) != 0);
        set_world_map_animations(animations_enabled);
        set_exploration_animations(animations_enabled);
        set_exploration_radius(read_exploration_radius());
        const auto [out_key, in_key, world_key] = read_map_keys();
        zoom_out_key = out_key;
        zoom_in_key = in_key;
        set_world_map_key(world_key);
        const char* zoom_option = "ZoomPercentHundredths";
        const double saved_zoom = zoptions->EntryExists(section, zoom_option) ?
            zoptions->ReadInt(section, zoom_option, 0) / 100.0 : 0;
        requested_zoom = saved_zoom >= minimap::hud_min_zoom_percent && saved_zoom <= minimap::hud_max_zoom_percent ?
            saved_zoom : minimap::legacy_hud_zoom_percent(zoptions->ReadInt(section, "ZoomLevel", 2));
    }
    zoptions->m_bReadTemp = previous_read_mode;

    const int size_percent = size_index >= 0 && size_index <= 6 ? 50 + 25 * size_index : 100;
    if (fog_changed || hud_size_percent != size_percent) {
        hud_size_percent = size_percent;
        if (terrain_worker) terrain_worker->discard();
        tiles_changed = true;
        next_upload = 0;
    }
    switch (inventory) {
    case 1: inventory_behavior = InventoryBehavior::keep_position; break;
    case 2: inventory_behavior = InventoryBehavior::hide; break;
    default: inventory_behavior = InventoryBehavior::move_left; break;
    }

    if (menu_preview && view && parent == screen && refresh_union_hud_presentation() &&
            screen && zrenderer && union_hud_surface_ready() && !renderer_surface_lost(*zrenderer) &&
            (hud_dimensions() != attached_dimensions || tiles_changed) && terrain_time_ms() >= next_upload) {
        refresh_hud_textures(0, true);
    }
    switch (compass_index) {
    case 1: compass_labels = CompassLabels::all; break;
    case 2: compass_labels = CompassLabels::none; break;
    default: compass_labels = CompassLabels::north_only; break;
    }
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
    if (debug_shortcut_held) {
        if (zoom_out_key == KEY_F7) zoom_out_blocked = true;
        if (zoom_in_key == KEY_F7) zoom_in_blocked = true;
    }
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

static void redraw_terrain(minimap::Vec3 position, double capture_ms, bool menu_preview) noexcept {
    if ((interior_tiles.empty() && tiles.empty()) || !screen || !zrenderer) return;
    if (view && parent != screen) release_panel();
    const auto dimensions = hud_dimensions();
    if (dimensions.width <= 0) return;
    const bool rebuild = !view || dimensions != attached_dimensions || texture_renderer != zrenderer;
    const auto now = terrain_time_ms();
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
            const double radius = (std::min)(ready_reach - minimap::tile_texel_world,
                ready_reach / (1 + 2 * minimap::hud_filter_scale / size));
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
    const bool fading = now < fade_until || !exploration_fades().empty();
    const auto fog_revision = exploration_enabled() ? exploration_revision() : 0;
    const bool retry_dimming = dimming_retry && now >= dimming_retry && surface_dimming.at(now);
    const bool changed = tiles_changed || fog_revision != last_upload_exploration ||
        fading || last_upload_fading || retry_dimming || std::abs(position.x - last_position.x) >= 8 ||
        std::abs(position.z - last_position.z) >= 8;

    const auto schedule_next = [&] {
        next_upload = now + (fading ? 17 : 34);
        last_upload_fading = fading;
        last_upload_exploration = fog_revision;
        last_position = position;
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
        if (rebuild_panel(dimensions, position)) {
            front_projection = {position, hud_terrain_radius(format, dimensions.dial())};
            upload_failed = false;
            schedule_next();
            tiles_changed = surface_dimming.target != 0 || surface_dimming.at(now) != 0;
        } else retry_later();
        return;
    }
    if (!menu_preview && !terrain_worker && !worker_start_failed && changed && now >= next_upload) {
        try {
            terrain_worker = new TerrainWorker;
        } catch (...) {
            worker_start_failed = true;
            log_line("union-hud: terrain worker unavailable; using synchronous updates");
        }
    }

    const TerrainFrame* frame = nullptr;
    // The paused game loop cannot collect a worker frame for a menu preview.
    if (terrain_worker && !menu_preview) {
        if (terrain_worker->take(terrain_frame)) {
            if (!terrain_frame.composed) {
                retry_later();
                return;
            }
            frame = &terrain_frame;
        }
        if (changed && now >= next_upload) {
            terrain_worker->submit(terrain_request(position, format, dimensions.dial(), terrain_size));
            schedule_next();
        }
        if (!frame) return;
    } else {
        if (!changed || now < next_upload) return;
        schedule_next();
        const auto start = Clock::now();
        try {
            compose_terrain_frame(terrain_frame, terrain_request(position, format, dimensions.dial(), terrain_size));
        } catch (...) {
            retry_later();
            return;
        }
        terrain_frame.compose_ms = elapsed_ms(start, Clock::now());
        frame = &terrain_frame;
    }

    const auto start = Clock::now();
    auto* reusable = std::exchange(spare_texture, nullptr);
    auto* texture = upload_preview(position, format, terrain_size, dimensions.dial(), reusable, frame);
    if (!texture && reusable) {
        reuse_texture = false;
        log_line("union-hud: reusable surface rejected; switching to new textures");
        texture = upload_preview(position, format, terrain_size, dimensions.dial(), nullptr, frame);
    }
    if (!texture) {
        retry_later();
        return;
    }
    zCTexture* dimming{};
    if (!frame->dimming.empty()) {
        if (now >= dimming_retry) {
            auto* spare = std::exchange(spare_dimming_texture, nullptr);
            dimming = upload_dimming(*frame, terrain_size, spare);
            if (!dimming && spare) dimming = upload_dimming(*frame, terrain_size, nullptr);
            dimming_retry = dimming ? 0 : now + 1000;
        }
    } else {
        if (auto* spare = std::exchange(spare_dimming_texture, nullptr)) spare->Release();
        dimming_retry = 0;
    }

    // Both textures describe the same worker frame and must move together.
    if (auto* previous_dimming = std::exchange(dimming_texture, dimming)) {
        if (dimming) spare_dimming_texture = previous_dimming;
        else previous_dimming->Release();
    }
    auto* previous = std::exchange(front_texture, texture);
    front_projection = frame->projection;
    if (reuse_texture) spare_texture = previous;
    else previous->Release();
    upload_failed = false;

    const auto finish = Clock::now();
    timing.compose.add(frame->compose_ms);
    timing.texture.add(elapsed_ms(start, finish));
    if (terrain_worker) timing.latency.add(elapsed_ms(frame->submitted, finish));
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

void redraw_union_hud(minimap::Vec3 position, minimap::Vec3 direction, double capture_ms,
        bool enclosed_world, std::uint64_t world_identity) noexcept {
    pins_world = world_identity;
    const auto now = terrain_time_ms();
    const auto dimming = floor_available && !enclosed_world ? minimap_dimming : 0u;
    if (surface_dimming.target != dimming || (enclosed_world && surface_dimming.at(now))) {
        const auto current = surface_dimming.at(now);
        const bool animate = animations_enabled && !enclosed_world && current != dimming;
        surface_dimming = {current, dimming, animate ? now : 0};
        if (animate) fade_until = (std::max)(fade_until, now + floor_fade_ms);
        if (terrain_worker) terrain_worker->discard();
        dimming_retry = 0;
        tiles_changed = true;
        next_upload = 0;
    }
    live_position = position;
    const auto heading = minimap::heading_on_map(direction);
    if (!follow_heading || heading.x != 0 || heading.y != 0) live_heading = heading;
    refresh_hud_textures(capture_ms, false);
}

static void refresh_hud_textures(double capture_ms, bool menu_preview) noexcept {
    redraw_terrain(live_position, capture_ms, menu_preview);
    if (!hud_visible || !union_hud_surface_ready() || renderer_surface_lost(*zrenderer)) return;
    const auto now = terrain_time_ms();
    prepare_navigation_textures();
    int width{}, height{};
    view->GetPixelSize(width, height);
    try {
        prepare_navigation_route(world_map_navigation(), height, now);
    } catch (...) {
        route_layer.half = 0;
        route_layer.projection.reset();
        route_layer.retry = now + 1000;
        log_line("union-hud: could not prepare the minimap route");
    }
}

void __cdecl remove_union_hud_probe() noexcept {
    tiles.clear();
    interior_tiles.clear();
    pins_world = 0;
    floor_available = false;
    surface_dimming = {};
    live_position = {};
    live_heading = {};
    attached_dimensions = {};
    terrain_zoom = requested_zoom;
    tiles_changed = false;
    next_upload = 0;
    fade_until = 0;
    last_upload_fading = false;
    upload_failed = false;
    release_panel();
}

void __cdecl shutdown_union_hud() noexcept {
    save_zoom_option();
    stop_tile_disk_cache();
    delete std::exchange(terrain_worker, nullptr);
    terrain_frame = {};
    remove_union_hud_probe();
}
} // namespace BETTERMAP_ENGINE_NAMESPACE
