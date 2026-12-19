#pragma once

#include <algorithm>
#include <array>
#include <cstring>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

namespace minimap::services {
using Code = std::span<const unsigned char>;

struct Function {
    std::string_view name;
    Code code;
    int start{};
    bool returns{};
    unsigned parameters{};
    std::optional<int> constant;
};

inline bool operand(Code& code, int& value) {
    if (code.size() < 4) return false;
    std::memcpy(&value, code.data(), 4);
    code = code.subspan(4);
    return true;
}

// A supported expression may still produce an unknown value from a native predicate.
using GuardValue = std::optional<int>;
template<class Name, class Read, class Query, class Resolve>
std::optional<GuardValue> evaluate_guard(Function function, bool expression, const Name& name, const Read& read,
        const Query& query, const Resolve& resolve, int dialog, bool& trade, int& budget, int nesting = 0) {
    if (nesting == 6) return {};
    auto code = function.code;
    std::array<GuardValue, 32> stack{};
    unsigned depth{};
    while (!code.empty() && budget > 0) {
        --budget;
        const auto op = code.front();
        code = code.subspan(1);
        if (op == 60 && !expression)
            return depth == 1 ? std::optional<GuardValue>{std::in_place, stack[0]} : std::nullopt;
        int arg{};
        if ((op == 75 || op == 76) && !expression) {
            if (!operand(code, arg)) return {};
            if (op == 76) {
                if (depth != 1 || !stack[0]) return {};
                depth = 0;
                if (*stack[0]) continue;
            } else if (depth) return {};
            if (arg < function.start) return {};
            const auto target = std::size_t(arg - function.start);
            if (target < function.code.size() - code.size() || target >= function.code.size()) return {};
            code = function.code.subspan(target);
        } else if (op == 61 || op == 62) {
            if (!operand(code, arg) || depth == stack.size()) return {};
            const auto callee = resolve(op == 61, arg);
            if (!callee.returns || callee.parameters) return {};
            if (op == 62) {
                // Native code is opaque. Keep the result unknown without invoking it.
                stack[depth++] = std::nullopt;
            } else {
                const auto result = evaluate_guard(callee, false, name, read, query, resolve, -1, trade, budget, nesting + 1);
                if (!result) return {};
                stack[depth++] = *result;
            }
        } else if (op == 67 || op == 80) {
            if (!operand(code, arg)) return {};
            // A condition can change its own trade flag. Only update the local copy.
            if (op == 80 && arg == dialog && dialog >= 0) {
                if (depth != 1 || !stack[0] || code.empty() || code.front() != 65) return {};
                code = code.subspan(1);
                if (!operand(code, arg) || name(arg) != "C_INFO.TRADE" || code.empty() || code.front() != 9) return {};
                code = code.subspan(1);
                trade = *stack[--depth] != 0;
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
            if (auto& value = stack[depth - 1]) value = !*value;
        } else {
            if (depth < 2) return {};
            const auto lhs = stack[--depth]; // Daedalus pushes the right operand first.
            auto& rhs = stack[depth - 1];
            if (op == 11 || op == 12) {
                const int decisive = op == 11 ? 1 : 0;
                if ((lhs && (*lhs != 0) == decisive) || (rhs && (*rhs != 0) == decisive)) rhs = decisive;
                else rhs = lhs && rhs ? GuardValue{!decisive} : std::nullopt;
                continue;
            }
            if (!lhs || !rhs) {
                if (op != 7 && op != 8 && (op < 15 || op > 18)) return {};
                rhs = std::nullopt;
                continue;
            }
            switch (op) {
            case 7: rhs = *lhs < *rhs; break;
            case 8: rhs = *lhs > *rhs; break;
            case 15: rhs = *lhs <= *rhs; break;
            case 16: rhs = *lhs == *rhs; break;
            case 17: rhs = *lhs != *rhs; break;
            case 18: rhs = *lhs >= *rhs; break;
            default: return {};
            }
        }
    }
    if (expression && code.empty() && depth == 1)
        return std::optional<GuardValue>{std::in_place, stack[0]};
    return {};
}

template<class Name, class Read, class Query, class Resolve>
std::optional<bool> evaluate(Code code, const Name& name, const Read& read, const Query& query, const Resolve& resolve) {
    bool ignored{};
    int budget = 512;
    const auto result = evaluate_guard({{}, code}, true, name, read, query, resolve, -1, ignored, budget);
    if (result && *result) return **result != 0;
    return {};
}

template<class Name, class Read, class Query, class Resolve>
bool available(Function function, const Name& name, const Read& read, const Query& query,
        const Resolve& resolve, int dialog, bool& trade) {
    int budget = 512;
    const auto result = evaluate_guard(function, false, name, read, query, resolve, dialog, trade, budget);
    return result && *result && **result != 0;
}

struct Lessons {
    bool teaches{};
    std::vector<std::string> choices;
};

struct MenuValues {
    std::unordered_map<int, int> integers;
    struct Label {
        std::string text;
        bool needs_skill{};
    };
    std::unordered_map<int, Label> strings;
    int item{-1};
};

enum class TextSource { literal, item, talent, dialogue };

inline std::string_view lesson_title(std::string_view label, std::string_view training = "Nauka") {
    const auto ascii_lower = [](char ch) { return ch >= 'A' && ch <= 'Z' ? ch + ('a' - 'A') : ch; };
    const bool wrapped = label.size() > 2 && label.front() == '(' && label.back() == ')';
    const auto inside = wrapped ? label.substr(1, label.size() - 2) : label;
    const auto prefix = inside.find(": ");
    if (prefix == training.size() && std::ranges::equal(inside.substr(0, prefix), training,
            [&](char a, char b) { return ascii_lower(a) == ascii_lower(b); }))
        label = inside.substr(prefix + 2);
    // Keep parenthetical skill details unless the suffix is explicitly labelled as a price.
    constexpr std::string_view markers[]{" (koszt:", " (Koszt:", ". koszt:", ". Koszt:", " koszt:", " Koszt:",
        " (cost:", " (Cost:", ". cost:", ". Cost:", " (Kosten:", ". Kosten:"};
    for (const auto marker : markers) {
        const auto start = label.find(marker);
        if (start != std::string_view::npos) label = label.substr(0, start);
    }
    const auto is_price = [](std::string_view suffix) {
        return !suffix.empty() && suffix.front() >= '0' && suffix.front() <= '9' &&
            (suffix.find(" punkt") != std::string_view::npos || suffix.find(" sztuk") != std::string_view::npos ||
                suffix.find(" PN") != std::string_view::npos || suffix.find(" LP") != std::string_view::npos ||
                suffix.find(" gold") != std::string_view::npos || suffix.find(" monet") != std::string_view::npos);
    };
    const auto dash = label.rfind(" - ");
    if (dash != std::string_view::npos && is_price(label.substr(dash + 3))) label = label.substr(0, dash);
    const auto parenthesis = label.rfind(" (");
    if (parenthesis != std::string_view::npos && label.back() == ')' && is_price(label.substr(parenthesis + 2)))
        label = label.substr(0, parenthesis);
    return label;
}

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

inline bool teaching_function(std::string_view name, std::string_view actor = {}) {
    return name.starts_with("B_TEACHPLAYER") || name == "B_TEACHMAGICCIRCLE" || name == "B_TEACHTHIEFTALENT" ||
        name == "B_TEACHATTRIBUTEPOINTS" || name.starts_with("B_TEACHATTRIBUTEPOINTS_") ||
        name == "B_TEACHFIGHTTALENTPERCENT" || name.starts_with("B_TEACHFIGHTTALENTPERCENT_") ||
        ((actor == "OTHER" || actor == "HERO" || actor.ends_with(".STUDENT")) &&
            (name == "NPC_SETTALENTSKILL" || name == "NPC_SETTALENTVALUE" ||
                name == "B_GIVESKILL" || name == "B_BUYATTRIBUTEPOINTS"));
}

struct GeneratedLabel {
    std::string title;
    int output{-1};
};

template<class Resolve, class Text>
GeneratedLabel generated_lesson_label(Function formatter, int skill, int points, Resolve& resolve, Text& text, int& budget) {
    // shortcut: read the formatter's constant label table and result assignment; do not run the formatter.
    auto code = formatter.code;
    std::array<Instruction, 8> entry;
    const auto read = [&](std::span<Instruction> ops) {
        for (auto& op : ops) {
            if (budget <= 0 || !next_instruction(code, op) || op.op == 60) return false;
            --budget;
        }
        return true;
    };
    if (!read(std::span(entry).first(6))) return {};
    for (int i = 0; i < 6; i += 2)
        if (entry[i].op != 65 || entry[i + 1].op != 9) return {};
    const int parameter = entry[4].arg;
    while (read(entry)) {
        if ((entry[0].op != 65 && entry[0].op != 64) || entry[1].op != 65 || entry[1].arg != parameter || entry[2].op != 16 ||
            entry[3].op != 76 || entry[4].op != 65 || entry[5].op != 65 || entry[6].op != 70 || entry[7].op != 75)
            return {};
        const auto key = entry[0].op == 64 ? std::optional{entry[0].arg} : resolve(false, entry[0].arg).constant;
        if (key != skill) continue;
        auto title = text(entry[4].arg, 0);
        const int chosen_text = entry[5].arg;
        if (entry[7].arg < formatter.start) return {};
        const auto join = entry[7].arg - formatter.start;
        if (title.empty() || std::size_t(join) < formatter.code.size() - code.size() ||
            std::size_t(join) >= formatter.code.size()) return {};
        code = formatter.code.subspan(join);
        Instruction op, previous, first;
        bool format{};
        while (read(std::span(&op, 1))) {
            if (first.op == 65 && first.arg == chosen_text && previous.op == 65 && op.op == 70)
                return {title + " +" + std::to_string(points), previous.arg};
            if (first.op == 65 && previous.op == 65 && previous.arg == chosen_text &&
                text(first.arg, 0).starts_with("%s + %i")) format = true;
            if (format && first.op == 61 && resolve(true, first.arg).name.starts_with("STR_FORMAT_") &&
                previous.op == 65 && op.op == 70)
                return {title + " +" + std::to_string(points), previous.arg};
            first = previous;
            previous = op;
        }
        return {};
    }
    return {};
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
    // shortcut: computed costs require an explicit subtraction assignment.
    Instruction amount, instance, field;
    if (!next_instruction(expression, amount) ||
        !((amount.op == 64 && amount.arg > 0) || (amount.op == 65 && assignment == 20)) ||
        !next_instruction(expression, instance) || instance.op != 80 ||
        !next_instruction(expression, field) || field.op != 65 ||
        resolve(false, field.arg).name != "C_NPC.LP") return false;
    const auto actor = resolve(false, instance.arg).name;
    if (actor != "HERO" && actor != "OTHER" && !actor.ends_with(".OTH")) return false;
    if (assignment == 20) return expression.empty();
    Instruction subtract, target, member;
    return assignment == 9 && next_instruction(expression, subtract) && subtract.op == 1 &&
        next_instruction(expression, target) && target.op == 80 && target.arg == instance.arg &&
        next_instruction(expression, member) && member.op == 65 && member.arg == field.arg && expression.empty();
}

template<class Resolve>
bool unlocks_skill(Code expression, Code prerequisite, Resolve& resolve) {
    Instruction value, target;
    for (Instruction op; !expression.empty();) {
        if (!next_instruction(expression, op)) return false;
        value = target;
        target = op;
    }
    return target.op == 65 &&
        ((value.op == 64 && value.arg == 1) || (value.op == 65 && resolve(false, value.arg).name == "TRUE")) &&
        checks_unlearned(prerequisite, target.arg, resolve);
}

template<class Resolve>
bool raises_actor_stat(Code code, Resolve& resolve, int& budget) {
    Instruction first, second;
    for (Instruction current; budget > 0 && next_instruction(code, current) && current.op != 60;) {
        --budget;
        if (current.op == 19 && first.op == 80 && (second.op == 65 || second.op == 245)) {
            const auto actor = resolve(false, first.arg).name;
            const auto field = resolve(false, second.arg).name;
            if ((actor == "OTHER" || actor == "HERO" || actor.ends_with(".OTH")) &&
                (field == "C_NPC.ATTRIBUTE" || field == "C_NPC.HITCHANCE")) return true;
        }
        first = second;
        second = current;
    }
    return false;
}

template<class Resolve>
bool calls_teaching(Function action, Code prerequisite, Resolve& resolve, int& budget, int depth = 0,
        int* talent = nullptr) {
    // The option is already visible. Read its action for learning evidence, including the paid branch.
    auto code = action.code;
    auto statement = code;
    bool spent_learning_points{};
    auto block_end = action.code.size();
    for (Instruction op; budget > 0 && !code.empty();) {
        --budget;
        const auto before = code;
        if (action.code.size() - before.size() >= block_end) {
            spent_learning_points = false;
            block_end = action.code.size();
        }
        if (!next_instruction(code, op) || op.op == 60) break;
        if (op.op == 61 || op.op == 62) {
            const auto callee = resolve(op.op == 61, op.arg);
            auto arguments = statement;
            Instruction first;
            const auto actor = next_instruction(arguments, first) && first.op == 67 ?
                resolve(false, first.arg).name : std::string_view{};
            if (teaching_function(callee.name, actor)) {
                Instruction skill;
                if (talent && callee.name == "NPC_SETTALENTSKILL" && next_instruction(arguments, skill) && skill.op == 65)
                    *talent = skill.arg;
                return true;
            }
            if (spent_learning_points && (callee.name == "NPC_CHANGEATTRIBUTE" ||
                callee.name == "B_RAISEATTRIBUTE" || callee.name == "RAISE_HITCHANCE")) return true;
            if (spent_learning_points && callee.parameters && !callee.code.empty()) {
                const int limit = (std::min)(budget, 64);
                int remaining = limit;
                const bool raises = raises_actor_stat(callee.code, resolve, remaining);
                budget -= limit - remaining;
                if (raises) return true;
            }
            if (depth < 2 && callee.parameters && !callee.code.empty() &&
                (actor == "SELF" || actor == "HERO" || actor == "OTHER" || actor.ends_with(".STUDENT"))) {
                const int limit = (std::min)(budget, 240);
                int remaining = limit;
                const bool teaches = calls_teaching(callee, prerequisite, resolve, remaining, depth + 1, talent);
                budget -= limit - remaining;
                if (teaches) return true;
            }
            if (callee.returns) continue;
        } else if (op.op == 75 || op.op == 76) {
            spent_learning_points = false;
            if (op.arg >= action.start)
                block_end = (std::min)(block_end, std::size_t(op.arg - action.start));
        } else if (op.op == 9 || op.op == 20) {
            const auto expression = statement.first(statement.size() - before.size());
            if (spent_learning_points && op.op == 9 && unlocks_skill(expression, prerequisite, resolve)) return true;
            spent_learning_points |= spends_learning_points(expression, op.op, resolve);
        } else if (!(op.op >= 19 && op.op <= 22) && !(op.op >= 70 && op.op <= 74)) {
            continue;
        }
        statement = code;
    }
    return false;
}

template<class Resolve, class Text, class Condition>
void inspect_lessons(Function action, int dialog, Resolve& resolve, Text& text, Condition& condition,
        Lessons& result, int& budget, MenuValues& values, Code prerequisite = {}, int depth = 0,
        bool callback = false, std::span<const int> arguments = {}) {
    // shortcut: inspect bounded, forward-only paths; stop when a guard needs unsupported script state.
    if (depth == 6) return;
    auto code = action.code;
    for (auto arg = arguments.rbegin(); arg != arguments.rend(); ++arg) {
        Instruction target, assignment;
        if (budget < 2 || !next_instruction(code, target) || target.op != 65 ||
            !next_instruction(code, assignment) || assignment.op != 9) return;
        budget -= 2;
        values.integers[target.arg] = *arg;
    }
    auto statement = code;
    Code active_guard;
    int guard_end{};
    bool spent_learning_points{};
    Instruction first, label, previous;
    std::string returned_level;
    unsigned returned_level_end{};
    const auto number = [&](Instruction op) -> std::optional<int> {
        if (op.op == 64) return op.arg;
        if (op.op != 65) return {};
        const auto it = values.integers.find(op.arg);
        if (it != values.integers.end()) return it->second;
        return resolve(false, op.arg).constant;
    };
    GeneratedLabel generated;
    unsigned tokens{}, formatted_label_end{};
    for (Instruction current; budget > 0 && !code.empty();) {
        --budget;
        const auto before = code;
        if (action.code.size() - before.size() >= std::size_t(guard_end)) active_guard = {};
        if (!next_instruction(code, current) || current.op == 60) return;
        if (current.op == 75 || current.op == 76) {
            const auto expression = statement.first(statement.size() - before.size());
            const auto passes = current.op == 75 ? std::optional<bool>{false} :
                condition(expression, values.integers);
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
            if (teaching_function(callee.name, target)) {
                result.teaches = true;
                if (callback) return;
            }
            if (callee.name == "NPC_GETINVITEM") {
                values.item = tokens == 2 && first.op == 67 ? number(label).value_or(-1) : -1;
            }
            if (callee.name == "INFO_CLEARCHOICES" && number(first) == dialog) {
                result.choices.clear();
            } else if (callee.name == "INFO_ADDCHOICE" && number(first) == dialog &&
                    (label.op == 65 || label.op == 245) &&
                    (tokens == 3 || (formatted_label_end && tokens == formatted_label_end + 1))) {
                MenuValues::Label title{text(label.arg, label.index)};
                const auto local_text = values.strings.find(label.arg);
                if (label.op == 65 && local_text != values.strings.end()) title = local_text->second;
                if (title.text.empty() && label.op == 65 && label.arg == generated.output)
                    title.text = std::move(generated.title);
                const auto callback_id = number(previous);
                if (!title.text.empty() && callback_id) {
                    Lessons choice;
                    const auto selection = resolve(false, *callback_id);
                    const auto requirement = active_guard.empty() ? prerequisite : active_guard;
                    int talent = -1;
                    choice.teaches = calls_teaching(selection, requirement, resolve, budget, 0,
                        title.needs_skill ? &talent : nullptr);
                    if (!choice.teaches) {
                        auto selection_values = values;
                        inspect_lessons(selection, dialog, resolve, text, condition, choice, budget, selection_values,
                            requirement, depth + 1, true);
                    }
                    if (choice.teaches && title.needs_skill) {
                        auto skill = text(talent, 0, TextSource::talent);
                        if (skill.empty()) skill = text(dialog, 0, TextSource::dialogue);
                        if (skill.empty()) title.text.clear();
                        else title.text = skill + " - " + title.text;
                    }
                    if (choice.teaches && !title.text.empty()) result.choices.push_back(std::move(title.text));
                    for (auto& nested : choice.choices) result.choices.push_back(std::move(nested));
                }
            } else {
                if (tokens == 3 && label.op == 64 && label.arg > 0 && !callee.code.empty()) {
                    if (const auto key = number(first))
                        generated = generated_lesson_label(callee, *key, label.arg, resolve, text, budget);
                    if (generated.output >= 0) {
                        statement = code;
                        first = label = previous = {};
                        tokens = formatted_label_end = 0;
                        continue;
                    }
                }
                std::array<int, 8> bound{};
                if (!callee.returns && callee.parameters <= bound.size()) {
                    auto actual = statement.first(statement.size() - before.size());
                    std::size_t count{};
                    for (Instruction op; count < callee.parameters && next_instruction(actual, op); ++count) {
                        const auto value = number(op);
                        if (!value) break;
                        bound[count] = *value;
                    }
                    // A previous call's unused return does not supply arguments to a nullary helper.
                    if (count == callee.parameters && (actual.empty() || !callee.parameters))
                        inspect_lessons(callee, dialog, resolve, text, condition, result, budget, values,
                            active_guard.empty() ? prerequisite : active_guard, depth + 1, callback,
                            std::span(bound).first(count));
                    if (callback && result.teaches) return;
                }
            }
            if (callee.returns) {
                // A simple constant label or the standard label/LP-cost formatter.
                previous = current;
                ++tokens;
                if (callee.name.starts_with("B_BUILDLEARNSTRING")) formatted_label_end = tokens;
                if (callee.name.starts_with("STR_FORMAT_") && first.op == 65) {
                    // Keep the first field of a paid-level caption; the remaining fields are prices.
                    const auto format = text(first.arg, 0);
                    const auto end = format.find(':');
                    const auto value = number(label);
                    if (value && end != std::string::npos && format.find('%', end) != std::string::npos) {
                        auto caption = format.substr(0, end);
                        const auto slot = caption.find('%');
                        if (slot != std::string::npos && caption.substr(slot, 2) == "%i" &&
                            caption.find('%', slot + 2) == std::string::npos) {
                            returned_level = caption.replace(slot, 2, std::to_string(*value));
                            returned_level_end = tokens;
                        }
                    }
                }
                continue;
            }
        } else if (current.op == 9 || current.op == 20) {
            const auto expression = statement.first(statement.size() - before.size());
            if (spent_learning_points && current.op == 9 &&
                (unlocks_skill(expression, prerequisite, resolve) || unlocks_skill(expression, active_guard, resolve))) {
                result.teaches = true;
                if (callback) return;
            }
            spent_learning_points |= spends_learning_points(expression, current.op, resolve);
            if (previous.op == 65) {
                const auto value = current.op == 9 && tokens == 2 ? number(first) : std::nullopt;
                if (value) values.integers[previous.arg] = *value;
                else values.integers.erase(previous.arg);
            }
        } else if (current.op == 70 && previous.op == 65) {
            auto& target = values.strings[previous.arg];
            target = {};
            if (tokens == 3 && first.op == 80 && label.op == 65 && values.item >= 0 &&
                resolve(false, first.arg).name == "ITEM" && resolve(false, label.arg).name == "C_ITEM.NAME") {
                target.text = text(values.item, 0, TextSource::item);
                values.item = -1;
            } else if (tokens == 2 && first.op == 65 && first.arg != previous.arg) {
                const auto source = values.strings.find(first.arg);
                target = source == values.strings.end() ? MenuValues::Label{text(first.arg, 0)} : source->second;
            } else if (returned_level_end && tokens == returned_level_end + 1)
                target = {std::move(returned_level), true};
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
        returned_level = {};
        returned_level_end = 0;
        generated = {};
    }
}
}
