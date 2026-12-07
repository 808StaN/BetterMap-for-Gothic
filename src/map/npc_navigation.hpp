#pragma once

#include "map/preview.hpp"

#include <cmath>
#include <string>
#include <string_view>

namespace minimap {

// Gothic's Polish scripts and fonts use Windows-1250.
inline std::string npc_search_key(std::string_view text) {
    std::string key;
    key.reserve(text.size());
    bool space = false;
    for (unsigned char ch : text) {
        if (ch == ' ' || ch == '\t') {
            space = !key.empty();
            continue;
        }
        if (space) key += ' ';
        space = false;
        switch (ch) {
        case 0xA5: case 0xB9: ch = 'a'; break;
        case 0xC6: case 0xE6: ch = 'c'; break;
        case 0xCA: case 0xEA: ch = 'e'; break;
        case 0xA3: case 0xB3: ch = 'l'; break;
        case 0xD1: case 0xF1: ch = 'n'; break;
        case 0xD3: case 0xF3: ch = 'o'; break;
        case 0x8C: case 0x9C: ch = 's'; break;
        case 0x8F: case 0x9F: case 0xAF: case 0xBF: ch = 'z'; break;
        default:
            if (ch >= 'A' && ch <= 'Z') ch += 'a' - 'A';
        }
        key += char(ch);
    }
    return key;
}

inline bool npc_routine_active(int start, int end, int time) {
    return start < end ? time >= start && time < end : time >= start || time < end;
}

inline bool npc_route_target_moved(Vec3 previous, Vec3 current) {
    return std::hypot(previous.x - current.x, previous.z - current.z) >= 200 ||
        std::abs(previous.y - current.y) >= 100;
}

}
