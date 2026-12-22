#include <Windows.h>
#include <ZenGin/zGothicAPI.h>

#include "core/log.hpp"
#include "localization/language.hpp"
#include "engine/exploration.hpp"
#include "engine/interior_map.hpp"
#include "engine/renderer_surface.hpp"
#include "engine/world_map.hpp"
#include "engine/map_material.hpp"
#include "engine/world_texture.hpp"
#include "map/atlas_schedule.hpp"
#include "engine/ram_overlay.hpp"
#include "engine/world_map_disk.hpp"
#include "engine/visited_worlds.hpp"
#include "engine/world_archive.hpp"
#include "engine/ocean_crop.hpp"
#include "engine/world_map_autorun.hpp"
#include "engine/world_map_npcs.hpp"
#include "engine/world_map_items.hpp"
#include "engine/world_map_pin_art.hpp"
#include "engine/world_map_pins.hpp"
#include "engine/world_map_portrait.hpp"
#include "engine/world_map_route.hpp"
#include "map/hud_layout.hpp"
#include "map/npc_navigation.hpp"
#include "map/route_stroke.hpp"
#include "map/world_map_interior.hpp"
#include "map/world_map_walk.hpp"

#include <array>
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <limits>
#include <locale>
#include <map>
#include <new>
#include <set>
#include <sstream>
#include <string>
#include <string_view>
#include <tuple>

