#include <Windows.h>
#include <detours.h>
#include <ZenGin/zGothicAPI.h>

#include "core/log.hpp"
#include "engine/settings_menu_scroll.hpp"
#include "engine/world_map.hpp"
#include "engine/world_texture.hpp"

#include <algorithm>
#include <array>
#include <cstring>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace BETTERMAP_ENGINE_NAMESPACE {
namespace {
int first_row{};
int last_selection = -1;
int drag_offset = -1;
using EndFrame = void (__thiscall*)(zCRnd_D3D*);
EndFrame original_end_frame{};
bool end_frame_hook{};
const zCMenu* scrollbar_menu{};
zCTexture* scrollbar_ink{};
struct ScrollbarColors {
    zCOLOR track, edge, thumb;
};
std::optional<ScrollbarColors> scrollbar_colors;
struct Scrollbar {
    int left{}, right{}, top{}, bottom{}, thumb_y{}, thumb_height{};
} scrollbar;

void draw_settings_scrollbar(zCRenderer& renderer);

struct Row {
    zCMenuItem* label{};
    zCMenuItem* control{};
    zCMenuItem* heading{};
    int start{};
    int height{};
    int label_height{};
    int heading_height{};
    std::vector<std::string> wrapped_label;
};

struct Layout {
    std::array<Row, MAX_ITEMS> rows{};
    int count{};
    zCMenuItem* back{};
    int back_y{};
    int top{}, bottom{}, left{}, right{}, bar_left{}, bar_width{};
    int max_first{}, thumb_height{};

    int last_visible() const {
        int end = first_row;
        while (end < count &&
               (end == first_row || top + rows[end].start - rows[first_row].start + rows[end].height <= bottom)) ++end;
        return end;
    }

