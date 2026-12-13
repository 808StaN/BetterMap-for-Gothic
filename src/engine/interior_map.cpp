#include <ZenGin/zGothicAPI.h>

#include "core/log.hpp"
#include "engine/interior_map.hpp"
#include "engine/map_material.hpp"
#include "map/hud_tile.hpp"
#include "map/interior_plan.hpp"
#include "map/world_map_interior.hpp"

#include <chrono>
#include <cmath>
#include <cstdio>
#include <memory>
#include <optional>

namespace BETTERMAP_ENGINE_NAMESPACE {
namespace {
using minimap::InteriorPlan;
using minimap::InteriorPlanBuilder;
using minimap::Vec3;
using Clock = std::chrono::steady_clock;
using namespace std::chrono_literals;

constexpr int trace_flags = zTRACERAY_STAT_POLY | zTRACERAY_POLY_IGNORE_TRANSP |
    zTRACERAY_VOB_IGNORE_NO_CD_DYN | zTRACERAY_VOB_IGNORE_CHARACTER
#ifndef __G1
    | zTRACERAY_VOB_IGNORE_PROJECTILES
#endif
    ;
constexpr float ceiling_start = 85;
constexpr float ceiling_reach = 2400;
constexpr float layer_change = 145;
constexpr int look_ahead = minimap::hud_tile_side;

bool different_floor(std::optional<float> mapped, Vec3 feet) {
    return mapped && std::abs(*mapped - feet.y) > layer_change;
}

bool confirm_floor_change(std::optional<Clock::time_point>& since, Clock::time_point now) {
    if (!since) since = now;
    return now - *since >= 75ms;
}

// TraceRayNearestHit overwrites the world's report. Copy only heights and
// booleans into the map; leave the game's report as it was before our probes.
class InteriorTrace {
public:
    explicit InteriorTrace(oCWorld& world) : world_(world), previous_(world.traceRayReport) {}
    ~InteriorTrace() { world_.traceRayReport = previous_; }

    std::optional<float> floor(Vec3 point, float rise, float drop) {
        point.y += rise;
        if (!cast(point, {0, -drop - rise, 0}, zTRACERAY_POLY_NORMAL)) return {};
        const auto& hit = world_.traceRayReport;
        if (!hit.foundVob && hit.foundPoly && hit.foundPolyNormal[1] < 0.42f) return {};
        const float y = hit.foundIntersection[1];
        if (!std::isfinite(y) || y > point.y + 0.1f || y < point.y - (drop + rise) - 0.1f) return {};
        return y;
    }

    bool covered(Vec3 floor, float reach = ceiling_reach) {
        floor.y += ceiling_start;
        return cast(floor, {0, reach, 0}, zTRACERAY_POLY_2SIDED);
    }

    std::optional<float> connected_floor(Vec3 from, Vec3 to, bool enclosed_world, float roof_reach = ceiling_reach) {
        const auto y = floor(to, InteriorPlan::max_step, InteriorPlan::max_step);
        if (!y) return {};
        to.y = *y;
        // Check the gap above the walking surface, including collision on
        // separate static models such as the walls of a building.
        from.y += 65;
        if (cast(from, {to.x - from.x, to.y + 65 - from.y, to.z - from.z}, zTRACERAY_POLY_2SIDED)) return {};
        if (!enclosed_world && !covered(to, roof_reach)) return {};
        return y;
    }

private:
    bool cast(Vec3 from, Vec3 delta, int flags) {
        // The second vector is a displacement relative to the origin.
        return world_.TraceRayNearestHit(zVEC3(from.x, from.y, from.z), zVEC3(delta.x, delta.y, delta.z),
            static_cast<zCVob*>(nullptr), trace_flags | flags) != 0;
    }

