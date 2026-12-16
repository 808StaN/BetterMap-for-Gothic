#pragma once

#include <cstring>
#include <span>

namespace minimap::treasure {
// Read the literal operands used by Daedalus without running a function,
// resolving script instances or touching the interpreter's stack pointer.
struct Instruction { unsigned char op{}; int value{}; };
inline constexpr int push_int = 64, push_var = 65, external = 62, assign = 9, assign_string = 70;

template<class Visit>
bool inspect(std::span<const unsigned char> code, Visit visit) {
    Instruction first{}, second{};
    while (!code.empty()) {
        Instruction next{code.front()};
        code = code.subspan(1);
        if (next.op == 60) return true;
        switch (next.op) {
        case 61: case external: case push_int: case push_var: case 67:
        case 75: case 76: case 80: case 245: {
            const unsigned size = next.op == 245 ? 5 : 4; // indexed variable has an extra byte
            if (code.size() < size) return false;
            std::memcpy(&next.value, code.data(), 4);
            code = code.subspan(size);
            break;
        }
        case 70: case 71: case 72: case 73: case 74: break;
        default:
            if (next.op > 33) return false;
        }
        if (second.op == push_var && (first.op == push_int || first.op == push_var))
            visit(first, second.value, next);
        first = second;
        second = next;
    }
    return false;
}
}