    int thumb_y() const {
        return top + (bottom - top - thumb_height) * first_row / max_first;
    }
};

int font_height(const zCMenuItem& item) {
    auto* font = item.m_pFont ? item.m_pFont : item.font;
    int height = font ? font->GetFontY() : 1;
    for (auto* alternative : {item.m_pFontHi, item.m_pFontSel, item.m_pFontDis})
        if (alternative) height = (std::max)(height, alternative->GetFontY());
    return height;
}

std::vector<std::string> wrap_label(zCMenuItem& item, int width) {
    auto* font = item.m_pFont ? item.m_pFont : item.font;
    if (!font) return {};
    const auto text_width = [&](const zSTRING& text) {
        int pixels = font->GetFontX(text);
        for (auto* alternative : {item.m_pFontHi, item.m_pFontSel, item.m_pFontDis})
            if (alternative) pixels = (std::max)(pixels, alternative->GetFontX(text));
        return pixels;
    };
    const auto text = item.GetText(0);
    if (text_width(text) <= width) return {};

    std::vector<std::string> lines;
    std::string line;
    std::string_view words(text.ToChar());
    while (!words.empty()) {
        const auto space = words.find(' ');
        const std::string word(words.substr(0, space));
        const auto next = line.empty() ? word : line + ' ' + word;
        if (!line.empty() && text_width(zSTRING(next.c_str())) > width) {
            lines.push_back(std::move(line));
            line = word;
        } else {
            line = next;
        }
        words.remove_prefix(space == words.npos ? words.size() : space + 1);
    }
    if (lines.empty()) return {};
    lines.push_back(std::move(line));
    return lines;
}

Layout measure(zCMenu& menu) {
    Layout layout;
    auto* panel = static_cast<zCView*>(menu.m_pInnerWindow);
    if (!panel || panel->psizex <= 0 || panel->psizey <= 0) return layout;

    constexpr std::string_view prefix = "BETTERMAP:MENUITEM_SETTINGS_";
    zCMenuItem* title{};
    const auto& items = menu.m_listItems;
    for (int i = 0; i < items.GetNum(); ++i) {
        auto* item = items[i];
        if (!item || !item->owner) continue;
        const auto* name = item->GetName().ToChar();
        if (_stricmp(name, "UNION_MENUITEM_BACK") == 0) layout.back = item;
        if (_stricmp(name, "BETTERMAP:MENUITEM_SETTINGS_TITLE") == 0) title = item;
        if (_strnicmp(name, prefix.data(), prefix.size()) == 0 && item->GetIsSelectable())
            layout.rows[layout.count++].label = item;
    }
    if (!title || !layout.back || !layout.count) return {};
    std::sort(layout.rows.begin(), layout.rows.begin() + layout.count, [](const Row& a, const Row& b) {
        return a.label->m_parPosY < b.label->m_parPosY;
    });

    const int gap = (std::max)(3, panel->psizey / 80);
    constexpr int section_gap = 20;
    layout.top = title->pposy + font_height(*title) + gap;
    layout.back_y = panel->pposy + panel->psizey - font_height(*layout.back) - 2 * gap;
    layout.bottom = layout.back_y - gap;
    if (layout.bottom <= layout.top) return {};

    layout.left = layout.rows[0].label->pposx;
    layout.right = panel->pposx + panel->psizex - (std::max)(4, panel->psizex / 100);
    int content_height{};
    int control_right = layout.left;
    for (int i = 0; i < layout.count; ++i) {
        auto& row = layout.rows[i];
        const std::string name(row.label->GetName().ToChar());
        for (int j = 0; j < items.GetNum(); ++j) {
            auto* item = items[j];
            if (!item || !item->owner) continue;
            const std::string_view id(item->GetName().ToChar());
            if (!id.starts_with(name)) continue;
            const auto suffix = id.substr(name.size());
            if (suffix == "HEADING") row.heading = item;
            if (suffix == "CHOICE" || suffix == "VALUE" || suffix == "SLIDER") row.control = item;
        }
        if (!row.control) return {};
        control_right = (std::max)(control_right, row.control->pposx + row.control->psizex);
        if (row.heading) {
            if (i > 0) content_height += section_gap;
            row.heading_height = font_height(*row.heading) + gap;
        }
        row.start = content_height;
        const int width = (std::max)(1, row.control->pposx - row.label->pposx - gap);
        row.wrapped_label = wrap_label(*row.label, width);
        const int lines = (std::max)(1, static_cast<int>(row.wrapped_label.size()));
        row.label_height = lines * font_height(*row.label);
        row.height = row.heading_height + (std::max)(row.label_height, row.control->psizey) +
            (std::max)(2, gap / 2);
        content_height += row.height;
    }

    const int available = layout.bottom - layout.top;
    while (layout.max_first + 1 < layout.count &&
           content_height - layout.rows[layout.max_first].start > available) ++layout.max_first;
    if (layout.max_first) {
        const int gutter = (std::max)(1, layout.right - control_right);
        layout.bar_width = (std::max)(1, gutter / 2);
        layout.bar_left = control_right + (gutter - layout.bar_width) / 2;
        layout.thumb_height = std::clamp(available * available / content_height,
                                         (std::min)(layout.bar_width, available - 1), available - 1);
    }
    return layout;
}

void move_y(zCMenuItem& item, int pixel_y) {
    item.SetPos(item.vposx, item.owner->any(pixel_y - item.owner->pposy));
}

// Keep the native items registered and selectable. Only the render pass sees
// the scrolled geometry; in particular, Union's shared Back item is restored.
struct ItemPlacement {
    zCMenuItem* item{};
    int y{}, dont_render{};
    bool hidden{};

