#include <ZenGin/zGothicAPI.h>

#include "engine/world_map_route.hpp"
#include "map/world_map_walk.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <memory>

namespace BETTERMAP_ENGINE_NAMESPACE {
namespace {
using minimap::Vec3;

constexpr float connector_limit = 1800;
constexpr int ground_flags = zTRACERAY_STAT_POLY | zTRACERAY_POLY_NORMAL |
    zTRACERAY_VOB_IGNORE | zTRACERAY_POLY_TEST_WATER;
constexpr int wall_flags = zTRACERAY_STAT_POLY | zTRACERAY_POLY_2SIDED |
    zTRACERAY_VOB_IGNORE_NO_CD_DYN | zTRACERAY_VOB_IGNORE_CHARACTER
#ifndef __G1
    | zTRACERAY_VOB_IGNORE_PROJECTILES
#endif
    ;

Vec3 copy_position(const zVEC3& position) { return {position[0], position[1], position[2]}; }

bool walkable_surface(const zTTraceRayReport& hit) {
    return hit.foundPoly && hit.foundPolyNormal[1] >= 0.6f &&
        (!hit.foundPoly->material || hit.foundPoly->material->matGroup != zMAT_GROUP_WATER);
}

std::optional<Vec3> ground_at(oCWorld& world, float x, float z, float top, float bottom) {
    if (!world.TraceRayNearestHit(zVEC3(x, top, z), zVEC3(0, bottom - top, 0),
            static_cast<zCVob*>(nullptr), ground_flags) || !walkable_surface(world.traceRayReport))
        return {};
    return copy_position(world.traceRayReport.foundIntersection);
}

std::optional<Vec3> nearby_ground(oCWorld& world, Vec3 point) {
    return ground_at(world, point.x, point.z, point.y + 65, point.y - 150);
}

// Waynet edges are authored by the world. Check the two short off-network
// connectors separately so snapping to a waypoint cannot skip a wall or a drop.
bool can_walk_connector(oCWorld& world, oCNpc& hero, Vec3 from, Vec3 to) {
    const auto distance = std::hypot(to.x - from.x, to.z - from.z);
    if (distance > connector_limit || std::abs(to.y - from.y) > 40 + 0.75f * distance) return false;
    const int steps = (std::max)(1, int(std::ceil(distance / 45)));
    auto previous = from;
    for (int i = 1; i <= steps; ++i) {
        const auto fraction = float(i) / float(steps);
        const auto x = std::lerp(from.x, to.x, fraction), z = std::lerp(from.z, to.z, fraction);
        const auto next = ground_at(world, x, z, previous.y + 45, previous.y - 50);
        if (!next || (i == steps && std::abs(next->y - to.y) > 15)) return false;
        for (const float height : {45.0f, 115.0f}) {
            if (world.TraceRayFirstHit(zVEC3(previous.x, previous.y + height, previous.z),
                    zVEC3(next->x - previous.x, next->y - previous.y, next->z - previous.z), &hero, wall_flags))
                return false;
        }
        previous = *next;
    }
    return true;
}

struct WaypointCandidate {
    zCWaypoint* waypoint{};
    float distance = std::numeric_limits<float>::infinity();
};

std::array<WaypointCandidate, 12> closest_waypoints(zCWayNet& net, Vec3 point, bool have_height) {
    std::array<WaypointCandidate, 12> result{};
    for (auto* entry = net.wplist.next; entry; entry = entry->next) {
        auto* wp = entry->data;
        if (!wp || !wp->GetNumberOfWays()) continue;
        const auto position = copy_position(wp->GetPositionWorld());
        const float distance = std::hypot(position.x - point.x, position.z - point.z,
            have_height ? (position.y - point.y) * 2 : 0);
        if (!(distance < result.back().distance)) continue;
        const auto slot = std::lower_bound(result.begin(), result.end(), distance,
            [](const auto& candidate, float value) { return candidate.distance < value; });
        std::move_backward(slot, result.end() - 1, result.end());
        *slot = {wp, distance};
    }
    return result;
}

WorldMapRoute route_points(zCWayNet& net, oCNpc& hero, zCWaypoint& start, zCWaypoint& target, Vec3 origin) {
    WorldMapRoute result;
    auto& points = result.points;
    points = {origin, copy_position(start.GetPositionWorld())};
    if (&start == &target) return result;
    const std::unique_ptr<zCRoute> route(net.FindRoute(&start, &target, &hero));
    if (!route || route->startwp != &start) return {};
    auto* current = &start;
    for (auto* entry = route->wayList.next; entry && current != &target; entry = entry->next) {
        auto* way = entry->data;
        if (!way || (way->left != current && way->right != current) || points.size() >= 8192) return {};
        current = way->GetGoalWaypoint(current);
        if (!current) return {};
        const auto next = copy_position(current->GetPositionWorld());
        const auto previous = points.back();
        const auto rise = std::abs(next.y - previous.y);
        const auto run = std::hypot(next.x - previous.x, next.z - previous.z);
        if (!result.first_nonwalking_point && (way->CanJump() || way->GetChasm() > 85 || rise > 85 + run))
            result.first_nonwalking_point = points.size();
        points.push_back(next);
    }
    if (current != &target) return {};
    return result;
}

void rejoin_walking_route(oCWorld& world, oCNpc& hero, WorldMapRoute& route) {
    // On resume the nearest waypoint can be behind the player. Rejoin the
    // first forward edge only if the player is near it and the shortcut is walkable.
    auto& points = route.points;
    if (points.size() < 3 || route.first_nonwalking_point == 2 ||
            !minimap::world_map_walk_on_segment(points[0], points[1], points[2])) return;
    const auto ground = nearby_ground(world, points[2]);
    if (ground && can_walk_connector(world, hero, points[0], *ground)) {
        points.erase(points.begin() + 1);
        if (route.first_nonwalking_point) --*route.first_nonwalking_point;
    }
}
WorldMapRoute find_route(oCWorld& world, oCNpc& hero, Vec3 position, Vec3 target,
        std::optional<Vec3> destination, bool target_has_height, bool resume_walking) {
    auto* net = world.wayNet;
    const auto start_ground = nearby_ground(world, position);
    if (!start_ground) return {};
    if (target_has_height && destination && minimap::world_map_route_distance(*start_ground, *destination) <= 300 &&
            can_walk_connector(world, hero, *start_ground, *destination))
        return {{*start_ground, *destination}, true, {}};
    if (!net) return {};

    zCWaypoint* start{};
    for (const auto& candidate : closest_waypoints(*net, *start_ground, true)) {
        if (!candidate.waypoint || candidate.distance > connector_limit) break;
        const auto ground = nearby_ground(world, copy_position(candidate.waypoint->GetPositionWorld()));
        if (ground && can_walk_connector(world, hero, *start_ground, *ground)) {
            start = candidate.waypoint;
            break;
        }
    }
    if (!start) return {};

    const auto candidates = closest_waypoints(*net, destination.value_or(target),
        destination.has_value() || target_has_height);
    WorldMapRoute partial;
    for (const auto& candidate : candidates) {
        if (!candidate.waypoint) break;
        bool reaches_pin = false;
        if (destination && candidate.distance <= connector_limit) {
            const auto ground = nearby_ground(world, copy_position(candidate.waypoint->GetPositionWorld()));
            reaches_pin = ground && can_walk_connector(world, hero, *ground, *destination);
        }
        if (!reaches_pin && !partial.points.empty()) continue;
        auto candidate_route = route_points(*net, hero, *start, *candidate.waypoint, *start_ground);
        if (candidate_route.points.empty()) continue;
        if (reaches_pin) {
            candidate_route.points.push_back(*destination);
            candidate_route.reaches_pin = true;
            if (resume_walking) rejoin_walking_route(world, hero, candidate_route);
            return candidate_route;
        }
        partial = std::move(candidate_route);
    }
    if (resume_walking) rejoin_walking_route(world, hero, partial);
    return partial;
}
}

WorldMapRoute find_world_map_route(oCWorld& world, oCNpc& hero, Vec3 position, minimap::Point pin,
        float world_top, float world_bottom, bool resume_walking) {
    if (!world.wayNet) return {};
    const Vec3 target{float(pin.x), 0, float(-pin.y)};
    return find_route(world, hero, position, target, ground_at(world, target.x, target.z, world_top, world_bottom),
        false, resume_walking);
}

WorldMapRoute find_world_map_npc_route(oCWorld& world, oCNpc& hero, Vec3 position, Vec3 target,
        bool resume_walking) {
    auto route = find_route(world, hero, position, target, nearby_ground(world, target), true, resume_walking);
    route.npc_target = true;
    return route;
}

WorldMapRoute find_world_map_item_route(oCWorld& world, oCNpc& hero, Vec3 position, Vec3 target,
        bool resume_walking) {
    // Items may sit on furniture above the walkable floor.
    return find_route(world, hero, position, target, nearby_ground(world, target), true, resume_walking);
}

WorldMapRoute find_world_map_floor_route(oCWorld& world, oCNpc& hero, Vec3 position, Vec3 target,
        bool resume_walking) {
    // The survey stores an approximate floor height at the center of the grid
    // cell. Confirm the click against this floor without tracing from the sky.
    constexpr float tolerance = 55;
    const auto floor = ground_at(world, target.x, target.z, target.y + tolerance, target.y - tolerance);
    return find_route(world, hero, position, target, floor, true, resume_walking);
}
}
