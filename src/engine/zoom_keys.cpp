#include <Windows.h>
#include <detours.h>
#include <ZenGin/zGothicAPI.h>

#include "core/log.hpp"
#include "engine/exploration.hpp"
#include "engine/settings_menu_scroll.hpp"
#include "engine/zoom_keys.hpp"
#include "localization/language.hpp"

#include <cstdio>
#include <cstring>
#include <optional>
#include <utility>

namespace BETTERMAP_ENGINE_NAMESPACE {
namespace {
using bettermap::language::tr;
namespace language = bettermap::language;
constexpr char settings_menu[] = "BETTERMAP:MENU_SETTINGS";
constexpr char radius_label[] = "BETTERMAP:MENUITEM_SETTINGS_EXPLORATIONRADIUS";
constexpr char radius_slider[] = "BETTERMAP:MENUITEM_SETTINGS_EXPLORATIONRADIUSSLIDER";
struct Binding {
    const char* legacy_option;
    const char* scan_code_option;
    const char* label_item;
    const char* value_item;
    int default_index;
};
constexpr Binding bindings[]{
    {"ZoomOutKey", "ZoomOutScanCode", "BETTERMAP:MENUITEM_SETTINGS_ZOOMOUT",
        "BETTERMAP:MENUITEM_SETTINGS_ZOOMOUTVALUE", 0},
    {"ZoomInKey", "ZoomInScanCode", "BETTERMAP:MENUITEM_SETTINGS_ZOOMIN",
        "BETTERMAP:MENUITEM_SETTINGS_ZOOMINVALUE", 1},
    {nullptr, "WorldMapScanCode", "BETTERMAP:MENUITEM_SETTINGS_WORLDMAP",
        "BETTERMAP:MENUITEM_SETTINGS_WORLDMAPVALUE", 0},
};
// Choice indices used before direct key assignment, including Off.
struct LegacyKey { int code; const char* name; };
constexpr LegacyKey legacy_keys[]{
    {KEY_PGUP, "Page Up"}, {KEY_PGDN, "Page Down"}, {KEY_HOME, "Home"}, {KEY_END, "End"},
    {KEY_INSERT, "Insert"}, {KEY_DELETE, "Delete"}, {KEY_ADD, "Num +"}, {KEY_SUBTRACT, "Num -"}, {0, "Off"},
};

using MenuEvent = int (__thiscall*)(zCMenu*, int);
MenuEvent original_menu_event{};
SettingsMenuRender original_menu_render{};
bool hook_installed{};
bool settings_visible{};
bool radius_initialized{};
std::optional<std::size_t> editing;
int activation_key{};

bool is_settings_menu(zCMenu* menu) {
    return menu && _stricmp(menu->GetName().ToChar(), settings_menu) == 0;
}

bool show_exploration_radius(int meters) {
    auto* label = zCMenuItem::GetByName(zSTRING(radius_label));
    auto* slider = static_cast<zCMenuItemSlider*>(zCMenuItem::GetByName(zSTRING(radius_slider)));
    if (!label || !label->owner || !slider || !slider->owner || !slider->slider) return false;
    char text[96];
    std::snprintf(text, sizeof(text), "%s: %d m", tr("Exploration Radius"), meters);
    label->SetText(zSTRING(text), 0, 1);
    slider->SetValue(float(meters - minimap::exploration_min_meters) /
        (minimap::exploration_max_meters - minimap::exploration_min_meters));
    return true;
}

bool adjust_exploration_radius(zCMenu& menu, int key) {
    if ((key != KEY_LEFT && key != KEY_RIGHT) || !zoptions) return false;
    const auto* active = menu.GetActiveItem();
    if (!active || active != zCMenuItem::GetByName(zSTRING(radius_label))) return false;
    const int previous_read_mode = std::exchange(zoptions->m_bReadTemp, 0);
    const int meters = read_exploration_radius();
    zoptions->m_bReadTemp = previous_read_mode;
    const int delta = key == KEY_LEFT ? -minimap::exploration_step_meters : minimap::exploration_step_meters;
    const int next = minimap::exploration_radius_meters(meters + delta);
    if (next != meters) {
        zoptions->WriteInt(zSTRING("BetterMap"), "ExplorationRadiusMeters", next, 0);
        show_exploration_radius(next);
    }
    return true;
}

bool is_keyboard_key(int key) {
    // Engine keyboard events use DirectInput scan codes. Mouse, controller
    // and key-release events occupy separate ranges.
    return key > 0 && key <= 0xff;
}

zSTRING key_name(int key) {
    if (!key) return zSTRING(tr("Off"));
    for (const auto& legacy : legacy_keys)
        if (key == legacy.code) return zSTRING(legacy.name);

    char name[64];
    // Bit 7 in a DirectInput scan code marks an extended key; Windows
    // expects the low seven bits and the extended flag in separate fields.
    const LONG scan = ((key & 0x7f) << 16) | ((key & 0x80) << 17);
    if (GetKeyNameTextA(scan, name, sizeof(name))) return zSTRING(name);
    auto engine_name = zCInput::GetNameByControlValue(static_cast<unsigned short>(key));
    if (engine_name.Length()) return engine_name;
    std::snprintf(name, sizeof(name), "%s 0x%02X", tr("Key code"), unsigned(key));
    return zSTRING(name);
}

void show_binding(std::size_t index, int key, const char* prompt = nullptr) {
    if (auto* value = zCMenuItem::GetByName(zSTRING(bindings[index].value_item)))
        value->SetText(prompt ? zSTRING(prompt) : key_name(key), 0, 1);
}

void localize_menu() {
    struct Entry { const char* suffix; const char* key; };
    static constexpr Entry entries[]{
        {"LANGUAGE", "Language"}, {"LANGUAGEVALUE", nullptr},
        {"EXPLORATIONMODEHEADING", "EXPLORATION"}, {"EXPLORATIONMODE", "Exploration Mode"},
        {"EXPLORATIONMODECHOICE", "Off|On"}, {"SHOWHEADING", "MINIMAP"},
        {"SHOW", "Show minimap"}, {"SHOWCHOICE", "Off|On"},
        {"POSITION", "Minimap position"}, {"POSITIONCHOICE", "Top right|Top left"},
        {"SIZE", "Minimap size"}, {"ORIENTATION", "Minimap orientation"},
        {"ORIENTATIONCHOICE", "Follow hero|North up"}, {"COMPASS", "Compass labels"},
        {"COMPASSCHOICE", "North only|All directions|None"}, {"INVENTORY", "During inventory"},
        {"INVENTORYCHOICE", "Move to left|Keep position|Hide"}, {"DIALOGUE", "During dialogue"},
        {"DIALOGUECHOICE", "Hide|Show"}, {"WORLDMAPHEADING", "CONTROLS"},
        {"WORLDMAP", "Open world map"}, {"ZOOMIN", "Zoom in key"}, {"ZOOMOUT", "Zoom out key"},
        {"ANIMATIONSHEADING", "APPEARANCE"}, {"ANIMATIONS", "Map animations"},
        {"ANIMATIONSCHOICE", "Off|On"}, {"INTERIORDIMMINGMODE", "Darken surroundings indoors"},
        {"INTERIORDIMMINGMODECHOICE", "World map|Minimap|Both|Off"}, {"INTERIORDIMMING", "Darkening strength"},
    };
    for (const auto& entry : entries) {
        const auto id = std::string("BETTERMAP:MENUITEM_SETTINGS_") + entry.suffix;
        if (auto* item = zCMenuItem::GetByName(zSTRING(id.c_str()))) {
            const zSTRING text(entry.key ? tr(entry.key) : language::display_name().c_str());
            // Choice boxes read the pipe-delimited script field by option index.
            if (entry.key && std::strchr(entry.key, '|')) item->m_parText[0] = text;
            item->SetText(text, 0, 1);
        }
    }
    const auto keys = read_map_keys();
    for (std::size_t i = 0; i < keys.size(); ++i)
        show_binding(i, keys[i], hook_installed ? nullptr : tr("Unavailable"));
    radius_initialized = false;
}

bool adjust_language(zCMenu& menu, int key) {
    if (!zoptions || (key != KEY_LEFT && key != KEY_RIGHT)) return false;
    auto* active = menu.GetActiveItem();
    if (!active || active != zCMenuItem::GetByName(zSTRING("BETTERMAP:MENUITEM_SETTINGS_LANGUAGE"))) return false;
    const auto code = language::cycle(key == KEY_LEFT ? -1 : 1);
    zoptions->WriteString(zSTRING("BetterMap"), "Language", zSTRING(code), 0);
    localize_menu();
    return true;
}

void check_activation_key_released() {
    if (activation_key && zinput && !zinput->KeyPressed(activation_key)) activation_key = 0;
}

bool consume_menu_key(zCMenu* menu, int key) {
    // Gothic's menu treats a left click like Enter on the selected row.
    const bool activate = key == KEY_RETURN || key == KEY_NUMPADENTER || key == MOUSE_BUTTONLEFT;
    if ((!editing && !activate) || !key || !zoptions || !zinput || !hWndApp || GetForegroundWindow() != hWndApp ||
        menu != zCMenu::GetActive() || !is_settings_menu(menu)) return false;

    if (!editing) {
        const auto* active = menu->GetActiveItem();
        if (!active) return false;
        for (std::size_t index = 0; index < std::size(bindings); ++index) {
            if (active == zCMenuItem::GetByName(zSTRING(bindings[index].label_item)) &&
                zCMenuItem::GetByName(zSTRING(bindings[index].value_item))) {
                editing = index;
                activation_key = is_keyboard_key(key) ? key : 0;
                show_binding(index, 0, tr("Press a key..."));
                zinput->ResetRepeatKey(1);
                return true;
            }
        }
        return false;
    }

    if (!is_keyboard_key(key)) return true;
    zinput->ResetRepeatKey(1);
    const auto index = *editing;
    const auto keys = read_map_keys();
    if (key == KEY_ESCAPE) {
        editing.reset();
        activation_key = 0;
        show_binding(index, keys[index]);
        return true;
    }
    // Resetting repeat does not discard an Enter already queued by the input
    // backend. Wait for the initiating press to end before accepting a bind.
    if (activation_key == key) return true;
    check_activation_key_released();
    if (activation_key) return true;

    if (key == KEY_BACKSPACE) key = 0;
    for (std::size_t other = 0; key && other < keys.size(); ++other) {
        if (other != index && keys[other] == key) {
            show_binding(index, 0, tr("Already used. Try again."));
            return true;
        }
    }

    const auto* option = bindings[index].scan_code_option;
    zoptions->WriteInt(zSTRING("BetterMap"), option, key, 0);
    char message[96];
    std::snprintf(message, sizeof(message), "union-hud: %s=%d", option, key);
    log_line(message);
    editing.reset();
    show_binding(index, key);
    return true;
}

int __fastcall on_menu_event(zCMenu* menu, void*, int key) {
    if (!editing && menu == zCMenu::GetActive() && is_settings_menu(menu) &&
        (scroll_settings_menu(*menu, key) || adjust_language(*menu, key) || adjust_exploration_radius(*menu, key)))
        return 1;
    return consume_menu_key(menu, key) ? 1 : original_menu_event(menu, key);
}

void __fastcall on_menu_render(zCMenu* menu, void*) {
    if (menu == zCMenu::GetActive() && is_settings_menu(menu)) render_settings_menu(*menu, original_menu_render);
    else original_menu_render(menu);
}

bool configure_hook(bool install) noexcept {
    if (DetourTransactionBegin() != NO_ERROR) return false;
    auto status = DetourUpdateThread(GetCurrentThread());
    if (status == NO_ERROR) {
        auto* target = reinterpret_cast<void**>(&original_menu_event);
        auto* replacement = reinterpret_cast<void*>(&on_menu_event);
        status = install ? DetourAttach(target, replacement) : DetourDetach(target, replacement);
    }
    if (status == NO_ERROR) {
        auto* target = reinterpret_cast<void**>(&original_menu_render);
        auto* replacement = reinterpret_cast<void*>(&on_menu_render);
        status = install ? DetourAttach(target, replacement) : DetourDetach(target, replacement);
    }
    if (status == NO_ERROR) return DetourTransactionCommit() == NO_ERROR;
    DetourTransactionAbort();
    return false;
}
}

std::array<int, 3> read_map_keys() {
    std::array keys{legacy_keys[0].code, legacy_keys[1].code, KEY_F7};
    if (!zoptions) return keys;
    const zSTRING section("BetterMap");
    const int previous_read_mode = std::exchange(zoptions->m_bReadTemp, 0);
    for (std::size_t index = 0; index < keys.size(); ++index) {
        const auto& binding = bindings[index];
        if (zoptions->EntryExists(section, binding.scan_code_option)) {
            const int key = zoptions->ReadInt(section, binding.scan_code_option, -1);
            if (!key || (is_keyboard_key(key) && key != KEY_ESCAPE && key != KEY_BACKSPACE)) {
                keys[index] = key;
                continue;
            }
        }
        if (binding.legacy_option) {
            const int choice = zoptions->ReadInt(section, binding.legacy_option, binding.default_index);
            const int valid_choice = choice >= 0 && choice < int(std::size(legacy_keys)) ? choice : binding.default_index;
            keys[index] = legacy_keys[valid_choice].code;
        } else if (keys[index] == keys[0] || keys[index] == keys[1]) {
            // Existing installations may already use F7 for a zoom shortcut.
            keys[index] = 0;
        }
    }
    zoptions->m_bReadTemp = previous_read_mode;
    return keys;
}

void install_zoom_key_menu_hook() noexcept {
    if (hook_installed) return;
    wchar_t path[MAX_PATH]{};
    char game[32]{};
    if (system_path(path, MAX_PATH, L"SystemPack.ini")) {
        wchar_t value[32]{};
        GetPrivateProfileStringW(L"CORE", L"Language", L"", value, 32, path);
        WideCharToMultiByte(CP_UTF8, 0, value, -1, game, sizeof(game), nullptr, nullptr);
    }
    const zSTRING section("BetterMap");
    const auto preference = zoptions && zoptions->EntryExists(section, "Language")
        ? zoptions->ReadString(section, "Language", "") : zSTRING("");
    const std::string_view saved = preference.Length() ? preference.ToChar() : "";
    const auto code = language::initialize(game, saved);
    if (zoptions && saved != code) zoptions->WriteString(section, "Language", zSTRING(code), 0);
    original_menu_event = reinterpret_cast<MenuEvent>(SIGNATURE_OF(&zCMenu::HandleEvent));
    original_menu_render = reinterpret_cast<SettingsMenuRender>(SIGNATURE_OF(&zCMenu::Render));
    hook_installed = configure_hook(true);
    log_line(hook_installed ? "union-hud: zoom key menu hook installed" : "union-hud: zoom key menu hook failed");
    if (hook_installed) install_settings_scrollbar_draw();
}

void remove_zoom_key_menu_hook() noexcept {
    remove_settings_scrollbar_draw();
    if (hook_installed && configure_hook(false)) hook_installed = false;
}

void update_zoom_key_menu() {
    // Union can invoke both loop callbacks while a menu is active.
    const bool visible = is_settings_menu(zCMenu::GetActive());
    if (!visible) {
        reset_settings_menu_scroll();
        editing.reset();
        activation_key = 0;
        radius_initialized = false;
    } else if (editing) {
        check_activation_key_released();
    } else if (!settings_visible) {
        localize_menu();
    }
    if (visible && !radius_initialized && zoptions) {
        const int previous_read_mode = std::exchange(zoptions->m_bReadTemp, 0);
        radius_initialized = show_exploration_radius(read_exploration_radius());
        zoptions->m_bReadTemp = previous_read_mode;
    }
    settings_visible = visible;
}
}
