#include <Windows.h>
#include <ZenGin/zGothicAPI.h>

#include "core/log.hpp"
#include "engine/world_map.hpp"
#include "engine/world_map_npcs.hpp"
#include "map/npc_navigation.hpp"

#include <algorithm>
#include <array>
#include <cstdio>
#include <unordered_map>

namespace Gothic_II_Addon {
namespace {
using minimap::Vec3;

std::vector<MapNpc> npcs;
std::unordered_map<std::string, Vec3> waypoints;
constexpr ULONGLONG refresh_ms = 200;
ULONGLONG sampled_at{};
bool roster_logged{};
bool show_non_hostile = true, show_hostile{}, filters_loaded{};
constexpr const char* filter_option(bool hostile) {
    return hostile ? "MapShowHostile" : "MapShowNonHostile";
}

int script_int(int index, int fallback = -1) {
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

bool hostile_to_hero(oCNpc& npc, oCNpc& hero, const NpcAttitudeScripts& scripts, bool bandit_disguise) {
    const bool guild_hostile = npc.GetTrueGuild() >= 0 && hero.GetGuild() >= 0 &&
        npc.GetGuildAttitude(hero.GetGuild()) == NPC_ATT_HOSTILE;
    if (!npc.IsHuman()) return guild_hostile || npc.GetAttitude(&hero) == NPC_ATT_HOSTILE;

    // NotR's B_AssessEnemy checks the bandit disguise before reading attitude.
    if (bandit_disguise && npc.GetGuild() == NPC_GIL_BANDIT &&
            valid_ai_variable(npc, scripts.ignores_armor) &&
            valid_ai_variable(npc, scripts.ignores_fake_guild) &&
            !npc.aiscriptvars[scripts.ignores_armor] && !npc.aiscriptvars[scripts.ignores_fake_guild])
        return false;

    const bool hostile = npc.GetAttitude(&hero) == NPC_ATT_HOSTILE;
    if (guild_hostile || npc.GetPermAttitude(&hero) == NPC_ATT_HOSTILE ||
            !valid_ai_variable(npc, scripts.last_player_reason))
        return hostile;

    // ZS_Attack_End can leave a human temporarily HOSTILE after a nonlethal pursuit.
    const int reason = npc.aiscriptvars[scripts.last_player_reason];
    if (reason < 0) return hostile;
    if (std::ranges::find(scripts.nonlethal_reasons, reason) != scripts.nonlethal_reasons.end()) return false;
    return hostile || (scripts.attack_state >= 0 && npc.enemy == &hero && npc.state.IsInState(scripts.attack_state) &&
        std::ranges::find(scripts.lethal_reasons, reason) != scripts.lethal_reasons.end());
}

struct NpcLocation {
    const oCRtnEntry* routine{};
    std::optional<Vec3> spawn;
    bool has_routine{};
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
}

bool refresh_map_npcs(oCWorld& world, oCNpc& hero, bool force) {
    const auto now = GetTickCount64();
    if (!force && now - sampled_at < refresh_ms) return false;
    if (!filters_loaded && zoptions) {
        const zSTRING section("GothicMinimap");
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

    if (auto* clock = ogame->wldTimer; clock && rtnMan && rtnMan->world == &world) {
        for (auto* entry = rtnMan->rtnList.next; entry; entry = entry->next) {
            const auto* routine = entry->data;
            if (!routine || !routine->npc) continue;
            auto& location = roster[routine->npc];
            location.has_routine = true;
            auto& current = location.routine;
            // Read only entries in the current world's schedule. rtnNow can still point to
            // the prior task when this NPC is disabled or the game clock has advanced.
            if (clock->IsTimeBetween(routine->hour1, routine->min1, routine->hour2, routine->min2) &&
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
        } else if (location.has_routine || npc->state.hasRoutine) {
            position = routine_position(world, location.routine);
        } else {
            position = location.spawn;
        }
        if (!position || !valid_location(*position)) continue;
        const auto engine_name = npc->GetName(0);
        const char* text = engine_name.ToChar();
        if (!text || !*text) continue;
        auto key = minimap::npc_search_key(text);
        if (key.empty()) continue;
        const MapNpcId id{reinterpret_cast<std::uintptr_t>(npc), npc->GetInstance()};
        const auto* prior = home ? find_map_npc(id) : nullptr;
        const auto previous = prior && !prior->approximate ? prior->position : *position;
        next.push_back({id, text, std::move(key), *position, previous, !home,
            hostile_to_hero(*npc, hero, scripts, bandit_disguise)});
        estimated += !home;
    }
    std::ranges::sort(next, {}, &MapNpc::id);
    npcs.swap(next);
    sampled_at = now;
    if (!roster_logged && !npcs.empty()) {
        const auto hostile = std::ranges::count(npcs, true, &MapNpc::hostile);
        char message[128];
        std::snprintf(message, sizeof(message), "world-map: NPC positions ready (live=%zu, approximate=%zu, hostile=%zu)",
            npcs.size() - estimated, estimated, std::size_t(hostile));
        log_line(message);
        roster_logged = true;
    }
    return true;
}

void reset_map_npcs() noexcept {
    attitude_scripts.reset();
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
    if (zoptions) zoptions->WriteBool(zSTRING("GothicMinimap"), filter_option(hostile), visible, 0);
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
    constexpr int side = 32;
    constexpr int radius = 14; // Transparent padding keeps the filtered edge inside the sprite.
    constexpr std::uint32_t outline = 0x281f17, gold = 0xf9cb70;
    std::array<std::uint32_t, side * side> pixels;
    for (int y = 0; y < side; ++y) {
        for (int x = 0; x < side; ++x) {
            const auto across = std::abs(x + 0.5 - side / 2) + std::abs(y + 0.5 - side / 2);
            const auto opacity = std::clamp(0.5 + (radius - across) / 3.0, 0.0, 1.0);
            pixels[y * side + x] = (std::uint32_t(opacity * 255 + 0.5) << 24) |
                (across <= radius * 0.68 ? gold : outline);
        }
    }
    return upload_world_map_argb(pixels, side);
}

void draw_map_npc(zCRenderer& renderer, zCTexture& white, zCTexture* marker, minimap::Point center, float radius) {
    const float x = float(center.x), y = float(center.y);
    if (marker) {
        const auto half = radius * (16.f / 14.f);
        const zCOLOR color(255, 255, 255, 255);
        zTRndSimpleVertex vertices[]{
            {zVEC2(x - half, y - half), 1.0f, zVEC2(0, 0), color},
            {zVEC2(x + half, y - half), 1.0f, zVEC2(1, 0), color},
            {zVEC2(x + half, y + half), 1.0f, zVEC2(1, 1), color},
            {zVEC2(x - half, y + half), 1.0f, zVEC2(0, 1), color},
        };
        renderer.DrawPolySimple(marker, vertices, int(std::size(vertices)));
        return;
    }
    const auto diamond = [&](float size, zCOLOR color) {
        zTRndSimpleVertex vertices[]{
            {zVEC2(x, y - size), 1.0f, zVEC2(0.5f, 0.5f), color},
            {zVEC2(x + size, y), 1.0f, zVEC2(0.5f, 0.5f), color},
            {zVEC2(x, y + size), 1.0f, zVEC2(0.5f, 0.5f), color},
            {zVEC2(x - size, y), 1.0f, zVEC2(0.5f, 0.5f), color},
        };
        renderer.DrawPolySimple(&white, vertices, int(std::size(vertices)));
    };
    const auto alpha = renderer.GetAlphaBlendFunc();
    renderer.SetAlphaBlendFunc(zRND_ALPHA_FUNC_NONE);
    diamond(radius, zCOLOR(40, 31, 23, 255));
    diamond(radius - 1.5f, zCOLOR(249, 203, 112, 255));
    renderer.SetAlphaBlendFunc(alpha);
}
}