    oCWorld& world_;
    zTTraceRayReport previous_;
};

std::unique_ptr<InteriorPlanBuilder> builder;
InteriorMapSnapshot snapshot;
Clock::time_point next_detection, next_publish;
std::optional<Clock::time_point> mode_change, floor_change;
std::size_t published_coverage{};
bool replace_floor{};
bool checked_roof{};

bool has_roof(InteriorTrace& trace, const oCNpc& hero, Vec3 floor, float reach = ceiling_reach) {
    // Avoid switching for a roof edge, a beam or a single probe at a doorway.
    constexpr Vec3 offsets[] = {{0, 0, 0}, {135, 0, 0}, {-135, 0, 0}, {0, 0, 135}, {0, 0, -135}};
    const auto* sector = hero.GetSectorNameVobIsIn();
    const int required = sector && !sector->IsEmpty() ? 2 : 3;
    int hits{};
    for (const auto offset : offsets) {
        if (trace.covered({floor.x + offset.x, floor.y, floor.z + offset.z}, reach) && ++hits >= required) return true;
    }
    return false;
}

struct WorldInteriorSurvey {
    std::optional<minimap::WorldMapInterior> plan;
    std::optional<Vec3> feet;
    Clock::time_point next_detection;
    std::optional<Clock::time_point> unroofed_since;
    std::optional<Clock::time_point> floor_change, unmapped_since;
    std::optional<Vec3> last_mapped_feet;
    std::optional<InteriorPlanBuilder> focused_floor;
    std::uint64_t epoch{};
    std::vector<Vec3> waypoint_seeds;
    std::size_t next_seed{};
    std::optional<minimap::EnclosedFloorSurvey> enclosed;
    int polygon{}, triangle = 1;
    bool enclosed_geometry_done{};
};
WorldInteriorSurvey world_interiors;
constexpr float world_roof_reach = 6000;

void start_world_interior(Vec3 feet) {
    auto& survey = world_interiors;
    survey.plan.emplace(feet);
    survey.focused_floor.reset();
    survey.floor_change.reset();
    survey.unmapped_since.reset();
    survey.last_mapped_feet = feet;
    ++survey.epoch;
    log_line("world-map: surveying new interior in outdoor world");
}

void focus_world_interior(Vec3 feet) {
    auto& survey = world_interiors;
    // Trace only the passage connected to the confirmed floor. Its samples
    // replace overlapping floors locally; the rest of the atlas stays put.
    survey.focused_floor.emplace(feet, 2 * look_ahead);
    survey.plan->select_floor(feet);
    survey.last_mapped_feet = feet;
    survey.floor_change.reset();
    survey.unmapped_since.reset();
    log_line("world-map: following current interior floor");
}

void update_world_interior_floor(InteriorTrace& trace, Vec3 feet, bool enclosed, Clock::time_point now) {
    auto& survey = world_interiors;
    auto& plan = *survey.plan;
    const auto mapped = plan.floor_at(feet.x, feet.z);
    if (mapped) {
        survey.unmapped_since.reset();
        if (different_floor(mapped, feet)) {
            if (confirm_floor_change(survey.floor_change, now)) focus_world_interior(feet);
        } else {
            survey.floor_change.reset();
            survey.last_mapped_feet = feet;
        }
        return;
    }

    survey.floor_change.reset();
    // A one-cell hole or a door that opened after the survey is not a new
    // interior if we can confirm a short walk from the last known floor.
    if (!enclosed && !plan.limited() && survey.last_mapped_feet) {
        const auto from = *survey.last_mapped_feet;
        if (std::hypot(from.x - feet.x, from.z - feet.z) <= 3 * InteriorPlan::spacing &&
                std::abs(from.y - feet.y) <= layer_change) {
            const auto joined = trace.connected_floor(from, feet, false, world_roof_reach);
            if (joined && std::abs(*joined - feet.y) <= InteriorPlan::max_step) {
                plan.resume(feet);
                survey.unmapped_since.reset();
                return;
            }
        }
    }

    if (!survey.unmapped_since) survey.unmapped_since = now;
    if (now - *survey.unmapped_since >= 150ms) {
        if (enclosed) focus_world_interior(feet);
        else start_world_interior(feet);
    }
}

void locate_world_interior(InteriorTrace& trace, const oCNpc& hero, Vec3 feet, bool enclosed, Clock::time_point now) {
    auto& survey = world_interiors;
    if (!enclosed && !has_roof(trace, hero, feet, world_roof_reach)) {
        if (!survey.plan) return;
        if (!survey.unroofed_since) survey.unroofed_since = now;
        survey.floor_change.reset();
        survey.unmapped_since.reset();
        if (now - *survey.unroofed_since >= 150ms) {
            survey.plan.reset();
            survey.focused_floor.reset();
            survey.feet.reset();
            survey.last_mapped_feet.reset();
            ++survey.epoch;
        }
        return;
    }

    survey.unroofed_since.reset();
    const auto previous = survey.feet.value_or(feet);
    survey.feet = feet;
    const auto moved = std::hypot(previous.x - feet.x, previous.y - feet.y, previous.z - feet.z);
    if (!enclosed && (!survey.plan || moved >= 1800)) start_world_interior(feet);
    else if (survey.plan) update_world_interior_floor(trace, feet, enclosed, now);
}

void collect_interior_waypoints(const oCWorld& world) {
    auto& survey = world_interiors;
    if (!world.wayNet) return;
    std::size_t checked{};
    for (auto* entry = world.wayNet->wplist.next; entry && checked++ < 8192; entry = entry->next) {
        if (!entry->data || !entry->data->GetNumberOfWays()) continue;
        const auto& position = entry->data->GetPositionWorld();
        if (std::isfinite(position[0]) && std::isfinite(position[1]) && std::isfinite(position[2]) &&
                std::abs(position[0]) < 1e8f && std::abs(position[2]) < 1e8f)
            survey.waypoint_seeds.push_back({position[0], position[1], position[2]});
    }
}

void advance_enclosed_geometry(const zCBspTree& tree, WorldInteriorSurvey& survey) {
    const auto* poly = tree.treePolyList[survey.polygon];
    if (!poly || poly->flags.portalPoly || poly->flags.ghostOccluder || !poly->vertex ||
            !(poly->polyPlane.normal[1] >= 0.42f) || poly->polyNumVert > zMAX_POLY_VERTS ||
            survey.triangle + 1 >= poly->polyNumVert ||
            (poly->material && (poly->material->noCollDet || poly->material->matGroup == zMAT_GROUP_WATER)) ||
            sun_blocker(poly->material)) {
        ++survey.polygon;
        survey.triangle = 1;
        return;
    }

    const auto corner = survey.triangle++;
    const auto* a = poly->vertex[0];
    const auto* b = poly->vertex[corner];
    const auto* c = poly->vertex[corner + 1];
    if (!a || !b || !c) return;
    const auto copy = [](const zVEC3& point) { return Vec3{point[0], point[1], point[2]}; };
    survey.enclosed->begin_triangle(copy(a->position), copy(b->position), copy(c->position));
}

void survey_enclosed_world(oCWorld& world, InteriorTrace& trace, Vec3 origin, Clock::time_point deadline) {
    auto& survey = world_interiors;
    if (survey.plan) return;
    if (!survey.enclosed) {
        survey.enclosed.emplace();
        collect_interior_waypoints(world);
        log_line("world-map: surveying enclosed world geometry");
    }
    auto& scan = *survey.enclosed;
    const auto& tree = world.bspTree;
    while (Clock::now() < deadline) {
        if (survey.enclosed_geometry_done) {
            if (!scan.project_batch()) continue;
            survey.plan.emplace(std::move(scan).take_plan());
            ++survey.epoch;
            const auto& plan = *survey.plan;
            char message[160];
            std::snprintf(message, sizeof(message), "world-map: enclosed survey complete, floor cells=%zu%s",
                plan.sample_count(), plan.limited() ? " (sample budget reached)" : "");
            log_line(message);
            survey.enclosed.reset();
            survey.waypoint_seeds.clear();
            return;
        }
        if (!scan.rasterize_batch()) continue;
        if (!scan.limited() && tree.treePolyList && survey.polygon < tree.numPolys) {
            advance_enclosed_geometry(tree, survey);
        } else if (!scan.limited() && survey.next_seed < survey.waypoint_seeds.size()) {
            // Waypoints can confirm a floor supported by a separate static
            // model (for example a bridge that isn't part of the BSP mesh).
            auto seed = survey.waypoint_seeds[survey.next_seed++];
            constexpr float spacing = InteriorPlan::spacing;
            seed.x = std::floor(seed.x / spacing + 0.5f) * spacing;
            seed.z = std::floor(seed.z / spacing + 0.5f) * spacing;
            if (const auto y = trace.floor(seed, 25, 115)) {
                seed.y = *y;
                scan.sample(seed);
            }
        } else {
            scan.finish_geometry(survey.feet.value_or(origin));
            survey.enclosed_geometry_done = true;
        }
    }
}

void begin_plan(Vec3 floor, int reach, bool switching_floor) {
    builder = std::make_unique<InteriorPlanBuilder>(floor, reach);
    published_coverage = 0;
    next_publish = {};
    replace_floor = switching_floor;
    floor_change.reset();
}

bool confirm_mode(bool indoors, Clock::time_point now) {
    const bool first_check = !checked_roof;
    checked_roof = true;
    if (indoors == bool(builder)) {
        mode_change.reset();
        return false;
    }
    if (!mode_change) mode_change = now;
    const auto delay = indoors ? 150ms : 250ms;
    if (!first_check && now - *mode_change < delay) return false;
    mode_change.reset();
    return true;
}
} // namespace

void reset_interior_map() noexcept {
    builder.reset();
    snapshot = {};
    mode_change.reset();
    floor_change.reset();
    published_coverage = 0;
    next_detection = {};
    replace_floor = checked_roof = false;
}

const InteriorMapSnapshot& update_interior_map(oCWorld& world, oCNpc& hero, Vec3 position,
        double visible_reach, Clock::time_point deadline) {
    const auto now = Clock::now();
    const bool detect = now >= next_detection;
    if (!detect && (!builder || builder->complete())) return snapshot;

    InteriorTrace trace(world);
    const bool enclosed_world = world.bspTree.bspTreeMode == zBSP_MODE_INDOOR;
    if (detect) {
        next_detection = now + 75ms;
        const int reach = (int(std::ceil(visible_reach / look_ahead)) + 1) * look_ahead;
        if (const auto y = trace.floor(position, 25, 155)) {
            const Vec3 floor{position.x, *y, position.z};
            const bool indoors = enclosed_world || has_roof(trace, hero, floor);
            const bool mode_confirmed = confirm_mode(indoors, now);
            if (indoors) {
                if (!builder && mode_confirmed) {
                    begin_plan(floor, reach, true);
                    snapshot.active = true;
                    log_line("union-hud: interior plan entered");
                } else if (builder) {
                    const auto& plan = builder->plan();
                    const Vec3 seed = plan.seed();
                    const auto mapped = plan.floor_at(floor.x, floor.z);
                    const float distance = (std::max)(std::abs(floor.x - seed.x), std::abs(floor.z - seed.z));
                    // When a route slopes continuously, compare against the
                    // mapped floor at the current position rather than the seed.
                    if (different_floor(mapped, floor)) {
                        if (confirm_floor_change(floor_change, now)) begin_plan(floor, reach, true);
                    } else {
                        floor_change.reset();
                        const bool moved_ahead = distance >= look_ahead / 2 &&
                            distance + visible_reach + look_ahead / 2 >= plan.reach();
                        const bool left_known_floor = !mapped && distance >= 3 * InteriorPlan::spacing;
                        if (reach > plan.reach() || distance >= plan.reach() ||
                            (builder->complete() && (moved_ahead || left_known_floor))) {
                            begin_plan(floor, reach, replace_floor);
                        }
                    }
                }
            } else {
                floor_change.reset();
                if (mode_confirmed) {
                    builder.reset();
                    snapshot.plan.reset();
                    snapshot.active = false;
                    log_line("union-hud: interior plan exited");
                    return snapshot;
                }
            }
        } else {
            mode_change.reset();
            floor_change.reset();
        }
    }

    if (builder) {
        // A cap also bounds the number of probes if a frame's timer is coarse.
        for (int edges = 0; edges < 64 && Clock::now() < deadline && !builder->complete(); ++edges) {
            builder->advance([&](Vec3 from, Vec3 to) { return trace.connected_floor(from, to, enclosed_world); });
        }
        const auto coverage = builder->coverage();
        const bool complete = builder->complete();
        const bool grown = coverage >= published_coverage + 128 && now >= next_publish;
        const bool ready = complete || grown || (replace_floor && coverage >= 12);
        if (ready && (coverage != published_coverage || (complete && !snapshot.complete))) {
            snapshot.plan = std::make_shared<const InteriorPlan>(builder->plan());
            if (replace_floor) ++snapshot.layer;
            published_coverage = coverage;
            replace_floor = false;
            next_publish = now + 200ms;
            snapshot.complete = complete;
        }
    }
    return snapshot;
}

void reset_world_map_interiors() noexcept { world_interiors = {}; }

const minimap::WorldMapInterior* world_map_interior_plan() noexcept {
    return world_interiors.plan ? &*world_interiors.plan : nullptr;
}
std::uint64_t world_map_interior_epoch() noexcept { return world_interiors.epoch; }
std::optional<Vec3> world_map_interior_feet() noexcept { return world_interiors.feet; }

void update_world_map_interiors(oCWorld& world, oCNpc& hero, Vec3 position, Clock::time_point deadline) {
    auto& survey = world_interiors;
    const auto now = Clock::now();
    const bool enclosed = world.bspTree.bspTreeMode == zBSP_MODE_INDOOR;
    InteriorTrace trace(world);
    if (now >= survey.next_detection) {
        survey.next_detection = now + 75ms;
        if (const auto y = trace.floor(position, 30, 180)) {
            locate_world_interior(trace, hero, {position.x, *y, position.z}, enclosed, now);
        } else {
            survey.floor_change.reset();
            survey.unmapped_since.reset();
        }
    }
    if (enclosed && !survey.plan) {
        survey_enclosed_world(world, trace, position, deadline);
        return;
    }
    if (!survey.plan || survey.unroofed_since) return;
    const auto probe = [&](Vec3 from, Vec3 to) { return trace.connected_floor(from, to, enclosed, world_roof_reach); };
    for (int probes = 0; probes < 144 && Clock::now() < deadline; ++probes) {
        if (survey.focused_floor && !survey.focused_floor->complete()) {
            if (const auto floor = survey.focused_floor->advance(probe)) survey.plan->select_floor(*floor);
        } else if (!survey.plan->complete()) {
            survey.plan->advance(probe);
        } else {
            break;
        }
    }
}
} // namespace BETTERMAP_ENGINE_NAMESPACE
