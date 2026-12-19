#pragma once

#include <array>
#include <cstring>
#include <optional>
#include <span>
#include <string_view>

namespace minimap::services {
using Code = std::span<const unsigned char>;

inline bool operand(Code& code, int& value) {
    if (code.size() < 4) return false;
    std::memcpy(&value, code.data(), 4);
    code = code.subspan(4);
    return true;
}

// Only follow successful guards to a return. Never execute assignments, calls
// into scripts or jumps to another block, even for apparently harmless dialogs.
template<class Name, class Read, class Query>
bool available(Code code, Name name, Read read, Query query, int dialog, bool& trade) {
    std::array<int, 32> stack{};
    unsigned depth{};
    while (!code.empty()) {
        const auto op = code.front();
        code = code.subspan(1);
        if (op == 60) return depth == 1 && stack[0] != 0;
        int arg{};
        if (op == 76) {
            if (!operand(code, arg) || depth != 1 || !stack[0]) return false;
            depth = 0;
        } else if (op == 67 || op == 80) {
            if (!operand(code, arg)) return false;
            // A condition can change its own trade flag. Only update the local copy.
            if (op == 80 && arg == dialog && dialog >= 0) {
                if (depth != 1 || code.empty() || code.front() != 65) return false;
                code = code.subspan(1);
                if (!operand(code, arg) || name(arg) != "C_INFO.TRADE" || code.empty() || code.front() != 9) return false;
                code = code.subspan(1);
                trade = stack[--depth] != 0;
                continue;
            }
            if (name(arg) != "OTHER" && name(arg) != "HERO") return false;
            if (op == 80) {
                if (code.empty() || code.front() != 65) return false;
                code = code.subspan(1);
                if (!operand(code, arg) || name(arg) != "C_NPC.GUILD" || depth == stack.size()) return false;
                const auto guild = query("C_NPC.GUILD", 0);
                if (!guild) return false;
                stack[depth++] = *guild;
            } else {
                if (code.empty() || (code.front() != 64 && code.front() != 65)) return false;
                const auto push = code.front();
                code = code.subspan(1);
                if (!operand(code, arg)) return false;
                const auto value = push == 64 ? std::optional<int>{arg} : read(arg, 0);
                if (!value || code.empty() || code.front() != 62 || depth == stack.size()) return false;
                code = code.subspan(1);
                if (!operand(code, arg)) return false;
                const auto result = query(name(arg), *value);
                if (!result) return false;
                stack[depth++] = *result;
            }
        } else if (op == 64 || op == 65 || op == 245) {
            if (!operand(code, arg) || depth == stack.size()) return false;
            int index{};
            if (op == 245) {
                if (code.empty()) return false;
                index = code.front();
                code = code.subspan(1);
            }
            const auto value = op == 64 ? std::optional<int>{arg} : read(arg, index);
            if (!value) return false;
            stack[depth++] = *value;
        } else {
            if (depth < 2) return false;
            const int lhs = stack[--depth]; // Daedalus pushes the right operand first.
            int& rhs = stack[depth - 1];
            switch (op) {
            case 7: rhs = lhs < rhs; break;
            case 8: rhs = lhs > rhs; break;
            case 11: rhs = lhs || rhs; break;
            case 12: rhs = lhs && rhs; break;
            case 15: rhs = lhs <= rhs; break;
            case 16: rhs = lhs == rhs; break;
            case 17: rhs = lhs != rhs; break;
            case 18: rhs = lhs >= rhs; break;
            default: return false;
            }
        }
    }
    return false;
}

inline const char* lesson(std::string_view dialog) {
    // Verified G2A dialogue instances. Avoid guessing from translated dialogue text.
    if (dialog == "DIA_HARAD_TEACHSMITH" || dialog == "DIA_BENNET_TEACHCOMMON" ||
        dialog == "DIA_DOBAR_TEACH") return "Smithing";
    if (dialog == "DIA_SAGITTA_TEACH" || dialog == "DIA_CONSTANTINO_TEACH" ||
        dialog == "DIA_IGNAZ_TEACH" || dialog == "DIA_NEORAS_TEACH" ||
        dialog == "DIA_RIORDIAN_ADW_TEACHALCHEMY") return "Alchemy";
    if (dialog == "DIA_THORBEN_TEACH" || dialog == "DIA_RAMIREZ_TEACH") return "Lockpicking";
    if (dialog == "DIA_BARTOK_TEACHSNEAK") return "Sneaking";
    if (dialog == "DIA_BOSPER_TEACHFUR") return "Skinning";
    if (dialog == "DIA_GAAN_TEACHHUNTING" || dialog == "DIA_GROM_TEACHHUNTING" ||
        dialog == "DIA_GRIMBALD_TEACHHUNTING" || dialog == "DIA_GESTATH_TEACHHUNTING" ||
        dialog == "DIA_TALBIN_TEACHHUNTING") return "Hunting";
    return nullptr;
}

template<class Name, class Add>
void lesson_choices(Code code, Name name, Add add) {
    // Stop at the first branch: subsequent choices may have their own requirements.
    const char* pending{};
    while (!code.empty()) {
        const auto op = code.front();
        code = code.subspan(1);
        if (op == 9 || op == 2) continue;
        if (op != 61 && op != 62 && op != 64 && op != 65 && op != 67 && op != 80 && op != 245) return;
        int arg{};
        if (!operand(code, arg)) return;
        if (op == 245) {
            if (code.empty()) return;
            code = code.subspan(1);
        }
        if (op == 62) {
            if (pending && name(arg) == "INFO_ADDCHOICE") add(pending);
            pending = nullptr;
        }
        if (op != 65) continue;
        const auto key = name(arg);
        if (key == "PRINT_LEARNSTR1") pending = "Strength";
        if (key == "PRINT_LEARNDEX1") pending = "Dexterity";
        if (key == "PRINT_LEARNMANA1") pending = "Mana";
        if (key == "PRINT_LEARN1H1") pending = "One-handed";
        if (key == "PRINT_LEARN2H1") pending = "Two-handed";
        if (key == "PRINT_LEARNBOW1") pending = "Bow";
        if (key == "PRINT_LEARNCROSSBOW1") pending = "Crossbow";
    }
}
}
