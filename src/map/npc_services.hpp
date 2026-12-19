#pragma once

#include <array>
#include <cstring>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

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
std::optional<bool> evaluate(Code code, Name name, Read read, Query query, int dialog, bool& trade) {
    std::array<int, 32> stack{};
    unsigned depth{};
    while (!code.empty()) {
        const auto op = code.front();
        code = code.subspan(1);
        if (op == 60 && dialog >= 0) return depth == 1 && stack[0] != 0;
        int arg{};
        if (op == 76 && dialog >= 0) {
            if (!operand(code, arg) || depth != 1) return {};
            if (!stack[0]) return false;
            depth = 0;
        } else if (op == 67 || op == 80) {
            if (!operand(code, arg)) return {};
            // A condition can change its own trade flag. Only update the local copy.
            if (op == 80 && arg == dialog && dialog >= 0) {
                if (depth != 1 || code.empty() || code.front() != 65) return {};
                code = code.subspan(1);
                if (!operand(code, arg) || name(arg) != "C_INFO.TRADE" || code.empty() || code.front() != 9) return {};
                code = code.subspan(1);
                trade = stack[--depth] != 0;
                continue;
            }
            if (name(arg) != "OTHER" && name(arg) != "HERO") return {};
            if (op == 80) {
                if (code.empty() || (code.front() != 65 && code.front() != 245)) return {};
                const bool indexed = code.front() == 245;
                code = code.subspan(1);
                if (!operand(code, arg) || depth == stack.size()) return {};
                int index{};
                if (indexed) {
                    if (code.empty()) return {};
                    index = code.front();
                    code = code.subspan(1);
                }
                const auto field = query(name(arg), index);
                if (!field) return {};
                stack[depth++] = *field;
            } else {
                if (code.empty() || (code.front() != 64 && code.front() != 65)) return {};
                const auto push = code.front();
                code = code.subspan(1);
                if (!operand(code, arg)) return {};
                const auto value = push == 64 ? std::optional<int>{arg} : read(arg, 0);
                if (!value || code.empty() || code.front() != 62 || depth == stack.size()) return {};
                code = code.subspan(1);
                if (!operand(code, arg)) return {};
                const auto result = query(name(arg), *value);
                if (!result) return {};
                stack[depth++] = *result;
            }
        } else if (op == 64 || op == 65 || op == 245) {
            if (!operand(code, arg) || depth == stack.size()) return {};
            int index{};
            if (op == 245) {
                if (code.empty()) return {};
                index = code.front();
                code = code.subspan(1);
            }
            const auto value = op == 64 ? std::optional<int>{arg} : read(arg, index);
            if (!value) return {};
            stack[depth++] = *value;
        } else if (op == 32 && depth) {
            stack[depth - 1] = !stack[depth - 1];
        } else {
            if (depth < 2) return {};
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
            default: return {};
            }
        }
    }
    if (dialog < 0 && depth == 1) return stack[0] != 0;
    return {};
}

template<class Name, class Read, class Query>
bool available(Code code, Name name, Read read, Query query, int dialog, bool& trade) {
    return evaluate(code, name, read, query, dialog, trade).value_or(false);
}

struct Function {
    std::string_view name;
    Code code;
    int start{};
    bool returns{};
    bool takes_arguments{};
};

struct Lessons {
    bool teaches{};
    std::vector<std::string> choices;
};

struct Instruction {
    unsigned op{};
    int arg{};
    unsigned index{};
};

inline bool next_instruction(Code& code, Instruction& instruction) {
    if (code.empty()) return false;
    instruction = {code.front()};
    code = code.subspan(1);
    const auto op = instruction.op;
    if (op <= 33 || op == 60 || (op >= 70 && op <= 74)) return true;
    if ((op != 61 && op != 62 && op != 64 && op != 65 && op != 67 &&
            op != 75 && op != 76 && op != 80 && op != 245) || !operand(code, instruction.arg)) return false;
    if (op == 245) {
        if (code.empty()) return false;
        instruction.index = code.front();
        code = code.subspan(1);
    }
    return true;
}

template<class Resolve>
bool checks_unlearned(Code code, int flag, Resolve& resolve) {
    Instruction first, second;
    for (Instruction current; next_instruction(code, current) && current.op != 60;) {
        const auto variable = [flag](Instruction op) { return op.op == 65 && op.arg == flag; };
        const auto zero = [&](Instruction op) {
            return (op.op == 64 && op.arg == 0) || (op.op == 65 && resolve(false, op.arg).name == "FALSE");
        };
        if ((current.op == 32 && variable(second)) ||
            (current.op == 16 && ((variable(second) && zero(first)) || (variable(first) && zero(second))))) return true;
        first = second;
        second = current;
    }
    return false;
}

