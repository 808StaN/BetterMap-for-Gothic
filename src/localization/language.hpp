#pragma once

#include <string>
#include <string_view>

namespace bettermap::language {
// Called on the game thread. Returned text remains valid until the next change.
// Both operations return the concrete language code to persist.
const char* initialize(std::string_view game, std::string_view preference);
const char* cycle(int direction);
const std::string& display_name();
unsigned game_code_page();
const char* tr(const char* english);
}
