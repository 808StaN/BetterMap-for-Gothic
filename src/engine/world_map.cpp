#include <Windows.h>
#include <ZenGin/zGothicAPI.h>

#include "core/log.hpp"
#include "engine/world_map.hpp"
#include "engine/world_map_route.hpp"
#include "map/hud_layout.hpp"

#include <array>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <limits>
#include <locale>
#include <map>
#include <sstream>

namespace Gothic_II_Addon {
namespace {
using minimap::MapRect;
using minimap::Point;
using minimap::Rgb;
using minimap::TileKey;
using minimap::Vec3;
using minimap::WorldMapCamera;

constexpr int pin_limit = 64;
constexpr Rgb ink{22, 24, 21}, shadow{40, 31, 23}, brass{168, 130, 77},
    gold{249, 203, 112}, ivory{255, 236, 194}, untinted{255, 255, 255};

struct AtlasTile {
    HudTilePixels pixels;
    zCTexture* texture{};
    std::uint64_t last_seen;
    ULONGLONG retry_upload{};
};

struct AtlasKey {
    int level;
    TileKey key;
    auto operator<=>(const AtlasKey&) const = default;
};

class AtlasView;
AtlasView* view{};
zCView* parent{};
oCGame* paused_game{};
zCRenderer* texture_renderer{};
zCTexture* white{};
std::map<AtlasKey, AtlasTile> tiles;
std::uint64_t frame{};
std::uint64_t world_identity{};
bool world_ready{}, close_requested{}, pin_save_failed{};
int toggle_key = KEY_F7;
bool toggle_held = true;
int wheel_steps{};
bool recenter_requested{};
int overview_level{};
WorldMapCamera camera;
std::vector<Point> pins;
int active_pin = -1;
WorldMapRoute route;
bool route_dirty{};
Vec3 hero_position{};
Point hero_heading{}, cursor{}, press_origin{};
bool left_down{}, right_down{}, drag_from_map{}, dragging{};
float world_top{}, world_bottom{};

bool pin_path(wchar_t* path, unsigned capacity, bool staging = false) {
    wchar_t file[96];
    swprintf_s(file, staging ? L"GothicMinimapPins-%016llX-%lu.tmp" : L"GothicMinimapPins-%016llX.dat",
        static_cast<unsigned long long>(world_identity), GetCurrentProcessId());
    return system_path(path, capacity, file);
}

void load_pins() {
    pins.clear();
    active_pin = -1;
    wchar_t path[32768];
    if (!pin_path(path, ARRAYSIZE(path))) return;
    std::ifstream input{std::filesystem::path(path)};
    input.imbue(std::locale::classic());
    int version{}, selection{}, count{};
    if (!(input >> version >> selection >> count) || version != 1 || count < 0 || count > pin_limit) return;
    std::vector<Point> loaded;
    int loaded_selection = -1;
    for (int i = 0; i < count; ++i) {
        Point pin{};
        if (!(input >> pin.x >> pin.y) || !std::isfinite(pin.x) || !std::isfinite(pin.y) ||
            std::abs(pin.x) > 1e8 || std::abs(pin.y) > 1e8) return;
        if (camera.bounds.contains(pin)) {
            if (i == selection) loaded_selection = int(loaded.size());
            loaded.push_back(pin);
        }
    }
    pins = std::move(loaded);
    active_pin = loaded_selection;
}

bool write_pins() {
    wchar_t path[32768], temporary[32768];
    if (!pin_path(path, ARRAYSIZE(path)) || !pin_path(temporary, ARRAYSIZE(temporary), true)) return false;
    std::ostringstream data;
    data.imbue(std::locale::classic());
    data.precision(std::numeric_limits<double>::max_digits10);
    data << "1 " << active_pin << ' ' << pins.size() << '\n';
    for (const auto& pin : pins) data << pin.x << ' ' << pin.y << '\n';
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

int pin_at(Point pixel) {
    double best_distance = 13;
    int nearest = -1;
    for (int i = 0; i < int(pins.size()); ++i) {
        const auto center = camera.project(pins[i]);
        const auto distance = std::hypot(center.x - pixel.x, center.y - pixel.y);
        if (distance < best_distance && camera.viewport.contains(center)) {
            nearest = i;
            best_distance = distance;
        }
    }
    return nearest;
}

void click_map(Point pixel, bool remove) {
    if (!camera.viewport.contains(pixel)) return;
    auto pin = pin_at(pixel);
    const auto position = camera.unproject(pixel);
    if (remove) {
        if (pin < 0) return;
        pins.erase(pins.begin() + pin);
        if (active_pin == pin) active_pin = -1;
        else if (active_pin > pin) --active_pin;
    } else {
        if (pin == active_pin && pin >= 0) return;
        if (pin < 0) {
            if (pins.size() >= pin_limit || !camera.bounds.contains(position)) return;
            pin = int(pins.size());
            pins.push_back(position);
        }
        active_pin = pin;
    }
    route_dirty = true;
    pin_save_failed = !write_pins();
    if (pin_save_failed) log_line("world-map: could not save pins");
}

void read_pointer(int width, int height) {
    const Point previous = std::exchange(cursor, cursor_position(width, height));
    const bool left = GetAsyncKeyState(VK_LBUTTON) < 0;
    const bool right = GetAsyncKeyState(VK_RBUTTON) < 0;
    if (std::exchange(recenter_requested, false)) {
        camera.zoom = 1;
        camera.constrain();
    }
    const auto wheel = std::exchange(wheel_steps, 0);
    if (wheel && camera.viewport.contains(cursor)) {
        const double maximum = (std::max)(8.0, std::ldexp(4.0, overview_level));
        camera.zoom_at(cursor, std::pow(1.25, wheel), maximum);
    }
    if (left && !left_down) {
        press_origin = cursor;
        drag_from_map = camera.viewport.contains(cursor);
        dragging = false;
    } else if (left && drag_from_map) {
        if (!dragging && std::hypot(cursor.x - press_origin.x, cursor.y - press_origin.y) >= 5) {
            dragging = true;
            camera.pan({cursor.x - press_origin.x, cursor.y - press_origin.y});
        } else if (dragging) {
            camera.pan({cursor.x - previous.x, cursor.y - previous.y});
        }
    } else if (!left && left_down && drag_from_map && !dragging) {
        click_map(cursor, false);
    }
    if (right && !right_down && !left) click_map(cursor, true);
    left_down = left;
    right_down = right;
}

int detail_level() {
    // At small scales reuse the overview. Refine until a tile is roughly
    // one screen pixel per texel, or until we reach the shared HUD tiles.
    if (camera.zoom == 1) return overview_level;
    const auto pixels_per_tile = (std::max)(double(minimap::Preview::size),
        (std::max)(camera.viewport.width(), camera.viewport.height()) / 8);
    const auto exact = std::log2(pixels_per_tile / (camera.scale() * minimap::hud_tile_side));
    return std::clamp(int(std::ceil(exact)), 0, overview_level);
}

template<class Visit>
void for_visible_tiles(int level, Visit visit) {
    const auto world = camera.visible_world();
    const auto first = minimap::world_map_tile_at(world.left, -world.bottom, level);
    const auto last = minimap::world_map_tile_at(world.right, -world.top, level);
    for (int x = first.x; x <= last.x; ++x) {
        for (int z = first.z; z <= last.z; ++z) visit(AtlasKey{level, {x, z}});
    }
}

bool layout(int width, int height) {
    if (width < 160 || height < 140) return false;
    const int margin = width < 800 ? 8 : 18;
    camera.viewport = {double(margin), 42, double(width - margin), double(height - 51)};
    camera.constrain();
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
    const Point offset{(b.y - a.y) / length * width / 2, (a.x - b.x) / length * width / 2};
    zTRndSimpleVertex vertices[]{
        vertex({a.x + offset.x, a.y + offset.y}, {0, 0}, color),
        vertex({b.x + offset.x, b.y + offset.y}, {1, 0}, color),
        vertex({b.x - offset.x, b.y - offset.y}, {1, 1}, color),
        vertex({a.x - offset.x, a.y - offset.y}, {0, 1}, color)};
    zrenderer->DrawPolySimple(white, vertices, int(std::size(vertices)));
}

void draw_text(zCFont* font, int x, int y, const char* text, Rgb color, int right) {
    if (!font || !font->GetFontTexture()) return;
    const int height = font->GetFontY();
    for (; *text; ++text) {
        int width{};
        zVEC2 uv1, uv2;
        if (!font->GetFontData(static_cast<unsigned char>(*text), width, uv1, uv2)) continue;
        if (x + width > right) break;
        if (*text != ' ')
            zrenderer->DrawTile(font->GetFontTexture(), zVEC2(float(x), float(y)),
                zVEC2(float(x + width), float(y + height)), 1, uv1, uv2, native_color(color));
        x += width;
    }
}

class AtlasView final : public zCView {
public:
    AtlasView() : zCView(0, 0, 8192, 8192) {}

    int HandleEvent(int key) override {
        if (this != view) return 0;
        if (key == KEY_ESCAPE) close_requested = true;
        if (key == KEY_HOME) recenter_requested = true;
        if (key == MOUSE_WHEELUP) wheel_steps = (std::min)(8, wheel_steps + 1);
        if (key == MOUSE_WHEELDOWN) wheel_steps = (std::max)(-8, wheel_steps - 1);
        return 1;
    }

    void Blit() override {
        if (this != view || parent != screen || !zrenderer || texture_renderer != zrenderer ||
                !white || zrenderer->GetSurfaceLost() || !layout(psizex, psizey)) return;
        auto& renderer = *zrenderer;
        const auto alpha = renderer.GetAlphaBlendFunc();
        const auto alpha_source = renderer.GetAlphaBlendSource();
        const auto depth_compare = renderer.GetZBufferCompare();
        const auto depth_write = renderer.GetZBufferWriteEnabled();
        const auto fog = renderer.GetFog();
        const auto bilinear = renderer.GetBilerpFilterEnabled();
        renderer.SetZBufferWriteEnabled(false);
        renderer.SetZBufferCompare(zRND_ZBUFFER_CMP_ALWAYS);
        renderer.SetFog(false);
        renderer.SetBilerpFilterEnabled(true);
        renderer.SetAlphaBlendSource(zRND_ALPHA_SOURCE_MATERIAL);
        renderer.SetAlphaBlendFunc(zRND_ALPHA_FUNC_NONE);

        fill({0, 0, double(psizex), double(psizey)}, ink);
        bool have_terrain = false;
        for (int level = overview_level; level >= detail_level(); --level)
            for_visible_tiles(level, [&](AtlasKey id) {
                const auto entry = tiles.find(id);
                if (entry == tiles.end() || !entry->second.texture) return;
                const auto region = minimap::world_map_tile_region(id.key, level);
                const auto top_left = camera.project({region.x - region.radius, -region.z - region.radius});
                const auto bottom_right = camera.project({region.x + region.radius, -region.z + region.radius});
                const auto& viewport = camera.viewport;
                const MapRect clipped{(std::max)(top_left.x, viewport.left), (std::max)(top_left.y, viewport.top),
                    (std::min)(bottom_right.x, viewport.right), (std::min)(bottom_right.y, viewport.bottom)};
                if (clipped.width() <= 0 || clipped.height() <= 0) return;
                const auto side = bottom_right.x - top_left.x;
                const MapRect uv{(clipped.left - top_left.x) / side, (clipped.top - top_left.y) / side,
                    (clipped.right - top_left.x) / side, (clipped.bottom - top_left.y) / side};
                quad(entry->second.texture, clipped, uv, untinted);
                have_terrain = true;
            });

        // Draw the route at a constant screen width and crop it with the frame below.
        const auto draw_route = [&](double width, Rgb color) {
            for (std::size_t i = 1; i < route.points.size(); ++i) {
                const auto& a = route.points[i - 1];
                const auto& b = route.points[i];
                auto from = camera.project({a.x, -a.z}), to = camera.project({b.x, -b.z});
                if (minimap::clip_map_segment(camera.viewport, from, to)) stroke(from, to, width, color);
            }
        };
        draw_route(6, shadow);
        draw_route(3, gold);
        if (!route.reaches_pin && !route.points.empty()) {
            const auto& end = route.points.back();
            const auto point = camera.project({end.x, -end.z});
            if (camera.viewport.contains(point)) {
                diamond(point, 6, gold);
                diamond(point, 3, shadow);
            }
        }
        for (int i = 0; i < int(pins.size()); ++i) {
            const auto point = camera.project(pins[i]);
            if (!camera.viewport.contains(point)) continue;
            const double radius = i == active_pin ? 9 : 6;
            diamond(point, radius + 2, shadow);
            diamond(point, radius, i == active_pin ? gold : ivory);
            diamond(point, 2, shadow);
        }
        const auto hero = camera.project({hero_position.x, -hero_position.z});
        if (camera.viewport.contains(hero)) {
            const auto heading = hero_heading.x || hero_heading.y ? hero_heading : minimap::hud_north;
            const auto shape = [&](double forward, double side) {
                return Point{hero.x + forward * heading.x - side * heading.y, hero.y + forward * heading.y + side * heading.x};
            };
            draw_triangle(shape(13, 0), shape(-8, 8), shape(-8, -8), shadow);
            draw_triangle(shape(9, 0), shape(-5, 5), shape(-5, -5), ivory);
        }

        const auto& port = camera.viewport;
        fill({0, 0, double(psizex), port.top}, ink);
        fill({0, port.bottom, double(psizex), double(psizey)}, ink);
        fill({0, port.top, port.left, port.bottom}, ink);
        fill({port.right, port.top, double(psizex), port.bottom}, ink);
        fill({port.left, port.top, port.right, port.top + 1}, brass);
        fill({port.left, port.bottom - 1, port.right, port.bottom}, brass);

        renderer.SetAlphaBlendFunc(zRND_ALPHA_FUNC_BLEND);
        auto* font = GetFont();
        draw_text(font, int(port.left), 12, "WORLD MAP", gold, psizex);
        draw_text(font, psizex - int(port.left) - 23, 12, "N", ivory, psizex);
        const char* status = pin_save_failed ? "Pins could not be saved." : !have_terrain ? "Drawing terrain..." :
            active_pin < 0 ? "Click the map to set a destination." : route.points.empty() ? "No route to this pin." :
            route.reaches_pin ? "Route to selected pin" : "Route ends at the hollow marker. The pin is off the route.";
        draw_text(font, int(port.left), int(port.bottom) + 3, status, gold, int(port.right));
        const int help_y = int(port.bottom) + 24;
        const int next = (std::min)(int(port.left) + 400, psizex / 2);
        draw_text(font, int(port.left), help_y, "LMB: Pin / Drag    RMB: Remove", ivory, next);
        draw_text(font, next, help_y, "Wheel: Zoom    Home: Overview    Esc: Close", ivory, int(port.right));
        renderer.SetAlphaBlendFunc(zRND_ALPHA_FUNC_NONE);
        if (MapRect{0, 0, double(psizex - 1), double(psizey - 1)}.contains(cursor)) {
            draw_triangle(cursor, {cursor.x + 14, cursor.y + 11}, {cursor.x + 4, cursor.y + 16}, shadow);
            draw_triangle({cursor.x + 2, cursor.y + 3}, {cursor.x + 10, cursor.y + 10}, {cursor.x + 4, cursor.y + 13}, ivory);
        }

        renderer.SetAlphaBlendSource(alpha_source);
        renderer.SetAlphaBlendFunc(alpha);
        renderer.SetBilerpFilterEnabled(bilinear);
        renderer.SetFog(fog);
        renderer.SetZBufferCompare(depth_compare);
        renderer.SetZBufferWriteEnabled(depth_write);
    }
};

void release_texture(zCTexture*& texture) {
    if (auto* old = std::exchange(texture, nullptr)) old->Release();
}

void release_textures() {
    release_texture(white);
    for (auto& [key, tile] : tiles) {
        release_texture(tile.texture);
        tile.retry_upload = 0;
    }
    texture_renderer = nullptr;
}

bool prepare_textures() {
    if (texture_renderer != zrenderer || zrenderer->GetSurfaceLost()) release_textures();
    if (zrenderer->GetSurfaceLost()) return true;
    texture_renderer = zrenderer;
    if (!white) {
        std::array<minimap::Rgb, 32 * 32> pixels;
        pixels.fill(untinted);
        white = upload_world_map_rgb(pixels.data(), 32);
        if (!white) return false;
    }
    ++frame;
    const auto now = GetTickCount64();
    AtlasTile* next{};
    for (int level = overview_level; level >= detail_level(); --level)
        for_visible_tiles(level, [&](AtlasKey id) {
            if (auto entry = tiles.find(id); entry != tiles.end()) {
                entry->second.last_seen = frame;
                if (!next && !entry->second.texture && now >= entry->second.retry_upload) next = &entry->second;
            }
        });
    if (next) {
        next->texture = upload_world_map_rgb(next->pixels->data(), minimap::Preview::size, white);
        if (!next->texture) next->retry_upload = now + 1000;
    }
    return true;
}

std::uint64_t pin_world_identity(const oCWorld& world) {
    const auto* name = world.worldName.ToChar();
    if (!name || !*name) name = world.worldFilename.ToChar();
    std::string_view filename = name ? name : "";
    if (const auto slash = filename.find_last_of("/\\"); slash != std::string_view::npos)
        filename.remove_prefix(slash + 1);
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

bool init_world(oCWorld& world) {
    if (!world.bspTree.bspRoot) return false;
    const auto& box = world.bspTree.bspRoot->bbox3D;
    const MapRect extents{box.mins[0], -box.maxs[2], box.maxs[0], -box.mins[2]};
    const double span = (std::max)(extents.width(), extents.height());
    if (!(extents.width() > 0 && extents.height() > 0 && span > 1 && span < 1e7 &&
            (std::max)({std::abs(extents.left), std::abs(extents.right), std::abs(extents.top),
                std::abs(extents.bottom)}) < 1e8 && box.maxs[1] > box.mins[1] &&
            std::abs(box.maxs[1]) < 1e8 && std::abs(box.mins[1]) < 1e8)) return false;
    const double padding = span * 0.018;
    camera = {};
    camera.bounds = {extents.left - padding, extents.top - padding, extents.right + padding, extents.bottom + padding};
    overview_level = (std::max)(0, int(std::ceil(std::log2(span / minimap::hud_tile_side))));
    world_top = box.maxs[1] + 150;
    world_bottom = box.mins[1] - 150;
    world_identity = pin_world_identity(world);
    load_pins();
    world_ready = true;
    return true;
}
}

void set_world_map_key(int key) noexcept { toggle_key = key; }

bool world_map_is_open() noexcept { return view != nullptr; }

void close_world_map() noexcept {
    auto* panel = std::exchange(view, nullptr);
    if (panel && parent == screen) {
        panel->SetEnableHandleEvent(0);
        parent->RemoveItem(panel);
        delete panel;
    }
    parent = nullptr;
    if (auto* game = std::exchange(paused_game, nullptr); game && game == ogame && game->IsOnPause())
        game->Unpause();
    if (panel) toggle_held = true;
    close_requested = recenter_requested = false;
    wheel_steps = 0;
}

void reset_world_map() noexcept {
    close_world_map();
    release_textures();
    tiles.clear();
    pins.clear();
    route = {};
    active_pin = -1;
    world_ready = pin_save_failed = false;
}

bool update_world_map(oCWorld& world, Vec3 position, Vec3 heading) {
    const bool pressed = toggle_key && zinput && focused() && zinput->KeyPressed(toggle_key);
    const bool was_pressed = std::exchange(toggle_held, pressed);
    const bool toggle = pressed && !was_pressed;
    if (view && (close_requested || !can_open_map() || parent != screen || paused_game != ogame ||
            !ogame->IsOnPause() || toggle || !toggle_key)) {
        close_world_map();
        return false;
    }
    if (!view) {
        if (!toggle || !can_open_map() || ogame->IsOnPause() || zrenderer->GetSurfaceLost()) return false;
        if (!world_ready && !init_world(world)) return false;
        auto panel = std::make_unique<AtlasView>();
        parent = screen;
        parent->InsertItem(panel.get());
        view = panel.release();
        view->SetFont(zSTRING("font_old_10_white.tga"));
        // Pause stops continuous gameplay input (including mouse look), while
        // the topmost view consumes discrete commands such as Esc and wheel.
        paused_game = ogame;
        paused_game->Pause(1); // The nonzero flag suppresses the engine's pause overlay.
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
    if (!layout(width, height)) {
        close_world_map();
        return false;
    }
    read_pointer(width, height);
    if (route_dirty) {
        route = active_pin >= 0 ? find_world_map_route(world, *player, position, pins[active_pin], world_top, world_bottom) : WorldMapRoute{};
        route_dirty = false;
    }
    if (!prepare_textures()) {
        log_line("world-map: could not create map UI texture");
        close_world_map();
        return false;
    }
    return true;
}

std::optional<WorldMapTileRequest> world_map_tile_request() {
    if (!view) return {};
    const int desired = detail_level();
    for (const int level : {overview_level, desired}) {
        WorldMapTileRequest request{level, {}, minimap::world_map_tile_at(camera.center.x, -camera.center.y, level)};
        for_visible_tiles(level, [&](AtlasKey id) {
            if (!tiles.contains(id)) request.keys.push_back(id.key);
        });
        if (!request.keys.empty()) return request;
        if (level == desired) break;
    }
    return {};
}

void set_world_map_tile(int level, HudTile tile) {
    const AtlasKey id{level, tile.key};
    constexpr std::size_t tile_limit = 128;
    if (tiles.size() >= tile_limit && !tiles.contains(id)) {
        auto oldest = tiles.end();
        for (auto it = tiles.begin(); it != tiles.end(); ++it) {
            if (it->first.level == overview_level || it->second.last_seen == frame) continue;
            if (oldest == tiles.end() || it->second.last_seen < oldest->second.last_seen) oldest = it;
        }
        if (oldest == tiles.end()) {
            // A zoomed view can overlap several cached levels. Its overview
            // and selected level are more useful than intermediate fallbacks.
            oldest = std::find_if(tiles.begin(), tiles.end(), [](const auto& entry) {
                return entry.first.level != overview_level && entry.first.level != detail_level();
            });
        }
        if (oldest == tiles.end()) return;
        release_texture(oldest->second.texture);
        tiles.erase(oldest);
    }
    tiles.try_emplace(id, AtlasTile{std::move(tile.pixels), nullptr, frame});
}
}