    void save(zCMenuItem& value) {
        item = &value;
        y = item->vposy;
#ifndef __G1
        dont_render = item->m_bDontRender;
#endif
    }
    void hide() {
#ifndef __G1
        item->m_bDontRender = 1;
#endif
        hidden = item->Hide() != 0;
    }
    ~ItemPlacement() {
        if (!item) return;
#ifndef __G1
        item->m_bDontRender = dont_render;
#endif
        if (hidden) item->Show();
        if (item->owner && item->vposy != y) item->SetPos(item->vposx, y);
    }
};

bool cursor_position(POINT& point) {
    RECT client{};
    if (!screen || !hWndApp || GetForegroundWindow() != hWndApp ||
        !GetClientRect(hWndApp, &client) || client.right <= 0 || client.bottom <= 0 ||
        !GetCursorPos(&point) || !ScreenToClient(hWndApp, &point)) return false;
    point.x = MulDiv(point.x, screen->psizex, client.right);
    point.y = MulDiv(point.y, screen->psizey, client.bottom);
    return true;
}

void drag_to(const Layout& layout, int y) {
    const int travel = layout.bottom - layout.top - layout.thumb_height;
    first_row = std::clamp(MulDiv(y - layout.top - drag_offset, layout.max_first, travel), 0, layout.max_first);
}

void keep_selection_visible(zCMenu& menu, const Layout& layout) {
    auto* active = menu.m_mainSel >= 0 && menu.m_mainSel < menu.m_listItems.GetNum() ? menu.GetActiveItem() : nullptr;
    for (int i = 0; i < layout.count; ++i) {
        if (layout.rows[i].label != active) continue;
        const int visible = std::clamp(i, first_row, layout.last_visible() - 1);
        if (visible != i) menu.SetActiveItem(layout.rows[visible].label);
        break;
    }
    last_selection = menu.m_mainSel;
}

struct ColorSample {
    int r{}, g{}, b{}, weight{};

    void add(minimap::Texel pixel, bool accent = false) {
        if (pixel.alpha < 32) return;
        const auto [red, green, blue] = pixel.color;
        // Favor colored accents over black outlines and white highlights.
        const auto [low, high] = (std::minmax)({red, green, blue});
        const int w = pixel.alpha * (accent ? 1 + (high - low) / 16 : 1);
        r += red * w;
        g += green * w;
        b += blue * w;
        weight += w;
    }

    zCOLOR color(int min_light, int max_light) const {
        const int red = r / weight, green = g / weight, blue = b / weight;
        const int light = (3 * red + 6 * green + blue) / 10;
        const int target = std::clamp(light, min_light, max_light);
        const auto channel = [&](int c) {
            if (target == light) return c;
            if (target < light) return c * target / light;
            return c + (255 - c) * (target - light) / (255 - light);
        };
        return zCOLOR(channel(red), channel(green), channel(blue), 255);
    }
};

ScrollbarColors sample_scrollbar_colors(const Layout& layout) {
    const char* choice = nullptr;
    const char* grip = nullptr;
    for (int i = 0; i < layout.count && (!choice || !grip); ++i) {
        auto& control = *layout.rows[i].control;
        const auto type = control.GetType();
        if (type == MENU_ITEM_CHOICEBOX) choice = control.m_parBackPic.ToChar();
        if (type == MENU_ITEM_SLIDER) grip = control.m_parUserString[0].ToChar();
    }
    const auto button = read_compiled_world_texture(compiled_texture_name(choice), nullptr, true);
    const auto handle = read_compiled_world_texture(compiled_texture_name(grip), nullptr, true);
    ColorSample track, edge, thumb;
    for (int y = 0; y < 32; ++y) {
        for (int x = 0; x < 32; ++x) {
            const double u = (x + 0.5) / 32, v = (y + 0.5) / 32;
            thumb.add(handle.sample_repeat(u, v), true);
            // Skip the decorative arrows at the ends of the choice box.
            if (u < 0.2 || u > 0.8) continue;
            if (v < 0.15 || v > 0.85) edge.add(button.sample_repeat(u, v), true);
            if (v > 0.35 && v < 0.65) track.add(button.sample_repeat(u, v));
        }
    }
    if (!edge.weight) edge = thumb;
    if (!thumb.weight) thumb = edge;
    return {track.weight ? track.color(0, 50) : zCOLOR(20, 15, 10, 255),
            edge.weight ? edge.color(85, 145) : zCOLOR(106, 80, 46, 255),
            thumb.weight ? thumb.color(145, 215) : zCOLOR(235, 190, 113, 255)};
}

class SettingsListOverlay final : public zCView {
public:
    explicit SettingsListOverlay(const Layout& layout) : zCView(0, 0, 8192, 8192), layout_(layout) {}

