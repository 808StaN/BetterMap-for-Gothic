#include <Windows.h>
#include <ZenGin/zGothicAPI.h>

#include "core/log.hpp"
#include "engine/world_map.hpp"
#include "engine/world_map_npcs.hpp"
#include "engine/map_script.hpp"
#include "localization/language.hpp"
#include "map/npc_services.hpp"
#include "engine/world_map_portrait.hpp"
#include "map/npc_navigation.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cstdio>
#include <unordered_map>

namespace BETTERMAP_ENGINE_NAMESPACE {
namespace {
using minimap::Vec3;
using Attitude = MapNpcAttitude;

constexpr int marker_side = 64, marker_radius = 28;
constexpr std::array marker_colors{
    minimap::Rgb{85, 201, 54},   // Friendly
    minimap::Rgb{249, 203, 112}, // Neutral
    minimap::Rgb{245, 139, 43},  // Angry
    minimap::Rgb{229, 42, 34},   // Hostile
};

std::vector<MapNpc> npcs;
std::unordered_map<std::string, Vec3> waypoints;
std::unordered_map<int, int> dialogue_functions;
constexpr ULONGLONG refresh_ms = 200;
ULONGLONG sampled_at{};
int script_int(int index, int fallback = -1);

#ifndef BETTERMAP_G1
struct ArcholosMagic {
    struct Rune {
        int spell_id, damage_symbol;
        std::string name;
    };
    int user_field, always, water_guild;
    Rune concussion, death_ball, ice_lance, fireball;
    std::vector<int> special_casters;
};

struct ArcholosMageLoadout {
    int water_field, ship_choice_field, water_guild, fire_guild, ship_world, current_world, chapter;
    ArcholosMagic::Rune concussion, ice_lance, water_fist, lightning, fireball, pyrokinesis;
};

ArcholosMagic::Rune read_archolos_rune(const char* item, const char* spell, const char* damage) {
    const auto index = [](const char* name) { return parser->GetIndex(zSTRING(name)); };
    return {script_int(index(spell)), index(damage), map_script::item_name(index(item))};
}

struct SpellSelector {
    struct Condition {
        int field; // -1: guild, -2: instance, otherwise AIVAR index
        std::vector<int> values;
        bool negated{};
    };
    struct Preview {
        std::vector<Condition> conditions;
        int spell;
    };
    std::vector<Preview> previews;
};

SpellSelector read_spell_selector() {
    using namespace minimap::services;
    const auto index = [](const char* name) { return parser->GetIndex(zSTRING(name)); };
    const int guild = index("C_NPC.GUILD"), aivar = index("C_NPC.AIVAR"), instance = index("HLP_GETINSTANCEID");
    const int selector = index("B_SELECTSPELL");
    const int ai_ready = index("AI_READYSPELL");
    if (selector < 0 || guild < 0 || aivar < 0 || instance < 0) return {};
    struct Located { Instruction op; int address; };
    const auto read = [](int function) {
        std::vector<Located> result;
        auto* symbol = map_script::symbol_at(function);
        auto code = map_script::instructions(symbol);
        if (code.empty()) return result;
        int address{};
        symbol->GetStackPos(address, 0);
        const int start = address;
        while (!code.empty()) {
            const auto before = code.size();
            Instruction op;
            if (!next_instruction(code, op)) return std::vector<Located>{};
            result.push_back({op, address});
            address += int(before - code.size());
            if (op.op == 60 && std::ranges::none_of(result, [&](const Located& entry) {
                return (entry.op.op == 75 || entry.op.op == 76) && entry.op.arg >= address;
            })) return result;
            if ((op.op == 75 || op.op == 76) && op.arg < start) return std::vector<Located>{};
        }
        return std::vector<Located>{};
    };
    const auto code = read(selector);
    auto* selector_symbol = map_script::symbol_at(selector);
    if (code.size() < 4 || !selector_symbol || code[2].op.op != 67 || code[0].op.op != 67) return {};
    const int self = code[2].op.arg, other = code[0].op.arg;
    const auto is = [](Instruction op, unsigned opcode, int operand) {
        return operand >= 0 && op.op == opcode && op.arg == operand;
    };
    struct Scope { int end; std::vector<SpellSelector::Condition> conditions; };
    std::vector<Scope> scopes;
    SpellSelector result;
    std::unordered_map<int, int> functions;
    const int count = parser->symtab.table.GetNumInList();
    for (int id = 0; id < count; ++id) {
        auto* symbol = map_script::symbol_at(id);
        if (!symbol || symbol->type != zPAR_TYPE_FUNC || !(symbol->flags & zPAR_FLAG_CONST) ||
            (symbol->flags & zPAR_FLAG_EXTERNAL)) continue;
        int address = -1;
        symbol->GetStackPos(address, 0);
        if (address >= 0) functions.try_emplace(address, id);
    }
    std::unordered_map<int, bool> ready_wrappers;
    const auto ready_wrapper = [&](int address) {
        const auto [cached, added] = ready_wrappers.try_emplace(address, false);
        if (!added) return cached->second;
        const auto found = functions.find(address);
        if (found == functions.end()) return false;
        const auto body = read(found->second);
        if (body.size() < 7 || body[0].op.op != 65 || body[1].op.op != 9 || body[2].op.op != 65 ||
            body[3].op.op != 9 || body[4].op.op != 67 || body[5].op.op != 74) return false;
        for (std::size_t n = 9; n < body.size(); ++n) {
            if (is(body[n].op, 62, ai_ready) && is(body[n - 3].op, 67, body[4].op.arg) &&
                is(body[n - 2].op, 65, body[2].op.arg) && is(body[n - 1].op, 65, body[0].op.arg))
                return cached->second = true;
        }
        return false;
    };
    const auto direct_spell = [&](const std::vector<Located>& function, std::size_t n, int actor) {
        if (n < 3 || !is(function[n - 3].op, 67, actor)) return -1;
        const auto call = function[n].op, arg = function[n - 2].op;
        if (arg.op != 65 || !(is(call, 62, ai_ready) || (call.op == 61 && ready_wrapper(call.arg)))) return -1;
        const auto* symbol = map_script::symbol_at(arg.arg);
        const char* name = symbol ? symbol->name.ToChar() : nullptr;
        return name && std::string_view(name).starts_with("SPL_") ? script_int(arg.arg) : -1;
    };
    // shortcut: read actor comparisons joined by AND and instance alternatives; skip unsupported selectors.
    for (std::size_t n = 0; n < code.size(); ++n) {
        const auto op = code[n].op;
        std::erase_if(scopes, [&](const Scope& scope) { return scope.end <= code[n].address; });
        if (op.op == 76 && n >= 4) {
            std::vector<SpellSelector::Condition> conditions;
            auto end = n;
            const auto read_condition = [&](auto&& recurse, int depth) -> bool {
                if (end < 4 || depth <= 0) return false;
                const auto comparison = code[end - 1].op.op;
                if (comparison == 12) {
                    --end;
                    return recurse(recurse, depth - 1) && recurse(recurse, depth - 1);
                }
                if (comparison != 16 && comparison != 17) return false;
                const auto value = code[end - 4].op, actor = code[end - 3].op, member = code[end - 2].op;
                if (value.op == 65 && is(actor, 80, self) &&
                    (is(member, 65, guild) || is(member, 245, aivar))) {
                    const int expected = script_int(value.arg);
                    if (expected < 0) return false;
                    conditions.push_back({member.op == 245 ? int(member.index) : -1, {expected}, comparison == 17});
                    end -= 4;
                    return true;
                }
                if (end < 5 || code[end - 5].op.op != 67 || !is(value, 62, instance) ||
                    !is(actor, 67, self) || !is(member, 62, instance)) return false;
                conditions.push_back({-2, {code[end - 5].op.arg}, comparison == 17});
                end -= 5;
                return true;
            };
            if (!read_condition(read_condition, 8)) {
                conditions.clear();
                // Instance alternatives are consecutive Hlp_GetInstanceID equality checks joined with OR.
                std::vector<int> ids;
                end = n;
                if (end >= 5 && code[end - 1].op.op == 12 && code[end - 2].op.op == 16 &&
                    is(code[end - 3].op, 62, index("NPC_ISPLAYER")) && is(code[end - 4].op, 67, other))
                    end -= 5;
                unsigned alternatives = 0;
                while (end && code[end - 1].op.op == 11) { --end; ++alternatives; }
                for (unsigned i = 0; i <= alternatives; ++i) {
                    if (end < 5 || code[end - 5].op.op != 67 || !is(code[end - 4].op, 62, instance) ||
                        !is(code[end - 3].op, 67, self) || !is(code[end - 2].op, 62, instance) ||
                        code[end - 1].op.op != 16) break;
                    ids.push_back(code[end - 5].op.arg);
                    end -= 5;
                }
                if (ids.size() == alternatives + 1) conditions.push_back({-2, std::move(ids)});
            }
            scopes.push_back({op.arg, std::move(conditions)});
        }
        if (scopes.empty() || std::ranges::any_of(scopes, [](const Scope& s) { return s.conditions.empty(); })) continue;
        const auto append = [&](int spell) {
            if (spell < 0) return;
            auto& preview = result.previews.emplace_back(SpellSelector::Preview{{}, spell});
            for (const auto& scope : scopes)
                preview.conditions.insert(preview.conditions.end(), scope.conditions.begin(), scope.conditions.end());
        };
        append(direct_spell(code, n, self));
        if (n < 2 || op.op != 61 || !is(code[n - 2].op, 67, self) || !is(code[n - 1].op, 67, other)) continue;
        if (const auto function = functions.find(op.arg); function != functions.end()) {
            const auto helper = read(function->second);
            if (helper.size() <= 3 || helper[2].op.op != 67) continue;
            int branch_end = -1;
            for (std::size_t h = 3; h < helper.size(); ++h) {
                if (helper[h].op.op == 76)
                    branch_end = (std::max)(branch_end, helper[h].op.arg);
                if (helper[h].address >= branch_end) append(direct_spell(helper, h, helper[2].op.arg));
            }
        }
    }
    return result;
}

std::optional<ArcholosMagic> read_archolos_magic() {
    using namespace minimap::services;
    const auto index = [](const char* name) { return parser->GetIndex(zSTRING(name)); };
    if (index("ITAR_KM_MAGE_01") < 0) return {};
    auto* selector = map_script::symbol_at(index("B_SELECTSPELL"));
    auto code = map_script::instructions(selector);
    if (code.empty()) return {};

    const int user_field = script_int(index("AIV_MAGICUSER"));
    const int always = script_int(index("MAGIC_ALWAYS"));
    const int water_guild = script_int(index("GIL_KDW"));
    const int npc_lookup = index("HLP_GETNPC");
    const int aivar = index("C_NPC.AIVAR");
    if (user_field < 0 || always < 0 || water_guild < 0 || npc_lookup < 0 || aivar < 0) return {};

    // The first MAGIC_ALWAYS branch contains the scripted encounters that override the standard mage loadout.
    const auto size = code.size();
    int start = -1;
    selector->GetStackPos(start, 0);
    Instruction prev, op;
    bool magic_user_test = false;
    while (next_instruction(code, op) && op.op != 60 && op.op != 76) {
        if (op.op == 245 && op.index == unsigned(user_field) && op.arg == aivar)
            magic_user_test = true;
    }
    if (!magic_user_test || op.op != 76 || op.arg < start) return {};
    const auto branch_end = std::size_t(op.arg - start);
    if (branch_end <= size - code.size() || branch_end >= size) return {};
    code = code.first(branch_end - (size - code.size()));
    std::vector<int> special_casters;
    while (next_instruction(code, op)) {
        if (op.op == 62 && op.arg == npc_lookup && prev.op == 64) special_casters.push_back(prev.arg);
        prev = op;
    }
    if (special_casters.empty()) return {};

    return ArcholosMagic{user_field, always, water_guild,
        read_archolos_rune("ITRU_CONCUSSIONBOLT", "SPL_CONCUSSIONBOLT", "SPL_DAMAGE_CONCUSSIONBOLT"),
        read_archolos_rune("ITRU_DEATHBALL", "SPL_DEATHBALL", "SPL_DAMAGE_DEATHBALL"),
        read_archolos_rune("ITRU_ICELANCE", "SPL_ICELANCE", "SPL_DAMAGE_ICELANCE"),
        read_archolos_rune("ITRU_INSTANTFIREBALL", "SPL_INSTANTFIREBALL", "SPL_DAMAGE_INSTANTFIREBALL"),
        std::move(special_casters)};
}
#endif

struct CombatScriptInfo {
    enum class DamageBound { single, minimum, maximum };
    struct RuneDamageLabel {
        std::string text;
        unsigned types{};
        DamageBound bound{};
        std::string display_type;
    };
    bool has_immunity_marker{}, stock_wind_fist{};
    bool separate_melee_protection{}, piercing_protection{};
    int monster_id_field = -1, fire_lizard_id = -1;
    int item_count_field = -1, harmful_spell = -1;
    int item_spell_field = -1, item_description_field = -1, item_text_field = -1;
    int item_mainflag_field = -1, item_flags_field = -1;
    std::string generic_rune_name;
    std::string per_mana;
    std::string hidden_returning_spell;
    std::array<int, 2> paladin_spells{-1, -1};
    std::vector<RuneDamageLabel> rune_damage_labels;
#ifdef BETTERMAP_G1
    std::array<bool, SPL_MAX_SPELL> four_level_spells{};
    std::array<unsigned, SPL_MAX_SPELL> spell_damage_types{};
#else
    std::optional<ArcholosMagic> archolos_magic;
    std::optional<ArcholosMageLoadout> archolos_mages;
    SpellSelector dynamic_spells;
    struct SpellPreviewData {
        int damage_symbol = -1;
        unsigned types{};
        std::string name;
        int rune = -1;
    };
    std::unordered_map<int, SpellPreviewData> preview_spell_data;
    struct ScriptedRunes {
        int guild;
        bool requires_magic;
        std::vector<int> items;
    };
    std::vector<ScriptedRunes> scripted_runes;
    int magic_user_field = -1, undead_high_priest = -1, skull_rune = -1;
    int orc_shaman = -1, orc_shaman_rune = -1;
    int always_magic = -1, water_mage_guild = -1;
    std::array<int, 2> water_mage_armor{-1, -1};
    int thunderstorm_rune = -1;
    unsigned thunderstorm_types{};
    int seeker_guild = -1, seeker_flags = -1, seeker_legend_field = -1, seeker_legend = -1;
    std::array<int, 3> seeker_elites{-1, -1, -1};
    std::vector<int> special_seekers;
    ArcholosMagic::Rune seeker_deathball{-1, -1, {}}, seeker_energyball{-1, -1, {}};
#endif
};
struct InventoryRune {
    int spell_id, damage_symbol;
    unsigned types;
    std::string name;
    std::string type_label;
};
std::optional<CombatScriptInfo> combat_script_info;
std::unordered_map<int, std::array<int, ITM_TEXT_MAX>> rune_damage_sources;
std::unordered_map<int, std::optional<InventoryRune>> inventory_runes;

std::string_view rune_label(std::string_view text) {
    constexpr std::string_view padding = " \t\r\n:";
    const auto first = text.find_first_not_of(padding);
    if (first == text.npos) return {};
    return text.substr(first, text.find_last_not_of(padding) - first + 1);
}

std::string spell_display_name(const char* spell_name, oCItem* item, std::string_view generic_rune_name) {
    const auto generic = [&](std::string_view name) {
        name = rune_label(name);
        return name.empty() || name == generic_rune_name || name == "Runa" || name == "Rune";
    };
    const std::string_view spell = spell_name ? spell_name : "";
    if (!generic(spell) || !item) return std::string(spell);

    const auto name = item->GetName(0);
    const std::string_view item_name = name.ToChar() ? name.ToChar() : "";
    if (!generic(item_name)) return std::string(item_name);
    if (item->mainflag & ITM_CAT_RUNE) {
        // Returning uses NAME_RUNE as the item name and stores the spell title in DESCRIPTION.
        const char* description = item->GetDescription().ToChar();
        if (description && !generic(description)) return std::string(rune_label(description));
    }
    return std::string(item_name.empty() ? spell : item_name);
}

bool hidden_spell(oCItem* item, std::string_view name, const CombatScriptInfo& info) {
    if (info.hidden_returning_spell.empty()) return false;
    // Returning reuses the spell ID for different runes, so prefer the actual item's title.
    const char* title = item ? item->GetDescription().ToChar() : nullptr;
    return rune_label(title && *title ? title : name) == info.hidden_returning_spell;
}

#ifdef BETTERMAP_G1
struct SpellChargeSymbols {
    int debug, log_category, next_level, cast, invest, hero, self, instance_id, attribute;
};

bool has_four_spell_levels(int symbol, const SpellChargeSymbols& symbols) {
    using namespace minimap::services;
    auto* function = map_script::symbol_at(symbol);
    auto code = map_script::instructions(function);
    if (code.empty() || symbols.next_level < 0 || symbols.cast < 0 || symbols.invest < 0) return false;
    const auto size = code.size();
    int start{};
    function->GetStackPos(start, 0);
    const auto address = [&] { return start + int(size - code.size()); };
    Instruction op;
    const auto read = [&](unsigned expected) {
        return next_instruction(code, op) && op.op == expected;
    };
    const auto operand_is = [&](unsigned expected, int arg) {
        return read(expected) && op.arg == arg;
    };
    const auto skip_debug = [&] {
        if (op.op != 65 || symbols.log_category < 0 || op.arg != symbols.log_category) return true;
        return symbols.debug >= 0 && read(65) && operand_is(61, symbols.debug) && next_instruction(code, op);
    };

    if (!read(65)) return false;
    const int invested_mana = op.arg;
    if (!read(9) || !next_instruction(code, op) || !skip_debug()) return false;

    int npc_branch_end = -1;
    if (op.op == 67 && symbols.hero >= 0 && op.arg == symbols.hero) {
        // Mroczne Tajemnice puts the NPC's charge logic in the else branch of SELF == HERO.
        if (symbols.self < 0 || symbols.instance_id < 0 || !operand_is(62, symbols.instance_id) ||
            !operand_is(67, symbols.self) || !operand_is(62, symbols.instance_id) || !read(16) || !read(76)) return false;
        if (op.arg < address()) return false;
        const auto skip = std::size_t(op.arg - address());
        if (skip < 5 || skip >= code.size()) return false;
        code = code.subspan(skip - 5);
        if (!read(75) || op.arg <= address() || std::size_t(op.arg - address()) >= code.size()) return false;
        npc_branch_end = op.arg;
        if (!next_instruction(code, op) || !skip_debug()) return false;
    }

    // shortcut: recognize the standard three proportional mana thresholds and cast tail, without evaluating Daedalus.
    int cast_cost = -1;
    for (const int step : {8, 5, 3}) {
        if (op.op != 64 || op.arg != 10 || !operand_is(64, step) || !read(65)) return false;
        if (step == 8) cast_cost = op.arg;
        if (op.arg != cast_cost || !read(2) || !read(3) || !operand_is(65, invested_mana) ||
            !read(16) || !next_instruction(code, op)) return false;
    }
    if (script_int(cast_cost, 0) < 3 || op.op != 11 || !read(11) || !read(76)) return false;
    const int after_level = op.arg;
    if (!operand_is(65, symbols.next_level) || !read(60) || address() != after_level ||
        !operand_is(65, cast_cost) || !operand_is(65, invested_mana) || !read(18) || !read(76)) return false;
    const int after_cast = op.arg;
    if (!operand_is(65, symbols.cast) || !read(60) || address() != after_cast || !next_instruction(code, op))
        return false;

    // Thunderball in Mroczne Tajemnice first deducts one mana for a specific NPC; both paths then return INVEST.
    if (npc_branch_end >= 0 && op.op == 64 && op.arg == 0) {
        if (symbols.attribute < 0 || !operand_is(65, invested_mana) || !read(16) || !read(76)) return false;
        const int continue_investing = op.arg;
        if (!operand_is(67, symbols.self) || !operand_is(62, symbols.instance_id) || !read(65)) return false;
        const int npc_instance = op.arg;
        if (!read(9) || !read(64) || !operand_is(65, npc_instance) || !read(16) ||
            !operand_is(76, continue_investing) || !operand_is(64, 1) ||
            !operand_is(80, symbols.self) || !operand_is(245, symbols.attribute) || op.index != NPC_ATR_MANA ||
            !read(1) || !operand_is(80, symbols.self) || !operand_is(245, symbols.attribute) ||
            op.index != NPC_ATR_MANA || !read(9) || address() != continue_investing || !read(65)) return false;
    }
    return op.op == 65 && op.arg == symbols.invest && read(60) &&
        (npc_branch_end < 0 || address() == npc_branch_end) && read(60);
}
#else
bool matches_script(int symbol, std::size_t length, std::uint32_t expected) {
    const auto code = map_script::instructions(map_script::symbol_at(symbol));
    if (code.size() < length) return false;
    std::uint32_t fingerprint = 2166136261u;
    for (auto byte : code.first(length)) fingerprint = (fingerprint ^ byte) * 16777619u;
    return fingerprint == expected;
}
#endif

CombatScriptInfo read_combat_script_info() {
    if (!parser) return {};
    const auto index = [](const char* name) { return parser->GetIndex(zSTRING(name)); };
    CombatScriptInfo info;
    info.monster_id_field = script_int(index("AIV_MM_REAL_ID"));
    info.fire_lizard_id = script_int(index("ID_FIREWARAN"));
    info.item_count_field = index("C_ITEM.COUNT");
    info.item_spell_field = index("C_ITEM.SPELL");
    info.item_description_field = index("C_ITEM.DESCRIPTION");
    info.item_text_field = index("C_ITEM.TEXT");
    info.item_mainflag_field = index("C_ITEM.MAINFLAG");
    info.item_flags_field = index("C_ITEM.FLAGS");
    info.harmful_spell = script_int(index("SPELL_BAD"));
    info.generic_rune_name = rune_label(map_script::literal_string(index("NAME_RUNE")));
    info.per_mana = rune_label(map_script::literal_string(index("NAME_PERMANA")));
    if (index("ITRU_CONCUSSIONBOLT_INT") >= 0)
        info.hidden_returning_spell = rune_label(map_script::literal_string(index("NAME_SPL_CONCUSSIONBOLT")));
    if (index("NAME_DAM_SPELL_PALADIN") >= 0)
        info.paladin_spells = {script_int(index("SPL_PALHOLYBOLT")), script_int(index("SPL_PALREPELEVIL"))};
    const auto blunt = minimap::npc_search_key(map_script::literal_string(index("NAME_PROT_BLUNT")));
    const auto edge = minimap::npc_search_key(map_script::literal_string(index("NAME_PROT_EDGE")));
    const auto point = minimap::npc_search_key(map_script::literal_string(index("NAME_PROT_POINT")));
    info.separate_melee_protection = !blunt.empty() && !edge.empty() && blunt != edge;
    info.piercing_protection = point.find("kluj") != std::string::npos || point.find("klut") != std::string::npos ||
        point.find("pierc") != std::string::npos || point.find("stich") != std::string::npos;
    auto* immune = map_script::symbol_at(index("IMMUNE"));
    if (immune && immune->type == zPAR_TYPE_INT && immune->ele == 1 && (immune->flags & zPAR_FLAG_CONST)) {
        int value{};
        immune->GetValue(value, 0);
        info.has_immunity_marker = value == -1;
    }
    const int symbols = parser->symtab.table.GetNumInList();
    for (int i = 0; i < symbols; ++i) {
        const auto* symbol = map_script::symbol_at(i);
        if (!symbol || symbol->type != zPAR_TYPE_STRING) continue;
        const char* name = symbol->name.ToChar();
        const std::string_view key = name ? name : "";
        using Bound = CombatScriptInfo::DamageBound;
        const auto bound = key.starts_with("NAME_ADDON_DAMAGE_MIN") || key.starts_with("NAME_DAMAGE_MIN") ? Bound::minimum :
            key.starts_with("NAME_DAMAGE_MAX") ? Bound::maximum : Bound::single;
        const bool spell_type = key.starts_with("NAME_DAM_SPELL_");
        if (bound == Bound::single && key != "NAME_DAMAGE" && key != "NAME_DAM_MAGIC" && key != "NAME_DAM_FIRE" &&
            key != "NAME_DAM_FLY" && !spell_type && !key.starts_with("NAME_DAMAGETYPE_")) continue;
        const auto text = map_script::literal_string(i);
        const auto label = rune_label(text);
        if (label.empty()) continue;
        unsigned types{};
        if (key == "NAME_DAM_MAGIC" || key == "NAME_DAMAGETYPE_MAGIC") types = oEDamageType_Magic;
        if ((bound != Bound::single && key.ends_with("_FIRE")) || key == "NAME_DAM_SPELL_FIRE" ||
            key == "NAME_DAM_FIRE" || key == "NAME_DAMAGETYPE_FIRE") types = oEDamageType_Fire;
        if (key == "NAME_DAM_FLY" || key == "NAME_DAMAGETYPE_FLY") types = oEDamageType_Fly;
        const auto existing = std::ranges::find_if(info.rune_damage_labels,
            [&](const auto& entry) { return entry.text == label && entry.bound == bound; });
        std::string_view display_type;
        if (key == "NAME_DAM_SPELL_WATER" || (bound != Bound::single && key.ends_with("_WATER")))
            display_type = bettermap::language::tr("Water");
        else if (key == "NAME_DAM_SPELL_PALADIN")
            display_type = bettermap::language::tr("Paladin magic");
        else if (spell_type && !types)
            display_type = label;
        if (existing == info.rune_damage_labels.end())
            info.rune_damage_labels.push_back({std::string(label), types, bound, std::string(display_type)});
        else {
            existing->types |= types;
            if (existing->display_type.empty()) existing->display_type = display_type;
        }
    }
#ifdef BETTERMAP_G1
    // The engine uses SpellFXInstanceNames[spell ID] to resolve the spell initializer.
    const int spell_names = index("SPELLFXINSTANCENAMES");
    const int damage_type = index("C_SPELL.DAMAGETYPE");
    for (unsigned id = 0; id < info.spell_damage_types.size(); ++id) {
        const auto name = map_script::literal_string(spell_names, id);
        if (name.empty()) continue;
        auto* spell = map_script::symbol_at(index(("SPELL_" + name).c_str()));
        if (!spell || spell->type != zPAR_TYPE_INSTANCE) continue;
        int types{};
        const auto read_type = [&](auto first, int field, auto last) {
            if (field == damage_type && last.op == minimap::treasure::assign)
                types = first.op == minimap::treasure::push_int ? first.value : script_int(first.value, 0);
        };
        if (spell->parent && spell->parent->type == zPAR_TYPE_PROTOTYPE)
            minimap::treasure::inspect(map_script::instructions(spell->parent), read_type);
        if (minimap::treasure::inspect(map_script::instructions(spell), read_type) && types > 0)
            info.spell_damage_types[id] = unsigned(types);
    }

    int debug_address = -1;
    if (auto* debug = map_script::symbol_at(index("PRINTDEBUGNPC")); !map_script::instructions(debug).empty())
        debug->GetStackPos(debug_address, 0);
    const SpellChargeSymbols charge_symbols{debug_address, index("PD_MAGIC"), index("SPL_NEXTLEVEL"),
        index("SPL_SENDCAST"), index("SPL_RECEIVEINVEST"), index("HERO"), index("SELF"),
        index("HLP_GETINSTANCEID"), index("C_NPC.ATTRIBUTE")};
    const auto charge = [&](int id, const char* logic) {
        info.four_level_spells[id] = has_four_spell_levels(index(logic), charge_symbols);
    };
    charge(SPL_WINDFIST, "SPELL_LOGIC_WINDFIST");
    charge(SPL_STORMFIST, "SPELL_LOGIC_STORMFIST");
    charge(SPL_FIREBALL, "SPELL_LOGIC_FIREBALL");
    charge(SPL_FIRESTORM, "SPELL_LOGIC_FIRESTORM");
    charge(SPL_THUNDERBALL, "SPELL_LOGIC_THUNDERBALL");
#else
    info.archolos_magic = read_archolos_magic();
    info.dynamic_spells = read_spell_selector();
    const int spell_names = index("SPELLFXINSTANCENAMES");
    const int damage_member = index("C_SPELL.DAMAGE_PER_LEVEL"), type_member = index("C_SPELL.DAMAGETYPE");
    for (const auto& preview : info.dynamic_spells.previews) {
        if (info.preview_spell_data.contains(preview.spell)) continue;
        const auto suffix = map_script::literal_string(spell_names, unsigned(preview.spell));
        if (suffix.empty()) continue;
        auto* spell = map_script::symbol_at(index(("SPELL_" + suffix).c_str()));
        CombatScriptInfo::SpellPreviewData data;
        const auto fields = [&](auto first, int member, auto last) {
            if (last.op != minimap::treasure::assign) return;
            if (member == damage_member && first.op == minimap::treasure::push_var) data.damage_symbol = first.value;
            if (member == type_member) {
                const int types = first.op == minimap::treasure::push_int ? first.value : script_int(first.value, 0);
                if (types > 0) data.types = unsigned(types);
            }
        };
        if (!spell || spell->type != zPAR_TYPE_INSTANCE ||
            !minimap::treasure::inspect(map_script::instructions(spell), fields) || data.damage_symbol < 0 || !data.types) continue;
        data.name = map_script::literal_string(index(("NAME_SPL_" + suffix).c_str()));
        data.rune = index(("ITRU_" + suffix).c_str());
        info.preview_spell_data.emplace(preview.spell, std::move(data));
    }
    const int selector = index("B_SELECTSPELL");
    // shortcut: the current Archolos mage branches are verified for this selector; other builds use the existing readers.
    if (matches_script(selector, 12052, 0x9816635bu)) {
        info.archolos_mages = ArcholosMageLoadout{
            script_int(index("AIV_WATERMAGE")), script_int(index("AIV_Q603WATERMAGE")),
            script_int(index("GIL_KDW")), script_int(index("GIL_KDF")),
            script_int(index("ARCHOLOS_ULRYK_ZEN")), index("CURRENTLEVEL"), index("KAPITEL"),
            read_archolos_rune("ITRU_CONCUSSIONBOLT", "SPL_CONCUSSIONBOLT", "SPL_DAMAGE_CONCUSSIONBOLT"),
            read_archolos_rune("ITRU_ICELANCE", "SPL_ICELANCE", "SPL_DAMAGE_ICELANCE"),
            read_archolos_rune("ITRU_WATERFIST", "SPL_WATERFIST", "SPL_DAMAGE_WATERFIST"),
            read_archolos_rune("ITRU_LIGHTNINGFLASH", "SPL_LIGHTNINGFLASH", "SPL_DAMAGE_LIGHTNINGFLASH"),
            read_archolos_rune("ITRU_INSTANTFIREBALL", "SPL_INSTANTFIREBALL", "SPL_DAMAGE_INSTANTFIREBALL"),
            read_archolos_rune("ITRU_PYROKINESIS", "SPL_PYROKINESIS", "SPL_DAMAGE_FIRESTORM")};
    }
    const bool stock = matches_script(selector, 3151, 0x2869f2bbu);
    if (stock) {
        const int thunderstorm = index("SPELL_THUNDERSTORM");
        const int field = index("C_SPELL.DAMAGETYPE");
        int types{};
        const bool parsed = minimap::treasure::inspect(map_script::instructions(map_script::symbol_at(thunderstorm)),
            [&](auto first, int member, auto last) {
                if (member == field && last.op == minimap::treasure::assign)
                    types = first.op == minimap::treasure::push_int ? first.value : script_int(first.value, 0);
            });
        if (parsed && types > 0) {
            info.thunderstorm_rune = index("ITRU_THUNDERSTORM");
            info.thunderstorm_types = unsigned(types);
        }
    }
    // shortcut: preview stock New Balance seeker branches only for verified script packs.
    if (matches_script(selector, 9412, 0x296d0781u) || matches_script(selector, 9412, 0x7a3f4386u) ||
        matches_script(selector, 9412, 0x8abef485u)) {
        info.seeker_guild = script_int(index("GIL_DMT"));
        info.seeker_flags = script_int(index("NPC_FLAG_XARADRIM"));
        info.seeker_legend_field = script_int(index("AIV_BONUSLP"));
        info.seeker_legend = script_int(index("NPC_LEGEND"));
        info.seeker_elites = {index("DMT_1270_DEMENTOR"), index("DMT_1271_DEMENTOR"), index("DMT_1272_DEMENTOR")};
        info.seeker_deathball = {script_int(index("SPL_DEATHBALL")), index("SPL_DAMAGE_DEATHBALL"),
            map_script::literal_string(index("NAME_SPL_DEATHBALL"))};
        info.seeker_energyball = {script_int(index("SPL_ENERGYBALL")), index("SPL_DAMAGE_ENERGYBALL"),
            map_script::literal_string(index("NAME_SPL_ENERGYBALL"))};
        auto code = map_script::instructions(map_script::symbol_at(selector)).first(9412);
        minimap::services::Instruction op;
        const int npc_class = index("C_NPC");
        auto* npc_symbol = map_script::symbol_at(npc_class);
        while (!code.empty()) {
            if (!minimap::services::next_instruction(code, op)) {
                info.seeker_guild = -1;
                break;
            }
            if (op.op != 67) continue;
            auto* instance = map_script::symbol_at(op.arg);
            if (!instance || instance->type != zPAR_TYPE_INSTANCE) continue;
            auto* parent = instance->parent;
            while (parent && parent->type == zPAR_TYPE_PROTOTYPE) parent = parent->parent;
            if (parent && parent == npc_symbol) info.special_seekers.push_back(op.arg);
        }
    }
    // shortcut: scripted loadouts are recognized only for the two verified local selectors.
    if (stock || matches_script(selector, 3291, 0x563d388eu)) {
        info.magic_user_field = script_int(index("AIV_MAGICUSER"));
        info.always_magic = script_int(index("MAGIC_ALWAYS"));
        info.water_mage_guild = script_int(index("GIL_KDW"));
        info.water_mage_armor = {index("ITAR_KDW_L_ADDON"), index("ITAR_KDW_H")};
        info.orc_shaman = script_int(index("ID_ORCSHAMAN"));
        info.orc_shaman_rune = index("ITRU_INSTANTFIREBALL");
        const auto add = [&](const char* guild, bool requires_magic, std::initializer_list<const char*> runes) {
            CombatScriptInfo::ScriptedRunes loadout{script_int(index(guild)), requires_magic, {}};
            for (auto* rune : runes) loadout.items.push_back(index(rune));
            info.scripted_runes.push_back(std::move(loadout));
        };
        if (stock) {
            info.undead_high_priest = index("DMT_1299_OBERDEMENTOR_DI");
            info.skull_rune = index("ITRU_SKULL");
            add("GIL_DMT", true, {"ITRU_INSTANTFIREBALL", "ITRU_DEATHBOLT", "ITRU_DEATHBALL",
                "ITRU_FIRERAIN", "ITRU_THUNDERSTORM", "ITRU_LIGHTNINGFLASH", "ITRU_FIRESTORM"});
        } else {
            add("GIL_DMT", true, {"ITRU_DEATHBALL"});
        }
        // Water mages can receive the same combat runes as fire mages; Saturas's saved loadout confirms it.
        add("GIL_KDW", false, {"ITRU_CONCUSSIONBOLT", "ITRU_INSTANTFIREBALL", "ITRU_DEATHBALL"});
        add("GIL_KDF", false, {"ITRU_CONCUSSIONBOLT", "ITRU_INSTANTFIREBALL", "ITRU_DEATHBALL"});
        add("GIL_SKELETON_MAGE", false, {"ITRU_ICEBOLT", "ITRU_ICECUBE"});
        add("GIL_ICEGOLEM", false, {"ITRU_ICECUBE"});
        add("GIL_FIREGOLEM", false, {"ITRU_INSTANTFIREBALL"});
    }
    // The verified four-level Wind Fist charge script in Polish Night of the Raven.
    info.stock_wind_fist = matches_script(index("SPELL_LOGIC_WINDFIST"), 545, 0xa4fde4d0u);
#endif
    return info;
}

int spell_charge_levels(const CombatScriptInfo& info, int spell_id, const MapNpcDamage& damage) {
#ifdef BETTERMAP_G1
    return !damage.maximum && spell_id >= 0 && spell_id < SPL_MAX_SPELL && info.four_level_spells[spell_id] ? 4 : 0;
#else
    return info.stock_wind_fist && spell_id == SPL_WINDFIST &&
        damage.types == oEDamageType_Fly && damage.total == 50 ? 4 : 0;
#endif
}

std::array<int, ITM_TEXT_MAX> rune_initializer_sources(int item, int count_field) {
    using namespace minimap::services;
    std::array<int, ITM_TEXT_MAX> sources;
    sources.fill(-1);
    auto code = map_script::instructions(map_script::symbol_at(item));
    Instruction first{}, second{}, op;
    while (next_instruction(code, op)) {
        if (op.op == 60) return sources;
        if (op.op == 61 || op.op == 62 || op.op == 75 || op.op == 76) break;
        if (second.arg == count_field && (second.op == 65 || second.op == 245) && second.index < sources.size()) {
            if (op.op == 9 || (op.op >= 19 && op.op <= 22))
                sources[second.index] = op.op == 9 && first.op == 65 ? first.arg : -1;
        }
        first = second;
        second = op;
    }
    sources.fill(-1);
    return sources;
}

MapNpcDamage rune_damage(oCItem* item, const CombatScriptInfo& info, std::optional<int> book_damage = std::nullopt) {
    if (!item || info.rune_damage_labels.empty()) return {};
    using Bound = CombatScriptInfo::DamageBound;
    std::array<std::optional<std::size_t>, 3> rows;
    std::array<const CombatScriptInfo::RuneDamageLabel*, 3> labels{};
    MapNpcDamage damage;
    for (std::size_t i = 0; i < std::size(item->text); ++i) {
        const char* text = item->text[i].ToChar();
        if (!text || item->count[i] <= 0) continue;
        auto key = rune_label(text);
        if (!info.per_mana.empty() && key.ends_with(info.per_mana))
            key = rune_label(key.substr(0, key.size() - info.per_mana.size()));
        const auto label = std::ranges::find(info.rune_damage_labels, key, &CombatScriptInfo::RuneDamageLabel::text);
        if (label == info.rune_damage_labels.end()) continue;
        const auto slot = std::size_t(label->bound);
        if (rows[slot]) return {};
        rows[slot] = i;
        labels[slot] = &*label;
    }
    const auto min = std::size_t(Bound::minimum), max = std::size_t(Bound::maximum);
    const auto slot = rows[min] ? min : std::size_t(Bound::single);
    const auto row = rows[slot];
    if (!row) return damage;
    damage.total = item->count[*row];
    const auto& label = *labels[slot];
    if (std::has_single_bit(label.types)) damage.types = label.types;
    damage.type_label = label.display_type;
#ifndef BETTERMAP_G1
    if (!damage.types && item->GetInstance() == info.thunderstorm_rune) damage.types = info.thunderstorm_types;
#endif
    if (rows[min] && rows[max] && item->count[*rows[max]] >= damage.total &&
        label.types == labels[max]->types && label.display_type == labels[max]->display_type) {
        damage.maximum = item->count[*rows[max]];
        return damage;
    }
    if ((book_damage && damage.total != *book_damage) || info.item_count_field < 0) return damage;

    // On the first load the item and spell may still hold the old copy of a recalculated script value.
    const int item_id = item->GetInstance();
    auto sources = rune_damage_sources.find(item_id);
    if (sources == rune_damage_sources.end())
        sources = rune_damage_sources.emplace(item_id, rune_initializer_sources(item_id, info.item_count_field)).first;
    auto* symbol = map_script::symbol_at(sources->second[*row]);
    if (!symbol || symbol->type != zPAR_TYPE_INT || symbol->ele != 1 || !(symbol->flags & zPAR_FLAG_CONST) ||
        (symbol->flags & zPAR_FLAG_CLASSVAR)) return damage;
    const char* name = symbol->name.ToChar();
    if (!name || !std::string_view{name}.starts_with("SPL_DAMAGE_")) return damage;
    int current{};
    symbol->GetValue(current, 0);
    if (current > 0) damage.total = current;
    return damage;
}

std::optional<InventoryRune> read_inventory_rune(int instance, const CombatScriptInfo& info) {
    using namespace minimap::services;
    auto* item = map_script::symbol_at(instance);
    if (!item || item->type != zPAR_TYPE_INSTANCE) return {};
    auto code = map_script::instructions(item);
    int mainflag{}, flags{}, spell_id = -1;
    std::string name;
    std::array<int, ITM_TEXT_MAX> counts{}, texts{};
    counts.fill(-1);
    texts.fill(-1);
    Instruction first{}, field{}, op;
    while (next_instruction(code, op) && op.op != 60) {
        if (op.op == 61 || op.op == 75 || op.op == 76) return {};
        if (op.op == 9 && field.op == 65 && (first.op == 64 || first.op == 65)) {
            if (field.arg == info.item_spell_field)
                spell_id = first.op == 64 ? first.arg : script_int(first.arg);
            if (field.arg == info.item_mainflag_field)
                mainflag = first.op == 64 ? first.arg : script_int(first.arg);
            if (field.arg == info.item_flags_field)
                flags = first.op == 64 ? first.arg : script_int(first.arg);
        }
        if (first.op == 65 && (field.op == 65 || field.op == 245) && field.index < texts.size()) {
            if (op.op == 9 && field.arg == info.item_count_field) counts[field.index] = first.arg;
            if (op.op == 70 && field.arg == info.item_text_field) texts[field.index] = first.arg;
            if (op.op == 70 && field.arg == info.item_description_field) name = map_script::literal_string(first.arg);
        }
        first = field;
        field = op;
    }
    if (op.op != 60 || !(mainflag & ITM_CAT_RUNE) || (flags & ITM_FLAG_MULTI) ||
        spell_id < 0 || name.empty() ||
        (!info.hidden_returning_spell.empty() && rune_label(name) == info.hidden_returning_spell)) return {};

    // shortcut: only explicit damage constants are previewed without a live rune or spell.
    for (std::size_t row = 0; row < counts.size(); ++row) {
        auto* damage = map_script::symbol_at(counts[row]);
        const char* symbol = damage ? damage->name.ToChar() : nullptr;
        if (!symbol || !std::string_view(symbol).starts_with("SPL_DAMAGE_") || script_int(counts[row], 0) <= 0) continue;
        const auto text = map_script::literal_string(texts[row]);
        const auto label = std::ranges::find(info.rune_damage_labels, rune_label(text), &CombatScriptInfo::RuneDamageLabel::text);
        unsigned types = label != info.rune_damage_labels.end() && std::has_single_bit(label->types) ? label->types : 0;
#ifdef BETTERMAP_G1
        if (spell_id < SPL_MAX_SPELL && info.spell_damage_types[spell_id]) types = info.spell_damage_types[spell_id];
#else
        if (!types && instance == info.thunderstorm_rune) types = info.thunderstorm_types;
#endif
        return InventoryRune{spell_id, counts[row], types, std::move(name),
            label == info.rune_damage_labels.end() ? std::string{} : label->display_type};
    }
    return {};
}

void sample_npc_combat(oCNpc& npc, MapNpc& entry) {
    static_assert(oEDamageIndex_MAX == std::tuple_size_v<decltype(entry.protection)>);
    if (!combat_script_info && parser) combat_script_info = read_combat_script_info();
    entry.has_immunity_marker = combat_script_info && combat_script_info->has_immunity_marker;
    entry.separate_melee_protection = combat_script_info && combat_script_info->separate_melee_protection;
    entry.piercing_protection = combat_script_info && combat_script_info->piercing_protection;
    entry.hp = npc.attribute[NPC_ATR_HITPOINTS];
    entry.max_hp = npc.attribute[NPC_ATR_HITPOINTSMAX];
    entry.mana = npc.attribute[NPC_ATR_MANA];
    entry.max_mana = npc.attribute[NPC_ATR_MANAMAX];
    entry.strength = npc.attribute[NPC_ATR_STRENGTH];
    entry.dexterity = npc.attribute[NPC_ATR_DEXTERITY];
    std::ranges::copy(npc.damage, entry.base_damage.by_type.begin());
    entry.base_damage.types = unsigned(npc.damagetype);
    for (int i = 0; i < oEDamageIndex_MAX; ++i)
        entry.protection[i] = npc.GetProtectionByIndex(static_cast<oEIndexDamage>(i));

    for (auto* weapon : {npc.GetEquippedMeleeWeapon(), npc.GetEquippedRangedWeapon()}) {
        if (!weapon) continue;
        entry.has_weapon = true;
        const auto name = weapon->GetName(0);
        const char* label = name.ToChar();
        if (!label || !*label) continue;
        MapNpcDamage damage;
        std::ranges::copy(weapon->damage, damage.by_type.begin());
        damage.types = weapon->damageTypes;
        damage.total = weapon->damageTotal;
        entry.attacks.push_back({label, damage});
    }

#ifdef BETTERMAP_G1
    // G1 OnDamage_Hit uses strength for a natural strike with no explicit damage.
    constexpr unsigned melee_types = oEDamageType_Blunt | oEDamageType_Edge | oEDamageType_Point | oEDamageType_Fly;
    const bool natural_attack = npc.IsMonster() && !npc.IsGoblin() && !npc.IsOrc() && !npc.IsSkeleton();
#else
    constexpr unsigned melee_types = oEDamageType_Blunt | oEDamageType_Edge | oEDamageType_Point;
    const bool natural_attack = npc.GetWeaponMode() == NPC_WEAPON_FIST;
#endif
    // Fire lizards deal fire damage through the unarmed hit path rather than a spell.
    const bool fire_lizard_attack = entry.base_damage.types == oEDamageType_Fire && combat_script_info &&
        combat_script_info->fire_lizard_id >= 0 &&
        std::size_t(combat_script_info->monster_id_field) < std::size(npc.aiscriptvars) &&
        npc.aiscriptvars[combat_script_info->monster_id_field] == combat_script_info->fire_lizard_id;
    if (!entry.has_weapon && natural_attack &&
        entry.base_damage.types && (fire_lizard_attack || !(entry.base_damage.types & ~melee_types)) &&
        std::ranges::all_of(entry.base_damage.by_type, [](int amount) { return amount == 0; }))
        entry.base_damage.total = (std::max)(0, entry.strength);

    std::vector<int> shown_spells;
    const auto shown = [&](int id) { return std::ranges::find(shown_spells, id) != shown_spells.end(); };
    const std::string_view generic_rune_name = combat_script_info ? combat_script_info->generic_rune_name : std::string_view{};
    auto* book = npc.GetSpellBook();
    const int count = book ? book->GetNoOfSpells() : 0;
    const int selected = count > 0 && npc.GetWeaponMode() == NPC_WEAPON_MAG ? book->GetSelectedSpellNr() : -1;
    const auto append_spell = [&](int i) {
        auto* spell = book->GetSpell(i);
        if (!spell) return;
        const int spell_id = spell->GetSpellID();
        if (shown(spell_id)) return;
        auto* item = book->GetSpellItem(spell);
        const auto name = spell->GetName();
        auto label = spell_display_name(name.ToChar(), item, generic_rune_name);
        if (label.empty() || (combat_script_info && hidden_spell(item, label, *combat_script_info))) return;
        MapNpcDamage damage;
        damage.total = (std::max)(0, spell->damagePerLevel);
        damage.types = unsigned(spell->damageType);
        const int initial_levels = combat_script_info ? spell_charge_levels(*combat_script_info, spell_id, damage) : 0;
#ifdef BETTERMAP_G1
        const auto from_rune = combat_script_info ? rune_damage(item, *combat_script_info, damage.total) : MapNpcDamage{};
#else
        const auto from_rune = !initial_levels && combat_script_info ? rune_damage(item, *combat_script_info, damage.total) : MapNpcDamage{};
#endif
        if (from_rune.total) damage.total = from_rune.total;
        if (!damage.total || (!from_rune.total && combat_script_info && combat_script_info->harmful_spell >= 0 &&
                spell->spellType != combat_script_info->harmful_spell)) return;
#ifndef BETTERMAP_G1
        // shortcut: Archolos defaults to one point even without a damage script; use explicit script data to distinguish true one-point attacks.
        if (damage.total == 1 && !from_rune.total && combat_script_info &&
            (combat_script_info->archolos_magic || combat_script_info->archolos_mages)) return;
#endif
        damage.types = spell->damageType ? unsigned(spell->damageType) : from_rune.types;
        damage.maximum = from_rune.maximum;
        damage.type_label = from_rune.type_label;
        const int levels = damage.maximum ? 0 : initial_levels;
        if (damage.type_label.empty() && combat_script_info && spell_id >= 0 &&
            std::ranges::find(combat_script_info->paladin_spells, spell_id) != combat_script_info->paladin_spells.end())
            damage.type_label = bettermap::language::tr("Paladin magic");
        MapNpcAttack attack{std::move(label), damage, !levels && !from_rune.total, levels};
        if (i == selected) entry.attacks.insert(entry.attacks.begin(), std::move(attack));
        else entry.attacks.push_back(std::move(attack));
        if (spell_id >= 0) shown_spells.push_back(spell_id);
    };
    if (selected >= 0 && selected < count) append_spell(selected);
    for (int i = 0; i < count; ++i)
        if (i != selected) append_spell(i);

#ifdef BETTERMAP_G1
    const auto& inventory = npc.inventory2.inventory[INV_RUNE];
#else
    const auto& inventory = npc.inventory2.inventory;
#endif
    for (auto* node = inventory.next; node; node = node->next) {
        auto* item = node->data;
        if (!item || !(item->mainflag & ITM_CAT_RUNE) || (item->flags & ITM_FLAG_MULTI)) continue;
        const int spell_id = item->spell;
        if (spell_id < 0 || shown(spell_id)) continue;
        auto damage = combat_script_info ? rune_damage(item, *combat_script_info) : MapNpcDamage{};
        if (!damage.total) continue;
#ifdef BETTERMAP_G1
        if (spell_id < SPL_MAX_SPELL && combat_script_info->spell_damage_types[spell_id])
            damage.types = combat_script_info->spell_damage_types[spell_id];
#endif
        auto label = spell_display_name(nullptr, item, generic_rune_name);
        if (label.empty() || (combat_script_info && hidden_spell(item, label, *combat_script_info))) continue;
        entry.attacks.push_back({std::move(label), damage, false, spell_charge_levels(*combat_script_info, spell_id, damage)});
        shown_spells.push_back(spell_id);
    }
    if (!combat_script_info) return;
    const auto& info = *combat_script_info;
    const auto append_inventory_rune = [&](int instance, int expected_spell = -1, int expected_damage = -1) {
        if (instance < 0) return;
        auto it = inventory_runes.find(instance);
        if (it == inventory_runes.end())
            it = inventory_runes.emplace(instance, read_inventory_rune(instance, info)).first;
        const auto& rune = it->second;
        if (!rune || shown(rune->spell_id) || (expected_spell >= 0 && rune->spell_id != expected_spell) ||
            (expected_damage >= 0 && rune->damage_symbol != expected_damage)) return;
        MapNpcDamage damage;
        damage.total = script_int(rune->damage_symbol, 0);
        if (damage.total <= 0) return;
        damage.types = rune->types;
        damage.type_label = rune->type_label;
        entry.attacks.push_back({rune->name, damage, false, spell_charge_levels(info, rune->spell_id, damage)});
        shown_spells.push_back(rune->spell_id);
    };
#ifdef BETTERMAP_G1
    const char* packed = npc.inventory2.packString[INV_RUNE].ToChar();
#else
    const bool returning_seeker = info.seeker_guild >= 0 && npc.guild == info.seeker_guild;
    const char* packed = !returning_seeker && info.scripted_runes.empty() ? nullptr : npc.inventory2.packString.ToChar();
#endif
    std::string_view items = packed ? packed : "";
    while (!items.empty()) {
        const auto comma = items.find(',');
        const auto token = items.substr(0, comma);
        const auto name = token.substr(0, token.find(':'));
#ifdef BETTERMAP_G1
        if (!name.empty())
#else
        if (name.starts_with("ITRU_"))
#endif
            append_inventory_rune(parser->GetIndex(zSTRING(std::string(name).c_str())));
        items.remove_prefix(comma == items.npos ? items.size() : comma + 1);
    }
#ifndef BETTERMAP_G1
    if (returning_seeker && npc.variousFlags != info.seeker_flags) {
        const bool elite = std::ranges::find(info.seeker_elites, entry.id.instance) != info.seeker_elites.end();
        const bool ordinary = std::ranges::find(info.special_seekers, entry.id.instance) == info.special_seekers.end();
        if (elite || ordinary) {
            const bool legendary = std::size_t(info.seeker_legend_field) < std::size(npc.aiscriptvars) &&
                npc.aiscriptvars[info.seeker_legend_field] == info.seeker_legend;
            const auto& spell = elite || legendary ? info.seeker_deathball : info.seeker_energyball;
            const int amount = script_int(spell.damage_symbol, 0);
            if (spell.spell_id >= 0 && !shown(spell.spell_id) && amount > 0 && !spell.name.empty()) {
                MapNpcDamage damage;
                damage.total = amount;
                damage.types = oEDamageType_Magic;
                entry.attacks.push_back({spell.name, damage});
                shown_spells.push_back(spell.spell_id);
            }
        }
    }
    // Slot 43 is the monster ID in the verified selector.
    if (info.orc_shaman >= 0 && npc.aiscriptvars[43] == info.orc_shaman)
        append_inventory_rune(info.orc_shaman_rune);
    const bool always_casts = std::size_t(info.magic_user_field) < std::size(npc.aiscriptvars) &&
        info.always_magic >= 0 && npc.aiscriptvars[info.magic_user_field] == info.always_magic;
    auto* armor = always_casts ? npc.GetEquippedArmor() : nullptr;
    const int armor_id = armor ? armor->GetInstance() : -1;
    const bool water_mage = armor_id >= 0 && std::ranges::find(info.water_mage_armor, armor_id) != info.water_mage_armor.end();
    const int water_guild = water_mage ? info.water_mage_guild : -1;
    for (const auto& loadout : info.scripted_runes) {
        if (loadout.guild < 0 || (npc.guild != loadout.guild && water_guild != loadout.guild) ||
            (loadout.requires_magic && !always_casts)) continue;
        if (info.undead_high_priest >= 0 && entry.id.instance == info.undead_high_priest) {
            append_inventory_rune(info.skull_rune);
            break;
        }
        for (int item : loadout.items) append_inventory_rune(item);
    }
    for (const auto& preview : info.dynamic_spells.previews) {
        if (shown(preview.spell)) continue;
        const auto spell = info.preview_spell_data.find(preview.spell);
        if (spell == info.preview_spell_data.end()) continue;
        const bool matches = std::ranges::all_of(preview.conditions, [&](const auto& condition) {
            int value = -1;
            if (condition.field == -1) value = npc.guild;
            else if (condition.field == -2) value = entry.id.instance;
            else if (std::size_t(condition.field) < std::size(npc.aiscriptvars)) value = npc.aiscriptvars[condition.field];
            const bool listed = std::ranges::find(condition.values, value) != condition.values.end();
            return value >= 0 && listed != condition.negated;
        });
        if (!matches) continue;
        append_inventory_rune(spell->second.rune, preview.spell, spell->second.damage_symbol);
        if (shown(preview.spell) || spell->second.name.empty()) continue;
        MapNpcDamage damage;
        damage.total = script_int(spell->second.damage_symbol, 0);
        if (damage.total <= 0) continue;
        damage.types = spell->second.types;
        entry.attacks.push_back({spell->second.name, damage, true});
        shown_spells.push_back(preview.spell);
    }
    const auto append_archolos_rune = [&](const ArcholosMagic::Rune& rune, bool base_damage = false) {
        if (rune.spell_id < 0 || rune.name.empty() || shown(rune.spell_id)) return;
        MapNpcDamage damage;
        damage.total = script_int(rune.damage_symbol, 0);
        if (damage.total <= 0) return;
        // The verified Archolos mage spells use DAM_MAGIC, including Fireball.
        damage.types = oEDamageType_Magic;
        entry.attacks.push_back({rune.name, damage, base_damage});
        shown_spells.push_back(rune.spell_id);
    };
    if (info.archolos_mages) {
        const auto& mages = *info.archolos_mages;
        const bool water_mage = std::size_t(mages.water_field) < std::size(npc.aiscriptvars) &&
            npc.aiscriptvars[mages.water_field] == 1;
        const bool on_ship = mages.ship_world >= 0 && script_int(mages.current_world) == mages.ship_world;
        // Some water mages belong to GIL_KDF; the selector distinguishes them by AIV_WATERMAGE.
        if (water_mage) {
            append_archolos_rune(mages.ice_lance);
            if (on_ship && std::size_t(mages.ship_choice_field) < std::size(npc.aiscriptvars)) {
                const int choice = npc.aiscriptvars[mages.ship_choice_field];
                if (choice == 0 || choice == 1) append_archolos_rune(mages.water_fist);
                if (choice != 1) append_archolos_rune(mages.lightning);
            }
        } else if (!on_ship && (npc.guild == mages.fire_guild || npc.guild == mages.water_guild)) {
            const int chapter = script_int(mages.chapter);
            if (chapter == 6) append_archolos_rune(mages.pyrokinesis, true);
            else if (chapter >= 0) append_archolos_rune(mages.fireball);
            append_archolos_rune(mages.concussion);
        }
    } else if (info.archolos_magic) {
        const auto& magic = *info.archolos_magic;
        // shortcut: Preview the standard Archolos mage loadout; scripted encounters need their own verified rules.
        if (std::size_t(magic.user_field) >= std::size(npc.aiscriptvars) || npc.aiscriptvars[magic.user_field] != magic.always ||
            std::ranges::find(magic.special_casters, entry.id.instance) != magic.special_casters.end()) return;
        append_archolos_rune(magic.concussion);
        append_archolos_rune(magic.death_ball);
        append_archolos_rune(npc.guild == magic.water_guild ? magic.ice_lance : magic.fireball);
    }
#endif
}
bool roster_logged{};
bool show_non_hostile = true, show_hostile{}, filters_loaded{};
constexpr const char* filter_option(bool hostile) {
    return hostile ? "MapShowHostile" : "MapShowNonHostile";
}

int script_int(int index, int fallback) {
    auto* symbol = parser && index >= 0 ? parser->GetSymbol(index) : nullptr;
    if (!symbol || symbol->type != zPAR_TYPE_INT || symbol->ele != 1) return fallback;
    int value{};
    symbol->GetValue(value, 0);
    return value;
}

struct NpcAttitudeScripts {
    int last_player_reason, attack_state, ignores_armor, ignores_fake_guild;
    int current_level, addon_world, talked_to_camp;
    bool has_bandit_disguise;
    std::array<int, 3> bandit_armor;
    std::array<int, 5> lethal_reasons;
    std::array<int, 9> nonlethal_reasons;
};
std::optional<NpcAttitudeScripts> attitude_scripts;

NpcAttitudeScripts read_attitude_scripts() {
    const auto index = [](const char* name) { return parser ? parser->GetIndex(zSTRING(name)) : -1; };
    const auto value = [&](const char* name) { return script_int(index(name)); };
    return {value("AIV_LASTPLAYERAR"), index("ZS_ATTACK"), value("AIV_IGNORESARMOR"), value("AIV_IGNORESFAKEGUILD"),
        index("CURRENTLEVEL"), value("ADDONWORLD_ZEN"), index("PLAYER_HASTALKEDTOBANDITCAMP"),
        index("C_PLAYERISFAKEBANDIT") >= 0,
        {index("ITAR_BDT_M"), index("ITAR_THORUS_ADDON"), index("ITAR_BDT_H")},
        {value("AR_KILL"), value("AR_GUILDENEMY"), value("AR_HUMANMURDEREDHUMAN"),
            value("AR_GUARDSTOPSINTRUDER"), value("AR_GUARDCALLEDTOKILL")},
        {value("AR_THEFT"), value("AR_USEMOB"), value("AR_GUARDCALLEDTOTHIEF"), value("AR_REACTTOWEAPON"),
            value("AR_REACTTODAMAGE"), value("AR_GUARDSTOPSFIGHT"), value("AR_CLEARROOM"),
            value("AR_GUARDCALLEDTOROOM"), value("AR_SHEEPKILLER")}};
}

bool valid_ai_variable(const oCNpc& npc, int index) {
    return index >= 0 && index < int(std::size(npc.aiscriptvars));
}

Attitude map_attitude(int attitude) {
    switch (attitude) {
    case NPC_ATT_FRIENDLY: return Attitude::friendly;
    case NPC_ATT_ANGRY: return Attitude::angry;
    case NPC_ATT_HOSTILE: return Attitude::hostile;
    default: return Attitude::neutral;
    }
}

Attitude attitude_to_hero(oCNpc& npc, oCNpc& hero, const NpcAttitudeScripts& scripts,
        [[maybe_unused]] bool bandit_disguise) {
    const auto guild = npc.GetTrueGuild() >= 0 && hero.GetGuild() >= 0 ?
        map_attitude(npc.GetGuildAttitude(hero.GetGuild())) : Attitude::neutral;
    const auto current = map_attitude(npc.GetAttitude(&hero));
    if (!npc.IsHuman())
        return guild == Attitude::hostile || current == Attitude::neutral ? guild : current;

#ifndef __G1
    // NotR's B_AssessEnemy checks the bandit disguise before reading attitude.
    if (bandit_disguise && npc.GetGuild() == NPC_GIL_BANDIT &&
            valid_ai_variable(npc, scripts.ignores_armor) &&
            valid_ai_variable(npc, scripts.ignores_fake_guild) &&
            !npc.aiscriptvars[scripts.ignores_armor] && !npc.aiscriptvars[scripts.ignores_fake_guild])
        return Attitude::neutral;
#endif

    if (guild == Attitude::hostile || npc.GetPermAttitude(&hero) == NPC_ATT_HOSTILE ||
            !valid_ai_variable(npc, scripts.last_player_reason))
        return current;

    // ZS_Attack_End can leave a human temporarily HOSTILE after a nonlethal pursuit.
    const int reason = npc.aiscriptvars[scripts.last_player_reason];
    if (reason < 0) return current;
    const bool fighting_hero = scripts.attack_state >= 0 && npc.enemy == &hero &&
        npc.state.IsInState(scripts.attack_state);
    if (std::ranges::find(scripts.nonlethal_reasons, reason) != scripts.nonlethal_reasons.end())
        return current == Attitude::hostile || fighting_hero ? Attitude::angry : current;
    if (fighting_hero && std::ranges::find(scripts.lethal_reasons, reason) != scripts.lethal_reasons.end())
        return Attitude::hostile;
    return current;
}

struct NpcLocation {
    const oCRtnEntry* routine{};
    std::optional<Vec3> spawn;
};

Vec3 copy_position(const zVEC3& position) { return {position[0], position[1], position[2]}; }

bool valid_location(Vec3 point) {
    return std::abs(point.x) < 1e8f && std::abs(point.y) < 1e8f && std::abs(point.z) < 1e8f;
}

std::optional<Vec3> routine_position(oCWorld& world, const oCRtnEntry* routine) {
    if (!routine || !routine->wpname.Length()) return {};
    if (waypoints.empty() && world.wayNet) {
        // The engine looks up individual names in a linked list. Index coordinates once per world.
        for (auto* entry = world.wayNet->wplist.next; entry; entry = entry->next) {
            if (auto* wp = entry->data) {
                const auto position = copy_position(wp->GetPositionWorld());
                if (valid_location(position)) waypoints.try_emplace(wp->GetName().ToChar(), position);
            }
        }
    }
    if (const auto it = waypoints.find(routine->wpname.ToChar()); it != waypoints.end()) return it->second;
    if (auto* point = world.SearchVobByName(routine->wpname); point && point->GetHomeWorld() == &world)
        return copy_position(point->GetPositionWorld());
    return {};
}

std::optional<Vec3> engine_activation_position(oCNpc& npc, oCRtnManager* routines) {
    std::optional<Vec3> position;
    if (!npc.state.hasRoutine)
        position = copy_position(npc.state.GetAIStatePosition());
    else if (routines)
        position = copy_position(routines->GetRoutinePos(&npc));
    if (!position || !valid_location(*position) || (position->x == 0 && position->y == 0 && position->z == 0))
        return {};
    return position;
}
}

bool refresh_map_npcs(oCWorld& world, oCNpc& hero, bool force) {
    const auto now = GetTickCount64();
    if (!force && now - sampled_at < refresh_ms) return false;
    if (!filters_loaded && zoptions) {
        const zSTRING section("BetterMap");
        const int previous_read_mode = std::exchange(zoptions->m_bReadTemp, 0);
        show_non_hostile = zoptions->ReadBool(section, filter_option(false), 1) != 0;
        show_hostile = zoptions->ReadBool(section, filter_option(true), 0) != 0;
        zoptions->m_bReadTemp = previous_read_mode;
        filters_loaded = true;
    }
    if (!attitude_scripts) attitude_scripts = read_attitude_scripts();
    const auto& scripts = *attitude_scripts;
    auto* armor = hero.GetEquippedArmor();
    const int armor_instance = armor ? armor->GetInstance() : -1;
    const bool bandit_disguise = scripts.has_bandit_disguise && (armor ?
        armor_instance >= 0 && std::ranges::find(scripts.bandit_armor, armor_instance) != scripts.bandit_armor.end() :
        scripts.addon_world >= 0 && script_int(scripts.current_level) == scripts.addon_world &&
            script_int(scripts.talked_to_camp) == 1);

    // Engine references stay in this scan. The HUD, search and route retain only copied data.
    std::unordered_map<oCNpc*, NpcLocation> roster;
    if (const auto* list = world.voblist_npcs)
        for (auto* entry = list->next; entry; entry = entry->next)
            if (entry->data) roster.try_emplace(entry->data);

    auto* routines = rtnMan && rtnMan->world == &world ? rtnMan : nullptr;
    std::size_t activation_only{};
    if (routines) {
        auto* clock = ogame->wldTimer;
        for (auto* entry = routines->rtnList.next; entry; entry = entry->next) {
            const auto* routine = entry->data;
            if (!routine || !routine->npc) continue;
            auto& current = roster[routine->npc].routine;
            // Read only entries in the current world's schedule. rtnNow can still point to
            // the prior task when this NPC is disabled or the game clock has advanced.
            if (clock && clock->IsTimeBetween(routine->hour1, routine->min1, routine->hour2, routine->min2) &&
                    (!current || routine->overlay > current->overlay ||
                        (routine->overlay == current->overlay && routine == routine->npc->state.rtnNow)))
                current = routine;
        }
    }

    if (const auto* spawn_manager = ogame->GetSpawnManager()) {
        for (int i = 0; i < spawn_manager->spawnList.GetNumInList(); ++i) {
            const auto* node = spawn_manager->spawnList[i];
            if (!node || !node->npc) continue;
            const auto position = copy_position(node->spawnPos);
            if (valid_location(position)) roster[node->npc].spawn = position;
        }
    }

    if (routines) {
        // CheckInsertNpc queries these activation bounds around the hero. Scan
        // one axis directly so the map also knows about NPCs outside that query.
        const auto& limits = routines->wayboxList[0];
        for (int i = 0; i < limits.GetNumInList(); ++i) {
            const auto* limit = limits[i];
            if (limit && limit->begin && limit->npc && roster.try_emplace(limit->npc).second)
                ++activation_only;
        }
    }

    std::vector<MapNpc> next;
    next.reserve(roster.size());
    std::size_t estimated{};
    for (auto& [npc, location] : roster) {
        if (npc == &hero || npc->IsDead()) continue;
        const auto* home = npc->GetHomeWorld();
        if (home && home != &world) continue;
        std::optional<Vec3> position;
        if (home) {
            position = copy_position(npc->GetPositionWorld());
        } else {
            position = routine_position(world, location.routine);
            if (!position || !valid_location(*position)) position = location.spawn;
            if (!position) position = engine_activation_position(*npc, routines);
        }
        if (!position || !valid_location(*position)) continue;
        const auto engine_name = npc->GetName(0);
        const char* text = engine_name.ToChar();
        if (!text || !*text) continue;
        auto key = minimap::npc_search_key(text);
        if (key.empty()) continue;
        const MapNpcId id{reinterpret_cast<std::uintptr_t>(npc), npc->GetInstance()};
        observe_map_npc_portrait(*npc, id);
        const auto* prior = find_map_npc(id);
        const auto previous = home && prior && !prior->approximate ? prior->position : *position;
        next.push_back({id, text, std::move(key), *position, previous, !home,
            attitude_to_hero(*npc, hero, scripts, bandit_disguise)});
        auto& entry = next.back();
        sample_npc_combat(*npc, entry);
        if (npc->IsHuman()) {
            const auto guild = npc->GetGuildName();
            if (const char* label = guild.ToChar()) entry.guild = label;
            entry.can_talk = !entry.hostile() && !npc->IsUnconscious();
        }
        if (prior) next.back().script_instance = prior->script_instance;
        else if (id.instance >= 0) {
            const auto symbol = npc->GetInstanceName();
            if (const auto* name = symbol.ToChar()) next.back().script_instance = name;
        }
        estimated += !home;
    }
    std::ranges::sort(next, {}, &MapNpc::id);
    npcs.swap(next);
    sampled_at = now;
    if (!roster_logged && !npcs.empty()) {
        const auto hostile = std::ranges::count(npcs, Attitude::hostile, &MapNpc::attitude);
        char message[160];
        std::snprintf(message, sizeof(message),
            "world-map: NPC positions ready (live=%zu, approximate=%zu, hostile=%zu, activation-only candidates=%zu)",
            npcs.size() - estimated, estimated, std::size_t(hostile), activation_only);
        log_line(message);
        roster_logged = true;
    }
    return true;
}

std::vector<MapNpcService> map_npc_services(const MapNpc& npc) {
    using bettermap::language::tr;
    using map_script::symbol_at;
    using map_script::instructions;
    std::vector<MapNpcService> rows;
    if (!npc.can_talk || npc.id.instance < 0 || !parser || !player || !ogame || !ogame->infoman) return rows;
    const auto name = [](int i) -> std::string_view {
        auto* symbol = symbol_at(i);
        return symbol && symbol->name.ToChar() ? symbol->name.ToChar() : "";
    };
    const auto read = [](int i, int index) -> std::optional<int> {
        auto* symbol = symbol_at(i);
        if (!symbol || symbol->type != zPAR_TYPE_INT || (symbol->flags & zPAR_FLAG_CLASSVAR) ||
            index < 0 || index >= int(symbol->ele)) return {};
        int value{};
        symbol->GetValue(value, index);
        return value;
    };
    const auto* infos = ogame->infoman->infoList.next;
    const auto query = [&](std::string_view key, int arg) -> std::optional<int> {
        if (key == "C_NPC.GUILD") return player->guild;
        if (key == "C_NPC.LP") return int(player->learn_points);
        if (key == "C_NPC.AIVAR" && valid_ai_variable(*player, arg)) return player->aiscriptvars[arg];
        if (key == "C_NPC.ATTRIBUTE" && arg >= 0 && arg < int(std::size(player->attribute)))
            return player->attribute[arg];
        if (key == "NPC_HASITEMS") {
            auto* item = symbol_at(arg);
            if (item && item->type == zPAR_TYPE_INSTANCE) return player->inventory2.GetAmount(arg);
        }
        if (key == "NPC_GETTALENTSKILL" && arg >= 0) {
            if (arg < NPC_TAL_MAX) return player->GetTalentSkill(arg);
            for (int i = 0; i < player->talents.GetNumInList(); ++i) {
                const auto* talent = player->talents[i];
                if (talent && int(talent->m_talent) == arg) return talent->m_skill;
            }
        }
        if (key == "NPC_KNOWSINFO")
            for (auto* it = infos; it; it = it->next)
                if (it->data && it->data->instance == arg) return it->data->told;
        return {};
    };
    const auto add = [&](std::string_view skill) {
        skill = minimap::services::lesson_title(skill, tr("Training"));
        if (skill.empty()) return;
        auto line = std::string(tr("Training")) + ": ";
        line += skill;
        if (std::ranges::find(rows, line, &MapNpcService::label) == rows.end())
            rows.push_back({MapNpcServiceKind::training, std::move(line)});
    };
    const auto resolve = [&](bool address, int arg) -> minimap::services::Function {
        if (address) {
            if (dialogue_functions.empty()) {
                const int count = parser->symtab.table.GetNumInList();
                for (int i = 0; i < count; ++i) {
                    auto* symbol = symbol_at(i);
                    if (!symbol || symbol->type != zPAR_TYPE_FUNC || instructions(symbol).empty()) continue;
                    int start{};
                    symbol->GetStackPos(start, 0);
                    dialogue_functions.try_emplace(start, i);
                }
            }
            auto it = dialogue_functions.find(arg);
            if (it == dialogue_functions.end()) return {};
            arg = it->second;
        }
        auto* symbol = symbol_at(arg);
        if (!symbol) return {};
        int start{};
        const auto code = symbol->type == zPAR_TYPE_FUNC ? instructions(symbol) : minimap::services::Code{};
        if (!code.empty()) symbol->GetStackPos(start, 0);
        const auto constant = (symbol->flags & zPAR_FLAG_CONST) && symbol->ele == 1 ? read(arg, 0) : std::nullopt;
        return {name(arg), code, start, (symbol->flags & zPAR_FLAG_RETURN) != 0, symbol->ele, constant};
    };
    const auto text = [&](int arg, unsigned index,
            minimap::services::TextSource source = minimap::services::TextSource::literal) -> std::string {
        using Source = minimap::services::TextSource;
        if (source == Source::item) return map_script::item_name(arg);
        if (source == Source::talent) {
            constexpr std::string_view prefix = "NPC_TALENT_";
            const auto symbol = name(arg);
            if (!symbol.starts_with(prefix)) return {};
            std::string key = "NAME_";
            key += symbol.substr(prefix.size());
            auto title = map_script::literal_string(parser->GetIndex(zSTRING(key.c_str())));
            if (!title.empty()) return title;
            const int talent = script_int(arg);
            if (talent >= 0)
                return map_script::literal_string(parser->GetIndex(zSTRING("TXT_TALENTS")), unsigned(talent));
            return {};
        }
        if (source == Source::dialogue) {
            for (auto* it = infos; it; it = it->next)
                if (it->data && it->data->instance == arg)
                    if (const auto* label = it->data->pd.description.ToChar())
                        return std::string(minimap::services::lesson_title(label, tr("Training")));
            return {};
        }
        return map_script::literal_string(arg, index);
    };
    const auto guard = [&](minimap::services::Code code, const auto& integers) {
        const auto read_menu = [&](int id, int index) -> std::optional<int> {
            if (index == 0) {
                const auto it = integers.find(id);
                if (it != integers.end()) return it->second;
            }
            return read(id, index);
        };
        return minimap::services::evaluate(code, name, read_menu, query, resolve);
    };
    bool trade{};
    for (auto* it = infos; it; it = it->next) {
        const auto* info = it->data;
        if (!info || info->pd.npc != npc.id.instance ||
            (info->told && !info->pd.permanent)) continue;
        bool offers_trade = info->pd.trade != 0;
        const auto condition = resolve(false, info->pd.conditions);
        if (!minimap::services::available(condition, name, read, query, resolve, info->instance, offers_trade)) continue;
        trade |= offers_trade;
        if (info->pd.important) continue;
        minimap::services::Lessons lessons;
        int budget = 4096;
        const auto action = resolve(false, info->pd.information);
        const auto prerequisite = condition.code;
        minimap::services::MenuValues values;
        minimap::services::inspect_lessons(action, info->instance, resolve, text, guard, lessons, budget, values, prerequisite);
        for (const auto& title : lessons.choices) add(title);
        if (lessons.choices.empty() &&
            (lessons.teaches || minimap::services::calls_teaching(action, prerequisite, resolve, budget)))
            if (const auto* title = info->pd.description.ToChar()) add(title);
    }
    if (trade) rows.insert(rows.begin(), MapNpcService{MapNpcServiceKind::trade, tr("Trade")});
    return rows;
}

void reset_map_npcs() noexcept {
    rune_damage_sources.clear();
    inventory_runes.clear();
    combat_script_info.reset();
    attitude_scripts.reset();
    dialogue_functions.clear();
    npcs.clear();
    waypoints.clear();
    sampled_at = 0;
    roster_logged = false;
}

std::span<const MapNpc> map_npcs() noexcept { return npcs; }

bool map_npc_category_visible(bool hostile) noexcept {
    return hostile ? show_hostile : show_non_hostile;
}

void set_map_npc_category_visible(bool hostile, bool visible) {
    (hostile ? show_hostile : show_non_hostile) = visible;
    if (zoptions) zoptions->WriteBool(zSTRING("BetterMap"), filter_option(hostile), visible, 0);
}

double map_npc_marker_fraction() noexcept {
    return (std::min)(1.0, double(GetTickCount64() - sampled_at) / refresh_ms);
}

minimap::Vec3 MapNpc::marker_position(double fraction) const noexcept {
    return minimap::npc_marker_position(previous_position, position, fraction);
}

const MapNpc* find_map_npc(MapNpcId id) noexcept {
    const auto it = std::ranges::lower_bound(npcs, id, {}, &MapNpc::id);
    return it != npcs.end() && it->id == id ? &*it : nullptr;
}

zCTexture* upload_map_npc_marker() {
    // The white center takes the vertex tint; the dark rim stays legible on terrain.
    std::array<std::uint32_t, marker_side * marker_side> pixels;
    for (int y = 0; y < marker_side; ++y) {
        for (int x = 0; x < marker_side; ++x) {
            const auto across = std::abs(x + 0.5 - marker_side / 2) + std::abs(y + 0.5 - marker_side / 2);
            const auto opacity = std::clamp(0.5 + (marker_radius - across) / 3.0, 0.0, 1.0);
            const auto fill = std::clamp(0.5 + (marker_radius * 0.73 - across) / 3.0, 0.0, 1.0);
            const auto shade = std::uint32_t(std::lerp(26.0, 255.0, fill) + 0.5);
            pixels[y * marker_side + x] = (std::uint32_t(opacity * 255 + 0.5) << 24) | (shade * 0x010101u);
        }
    }
    return upload_world_map_argb(pixels, marker_side);
}

void draw_map_npc(zCRenderer& renderer, zCTexture& white, zCTexture* marker, minimap::Point center, float radius,
        MapNpcAttitude attitude, float depth) {
    const float x = float(center.x), y = float(center.y);
    const auto [r, g, b] = marker_colors[static_cast<std::size_t>(attitude)];
    const zCOLOR color(r, g, b, 255);
    if (marker) {
        const auto half = radius * (marker_side / (2.f * marker_radius));
        zTRndSimpleVertex vertices[]{
            {zVEC2(x - half, y - half), depth, zVEC2(0, 0), color},
            {zVEC2(x + half, y - half), depth, zVEC2(1, 0), color},
            {zVEC2(x + half, y + half), depth, zVEC2(1, 1), color},
            {zVEC2(x - half, y + half), depth, zVEC2(0, 1), color},
        };
        renderer.DrawPolySimple(marker, vertices, int(std::size(vertices)));
        return;
    }
    const auto diamond = [&](float size, zCOLOR color) {
        zTRndSimpleVertex vertices[]{
            {zVEC2(x, y - size), depth, zVEC2(0.5f, 0.5f), color},
            {zVEC2(x + size, y), depth, zVEC2(0.5f, 0.5f), color},
            {zVEC2(x, y + size), depth, zVEC2(0.5f, 0.5f), color},
            {zVEC2(x - size, y), depth, zVEC2(0.5f, 0.5f), color},
        };
        renderer.DrawPolySimple(&white, vertices, int(std::size(vertices)));
    };
    const auto alpha = renderer.GetAlphaBlendFunc();
    renderer.SetAlphaBlendFunc(zRND_ALPHA_FUNC_NONE);
    diamond(radius, zCOLOR(40, 31, 23, 255));
    diamond(radius * 0.73f, color);
    renderer.SetAlphaBlendFunc(alpha);
}
}
