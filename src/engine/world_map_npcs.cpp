#include <Windows.h>
#include <ZenGin/zGothicAPI.h>

#include "core/log.hpp"
#include "engine/world_map_npcs.hpp"
#include "map/npc_navigation.hpp"

#include <algorithm>
#include <cstdio>
#include <unordered_map>

namespace Gothic_II_Addon {
namespace {
using minimap::Vec3;

std::vector<MapNpc> npcs;
std::unordered_map<std::string, Vec3> waypoints;
ULONGLONG next_refresh{};
bool roster_logged{};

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
}

bool refresh_map_npcs(oCWorld& world, oCNpc& hero) {
    const auto now = GetTickCount64();
    if (now < next_refresh) return false;
    next_refresh = now + 200;

    // Engine references stay in this scan. The HUD, search and route retain only copied data.
    std::unordered_map<oCNpc*, NpcLocation> roster;
    if (const auto* list = world.voblist_npcs)
        for (auto* entry = list->next; entry; entry = entry->next)
            if (entry->data) roster.try_emplace(entry->data);

    if (rtnMan && rtnMan->world == &world && ogame->wldTimer) {
        int day{}, hour{}, minute{};
        ogame->GetTime(day, hour, minute);
        const int time = hour * 60 + minute;
        for (auto* entry = rtnMan->rtnList.next; entry; entry = entry->next) {
            const auto* routine = entry->data;
            if (!routine || !routine->npc) continue;
            auto& current = roster[routine->npc].routine;
            if (minimap::npc_routine_active(routine->hour1 * 60 + routine->min1,
                    routine->hour2 * 60 + routine->min2, time) && (!current || routine->overlay > current->overlay))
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
        if (npc == &hero || npc->IsDead() || (npc->IsMonster() && !npc->state.hasRoutine)) continue;
        const auto* home = npc->GetHomeWorld();
        if (home && home != &world) continue;
        std::optional<Vec3> position;
        if (home) {
            position = copy_position(npc->GetPositionWorld());
        } else {
            position = routine_position(world, npc->state.rtnNow ? npc->state.rtnNow : location.routine);
            if (!position) position = location.spawn;
        }
        if (!position || !valid_location(*position)) continue;
        const auto engine_name = npc->GetName(0);
        const char* text = engine_name.ToChar();
        if (!text || !*text) continue;
        auto key = minimap::npc_search_key(text);
        if (key.empty()) continue;
        next.push_back({{reinterpret_cast<std::uintptr_t>(npc), npc->GetInstance()}, text, std::move(key), *position, !home});
        estimated += !home;
    }
    std::ranges::sort(next, {}, &MapNpc::id);
    npcs.swap(next);
    if (!roster_logged && !npcs.empty()) {
        char message[128];
        std::snprintf(message, sizeof(message), "world-map: NPC positions ready (live=%zu, approximate=%zu)",
            npcs.size() - estimated, estimated);
        log_line(message);
        roster_logged = true;
    }
    return true;
}

void reset_map_npcs() noexcept {
    npcs.clear();
    waypoints.clear();
    next_refresh = 0;
    roster_logged = false;
}

std::span<const MapNpc> map_npcs() noexcept { return npcs; }

const MapNpc* find_map_npc(MapNpcId id) noexcept {
    const auto it = std::ranges::lower_bound(npcs, id, {}, &MapNpc::id);
    return it != npcs.end() && it->id == id ? &*it : nullptr;
}

void draw_map_npc(zCRenderer& renderer, zCTexture& white, minimap::Point center, float radius, bool approximate) {
    const float x = float(center.x), y = float(center.y);
    const auto diamond = [&](float size, zCOLOR color) {
        zTRndSimpleVertex vertices[]{
            {zVEC2(x, y - size), 1.0f, zVEC2(0.5f, 0.5f), color},
            {zVEC2(x + size, y), 1.0f, zVEC2(0.5f, 0.5f), color},
            {zVEC2(x, y + size), 1.0f, zVEC2(0.5f, 0.5f), color},
            {zVEC2(x - size, y), 1.0f, zVEC2(0.5f, 0.5f), color},
        };
        renderer.DrawPolySimple(&white, vertices, int(std::size(vertices)));
    };
    const zCOLOR outline(21, 33, 30, 255);
    diamond(radius, outline);
    diamond(radius - 1.5f, approximate ? zCOLOR(182, 170, 116, 255) : zCOLOR(139, 212, 187, 255));
    if (approximate) diamond(radius - 3.0f, outline);
}
}