    void print_heading(zCMenuItem& item, int y) {
        auto* font = item.m_pFont ? item.m_pFont : item.font;
        if (!font) return;
        SetFont(font);
        Print(anx(item.pposx - pposx), any(y - pposy), item.GetText(0));
    }

    void print_label(const Row& row, int y) {
        const auto& item = *row.label;
        auto* font = item.active && item.m_pFontSel ? item.m_pFontSel : item.m_pFont;
        if (!font) font = item.font;
        if (!font) return;
        SetFont(font);
        const int line_height = font_height(item);
        for (const auto& line : row.wrapped_label) {
            Print(anx(item.pposx - pposx), any(y - pposy), zSTRING(line.c_str()));
            y += line_height;
        }
    }

    void DrawItems() override {
        zCView::DrawItems();
        if (!zrenderer || !layout_.max_first) return;
        if (end_frame_hook) {
            draw_settings_scrollbar(*zrenderer);
            return;
        }
        const int left = layout_.bar_left;
        const int right = left + layout_.bar_width;
        const int y = layout_.thumb_y();
        const auto& [track, edge, thumb] = *scrollbar_colors;
        const int inset = layout_.bar_width >= 4 ? 1 : 0;
        for (int x = left; x < right; ++x) {
            const auto color = x == left || x == right - 1 ? edge : track;
            zrenderer->DrawLine(float(x), float(layout_.top), float(x), float(layout_.bottom - 1), color);
        }
        for (int x = left + inset; x < right - inset; ++x)
            zrenderer->DrawLine(float(x), float(y), float(x), float(y + layout_.thumb_height - 1), thumb);
        for (const int edge_y : {layout_.top, layout_.bottom - 1})
            zrenderer->DrawLine(float(left), float(edge_y), float(right - 1), float(edge_y), edge);
    }

private:
    const Layout& layout_;
};

void __fastcall on_end_frame(zCRnd_D3D* renderer, void*) {
    if (renderer == zrenderer && scrollbar_menu && scrollbar_menu == zCMenu::GetActive() &&
        scrollbar.top < scrollbar.bottom) draw_settings_scrollbar(*renderer);
    original_end_frame(renderer);
}

bool configure_end_frame(bool install) noexcept {
    if (DetourTransactionBegin() != NO_ERROR) return false;
    auto error = DetourUpdateThread(GetCurrentThread());
    if (error == NO_ERROR) {
        auto* target = reinterpret_cast<void**>(&original_end_frame);
        auto* replacement = reinterpret_cast<void*>(&on_end_frame);
        error = install ? DetourAttach(target, replacement) : DetourDetach(target, replacement);
    }
    if (error == NO_ERROR) return DetourTransactionCommit() == NO_ERROR;
    DetourTransactionAbort();
    return false;
}
// GD3D11 can cover the menu pass while composing its frame. Repeat the draw
// before presentation so the scrollbar stays above the live preview.
void draw_settings_scrollbar(zCRenderer& renderer) {
    if (!scrollbar_ink) {
        constexpr int side = 16;
        std::array<minimap::Rgb, side * side> pixels;
        pixels.fill({255, 255, 255});
        scrollbar_ink = upload_world_map_rgb(pixels.data(), side);
        if (!scrollbar_ink) return;
    }
    const auto alpha = renderer.GetAlphaBlendFunc();
    const auto depth_compare = renderer.GetZBufferCompare();
    const auto depth_write = renderer.GetZBufferWriteEnabled();
    const auto fog = renderer.GetFog();
    renderer.SetZBufferWriteEnabled(false);
    renderer.SetZBufferCompare(zRND_ZBUFFER_CMP_ALWAYS);
    renderer.SetFog(false);
    renderer.SetAlphaBlendFunc(zRND_ALPHA_FUNC_NONE);
    const auto fill = [&](int x1, int y1, int x2, int y2, zCOLOR color) {
        if (x1 >= x2 || y1 >= y2) return;
        const auto vertex = [&](int x, int y) {
            return zTRndSimpleVertex{zVEC2(float(x), float(y)), 1.0f, zVEC2(0.5f, 0.5f), color};
        };
        zTRndSimpleVertex quad[]{vertex(x1, y1), vertex(x2, y1), vertex(x2, y2), vertex(x1, y2)};
        renderer.DrawPolySimple(scrollbar_ink, quad, int(std::size(quad)));
    };
    const auto [left, right, top, bottom, thumb_y, thumb_height] = scrollbar;
    const int inset = (std::max)(1, (right - left) / 8);
    const auto& [track, edge, thumb] = *scrollbar_colors;
    fill(left, top, right, bottom, edge);
    fill(left + inset, top + inset, right - inset, bottom - inset, track);
    fill(left + inset, (std::max)(thumb_y, top + inset), right - inset,
         (std::min)(thumb_y + thumb_height, bottom - inset), thumb);
    renderer.SetAlphaBlendFunc(alpha);
    renderer.SetFog(fog);
    renderer.SetZBufferCompare(depth_compare);
    renderer.SetZBufferWriteEnabled(depth_write);
}
}