template<class Resolve>
bool spends_learning_points(Code expression, unsigned assignment, Resolve& resolve) {
    // shortcut: recognize a literal debit to the hero's LP, not computed prices.
    Instruction amount, instance, field;
    if (!next_instruction(expression, amount) || amount.op != 64 || amount.arg <= 0 ||
        !next_instruction(expression, instance) || instance.op != 80 ||
        !next_instruction(expression, field) || field.op != 65 ||
        resolve(false, field.arg).name != "C_NPC.LP") return false;
    const auto actor = resolve(false, instance.arg).name;
    if (actor != "HERO" && actor != "OTHER") return false;
    if (assignment == 20) return expression.empty();
    Instruction subtract, target, member;
    return assignment == 9 && next_instruction(expression, subtract) && subtract.op == 1 &&
        next_instruction(expression, target) && target.op == 80 && target.arg == instance.arg &&
        next_instruction(expression, member) && member.op == 65 && member.arg == field.arg && expression.empty();
}

template<class Resolve, class Text, class Condition>
void inspect_lessons(Function action, int dialog, Resolve& resolve, Text& text, Condition& condition,
        Lessons& result, int& budget, Code prerequisite = {}, int depth = 0, bool callback = false) {
    // shortcut: inspect bounded, forward-only paths; stop when a guard needs unsupported script state.
    if (depth == 6) return;
    auto code = action.code;
    auto statement = code;
    Code active_guard;
    int guard_end{};
    bool spent_learning_points{};
    Instruction first, label, previous;
    unsigned tokens{}, formatted_label_end{};
    for (Instruction current; budget > 0 && !code.empty();) {
        --budget;
        const auto before = code;
        if (action.code.size() - before.size() >= std::size_t(guard_end)) active_guard = {};
        if (!next_instruction(code, current) || current.op == 60) return;
        if (current.op == 75 || current.op == 76) {
            const auto expression = statement.first(statement.size() - before.size());
            const auto passes = current.op == 75 ? std::optional<bool>{false} :
                condition(expression);
            if (!passes) return;
            if (current.arg < action.start) return;
            const auto target = std::size_t(current.arg - action.start);
            if (target < action.code.size() - code.size() || target >= action.code.size()) return;
            if (*passes) {
                active_guard = expression;
                guard_end = int(target);
            } else {
                code = action.code.subspan(target);
            }
        } else if (current.op == 61 || current.op == 62) {
            const auto callee = resolve(current.op == 61, current.arg);
            if (callee.name.empty()) return;
            const auto target = first.op == 67 ? resolve(false, first.arg).name : std::string_view{};
            if (callee.name.starts_with("B_TEACHPLAYER") || callee.name == "B_TEACHATTRIBUTEPOINTS" ||
                callee.name == "B_TEACHFIGHTTALENTPERCENT" || callee.name == "B_TEACHTHIEFTALENT" ||
                callee.name == "B_TEACHMAGICCIRCLE" ||
                ((target == "OTHER" || target == "HERO") &&
                    (callee.name == "NPC_SETTALENTSKILL" || callee.name == "NPC_SETTALENTVALUE" ||
                        callee.name == "B_GIVESKILL" || callee.name == "B_BUYATTRIBUTEPOINTS"))) {
                result.teaches = true;
                if (callback) return;
            }
            if (first.op == 64 && first.arg == dialog && callee.name == "INFO_CLEARCHOICES") {
                result.choices.clear();
            } else if (first.op == 64 && first.arg == dialog && callee.name == "INFO_ADDCHOICE" &&
                    previous.op == 64 && (label.op == 65 || label.op == 245) &&
                    (tokens == 3 || (formatted_label_end && tokens == formatted_label_end + 1))) {
                auto title = text(label.arg, label.index);
                if (!title.empty()) {
                    Lessons choice;
                    inspect_lessons(resolve(false, previous.arg), dialog, resolve, text, condition, choice, budget,
                        active_guard.empty() ? prerequisite : active_guard, depth + 1, true);
                    if (choice.teaches) result.choices.push_back(std::move(title));
                    for (auto& nested : choice.choices) result.choices.push_back(std::move(nested));
                }
            } else if (!callee.returns && !callee.takes_arguments) {
                inspect_lessons(callee, dialog, resolve, text, condition, result, budget,
                    active_guard.empty() ? prerequisite : active_guard, depth + 1, callback);
                if (callback && result.teaches) return;
            }
            if (callee.returns) {
                // A simple constant label or the standard label/LP-cost formatter.
                previous = current;
                ++tokens;
                if (callee.name.starts_with("B_BUILDLEARNSTRING")) formatted_label_end = tokens;
                continue;
            }
        } else if (current.op == 9 || current.op == 20) {
            if (spent_learning_points && current.op == 9 && tokens == 2 && label.op == 65 &&
                ((first.op == 64 && first.arg == 1) || (first.op == 65 && resolve(false, first.arg).name == "TRUE")) &&
                (checks_unlearned(prerequisite, label.arg, resolve) || checks_unlearned(active_guard, label.arg, resolve))) {
                result.teaches = true;
                if (callback) return;
            }
            spent_learning_points |= spends_learning_points(statement.first(statement.size() - before.size()),
                current.op, resolve);
        } else if (!(current.op >= 19 && current.op <= 22) &&
                !(current.op >= 70 && current.op <= 74)) {
            if (tokens == 0) first = current;
            if (tokens == 1) label = current;
            previous = current;
            ++tokens;
            continue;
        }
        statement = code;
        first = label = previous = {};
        tokens = formatted_label_end = 0;
    }
}
}
