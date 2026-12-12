#include "localization/language.hpp"

#include <iostream>

int main() {
    using namespace bettermap::language;
    using namespace std::literals;
    initialize("POL", "auto");
    if (display_name() != "Auto (Polski)" || tr("Language") != "J\xEAzyk"sv) return 1;
    if (cycle(-1) != "hu"sv || cycle(1) != "auto"sv || tr("Enemies") != "Wrogowie"sv) return 2;
    for (auto code : {"en", "pl", "de", "ru", "uk", "cs", "es", "it", "fr", "hu"}) {
        if (cycle(1) != std::string_view(code)) return 3;
        const auto name = display_name();
        const std::string text = tr("Find a character");
        initialize("POL", code);
        if (name != display_name() || text != tr("Find a character") ||
            text.find('?') != text.npos || (code != "en"sv && text == "Find a character")) {
            std::cerr << "Invalid translation or encoding: " << code << '\n';
            return 4;
        }
    }
    for (auto code : {"", "xyz", "pt-BR"}) {
        initialize(code, "auto");
        if (display_name() != "Auto (English)" || tr("Language") != "Language"sv) return 5;
    }
    initialize("RUS", "auto");
    if (tr("Map") != "\xCA\xE0\xF0\xF2\xE0"sv) return 6;
    initialize("DEU", "pl");
    if (tr("Language") != "Jezyk"sv || tr("Missing entry") != "Missing entry"sv) return 7;
    initialize("uk-UA", "auto");
    if (tr("Map") != "\xCC\xE0\xEF\xE0"sv) return 8;
}
