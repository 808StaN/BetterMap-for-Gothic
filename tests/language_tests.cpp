#include "localization/language.hpp"

#include <iostream>

int main() {
    using namespace bettermap::language;
    using namespace std::literals;
    const auto saved = initialize("POL", "");
    if (saved != "pl"sv || display_name() != "Polski" || tr("Language") != "J\xEAzyk"sv) return 1;
    if (initialize("ENG", saved) != "pl"sv || tr("Enemies") != "Wrodzy"sv || tr("Non-enemies") != "Niewrodzy"sv) return 2;
    if (initialize("POL", "auto") != "pl"sv || cycle(-1) != "en"sv || cycle(-1) != "hu"sv) return 9;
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
        if (initialize(code, "") != "en"sv || display_name() != "English" || tr("Language") != "Language"sv) return 5;
    }
    initialize("RUS", "auto");
    if (tr("Map") != "\xCA\xE0\xF0\xF2\xE0"sv) return 6;
    initialize("DEU", "pl");
    if (tr("Language") != "Jezyk"sv || tr("Missing entry") != "Missing entry"sv) return 7;
    initialize("uk-UA", "auto");
    if (tr("Map") != "\xCC\xE0\xEF\xE0"sv) return 8;
}