namespace BETTERMAP_ENGINE_NAMESPACE {
namespace {
using minimap::MapRect;
using minimap::Point;
using minimap::Rgb;
using minimap::TileKey;
using minimap::Vec3;
using minimap::WorldMapCamera;
using minimap::map_background;
using bettermap::language::tr;

constexpr int legacy_pin_limit = 64;
constexpr int atlas_tile_pixels = minimap::Preview::detail_size;
constexpr std::size_t tile_limit = 256; // At 512px, RGB pixels plus GPU surfaces are up to 448 MiB.
constexpr std::size_t interior_tile_limit = 128;
constexpr double wheel_zoom = 1.25;
constexpr ULONGLONG detail_fade_ms = 300;
constexpr double marker_size = 27.0;
constexpr float npc_marker_radius = 10;
constexpr ULONGLONG npc_hover_delay_ms = 180;
constexpr int tooltip_horizontal_padding = 16, tooltip_vertical_padding = 8, tooltip_portrait_gap = 8;
constexpr Rgb ink{22, 24, 21}, shadow{40, 31, 23}, brass{168, 130, 77},
    gold{249, 203, 112}, ivory{255, 236, 194}, untinted{255, 255, 255};
constexpr Rgb search_highlight{79, 58, 34};
constexpr Rgb search_icon_color{232, 198, 139}; // Match the visible ink of the font atlas.
constexpr char search_label[] = "Find a character";
constexpr int search_icon_size = 16, search_icon_gap = 7, search_button_padding = 11;
constexpr std::array npc_filter_labels{"Non-enemies", "Enemies"};
constexpr int filter_padding = 8, filter_text_offset = filter_padding + 12 + 6;

struct AtlasTile {
    HudTilePixels pixels;
    zCTexture* texture{};
    std::uint64_t last_seen;
    ULONGLONG retry_upload{};
    ULONGLONG fade_start{};
};

using AtlasKey = minimap::WorldMapTileId;

class AtlasView;
AtlasView* view{};
bool native_map_text{};
zCView* parent{};
oCGame* paused_game{};
#ifdef __G1
float previous_time_step{};
#endif
int previous_status_visibility{};
zCRenderer* texture_renderer{};
zCTexture* white{};
zCTexture* background_texture{};
zCTexture* hero_arrow{};
zCTexture* mouse_arrow{};
zCTexture* destination_pin{};
zCTexture* custom_pin_art{};
zCTexture* npc_marker{};
zCTexture* search_icon{};
zCTexture* item_icons{};
constexpr int route_tile_side = 128;
std::map<TileKey, zCTexture*> route_textures;
std::optional<std::array<double, 7>> route_projection;
ULONGLONG route_retry_upload{};
struct FogTexture {
    minimap::ExplorationFogTile fog;
    zCTexture* texture{};
    bool ready{};
};
struct FogView {
    TileKey first, last;
    std::uint64_t revision, fade_time;
    bool operator==(const FogView&) const = default;
};
std::map<TileKey, FogTexture> fog_textures;
std::optional<FogView> prepared_fog;
std::map<AtlasKey, AtlasTile> tiles;
struct InteriorTile {
    std::vector<std::uint32_t> pixels;
    zCTexture* texture{};
    std::uint64_t last_seen{};
    std::size_t revision;
    ULONGLONG retry_upload{};
};
std::map<AtlasKey, InteriorTile> interior_tiles;
struct InteriorOverviewPage {
    std::vector<std::uint32_t> pixels;
    zCTexture* texture{};
    ULONGLONG next_upload{};
    bool dirty = true;
    bool has_floor{};
};
struct InteriorOverview {
    int level{};
    std::map<TileKey, InteriorOverviewPage> pages;
    std::map<TileKey, std::size_t> revisions;
};
InteriorOverview interior_overview;
std::optional<InteriorOverview> previous_interior_overview;
std::set<AtlasKey> unavailable_detail;
std::uint64_t frame{};
std::uint64_t world_identity{};
bool world_ready{}, camera_started{}, destination_loaded{}, close_requested{}, pin_save_failed{};
bool animations_enabled = true;
unsigned surface_dimming = 191; // 75% of 255
bool show_npc_markers{};
int toggle_key = KEY_F7;
bool toggle_held = true;
int wheel_steps{};
std::optional<minimap::WorldMapPyramid> pyramid;
int overview_level{}, bake_percent{-1};
std::string world_map_suffix;

std::string world_map_title() {
    return tr("World Map") + world_map_suffix;
}
WorldMapCamera camera;
minimap::WorldMapLod surface_lod;
std::uint64_t lod_world{};
WorldMapCamera surface_camera;
std::optional<WorldMapCamera> interior_camera;
MapRect world_bounds{};
bool enclosed_world{}, interior_view{};
std::uint64_t interior_epoch{};
std::vector<std::pair<Point, Point>> interior_route_segments;
bool interior_route_clipped{};
std::optional<std::pair<std::uint64_t, std::size_t>> interior_route_revision;
ULONGLONG interior_route_refresh{};
std::optional<Point> destination;
std::optional<float> destination_floor;
struct NpcDestination {
    MapNpcId id;
    std::optional<Vec3> routed_position;
    bool routed_approximate{};
};
std::optional<NpcDestination> npc_destination;
struct ItemTarget { std::uintptr_t token; int instance; minimap::ItemSource source; };
std::optional<ItemTarget> item_target;
ULONGLONG next_item_scan{};
struct ItemMarker { Point pixel; int index, count; };
std::vector<ItemMarker> item_markers;
bool item_confirm{};
struct NpcSearchHit {
    MapNpcId id;
    int rank;
    double meters;
};
struct NpcSearch {
    std::array<char, 65> text{};
    std::size_t length{};
    std::vector<NpcSearchHit> hits;
    int selected{}, first{}, step{};
    bool open{}, confirm{}, dirty{};
} npc_search;
struct NpcMarker {
    Point point;
    MapNpcId id;
    MapNpcAttitude attitude;
    std::vector<MapNpcId> others;
};
std::vector<NpcMarker> npc_markers;
std::optional<MapNpcId> hovered_npc;
MapRect npc_group_hover{};
int npc_group_first{};
ULONGLONG npc_hover_since{};
std::vector<MapNpcService> hovered_services;
WorldMapRoute route;
std::vector<Point> route_line;
std::vector<std::size_t> route_waypoint_samples;
std::uint64_t route_revision{};
bool route_dirty{};
minimap::WorldMapRouteProgress route_progress;
Vec3 last_route_search{};
ULONGLONG next_route_search{};
Vec3 hero_position{};
Point hero_heading{}, cursor{}, press_origin{};
bool left_down{}, right_down{}, drag_from_map{}, dragging{};
bool shift_click{}, pins_open{};
bool controls_open{};
int pins_first{};
struct PinDialog {
    map_pins::Pin draft;
    std::optional<std::size_t> index;
    bool deleting{}, description{};
};
std::optional<PinDialog> pin_dialog;
struct DestinationClick {
    Point pixel;
    ULONGLONG tick;
    std::optional<std::size_t> pin;
};
std::optional<DestinationClick> first_click;
float world_top{}, world_bottom{};

struct LiveMap {
    std::uint64_t id;
    WorldMapCamera camera;
    minimap::WorldMapPyramid pyramid;
    bool enclosed, interior;
    std::string title;
};
std::optional<LiveMap> live;
bool worlds_open{};
int worlds_first{};
std::vector<std::uint64_t> world_list;
std::set<std::uint64_t> unavailable_worlds;
std::vector<AtlasKey> visit_order;
std::map<AtlasKey, std::size_t> visit_slots;
bool visit_busy{};
bool visit_preview_only{};
zCTexture* visit_texture{};

std::span<const MapNpc> displayed_npcs() {
    if (live) return visits::current.at(world_identity).npcs;
    return map_npcs();
}

const MapNpc* displayed_npc(MapNpcId id) {
    if (!live) return find_map_npc(id);
    const auto list = displayed_npcs();
    return id.token && id.token <= list.size() ? &list[id.token - 1] : nullptr;
}

void select_world(std::uint64_t id);

const minimap::WorldMapInterior* shown_interior() {
    return interior_view ? world_map_interior_plan() : nullptr;
}

void update_interior_bounds(bool reset) {
    const auto* plan = shown_interior();
    const auto origin = world_map_interior_feet().value_or(hero_position);
    const bool mapped = plan && plan->sample_count();
    const auto lo = mapped ? plan->mins() : origin, hi = mapped ? plan->maxs() : origin;
    constexpr double padding = 250, minimum_half_span = 1600;
    const double x = (lo.x + hi.x) * 0.5, z = (lo.z + hi.z) * 0.5;
    const double half_width = (std::max)(minimum_half_span, (hi.x - lo.x) * 0.5 + padding);
    const double half_height = (std::max)(minimum_half_span, (hi.z - lo.z) * 0.5 + padding);
    const MapRect bounds{x - half_width, -z - half_height, x + half_width, -z + half_height};
    if (!reset && bounds.left == camera.bounds.left && bounds.right == camera.bounds.right &&
            bounds.top == camera.bounds.top && bounds.bottom == camera.bounds.bottom) return;
    const double old_scale = camera.scale();
    camera.bounds = bounds;
    if (reset) {
        camera.start_at({hero_position.x, -hero_position.z}, overview_level);
        return;
    }
    camera.zoom = 1;
    if (old_scale > 0 && camera.scale() > 0)
        camera.zoom = std::clamp(old_scale / camera.scale(), 1.0, camera.maximum_zoom(overview_level));
    camera.constrain();
}

void show_interior(bool enabled) {
    if (enclosed_world && enabled && !interior_view) {
        surface_camera = camera;
        if (interior_camera) {
            camera = *interior_camera;
            camera.viewport = surface_camera.viewport;
            camera.constrain();
        }
    }
    if (enclosed_world && !enabled && interior_view) {
        if (world_map_interior_plan()) interior_camera = camera;
        camera = surface_camera;
    }
    interior_view = enabled;
    if (enabled && enclosed_world) update_interior_bounds(!interior_camera);
    first_click.reset();
    hovered_npc.reset();
    route_projection.reset();
    interior_route_revision.reset();
    interior_route_segments.clear();
    interior_route_clipped = false;
}

double npc_distance(const MapNpc& npc) {
    if (live) return 0;
    return std::hypot(npc.position.x - hero_position.x, npc.position.z - hero_position.z) / 100;
}

bool pin_path(wchar_t* path, unsigned capacity, bool staging = false) {
    wchar_t file[96];
    swprintf_s(file, staging ? L"GothicMinimapPins-%016llX-%lu.tmp" : L"GothicMinimapPins-%016llX.dat",
        static_cast<unsigned long long>(world_identity), GetCurrentProcessId());
    return system_path(path, capacity, file);
}

void load_destination() {
    destination.reset();
    destination_floor.reset();
    wchar_t path[32768];
    if (!pin_path(path, ARRAYSIZE(path))) return;
    std::ifstream input{std::filesystem::path(path)};
    input.imbue(std::locale::classic());
    int version{}, selection{}, count{};
    if (!(input >> version >> selection >> count) || (version != 1 && version != 2) ||
            count < 0 || count > legacy_pin_limit || (version == 2 && count != 1)) return;
    std::optional<Point> selected;
    for (int i = 0; i < count; ++i) {
        Point pin{};
        if (!(input >> pin.x >> pin.y) || !std::isfinite(pin.x) || !std::isfinite(pin.y) ||
            std::abs(pin.x) > 1e8 || std::abs(pin.y) > 1e8) return;
        // Old saves can contain incidental markers left by previous routes.
        if (i == selection && world_bounds.contains(pin)) selected = pin;
    }
    if (version == 2) {
        float height{};
        if (!(input >> height) || !std::isfinite(height) || std::abs(height) >= 1e8) return;
        if (selected) destination_floor = height;
    }
    destination = selected;
}

bool write_destination() {
    wchar_t path[32768], temporary[32768];
    if (!pin_path(path, ARRAYSIZE(path)) || !pin_path(temporary, ARRAYSIZE(temporary), true)) return false;
    std::ostringstream data;
    data.imbue(std::locale::classic());
    data.precision(std::numeric_limits<double>::max_digits10);
    if (item_target) data << "1 -1 0\n"; // Session-only: never restore a collected item's coordinates.
    else if (destination_floor && destination)
        data << "2 0 1\n" << destination->x << ' ' << destination->y << '\n' << *destination_floor << '\n';
    else if (destination) data << "1 0 1\n" << destination->x << ' ' << destination->y << '\n';
    else data << "1 -1 0\n";
    const auto bytes = data.str();
    const auto output = CreateFileW(temporary, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
        FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
    if (output == INVALID_HANDLE_VALUE) return false;
    DWORD written{};
    const bool ready = WriteFile(output, bytes.data(), DWORD(bytes.size()), &written, nullptr) &&
        written == bytes.size() && FlushFileBuffers(output);
    CloseHandle(output);
    if (ready && MoveFileExW(temporary, path, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) return true;
    DeleteFileW(temporary);
    return false;
}

bool focused() { return hWndApp && GetForegroundWindow() == hWndApp; }

bool can_open_map() {
    return ogame && player && screen && zinput && zrenderer && focused() && !zCMenu::GetActive() &&
        !player->inventory2.IsOpen() && oCInformationManager::GetInformationManager().HasFinished();
}

Point cursor_position(int width, int height) {
    RECT client{};
    POINT point{};
    if (!GetClientRect(hWndApp, &client) || client.right <= 0 || client.bottom <= 0 ||
            !GetCursorPos(&point) || !ScreenToClient(hWndApp, &point)) return {-1, -1};
    return {double(point.x) * width / client.right, double(point.y) * height / client.bottom};
}

void save_destination() {
    pin_save_failed = !write_destination();
    if (pin_save_failed) log_line("world-map: could not save destination");
}

void set_destination(std::optional<Point> point, std::optional<float> floor = {}, std::optional<ItemTarget> item = {}) {
    const bool save = !npc_destination || point.has_value() || pin_save_failed;
    reset_world_map_autorun();
    npc_destination.reset();
    item_target = item;
    destination = point;
    destination_floor = floor;
    set_world_map_autorun_input_enabled(destination.has_value());
    route_dirty = true;
    if (save) save_destination();
}

void select_item(int index) {
    const auto& item = item_search.items[index];
    camera.zoom = (std::max)(camera.zoom, std::sqrt(camera.maximum_zoom(overview_level)));
    camera.center = item.point();
    camera.constrain();
    item_search.open = false;
    const bool whole_chest = item.source == minimap::ItemSource::chest && item_search.text.empty() &&
        item_search.categories[std::size_t(minimap::ItemKind::chest)];
    set_destination(item.point(), item.position.y, ItemTarget{item.token, whole_chest ? -1 : item.instance, item.source});
}

void select_npc(const MapNpc& npc, bool center_camera = true) {
    const auto point = npc.on_map();
    if (center_camera) {
        camera.zoom = (std::max)(camera.zoom, std::sqrt(camera.maximum_zoom(overview_level)));
        camera.center = point;
        camera.constrain();
    }
    npc_search.open = false;
    if (live) return;
    if (npc_destination && npc_destination->id == npc.id) return;

    reset_world_map_autorun();
    if (!npc_destination && (destination || pin_save_failed)) {
        destination.reset();
        destination_floor.reset();
        save_destination();
    }
    npc_destination = NpcDestination{npc.id};
    item_target.reset();
    destination = point;
    set_world_map_autorun_input_enabled(true);
    route_dirty = true;
}

const MapNpc* selected_npc() {
    return npc_destination ? find_map_npc(npc_destination->id) : nullptr;
}

void update_npc_destination() {
    map_pins::refresh_links(world_identity, map_npcs());
    if (!npc_destination) return;
    const auto* npc = selected_npc();
    const bool available = npc && world_bounds.contains(npc->on_map()) &&
        exploration_visible(npc->position.x, npc->position.z);
    if (available != destination.has_value()) {
        route_dirty = true;
        if (!available) pause_world_map_autorun();
        set_world_map_autorun_input_enabled(available);
    }
    destination = available ? std::optional<Point>{npc->on_map()} : std::nullopt;
}

WorldMapRoute route_to_destination(oCWorld& world, oCNpc& hero, Vec3 position, bool resume_walking = false) {
    if (!destination) return {};
    if (npc_destination) {
        const auto* npc = selected_npc();
        return npc ? find_world_map_npc_route(world, hero, position, npc->position, resume_walking) : WorldMapRoute{};
    }
    if (item_target && destination_floor)
        return find_world_map_item_route(world, hero, position,
            {float(destination->x), *destination_floor, float(-destination->y)}, resume_walking);
    if (destination_floor)
        return find_world_map_floor_route(world, hero, position,
            {float(destination->x), *destination_floor, float(-destination->y)}, resume_walking);
    if (enclosed_world) {
        const auto* plan = world_map_interior_plan();
        if (!plan) return {};
        const auto x = float(destination->x), z = float(-destination->y);
        const auto floor = plan->floor_at(x, z);
        return floor ? find_world_map_floor_route(world, hero, position, {x, *floor, z}, resume_walking) : WorldMapRoute{};
    }
    return find_world_map_route(world, hero, position, *destination, world_top, world_bottom, resume_walking);
}

void set_route(WorldMapRoute next, Vec3 position) {
    std::vector<Point> points;
    points.reserve(next.points.size());
    for (const auto& point : next.points) points.push_back({point.x, -point.z});
    std::vector<std::size_t> samples;
    route_line = minimap::round_route(std::move(points), &samples);
    route_waypoint_samples = std::move(samples);
    ++route_revision;
    route = std::move(next);
    route_progress = {};
    last_route_search = position;
    next_route_search = GetTickCount64() + (npc_destination ? 850 : 1200);
    route_dirty = false;
    if (npc_destination) {
        const auto* npc = selected_npc();
        npc_destination->routed_position = npc && destination ? std::optional<Vec3>{npc->position} : std::nullopt;
        npc_destination->routed_approximate = npc && npc->approximate;
    }
}

void update_navigation(oCWorld& world, oCNpc& hero, Vec3 position) {
    const auto refresh_route = [&] {
        set_route(route_to_destination(world, hero, position, true), position);
        if (npc_destination) retarget_world_map_autorun(route, hero);
    };
    if (route_dirty) {
        refresh_route();
        return;
    }
    if (!destination) return;
    auto feet = position;
    if (auto* controller = hero.GetAnictrl(); controller && controller->model && controller->vob == &hero) {
        const auto floor = controller->GetModelFloorWorld();
        if (std::isfinite(floor) && std::abs(floor - position.y) <= 150) feet.y = floor;
    }
    route_progress = minimap::advance_world_map_route(route.points, route_progress, feet, route.arrival_radius());
    if (GetTickCount64() < next_route_search) return;

    if (const auto* npc = selected_npc()) {
        const auto& prior = npc_destination->routed_position;
        const bool near_npc = minimap::world_map_route_distance(position, npc->position) <= 350;
        if (!prior || npc->approximate != npc_destination->routed_approximate ||
                minimap::npc_route_target_moved(*prior, npc->position) ||
                (near_npc && minimap::world_map_route_distance(*prior, npc->position) >= 60)) {
            refresh_route();
            return;
        }
    }

    constexpr float reroute_distance = 250;
    if (minimap::world_map_route_distance(last_route_search, position) < reroute_distance) return;
    if (!route.points.empty() &&
            minimap::world_map_route_distance(feet, minimap::world_map_route_head(route.points, route_progress)) <
                reroute_distance) return;
    refresh_route();
}

bool item_result_has_subtitle(const minimap::GroundItem& item) {
    return item.source != minimap::ItemSource::ground && item.instance >= 0;
}

struct SearchLayout {
    static constexpr int max_item_results = 7;
    MapRect button, items, panel, field;
    std::array<MapRect, npc_filter_labels.size()> filters;
    double title_right;
    int rows, row_height, title_y, footer_y, results_gap;
    int item_first{};
    std::optional<std::array<int, max_item_results + 1>> item_offsets;

    MapRect row(int index) const {
        const auto start = field.bottom + results_gap;
        const auto top = item_offsets ? (*item_offsets)[index] : index * row_height;
        const auto bottom = item_offsets ? (*item_offsets)[index + 1] : top + row_height;
        return {panel.left + 8, start + top, panel.right - 8, start + bottom};
    }
    MapRect action(int index) const {
        const double width = (panel.width() - 16) / 3;
        const double left = panel.left + 8 + width * index;
        return {left, double(footer_y - 3), left + width - 2, panel.bottom - 3};
    }
    MapRect clear_text() const { return {field.right - 28, field.top, field.right, field.bottom}; }
};

int native_text_width(zCFont& font, std::string_view text);

int glyph_width(zCFont& font, unsigned char glyph) {
    if (native_map_text) {
        const char ch = static_cast<char>(glyph);
        return native_text_width(font, {&ch, 1});
    }
    int width{};
    zVEC2 uv1, uv2;
    return font.GetFontData(glyph, width, uv1, uv2) ? width : 0;
}

int text_width(zCFont* font, std::string_view text) {
    int total{};
    if (!font || text.empty()) return total;
    if (native_map_text) return native_text_width(*font, text);
    for (unsigned char glyph : text) total += glyph_width(*font, glyph);
    return total;
}

constexpr char controls_label[] = "Controls";

struct ControlHelpLine {
    const char* input;
    const char* action{};
};

constexpr ControlHelpLine control_help[]{
    {"Map"},
    {"LMB drag", "Pan the map"},
    {"Mouse wheel", "Zoom"},
    {"Esc", "Close panel or map"},
    {"Routes"},
    {"Double-click LMB", "Set a destination"},
    {"RMB", "Clear the route"},
    {"Enter", "Autorun (when available)"},
    {"Pins & characters"},
    {"Shift + LMB", "Add or edit a pin"},
    {"Shift + RMB", "Delete a pin"},
    {"Hover", "Show pin or character details"},
    {"Ctrl + F", "Find a character"},
};

struct ControlsLayout {
    static constexpr int padding = 12, column_gap = 16, section_gap = 6;
    MapRect button, panel;
    int input_width{}, line_height{};

    bool covers(Point point) const {
        return button.contains(point) || (controls_open && panel.contains(point));
    }
};

MapRect bottom_map_button_row(zCFont* font) {
    const auto& port = camera.viewport;
    const int font_height = font ? font->GetFontY() : 16;
    const double bottom = port.bottom - 6;
    const double height = (std::max)(30, font_height + 10);
    return {port.left + 6, bottom - height, port.right - 6, bottom};
}

ControlsLayout controls_layout(zCFont* font) {
    const auto& port = camera.viewport;
    const auto row = bottom_map_button_row(font);
    const int font_height = font ? font->GetFontY() : 16;
    const double width = text_width(font, tr(controls_label)) + 32;
    ControlsLayout layout{};
    layout.button = {row.left, row.top, (std::min)(row.left + width, row.right), row.bottom};
    if (!controls_open) return layout;

    layout.line_height = font_height + 3;
    int action_width{}, panel_height = 2 * layout.padding;
    for (const auto& line : control_help) {
        if (!line.action) {
            if (&line != control_help) panel_height += layout.section_gap;
        } else {
            layout.input_width = (std::max)(layout.input_width, text_width(font, tr(line.input)));
            action_width = (std::max)(action_width, text_width(font, tr(line.action)));
        }
        panel_height += layout.line_height;
    }
    const double panel_width = 2 * layout.padding + layout.input_width + layout.column_gap + action_width;
    const double panel_bottom = row.top - 8;
    layout.panel = {row.left, (std::max)(port.top, panel_bottom - panel_height),
        (std::min)(row.left + panel_width, row.right), panel_bottom};
    return layout;
}

SearchLayout search_layout(zCFont* font) {
    const auto& port = camera.viewport;
    const auto width = (std::min)(item_search.open ? 380.0 : 336.0, port.width() - 12);
    const auto font_height = font ? font->GetFontY() : 16;
    const bool item_results = item_search.open && !item_search.text.empty();
    const auto row_height = (std::max)(24, font_height + 2);
    const int subtitle_height = font_height + 1;
    // Keep a stable page size when scrolling between single- and double-line results.
    const int max_row_height = item_results ? row_height + subtitle_height : row_height;
    const auto field_height = (std::max)(24, font_height + 4);
    const int preferred_button_width = 2 * search_button_padding + search_icon_size + search_icon_gap +
        text_width(font, tr(search_label));
    const auto item_width = live ? 0.0 : (std::min)(port.width() * .36, double(text_width(font, tr("Find items")) + 42));
    const auto button_width = (std::min)(port.width() - 18 - item_width, double(preferred_button_width));
    const MapRect button{port.right - button_width - 6, 6, port.right - 6, double(6 + field_height)};
    const MapRect items{button.left - 5 - item_width, button.top, button.left - 5, button.bottom};
    constexpr double filter_gap = 4;
    const auto filter_width = [&](int index) {
        return double(filter_text_offset + text_width(font, tr(npc_filter_labels[index])) + filter_padding);
    };
    const double non_hostile_width = filter_width(0);
    const double hostile_width = filter_width(1);
    const auto filters_width = non_hostile_width + filter_gap + hostile_width;
    const bool filters_in_header = items.left - port.left >= filters_width + 300;
    const double filter_right = filters_in_header ? items.left - 10 : port.right - 6;
    const double filter_top = filters_in_header ? button.top : button.bottom + 5;
    const bool stacked = filters_width > port.width() - 12;
    const double first_right = stacked ? filter_right : filter_right - hostile_width - filter_gap;
    const double filter_left = first_right - non_hostile_width;
    const double second_top = stacked ? filter_top + field_height + filter_gap : filter_top;
    const std::array filters{
        MapRect{filter_left, filter_top, first_right, filter_top + field_height},
        MapRect{filter_right - hostile_width, second_top, filter_right, second_top + field_height},
    };
    const double title_right = (filters_in_header ? filter_left : items.left) - 8;
    const auto panel_top = filters.back().bottom + 6;
    const bool compact = port.bottom - panel_top < 60 + 2 * font_height + field_height + max_row_height;
    const auto top = compact && filters_in_header ? button.bottom + 2 : panel_top;
    const int title_y = int(top) + (compact ? 3 : 8);
    const int field_y = title_y + font_height + (compact ? 3 : 8);
    const double right = port.right - 6, left = right - width;
    const MapRect field{left + 8, double(field_y), right - 8, double(field_y + field_height)};
    const int results_gap = compact ? 3 : 10, footer_gap = compact ? 3 : 6, bottom_gap = compact ? 3 : 10;
    const int fixed_bottom = int(field.bottom) + results_gap + footer_gap + font_height + bottom_gap;
    const int rows = std::clamp(int((bottom_map_button_row(font).top - 6 - fixed_bottom) / max_row_height),
        1, item_search.open ? (item_results ? SearchLayout::max_item_results : int(minimap::item_labels.size()) + 1) : 8);
    SearchLayout layout{button, items, {left, top, right, 0}, field, filters, title_right,
        rows, row_height, title_y, 0, results_gap};
    int result_height = rows * row_height;
    if (item_search.open) {
        const int count = item_results ? int(item_search.hits.size()) : int(item_search.counts.size()) + 1;
        layout.item_first = std::clamp(item_search.first, 0, (std::max)(0, count - rows));
        if (item_results) {
            auto& offsets = layout.item_offsets.emplace();
            const int shown = (std::min)(rows, count - layout.item_first);
            for (int i = 0; i < shown; ++i) {
                const auto& item = item_search.items[item_search.hits[layout.item_first + i]];
                offsets[i + 1] = offsets[i] + row_height;
                if (item_result_has_subtitle(item)) offsets[i + 1] += subtitle_height;
            }
            if (!shown) offsets[1] = row_height; // Empty-results message.
            result_height = offsets[(std::max)(1, shown)];
        }
    }
    layout.footer_y = int(field.bottom) + results_gap + result_height + footer_gap;
    layout.panel.bottom = fixed_bottom + result_height;
    return layout;
}

struct WorldMenu {
    MapRect button, panel;
    int rows;
    MapRect row(int i) const {
        const auto top = panel.top + i * button.height();
        return {panel.left, top, panel.right, top + button.height()};
    }
    bool covers(Point point) const { return button.contains(point) || (worlds_open && panel.contains(point)); }
};

WorldMenu world_menu(zCFont* font, const SearchLayout& search) {
    const auto height = bottom_map_button_row(font).height();
    const double right = (std::min)(search.title_right, double(text_width(font, world_map_title()) + 40));
    const MapRect button{6, 6, (std::max)(40., right), 6 + height};
    const int rows = (std::min)(int(world_list.size()), std::clamp(int((camera.viewport.bottom - 60) / height), 1, 10));
    return {button, {6, button.bottom + 3, (std::min)(camera.viewport.right - 6, (std::max)(button.right, 300.)),
        button.bottom + 3 + rows * height}, rows};
}

MapRect interior_button(zCFont* font, const SearchLayout& search) {
    if (live || worlds_open || enclosed_world || !world_map_interior_plan()) return {};
    const auto& port = camera.viewport;
    const double x = port.left + 6;
    const double height = bottom_map_button_row(font).height();
    double y = port.top + 11 + height;
    const double width = (std::max)(text_width(font, tr("Surface")), text_width(font, tr("Interior"))) + 22;
    for (const auto& filter : search.filters)
        if (filter.bottom > y && x + width > filter.left - 4) y = filter.bottom + 4;
    return {x, y, (std::min)(x + width, port.right - 6), y + height};
}

void toggle_npc_search() {
    item_search.open = false;
    npc_search.open = !npc_search.open;
    npc_search.dirty = true;
    npc_search.confirm = false;
    npc_search.step = 0;
    first_click.reset();
}

void move_item_selection(int step, int rows) {
    auto& s = item_search;
    const int count = s.text.empty() ? int(s.counts.size()) + 1 : int(s.hits.size());
    s.selected = std::clamp(s.selected + step, 0, (std::max)(0, count - 1));
    s.first = std::clamp(s.first, 0, (std::max)(0, count - rows));
    s.first = std::clamp(s.first, s.selected - rows + 1, s.selected);
}

void click_items(const SearchLayout& layout) {
    auto& s = item_search;
    const auto clicked = [](MapRect rect) { return rect.contains(cursor) && rect.contains(press_origin); };
    if (clicked(layout.clear_text())) {
        s.text.clear();
        s.dirty = true;
    } else if (clicked(layout.action(0))) {
        if (s.active()) {
            s.text.clear();
            s.categories.reset();
        } else s.categories.set();
        s.dirty = true;
    } else if (clicked(layout.action(1))) {
        if (!s.hits.empty()) select_item(s.hits.front());
    } else if (clicked(layout.action(2))) {
        s.open = false;
    } else for (int i = 0, count = s.text.empty() ? int(s.counts.size()) + 1 : int(s.hits.size());
            i < layout.rows && layout.item_first + i < count; ++i) {
        if (!clicked(layout.row(i))) continue;
        const int index = layout.item_first + i;
        if (!s.text.empty()) {
            if (index < int(s.hits.size())) select_item(s.hits[index]);
        } else if (index == int(s.counts.size())) s.minimap = !s.minimap;
        else if (index < int(s.counts.size())) {
            s.categories.flip(index);
            s.filter();
            s.first = layout.item_first;
            s.selected = index;
        }
        break;
    }
}

void move_search_selection(int step, int rows) {
    const int count = int(npc_search.hits.size());
    npc_search.selected = std::clamp(npc_search.selected + step, 0, (std::max)(0, count - 1));
    npc_search.first = std::clamp(npc_search.first, 0, (std::max)(0, count - rows));
    if (npc_search.selected < npc_search.first) npc_search.first = npc_search.selected;
    if (npc_search.selected >= npc_search.first + rows) npc_search.first = npc_search.selected - rows + 1;
}

void choose_search_result(int index) {
    if (index >= 0 && index < int(npc_search.hits.size()))
        if (const auto* npc = displayed_npc(npc_search.hits[index].id)) select_npc(*npc);
}

void update_npc_search(bool roster_changed, int rows) {
    if (!npc_search.open) return;
    if (roster_changed || npc_search.dirty) {
        std::optional<MapNpcId> previous;
        if (!npc_search.dirty && npc_search.selected < int(npc_search.hits.size()))
            previous = npc_search.hits[npc_search.selected].id;
        npc_search.hits.clear();
        const auto query = minimap::npc_search_key({npc_search.text.data(), npc_search.length});
        if (!query.empty()) {
            for (const auto& npc : displayed_npcs()) {
                if (!map_npc_category_visible(npc.hostile()) ||
                        !exploration_visible(npc.position.x, npc.position.z)) continue;
                const auto match = npc.search_key.find(query);
                if (match == std::string::npos || !camera.bounds.contains(npc.on_map())) continue;
                const auto meters = npc_distance(npc);
                const int rank = npc.search_key == query ? 0 : match == 0 ? 1 : 2;
                npc_search.hits.push_back({npc.id, rank, meters});
            }
            std::ranges::sort(npc_search.hits, [](const auto& a, const auto& b) {
                return std::tie(a.rank, a.meters, a.id) < std::tie(b.rank, b.meters, b.id);
            });
        }
        const auto it = previous ? std::ranges::find(npc_search.hits, *previous, &NpcSearchHit::id) : npc_search.hits.end();
        npc_search.selected = it == npc_search.hits.end() ? 0 : int(it - npc_search.hits.begin());
        npc_search.dirty = false;
    }
    move_search_selection(std::exchange(npc_search.step, 0), rows);
    if (std::exchange(npc_search.confirm, false)) choose_search_result(npc_search.selected);
}

template<class Append>
void type_map_key(int key, Append append, unsigned page = 1250) {
    // HandleEvent receives a DirectInput scan code. Translate it without draining the game's key queue.
    if (key <= 0 || key >= 256) return;
    BYTE state[256];
    if (!GetKeyboardState(state)) return;
    if ((state[VK_CONTROL] & 0x80) && !(state[VK_RMENU] & 0x80)) return;
    const auto keyboard = GetKeyboardLayout(0);
    const auto scan = UINT(key & 0x7f) | (key & 0x80 ? 0xe000u : 0u);
    const auto virtual_key = MapVirtualKeyExW(scan, MAPVK_VSC_TO_VK_EX, keyboard);
    wchar_t characters[4]{};
    const int count = ToUnicodeEx(virtual_key, scan & 0xff, state, characters, int(std::size(characters)), 0, keyboard);
    for (int i = 0; i < count; ++i) {
        if (characters[i] < L' ' || characters[i] == 127) continue;
        char encoded{};
        BOOL replaced{};
        if (WideCharToMultiByte(page, WC_NO_BEST_FIT_CHARS, characters + i, 1, &encoded, 1, nullptr, &replaced) && !replaced)
            append(encoded);
    }
}

void type_npc_search_key(int key) {
    type_map_key(key, [](char encoded) {
        if (npc_search.length == npc_search.text.size() - 1) return;
        npc_search.text[npc_search.length++] = encoded;
        npc_search.dirty = true;
    });
}

constexpr std::array<const char*, map_pins::icon_count> pin_names{
    "Pin", "Chest", "Key", "Cave", "Pickaxe", "Herb", "Character", "Scroll", "Danger",
    "Teacher", "Melee", "Ranged", "Magic", "Alchemy", "Smithing", "Thieving", "Strength", "Dexterity",
    "Home", "Bed", "Campfire", "Trader", "Padlock", "Teleport", "Quest", "Important", "Question mark"
};

struct PinsLayout {
    static constexpr int list_padding = 12, row_action_width = 32;
    MapRect button, panel, dialog, heading, title_label, description_label;
    MapRect grid;
    std::array<MapRect, 2> fields;
    int rows{}, row_height{}, padding{}, gap{}, control_height{};

    MapRect row(int index) const {
        const double top = panel.top + list_padding + row_height * (index + 1);
        return {panel.left + list_padding, top, panel.right - list_padding, top + row_height};
    }

    MapRect row_action(MapRect row, int from_right) const {
        const double right = row.right - from_right * row_action_width;
        return {right - row_action_width, row.top, right, row.bottom};
    }

    bool covers(Point point) const {
        return button.contains(point) || (pins_open && panel.contains(point));
    }

    MapRect icon(int index) const {
        const double spacing = gap / 2.0;
        const double pitch = (grid.width() + spacing) / map_pins::icon_columns;
        const double x = grid.left + index % map_pins::icon_columns * pitch;
        const double y = grid.top + index / map_pins::icon_columns * (control_height + gap);
        return {x, y, x + pitch - spacing, y + control_height};
    }

    MapRect field(bool description) const { return fields[description]; }

    MapRect action(int index) const {
        const double width = (dialog.width() - 2 * padding - 4 * gap) / 3;
        const double x = dialog.left + padding + index * (width + 2 * gap);
        const double bottom = dialog.bottom - padding;
        return {x, bottom - control_height, x + width, bottom};
    }
};

PinsLayout pins_layout(zCFont* font, int count) {
    const auto& port = camera.viewport;
    const auto row = bottom_map_button_row(font);
    const int font_height = font ? font->GetFontY() : 16;
    PinsLayout layout{};
    layout.row_height = int(row.height());
    layout.rows = std::clamp(count, 1, std::clamp(int((port.height() - 40) / layout.row_height) - 2, 1, 10));
    const double panel_width = (std::min)(336.0, port.width() - 12);
    layout.button = {row.right - text_width(font, tr("Pins")) - 52, row.top, row.right, row.bottom};
    layout.panel = {row.right - panel_width, row.top - 8 - 24 - layout.row_height * (layout.rows + 1),
        row.right, row.top - 8};

    const bool compact = port.height() < 5 * font_height + 340;
    layout.padding = compact ? 12 : 20;
    layout.gap = compact ? 4 : 7;
    layout.control_height = (std::max)(compact ? 27 : 36, font_height + (compact ? 6 : 12));
    const double width = (std::min)(520.0, port.width() - 12);
    const double left = port.left + (port.width() - width) / 2;
    const double inner_left = left + layout.padding, inner_right = left + width - layout.padding;
    double y = layout.padding;
    const auto block = [&](int height, int gap) {
        const MapRect rect{inner_left, y, inner_right, y + height};
        y += height + gap;
        return rect;
    };
    layout.heading = block(font_height, 2 * layout.gap);
    if (pin_dialog && pin_dialog->deleting) {
        layout.title_label = block(font_height, 2 * layout.gap);
    } else {
        layout.grid = block(map_pins::icon_rows * (layout.control_height + layout.gap) - layout.gap,
            2 * layout.gap);
        layout.title_label = block(font_height, layout.gap);
        layout.fields[0] = block(layout.control_height, 2 * layout.gap);
        layout.description_label = block(font_height, layout.gap);
        const int room = int(port.height() - 6 - y) - 2 * layout.gap - layout.control_height - layout.padding;
        layout.fields[1] = block(std::clamp(room, font_height + 8, 3 * (font_height + 3) + 12), 2 * layout.gap);
    }
    const double height = y + layout.control_height + layout.padding;
    const double top = port.top + (port.height() - height) / 2;
    layout.dialog = {left, top, left + width, top + height};
    for (auto* rect : {&layout.heading, &layout.title_label, &layout.description_label,
            &layout.grid, &layout.fields[0], &layout.fields[1]}) {
        rect->top += top;
        rect->bottom += top;
    }
    return layout;
}

std::vector<std::size_t> pins_in_world() {
    std::vector<std::size_t> indices;
    for (std::size_t i = 0; i < map_pins::current.size(); ++i)
        if (map_pins::current[i].world == world_identity) indices.push_back(i);
    return indices;
}

bool pin_on_map(const map_pins::Pin& pin) {
    return !pin.hidden && pin.world == world_identity && exploration_visible(pin.point.x, -pin.point.y);
}

constexpr double custom_marker_size = minimap::destination_pin_canvas * minimap::destination_pin_scale;

std::optional<std::size_t> destination_custom_pin() noexcept {
    if (live || !destination) return {};
    for (std::size_t i = map_pins::current.size(); i > 0; --i) {
        const auto& pin = map_pins::current[i - 1];
        if (pin.hidden || pin.world != world_identity) continue;
        if (npc_destination) {
            if (pin.npc && pin.npc->session == npc_destination->id) return i - 1;
            continue;
        }
        if (pin.floor == destination_floor &&
                pin.point.x == destination->x && pin.point.y == destination->y)
            return i - 1;
    }
    return {};
}

bool show_destination_pin();

std::optional<std::size_t> pin_at(Point pixel) {
    if (!camera.viewport.contains(pixel)) return {};
    const auto contains = [&](Point position) {
        const auto tip = camera.project(position);
        const double x = std::abs(tip.x - pixel.x) / custom_marker_size;
        const double y = (tip.y - pixel.y) / custom_marker_size;
        return camera.viewport.contains(tip) &&
            ((y >= 0.21 && y <= 0.94 && x <= 0.33) ||
             (y >= 0 && y < 0.21 && x <= y * 0.46));
    };
    if (const auto active = destination_custom_pin(); active && show_destination_pin() && contains(*destination))
        return active;
    for (std::size_t i = map_pins::current.size(); i > 0; --i) {
        const auto& pin = map_pins::current[i - 1];
        if (pin_on_map(pin) && contains(pin.point)) return i - 1;
    }
    return {};
}

bool can_route_to_pin(const map_pins::Pin& pin) {
    return !live && pin.world == world_identity && exploration_visible(pin.point.x, -pin.point.y);
}

bool route_to_pin(const map_pins::Pin& pin) {
    if (!can_route_to_pin(pin)) return false;
    if (pin.npc && pin.npc->session) {
        if (const auto* npc = find_map_npc(*pin.npc->session); npc && npc->script_instance == pin.npc->symbol) {
            select_npc(*npc, false);
            return true;
        }
    }
    set_destination(pin.point, pin.floor);
    return true;
}

const NpcMarker* marker_at(Point pixel) {
    const NpcMarker* hit = nullptr;
    double nearest = std::numeric_limits<double>::infinity();
    for (const auto& marker : npc_markers) {
        const auto dx = pixel.x - marker.point.x, dy = pixel.y - marker.point.y;
        const auto distance = dx * dx + dy * dy;
        if (std::abs(dx) + std::abs(dy) <= npc_marker_radius + 3 && distance <= nearest) {
            nearest = distance;
            hit = &marker;
        }
    }
    return hit;
}

bool destination_pin_contains(Point tip, Point point);

void add_pin_at(Point pixel) {
    if (!live) {
        const auto* marker = marker_at(pixel);
        const auto* npc = marker && marker->others.empty() ? find_map_npc(marker->id) : nullptr;
        // A search result is drawn as a destination instead of a diamond.
        if (npc_destination && show_destination_pin() && destination_pin_contains(camera.project(*destination), pixel))
            npc = selected_npc();
        if (npc) {
            auto& pins = map_pins::current;
            for (std::size_t i = 0; i < pins.size(); ++i) {
                if (pins[i].world == world_identity && pins[i].npc && pins[i].npc->session == npc->id) {
                    pin_dialog = PinDialog{pins[i], i};
                    return;
                }
            }
            if (pins.size() >= map_pins::limit) return;
            map_pins::Pin pin{world_identity, npc->on_map(), npc->position.y};
            pin.icon = 6; // Character
            pin.title = npc->name.substr(0, map_pins::title_limit);
            pin.npc = map_pins::NpcLink{npc->script_instance,
                map_pins::unique_instance(map_npcs(), npc->script_instance) == npc, npc->id};
            pin_dialog = PinDialog{std::move(pin)};
            return;
        }
    }
    const auto point = camera.unproject(pixel);
    if (!world_bounds.contains(point) || !exploration_visible(point.x, -point.y) ||
            map_pins::current.size() == map_pins::limit) return;
    const auto* plan = shown_interior();
    const auto floor = plan ? plan->floor_at(float(point.x), float(-point.y)) : std::nullopt;
    if (plan && !floor) return;
    if (!plan && enclosed_world) return;
    pin_dialog = PinDialog{{world_identity, point, floor}};
}

void confirm_pin_dialog() {
    auto& dialog = *pin_dialog;
    auto& pins = map_pins::current;
    if (dialog.deleting) {
        pins.erase(pins.begin() + *dialog.index);
    } else {
        if (dialog.draft.title.find_first_not_of(' ') == std::string::npos) return;
        if (dialog.index) pins[*dialog.index] = std::move(dialog.draft);
        else pins.push_back(std::move(dialog.draft));
    }
    pin_dialog.reset();
}

void click_pins(const PinsLayout& layout, Point pixel, const std::vector<std::size_t>& indices) {
    if (pin_dialog) {
        if (layout.action(0).contains(pixel)) confirm_pin_dialog();
        else if (layout.action(1).contains(pixel)) pin_dialog.reset();
        else if (!pin_dialog->deleting) {
            if (layout.action(2).contains(pixel) && pin_dialog->index) {
                if (route_to_pin(map_pins::current[*pin_dialog->index]))
                    pin_dialog.reset();
            } else if (layout.field(false).contains(pixel)) pin_dialog->description = false;
            else if (layout.field(true).contains(pixel)) pin_dialog->description = true;
            else for (int i = 0; i < map_pins::icon_count; ++i)
                if (layout.icon(i).contains(pixel)) pin_dialog->draft.icon = i;
        }
        return;
    }
    if (layout.button.contains(pixel)) {
        pins_open = !pins_open;
        item_search.open = false;
        npc_search.open = false;
        return;
    }
    for (int i = 0; i < layout.rows && pins_first + i < int(indices.size()); ++i) {
        const auto row = layout.row(i);
        if (!row.contains(pixel)) continue;
        const auto index = indices[pins_first + i];
        auto& pin = map_pins::current[index];
        if (layout.row_action(row, 0).contains(pixel)) pin_dialog = PinDialog{pin, index, true};
        else if (layout.row_action(row, 1).contains(pixel)) pin.hidden = !pin.hidden;
        else if (layout.row_action(row, 2).contains(pixel)) route_to_pin(pin);
        else {
            if (pin_on_map(pin)) {
                const auto projected = camera.project(pin.point);
                camera.pan({(camera.viewport.left + camera.viewport.right) / 2 - projected.x,
                    (camera.viewport.top + camera.viewport.bottom) / 2 - projected.y});
            }
            pin_dialog = PinDialog{pin, index};
        }
        break;
    }
}

void update_item_markers() {
    item_markers.clear();
    if (live || item_search.hits.empty()) return;
    for (const auto& group : item_search.groups_at(camera.scale())) {
        const auto pixel = camera.project(group.center);
        if (camera.viewport.contains(pixel)) item_markers.push_back({pixel, group.index, group.count});
    }
}

const ItemMarker* item_at(Point pixel) {
    const ItemMarker* best{};
    double distance = 12;
    for (const auto& marker : item_markers) {
        const double d = std::hypot(marker.pixel.x - pixel.x, marker.pixel.y - pixel.y);
        if (d < distance) { best = &marker; distance = d; }
    }
    return best;
}

void click_map(Point pixel) {
    if (live) return;
    if (!camera.viewport.contains(pixel)) {
        first_click.reset();
        return;
    }
    const auto now = GetTickCount64();
    const auto pin = pin_at(pixel);
    const auto* marker = pin ? nullptr : item_at(pixel);
    if (marker && marker->count > 1 && camera.zoom < camera.maximum_zoom(overview_level)) {
        first_click.reset();
        camera.zoom_at(marker->pixel, 2, camera.maximum_zoom(overview_level));
        return;
    }
    if (first_click && first_click->pin == pin && now - first_click->tick <= GetDoubleClickTime() &&
            std::abs(pixel.x - first_click->pixel.x) <= (std::max)(5, GetSystemMetrics(SM_CXDOUBLECLK)) &&
            std::abs(pixel.y - first_click->pixel.y) <= (std::max)(5, GetSystemMetrics(SM_CYDOUBLECLK))) {
        first_click.reset();
        if (pin) {
            route_to_pin(map_pins::current[*pin]);
            return;
        }
        if (marker) {
            select_item(marker->index);
            return;
        }
        const auto point = camera.unproject(pixel);
        if (!world_bounds.contains(point) || !exploration_visible(point.x, -point.y)) return;
        const auto* plan = shown_interior();
        const auto floor = plan ? plan->floor_at(float(point.x), float(-point.y)) : std::nullopt;
        if (floor || !enclosed_world) set_destination(point, floor);
    } else {
        first_click = DestinationClick{pixel, now, pin};
    }
}

void read_pointer(int width, int height, SearchLayout search, MapRect mode_button, zCFont* font) {
    const Point previous = std::exchange(cursor, cursor_position(width, height));
    const bool left = GetAsyncKeyState(VK_LBUTTON) < 0;
    const bool right = GetAsyncKeyState(VK_RBUTTON) < 0;
    auto wheel = std::exchange(wheel_steps, 0);
#ifdef __G1
    // G1 may report the wheel only as the Z delta, without a view event.
    if (!wheel) {
        float dx{}, dy{}, dz{};
        zinput->GetMousePos(dx, dy, dz);
        if (dz != 0 && std::isfinite(dz))
            wheel = dz > 0 ? 1 : -1;
    }
#endif
    const bool shift = GetAsyncKeyState(VK_SHIFT) < 0;
    const auto menu = world_menu(font, search);
    if (!pin_dialog && (worlds_open || menu.covers(cursor) || (left_down && menu.covers(press_origin))) && !dragging) {
        first_click.reset();
        if (worlds_open)
            worlds_first = std::clamp(worlds_first - wheel, 0, int(world_list.size()) - menu.rows);
        if (left && !left_down) {
            press_origin = cursor;
            drag_from_map = false;
        }
        if (!left && left_down) {
            if (menu.button.contains(press_origin) && menu.button.contains(cursor)) {
                worlds_open = !worlds_open;
                worlds_first = 0;
                item_search.open = npc_search.open = controls_open = pins_open = false;
            } else if (worlds_open) {
                worlds_open = false;
                for (int i = 0; i < menu.rows; ++i)
                    if (menu.row(i).contains(cursor) && menu.row(i).contains(press_origin))
                        select_world(world_list[worlds_first + i]);
            }
        }
        if (right && !right_down) worlds_open = false;
        left_down = left;
        right_down = right;
        return;
    }
    const auto help = controls_layout(font);
    const bool on_controls = !pin_dialog && help.covers(cursor);
    const auto indices = pins_open ? pins_in_world() : std::vector<std::size_t>{};
    const auto pins = pins_layout(font, int(indices.size()));
    const int last = (std::max)(0, int(indices.size()) - pins.rows);
    pins_first = std::clamp(pins_first, 0, last);
    const auto on_pins = [&](Point point) { return pin_dialog || pins.covers(point); };
    const auto on_panel = [&](Point point) {
        return search.button.contains(point) || (!live && search.items.contains(point)) ||
            ((npc_search.open || item_search.open) && search.panel.contains(point));
    };
    const auto filter_at = [&](Point point) {
        for (int i = 0; i < int(search.filters.size()); ++i)
            if (search.filters[i].contains(point)) return i;
        return -1;
    };
    const int filter = filter_at(cursor);
    const bool on_mode_button = mode_button.contains(cursor);
    if (wheel && !on_controls && on_pins(cursor)) {
        if (!pin_dialog && pins_open) pins_first = std::clamp(pins_first - wheel, 0, last);
    } else if (wheel && !on_controls && on_panel(cursor)) {
        if (item_search.open) {
            const int count = item_search.text.empty() ? int(item_search.counts.size()) + 1 : int(item_search.hits.size());
            item_search.first = std::clamp(search.item_first - wheel, 0, (std::max)(0, count - search.rows));
            const int last_visible = (std::min)(count, item_search.first + search.rows) - 1;
            item_search.selected = std::clamp(item_search.selected, item_search.first, (std::max)(0, last_visible));
            search = search_layout(font);
        } else move_search_selection(-wheel, search.rows);
    } else if (wheel && shift && hovered_npc && npc_group_hover.contains(cursor)) {
        npc_group_first = (std::max)(0, npc_group_first - wheel * 3);
    } else if (wheel && filter < 0 && !on_mode_button && !on_controls && camera.viewport.contains(cursor)) {
        first_click.reset();
        camera.zoom_at(cursor, std::pow(wheel_zoom, wheel), camera.maximum_zoom(overview_level));
    }
    if (left && !left_down) {
        press_origin = cursor;
        shift_click = shift;
        drag_from_map = filter < 0 && !on_mode_button && camera.viewport.contains(cursor) &&
            !on_controls && !on_panel(cursor) && !on_pins(cursor);
        dragging = false;
    } else if (left && drag_from_map && !shift_click) {
        if (!dragging && std::hypot(cursor.x - press_origin.x, cursor.y - press_origin.y) >= 5) {
            dragging = true;
            first_click.reset();
            camera.pan({cursor.x - press_origin.x, cursor.y - press_origin.y});
        } else if (dragging) {
            camera.pan({cursor.x - previous.x, cursor.y - previous.y});
        }
    } else if (!left && left_down && !dragging) {
        if (!pin_dialog && (on_controls || help.covers(press_origin))) {
            first_click.reset();
            if (help.button.contains(press_origin) && help.button.contains(cursor) &&
                    std::hypot(cursor.x - press_origin.x, cursor.y - press_origin.y) < 5)
                controls_open = !controls_open;
        } else if (on_pins(press_origin) || on_pins(cursor)) {
            first_click.reset();
            if (on_pins(press_origin) && on_pins(cursor) &&
                    std::hypot(cursor.x - press_origin.x, cursor.y - press_origin.y) < 5)
                click_pins(pins, cursor, indices);
        } else if (shift_click) {
            first_click.reset();
            if (drag_from_map && filter < 0 && !on_mode_button && !on_panel(cursor) &&
                    camera.viewport.contains(cursor) && std::hypot(cursor.x - press_origin.x, cursor.y - press_origin.y) < 5) {
                if (const auto index = pin_at(cursor)) pin_dialog = PinDialog{map_pins::current[*index], index};
                else add_pin_at(cursor);
            }
        } else if (!live && search.items.contains(press_origin) && search.items.contains(cursor)) {
            first_click.reset();
            npc_search.open = pins_open = controls_open = false;
            item_search.open = !item_search.open;
        } else if (search.button.contains(press_origin) && search.button.contains(cursor)) {
            toggle_npc_search();
        } else if (filter >= 0 && filter == filter_at(press_origin)) {
            const bool hostile = filter == 1;
            set_map_npc_category_visible(hostile, !map_npc_category_visible(hostile));
            npc_search.dirty = true;
            first_click.reset();
        } else if (item_search.open && on_panel(press_origin) && on_panel(cursor)) {
            click_items(search);
        } else if (npc_search.open && on_panel(press_origin) && on_panel(cursor)) {
            for (int i = 0; i < search.rows; ++i) {
                if (search.row(i).contains(press_origin) && search.row(i).contains(cursor)) {
                    choose_search_result(npc_search.first + i);
                    break;
                }
            }
        } else if (!on_panel(cursor) && on_mode_button && mode_button.contains(press_origin)) {
            show_interior(!interior_view);
        } else if (drag_from_map && filter < 0 && !on_mode_button && !on_panel(cursor) &&
                std::hypot(cursor.x - press_origin.x, cursor.y - press_origin.y) < 5) {
            click_map(cursor);
        } else {
            first_click.reset();
        }
    }
    if (right && !right_down && !left && filter < 0 && !on_mode_button && !on_controls &&
            camera.viewport.contains(cursor) && !on_panel(cursor) && !on_pins(cursor)) {
        first_click.reset();
        if (shift) {
            if (const auto index = pin_at(cursor)) pin_dialog = PinDialog{map_pins::current[*index], index, true};
        } else if (!live && (destination || npc_destination)) set_destination(std::nullopt);
    }
    if (!left) dragging = false;
    left_down = left;
    right_down = right;
}

int finest_level() {
    return (std::min)(pyramid->finest_level(), minimap::world_map_local_finest_level);
}

int detail_level(const WorldMapCamera& viewpoint, std::optional<int> previous = {}) {
    const bool atlas_only = !live && viewpoint.zoom <= std::sqrt(viewpoint.maximum_zoom(overview_level));
    return minimap::world_map_detail_level(viewpoint.scale(),
        (std::max)(viewpoint.viewport.width(), viewpoint.viewport.height()), overview_level,
        atlas_only ? pyramid->finest_level() : finest_level(), previous);
}

int baseline_level(int level) {
    return (std::max)(pyramid->finest_level(), level);
}

WorldMapCamera wider_view(const WorldMapCamera& viewpoint) {
    auto wider = viewpoint;
    const Point anchor = viewpoint.viewport.contains(cursor) ? cursor : viewpoint.project(viewpoint.center);
    wider.zoom_at(anchor, 1 / wheel_zoom, viewpoint.maximum_zoom(overview_level));
    return wider;
}

bool fading(const AtlasTile& tile, ULONGLONG now) {
    return animations_enabled && tile.fade_start && now - tile.fade_start < detail_fade_ms;
}

bool has_sharper_coverage(AtlasKey id, MapRect area, ULONGLONG now) {
    return minimap::world_map_has_sharper_coverage(id, area, surface_lod.target, [&](AtlasKey child) {
        const auto it = tiles.find(child);
        return it != tiles.end() && it->second.texture && !fading(it->second, now);
    });
}

auto eviction_candidate(bool for_baseline) {
    const auto visible = view ? camera.visible_world() : MapRect{};
    const int baseline = view ? baseline_level(surface_lod.target) : overview_level;
    const auto wider = view ? wider_view(camera) : WorldMapCamera{};
    const auto wider_area = view ? wider.visible_world() : MapRect{};
    const int wider_baseline = view ? baseline_level(detail_level(wider)) : overview_level;
    const auto protects_zoom_out = [&](AtlasKey id) {
        return view && id.level == wider_baseline && minimap::world_map_tile_overlaps(id, wider_area);
    };
    auto oldest = tiles.end();
    auto next_view_candidate = tiles.end();
    for (auto it = tiles.begin(); it != tiles.end(); ++it) {
        if (it->first.level == overview_level || (view && minimap::world_map_tile_overlaps(it->first, visible))) continue;
        if (protects_zoom_out(it->first)) {
            if (for_baseline && (next_view_candidate == tiles.end() ||
                    it->second.last_seen < next_view_candidate->second.last_seen)) next_view_candidate = it;
            continue;
        }
        if (oldest == tiles.end() || it->second.last_seen < oldest->second.last_seen) oldest = it;
    }
    if (oldest != tiles.end() || !view) return oldest;
    if (next_view_candidate != tiles.end()) return next_view_candidate;

    // At a wide zoom every resident tile can be on screen. Only discard layers
    // that are already hidden, unless we need to make room for the visible baseline.
    const auto now = GetTickCount64();
    for (auto it = tiles.begin(); it != tiles.end(); ++it) {
        const auto id = it->first;
        if (id.level == overview_level || id.level == baseline || (!for_baseline && protects_zoom_out(id))) continue;
        if (id.level < surface_lod.target || has_sharper_coverage(id, visible, now)) return it;
        if (for_baseline && (oldest == tiles.end() || it->second.last_seen < oldest->second.last_seen)) oldest = it;
    }
    return oldest;
}

template<class Visit>
void for_visible_tiles(const WorldMapCamera& viewpoint, int level, Visit visit) {
    const auto world = viewpoint.visible_world();
    const auto first = minimap::world_map_tile_at(world.left, -world.bottom, level);
    const auto last = minimap::world_map_tile_at(world.right, -world.top, level);
    for (int x = first.x; x <= last.x; ++x) {
        for (int z = first.z; z <= last.z; ++z) {
            const AtlasKey id{level, {x, z}};
            if (minimap::world_map_tile_overlaps(id, world)) visit(id);
        }
    }
}

bool layout(WorldMapCamera& viewpoint, int width, int height) {
    if (width < 160 || height < 140) return false;
    viewpoint.viewport = {0, 0, double(width), double(height)};
    viewpoint.constrain();
    return true;
}

zCOLOR native_color(Rgb color) {
    zCOLOR result;
    result.r = color.r;
    result.g = color.g;
    result.b = color.b;
    result.alpha = 255;
    return result;
}

zTRndSimpleVertex vertex(Point position, Point uv, Rgb color) {
    return {zVEC2(float(position.x), float(position.y)), 1.0f, zVEC2(float(uv.x), float(uv.y)), native_color(color)};
}

void quad(zCTexture* texture, const MapRect& rect, const MapRect& uv, Rgb color) {
    zTRndSimpleVertex vertices[]{
        vertex({rect.left, rect.top}, {uv.left, uv.top}, color),
        vertex({rect.right, rect.top}, {uv.right, uv.top}, color),
        vertex({rect.right, rect.bottom}, {uv.right, uv.bottom}, color),
        vertex({rect.left, rect.bottom}, {uv.left, uv.bottom}, color),
    };
    zrenderer->DrawPolySimple(texture, vertices, int(std::size(vertices)));
}

void fill(const MapRect& rect, Rgb color) { quad(white, rect, {0, 0, 1, 1}, color); }

void fill_map_background(const MapRect& rect) {
    // Sample the same texture format as the terrain so RGB565 expansion
    // cannot produce a seam against an unquantized vertex color.
    if (background_texture) quad(background_texture, rect, {0, 0, 1, 1}, untinted);
    else fill(rect, map_background);
}

void draw_exploration_fog(zCRenderer& renderer, std::uint64_t now) {
    const auto visible = camera.visible_world();
    const auto cover = [&](double left, double top, double right, double bottom) {
        left = (std::max)(left, visible.left);
        top = (std::max)(top, visible.top);
        right = (std::min)(right, visible.right);
        bottom = (std::min)(bottom, visible.bottom);
        if (right <= left || bottom <= top) return;
        const auto first = camera.project({left, top});
        const auto last = camera.project({right, bottom});
        fill_map_background({first.x, first.y, last.x, last.y});
    };
    constexpr double side = minimap::exploration_cell_side;
    double top = visible.top;
    for (const auto& band : exploration_bands()) {
        if (band.bottom * side <= top) continue;
        if (band.top * side >= visible.bottom) break;
        const double band_top = (std::max)(top, band.top * side);
        const double band_bottom = (std::min)(visible.bottom, band.bottom * side);
        cover(visible.left, top, visible.right, band_top);

        double left = visible.left;
        for (const auto& span : band.spans) {
            if (span.right * side <= left) continue;
            if (span.left * side >= visible.right) break;
            cover(left, band_top, span.left * side, band_bottom);
            left = span.right * side;
        }
        cover(left, band_top, visible.right, band_bottom);
        top = band_bottom;
    }
    cover(visible.left, top, visible.right, visible.bottom);
    renderer.SetAlphaBlendFunc(zRND_ALPHA_FUNC_BLEND);
    for (const auto& fade : exploration_fades()) {
        const auto weight = fade.fog_weight(now);
        if (!weight) continue;
        renderer.SetAlphaBlendFactor(weight / 255.0f);
        for (const auto& band : fade.bands)
            for (const auto& span : band.spans)
                cover(span.left * side, band.top * side, span.right * side, band.bottom * side);
    }
    renderer.SetAlphaBlendFactor(1.0f);
}

void draw_triangle(Point a, Point b, Point c, Rgb color) {
    zTRndSimpleVertex vertices[]{vertex(a, {0.5, 0.5}, color), vertex(b, {0.5, 0.5}, color),
        vertex(c, {0.5, 0.5}, color)};
    zrenderer->DrawPolySimple(white, vertices, int(std::size(vertices)));
}

void diamond(Point pos, double radius, Rgb color) {
    const Point top{pos.x, pos.y - radius}, right{pos.x + radius, pos.y}, bottom{pos.x, pos.y + radius},
        left{pos.x - radius, pos.y};
    draw_triangle(top, right, bottom, color);
    draw_triangle(top, bottom, left, color);
}

void stroke(Point a, Point b, double width, Rgb color) {
    const auto length = std::hypot(b.x - a.x, b.y - a.y);
    if (length < 0.1) return;
    const double half = width * 0.5;
    const Point offset{(b.y - a.y) / length * half, (a.x - b.x) / length * half};
    zTRndSimpleVertex vertices[]{
        vertex({a.x + offset.x, a.y + offset.y}, {0, 0}, color),
        vertex({b.x + offset.x, b.y + offset.y}, {1, 0}, color),
        vertex({b.x - offset.x, b.y - offset.y}, {1, 1}, color),
        vertex({a.x - offset.x, a.y - offset.y}, {0, 1}, color)};
    zrenderer->DrawPolySimple(white, vertices, int(std::size(vertices)));
}

std::array<double, 7> route_projection_key() {
    const auto& port = camera.viewport;
    return {camera.center.x, camera.center.y, camera.scale(), port.left, port.top, port.right, port.bottom};
}

void refresh_interior_route(ULONGLONG now) {
    const auto* area = shown_interior();
    if (!area) return;
    const auto revision = std::pair{route_revision, area->revision()};
    if (interior_route_revision && (interior_route_revision == revision ||
            (interior_route_revision->first == route_revision && now < interior_route_refresh))) return;
    interior_route_revision = revision;
    interior_route_refresh = now + 250;
    interior_route_segments.clear();
    interior_route_clipped = false;
    route_projection.reset();
    for (std::size_t i = 1; i < route.points.size(); ++i) {
        const auto from = route.points[i - 1], to = route.points[i];
        const float span = (std::max)(std::hypot(to.x - from.x, to.z - from.z), std::abs(to.y - from.y));
        const int steps = int(std::clamp(std::ceil(double(span) / 45), 1.0, 2048.0));
        auto previous = from;
        bool previous_visible = area->shows(previous, 105, !enclosed_world);
        for (int step = 1; step <= steps; ++step) {
            const float t = float(step) / steps;
            const Vec3 point{std::lerp(from.x, to.x, t), std::lerp(from.y, to.y, t), std::lerp(from.z, to.z, t)};
            const bool point_visible = area->shows(point, 105, !enclosed_world);
            if (previous_visible && point_visible)
                interior_route_segments.push_back({{previous.x, -previous.z}, {point.x, -point.z}});
            else
                interior_route_clipped = true;
            previous = point;
            previous_visible = point_visible;
        }
    }
}

template<class Visit>
void for_display_route_segment(Visit visit) {
    if (interior_view && (interior_route_clipped || (enclosed_world && !shown_interior()))) {
        for (const auto& [from, to] : interior_route_segments) visit(from, to);
    } else {
        for (std::size_t i = 1; i < route_line.size(); ++i) visit(route_line[i - 1], route_line[i]);
    }
}

void draw_route() {
    if (route_line.size() < 2) return;
    if (route_projection == route_projection_key()) {
        // The coverage is already filtered at screen resolution.
        zrenderer->SetBilerpFilterEnabled(false);
        for (const auto& [key, texture] : route_textures) {
            const double x = key.x * route_tile_side, y = key.z * route_tile_side;
            quad(texture, {x, y, x + route_tile_side, y + route_tile_side}, {0, 0, 1, 1}, untinted);
        }
        zrenderer->SetBilerpFilterEnabled(true);
        return;
    }
    // Keep a visible route if the renderer cannot allocate the alpha textures.
    const auto& port = camera.viewport;
    constexpr auto radius = minimap::route_outline_radius;
    const MapRect clip{port.left - radius, port.top - radius, port.right + radius, port.bottom + radius};
    for (const auto& [width, color] : {std::pair{2 * radius, minimap::route_shadow},
            std::pair{2 * minimap::route_core_radius, minimap::route_gold}}) {
        for_display_route_segment([&](Point a, Point b) {
            auto from = camera.project(a), to = camera.project(b);
            if (minimap::clip_map_segment(clip, from, to)) stroke(from, to, width, color);
        });
    }
}

void draw_destination_pin(Point tip) {
    constexpr auto scale = minimap::destination_pin_scale;
    if (destination_pin) {
        constexpr auto canvas = minimap::destination_pin_canvas * scale;
        const double bottom = tip.y + minimap::destination_pin_tip_inset * scale;
        quad(destination_pin, {tip.x - canvas / 2, bottom - canvas, tip.x + canvas / 2, bottom},
            {0, 0, 1, 1}, untinted);
        return;
    }
    draw_triangle({tip.x - 4 * scale, tip.y - 16 * scale}, {tip.x + 4 * scale, tip.y - 16 * scale}, tip, shadow);
    const Point head{tip.x, tip.y - 17 * scale};
    diamond(head, 8 * scale, brass);
    diamond(head, 4 * scale, {134, 59, 49});
}

bool destination_pin_contains(Point tip, Point point) {
    constexpr double scale = minimap::destination_pin_scale;
    const double x = (point.x - tip.x) / scale, y = (point.y - tip.y) / scale;
    if (!destination_pin)
        return std::abs(x) + std::abs(y + 17) <= 8 || (y >= -16 && y <= 0 && std::abs(x) <= -y / 4);
    constexpr double canvas = minimap::destination_pin_canvas;
    constexpr int side = minimap::destination_pin_texture_size;
    const double u = (x + canvas / 2) / canvas, v = (y + canvas - minimap::destination_pin_tip_inset) / canvas;
    return u >= 0 && u < 1 && v >= 0 && v < 1 &&
        (minimap::destination_pin_texture_pixel(int(u * side), int(v * side)) >> 24) >= 96;
}

void draw_arrow(zCTexture* texture, Point center, Point heading, Rgb fallback) {
    const minimap::HudRotation rotation{-heading.y, -heading.x};
    if (!texture) {
        const auto project = [&](Point offset) {
            const auto delta = rotation.to_screen(offset);
            return Point{center.x + delta.x, center.y + delta.y};
        };
        draw_triangle(project({0, -11.8}), project({8.4, 9.3}), project({0, 5.1}), fallback);
        draw_triangle(project({0, -11.8}), project({0, 5.1}), project({-8.4, 9.3}), fallback);
        return;
    }

    constexpr Point uv[]{{0, 0}, {1, 0}, {1, 1}, {0, 1}};
    std::array<zTRndSimpleVertex, 4> shape;
    for (std::size_t i = 0; i < shape.size(); ++i) {
        const auto offset = rotation.to_screen({(uv[i].x - 0.5) * marker_size, (uv[i].y - 0.5) * marker_size});
        shape[i] = vertex({center.x + offset.x, center.y + offset.y}, uv[i], untinted);
    }
    zrenderer->DrawPolySimple(texture, shape.data(), int(shape.size()));
}

void print_map_line(int x, int y, std::string_view text, Rgb color);

void draw_text(zCFont* font, int x, int y, std::string_view text, Rgb color, int right) {
    if (!font || text.empty()) return;
    if (native_map_text) {
        if (x >= right) return;
        if (text_width(font, text) > right - x) {
            std::size_t fit = 0, end = text.size();
            while (fit + 1 < end) {
                const auto mid = fit + (end - fit) / 2;
                if (text_width(font, text.substr(0, mid)) <= right - x) fit = mid;
                else end = mid;
            }
            if (!fit) return;
            text = text.substr(0, fit);
        }
        print_map_line(x, y, text, color);
        return;
    }
    if (!font->GetFontTexture()) return;
    const int height = font->GetFontY();
    for (unsigned char glyph : text) {
        int width{};
        zVEC2 uv1, uv2;
        if (!font->GetFontData(glyph, width, uv1, uv2)) continue;
        if (x + width > right) break;
        if (glyph != ' ')
            zrenderer->DrawTile(font->GetFontTexture(), zVEC2(float(x), float(y)),
                zVEC2(float(x + width), float(y + height)), 1, uv1, uv2, native_color(color));
        x += width;
    }
}

void draw_map_progress(zCFont* font) {
    if (live || !font || enclosed_world || bake_percent < 0 || bake_percent >= 100) return;
    char progress[64];
    std::snprintf(progress, sizeof(progress), "%s: %d%%", tr("Preparing world map"), bake_percent);
    const auto row = bottom_map_button_row(font);
    const auto width = (std::min)(row.width(), double(text_width(font, progress)));
    const int left = int(std::floor((row.left + row.right - width) / 2));
    draw_text(font, left, int(row.top) - font->GetFontY() - 12, progress, gold, int(row.right));
}

void draw_map_toggle(MapRect button, bool highlighted) {
    // Draw the solid button independently of the fading map layers beneath it.
    zrenderer->SetAlphaBlendFunc(zRND_ALPHA_FUNC_NONE);
    fill(button, highlighted ? search_highlight : shadow);
    fill({button.left, button.bottom - 1, button.right, button.bottom}, brass);
}

void draw_map_panel(MapRect panel) {
    zrenderer->SetAlphaBlendFunc(zRND_ALPHA_FUNC_NONE);
    fill(panel, shadow);
    fill({panel.left, panel.top, panel.right, panel.top + 1}, brass);
}

void draw_controls(zCFont* font, const ControlsLayout& layout) {
    if (!font) return;
    const auto& button = layout.button;
    const int font_height = font->GetFontY();
    const int label_y = int(button.top + (button.height() - font_height) / 2);
    const double arrow_x = button.right - 12, arrow_y = (button.top + button.bottom) / 2;
    draw_map_toggle(button, controls_open || button.contains(cursor));
    // Keep the arrow in the same opaque pass as the button, before drawing glyphs.
    if (controls_open) {
        draw_triangle({arrow_x - 4, arrow_y - 2}, {arrow_x + 4, arrow_y - 2}, {arrow_x, arrow_y + 3}, gold);
        draw_map_panel(layout.panel);
    } else {
        draw_triangle({arrow_x, arrow_y - 3}, {arrow_x + 4, arrow_y + 2}, {arrow_x - 4, arrow_y + 2}, gold);
    }
    zrenderer->SetAlphaBlendFunc(zRND_ALPHA_FUNC_BLEND);
    draw_text(font, int(button.left) + 10, label_y, tr(controls_label), ivory, int(arrow_x) - 7);
    if (!controls_open) return;

    const auto& panel = layout.panel;
    const int left = int(panel.left) + layout.padding, text_right = int(panel.right) - layout.padding;
    const int action_left = left + layout.input_width + layout.column_gap;
    int y = int(panel.top) + layout.padding;
    for (const auto& line : control_help) {
        const bool heading = !line.action;
        if (heading && &line != control_help) y += layout.section_gap;
        if (y + font_height > panel.bottom) break;
        draw_text(font, left, y, tr(line.input), heading ? gold : ivory, text_right);
        if (!heading) draw_text(font, action_left, y, tr(line.action), ivory, text_right);
        y += layout.line_height;
    }
}

bool visible_npc_marker(const MapNpc& npc, Point& point) {
    if (!show_npc_markers || !map_npc_category_visible(npc.hostile()) ||
            (!live && npc_destination && npc_destination->id == npc.id && !destination_custom_pin())) return false;
    if (!exploration_visible(npc.position.x, npc.position.z)) return false;
    point = camera.project(npc.on_map());
    return camera.viewport.contains(point);
}

void update_npc_markers() {
    npc_markers.clear();
    std::map<std::tuple<float, float, float>, std::size_t> approximate_positions;
    for (const auto& npc : displayed_npcs()) {
        Point point;
        if (!visible_npc_marker(npc, point)) continue;
        if (npc.approximate) {
            const auto& position = npc.position;
            const auto [entry, added] = approximate_positions.try_emplace(
                std::tuple{position.x, position.y, position.z}, npc_markers.size());
            if (!added) {
                npc_markers[entry->second].others.push_back(npc.id);
                continue;
            }
        }
        npc_markers.push_back({point, npc.id, npc.attitude, {}});
    }
}

const NpcMarker* hovered_npc_group() {
    if (!hovered_npc) return nullptr;
    const auto it = std::ranges::find(npc_markers, *hovered_npc, &NpcMarker::id);
    return it != npc_markers.end() && !it->others.empty() ? &*it : nullptr;
}

std::uint64_t hovered_portrait_key() {
    if (!hovered_npc) return 0;
    const auto* npc = displayed_npc(*hovered_npc);
    if (npc && npc->portrait_key) return npc->portrait_key;
    if (const auto* group = hovered_npc_group())
        for (const auto id : group->others)
            if (const auto* member = displayed_npc(id); member && member->portrait_key) return member->portrait_key;
    return 0;
}

Point center_of(MapRect rect) {
    return {(rect.left + rect.right) / 2, (rect.top + rect.bottom) / 2};
}

void draw_pin_icon(Point center, int icon, Rgb color, double size) {
    map_pins::draw_icon(custom_pin_art, center, icon, color, size);
}

void draw_custom_pins(std::optional<std::size_t> active) {
    if (!custom_pin_art) return;
    for (std::size_t i = 0; i < map_pins::current.size(); ++i) {
        if (active == i) continue;
        const auto& pin = map_pins::current[i];
        if (!pin_on_map(pin)) continue;
        const auto tip = camera.project(pin.point);
        if (!camera.viewport.contains(tip)) continue;
        map_pins::draw_marker(custom_pin_art, tip, pin.icon, custom_marker_size);
    }
}

void draw_pin_interface(zCFont* font, const PinsLayout& layout, const std::vector<std::size_t>& indices) {
    const int font_height = font ? font->GetFontY() : 16;
    const auto text = [font, font_height](MapRect box, std::string_view value, Rgb color) {
        draw_text(font, int(box.left), int(box.top + (box.height() - font_height) / 2),
            value, color, int(box.right));
    };
    const auto button_label = [&](MapRect box, std::string_view label) {
        const auto label_left = (std::max)(box.left + 5, center_of(box).x - text_width(font, label) / 2.0);
        text({label_left, box.top, box.right - 5, box.bottom}, label, ivory);
    };
    const auto toggle = layout.button;
    draw_map_toggle(toggle, pins_open || toggle.contains(cursor));
    if (pins_open) draw_map_panel(layout.panel);
    zrenderer->SetAlphaBlendFunc(zRND_ALPHA_FUNC_BLEND);
    draw_pin_icon({toggle.left + 19, center_of(toggle).y}, 0, gold, 23);
    text({toggle.left + 36, toggle.top, toggle.right - 8, toggle.bottom}, tr("Pins"), ivory);
    if (pins_open) {
        const auto first_row = layout.row(0);
        text({first_row.left + 4, first_row.top - layout.row_height, first_row.right, first_row.top}, tr("Pins"), ivory);
        if (indices.empty())
            text({first_row.left + 4, first_row.top, first_row.right, first_row.bottom}, tr("No pins in this world"), ivory);
        for (int i = 0; i < layout.rows && pins_first + i < int(indices.size()); ++i) {
            const auto row = layout.row(i);
            const auto& pin = map_pins::current[indices[pins_first + i]];
            const auto route_button = layout.row_action(row, 2);
            const auto eye = layout.row_action(row, 1), trash = layout.row_action(row, 0);
            const bool can_route = can_route_to_pin(pin);
            if (row.contains(cursor)) {
                zrenderer->SetAlphaBlendFunc(zRND_ALPHA_FUNC_NONE);
                fill(row, search_highlight);
                if (can_route && route_button.contains(cursor)) fill(route_button, ink);
                if (eye.contains(cursor)) fill(eye, ink);
                if (trash.contains(cursor)) fill(trash, ink);
                zrenderer->SetAlphaBlendFunc(zRND_ALPHA_FUNC_BLEND);
            }
            const double y = center_of(row).y;
            draw_pin_icon({row.left + 15, y}, pin.icon, pin.hidden ? brass : gold, 24);
            text({row.left + 36, row.top, route_button.left - 10, row.bottom}, pin.title, pin.hidden ? brass : ivory);
            draw_pin_icon(center_of(route_button), map_pins::route_icon, can_route ? gold : brass, 22);
            draw_pin_icon(center_of(eye), map_pins::icon_count + int(pin.hidden), ivory, 22);
            draw_pin_icon(center_of(trash), map_pins::icon_count + 2, ivory, 22);
        }
    }
    if (!pin_dialog) return;
    const auto& dialog = *pin_dialog;
    // Draw all solid surfaces before switching to blended glyphs and icons.
    // Classic can discard RGB-only quads in the blended pass.
    draw_map_panel(layout.dialog);
    draw_map_toggle(layout.action(0), true);
    draw_map_toggle(layout.action(1), layout.action(1).contains(cursor));
    if (!dialog.deleting) {
        if (dialog.index) draw_map_toggle(layout.action(2), layout.action(2).contains(cursor));
        for (int i = 0; i < map_pins::icon_count; ++i) {
            const auto icon = layout.icon(i);
            const bool selected = i == dialog.draft.icon;
            fill(icon, icon.contains(cursor) || selected ? search_highlight : ink);
            if (selected) fill({icon.left, icon.bottom - 1, icon.right, icon.bottom}, gold);
        }
        fill(layout.field(false), ink);
        fill(layout.field(true), ink);
        const auto focus = layout.field(dialog.description);
        fill({focus.left, focus.bottom - 1, focus.right, focus.bottom}, brass);
    }
    zrenderer->SetAlphaBlendFunc(zRND_ALPHA_FUNC_BLEND);
    if (dialog.deleting) {
        text(layout.heading, tr("Delete pin?"), gold);
        text(layout.title_label, dialog.draft.title, ivory);
        button_label(layout.action(0), tr("Delete"));
    } else {
        const auto heading = tr(dialog.index ? "Edit pin" : "Add pin");
        text(layout.heading, heading, gold);
        int hovered = dialog.draft.icon;
        for (int i = 0; i < map_pins::icon_count; ++i) {
            const auto icon = layout.icon(i);
            const bool over = icon.contains(cursor), selected = i == dialog.draft.icon;
            draw_pin_icon(center_of(icon), i, selected ? gold : ivory,
                (std::min)({30.0, icon.width() - 3, icon.height() - 3}));
            if (over) hovered = i;
        }
        const auto label = layout.heading;
        const auto name = tr(pin_names[hovered]);
        const double name_left = (std::max)(label.right - text_width(font, name),
            label.left + text_width(font, heading) + 12);
        if (name_left < label.right)
            text({name_left, label.top, label.right, label.bottom}, name, gold);
        const auto title = layout.field(false), description = layout.field(true);
        text(layout.title_label, tr("Title (required)"), ivory);
        text(layout.description_label, tr("Description"), ivory);
        auto visible_title = std::string_view(dialog.draft.title);
        if (!dialog.description) {
            while (!visible_title.empty() && text_width(font, visible_title) > title.width() - 20)
                visible_title.remove_prefix(1);
        }
        text({title.left + 10, title.top, title.right - 10, title.bottom}, visible_title, ivory);
        const int line_height = font_height + 3;
        auto remaining = std::string_view(dialog.draft.description);
        std::vector<std::string_view> lines;
        while (!remaining.empty()) {
            auto count = remaining.size();
            while (count > 1 && text_width(font, remaining.substr(0, count)) > description.width() - 20) --count;
            if (count < remaining.size() && remaining[count] != ' ') {
                const auto space = remaining.rfind(' ', count - 1);
                if (space != std::string_view::npos && space > 0) count = space;
            }
            lines.push_back(remaining.substr(0, count));
            remaining.remove_prefix(count);
            while (!remaining.empty() && remaining.front() == ' ') remaining.remove_prefix(1);
        }
        const auto visible_lines = (std::max)(1, int((description.height() - 12) / line_height));
        const int first = dialog.description ? (std::max)(0, int(lines.size()) - visible_lines) : 0;
        for (int i = first; i < int(lines.size()) && i < first + visible_lines; ++i) {
            const double y = description.top + 6 + (i - first) * line_height;
            text({description.left + 10, y, description.right - 10, y + line_height}, lines[i], ivory);
        }
        button_label(layout.action(0), tr("Save"));
        if (dialog.index) button_label(layout.action(2), tr("Route"));
    }
    button_label(layout.action(1), tr("Cancel"));
}

bool show_destination_pin() {
    if (live || !destination || !exploration_visible(destination->x, -destination->y)) return false;
    return !npc_destination || selected_npc() != nullptr;
}

bool cursor_over_map_ui(const SearchLayout& search, MapRect mode_button,
        const PinsLayout& pins, const ControlsLayout& controls) {
    return pin_dialog || controls.covers(cursor) || pins.covers(cursor) ||
        mode_button.contains(cursor) || search.button.contains(cursor) ||
        std::ranges::any_of(search.filters, [](MapRect filter) { return filter.contains(cursor); }) ||
        (!live && search.items.contains(cursor)) ||
        ((npc_search.open || item_search.open) && search.panel.contains(cursor));
}

void update_npc_hover(ULONGLONG now, bool over_ui) {
    std::optional<MapNpcId> hit;
    const auto& port = camera.viewport;
    if (!over_ui && !left_down && !right_down && port.contains(cursor)) {
        const bool over_group = hovered_npc && GetAsyncKeyState(VK_SHIFT) < 0 &&
            npc_group_hover.contains(cursor) && hovered_npc_group();
        if (over_group) hit = hovered_npc;
        else if (const auto* marker = marker_at(cursor)) hit = marker->id;
        if (!over_group && npc_destination && show_destination_pin()) {
            const auto* npc = selected_npc();
            const auto tip = camera.project(*destination);
            if (npc && map_npc_category_visible(npc->hostile()) && port.contains(tip) && destination_pin_contains(tip, cursor))
                hit = npc->id;
        }
    }
    if (hit != hovered_npc) {
        hovered_npc = hit;
        npc_group_hover = {};
        npc_group_first = 0;
        npc_hover_since = now;
        hovered_services.clear();
        if (hit && !live)
            if (const auto* npc = displayed_npc(*hit)) hovered_services = map_npc_services(*npc);
    }
}

int npc_portrait_display_size(double width_ratio) {
    const auto& port = camera.viewport;
    constexpr int min_portrait = 48, min_text = 90;
    const double available_width = port.width() - 2 * tooltip_horizontal_padding - 2 - tooltip_portrait_gap - min_text;
    const double available_height = port.height() - 2 * tooltip_vertical_padding - 2;
    const int size = int((std::min)({double(npc_portrait_size), available_height, available_width / width_ratio}));
    return size >= min_portrait ? size : 0;
}

std::vector<std::string_view> wrap_map_text(zCFont& font, std::string_view name, int max_width) {
    std::vector<std::string_view> lines;
    while (!name.empty()) {
        std::size_t fit = 0, last_space = std::string_view::npos;
        int width = 0;
        for (; fit < name.size(); ++fit) {
            if (name[fit] == ' ' && fit > 0) last_space = fit;
            const int advance = glyph_width(font, static_cast<unsigned char>(name[fit]));
            if (width + advance > max_width) break;
            width += advance;
        }
        if (fit < name.size() && last_space != std::string_view::npos) fit = last_space;
        fit = (std::max)(std::size_t{1}, fit);
        lines.push_back(name.substr(0, fit));
        name.remove_prefix(fit);
        const auto next_word = name.find_first_not_of(' ');
        if (next_word == std::string_view::npos) break;
        name.remove_prefix(next_word);
    }
    return lines;
}

void draw_pin_tooltip(zCFont* font, const map_pins::Pin& pin) {
    if (!font) return;
    const auto& port = camera.viewport;
    const int text_limit = (std::min)(360, int(port.width()) - 2 * tooltip_horizontal_padding - 4);
    const int line_height = font->GetFontY() + 2;
    constexpr int section_gap = 5, cursor_gap = 15;
    const int available_height = int(port.height()) - 2 * tooltip_vertical_padding - 4;
    if (text_limit <= 0 || available_height < line_height) return;
    const auto title = wrap_map_text(*font, pin.title, text_limit);
    const auto description = wrap_map_text(*font, pin.description, text_limit);
    const int title_rows = (std::min)(int(title.size()), available_height / line_height);
    const int detail_room = (std::max)(0, available_height - title_rows * line_height - section_gap);
    const int description_rows = (std::min)(int(description.size()), detail_room / line_height);
    int text_size{};
    for (int i = 0; i < title_rows; ++i) text_size = (std::max)(text_size, text_width(font, title[i]));
    for (int i = 0; i < description_rows; ++i) text_size = (std::max)(text_size, text_width(font, description[i]));
    if (title_rows < int(title.size()) || description_rows < int(description.size())) text_size = text_limit;
    const int width = (std::min)(text_size, text_limit) + 2 * tooltip_horizontal_padding;
    const int height = (title_rows + description_rows) * line_height + (description_rows ? section_gap : 0) +
        2 * tooltip_vertical_padding;
    const int left = std::clamp(int(cursor.x) + cursor_gap + width < port.right ?
        int(cursor.x) + cursor_gap : int(cursor.x) - cursor_gap - width, int(port.left) + 1, int(port.right) - width - 1);
    const int top = std::clamp(int(cursor.y) + cursor_gap + height < port.bottom ?
        int(cursor.y) + cursor_gap : int(cursor.y) - cursor_gap - height, int(port.top) + 1, int(port.bottom) - height - 1);
    zrenderer->SetAlphaBlendFunc(zRND_ALPHA_FUNC_NONE);
    fill({double(left), double(top), double(left + width), double(top + height)}, brass);
    fill({double(left + 1), double(top + 1), double(left + width - 1), double(top + height - 1)}, shadow);
    zrenderer->SetAlphaBlendFunc(zRND_ALPHA_FUNC_BLEND);
    const int x = left + tooltip_horizontal_padding, right = left + width - tooltip_horizontal_padding;
    int y = top + tooltip_vertical_padding;
    const auto draw_lines = [&](const std::vector<std::string_view>& lines, int count, Rgb color) {
        for (int i = 0; i < count; ++i) {
            auto line = lines[i];
            if (i == count - 1 && count < int(lines.size())) {
                constexpr std::string_view ellipsis = "...";
                const int ellipsis_width = text_width(font, ellipsis);
                while (!line.empty() && text_width(font, line) + ellipsis_width > right - x) line.remove_suffix(1);
                draw_text(font, x + text_width(font, line), y, ellipsis, color, right);
            }
            draw_text(font, x, y, line, color, right);
            y += line_height;
        }
    };
    draw_lines(title, title_rows, gold);
    y += section_gap;
    draw_lines(description, description_rows, ivory);
}

constexpr std::array npc_damage_labels{"Barrier", "Blunt", "Slashing", "Fire", "Knockback", "Magic", "Piercing", "Fall"};

std::string npc_damage_label(const MapNpcDamage& damage, int levels = 0) {
    std::string split, types;
    std::int64_t sum{};
    unsigned split_types{};
    for (unsigned i = 0; i < npc_damage_labels.size(); ++i) {
        const int value = damage.by_type[i];
        const auto* label = tr(npc_damage_labels[i]);
        if (value > 0) {
            if (!split.empty()) split += " + ";
            split += std::to_string(value) + " (" + label + ")";
            sum += value;
            split_types |= 1u << i;
        }
        if (value > 0 || (damage.types & (1u << i))) {
            if (!types.empty()) types += " + ";
            types += label;
        }
    }
    constexpr unsigned engine_types = (1u << npc_damage_labels.size()) - 1;
    if (const auto extra = damage.types & ~engine_types) {
        if (!types.empty()) types += " + ";
        types += std::string(tr("Damage type mask")) + " " + std::to_string(extra);
    }
    if (!split.empty() && (!damage.total || (damage.total == sum && !(damage.types & ~split_types))))
        return split;
    if (damage.total <= 0) return split.empty() ? types : split;
    auto amount = std::to_string(damage.total);
    const auto maximum = damage.maximum ? damage.maximum : std::int64_t(damage.total) * (std::max)(1, levels);
    if (maximum > damage.total) amount += "-" + std::to_string(maximum);
    if (!damage.type_label.empty()) types = damage.type_label;
    return amount + (types.empty() ? "" : " (" + types + ")");
}

void append_npc_combat(std::vector<std::string>& rows, const MapNpc& npc) {
    rows.push_back(std::string(tr("Mana")) + ": " + std::to_string(npc.mana) + "/" + std::to_string(npc.max_mana));
    rows.push_back(std::string(tr("Strength")) + ": " + std::to_string(npc.strength) +
        " / " + tr("Dexterity") + ": " + std::to_string(npc.dexterity));
    if (!npc.has_weapon && npc.attacks.empty()) {
        const auto& damage = npc.base_damage;
        if (const auto base = npc_damage_label(damage); !base.empty()) {
            const bool has_amount = damage.total > 0 ||
                std::ranges::any_of(damage.by_type, [](int amount) { return amount > 0; });
            rows.push_back(std::string(tr(has_amount ? "Attack" : "Attack type")) + ": " + base);
        }
    }
    for (const auto& attack : npc.attacks) {
        auto damage = npc_damage_label(attack.damage, attack.spell_levels);
        if (damage.empty()) {
            rows.push_back(attack.name);
            continue;
        }
        if (attack.base_spell_damage) damage += std::string(" ") + tr("(base)");
        rows.push_back(attack.name + ": " + damage);
    }
}

struct NpcTooltipLine {
    std::string text;
    int indent{};
    bool heading{};
    bool operator==(const NpcTooltipLine&) const = default;
};

void append_npc_protection(std::vector<NpcTooltipLine>& lines, const MapNpc& npc, zCFont* font, int width) {
    std::vector<std::string> entries;
    const bool merge_melee = !npc.separate_melee_protection &&
        npc.protection[oEDamageIndex_Blunt] == npc.protection[oEDamageIndex_Edge] &&
        !(npc.has_immunity_marker && npc.protection[oEDamageIndex_Blunt] == -1);
    for (auto i : {oEDamageIndex_Blunt, oEDamageIndex_Edge, oEDamageIndex_Point, oEDamageIndex_Fire, oEDamageIndex_Magic}) {
        if (merge_melee && i == oEDamageIndex_Edge) continue;
        const char* label = npc_damage_labels[i];
        if (i == oEDamageIndex_Blunt && merge_melee) label = "Weapons";
        if (i == oEDamageIndex_Point && !npc.piercing_protection) label = "Projectiles";
#ifndef BETTERMAP_G1
        if (i == oEDamageIndex_Fire && !npc.separate_melee_protection && !npc.piercing_protection)
            label = "Dragon fire";
#endif
        std::string entry = tr(label);
        if (npc.has_immunity_marker && npc.protection[i] == -1)
            entry += std::string(": ") + tr("immune");
        else entry += " " + std::to_string(npc.protection[i]);
        entries.push_back(std::move(entry));
    }

    std::string heading = std::string(tr("Protection")) + ": ";
    const int heading_width = text_width(font, heading);
    // shortcut: An entry wider than the viewport clips; use a different layout if such labels are added.
    const int indent = std::ranges::all_of(entries, [&](const auto& entry) {
        return heading_width + text_width(font, entry) <= width;
    }) ? heading_width : 0;
    lines.push_back({std::move(heading)});
    bool has_entry = false;
    for (const auto& entry : entries) {
        auto& line = lines.back();
        auto combined = line.text + (has_entry ? " / " : "") + entry;
        if (line.indent + text_width(font, combined) <= width) {
            line.text = std::move(combined);
        } else {
            assert(indent + text_width(font, entry) <= width || indent == 0);
            lines.push_back({entry, indent});
        }
        has_entry = true;
    }
}

void draw_npc_service_icon(MapNpcServiceKind kind, double x, int row_y, int font_height) {
    constexpr int icon_height = 9;
    const double scale = (std::min)(1.0, double(font_height) / icon_height);
    const double y = row_y + std::floor((font_height - icon_height * scale) / 2);
    const auto detail = [&](int left, int top, int right, int bottom, Rgb color) {
        fill({x + left * scale, y + top * scale, x + right * scale, y + bottom * scale}, color);
    };
    if (kind == MapNpcServiceKind::trade) {
        detail(3, 0, 7, 1, gold);
        detail(4, 1, 6, 2, brass);
        detail(3, 2, 7, 4, gold);
        detail(2, 4, 8, 5, gold);
        detail(1, 5, 9, 8, gold);
        detail(2, 8, 8, 9, brass);
    } else {
        detail(0, 0, 4, 7, gold);
        detail(6, 0, 10, 7, gold);
        detail(1, 7, 9, 8, brass);
        detail(3, 8, 7, 9, brass);
        detail(4, 1, 6, 7, brass);
        detail(1, 2, 3, 3, brass);
        detail(7, 2, 9, 3, brass);
        detail(1, 4, 3, 5, brass);
        detail(7, 4, 9, 5, brass);
    }
}

void draw_npc_tooltip(zCFont* font, ULONGLONG now) {
    if (!font || !hovered_npc || now - npc_hover_since < npc_hover_delay_ms) return;
    const auto* npc = displayed_npc(*hovered_npc);
    if (!npc) return;

    constexpr int distance_gap = 3;
    const auto* group = hovered_npc_group();
    const bool expanded = group && !live && GetAsyncKeyState(VK_SHIFT) < 0;
    if (!expanded) {
        npc_group_hover = {};
        npc_group_first = 0;
    }
    bool show_stats = !live;
    std::string group_names;
    if (group) {
        std::set<std::string_view> names{npc->name};
        for (const auto id : group->others) {
            const auto* member = displayed_npc(id);
            if (member) names.insert(member->name);
            show_stats = show_stats && member && member->name == npc->name && member->guild == npc->guild;
        }
        for (const auto name : names) {
            if (!group_names.empty()) group_names += ", ";
            group_names += name;
        }
    }
    const bool show_combat = expanded || (show_stats && GetAsyncKeyState(VK_SHIFT) < 0);
    const std::string_view label = group ? std::string_view{group_names} : std::string_view{npc->name};
    std::vector<std::string> attributes;
    if (group) attributes.push_back(std::string(tr("Quantity")) + ": " + std::to_string(group->others.size() + 1));
    if (show_stats && !expanded) {
        if (!npc->guild.empty()) attributes.push_back(npc->guild);
        if (npc->max_hp > 0)
            attributes.push_back((show_combat ? std::to_string(npc->hp) + "/" : "") + std::to_string(npc->max_hp) + " HP");
    }
    char details[32];
    std::snprintf(details, sizeof(details), "%.0f m", npc_distance(*npc));
    if (live) std::snprintf(details, sizeof(details), "%s", tr("Last seen"));
    const auto portrait = live ? saved_portrait_texture(hovered_portrait_key()) : map_npc_portrait_texture(npc->id);
    const double width_ratio = portrait ? portrait->uv.width() : 0;
    int portrait_size = portrait && !expanded ? npc_portrait_display_size(width_ratio) : 0;
    const auto& port = camera.viewport;
    const int font_height = font->GetFontY();
    const int available_width = (std::min)(24 * font_height, int(port.width()) - 2 - 2 * tooltip_horizontal_padding);
    const int available_height = int(port.height()) - 2 - 2 * tooltip_vertical_padding;
    int details_width = text_width(font, details);
    if (font_height <= 0 || available_width < details_width || available_height < 2 * font_height + distance_gap) return;
    std::vector<std::string> wrapped_attributes;
    for (const auto& attribute : attributes)
        for (auto line : wrap_map_text(*font, attribute, available_width)) wrapped_attributes.emplace_back(line);
    attributes.swap(wrapped_attributes);
    while (!attributes.empty() && available_height < (2 + int(attributes.size())) * font_height + distance_gap)
        attributes.pop_back();
    for (const auto& line : attributes) details_width = (std::max)(details_width, text_width(font, line));
    const int details_height = (1 + int(attributes.size())) * font_height + distance_gap;
    constexpr int divider_gap = 13, icon_column = 14;
    const int room = available_height - (std::max)(portrait_size, font_height + details_height) - divider_gap;
    const int services = group || live || room <= 0 ? 0 : (std::min)(int(hovered_services.size()), room / font_height);
    const int service_height = services ? divider_gap + services * font_height : 0;
    const int combat_gap = show_combat ? divider_gap : 4;
    const int remaining = available_height - (std::max)(portrait_size, font_height + details_height) - service_height;
    const auto extra_line_limit = std::size_t((std::max)(0, remaining - combat_gap) / font_height);
    std::vector<std::string> combat_rows;
    if (!expanded && !live && (show_stats || group) && extra_line_limit) {
        if (show_combat) append_npc_combat(combat_rows, *npc);
        else combat_rows.emplace_back(tr("Shift - more details"));
    }
    std::vector<NpcTooltipLine> combat_lines;
    int total_group_lines = 0;
    for (const auto& row : combat_rows) {
        for (auto line : wrap_map_text(*font, row, available_width)) {
            if (combat_lines.size() == extra_line_limit) break;
            combat_lines.push_back({std::string(line)});
        }
        if (combat_lines.size() == extra_line_limit) break;
    }
    if (expanded && extra_line_limit) {
        struct Profile {
            const MapNpc* representative;
            std::vector<NpcTooltipLine> stats;
            int count = 1;
        };
        std::vector<Profile> profiles;
        const auto append = [&](std::vector<NpcTooltipLine>& lines, const std::string& text, bool heading = false) {
            for (auto line : wrap_map_text(*font, text, available_width))
                lines.push_back({std::string(line), 0, heading});
        };
        const auto collect_member = [&](const MapNpc& member) {
            std::vector<NpcTooltipLine> stats;
            combat_rows.clear();
            append_npc_combat(combat_rows, member);
            for (const auto& row : combat_rows) append(stats, row);
            append_npc_protection(stats, member, font, available_width);
            const auto match = std::ranges::find_if(profiles, [&](const auto& profile) {
                const auto& first = *profile.representative;
                return first.name == member.name && first.guild == member.guild &&
                    first.max_hp == member.max_hp && profile.stats == stats;
            });
            if (match == profiles.end()) profiles.push_back({&member, std::move(stats)});
            else ++match->count;
        };
        collect_member(*npc);
        for (const auto id : group->others)
            if (const auto* member = displayed_npc(id)) collect_member(*member);
        int number = 0;
        for (auto& profile : profiles) {
            const auto& member = *profile.representative;
            auto title = std::to_string(++number) + ". " + member.name;
            if (profile.count > 1)
                title += (item_search.page == 1251 ? " x" : " \xD7") + std::to_string(profile.count);
            append(combat_lines, title, true);
            if (member.max_hp > 0)
                append(combat_lines, std::to_string(member.hp) + "/" + std::to_string(member.max_hp) + " HP");
            combat_lines.insert(combat_lines.end(), std::make_move_iterator(profile.stats.begin()),
                std::make_move_iterator(profile.stats.end()));
        }
        total_group_lines = int(combat_lines.size());
        npc_group_first = std::clamp(npc_group_first, 0,
            (std::max)(0, total_group_lines - int(extra_line_limit)));
        combat_lines.erase(combat_lines.begin(), combat_lines.begin() + npc_group_first);
        combat_lines.resize((std::min)(combat_lines.size(), extra_line_limit));
    } else if (show_combat && combat_lines.size() < extra_line_limit) {
        append_npc_protection(combat_lines, *npc, font, available_width);
        combat_lines.resize((std::min)(combat_lines.size(), extra_line_limit));
    }
    const int footer = service_height + (combat_lines.empty() ? 0 : combat_gap + int(combat_lines.size()) * font_height);

    const int image_width = (std::max)(1, int(std::lround(portrait_size * width_ratio)));
    int portrait_width = portrait_size ? image_width + tooltip_portrait_gap : 0;
    int text_limit = available_width - portrait_width;
    auto lines = wrap_map_text(*font, label, text_limit);
    const auto max_name_lines = std::size_t((available_height - details_height - footer) / font_height);
    if (portrait_width && (text_limit < details_width || lines.size() > max_name_lines)) {
        portrait_size = portrait_width = 0;
        text_limit = available_width;
        lines = wrap_map_text(*font, label, text_limit);
    }
    std::string overflow_line;
    if (lines.size() > max_name_lines) {
        lines.resize(max_name_lines);
        auto last = lines.back();
        const int ellipsis = text_width(font, "...");
        while (!last.empty() && text_width(font, last) + ellipsis > text_limit) last.remove_suffix(1);
        overflow_line = last;
        overflow_line += "...";
        lines.back() = overflow_line;
    }
    int content_width = details_width;
    for (const auto line : lines) content_width = (std::max)(content_width, text_width(font, line));
    int inner_width = expanded ? available_width : portrait_width + (std::min)(content_width, text_limit);
    for (int i = 0; i < services; ++i)
        inner_width = (std::max)(inner_width, (std::min)(available_width, icon_column + text_width(font, hovered_services[i].label)));
    for (const auto& line : combat_lines)
        inner_width = (std::max)(inner_width, (std::min)(available_width, line.indent + text_width(font, line.text)));
    const int width = 2 * tooltip_horizontal_padding + inner_width;
    const int text_height = int(lines.size()) * font_height + details_height;
    const int header = 2 * tooltip_vertical_padding + (std::max)(text_height, portrait_size);
    const int height = header + footer;
    constexpr int cursor_gap = 15;
    const Point anchor = expanded ? camera.project(npc->on_map()) : cursor;
    const int left = std::clamp(int(anchor.x) + cursor_gap + width < port.right ?
        int(anchor.x) + cursor_gap : int(anchor.x) - cursor_gap - width, int(port.left) + 1, int(port.right) - width - 1);
    const int top = std::clamp(int(anchor.y) + cursor_gap + height < port.bottom ?
        int(anchor.y) + cursor_gap : int(anchor.y) - cursor_gap - height, int(port.top) + 1, int(port.bottom) - height - 1);
    const MapRect card{double(left), double(top), double(left + width), double(top + height)};
    if (expanded)
        npc_group_hover = {(std::min)(card.left, anchor.x - cursor_gap), (std::min)(card.top, anchor.y - cursor_gap),
            (std::max)(card.right, anchor.x + cursor_gap), (std::max)(card.bottom, anchor.y + cursor_gap)};
    zrenderer->SetAlphaBlendFunc(zRND_ALPHA_FUNC_NONE);
    fill(card, brass);
    fill({card.left + 1, card.top + 1, card.right - 1, card.bottom - 1}, shadow);
    const double start = card.left + tooltip_horizontal_padding;
    const int right = left + width - tooltip_horizontal_padding;
    const int services_y = top + header - tooltip_vertical_padding + divider_gap;
    const int combat_y = top + header - tooltip_vertical_padding + service_height + combat_gap;
    if (services) {
        // Keep the solid decorations in the card pass, before portrait and text blending.
        fill({start, services_y - 7.0, double(right), services_y - 6.0}, brass);
        for (int i = 0; i < services; ++i)
            draw_npc_service_icon(hovered_services[i].kind, start, services_y + i * font_height, font_height);
    }
    if (show_combat && !combat_lines.empty())
        fill({start, combat_y - 7.0, double(right), combat_y - 6.0}, brass);
    if (total_group_lines > int(combat_lines.size())) {
        const double track = combat_lines.size() * font_height;
        const double thumb = (std::max)(4.0, track * combat_lines.size() / total_group_lines);
        const double thumb_top = combat_y + (track - thumb) * npc_group_first /
            (total_group_lines - int(combat_lines.size()));
        fill({double(right + 1), thumb_top, double(right + 3), thumb_top + thumb}, brass);
    }
    zrenderer->SetAlphaBlendFunc(zRND_ALPHA_FUNC_BLEND);
    if (portrait_size) {
        const double x = card.left + tooltip_horizontal_padding, y = std::floor(card.top + (header - portrait_size) / 2.0);
        const MapRect image{x, y, x + image_width, y + portrait_size};
        quad(portrait->texture, image, portrait->uv, untinted);
    }
    const int x = left + tooltip_horizontal_padding + portrait_width;
    int y = top + (header - text_height) / 2;
    for (const auto line : lines) {
        draw_text(font, x, y, line, gold, right);
        y += font_height;
    }
    for (const auto& line : attributes) {
        draw_text(font, x, y, line, ivory, right);
        y += font_height;
    }
    draw_text(font, x, y + distance_gap, details, ivory, right);
    for (int i = 0; i < services; ++i)
        draw_text(font, int(start) + icon_column, services_y + i * font_height, hovered_services[i].label, ivory, right);
    for (std::size_t i = 0; i < combat_lines.size(); ++i)
        draw_text(font, int(start) + combat_lines[i].indent, combat_y + int(i) * font_height,
            combat_lines[i].text, show_combat && !combat_lines[i].heading ? ivory : gold, right);
}

void draw_checkbox(double x, double y, bool checked) {
    fill({x, y, x + 12, y + 12}, brass);
    fill({x + 1, y + 1, x + 11, y + 11}, ink);
    if (!checked) return;
    const Point tip{x + 5, y + 8}, elbow{x + 5, y + 10};
    draw_triangle({x + 2, y + 5}, tip, elbow, gold);
    draw_triangle({x + 2, y + 5}, elbow, {x + 2, y + 7}, gold);
    draw_triangle(tip, {x + 10, y + 2}, {x + 10, y + 4}, gold);
    draw_triangle(tip, {x + 10, y + 4}, elbow, gold);
}

const char* item_location(const minimap::GroundItem& item) {
    if (item.source == minimap::ItemSource::chest) return tr(item.locked ? "Chest (locked)" : "Chest");
    if (item.source == minimap::ItemSource::treasure) return tr("Buried treasure");
    return tr(minimap::item_labels[int(item.kind)]);
}

void draw_item_search(zCFont* font, const SearchLayout& layout) {
    if (live || !font) return;
    const auto& s = item_search;
    const auto& button = layout.items;
    const auto& field = layout.field;
    const auto y = [&](MapRect r) { return int(center_of(r).y - font->GetFontY() / 2); };
    draw_map_toggle(button, s.open || s.active() || button.contains(cursor));
    zrenderer->SetAlphaBlendFunc(zRND_ALPHA_FUNC_BLEND);
    draw_item_icon(*zrenderer, item_icons, minimap::ItemKind::other, {button.left + 15, center_of(button).y}, 8, 1);
    draw_text(font, int(button.left + 29), y(button), tr("Find items"), ivory, int(button.right - 5));
    if (!s.open) return;
    draw_map_panel(layout.panel);
    fill(field, ink);
    const bool searching = !s.text.empty();
    const int count = searching ? int(s.hits.size()) : int(s.counts.size()) + 1;
    for (int i = 0; i < layout.rows && layout.item_first + i < count; ++i) {
        const auto row = layout.row(i);
        const int index = layout.item_first + i;
        if (row.contains(cursor) || (searching && index == s.selected)) fill(row, search_highlight);
        if (!searching) {
            const double x = row.left + 5, top = center_of(row).y - 6;
            const bool minimap_row = index == int(s.counts.size());
            if (minimap_row) fill({row.left, row.top, row.right, row.top + 1}, brass);
            draw_checkbox(x, top, minimap_row ? s.minimap : s.categories[index]);
        }
    }
    for (int i = 0; i < 3; ++i) draw_map_toggle(layout.action(i), layout.action(i).contains(cursor));
    zrenderer->SetAlphaBlendFunc(zRND_ALPHA_FUNC_BLEND);
    const int left = int(field.left + 5), right = int(field.right - 5);
    const auto total = std::to_string(searching ? s.hits.size() : s.locations.size());
    draw_text(font, left, layout.title_y, tr("Find items"), ivory, right - 60);
    draw_text(font, right - text_width(font, total), layout.title_y, total, gold, right);
    std::string_view input = s.text;
    while (!input.empty() && text_width(font, input) > right - left - 40) input.remove_prefix(1);
    draw_text(font, left, y(field), searching ? std::string(input) + "|" : tr("Type part of an item name"),
        searching ? ivory : gold, right - 24);
    if (searching) draw_text(font, right - 16, y(field), "X", layout.clear_text().contains(cursor) ? ivory : gold, right);
    for (int i = 0; i < layout.rows && layout.item_first + i < count; ++i) {
        const auto row = layout.row(i);
        const int index = layout.item_first + i;
        if (!searching && index == int(s.counts.size())) {
            draw_text(font, left + 22, y(row), tr("Show on minimap"), gold, right);
            continue;
        }
        const auto* item = searching ? &s.items[s.hits[index]] : nullptr;
        const auto kind = item ? item->icon() : minimap::ItemKind(index);
        const double x = left + (searching ? 9 : 31);
        draw_item_icon(*zrenderer, item_icons, kind, {x, center_of(row).y}, 8, 1);
        const auto value = item ? std::to_string(int(std::round(item->meters))) + " m" :
            std::to_string(s.counts[index]);
        const int end = right - text_width(font, value);
        const bool subtitle = item && item_result_has_subtitle(*item);
        const int top = subtitle ? int(row.top + (layout.row_height - font->GetFontY()) / 2.0) : y(row);
        draw_text(font, int(x + 15), top, item ? item->label(s.page) : tr(minimap::item_labels[index]), ivory, end - 6);
        draw_text(font, end, top, value, gold, right);
        if (subtitle) draw_text(font, int(x + 15), top + font->GetFontY() + 1, item_location(*item), gold, right);
    }
    if (!count) draw_text(font, left, y(layout.row(0)), tr("No items found"), gold, right);
    const char* labels[]{s.active() ? "Clear" : "All", "Nearest", "Done"};
    for (int i = 0; i < 3; ++i) {
        const auto box = layout.action(i);
        const auto* label = tr(labels[i]);
        draw_text(font, (std::max)(int(box.left + 3), int(center_of(box).x) - text_width(font, label) / 2),
            y(box), label, i == 1 && s.hits.empty() ? brass : ivory, int(box.right - 3));
    }
}

void draw_item_tooltip(zCFont* font, const ItemMarker& marker) {
    if (!font || left_down || right_down) return;
    const auto& item = item_search.items[marker.index];
    const bool group = marker.count > 1 && camera.zoom < camera.maximum_zoom(overview_level);
    const auto distance = std::to_string(int(std::round(item.meters))) + " m";
    std::vector<std::string> lines;
    if (group) lines.push_back(std::to_string(marker.count) + " - " + tr("Click to zoom"));
    else if (item.source == minimap::ItemSource::ground) {
        lines.push_back(item.label(item_search.page));
        lines.push_back(std::string(item_location(item)) + "  -  " + distance);
    } else {
        const auto name = item_search.site_names.find(item.token);
        std::string title = name == item_search.site_names.end() ? item_location(item) : name->second;
        if (name != item_search.site_names.end() && item.source == minimap::ItemSource::chest && item.locked)
            title += std::string(" (") + tr("Locked") + ")";
        lines.push_back(title + "  -  " + distance);
        int extra = 0;
        if (item.instance < 0) lines.push_back(tr(item.empty_site ? "Empty" : "Contents unknown"));
        for (const auto& content : item_search.items) {
            if (content.token != item.token || content.instance < 0) continue;
            if (lines.size() < 9) lines.push_back(content.label(item_search.page));
            else ++extra;
        }
        if (extra) lines.push_back("+ " + std::to_string(extra));
    }
    const int line = font->GetFontY() + 4;
    int widest{};
    for (const auto& text : lines) widest = (std::max)(widest, text_width(font, text));
    const double w = (std::min)(camera.viewport.width(), 24.0 + widest);
    const double h = int(lines.size()) * line + 12;
    const double x = (std::min)(cursor.x + 15, camera.viewport.right - w);
    const double y = (std::min)(cursor.y + 16, camera.viewport.bottom - h);
    draw_map_panel({x, y, x + w, y + h});
    zrenderer->SetAlphaBlendFunc(zRND_ALPHA_FUNC_BLEND);
    for (int i = 0; i < int(lines.size()); ++i)
        draw_text(font, int(x + 12), int(y + 6 + i * line), lines[i], i ? gold : ivory, int(x + w - 6));
}

void draw_npc_search(zCFont* font, const SearchLayout& layout) {
    const auto& button = layout.button;
    const auto& panel = layout.panel;
    const auto& field = layout.field;
    const auto font_height = font ? font->GetFontY() : 0;
    const auto text_y = [&](const MapRect& rect) { return int(rect.top + (rect.height() - font_height) / 2); };
    const int count = int(npc_search.hits.size());

    draw_map_toggle(button, npc_search.open || button.contains(cursor));
    for (std::size_t i = 0; i < layout.filters.size(); ++i) {
        const auto& rect = layout.filters[i];
        fill(rect, rect.contains(cursor) ? search_highlight : shadow);
        const double x = rect.left + filter_padding, y = std::floor((rect.top + rect.bottom - 12) / 2);
        draw_checkbox(x, y, map_npc_category_visible(i == 1));
    }
    if (npc_search.open) {
        draw_map_panel(panel);
        fill(field, ink);
        fill({field.left, field.bottom - 1, field.right, field.bottom}, brass);
        for (int i = 0; i < layout.rows && npc_search.first + i < count; ++i) {
            const auto row = layout.row(i);
            if (npc_search.first + i == npc_search.selected || row.contains(cursor)) fill(row, search_highlight);
        }
    }

    zrenderer->SetAlphaBlendFunc(zRND_ALPHA_FUNC_BLEND);
    const double icon_left = button.left + search_button_padding;
    const double icon_top = std::floor((button.top + button.bottom - search_icon_size) / 2);
    if (search_icon)
        zrenderer->DrawTile(search_icon, zVEC2(float(icon_left), float(icon_top)),
            zVEC2(float(icon_left + search_icon_size), float(icon_top + search_icon_size)),
            1, zVEC2(0, 0), zVEC2(1, 1), native_color(untinted));
    draw_text(font, int(icon_left) + search_icon_size + search_icon_gap, text_y(button), tr(search_label),
        ivory, int(button.right) - search_button_padding);
    for (std::size_t i = 0; i < layout.filters.size(); ++i) {
        const auto& rect = layout.filters[i];
        draw_text(font, int(rect.left) + filter_text_offset, text_y(rect), tr(npc_filter_labels[i]),
            ivory, int(rect.right) - filter_padding);
    }
    if (!npc_search.open) return;

    const int left = int(panel.left) + 12, right = int(panel.right) - 12;
    draw_text(font, left, layout.title_y, tr(search_label), ivory, right);
    if (!npc_search.length) {
        draw_text(font, left, text_y(field), tr("Type part of a name"), gold, right);
    } else {
        // Keep the most recent text in view on a narrow panel.
        const char* input = npc_search.text.data() + npc_search.length;
        int width = 8; // space for the caret
        while (input != npc_search.text.data()) {
            const int glyph = font ? glyph_width(*font, static_cast<unsigned char>(input[-1])) : 0;
            if (left + width + glyph > right) break;
            width += glyph;
            --input;
        }
        if (native_map_text) width = 8 + text_width(font, input);
        draw_text(font, left, text_y(field), input, ivory, right);
        fill({double(left + width - 8), field.top + 5, double(left + width - 7), field.bottom - 5}, gold);
    }

    if (!count && npc_search.length)
        draw_text(font, left, text_y(layout.row(0)), tr("No matching NPCs here"), ivory, right);
    for (int i = 0; i < layout.rows && npc_search.first + i < count; ++i) {
        const int index = npc_search.first + i;
        const auto row = layout.row(i);
        const auto& hit = npc_search.hits[index];
        const auto* npc = displayed_npc(hit.id);
        if (!npc) continue;
        draw_map_npc(*zrenderer, *white, npc_marker, {row.left + 9, row.top + row.height() / 2}, 5, npc->attitude);
        char distance[24];
        std::snprintf(distance, sizeof(distance), "%.0f m", hit.meters);
        if (live) distance[0] = '\0';
        const int distance_left = (std::max)(left + 30, right - text_width(font, distance));
        draw_text(font, left + 14, text_y(row), npc->name.c_str(), ivory, distance_left - 7);
        draw_text(font, distance_left, text_y(row), distance, gold, right);
    }
    const int bottom = layout.footer_y;
    if (count > layout.rows && panel.width() >= 220) {
        char scroll[32];
        std::snprintf(scroll, sizeof(scroll), "%d / %d", npc_search.selected + 1, count);
        const int counter_left = right - text_width(font, scroll);
        draw_text(font, left, bottom, tr(live ? "Enter / Click: Show" : "Enter / Click: Route"), gold, counter_left - 8);
        draw_text(font, counter_left, bottom, scroll, ivory, right);
    } else {
        draw_text(font, left, bottom, tr(live ? "Enter / Click: Show" : "Enter / Click: Route"), gold, right);
    }
}

void draw_world_menu(zCFont* font, const WorldMenu& menu) {
    if (!font) return;
    const auto& button = menu.button;
    const auto label_y = [&](MapRect r) { return int(r.top + (r.height() - font->GetFontY()) / 2); };
    draw_map_toggle(button, worlds_open || button.contains(cursor));
    const double x = button.right - 12, y = button.top + button.height() / 2;
    if (worlds_open) draw_triangle({x, y - 3}, {x + 4, y + 2}, {x - 4, y + 2}, gold);
    else draw_triangle({x - 4, y - 2}, {x + 4, y - 2}, {x, y + 3}, gold);
    zrenderer->SetAlphaBlendFunc(zRND_ALPHA_FUNC_BLEND);
    draw_text(font, 16, label_y(button), world_map_title(), ivory, int(x) - 7);
    if (!worlds_open) return;
    draw_map_panel(menu.panel);
    for (int i = 0; i < menu.rows; ++i) {
        const auto row = menu.row(i);
        const auto id = world_list[worlds_first + i];
        zrenderer->SetAlphaBlendFunc(zRND_ALPHA_FUNC_NONE);
        if (row.contains(cursor)) fill(row, search_highlight);
        if (id == world_identity) diamond({row.left + 12, row.top + row.height() / 2}, 4, gold);
        zrenderer->SetAlphaBlendFunc(zRND_ALPHA_FUNC_BLEND);
        const auto& visit = visits::current.at(id);
        const bool disabled = unavailable_worlds.contains(id);
        const int right = int(row.right) - 10;
        const int status_left = right - text_width(font, tr("Revisit"));
        if (disabled) draw_text(font, status_left, label_y(row), tr("Revisit"), brass, right);
        draw_text(font, int(row.left) + 24, label_y(row), visit.name == "World Map" ? tr("World Map") : visit.name.c_str(),
            disabled ? brass : id == world_identity ? gold : ivory, disabled ? status_left - 6 : right);
    }
    if (menu.rows < int(world_list.size())) {
        const double step = menu.panel.height() / world_list.size();
        fill({menu.panel.right - 3, menu.panel.top + worlds_first * step, menu.panel.right,
            menu.panel.top + (worlds_first + menu.rows) * step}, brass);
    }
}

void draw_interior_button(zCFont* font, MapRect rect) {
    if (rect.width() <= 0) return;
    draw_map_toggle(rect, rect.contains(cursor));
    zrenderer->SetAlphaBlendFunc(zRND_ALPHA_FUNC_BLEND);
    const auto x = int(rect.left + 11);
    const auto y = int(rect.top + (rect.height() - (font ? font->GetFontY() : 0)) * 0.5);
    draw_text(font, x, y, tr(interior_view ? "Surface" : "Interior"), ivory, int(rect.right - 6));
}

void draw_terrain_tile(zCTexture* texture, minimap::Region region, Rgb color = untinted) {
    const auto top_left = camera.project({region.x - region.radius, -region.z - region.radius});
    const auto bottom_right = camera.project({region.x + region.radius, -region.z + region.radius});
    const auto& viewport = camera.viewport;
    // Edge tiles extend past the bounds covered by exploration fog at fit zoom.
    const auto first = camera.project({camera.bounds.left, camera.bounds.top});
    const auto last = camera.project({camera.bounds.right, camera.bounds.bottom});
    const MapRect clipped{(std::max)({top_left.x, viewport.left, first.x}),
        (std::max)({top_left.y, viewport.top, first.y}), (std::min)({bottom_right.x, viewport.right, last.x}),
        (std::min)({bottom_right.y, viewport.bottom, last.y})};
    if (clipped.width() <= 0 || clipped.height() <= 0) return;
    const auto side = bottom_right.x - top_left.x;
    const MapRect uv{(clipped.left - top_left.x) / side, (clipped.top - top_left.y) / side,
        (clipped.right - top_left.x) / side, (clipped.bottom - top_left.y) / side};
    quad(texture, clipped, uv, color);
}

void draw_surface_atlas(zCRenderer& renderer, ULONGLONG now, Rgb color) {
    const auto visible = camera.visible_world();
    const auto displayed = surface_lod.displayed(now);
    for (auto it = tiles.rbegin(); it != tiles.rend(); ++it) {
        const auto& [id, tile] = *it;
        double opacity = minimap::WorldMapLod::opacity(id.level, displayed);
        if (opacity <= 0) break; // Remaining levels are finer still.
        if (!tile.texture || !minimap::world_map_tile_overlaps(id, visible)) continue;
        if (fading(tile, now)) opacity *= minimap::hud_fade_weight(now - tile.fade_start, detail_fade_ms) / 255.0;
        const bool blend = opacity < 1;
        if (blend) {
            renderer.SetAlphaBlendSource(zRND_ALPHA_SOURCE_CONSTANT);
            renderer.SetAlphaBlendFactor(float(opacity));
            renderer.SetAlphaBlendFunc(zRND_ALPHA_FUNC_BLEND);
        }
        draw_terrain_tile(tile.texture, minimap::world_map_tile_region(id.key, id.level), color);
        if (blend) {
            renderer.SetAlphaBlendFunc(zRND_ALPHA_FUNC_NONE);
            renderer.SetAlphaBlendSource(zRND_ALPHA_SOURCE_MATERIAL);
        }
    }
}

std::optional<std::size_t> interior_tile_revision(const minimap::WorldMapInterior& plan, minimap::Region region) {
    const auto base = plan.tiles().find(minimap::hud_tile_at(region.x, region.z));
    if (base == plan.tiles().end()) return {};
    return base->second;
}

bool interior_overlay_available() {
    const auto* plan = shown_interior();
    if (!plan) return false;
    const auto& overview = previous_interior_overview ? *previous_interior_overview : interior_overview;
    if (std::ranges::any_of(overview.pages, [](const auto& entry) {
            return entry.second.texture && entry.second.has_floor;
        })) return true;
    return std::ranges::any_of(interior_tiles, [&](const auto& entry) {
        const auto& [id, tile] = entry;
        return tile.texture && interior_tile_revision(*plan, minimap::world_map_tile_region(id.key, id.level)) ==
            tile.revision;
    });
}

void draw_interior_atlas(zCRenderer& renderer) {
    const auto* plan = shown_interior();
    if (!plan) return;
    const auto& overview = previous_interior_overview ? *previous_interior_overview : interior_overview;
    renderer.SetAlphaBlendFunc(zRND_ALPHA_FUNC_BLEND);
    for (const auto& [key, page] : overview.pages) {
        if (page.texture)
            draw_terrain_tile(page.texture, minimap::world_map_tile_region(key, overview.level));
    }
    for (auto it = interior_tiles.rbegin(); it != interior_tiles.rend(); ++it) {
        const auto& [id, tile] = *it;
        if (!tile.texture) continue;
        const auto region = minimap::world_map_tile_region(id.key, id.level);
        // The overview can already show a different floor in this column.
        if (interior_tile_revision(*plan, region) == tile.revision)
            draw_terrain_tile(tile.texture, region);
    }
    renderer.SetAlphaBlendFunc(zRND_ALPHA_FUNC_NONE);
}

bool interior_overview_ready(const minimap::WorldMapInterior& plan) {
    if (plan.tiles().empty()) return true;
    return interior_overview.level && interior_overview.revisions.size() == plan.tiles().size() &&
        std::ranges::all_of(interior_overview.pages, [](const auto& entry) {
            return entry.second.texture && !entry.second.dirty;
        }) && std::ranges::all_of(plan.tiles(), [](const auto& entry) {
            const auto found = interior_overview.revisions.find(entry.first);
            return found != interior_overview.revisions.end() && found->second == entry.second;
        });
}

class AtlasView final : public zCView {
#ifdef __G1
    ULONGLONG sample_start = GetTickCount64();
    unsigned frames{};
#endif
public:
    AtlasView() : zCView(0, 0, 8192, 8192) {}

    int HandleEvent(int key) override {
        if (this != view) return 0;
        if (key == MOUSE_WHEELUP || key == MOUSE_WHEELDOWN) {
            wheel_steps = std::clamp(wheel_steps + (key == MOUSE_WHEELUP ? 1 : -1), -8, 8);
        } else if (worlds_open) {
            if (key == KEY_ESCAPE) {
                worlds_open = false;
                zinput->ResetRepeatKey(1);
            }
        } else if (pin_dialog) {
            if (key == KEY_ESCAPE) pin_dialog.reset();
            else if ((key == KEY_RETURN || key == KEY_NUMPADENTER) && hold_world_map_enter(key))
                confirm_pin_dialog();
            else if (!pin_dialog->deleting) {
                if (key == KEY_TAB) pin_dialog->description = !pin_dialog->description;
                auto& field = pin_dialog->description ? pin_dialog->draft.description : pin_dialog->draft.title;
                if (key == KEY_BACKSPACE && !field.empty()) field.pop_back();
                else type_map_key(key, [&](char c) {
                    if (field.size() < (pin_dialog->description ? map_pins::description_limit : map_pins::title_limit))
                        field.push_back(c);
                });
            }
        } else if (key == KEY_F && (GetAsyncKeyState(VK_CONTROL) < 0 && GetAsyncKeyState(VK_MENU) >= 0)) {
            pins_open = false;
            toggle_npc_search();
            zinput->ResetRepeatKey(1);
        } else if (item_search.open) {
            auto& s = item_search;
            if (key == KEY_ESCAPE) {
                s.open = false;
                zinput->ResetRepeatKey(1);
            } else if (key == KEY_BACKSPACE) {
                if (!s.text.empty()) s.text.pop_back();
                s.dirty = true;
            } else if (key == KEY_UP || key == KEY_DOWN) {
                move_item_selection(key == KEY_UP ? -1 : 1, search_layout(GetFont()).rows);
            } else if (key == KEY_RETURN || key == KEY_NUMPADENTER) {
                item_confirm = hold_world_map_enter(key);
            } else type_map_key(key, [&](char c) {
                if (s.text.size() < 64) s.text += c;
                s.dirty = true;
            }, s.page);
        } else if (npc_search.open) {
            switch (key) {
            case KEY_ESCAPE:
                toggle_npc_search();
                zinput->ResetRepeatKey(1);
                break;
            case KEY_BACKSPACE:
                if (npc_search.length) {
                    npc_search.text[--npc_search.length] = '\0';
                    npc_search.dirty = true;
                }
                break;
            case KEY_UP: npc_search.step = (std::max)(-8, npc_search.step - 1); break;
            case KEY_DOWN: npc_search.step = (std::min)(8, npc_search.step + 1); break;
            case KEY_RETURN: case KEY_NUMPADENTER:
                // This press selects a result. Its repeat must not start running.
                if (hold_world_map_enter(key)) npc_search.confirm = true;
                break;
            default: type_npc_search_key(key); break;
            }
        } else if (key == KEY_ESCAPE) {
            if (controls_open) {
                if (left_down && controls_layout(GetFont()).covers(press_origin)) press_origin = {-1, -1};
                controls_open = false;
                zinput->ResetRepeatKey(1);
            } else if (pins_open) pins_open = false;
            else close_requested = true;
        } else if (!live && destination) {
            queue_world_map_autorun(key);
        }
        return 1;
    }

    void Blit() override {
        if (this != view || parent != screen || !zrenderer || texture_renderer != zrenderer ||
                !white || renderer_surface_lost(*zrenderer) || !layout(camera, psizex, psizey)) return;
        auto& renderer = *zrenderer;
        const auto alpha = renderer.GetAlphaBlendFunc();
        const auto alpha_source = renderer.GetAlphaBlendSource();
        const auto factor = renderer.GetAlphaBlendFactor();
        const auto depth_compare = renderer.GetZBufferCompare();
        const auto depth_write = renderer.GetZBufferWriteEnabled();
        const auto fog = renderer.GetFog();
        const auto bilinear = renderer.GetBilerpFilterEnabled();
        const auto wrap = renderer.GetTextureWrapEnabled();
        renderer.SetZBufferWriteEnabled(false);
        renderer.SetZBufferCompare(zRND_ZBUFFER_CMP_ALWAYS);
        renderer.SetFog(false);
        renderer.SetBilerpFilterEnabled(true);
        renderer.SetTextureWrapEnabled(false);
        renderer.SetAlphaBlendSource(zRND_ALPHA_SOURCE_MATERIAL);
        renderer.SetAlphaBlendFactor(1.0f);
        renderer.SetAlphaBlendFunc(zRND_ALPHA_FUNC_NONE);

        fill_map_background({0, 0, double(psizex), double(psizey)});
        const auto now = GetTickCount64();
#ifdef __G1
        ++frames;
        if (now - sample_start >= 3000) {
            char message[128];
            std::snprintf(message, sizeof(message), "world-map: fps=%.1f minFrameTime=%lu timeStep=%g",
                frames * 1000.0 / (now - sample_start), ztimer->minFrameTime, ogame->timeStep);
            log_line(message);
            frames = 0;
            sample_start = now;
        }
#endif
        const auto surface_color = !enclosed_world && surface_dimming && interior_overlay_available()
            ? minimap::hud_mix_rgb(untinted, {}, surface_dimming) : untinted;
        if (live && visit_texture) draw_terrain_tile(visit_texture, visits::current.at(world_identity).region());
        if (!enclosed_world) draw_surface_atlas(renderer, now, surface_color);
        renderer.SetAlphaBlendSource(zRND_ALPHA_SOURCE_MATERIAL);
        renderer.SetAlphaBlendFactor(1.0f);
        if (interior_view) draw_interior_atlas(renderer);

        const auto& port = camera.viewport;
        renderer.SetAlphaBlendFunc(zRND_ALPHA_FUNC_BLEND);
        if (!live) draw_route();
        // A pre-plugin slot can have a baked atlas but no discoveries at all.
        // Show its terrain without manufacturing exploration or revealing NPCs.
        if (exploration_enabled() && (!live || exploration_tiles())) {
            // Feather tiles also contain opaque texels. Draw them first so their
            // vertex tint cannot replace the RGB565 background in hidden cells.
            for (const auto& [key, edge] : fog_textures)
                if (edge.ready) draw_terrain_tile(edge.texture, minimap::hud_tile_region(key), map_background);
            renderer.SetAlphaBlendFunc(zRND_ALPHA_FUNC_NONE);
            try {
                draw_exploration_fog(renderer, now);
            } catch (...) {
                fill_map_background(port);
            }
            renderer.SetAlphaBlendFunc(zRND_ALPHA_FUNC_BLEND);
        }
        for (const auto& marker : item_markers) {
            draw_item_icon(renderer, item_icons, item_search.items[marker.index].icon(), marker.pixel, 8, 1);
            if (marker.count > 1)
                draw_text(GetFont(), int(marker.pixel.x + 5), int(marker.pixel.y - 12),
                    std::to_string(marker.count), ivory, int(port.right));
        }
        for (const auto& marker : npc_markers)
            draw_map_npc(renderer, *white, npc_marker, marker.point, npc_marker_radius, marker.attitude);
        const bool show_target = show_destination_pin();
        const auto active_pin = show_target && custom_pin_art ? destination_custom_pin() : std::nullopt;
        if (show_target && !active_pin) {
            const auto point = camera.project(*destination);
            if (port.contains(point)) draw_destination_pin(point);
        }
        draw_custom_pins(active_pin);
        if (active_pin) {
            const auto tip = camera.project(*destination);
            if (port.contains(tip))
                map_pins::draw_marker(custom_pin_art, tip, map_pins::current[*active_pin].icon, custom_marker_size, true);
        }
        const auto hero = camera.project({hero_position.x, -hero_position.z});
        if (!live && camera.viewport.contains(hero)) {
            const auto heading = hero_heading.x || hero_heading.y ? hero_heading : minimap::hud_north;
            draw_arrow(hero_arrow, hero, heading, gold);
        }

        // Start the interface pass with a fixed blend state even while terrain is fading in.
        renderer.SetAlphaBlendSource(zRND_ALPHA_SOURCE_MATERIAL);
        renderer.SetAlphaBlendFactor(1.0f);
        renderer.SetAlphaBlendFunc(zRND_ALPHA_FUNC_BLEND);
        auto* font = GetFont();
        const auto search = search_layout(font);
        const auto menu = world_menu(font, search);
        draw_map_progress(font);
        const auto mode_button = interior_button(font, search);
        if (font && ram_lines[0][0] && !worlds_open && !live) {
            const int row = font->GetFontY() + 2;
            int y = int(std::ceil((std::max)(menu.button.bottom, mode_button.bottom))) + 12;
            int width = 0;
            for (const auto& line : ram_lines) width = (std::max)(width, text_width(font, line));
            fill({8, double(y - 4), double(width + 24), double(y + ram_line_count * row + 4)}, {20, 16, 12});
            for (const auto& line : ram_lines) {
                draw_text(font, 16, y, line, ivory, psizex);
                y += row;
            }
        }
        draw_interior_button(font, mode_button);
        draw_npc_search(font, search);
        draw_item_search(font, search);
        const auto indices = pins_open ? pins_in_world() : std::vector<std::size_t>{};
        const auto pins = pins_layout(font, int(indices.size()));
        const auto controls = controls_layout(font);
        if (!worlds_open && !menu.covers(cursor) && !cursor_over_map_ui(search, mode_button, pins, controls)) {
            if (const auto index = pin_at(cursor)) {
                if (!left_down && !right_down) draw_pin_tooltip(font, map_pins::current[*index]);
            } else if (const auto* marker = item_at(cursor)) {
                draw_item_tooltip(font, *marker);
            } else {
                draw_npc_tooltip(font, now);
            }
        }
        draw_controls(font, controls);
        draw_world_menu(font, menu);
        draw_pin_interface(font, pins, indices);
        if (MapRect{0, 0, double(psizex - 1), double(psizey - 1)}.contains(cursor)) {
            constexpr Point heading{-0.5, -0.8660254037844386};
            constexpr double offset = marker_size * (0.5 - minimap::arrow_tip_uv);
            draw_arrow(mouse_arrow, {cursor.x - heading.x * offset, cursor.y - heading.y * offset}, heading, untinted);
        }

        renderer.SetAlphaBlendFactor(factor);
        renderer.SetAlphaBlendSource(alpha_source);
        renderer.SetAlphaBlendFunc(alpha);
        renderer.SetBilerpFilterEnabled(bilinear);
        renderer.SetTextureWrapEnabled(wrap);
        renderer.SetFog(fog);
        renderer.SetZBufferCompare(depth_compare);
        renderer.SetZBufferWriteEnabled(depth_write);
    }
};

int native_text_width(zCFont& font, std::string_view text) {
    zSTRING line(std::string(text).c_str());
    // GetFontX returns pixels. Some font plugins only replace the view's
    // FontSize, which returns virtual coordinates instead.
    const int pixels = font.GetFontX(line);
    if (pixels > 0) return pixels;
    return (std::max)(0, view->nax(view->FontSize(line)));
}

// TTF replaces the engine's text rendering and may not expose a glyph atlas.
// Flush each line in place so later panels still cover earlier labels.
void print_map_line(int x, int y, std::string_view text, Rgb color) {
    const auto previous = view->fontColor;
    view->SetFontColor(native_color(color));
    view->Print(view->anx(x), view->any(y), zSTRING(std::string(text).c_str()));
    view->BlitText();
    view->ClrPrintwin();
    view->SetFontColor(previous);
}

void release_texture(zCTexture*& texture) {
    if (auto* old = std::exchange(texture, nullptr)) old->Release();
}

void release_fog_textures() {
    for (auto& [key, edge] : fog_textures) release_texture(edge.texture);
    fog_textures.clear();
    prepared_fog.reset();
}

void prepare_fog_textures(MapRect visible, std::uint64_t now) {
    const auto* tiles = exploration_tiles();
    if (!exploration_enabled() || !tiles) {
        release_fog_textures();
        return;
    }

    const FogView next{minimap::hud_tile_at(visible.left, -visible.bottom),
        minimap::hud_tile_at(visible.right, -visible.top), exploration_revision(),
        exploration_fades().empty() ? 0 : now};
    if (prepared_fog == next) return;
    const auto in_view = [&](TileKey key) {
        return key.x >= next.first.x && key.x <= next.last.x && key.z >= next.first.z && key.z <= next.last.z;
    };
    for (auto it = fog_textures.begin(); it != fog_textures.end();) {
        if (in_view(it->first) && tiles->contains(it->first)) {
            ++it;
        } else {
            release_texture(it->second.texture);
            it = fog_textures.erase(it);
        }
    }

    constexpr int side = 64;
    constexpr int cell = side / minimap::exploration_cells_per_tile;
    int uploads_left = 8;
    bool complete = true;
    for (auto it = tiles->lower_bound({next.first.x, (std::numeric_limits<int>::min)()});
            it != tiles->end() && it->first.x <= next.last.x; ++it) {
        const auto key = it->first;
        if (!in_view(key)) continue;
        const auto fog = exploration_fog_tile(key, now);
        auto edge = fog_textures.find(key);
        if (edge != fog_textures.end() && edge->second.fog == fog) {
            edge->second.ready = edge->second.texture != nullptr;
            continue;
        }
        if (!fog.has_feather()) {
            if (edge != fog_textures.end()) {
                release_texture(edge->second.texture);
                fog_textures.erase(edge);
            }
            continue;
        }
        if (!uploads_left) {
            if (edge != fog_textures.end()) edge->second.ready = false;
            complete = false;
            continue;
        }
        --uploads_left;
        std::array<std::uint32_t, side * side> pixels;
        for (int y = 0; y < side; ++y) {
            for (int x = 0; x < side; ++x) {
                const int column = x / cell, row = y / cell;
                // Keep the opaque side of the border opaque through bilinear texture filtering.
                const auto alpha = fog.at(column, row) == 255 ? 255 :
                    fog.feather(column, row, (x % cell + 0.5) / cell, (y % cell + 0.5) / cell);
                // Tint the white opacity mask at draw time to avoid quantizing RGB to four bits.
                pixels[y * side + x] = (alpha << 24) | 0x00ffffffu;
            }
        }
        auto& target = fog_textures[key];
        target.fog = fog;
        target.texture = upload_world_map_argb(pixels, side, std::exchange(target.texture, nullptr));
        target.ready = target.texture != nullptr;
    }
    if (complete) prepared_fog = next;
    else prepared_fog.reset();
}

void release_overview_textures(InteriorOverview& overview) {
    for (auto& [key, page] : overview.pages) {
        release_texture(page.texture);
        page.next_upload = 0;
        page.dirty = true;
    }
}

void clear_interior_tiles() {
    for (auto& [key, tile] : interior_tiles) release_texture(tile.texture);
    interior_tiles.clear();
    release_overview_textures(interior_overview);
    interior_overview = {};
    if (previous_interior_overview) release_overview_textures(*previous_interior_overview);
    previous_interior_overview.reset();
}

void release_route_textures() {
    route_projection.reset();
    for (auto& [key, texture] : route_textures) release_texture(texture);
    route_textures.clear();
}

void prepare_route_textures(ULONGLONG now) {
    if (route_line.size() < 2) return;
    const auto projection = route_projection_key();
    if (route_projection == projection || now < route_retry_upload) return;

    constexpr auto tile_area = route_tile_side * route_tile_side;
    std::map<TileKey, std::array<minimap::RouteCoverage, tile_area>> coverage;
    const auto add = [&](int x, int y, minimap::RouteCoverage sample) {
        const TileKey key{x / route_tile_side, y / route_tile_side};
        auto& pixel = coverage[key][(y % route_tile_side) * route_tile_side + x % route_tile_side];
        pixel.outline |= sample.outline;
        pixel.core |= sample.core;
    };
    for_display_route_segment([&](Point from, Point to) {
        minimap::rasterize_route_segment(camera.project(from), camera.project(to), camera.viewport, add);
    });

    for (auto it = route_textures.begin(); it != route_textures.end();) {
        if (coverage.contains(it->first)) {
            ++it;
        } else {
            release_texture(it->second);
            it = route_textures.erase(it);
        }
    }
    std::array<std::uint32_t, tile_area> pixels;
    for (const auto& [key, tile] : coverage) {
        std::transform(tile.begin(), tile.end(), pixels.begin(),
            [](auto pixel) { return minimap::route_coverage_argb(pixel, minimap::route_shadow, minimap::route_gold); });
        auto& texture = route_textures[key];
        texture = upload_world_map_argb(pixels, route_tile_side, std::exchange(texture, nullptr));
        if (!texture) {
            release_route_textures();
            route_retry_upload = now + 1000;
            return;
        }
    }
    route_projection = projection;
}

void release_textures() {
    release_texture(visit_texture);
    release_map_npc_portrait_texture();
    release_texture(white);
    release_texture(background_texture);
    release_texture(npc_marker);
    release_texture(search_icon);
    release_texture(item_icons);
    release_texture(hero_arrow);
    release_texture(mouse_arrow);
    release_texture(destination_pin);
    release_texture(custom_pin_art);
    release_route_textures();
    release_fog_textures();
    route_retry_upload = 0;
    for (auto& [key, tile] : tiles) {
        release_texture(tile.texture);
        tile.retry_upload = 0;
        tile.fade_start = 0;
    }
    for (auto& [key, tile] : interior_tiles) {
        release_texture(tile.texture);
        tile.retry_upload = 0;
    }
    release_overview_textures(interior_overview);
    if (previous_interior_overview) release_overview_textures(*previous_interior_overview);
    texture_renderer = nullptr;
}

zCTexture* upload_search_icon() {
    constexpr int side = 64;
    constexpr double samples_per_pixel = double(side) / search_icon_size;
    constexpr auto color = (std::uint32_t(search_icon_color.r) << 16) |
        (std::uint32_t(search_icon_color.g) << 8) | std::uint32_t(search_icon_color.b);
    std::array<std::uint32_t, side * side> pixels;
    for (int y = 0; y < side; ++y) {
        for (int x = 0; x < side; ++x) {
            const double px = (x + 0.5) / samples_per_pixel;
            const double py = (y + 0.5) / samples_per_pixel;
            const double lens = std::abs(std::hypot(px - 6, py - 6) - 4.1);
            // Distance to the diagonal handle, with rounded ends.
            const double handle_point = std::clamp((px + py) / 2, 9.0, 13.5);
            const double handle = std::hypot(px - handle_point, py - handle_point);
            const double distance = (std::min)(lens, handle);
            const double opacity = std::clamp(0.5 + (0.95 - distance) * samples_per_pixel, 0.0, 1.0);
            pixels[y * side + x] = (std::uint32_t(opacity * 255 + 0.5) << 24) | color;
        }
    }
    return upload_world_map_argb(pixels, side);
}

void upload_map_art() {
    npc_marker = upload_map_npc_marker();
    search_icon = upload_search_icon();
    item_icons = upload_item_icons();
    custom_pin_art = map_pins::upload_art();
    constexpr int arrow_side = minimap::arrow_texture_size;
    std::array<std::uint32_t, arrow_side * arrow_side> arrow;
    const auto upload_arrow = [&](bool white_faces) {
        for (int y = 0; y < arrow_side; ++y)
            for (int x = 0; x < arrow_side; ++x)
                arrow[y * arrow_side + x] = minimap::arrow_texture_pixel(x, y, arrow_side, marker_size, white_faces);
        return upload_world_map_argb(arrow, arrow_side);
    };
    hero_arrow = upload_arrow(false);
    mouse_arrow = upload_arrow(true);

    constexpr int pin_side = minimap::destination_pin_texture_size;
    std::array<std::uint32_t, pin_side * pin_side> pin;
    for (int y = 0; y < pin_side; ++y)
        for (int x = 0; x < pin_side; ++x)
            pin[y * pin_side + x] = minimap::destination_pin_texture_pixel(x, y);
    destination_pin = upload_world_map_argb(pin, pin_side);
}

bool upload_interior_overview(InteriorOverview& overview, ULONGLONG now, MapRect visible) {
    InteriorOverviewPage* next = nullptr;
    bool within_view = false;
    for (auto& [key, page] : overview.pages) {
        if (!page.dirty || now < page.next_upload) continue;
        const bool visible_page = minimap::world_map_tile_overlaps({overview.level, key}, visible);
        if (!next || (visible_page && !within_view)) {
            next = &page;
            within_view = visible_page;
        }
    }
    if (!next) return false;
    auto* texture = upload_world_map_argb(next->pixels, minimap::interior_overview_page_pixels, nullptr, true);
    if (texture) {
        release_texture(next->texture);
        next->texture = texture;
        next->dirty = false;
        next->has_floor = std::ranges::any_of(next->pixels, [](std::uint32_t pixel) { return pixel != 0; });
    }
    // Coalesce updates while more patches are still being added to a page.
    next->next_upload = now + (texture ? 120 : 1000);
    return true;
}

bool prepare_interior_textures(ULONGLONG now, MapRect visible) {
    const auto* plan = shown_interior();
    if (!plan) return false;
    if (previous_interior_overview) {
        if (interior_overview_ready(*plan)) {
            release_overview_textures(*previous_interior_overview);
            previous_interior_overview.reset();
        } else if (upload_interior_overview(*previous_interior_overview, now, visible)) {
            return true;
        }
    }
    if (upload_interior_overview(interior_overview, now, visible)) return true;
    InteriorTile* next = nullptr;
    for (auto& [id, tile] : interior_tiles) {
        if (!minimap::world_map_tile_overlaps(id, visible)) continue;
        tile.last_seen = frame;
        if (!next && !tile.pixels.empty() && !tile.texture && now >= tile.retry_upload &&
                interior_tile_revision(*plan, minimap::world_map_tile_region(id.key, id.level)) == tile.revision)
            next = &tile;
    }
    if (!next) return false;
    next->texture = upload_world_map_argb(next->pixels, atlas_tile_pixels, nullptr, true);
    if (!next->texture) next->retry_upload = now + 1000;
    return true;
}

bool prepare_textures() {
    const bool surface_lost = renderer_surface_lost(*zrenderer);
    if (texture_renderer != zrenderer || surface_lost) release_textures();
    if (surface_lost) return true;
    texture_renderer = zrenderer;
    if (!white) {
        std::array<minimap::Rgb, 32 * 32> pixels;
        pixels.fill(untinted);
        white = upload_world_map_rgb(pixels.data(), 32);
        if (!white) return false;
        pixels.fill(map_background);
        background_texture = upload_world_map_rgb(pixels.data(), 32, white);
        // Surface tiles use the same validated format as the white texture.
        const auto surface_format = white->GetTextureInfo().texFormat;
        log_line(surface_format == zRND_TEX_FORMAT_ARGB_8888
            ? "world-map: surface tile format ARGB8888 (32-bit)"
            : "world-map: surface tile format RGB565 (16-bit)");
        upload_map_art();
    }
    ++frame;
    const auto now = GetTickCount64();
    if (interior_view) refresh_interior_route(now);
    if (!live) prepare_route_textures(now);
    if (live && !visit_texture) {
        const auto& preview = visits::current.at(world_identity).preview;
        if (!preview.empty()) visit_texture = upload_world_map_rgb(preview.data(), atlas_tile_pixels, white);
    }
    const auto visible = camera.visible_world();
    try {
        prepare_fog_textures(visible, now);
    } catch (...) {
        release_fog_textures();
    }
    if (enclosed_world) {
        prepare_interior_textures(now, visible);
        return true;
    }
    // Both layers may be loading. Give each a chance while keeping the
    // existing limit of one terrain texture upload per frame.
    const bool interior_first = interior_view && frame % 2 != 0;
    if (interior_first && prepare_interior_textures(now, visible)) return true;
    const int baseline = baseline_level(surface_lod.target);
    auto next = tiles.end();
    const Point hero{hero_position.x, -hero_position.z};
    const auto focus = !live && visible.contains(hero) ? hero : camera.center;
    const auto upload_priority = [&](AtlasKey id) {
        const int priority = id.level == baseline ? 0 : id.level == overview_level ? 1 : 2;
        return std::pair{priority, minimap::tile_distance_squared(id, focus)};
    };
    for (auto it = tiles.begin(); it != tiles.end(); ++it) {
        const auto& [id, tile] = *it;
        if (id.level < surface_lod.target) continue;
        if (!minimap::world_map_tile_overlaps(id, visible)) continue;
        it->second.last_seen = frame;
        if (!tile.texture && now >= tile.retry_upload &&
                (next == tiles.end() || upload_priority(id) < upload_priority(next->first))) next = it;
    }
    if (next != tiles.end()) {
        auto& [id, tile] = *next;
        tile.texture = upload_world_map_rgb(tile.pixels->data(), atlas_tile_pixels, white);
        if (!tile.texture) {
            tile.retry_upload = now + 1000;
        } else if (animations_enabled) {
            // Start when the tile actually reaches the screen, even for the first
            // base layer without an ancestor. Sharper layers blend over it.
            tile.fade_start = GetTickCount64();
        }
    } else if (interior_view && !interior_first) {
        prepare_interior_textures(now, visible);
    }
    return true;
}

std::string_view world_file_basename(const oCWorld& world) {
    const auto* name = world.worldName.ToChar();
    if (!name || !*name) name = world.worldFilename.ToChar();
    std::string_view filename = name ? name : "";
    if (const auto slash = filename.find_last_of("/\\"); slash != std::string_view::npos)
        filename.remove_prefix(slash + 1);
    return filename;
}

std::uint64_t pin_world_identity(std::string_view filename) {
    if (const auto dot = filename.find_last_of('.'); dot != std::string_view::npos)
        filename = filename.substr(0, dot);
    // World files may use a different suffix or casing after loading a save.
    TileFingerprint hash;
    for (const auto character : filename)
        hash.add(character >= 'A' && character <= 'Z' ? character - 'A' + 'a' : static_cast<unsigned char>(character));
    if (zoptions) {
        const auto profile = zoptions->ParmValue(zSTRING("GAME"));
        hash.add_text<char>(profile.ToChar() ? profile.ToChar() : "");
    }
    return hash.value;
}

bool invisible_ocean_helper(const zCMaterial& material) {
    // MODIALPHA barriers can span hundreds of metres offshore. Check the
    // mounted asset so visible replacements still contribute to the coast.
    const auto texture = material.texture ? compiled_world_texture_name(*material.texture) : std::string{};
    const auto name = compiled_texture_name(material.GetName().ToChar());
    if (!texture.starts_with("MODIALPHA") && !name.starts_with("MODIALPHA")) return false;
    return read_compiled_world_texture(texture.empty() ? name : texture, nullptr,
        minimap::Texture::max_mip_side).fully_transparent();
}

WorldGeometry surface_extent(const zCBspTree& tree, WorldGeometry full) {
    if (tree.bspTreeMode == zBSP_MODE_INDOOR || full.span() <= 20000 ||
            !tree.treePolyList || !tree.leafList || tree.numLeafs <= 0) return full;
    OceanCrop survey(full);
    const auto point = [](const zVEC3& v) { return Vec3{v[0], v[1], v[2]}; };
    // A coastal polygon can occur in hundreds of BSP leaves. Charge the
    // raster budget once per face, without reordering the engine's array.
    if (tree.numPolys <= 0) return full;
    std::vector<const zCPolygon*> faces(tree.treePolyList, tree.treePolyList + tree.numPolys);
    std::ranges::sort(faces);
    faces.erase(std::unique(faces.begin(), faces.end()), faces.end());
    std::map<const zCMaterial*, bool> invisible;
    int skipped = 0;
    for (bool water : {true, false}) {
        for (const auto* poly : faces) {
            if (!poly || poly->flags.portalPoly || poly->flags.ghostOccluder) continue;
            if (water != (poly->material && poly->material->matGroup == zMAT_GROUP_WATER)) continue;
            if (!water && poly->material) {
                auto [it, inserted] = invisible.try_emplace(poly->material, false);
                if (inserted) it->second = sun_blocker(poly->material) || invisible_ocean_helper(*poly->material);
                if (it->second) {
                    ++skipped;
                    continue;
                }
            }
            if (poly->polyNumVert < 3) continue;
            if (!poly->vertex || poly->polyNumVert > zMAX_POLY_VERTS ||
                    !poly->vertex[0] || !poly->vertex[1]) {
                log_line("world-map: ocean crop skipped: invalid BSP face");
                return full;
            }
            const auto first = point(poly->vertex[0]->position);
            auto previous = point(poly->vertex[1]->position);
            for (int k = 2; k < poly->polyNumVert; ++k) {
                if (!poly->vertex[k]) return full;
                const auto p = point(poly->vertex[k]->position);
                if (!(water ? survey.add_water(first, previous, p) : survey.add_land(first, previous, p))) {
                    log_line("world-map: ocean crop skipped: invalid geometry or raster budget exhausted");
                    return full;
                }
                previous = p;
            }
        }
        if (!survey.substantial_water()) {
            log_line("world-map: ocean crop skipped: insufficient water coverage");
            return full;
        }
    }
    if (skipped) {
        char message[96];
        std::snprintf(message, sizeof(message), "world-map: ocean crop ignored %d invisible helper faces", skipped);
        log_line(message);
    }
    if (!survey.has_land()) {
        log_line("world-map: ocean crop skipped: no exposed land");
        return full;
    }
    // Keep static scenery such as offshore piers, without letting moving NPCs
    // or the player change the atlas projection between loads.
    for (int i = 0; i < tree.numLeafs; ++i) {
        const auto& objects = tree.leafList[i].leafVobList;
        for (int j = 0; j < objects.GetNumInList(); ++j) {
            const auto* vob = objects[j];
            if (!vob || !vob->staticVob || !vob->showVisual || !vob->visual) continue;
            const auto& box = vob->bbox3D;
            survey.include({box.mins[0], box.maxs[1], box.mins[2]});
            survey.include({box.maxs[0], box.maxs[1], box.mins[2]});
            survey.include({box.mins[0], box.maxs[1], box.maxs[2]});
            survey.include(point(box.maxs));
        }
    }
    const auto cropped = survey.result();
    if (cropped.low.x == full.low.x && cropped.high.x == full.high.x &&
            cropped.low.z == full.low.z && cropped.high.z == full.high.z)
        log_line("world-map: ocean crop skipped: no open edge with enough clearance");
    return cropped;
}

bool init_world(oCWorld& world) {
    if (!world.bspTree.bspRoot) return false;
    const auto& box = world.bspTree.bspRoot->bbox3D;
    const WorldGeometry full{0, 0, {box.mins[0], box.mins[1], box.mins[2]},
        {box.maxs[0], box.maxs[1], box.maxs[2]}};
    if (!full.valid()) return false;
    const auto geometry = surface_extent(world.bspTree, full);
    camera = {};
    camera.bounds = geometry.bounds();
    world_bounds = camera.bounds;
    enclosed_world = world.bspTree.bspTreeMode == zBSP_MODE_INDOOR;
    overview_level = cropped_level(full, geometry);
    WorldMapCamera opening;
    opening.bounds = world_bounds;
    opening.viewport = screen && screen->psizex >= 160 && screen->psizey >= 140 ?
        MapRect{0, 0, double(screen->psizex), double(screen->psizey)} : MapRect{0, 0, 1920, 1080};
    opening.start_at({}, overview_level);
    pyramid = minimap::WorldMapPyramid::for_opening_scale(world_bounds, overview_level,
        enclosed_world ? 0.0 : opening.scale());
    if (geometry.low.x != full.low.x || geometry.high.x != full.high.x ||
            geometry.low.z != full.low.z || geometry.high.z != full.high.z) {
        char message[160];
        std::snprintf(message, sizeof(message), "world-map: ocean crop %.0fx%.0f -> %.0fx%.0f m, atlas %d -> %d tiles at base depth",
            full.bounds().width() / 100, full.bounds().height() / 100,
            camera.bounds.width() / 100, camera.bounds.height() / 100,
            minimap::WorldMapPyramid(full.bounds(), full.level()).tile_count(),
            minimap::WorldMapPyramid(world_bounds, overview_level).tile_count());
        log_line(message);
    }
    world_top = box.maxs[1] + 150;
    world_bottom = box.mins[1] - 150;
    auto filename = world_file_basename(world);
    world_identity = pin_world_identity(filename);
    if (filename.size() >= 4) {
        const auto* suffix = filename.data() + filename.size() - 4;
        if (_strnicmp(suffix, ".zen", 4) == 0 || _strnicmp(suffix, ".sav", 4) == 0) filename.remove_suffix(4);
    }
    world_map_suffix.clear();
    if (!filename.empty()) {
        world_map_suffix += ": ";
        world_map_suffix += filename;
    }
    auto& visit = visits::current[world_identity];
    if (visit.bounds.left != world_bounds.left || visit.bounds.right != world_bounds.right ||
            visit.bounds.top != world_bounds.top || visit.bounds.bottom != world_bounds.bottom) visit = {};
    visit.name = filename.empty() ? "World Map" : std::string(filename);
    char summary[192];
    std::snprintf(summary, sizeof(summary), "world-map: %.80s atlas tiles=%d extraLevels=%d openingPxPerTexel=%.2f",
        visit.name.c_str(), pyramid->tile_count(), pyramid->extra_levels(),
        opening.scale() * minimap::world_map_tile_side(pyramid->finest_level()) / atlas_tile_pixels);
    log_line(summary);
    visit.bounds = world_bounds;
    if (visit.level != overview_level || visit.extra_levels != pyramid->extra_levels()) visit.revision = 0;
    visit.level = overview_level;
    visit.extra_levels = pyramid->extra_levels();
    world_ready = true;
    return true;
}

void reset_browser_tiles() noexcept {
    discard_visited_atlas();
    visit_busy = false;
    visit_preview_only = false;
    visit_slots.clear();
    visit_order.clear();
    release_texture(visit_texture);
    clear_world_map_tiles();
    release_fog_textures();
}

void restore_live_map() noexcept {
    if (!live) return;
    reset_browser_tiles();
    world_identity = live->id;
    camera = live->camera;
    pyramid = live->pyramid;
    overview_level = pyramid->overview_level;
    world_bounds = visits::current.contains(world_identity) ? visits::current.at(world_identity).bounds : camera.bounds;
    enclosed_world = live->enclosed;
    interior_view = live->interior;
    world_map_suffix = std::move(live->title);
    live.reset();
    browse_exploration({});
}

void select_world(std::uint64_t id) {
    if (unavailable_worlds.contains(id)) {
        worlds_open = true;
        return;
    }
    if (id == world_identity) return;
    item_search.open = false;
    item_markers.clear();
    npc_search = {};
    hovered_npc.reset();
    npc_markers.clear();
    pins_first = 0;
    first_click.reset();
    if (live && id == live->id) {
        restore_live_map();
        return;
    }
    if (!live) live.emplace(LiveMap{world_identity, camera, *pyramid, enclosed_world, interior_view, world_map_suffix});
    reset_browser_tiles();
    const auto& visit = visits::current.at(id);
    world_identity = id;
    world_map_suffix = ": " + visit.name;
    enclosed_world = interior_view = false;
    camera.bounds = world_bounds = visit.bounds;
    overview_level = visit.level;
    pyramid.emplace(world_bounds, overview_level, visit.extra_levels);
    camera.start_at(visit.center, overview_level);
    if (visit.preview.empty() && visit.npcs.empty()) {
        camera.zoom = 1;
        camera.constrain();
    }
    browse_exploration(id);
    if (visit.revision) {
        visit_order = pyramid->archive_order();
        for (std::size_t i = 0; i < visit_order.size(); ++i) visit_slots.emplace(visit_order[i], i);
        open_visited_atlas(id, visit.revision, visit_order.size());
        visit_busy = true;
    }
}

void stream_visited_map() {
    if (visit_busy) {
        auto result = take_visited_result();
        if (!result) return;
        visit_busy = false;
        if (!result->ok) {
            visit_slots.clear();
            if (visits::current.at(world_identity).preview.empty()) {
                unavailable_worlds.insert(world_identity);
                select_world(live->id);
                worlds_open = true;
                log_line("world-map: missing visited atlas; revisit required");
                return;
            }
            visit_preview_only = result->operation != AtlasDiskOperation::read_detail;
            log_line("world-map: visited atlas unavailable, using saved preview");
        }
        for (auto& [slot, pixels] : result->tiles) {
            const auto& id = visit_order.at(slot);
            set_world_map_tile(id.level, {id.key, std::move(pixels)});
        }
        for (auto& [id, pixels] : result->details) {
            if (pixels) set_world_map_tile(id.level, {id.key, std::move(pixels)});
            else skip_world_map_detail(id);
        }
    }
    if (visit_slots.empty() && !visit_preview_only) return;
    auto request = world_map_tile_request({});
    if (!request) return;
    std::ranges::stable_sort(request->keys, {}, [&](TileKey key) {
        return std::abs(key.x - request->nearest.x) + std::abs(key.z - request->nearest.z);
    });
    if (request->level < pyramid->finest_level()) {
        std::vector<AtlasKey> details;
        for (const auto key : request->keys) {
            details.push_back({request->level, key});
            if (details.size() == 8) break;
        }
        read_visited_details(std::move(details));
        visit_busy = true;
        return;
    }
    std::vector<std::size_t> slots;
    for (const auto key : request->keys) {
        const auto it = visit_slots.find({request->level, key});
        if (it != visit_slots.end()) slots.push_back(it->second);
        if (slots.size() == 4) break;
    }
    if (!slots.empty()) {
        read_visited_tiles(std::move(slots));
        visit_busy = true;
    }
}
}

namespace {
std::optional<WorldGeometry> mounted_geometry(const std::string& filename) {
    const auto dll = GetModuleHandleW(L"Vdfs32g.dll");
    if (!dll) return {};
    using Open = int (__cdecl*)(const char*, int);
    using HandleOp = int (__cdecl*)(int);
    using Seek = int (__cdecl*)(int, int);
    using Read = int (__cdecl*)(int, void*, int);
    const auto open = reinterpret_cast<Open>(GetProcAddress(dll, "vdf_fopen"));
    const auto close = reinterpret_cast<HandleOp>(GetProcAddress(dll, "vdf_fclose"));
    const auto size = reinterpret_cast<HandleOp>(GetProcAddress(dll, "vdf_ffilesize"));
    const auto seek = reinterpret_cast<Seek>(GetProcAddress(dll, "vdf_fseek"));
    const auto read = reinterpret_cast<Read>(GetProcAddress(dll, "vdf_fread"));
    if (!open || !close || !size || !seek || !read) return {};
    const int handle = open(filename.c_str(), 1 | 2 | (zFILE_VDFS::s_physical_first ? 4 : 0));
    if (handle == -1) return {};
    struct File { int handle; HandleOp close; ~File() { close(handle); } } file{handle, close};
    return read_world_geometry(size(handle), [&](int offset, void* data, int length) {
        seek(handle, offset);
        return read(handle, data, length) == length;
    });
}
}

void visits::import_save_worlds(const std::filesystem::path& directory) {
    // Only the loaded slot establishes membership. Cached terrain may be shared
    // between characters, but never contributes a world name, pin or NPC.
    Registry loaded;
    for (const auto& entry : std::filesystem::directory_iterator(directory)) {
        const auto& path = entry.path();
        if (_wcsicmp(path.extension().c_str(), L".sav") || !entry.is_regular_file()) continue;
        std::ifstream input(path, std::ios::binary);
        std::array<char, 512> bytes{};
        input.read(bytes.data(), bytes.size());
        if (!is_world_save({bytes.data(), std::size_t(input.gcount())})) continue;
        const auto name = path.stem().string();
        const auto id = pin_world_identity(name + ".SAV");
        auto& visit = loaded[id];
        if (auto old = pending.extract(id); !old.empty()) visit = std::move(old.mapped());
        visit.name = name;
        if (!visit.revision && visit.preview.empty()) {
            if (const auto geometry = mounted_geometry(name + ".ZEN")) {
                visit.bounds = geometry->bounds();
                visit.level = geometry->level();
                visit.extra_levels = 0;
                visit.center = center_of(visit.bounds);
                const minimap::WorldMapPyramid plan(visit.bounds, visit.level);
                visit.revision = geometry->revision(zFILE_VDFS::s_physical_first != 0, plan.archive_order());
            }
        }
        if (loaded.size() == max_worlds) break;
    }
    pending = std::move(loaded);
}

zCTexture* map_pins::upload_art() {
    static_assert(pin_art::plate == icon_count + 3 && route_icon == pin_art::plate + 1);
    constexpr int size = pin_art::side * pin_art::side;
    static_assert([] {
        int pixels{};
        for (const auto& run : pin_art::data) pixels += run.count;
        return pixels == size;
    }());
    const std::unique_ptr<std::uint32_t[]> pixels(new (std::nothrow) std::uint32_t[size]);
    if (!pixels) return nullptr;
    auto* out = pixels.get();
    for (const auto& run : pin_art::data)
        out = std::fill_n(out, run.count, run.argb);
    return upload_world_map_argb({pixels.get(), size}, pin_art::side);
}

static void draw_pin_sprite(zCTexture* art, Point center, int icon, Rgb color, double size,
        minimap::HudRotation rotation = {}) {
    if (!art) return;
    constexpr int columns = pin_art::side / pin_art::stride;
    constexpr double cell_uv = double(pin_art::cell) / pin_art::side;
    const double u = double((icon % columns) * pin_art::stride + pin_art::gutter) / pin_art::side;
    const double v = double((icon / columns) * pin_art::stride + pin_art::gutter) / pin_art::side;
    constexpr Point corners[]{{0, 0}, {1, 0}, {1, 1}, {0, 1}};
    std::array<zTRndSimpleVertex, 4> vertices;
    for (std::size_t i = 0; i < vertices.size(); ++i) {
        const auto corner = corners[i];
        const auto offset = rotation.to_screen({(corner.x - 0.5) * size, (corner.y - 0.5) * size});
        vertices[i] = vertex({center.x + offset.x, center.y + offset.y},
            {u + corner.x * cell_uv, v + corner.y * cell_uv}, color);
    }
    zrenderer->DrawPolySimple(art, vertices.data(), int(vertices.size()));
}

void map_pins::draw_icon(zCTexture* art, Point center, int icon, Rgb color, double size) {
    draw_pin_sprite(art, center, icon, color, size);
}

void map_pins::draw_marker(zCTexture* art, Point tip, int icon, double size,
        bool active, minimap::HudRotation rotation) {
    const auto plate_center = rotation.to_screen({0, -size * (15.0 / 32)});
    const auto icon_center = rotation.to_screen({0, -size * (18.0 / 32)});
    draw_pin_sprite(art, {tip.x + plate_center.x, tip.y + plate_center.y},
        active ? pin_art::active_plate : pin_art::plate, untinted, size, rotation);
    draw_icon(art, {tip.x + icon_center.x, tip.y + icon_center.y}, icon, ivory, size * (20.0 / 32));
}

void set_world_map_key(int key) noexcept { toggle_key = key; }
void set_world_map_animations(bool enabled) noexcept { animations_enabled = enabled; }

void set_world_map_surface_dimming(unsigned weight) noexcept { surface_dimming = weight; }

void count_atlas_pixels(RamTiles& result) {
    for (const auto& [key, tile] : tiles) result.add(tile.pixels);
    for (const auto& [key, tile] : interior_tiles) result.bytes += tile.pixels.capacity() * sizeof(std::uint32_t);
    const auto count_pages = [&](const InteriorOverview& overview) {
        for (const auto& [key, page] : overview.pages) result.bytes += page.pixels.capacity() * sizeof(std::uint32_t);
    };
    count_pages(interior_overview);
    if (previous_interior_overview) count_pages(*previous_interior_overview);
}

bool world_map_is_open() noexcept { return view != nullptr; }
bool browsing_world() noexcept { return live.has_value(); }
bool world_map_shows_interior() noexcept { return interior_view; }

WorldMapNavigation world_map_navigation() noexcept {
    WorldMapNavigation navigation{destination, {}, {}, route_revision,
        npc_destination ? std::optional<MapNpcId>{npc_destination->id} : std::nullopt, destination_custom_pin()};
    if (!destination || route_progress.next >= route.points.size()) return navigation;
    const auto index = route_progress.next;
    const auto [next, head] = minimap::route_line_position(route_line, route_waypoint_samples[index - 1],
        route_waypoint_samples[index], route_progress.fraction);
    navigation.route_head = head;
    navigation.remaining = std::span{route_line}.subspan(next);
    return navigation;
}

bool prepare_world_map(oCWorld& world) {
    return toggle_key && (world_ready || init_world(world));
}

void close_world_map() noexcept {
    restore_live_map();
    worlds_open = false;
    world_list.clear();
    auto* panel = std::exchange(view, nullptr);
    if (panel && parent == screen) {
        panel->SetEnableHandleEvent(0);
        parent->RemoveItem(panel);
        delete panel;
    }
    parent = nullptr;
    if (auto* game = std::exchange(paused_game, nullptr); game && game == ogame) {
#ifdef __G1
        if (!game->IsOnPause() && game->timeStep == 0) game->timeStep = previous_time_step;
#else
        if (game->IsOnPause()) game->Unpause();
#endif
        if (screen) game->SetShowPlayerStatus(previous_status_visibility);
    }
    if (panel) toggle_held = true;
    close_requested = false;
    wheel_steps = 0;
    first_click.reset();
    item_search.open = item_confirm = false;
    item_markers.clear();
    npc_search = {};
    controls_open = false;
    npc_markers.clear();
    pins_open = false;
    pins_first = 0;
    pin_dialog.reset();
    hovered_npc.reset();
    if (interior_view) show_interior(false);
    release_route_textures();
}

void reset_world_map() noexcept {
    reset_world_map_autorun();
    close_world_map();
    unavailable_worlds.clear();
    if (world_ready && visits::current.contains(world_identity)) {
        try { visits::snapshot(visits::current.at(world_identity), map_npcs(), map_npc_portrait_key); }
        catch (...) { log_line("world-map: could not remember NPCs"); }
    }
    release_textures();
    tiles.clear();
    clear_interior_tiles();
    unavailable_detail.clear();
    pyramid.reset();
    bake_percent = -1;
    world_map_suffix.clear();
    destination.reset();
    destination_floor.reset();
    interior_camera.reset();
    interior_epoch = 0;
    npc_destination.reset();
    for (auto& pin : map_pins::current)
        if (pin.npc) pin.npc->session.reset();
    reset_map_npcs();
    item_search = {};
    item_target.reset();
    next_item_scan = 0;
    reset_map_npc_portraits();
    set_world_map_autorun_input_enabled(false);
    route = {};
    route_line.clear();
    route_waypoint_samples.clear();
    ++route_revision;
    route_progress = {};
    next_route_search = 0;
    world_ready = camera_started = destination_loaded = pin_save_failed = enclosed_world = false;
    show_npc_markers = false;
}

const minimap::WorldMapPyramid& world_map_pyramid() noexcept { return *pyramid; }
std::optional<minimap::MapRect> world_map_visible_area() noexcept {
    if (!view || live) return {};
    return camera.visible_world();
}

std::uint64_t world_map_identity() noexcept { return world_identity; }
std::uint64_t world_map_identity_for(const oCWorld& world) { return pin_world_identity(world_file_basename(world)); }
void set_world_map_progress(int percent) noexcept { bake_percent = percent; }

void clear_world_map_tiles() noexcept {
    for (auto& [id, tile] : tiles) release_texture(tile.texture);
    tiles.clear();
    unavailable_detail.clear();
}

bool update_world_map(oCWorld& world, Vec3 position, Vec3 heading) {
    const auto epoch = world_map_interior_epoch();
    const bool interior_changed = interior_epoch != epoch;
    if (interior_changed) {
        interior_epoch = epoch;
        interior_camera.reset();
        clear_interior_tiles();
        if (interior_view && !enclosed_world && !world_map_interior_plan()) show_interior(false);
    }
    bool roster_changed = !view && !ogame->IsOnPause() && refresh_map_npcs(world, *player);
    const bool autorun = take_world_map_autorun_request() && !live && !worlds_open && !npc_search.open &&
        !item_search.open && !pin_dialog;
    const bool pressed = toggle_key && zinput && focused() && zinput->KeyPressed(toggle_key);
    const bool was_pressed = std::exchange(toggle_held, pressed);
    const bool toggle = pressed && !was_pressed && !(toggle_key == KEY_F7 && debug_shortcut_held);
#ifdef __G1
    const bool map_time_active = view && !ogame->IsOnPause() && ogame->timeStep == 0;
#else
    const bool map_time_active = view && ogame->IsOnPause();
#endif
    if (view && (close_requested || !can_open_map() || parent != screen || paused_game != ogame ||
            !map_time_active || (toggle && !autorun && !npc_search.open && !item_search.open && !pin_dialog) || !toggle_key)) {
        close_world_map();
        return false;
    }
    const bool opening = !view;
    if (opening) {
        const bool playing = !ogame->IsOnPause() && (world_ready || init_world(world));
        if (playing && (toggle || GetTickCount64() >= next_item_scan)) {
            next_item_scan = GetTickCount64() + 1000;
            if (item_target && (!map_item_exists(world, item_target->token, item_target->instance, item_target->source) ||
                    !destination || !exploration_visible(destination->x, -destination->y)))
                set_destination(std::nullopt);
            if (item_search.active() && (toggle || item_search.minimap)) scan_map_items(world, position);
        }
        if (playing && roster_changed) update_npc_destination();
        if (playing) visits::current.at(world_identity).center = {position.x, -position.z};
        if (!destination_loaded && playing) {
            load_destination();
            destination_loaded = true;
            set_world_map_autorun_input_enabled(destination.has_value());
            if (destination) set_route(route_to_destination(world, *player, position), position);
        }
        update_world_map_autorun();
        if (autorun && !toggle && destination && can_open_map() && !ogame->IsOnPause()) {
            auto next_route = route_to_destination(world, *player, position, true);
            if (start_world_map_autorun(next_route, *player))
                set_route(std::move(next_route), position);
            else
                log_line("world-map: could not start autorun from the current position");
        } else if (!toggle && !ogame->IsOnPause()) {
            update_navigation(world, *player, position);
        }
        if (!toggle || !can_open_map() || ogame->IsOnPause() || renderer_surface_lost(*zrenderer)) {
            if (toggle_key && can_open_map() && !ogame->IsOnPause()) prepare_map_npc_portrait(world, {});
            return false;
        }
        if (!prepare_world_map(world)) return false;
        world_list = {world_identity};
        for (const auto& [id, visit] : visits::current) {
            if (id == world_identity) continue;
            world_list.push_back(id);
            if (!visit.revision && visit.preview.empty()) unavailable_worlds.insert(id);
        }
        std::sort(world_list.begin() + 1, world_list.end(), [](auto a, auto b) {
            return visits::current.at(a).name < visits::current.at(b).name;
        });
        if (!roster_changed) {
            roster_changed = refresh_map_npcs(world, *player, true);
            if (roster_changed) update_npc_destination();
        }
        pause_world_map_autorun();
        auto panel = std::make_unique<AtlasView>();
        parent = screen;
        parent->InsertItem(panel.get());
        view = panel.release();
        view->SetFont(zSTRING("font_old_10_white.tga"));
        native_map_text = GetModuleHandleW(L"TTF.dll") != nullptr;
        // Pause stops continuous gameplay input (including mouse look), while
        // the topmost view consumes discrete commands such as Esc and wheel.
        paused_game = ogame;
        previous_status_visibility = paused_game->GetShowPlayerStatus();
#ifdef __G1
        // A fixed zero simulation step avoids G1's single-step pause mode.
        previous_time_step = paused_game->timeStep;
        paused_game->timeStep = 0;
#else
        paused_game->Pause(1); // The nonzero flag suppresses the engine's pause overlay.
#endif
        paused_game->SetShowPlayerStatus(0);
        view->SetEnableHandleEvent(1);
        view->SetHandleEventTop();
        route_dirty = true;
        left_down = GetAsyncKeyState(VK_LBUTTON) < 0;
        right_down = GetAsyncKeyState(VK_RBUTTON) < 0;
        drag_from_map = dragging = false;
        log_line("world-map: opened");
    }

    hero_position = position;
    hero_heading = minimap::heading_on_map(heading);
    int width{}, height{};
    view->GetPixelSize(width, height);
    if (!layout(camera, width, height)) {
        close_world_map();
        return false;
    }
    if (!camera_started) {
        camera.start_at({position.x, -position.z}, overview_level);
        camera_started = true;
    }
    if ((interior_changed && interior_view) || (opening && (enclosed_world || world_map_interior_plan())))
        show_interior(true);
    if (interior_view && enclosed_world) update_interior_bounds(false);
    if (opening) camera.center_on_hero({position.x, -position.z});
    auto* font = view->GetFont();
    if (item_search.dirty) item_search.filter();
    const auto search = search_layout(font);
    const auto mode_button = interior_button(font, search);
    update_npc_search(roster_changed, search.rows);
    if (std::exchange(item_confirm, false) && item_search.open && !item_search.hits.empty()) {
        const int index = item_search.text.empty() ? 0 : item_search.selected;
        if (index < int(item_search.hits.size())) select_item(item_search.hits[index]);
    }
    const bool items_were_open = item_search.open;
    read_pointer(width, height, search, mode_button, font);
    if (item_search.open && !items_were_open) scan_map_items(world, position);
    if (item_search.dirty) item_search.filter();
    if (npc_search.dirty) update_npc_search(false, search.rows);
    const bool same_map = !opening && lod_world == world_identity;
    const int level = same_map ? detail_level(camera, surface_lod.target) : detail_level(camera);
    surface_lod.update(level, GetTickCount64(), same_map && animations_enabled);
    lod_world = world_identity;
    // Keep the visibility dead band, two wheel steps farther out.
    show_npc_markers = camera.scale() >= (show_npc_markers ? 0.040 : 0.045) / (wheel_zoom * wheel_zoom);
    if (live) stream_visited_map();
    if (!live && route_dirty) {
        release_route_textures();
        set_route(route_to_destination(world, *player, position), position);
    }
    if (!live && autorun && destination) {
        if (start_world_map_autorun(route, *player)) {
            close_world_map();
            return false;
        }
        log_line("world-map: could not start autorun from the current position");
    }
    if (!prepare_textures()) {
        log_line("world-map: could not create map UI texture");
        close_world_map();
        return false;
    }
    const auto now = GetTickCount64();
    const auto pins = pins_layout(font, pins_open ? int(pins_in_world().size()) : 0);
    update_npc_markers();
    update_item_markers();
    update_npc_hover(now, worlds_open || world_menu(font, search).covers(cursor) ||
        cursor_over_map_ui(search, interior_button(font, search), pins, controls_layout(font)));
    if (!live) prepare_map_npc_portrait(world, hovered_npc);
    if (hovered_npc && now - npc_hover_since >= npc_hover_delay_ms) {
        if (live) upload_saved_portrait(hovered_portrait_key());
        else upload_map_npc_portrait(*hovered_npc);
    }
    return true;
}

std::optional<WorldMapInteriorTileRequest> next_interior_overview_patch(const minimap::WorldMapInterior& plan, Vec3 center) {
    if (plan.tiles().empty()) return {};
    constexpr float half_cell = minimap::InteriorPlan::spacing * 0.5f;
    const auto low = plan.mins(), high = plan.maxs();
    const int level = minimap::interior_overview_level({
        minimap::hud_tile_at(low.x - half_cell, low.z - half_cell),
        minimap::hud_tile_at(high.x + half_cell, high.z + half_cell)});
    if (level > interior_overview.level) {
        // If a growing cave needs larger pages, keep the old overview on
        // screen until the replacement has been fully uploaded.
        if (interior_overview.level && !previous_interior_overview)
            previous_interior_overview.emplace(std::move(interior_overview));
        else
            release_overview_textures(interior_overview);
        interior_overview = InteriorOverview{level};
    }

    std::optional<WorldMapInteriorTileRequest> best;
    double best_distance = std::numeric_limits<double>::infinity();
    bool best_visible = false;
    const auto visible = camera.visible_world();
    for (const auto& [key, revision] : plan.tiles()) {
        const auto found = interior_overview.revisions.find(key);
        if (found != interior_overview.revisions.end() && found->second == revision) continue;
        const bool in_view = minimap::world_map_tile_overlaps({0, key}, visible);
        const auto distance = minimap::hud_distance_to_tile(center, key);
        if (!best || (in_view && !best_visible) || (in_view == best_visible && distance < best_distance)) {
            best = WorldMapInteriorTileRequest{key, revision, interior_overview.level};
            best_distance = distance;
            best_visible = in_view;
        }
    }
    return best;
}

std::optional<WorldMapInteriorTileRequest> world_map_interior_tile_request() {
    const auto* plan = shown_interior();
    if (!plan) return {};
    const Vec3 center{float(camera.center.x), 0, float(-camera.center.y)};
    if (auto request = next_interior_overview_patch(*plan, center)) return request;
    constexpr double detail_threshold = 1.5 * minimap::interior_overview_tile_pixels;
    if (camera.scale() * minimap::hud_tile_side <= detail_threshold) return {};

    const auto visible = camera.visible_world();
    constexpr int finest = minimap::world_map_local_finest_level;
    const int level = minimap::world_map_detail_level(camera.scale(),
        (std::max)(camera.viewport.width(), camera.viewport.height()), 0, finest);
    const bool has_space = interior_tiles.size() < interior_tile_limit ||
        std::ranges::any_of(interior_tiles, [&](const auto& entry) {
            return entry.first.level != level || !minimap::world_map_tile_overlaps(entry.first, visible);
        });
    std::optional<WorldMapInteriorTileRequest> best;
    double best_distance = std::numeric_limits<double>::infinity();
    bool best_missing = false;
    for_visible_tiles(camera, level, [&](AtlasKey id) {
        const auto region = minimap::world_map_tile_region(id.key, id.level);
        const auto revision = interior_tile_revision(*plan, region);
        if (!revision) return;
        const auto found = interior_tiles.find(id);
        const bool missing = found == interior_tiles.end();
        if (missing ? !has_space : found->second.revision == *revision) return;
        if (minimap::world_map_has_sharper_coverage(id, visible, finest, [&](AtlasKey child) {
                const auto sharp = interior_tiles.find(child);
                return sharp != interior_tiles.end() && sharp->second.revision == *revision;
            })) return;
        const auto distance = std::hypot(region.x - center.x, region.z - center.z);
        if (!best || (missing && !best_missing) || (missing == best_missing && distance < best_distance)) {
            best = WorldMapInteriorTileRequest{id.key, *revision, 0, level};
            best_distance = distance;
            best_missing = missing;
        }
    });
    return best;
}

void set_world_map_interior_overview(WorldMapInteriorTileRequest request, std::span<const minimap::Texel> pixels) {
    if (request.overview_level != interior_overview.level) return;
    const auto key = minimap::interior_overview_page(request.key, request.overview_level);
    auto& page = interior_overview.pages[key];
    if (page.pixels.empty())
        page.pixels.resize(minimap::interior_overview_page_pixels * minimap::interior_overview_page_pixels);
    minimap::write_interior_overview_patch(pixels, page.pixels, request.key, request.overview_level);
    page.dirty = true;
    interior_overview.revisions.insert_or_assign(request.key, request.revision);
}

void set_world_map_interior_tile(WorldMapInteriorTileRequest request, std::vector<std::uint32_t> pixels) {
    const AtlasKey id{request.detail_level, request.key};
    auto found = interior_tiles.find(id);
    if (found != interior_tiles.end()) {
        release_texture(found->second.texture);
        found->second = {std::move(pixels), nullptr, frame, request.revision};
        return;
    }
    if (interior_tiles.size() >= interior_tile_limit) {
        const auto visible = camera.visible_world();
        if (!minimap::world_map_tile_overlaps(id, visible)) return;
        auto oldest = interior_tiles.end();
        auto different_level = interior_tiles.end();
        for (auto entry = interior_tiles.begin(); entry != interior_tiles.end(); ++entry) {
            if (!minimap::world_map_tile_overlaps(entry->first, visible)) {
                if (oldest == interior_tiles.end() || entry->second.last_seen < oldest->second.last_seen)
                    oldest = entry;
            } else if (entry->first.level != id.level &&
                    (different_level == interior_tiles.end() || entry->second.last_seen < different_level->second.last_seen)) {
                different_level = entry;
            }
        }
        if (oldest == interior_tiles.end()) oldest = different_level;
        if (oldest == interior_tiles.end()) return;
        release_texture(oldest->second.texture);
        interior_tiles.erase(oldest);
    }
    interior_tiles.emplace(id, InteriorTile{std::move(pixels), nullptr, frame, request.revision});
}

std::optional<WorldMapTileRequest> world_map_tile_request(Vec3 hero) {
    if (!view) return {};
    const auto& viewpoint = camera;

    const Point player_point{hero.x, -hero.z};
    const Point focus = !live && viewpoint.visible_world().contains(player_point) ? player_point : viewpoint.center;
    WorldMapTileRequest overview{overview_level, {}, minimap::world_map_tile_at(focus.x, -focus.y, overview_level)};
    const auto& [first, last] = pyramid->bounds.front();
    for (int x = first.x; x <= last.x; ++x)
        for (int z = first.z; z <= last.z; ++z)
            if (!tiles.contains({overview_level, {x, z}})) overview.keys.push_back({x, z});
    if (!visit_preview_only && !overview.keys.empty()) return overview;

    const auto now = GetTickCount64();
    const auto missing = [&](const WorldMapCamera& area, int level, bool baseline) -> std::optional<WorldMapTileRequest> {
        WorldMapTileRequest request{level, {}, minimap::world_map_tile_at(focus.x, -focus.y, level)};
        const auto visible = area.visible_world();
        for_visible_tiles(area, level, [&](AtlasKey id) {
            if (!tiles.contains(id) && !unavailable_detail.contains(id) &&
                    (baseline || !has_sharper_coverage(id, visible, now)))
                request.keys.push_back(id.key);
        });
        if (request.keys.empty()) return {};
        return request;
    };

    const int desired = surface_lod.target;
    const int baseline = baseline_level(desired);
    if (!visit_preview_only && baseline != overview_level && (tiles.size() < tile_limit || eviction_candidate(true) != tiles.end())) {
        if (auto request = missing(viewpoint, baseline, true)) return request;
    }
    if (tiles.size() >= tile_limit && eviction_candidate(false) == tiles.end()) return {};

    if (!visit_preview_only && view && viewpoint.zoom > 1) {
        const auto wider = wider_view(viewpoint);
        if (auto request = missing(wider, baseline_level(detail_level(wider)), true)) return request;
    }
    if (desired != baseline) {
        if (auto request = missing(viewpoint, desired, false)) return request;
        // A visited world cannot generate a missing tile. Fill gaps from
        // previously cached intermediate zoom levels.
        if (live)
            for (int level = desired + 1; level < baseline; ++level)
                if (auto request = missing(viewpoint, level, false)) return request;
    }
    return {};
}

void skip_world_map_detail(AtlasKey id) { unavailable_detail.insert(id); }

void set_world_map_tile(int level, HudTile tile) {
    const AtlasKey id{level, tile.key};
    if (tiles.size() >= tile_limit && !tiles.contains(id)) {
        const bool for_baseline = view && level == baseline_level(surface_lod.target) &&
            minimap::world_map_tile_overlaps(id, camera.visible_world());
        const auto oldest = eviction_candidate(for_baseline);
        if (oldest == tiles.end()) return;
        release_texture(oldest->second.texture);
        tiles.erase(oldest);
    }
    tiles.try_emplace(id, AtlasTile{std::move(tile.pixels), nullptr, frame});
}

}