void install_settings_scrollbar_draw() noexcept {
    if (end_frame_hook) return;
    // The native renderer paints the control in SettingsListOverlay. Only
    // install the presentation workaround when GD3D11's G2A module is loaded.
    if (!GetModuleHandleW(L"g2a.dll") && !GetModuleHandleW(L"g2a_avx.dll") &&
        !GetModuleHandleW(L"g2a_avx2.dll")) {
        log_line("union-hud: scrollbar uses menu draw pass");
        return;
    }

    original_end_frame = reinterpret_cast<EndFrame>(SIGNATURE_OF(&zCRnd_D3D::EndFrame));
    end_frame_hook = configure_end_frame(true);
    log_line(end_frame_hook ? "union-hud: scrollbar presentation hook installed"
                            : "union-hud: scrollbar presentation hook failed");
}

void remove_settings_scrollbar_draw() noexcept {
    if (end_frame_hook && configure_end_frame(false)) end_frame_hook = false;
    reset_settings_menu_scroll();
}

void reset_settings_menu_scroll() noexcept {
    first_row = 0;
    last_selection = -1;
    drag_offset = -1;
    scrollbar_menu = nullptr;
    scrollbar_colors.reset();
    scrollbar = {};
    if (auto* texture = std::exchange(scrollbar_ink, nullptr)) texture->Release();
}

bool scroll_settings_menu(zCMenu& menu, int key) {
    const bool wheel = key == MOUSE_WHEELUP || key == MOUSE_WHEELDOWN;
    if (!wheel && key != MOUSE_BUTTONLEFT) return false;
    const auto layout = measure(menu);
    if (!layout.count) return false;
    first_row = std::clamp(first_row, 0, layout.max_first);
    if (wheel) {
        if (!layout.max_first) return false;
        first_row = std::clamp(first_row + (key == MOUSE_WHEELDOWN ? 1 : -1), 0, layout.max_first);
        keep_selection_visible(menu, layout);
        return true;
    }

    POINT cursor{};
    if (!cursor_position(cursor)) return false;
    if (layout.max_first && cursor.x >= layout.bar_left && cursor.x < layout.bar_left + layout.bar_width &&
        cursor.y >= layout.top && cursor.y < layout.bottom) {
        const int thumb = layout.thumb_y();
        drag_offset = cursor.y >= thumb && cursor.y < thumb + layout.thumb_height
            ? cursor.y - thumb : layout.thumb_height / 2;
        drag_to(layout, cursor.y);
        keep_selection_visible(menu, layout);
        return true;
    }
    if (cursor.x < layout.left || cursor.x > layout.right) return true;
    for (int i = first_row; i < layout.last_visible(); ++i) {
        const auto& row = layout.rows[i];
        const int y = layout.top + row.start - layout.rows[first_row].start;
        if (cursor.y >= y + row.heading_height && cursor.y < y + row.height && cursor.y < layout.bottom) {
            menu.SetActiveItem(row.label);
            return false;
        }
    }
    if (cursor.y >= layout.back_y && cursor.y < layout.back_y + font_height(*layout.back)) {
        menu.SetActiveItem(layout.back);
        return false;
    }
    return true;
}

