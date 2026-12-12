#pragma once

#include <string>
#include <string_view>

namespace bettermap::language {
// Called on the game thread. Returned text remains valid until the next change.
void initialize(std::string_view game, std::string_view preference);
const char* cycle(int direction);
const std::string& display_name();
const char* tr(const char* english);
}
