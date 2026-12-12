#include "localization/language.hpp"

#include <Windows.h>
#include <algorithm>
#include <iterator>
#include <map>

namespace bettermap::language {
namespace {
struct Language {
    const char* code;
    const char* iso;
    const wchar_t* name;
    unsigned page;
};
constexpr Language languages[]{
    {"en", "eng", L"English", 1252}, {"pl", "pol", L"Polski", 1250},
    {"de", "deu", L"Deutsch", 1252}, {"ru", "rus", L"Русский", 1251},
    {"uk", "ukr", L"Українська", 1251}, {"cs", "ces", L"Čeština", 1250},
    {"es", "spa", L"Español", 1252}, {"it", "ita", L"Italiano", 1252},
    {"fr", "fra", L"Français", 1252}, {"hu", "hun", L"Magyar", 1250},
};
constexpr std::wstring_view catalog[]{
#include "catalog.inc"
};
constexpr int count = int(std::size(languages));
constexpr int automatic = -1;
int detected{}, selected = automatic;
std::string label;
std::map<std::string, std::string, std::less<>> translations;

int identify(std::string_view value) {
    std::string code(value.substr(0, value.find_first_of("-_ \t;")));
    for (auto& ch : code) if (ch >= 'A' && ch <= 'Z') ch += 'a' - 'A';
    if (code == "ger") code = "de";
    if (code == "cze" || code == "cz") code = "cs";
    if (code == "fre") code = "fr";
    if (code == "ua") code = "uk";
    if (code == "esp") code = "es";
    for (int i = 0; i < count; ++i)
        if (code == languages[i].code || code == languages[i].iso) return i;
    return 0;
}

constexpr std::wstring_view field(std::wstring_view row, int column) {
    while (column-- > 0) row.remove_prefix(row.find(L';') + 1);
    return row.substr(0, row.find(L';'));
}

// Choice order is persisted by Gothic as an index, so every language needs
// the same number of alternatives even when a whole entry falls back to EN.
static_assert([] {
    for (auto row : catalog) {
        if (std::count(row.begin(), row.end(), L';') != count - 1) return false;
        const auto key = field(row, 0);
        if (key.empty()) return false;
        for (int i = 1; i < count; ++i) {
            const auto text = field(row, i);
            if (!text.empty() && std::count(text.begin(), text.end(), L'|') !=
                std::count(key.begin(), key.end(), L'|')) return false;
        }
    }
    return true;
}());

// Gothic indexes a single 8-bit font atlas. Changing the UI language does
// not change that atlas. Use readable Latin spelling on non-Cyrillic fonts.
std::string encode(std::wstring_view text) {
    const auto page = languages[detected].page;
    constexpr std::wstring_view letters = L"абвгдеёжзийклмнопрстуфхцчшщъыьэюяіїєґ";
    constexpr const char* latin[]{"a","b","v","g","d","e","yo","zh","z","i","y","k","l","m","n",
        "o","p","r","s","t","u","f","kh","ts","ch","sh","shch","","y","","e","yu","ya","i","yi","ye","g"};
    static_assert(letters.size() == std::size(latin));
    std::string result;
    for (wchar_t ch : text) {
        if (ch < 128) {
            result += static_cast<char>(ch);
            continue;
        }
        if (page != 1251 && ch >= 0x400 && ch < 0x500) {
            const wchar_t lower = ch >= L'А' && ch <= L'Я' ? ch + 32 :
                ch == L'Ґ' ? L'ґ' : ch < L'А' ? ch + 80 : ch;
            const auto index = letters.find(lower);
            if (index != letters.npos) {
                std::string syllable = latin[index];
                if (ch != lower && !syllable.empty()) syllable.front() -= 'a' - 'A';
                result += syllable;
                continue;
            }
        }
        char byte{};
        BOOL missing{};
        if (!WideCharToMultiByte(page, 0, &ch, 1, &byte, 1, nullptr, &missing) || missing) {
            wchar_t base[4]{};
            if (ch == L'ł' || ch == L'Ł') byte = ch == L'ł' ? 'l' : 'L';
            else if (ch == L'ß') { result += "ss"; continue; }
            else if (FoldStringW(MAP_COMPOSITE, &ch, 1, base, 4) && base[0] < 128) byte = char(base[0]);
            else byte = '?';
        }
        result += byte;
    }
    return result;
}

void refresh() {
    const int active = selected == automatic ? detected : selected;
    label = encode(languages[active].name);
    if (selected == automatic) label = "Auto (" + label + ")";
    translations.clear();
    for (auto row : catalog) {
        const auto key = field(row, 0);
        const auto value = field(row, active);
        if (!value.empty()) translations.emplace(encode(key), encode(value));
    }
}
}

void initialize(std::string_view game, std::string_view preference) {
    detected = identify(game);
    selected = preference.empty() || preference == "auto" ? automatic : identify(preference);
    refresh();
}

const char* cycle(int direction) {
    selected = (selected + 1 + direction + count + 1) % (count + 1) - 1;
    refresh();
    return selected == automatic ? "auto" : languages[selected].code;
}

const std::string& display_name() { return label; }

const char* tr(const char* english) {
    const auto it = translations.find(english);
    return it == translations.end() ? english : it->second.c_str();
}
}