void render_settings_menu(zCMenu& menu, SettingsMenuRender render) {
    // Rebuilding the live minimap preview inserts a new screen child. Keep
    // that child behind the settings window, even while changing size or side.
    auto* window = menu.m_pWindow;
    if (screen && window && window->owner == screen && !(window->flags & VIEW_STAYONTOP)) {
        screen->RemoveItem(window);
        screen->InsertItem(window, TRUE);
    }

    const auto layout = measure(menu);
    if (!layout.count) {
        scrollbar = {};
        render(&menu);
        return;
    }
    first_row = std::clamp(first_row, 0, layout.max_first);
    POINT cursor{};
    if (drag_offset >= 0 && layout.max_first && (GetAsyncKeyState(VK_LBUTTON) & 0x8000) && cursor_position(cursor)) {
        drag_to(layout, cursor.y);
        keep_selection_visible(menu, layout);
    } else {
        drag_offset = -1;
        const int selection = menu.m_mainSel;
        if (selection != last_selection) {
            last_selection = selection;
            auto* active = selection >= 0 && selection < menu.m_listItems.GetNum() ? menu.GetActiveItem() : nullptr;
            for (int i = 0; i < layout.count; ++i) {
                if (layout.rows[i].label != active) continue;
                if (i < first_row) first_row = i;
                while (i >= layout.last_visible() && first_row < layout.max_first) ++first_row;
                break;
            }
        }
    }

    scrollbar_menu = &menu;
    scrollbar = {};
    if (layout.max_first) {
        if (!scrollbar_colors) scrollbar_colors = sample_scrollbar_colors(layout);
        scrollbar = {layout.bar_left, layout.bar_left + layout.bar_width, layout.top, layout.bottom,
                     layout.thumb_y(), layout.thumb_height};
    }
    std::array<ItemPlacement, MAX_ITEMS> labels, controls, headings;
    ItemPlacement back;
    SettingsListOverlay overlay(layout);
    auto& panel = *menu.m_pInnerWindow;
    panel.InsertItem(&overlay);
    back.save(*layout.back);
    move_y(*layout.back, layout.back_y);
    const int end = layout.last_visible();
    for (int i = 0; i < layout.count; ++i) {
        const auto& row = layout.rows[i];
        auto& label = *row.label;
        auto& control = *row.control;
        labels[i].save(label);
        controls[i].save(control);
        const bool visible = i >= first_row && i < end;
        const int row_y = layout.top + row.start - layout.rows[first_row].start;
        if (row.heading) {
            // The font can be taller than the native menu item's text box.
            headings[i].save(*row.heading);
            if (visible) overlay.print_heading(*row.heading, row_y);
            headings[i].hide();
        }
        if (!visible) {
            labels[i].hide();
            controls[i].hide();
            continue;
        }
        const int y = row_y + row.heading_height;
        if (row.wrapped_label.empty()) {
            move_y(label, y);
        } else {
            overlay.print_label(row, y);
            labels[i].hide();
        }
        move_y(control, y + ((std::max)(row.label_height, control.psizey) - control.psizey) / 2);
    }

    render(&menu);
    panel.RemoveItem(&overlay);
}
}
