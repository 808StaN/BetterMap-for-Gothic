#include "map/exploration.hpp"
#include "map/preview.hpp"
#include "map/hud_layout.hpp"
#include "map/hud_tile.hpp"
#include "map/interior_plan.hpp"
#include "map/npc_navigation.hpp"
#include "map/item_search.hpp"
#include "map/treasure_script.hpp"
#include "map/npc_services.hpp"
#include "map/route_stroke.hpp"
#include "map/world_map.hpp"
#include "map/atlas_schedule.hpp"
#include <set>
#include "map/world_map_interior.hpp"
#include "map/world_map_walk.hpp"
#include "engine/visited_worlds.hpp"
#include "engine/world_map_pins.hpp"
#include "engine/world_archive.hpp"
#include "engine/ocean_crop.hpp"
#include "engine/map_material.hpp"

#include <array>
#include <cmath>
#include <iostream>
#include <limits>
#include <sstream>

int main() {
    using namespace minimap;
    int failures = 0;
    const auto check = [&failures](bool condition, const char* message) {
        if (!condition) { std::cerr << message << '\n'; ++failures; }
    };

    {
        using namespace BETTERMAP_ENGINE_NAMESPACE;
        std::istringstream legacy("BetterMapPins 1 77 1\n42 1 2 0 0 6 0 \"Legacy\" \"\"\n");
        check(map_pins::read(legacy, 77) && !map_pins::pending.at(0).npc, "load existing static pins");
        map_pins::current = map_pins::pending;
        auto pin = map_pins::current.front();
        pin.npc = map_pins::NpcLink{"TRADER_01", true, MapNpcId{123, 10}};
        map_pins::current.push_back(pin);
        std::stringstream save;
        check(map_pins::write(save, 77) && map_pins::read(save, 77) &&
            !map_pins::pending.at(1).npc->session, "NPC identity survives without an engine token");
        map_pins::current = std::exchange(map_pins::pending, {});
        MapNpc trader{};
        trader.id = {456, 20};
        trader.script_instance = "TRADER_01";
        trader.position = {30, 40, 50};
        std::array roster{trader, trader};
        roster[1].id.token = 789;
        map_pins::refresh_links(42, roster);
        auto& tracked = map_pins::current.back();
        check(!tracked.npc->session && tracked.point.x == 1, "ambiguous NPC keeps last known point");
        roster[1].script_instance = "TRADER_02";
        map_pins::refresh_links(43, roster);
        check(!tracked.npc->session, "do not bind across worlds");
        map_pins::refresh_links(42, roster);
        check(tracked.npc->session == trader.id && tracked.point.y == -50 && tracked.floor == 40,
            "restore tracked NPC after load");
        roster[0].position.x = 80;
        map_pins::refresh_links(42, roster);
        map_pins::refresh_links(42, {});
        check(tracked.point.x == 80 && map_pins::current.front().point.x == 1,
            "only linked pins follow movement and keep the last location when unavailable");
        map_pins::current.clear();
    }

    {
        using namespace BETTERMAP_ENGINE_NAMESPACE;
        check(sun_blocker_name("SUN_BLOCKER_2000") && sun_blocker_name("sun_blocker") &&
            !sun_blocker_name("SUN_BLOCKERSTONE") && !sun_blocker_name("NW_SUN_BLOCKER_2000") &&
            !sun_blocker_name(nullptr), "only omit the SUN_BLOCKER material family");
        const WorldGeometry full{0, 0, {-100000, -5000, -100000}, {100000, 5000, 100000}};
        OceanCrop inland(full);
        inland.add_water({0, 0, 0}, {10000, 0, 0}, {0, 0, 10000});
        inland.include({-5000, 100, -5000});
        inland.include({5000, 100, 5000});
        check(inland.result().span() == full.span(), "small lake leaves world bounds intact");

        OceanCrop sea(full);
        const Vec3 a{-100000, 0, -100000}, b{100000, 0, -100000},
            c{100000, 0, 100000}, d{-100000, 0, 100000};
        check(sea.add_water(a, b, c) && sea.add_water(d, c, a), "survey water in either winding");
        check(sea.add_land(a, {100000, -4000, -100000}, c) &&
            sea.add_land(a, c, {-100000, -4000, 100000}), "seabed vertices on waterline do not set bounds");
        check(sea.result().span() == full.span(), "no exposed terrain falls back to original extent");
        sea.include({-10000, 500, -5000});
        sea.include({10000, 500, 5000});
        const auto coast = sea.result();
        check(coast.low.x == -25000 && coast.high.x == 25000 && coast.low.z == -20000 &&
            coast.high.z == 20000, "ignore seabed and keep 150 m of sea around coast");
        const int level = cropped_level(full, coast);
        check(WorldMapPyramid(coast.bounds(), level).archive_order().size() <
            WorldMapPyramid(full.bounds(), full.level()).archive_order().size(), "crop reduces atlas work");
        sea.add_land({78999, 1, -90001}, {79001, 1, -90001}, {79000, 1, -89998});
        check(sea.result().high.x == 94000 && sea.result().low.z == full.low.z,
            "retain distant tiny island and avoid trimming short water strips");
        sea.include({80000, 1, -90000});
        check(sea.result().high.x == full.high.x, "keep exactly 200 m at the threshold");
        OceanCrop lake(full);
        lake.add_water({-70000, 0, -70000}, {70000, 0, -70000}, {70000, 0, 70000});
        lake.add_water({-70000, 0, -70000}, {-70000, 0, 70000}, {70000, 0, 70000});
        lake.include({-20000, 100, -20000});
        lake.include({20000, 100, 20000});
        check(lake.substantial_water() && lake.result().span() == full.span(), "large inland lake is not an ocean");
    }

    {
        using namespace BETTERMAP_ENGINE_NAMESPACE;
        check(is_world_save("ZenGin Archive\nsaveGame 1\nEND\noCWorld:zCWorld") &&
            !is_world_save("ZenGin Archive\nsaveGame 1\nEND\noCTrigger:zCVob") &&
            !is_world_save("ZenGin Archive\nsaveGame 0\nEND\noCWorld:zCWorld"), "recognize only saved worlds");
        std::string zen = "ZenGin Archive\n[MeshAndBsp % 0 0]";
        zen.resize(zen.size() + 8);
        const auto append = [&](auto value) { zen.append(reinterpret_cast<const char*>(&value), sizeof(value)); };
        append(std::uint16_t(0xb000)); append(600u);
        zen.resize(zen.size() + 600);
        append(std::uint16_t(0xc010)); append(4u); append(123u);
        append(std::uint16_t(0xc040)); append(32u); append(20u); append(10u);
        append(Vec3{-5000, -100, -7000}); append(Vec3{9000, 1000, 3000});
        const auto read_at = [&](int offset, void* data, int length) {
            if (offset < 0 || offset + length > int(zen.size())) return false;
            std::memcpy(data, zen.data() + offset, length);
            return true;
        };
        const auto geometry = read_world_geometry(int(zen.size()), read_at);
        check(geometry && geometry->polygons == 123 && geometry->leaves == 10 && geometry->level() == 3 &&
            geometry->bounds().top == -3252 && geometry->bounds().bottom == 7252, "recover archived projection");
        check(!read_world_geometry(int(zen.size()) - 1, read_at), "reject truncated BSP bounds");
        visits::Registry worlds, loaded;
        auto& world = worlds[1];
        world.name = "ONE";
        world.bounds = {-2000, -3000, 1000, 0};
        world.preview.resize(visits::preview_size, {13, 30, 55});
        const MapNpc npc{{1234, 42}, "Mercenary", {}, {1, 2, 3}, {}, true, MapNpcAttitude::hostile};
        visits::snapshot(world, std::span{&npc, 1}, [](MapNpcId id) {
            return id.token == 1234 ? 0xfedcba9876543210ull : 0ull;
        });
        worlds[2].name = "TWO";
        worlds[2].bounds = world.bounds;
        worlds[2].revision = 55;
        std::stringstream save;
        check(visits::write(save, 33, worlds) && visits::read(save, 33, loaded) && loaded.size() == 2 &&
            loaded[2].revision == 55 && loaded[2].npcs.empty() && loaded[1].preview == world.preview &&
            loaded[1].npcs.size() == 1 && loaded[1].npcs[0].id.token == 1 && loaded[1].npcs[0].hostile() &&
            loaded[1].npcs[0].portrait_key == 0xfedcba9876543210ull &&
            loaded[1].npcs[0].search_key == "mercenary", "restore world-specific snapshots without engine identities");
        auto legacy = save.str();
        legacy[3] = '1';
        const auto key_offset = legacy.find("\x10\x32\x54\x76\x98\xba\xdc\xfe");
        if (key_offset != legacy.npos) legacy.erase(key_offset, 8);
        std::istringstream prior(legacy);
        check(visits::read(prior, 33, loaded) && loaded.at(1).npcs.at(0).portrait_key == 0 &&
            loaded.at(2).revision == 55, "older rosters remain readable without portrait keys");
        std::istringstream wrong(save.str()), truncated(save.str().substr(0, 200));
        check(!visits::read(wrong, 34, loaded) && !visits::read(truncated, 33, loaded) && loaded.size() == 2,
            "wrong save and truncated previews cannot replace a registry");
        world.extra_levels = 2;
        std::stringstream adaptive;
        check(visits::write(adaptive, 33, worlds) && visits::read(adaptive, 33, loaded) &&
            loaded[1].extra_levels == 2 && loaded[2].extra_levels == 0 &&
            loaded[1].npcs[0].portrait_key == 0xfedcba9876543210ull,
            "restore different atlas depths and portrait keys for visited worlds");
    }
    const Region region{1000, -2000, 100};
    const auto p = region.project({1025, 800, -1950}, Preview::size);
    check(p.x == 160 && p.y == 64, "+X right, +Z up, Y ignored; translated origin");
    check(region.overlaps(1100, -2000, 1200, -1900), "touching bounds overlap");
    check(!region.overlaps(1101, -2000, 1200, -1900), "outside bounds rejected");

    ExplorationProgress discoveries;
    auto& first_world = discoveries[1];
    check(reveal_exploration(first_world, -3201, 1500) &&
            is_explored(first_world, -3201, 1500) && is_explored(first_world, -3199, 1500) &&
            !reveal_exploration(first_world, -3201, 1500),
        "exploration is idempotent and crosses a negative tile seam");
    check(reveal_exploration(first_world, 10000, 1500) && is_explored(first_world, 10000, 1500) &&
            is_explored(first_world, -3201, 1500) && !is_explored(first_world, 3500, 1500),
        "a position jump opens the destination without revealing the intervening terrain");
    check(reveal_exploration(discoveries[2], 5000, -5000) && !is_explored(discoveries[2], -3201, 1500),
        "worlds track discoveries independently");
    ExplorationTiles adjustable, newly_explored;
    check(exploration_radius_meters(-10) == 10 && exploration_radius_meters(47) == 45 &&
            exploration_radius_meters(500) == 100 &&
            reveal_exploration(adjustable, 200, 200, 25) && !is_explored(adjustable, 4600, 200) &&
            reveal_exploration(adjustable, 200, 200, 50, &newly_explored) &&
            is_explored(newly_explored, 4600, 200) && !is_explored(newly_explored, 200, 200) &&
            !reveal_exploration(adjustable, 200, 200, 10) && is_explored(adjustable, 4600, 200),
        "radius settings snap to the slider and a larger radius reports only new cells");
    const auto bands = explored_bands({{{-1, 0}, exploration_bit(7, 0) | exploration_bit(7, 1)},
        {{0, 0}, exploration_bit(0, 0) | exploration_bit(0, 1)}});
    check(bands.size() == 1 && bands.front().top == -2 && bands.front().bottom == 0 &&
            bands.front().spans == std::vector<ExplorationSpan>{{-1, 1}},
        "world-map fog merges adjacent cells across seams and projects positive Z up");

    ExplorationFogTile fog;
    check(fog.at(0, 0) == 255 && !fog.has_feather(), "an undiscovered tile stays opaque");
    for (auto& row : fog.weights) row.fill(0);
    check(!fog.has_feather(), "a fully explored neighborhood has no fog edge");
    for (auto& row : fog.weights) row.back() = 255;
    constexpr int edge_cell = ExplorationFogTile::side - 1;
    check(fog.has_feather() && fog.feather(edge_cell, 0, 0.5, 0.5) == 0 &&
            fog.feather(edge_cell, 0, 0.75, 0.5) == 128 && fog.feather(edge_cell, 0, 1, 0.5) == 255 &&
            fog.feather(edge_cell, 0, 0.75, 1) == 128,
        "fog softens inward across a tile border with no seams along a straight edge");
    for (auto& row : fog.weights) row.back() = 0;
    fog.weights[0].back() = 128;
    check(fog.feather(edge_cell, 0, 1, 0.5) == 0 && fog.feather(edge_cell, 0, 1, 0) == 64,
        "a fading diagonal neighbor rounds the corner in proportion to its remaining fog");

    std::ostringstream saved;
    check(write_exploration(saved, 42, discoveries), "exploration snapshot serializes");
    reveal_exploration(first_world, -10000, 1500);
    auto restored = discoveries;
    std::istringstream earlier_save(saved.str());
    check(read_exploration(earlier_save, 42, restored) && restored.size() == 2 &&
            is_explored(restored[1], -3201, 1500) && is_explored(restored[2], 5000, -5000) &&
            !is_explored(restored[1], -10000, 1500),
        "an older save replaces later discoveries while restoring both worlds");
    const auto previous = restored;
    std::istringstream overwritten_slot(saved.str());
    std::istringstream incomplete_save(saved.str().substr(0, saved.str().size() - 1));
    check(!read_exploration(overwritten_slot, 43, restored) &&
            !read_exploration(incomplete_save, 42, restored) && restored == previous,
        "stale and incomplete snapshots do not partially replace exploration data");

    constexpr std::array<Vec3, 4> walk{{{0, 0, 0}, {100, 0, 0}, {100, 0, 100}, {200, 0, 100}}};
    check(world_map_walk_next(walk, 1, {70, 0, 0}) == 2 &&
            world_map_walk_next(walk, 1, walk.back()) == 1,
        "autorun follows the waypoints in order, even if a later point is closer");
    check(world_map_walk_next(walk, 2, {100, 210, 100}) == 2,
        "autorun does not advance through a vertically overlapping waypoint on another floor");
    const std::span partial_walk{walk.data(), walk.size() - 1};
    check(world_map_walk_next(partial_walk, 2, {100, 0, 52}) == 2 &&
            world_map_walk_next(partial_walk, 2, {100, 0, 70}) == partial_walk.size(),
        "autorun stops at the last available point with the same arrival tolerance on a partial route");
    check(world_map_walk_on_segment({140, 0, 40}, walk[1], walk[2]) &&
            !world_map_walk_on_segment({100, 0, -40}, walk[1], walk[2]),
        "resuming can skip a waypoint behind the hero when the hero is beside the forward segment");
    const auto walking = advance_world_map_route(walk, {}, {30, 0, 20});
    check(walking.next == 1 && std::abs(world_map_route_head(walk, walking).x - 30) < 0.001f &&
            advance_world_map_route(walk, walking, {10, 0, 0}).fraction == walking.fraction,
        "minimap trims a traversed segment in order and does not restore it when the hero takes a step back");
    check(advance_world_map_route(walk, walking, {101, 200, 80}).next == 1 &&
            advance_world_map_route(walk, walking, {94, 0, 70}).next == 2,
        "minimap accepts a rounded corner on the same floor without jumping to an overlapping floor");
    check(advance_world_map_route(partial_walk, {2, 0.5f}, {100, 0, 85}).next == partial_walk.size(),
        "minimap runs out of line at the last available point of a partial route");

    {
        ItemSearch search;
        search.items = {
            {1, 10, ItemKind::plant, {}, "Szczaw kr\xF3lewski", "szczaw krolewski", 90},
            {2, 20, ItemKind::food, {}, "Chleb", "chleb", 5},
            {3, 10, ItemKind::plant, {}, "Szczaw kr\xF3lewski", "szczaw krolewski", 12},
            {4, 30, ItemKind::other, {}, "Dar", "dar krolewski", 40}};
        search.filter();
        check(search.hits.empty() && search.counts[0] == 2, "Unfiltered map hides items but reports counts");
        search.text = "KROL";
        search.filter();
        check(search.hits == std::vector<int>{2, 3, 0}, "Partial item name searches all categories nearest first");
        search.categories.set(int(ItemKind::plant)).set(int(ItemKind::food));
        search.text = "kr\xF3l";
        search.filter();
        check(search.hits == std::vector<int>{2, 0}, "Item name is intersected with the selected categories");
        search.text.clear();
        search.filter();
        check(search.hits == std::vector<int>{1, 2, 0}, "Clearing text restores all checked groups");
        search.items[1].position = {-10, 0, 0};
        search.items[2].position = {10, 0, 0};
        search.items[0].position = {42, 0, 0};
        WorldMapCamera atlas;
        atlas.viewport = {0, 0, 200, 200};
        atlas.bounds = {-500, -500, 500, 500};
        atlas.zoom = 5;
        const auto& groups = search.groups_at(atlas.scale());
        check(groups.size() == 2 && groups.front().count == 2 && groups.front().center.x == 0 &&
            groups.front().index == 1, "Group across the world origin uses the centroid and nearest item");
        atlas.pan({-96, 0});
        const auto& shifted = search.groups_at(atlas.scale());
        check(!atlas.viewport.contains(atlas.project(search.items[1].point())) &&
            shifted.size() == 2 && shifted.front().count == 2 && atlas.project(shifted.front().center).x == 4,
            "Panning one member off screen keeps the group attached to the terrain");
        check(search.groups_at(2).size() == 3, "Zoom separates nearby items");
        const auto& overview = search.groups_at(.5);
        check(overview.size() == 1 && overview.front().count == 3 && overview.front().center.x == 14,
            "Zooming out weights centroids by item count");
        search.categories.reset(int(ItemKind::food));
        search.filter();
        check(search.groups_at(.5).front().count == 2, "Changing filters invalidates groups at the same scale");
        check(plant_instance("ITPL_PERM_HERB") && plant_instance("ITFO_PLANTS_HERB_01") &&
            !plant_instance("ITFO_BREAD"), "Herb families are separate from regular food");
    }
    {
        const auto name = [](int i) -> std::string_view {
            switch (i) {
            case 1: return "OTHER";
            case 2: return "NPC_KNOWSINFO";
            case 7: return "C_INFO.TRADE";
            case 8: return "NPC_HASITEMS";
            default: return {};
            }
        };
        bool known = false;
        const auto query = [&](std::string_view key, int id) -> std::optional<int> {
            if (key == "NPC_KNOWSINFO" && id == 10) return known;
            if (key == "NPC_HASITEMS" && id == 12) return 2;
            return {};
        };
        int learned{};
        const auto read = [&](int id, int index) -> std::optional<int> {
            if (id == 5 && index == 2) return learned;
            return {};
        };
        constexpr unsigned char mode[]{
            245,5,0,0,0,2, 76,17,0,0,0, 64,1,0,0,0,60, 64,0,0,0,0,60};
        const auto condition_symbol = [&](bool address, int id) -> services::Function {
            if (address && id == 19) return {"MODE", mode, 0, true};
            if (!address && id == 18) return {"NATIVE_PREDICATE", {}, 0, true};
            return {};
        };
        // Other knows the prerequisite dialogue and the skill is still unlearned.
        constexpr unsigned char condition[]{64,0,0,0,0, 245,5,0,0,0,2, 16, 67,1,0,0,0,
            64,10,0,0,0, 62,2,0,0,0, 12, 76,39,0,0,0, 64,1,0,0,0, 60,60};
        bool trade{};
        const auto offered = [&](services::Code code) {
            return services::available({{}, code}, name, read, query, condition_symbol, 11, trade);
        };
        check(!offered(condition), "Locked lesson stays hidden");
        known = true;
        check(offered(condition), "Prerequisite unlocks lesson");
        learned = 1;
        check(!offered(condition), "Already learned skill stays hidden");
        constexpr unsigned char bosper[]{64,1,0,0,0, 245,5,0,0,0,2, 17, 76,39,0,0,0,
            64,1,0,0,0, 80,11,0,0,0, 65,7,0,0,0, 9, 64,1,0,0,0, 60,60};
        check(!offered(bosper) && !trade, "Running quest blocks dynamic trade");
        learned = 2;
        check(offered(bosper) && trade, "Bosper enables trade inside his condition");
        constexpr unsigned char disable[]{64,0,0,0,0, 80,11,0,0,0, 65,7,0,0,0, 9, 64,1,0,0,0,60};
        check(offered(disable) && !trade, "An unnamed dialogue can override a static trade flag");
        constexpr unsigned char enable[]{64,1,0,0,0, 80,20,0,0,0, 65,7,0,0,0, 9, 64,1,0,0,0,60};
        check(services::available({{}, enable}, name, read, query, condition_symbol, 20, trade) && trade,
            "Dynamic trade works with arbitrary mod instance IDs and no dialogue name");
        trade = false;
        check(!services::available({{}, bosper}, name, read, query, condition_symbol, 10, trade) && !trade,
            "A different dialogue's trade assignment is rejected");
        constexpr unsigned char items[]{64,1,0,0,0, 67,1,0,0,0, 64,12,0,0,0, 62,8,0,0,0, 18,60};
        check(offered(items), "Inventory quantity can unlock trade");
        constexpr unsigned char write[]{64,1,0,0,0,65,5,0,0,0,9,64,1,0,0,0,60};
        constexpr unsigned char comparison[]{64,3,0,0,0,64,2,0,0,0,7,60};
        check(!offered(write) && !offered(std::span(condition).first(7)) && offered(comparison),
            "Reject side effects and truncated operands; compare in Daedalus order");
        constexpr unsigned char branched[]{
            61,19,0,0,0, 62,18,0,0,0, 12, 76,22,0,0,0,
            64,0,0,0,0,60, 64,1,0,0,0,60};
        learned = 0;
        check(offered(branched), "A false script predicate determines the result without a native call");
        learned = 1;
        check(!offered(branched), "A branch depending on an unknown native result stays hidden");
        constexpr unsigned char menu[]{
            // Until the first level is learned, add its option and skip the alternative.
            245,5,0,0,0,2, 76,36,0,0,0,
            64,11,0,0,0, 65,3,0,0,0, 64,20,0,0,0, 62,6,0,0,0, 75,56,0,0,0,
            64,11,0,0,0, 65,4,0,0,0, 64,20,0,0,0, 62,6,0,0,0,
            // A non-training callback in the same menu must not appear.
            64,11,0,0,0, 65,9,0,0,0, 64,21,0,0,0, 62,6,0,0,0, 60};
        constexpr unsigned char callback[]{
            67,1,0,0,0, 64,2,0,0,0, 64,1,0,0,0, 62,22,0,0,0, 60};
        constexpr unsigned char back[]{60};
        constexpr unsigned char priced[]{64,0,0,0,0, 76,15,0,0,0, 61,24,0,0,0, 60};
        constexpr unsigned char formatter[]{
            65,35,0,0,0, 9, 65,34,0,0,0, 9, 65,33,0,0,0, 9,
            65,31,0,0,0, 65,33,0,0,0, 16, 76,50,0,0,0,
            65,32,0,0,0, 65,36,0,0,0, 70, 75,50,0,0,0,
            65,36,0,0,0, 65,37,0,0,0, 70, 60};
        constexpr unsigned char level_menu[]{
            65,51,0,0,0, 9,
            65,52,0,0,0, 65,51,0,0,0, 64,50,0,0,0, 61,53,0,0,0, 65,54,0,0,0, 70,
            64,11,0,0,0, 65,54,0,0,0, 64,55,0,0,0, 62,6,0,0,0, 60};
        constexpr unsigned char learn_level[]{
            67,1,0,0,0, 65,56,0,0,0, 64,2,0,0,0, 62,22,0,0,0, 60};
        const auto resolve = [&](bool, int id) -> services::Function {
            switch (id) {
            case 1: return {"OTHER"};
            case 6: return {"INFO_ADDCHOICE"};
            case 20: return {"UNRELATED_MOD_FUNCTION_NAME", callback};
            case 21: return {"BACK", back};
            case 22: return {"NPC_SETTALENTSKILL"};
            case 23: return {"B_TEACHTHIEFTALENT"};
            case 24: return {"B_TEACHFIGHTTALENTPERCENT_GOLD"};
            case 25: return {"C_NPC.LP"};
            case 26: return {"B_RAISEATTRIBUTE"};
            case 27: return {"PAID_LESSON", priced};
            case 28: return {"B_TEACHMAGICCIRCLE"};
            case 31: return {"MOD_SKILL", {}, 0, false, false, 31};
            case 40: return {"B_BUILDLEARNSTRING_MOD", formatter, 0, false, true};
            case 41: return {"NPC_GETINVITEM", {}, 0, true};
            case 42: return {"ITEM"};
            case 43: return {"C_ITEM.NAME"};
            case 50: return {"MAKE_LEVEL_MENU", level_menu, 0, false, 1};
            case 53: return {"STR_FORMAT_II", {}, 0, true};
            case 55: return {"SELECT_LEVEL", learn_level};
            default: return condition_symbol(false, id);
            }
        };
        const auto text = [](int id, unsigned, services::TextSource source = services::TextSource::literal) -> std::string {
            if (source == services::TextSource::item) return id == 50 ? "Mod potion" : "";
            if (source == services::TextSource::talent) return id == 56 ? "Polearm" : "";
            if (id == 3) return "Mod craft II";
            if (id == 4) return "Mod craft I";
            if (id == 9) return "Back";
            if (id == 32) return "Mod skill";
            if (id == 52) return "Level %i: %i gold";
            return {};
        };
        const auto guard = [&](services::Code code, const auto& integers) {
            const auto read_menu = [&](int id, int index) -> std::optional<int> {
                if (index == 0 && integers.contains(id)) return integers.at(id);
                return read(id, index);
            };
            return services::evaluate(code, name, read_menu, query, resolve);
        };
        const auto inspect = [&](services::Code code) {
            services::Lessons lessons;
            int budget = 100;
            services::MenuValues values;
            services::inspect_lessons({"OPEN_CRAFT_MENU", code}, 11, resolve, text, guard, lessons, budget, values);
            return lessons.choices;
        };
        learned = 0;
        check(inspect(menu) == std::vector<std::string>{"Mod craft I"}, "Only the available mod lesson is named");
        learned = 1;
        check(inspect(menu) == std::vector<std::string>{"Mod craft II"}, "Already learned choice is replaced by the next one");
        check(inspect(std::span(menu).subspan(1)).empty(), "Unknown conditions do not expose guarded lessons");
        constexpr unsigned char generated_menu[]{
            65,31,0,0,0, 64,5,0,0,0, 64,0,0,0,0, 61,40,0,0,0,
            64,11,0,0,0, 65,37,0,0,0, 64,27,0,0,0, 62,6,0,0,0, 60};
        check(inspect(generated_menu) == std::vector<std::string>{"Mod skill +5"},
            "A generated label is readable before selection even when the callback would refuse payment");
        constexpr unsigned char item_menu[]{
            64,11,0,0,0, 65,44,0,0,0, 9,
            67,1,0,0,0, 64,50,0,0,0, 62,41,0,0,0, 65,45,0,0,0, 9,
            80,42,0,0,0, 65,43,0,0,0, 65,46,0,0,0, 70,
            65,44,0,0,0, 65,46,0,0,0, 64,27,0,0,0, 62,6,0,0,0, 60};
        check(inspect(item_menu) == std::vector<std::string>{"Mod potion"},
            "Read item recipe labels and dialog IDs assigned while building the menu");
        constexpr unsigned char level_action[]{64,2,0,0,0, 61,50,0,0,0, 60};
        check(inspect(level_action) == std::vector<std::string>{"Polearm - Level 2"},
            "Read a level passed to a menu helper and name the talent it teaches");
        check(services::lesson_title("Bow +5 (Cost: 5 LP)") == "Bow +5" &&
            services::lesson_title("Kowalstwo - zielony. Koszt: 5 PN") == "Kowalstwo - zielony" &&
            services::lesson_title("Rabbit (3 PN, 500 monet)") == "Rabbit" &&
            services::lesson_title("(NAUKA: TAUNT - 25 PN, 500 gold)") == "TAUNT" &&
            services::lesson_title("Sword (level II)") == "Sword (level II)", "Strip prices, not level and effect");
        const auto teaches = [&](services::Code action, services::Code prerequisite = {}) {
            services::Lessons lessons;
            int budget = 100;
            services::MenuValues values;
            services::inspect_lessons({"DIALOG", action}, 11, resolve, text, guard, lessons, budget, values, prerequisite);
            return lessons.teaches || services::calls_teaching({"DIALOG", action}, prerequisite, resolve, budget);
        };
        constexpr unsigned char thief[]{61,23,0,0,0, 60};
        constexpr unsigned char circle[]{61,28,0,0,0, 60};
        constexpr unsigned char bonus[]{61,26,0,0,0, 60};
        check(teaches(thief) && teaches(circle) && teaches(priced) && !teaches(bonus),
            "A visible paid lesson is named even without funds; a stat reward is not");
        constexpr unsigned char unlearned[]{64,0,0,0,0, 65,5,0,0,0, 16,60};
        constexpr unsigned char direct[]{
            64,1,0,0,0, 80,1,0,0,0, 65,25,0,0,0, 1, 80,1,0,0,0, 65,25,0,0,0, 9,
            64,1,0,0,0, 65,5,0,0,0, 9,60};
        check(teaches(direct, unlearned) && !teaches(direct) &&
            !teaches(std::span(direct).subspan(27), unlearned) &&
            !teaches(std::span(direct).first(27), unlearned),
            "Direct teaching needs both a learning-point debit and a previously guarded skill flag");
        constexpr unsigned char guarded_debit[]{
            64,0,0,0,0, 76,48,0,0,0,
            64,1,0,0,0, 80,1,0,0,0, 65,25,0,0,0, 1, 80,1,0,0,0, 65,25,0,0,0, 9,
            64,1,0,0,0, 65,5,0,0,0, 9,60};
        check(teaches(guarded_debit, unlearned), "Handwritten training is named even when payment would be refused");
        auto split = std::to_array(guarded_debit);
        split[6] = 37; // The flag write is outside the block that spends the points.
        check(!teaches(split, unlearned), "Do not combine a debit and an unrelated flag write across branches");
    }
    {
        // Indexed reference, insert with a literal waypoint, then a visual
        // effect referencing the same instance and a second function after RET.
        constexpr unsigned char body[]{
            245, 1, 0, 0, 0, 2, 64, 42, 0, 0, 0, 65, 17, 0, 0, 0, 62, 8, 0, 0, 0,
            67, 42, 0, 0, 0, 61, 23, 0, 0, 0, 60, 64, 0};
        int calls{};
        const auto inspect_call = [&](auto first, int waypoint, auto last) {
            if (first.op == treasure::push_int && first.value == 42 && waypoint == 17 &&
                    last.op == treasure::external && last.value == 8) ++calls;
        };
        check(treasure::inspect(body, inspect_call) && calls == 1, "Read dig reward once without running the script");
        check(!treasure::inspect(std::span(body).first(19), inspect_call) && calls == 1,
            "Truncated script operands are never treated as a reward");
        ItemSearch loot;
        loot.items = {
            {1, 1, ItemKind::potion, {}, "Full health", "full health\npotion", 42},
            {2, 1, ItemKind::potion, {}, "Full health", "full health\npotion", 128, ItemSource::chest, 3, true},
            {2, 2, ItemKind::food, {}, "Apple", "apple", 128, ItemSource::chest},
            {3, -1, ItemKind::treasure, {}, "Buried treasure", "buried treasure", 256, ItemSource::treasure}};
        loot.categories.set(int(ItemKind::chest));
        loot.filter();
        check(loot.counts[int(ItemKind::chest)] == 1 && loot.locations == std::vector<int>{1} &&
            loot.hits == std::vector<int>{1, 2}, "Chest-only filter shows one marker with both stacks");
        loot.text = "health";
        loot.filter();
        check(loot.hits == std::vector<int>{1} && loot.items[1].label(1250) == "Full health \xD7" "3",
            "Full name finds a matching stack in a locked chest");
        loot.categories.reset();
        loot.text = "Potion";
        loot.filter();
        check(loot.hits == std::vector<int>{0, 1}, "Short focus name matches ground and chest in distance order");
        loot.text.clear();
        loot.categories.set(int(ItemKind::potion));
        loot.filter();
        check(loot.locations == std::vector<int>{0, 1}, "Category includes chest contents but not unknown rewards");
        loot.categories.reset().set(int(ItemKind::treasure));
        loot.filter();
        check(loot.hits == std::vector<int>{3} && loot.counts[int(ItemKind::treasure)] == 1,
            "Dig sites can be selected without a regular item category");
        loot.items.pop_back();
        loot.items.push_back({3, 1, ItemKind::potion, {}, "Full health", "full health\npotion", 256, ItemSource::treasure});
        loot.items.push_back({3, 4, ItemKind::other, {}, "Silver cup", "silver cup", 256, ItemSource::treasure});
        loot.filter();
        check(loot.locations == std::vector<int>{3} && loot.hits == std::vector<int>{3, 4},
            "Several scripted rewards belong to the same treasure marker");
        loot.categories.reset();
        loot.text = "health";
        loot.filter();
        check(loot.hits == std::vector<int>{0, 1, 3}, "Inventory name finds loose, stored and buried items");
        loot.items.resize(1);
        loot.filter();
        check(loot.locations == std::vector<int>{0} && !loot.counts[int(ItemKind::chest)] &&
            !loot.counts[int(ItemKind::treasure)], "Looting clears the chest and dig site but keeps the loose potion");
    }
    check(npc_search_key("  \xA3" "ukasz  \x8C" "wi\xEA" "ty ") == "lukasz swiety" &&
            npc_search_key("\xAF\xD3\xA3\xC6 \xA5\xCA\xD1\x8F") == "zolc aenz" &&
            npc_search_key(" \t ").empty(),
        "NPC search folds Polish Windows-1250 names, ignores case and collapses whitespace");
    check(!npc_route_target_moved({0, 0, 0}, {125, 10, 125}) &&
            npc_route_target_moved({0, 0, 0}, {150, 0, 150}) &&
            npc_route_target_moved({0, 0, 0}, {0, 180, 0}),
        "NPC rerouting ignores small movement and detects a change of floor at the same map point");
    check(npc_marker_position({10, 0, 0}, {90, 0, 80}, 0.5).x == 50 &&
            npc_marker_position({10, 0, 0}, {300, 0, 0}, 0).x == 300 &&
            npc_marker_position({10, 0, 0}, {10, 200, 0}, 0).y == 200,
        "NPC marker interpolates walking but snaps on teleports and floor changes");
    check(world_map_walk_next(walk, 3, {100, 0, 100}, 120) == walk.size() &&
            world_map_walk_next(walk, 3, {100, 200, 100}, 120) == 3 &&
            world_map_walk_next(walk, 3, {100, 0, 100}) == 3,
        "NPC autorun stops at conversation distance on the same floor; pin tolerance is unchanged");
    check(std::abs(world_map_remaining_distance(walk, {2, 0.5f}) - 150) < 0.001 &&
            world_map_remaining_distance(walk, {walk.size(), 0}) == 0,
        "distance on the route counts only the remaining segments, including the unfinished segment");

    Preview map({0, 0, 10});
    const Rgb red{240, 2, 20}, blue{10, 4, 240};
    auto triangle = [&map](float left_y, float right_y, Rgb color, bool reverse = false) {
        Vec3 a{-8, left_y, 8}, b{8, right_y, 8}, c{-8, left_y, -8};
        map.add(a, reverse ? c : b, reverse ? b : c, color);
    };
    triangle(10, 10, red);
    triangle(0, 20, blue, true);
    check(map.pixel(50, 50) == red, "near left edge, flat triangle is higher");
    check(map.pixel(170, 50) == blue, "interpolated slope wins on right, reversed winding accepted");
    check(map.pixel(220, 220) != blue, "no fill outside triangle");
    const auto covered = map.coverage();
    map.add({0, 0, 0}, {0, 5, 0}, {0, 0, 3}, red);
    map.add({0, std::numeric_limits<float>::quiet_NaN(), 0}, {2, 0, 0}, {0, 0, 3}, red);
    map.add({20, 2, 20}, {30, 2, 20}, {20, 2, 30}, red);
    check(covered > 0 && map.coverage() == covered, "vertical, nonfinite and out-of-region triangles rejected");
    map.mark_origin({0, 0, 1});
    check(map.pixel(128, 120) == Rgb{241, 202, 115} && map.pixel(128, 136) != Rgb{241, 202, 115},
        "forward +Z points toward top, not bottom");
    check(map.coverage() == covered, "marker does not count as geometry");
    Preview detailed_map({0, 0, 10}, nullptr, true);
    detailed_map.add({-8, 10, 8}, {8, 10, 8}, {-8, 10, -8}, red);
    check(detailed_map.pixel(300, 100) == red && detailed_map.pixel(405, 405) != red &&
        detailed_map.overlay_pixels().size() == 512 * 512, "detailed tiles rasterize on a 512-pixel grid over the same region");

    WorldMapInterior mine({0, 0, 0});
    const auto mine_floor = [](Vec3 from, Vec3 to) -> std::optional<float> {
        if (to.x < 0 || to.x > 6600 || to.z < 0 || to.z > 360) return {};
        if (to.x == 6600) return to.z;
        if (to.z == 60 && from.y >= 300) return 360.f;
        if (to.z != 0 && to.x != 6540) return {};
        if (to.z == 0 && from.y < 180) return 0.f;
        return 360.f;
    };
    for (int edges = 0; edges < 2000 && !mine.complete(); ++edges) mine.advance(mine_floor);
    check(mine.complete() && mine.floor_at(6600, 180) == 180 && mine.floor_at(6300, 0) == 0 &&
            mine.floor_at(6300, 60) == 360 && !mine.floor_at(6300, 120),
        "interior flood keeps the ramp and upper branches on one projection without filling solid rock");
    check(mine.shows({6300, 350, 60}, 40) && !mine.shows({6300, 350, 0}, 40),
        "projected floor height distinguishes pins and markers in overlapping passages");
    check(!mine.shows({6300, 0, 120}, 40) && mine.shows({6300, 0, 120}, 40, true) &&
            !mine.shows({6300, 350, 0}, 40, true),
        "the surface underlay keeps markers and route segments visible outside the interior footprint only");
    const auto mine_tile = InteriorPlan::sample_region(hud_tile_region(hud_tile_at(6300, 0)),
        [&](float x, float z) { return mine.floor_at(x, z); });
    Preview mine_slice({6300, 0, 27}, &mine_tile);
    const auto add_mine_face = [&](float y, Rgb color) {
        mine_slice.add({6273, y, 27}, {6327, y, 27}, {6327, y, -27}, color);
        mine_slice.add({6273, y, 27}, {6327, y, -27}, {6273, y, -27}, color);
    };
    add_mine_face(0, red);
    add_mine_face(360, blue);
    add_mine_face(580, blue);
    check(mine_slice.pixel(128, 128) == red && mine_slice.coverage() > 0,
        "interior tile draws the chosen floor and cuts away both the ceiling and the overlapping floor");
    mine.resume({6900, 0, 0});
    check(!mine.complete() && mine.floor_at(6900, 0) == 0 && mine.floor_at(6300, 60) == 360,
        "entering a room beyond a closed passage extends the current projection");

    const auto overlap_tile = hud_tile_at(6300, 0);
    const auto distant_tile = hud_tile_at(180, 0);
    const auto previous_overlap = mine.tiles().at(overlap_tile);
    const auto previous_distant = mine.tiles().at(distant_tile);
    const auto focus_mine_floor = [&](float height) {
        const Vec3 entrance{6300, height, 0};
        InteriorPlanBuilder focus(entrance, 120);
        mine.select_floor(entrance);
        while (!focus.complete()) {
            if (const auto point = focus.advance([&](Vec3, Vec3 to) -> std::optional<float> {
                if (to.z != 0) return {}; // Separate passage, no connection on this floor.
                return height;
            })) mine.select_floor(*point);
        }
    };
    focus_mine_floor(360);
    check(mine.floor_at(6240, 0) == 360 && !mine.shows({6300, 0, 0}, 40) &&
            mine.tiles().at(overlap_tile) > previous_overlap && mine.tiles().at(distant_tile) == previous_distant,
        "selecting the floor under the hero refreshes the connected overlap without invalidating the rest of the map");
    const auto selected_revision = mine.revision();
    focus_mine_floor(360);
    check(mine.revision() == selected_revision, "reconfirming a floor does not invalidate already rendered tiles");
    focus_mine_floor(0);
    check(mine.floor_at(6240, 0) == 0 && mine.floor_at(6300, 60) == 360 &&
            mine.tiles().at(distant_tile) == previous_distant,
        "returning downstairs restores the lower corridor while retaining the non-overlapping upper branch");

    EnclosedFloorSurvey temple;
    const auto floor_quad = [&](float left, float right, float south, float north, float low, float high) {
        const Vec3 a{left, low, south}, b{right, high, south}, c{right, high, north}, d{left, low, north};
        for (auto corner : {b, d}) {
            temple.begin_triangle(a, corner, c);
            while (!temple.rasterize_batch()) {}
        }
    };
    floor_quad(-90, 9290, -180, 180, 0, 0);
    // Isolated overlap fragments must not hide the connected floor or
    // interrupt the survey before the last room.
    for (int i = 0; i < 40; ++i) {
        const auto x = float(1200 + i * 180);
        floor_quad(x - 20, x + 20, -20, 20, 540, 540);
    }
    floor_quad(120, 840, -120, 240, 360, 360);
    floor_quad(840, 1200, 60, 240, 360, 0);
    floor_quad(12000, 12720, -180, 180, 40, 40); // detached room, no waypoint
    temple.finish_geometry({0, 0, 0});
    bool projected = false;
    for (int i = 0; i < 1000 && !projected; ++i) projected = temple.project_batch();
    const auto temple_map = std::move(temple).take_plan();
    check(projected && !temple_map.limited() && temple_map.floor_at(360, 240) == 360 &&
            temple_map.floor_at(360, 0) == 0 && temple_map.floor_at(960, 240) == 240,
        "closed-world projection includes the upper branch and ramp, but prefers the connected floor at overlaps");
    check(temple_map.floor_at(12360, 0) == 40 && !temple_map.floor_at(10020, 0),
        "closed-world scan includes a detached room beyond all overlap fragments without filling the gap");
    check(temple_map.shows({3600, 0, 0}, 40) && !temple_map.shows({3600, 540, 0}, 40),
        "isolated overlaps do not replace the walking floor");

    EnclosedFloorSurvey from_upper_passage;
    for (float x : {0.f, 60.f, 120.f}) {
        from_upper_passage.sample({x, 0, 0});
        from_upper_passage.sample({x, 360, 0});
    }
    from_upper_passage.sample({180, 0, 0});
    from_upper_passage.finish_geometry({60, 360, 0});
    while (!from_upper_passage.project_batch()) {}
    const auto upper_plan = std::move(from_upper_passage).take_plan();
    check(upper_plan.floor_at(0, 0) == 360 && upper_plan.floor_at(180, 0) == 0,
        "starting upstairs prefers its floor at overlaps and retains non-overlapping rooms downstairs");

    constexpr HudTileBounds large_interior{{-1563, -1563}, {1563, 1563}};
    const int coarsest = interior_overview_level(large_interior);
    const auto first_page = interior_overview_page(large_interior.first, coarsest);
    const auto last_page = interior_overview_page(large_interior.last, coarsest);
    check((last_page.x - first_page.x + 1) * (last_page.z - first_page.z + 1) <= interior_overview_page_limit,
        "interior overview fits even the largest supported world in its independent page budget");

    constexpr int overview_side = interior_overview_page_pixels;
    constexpr int overview_patch = interior_overview_tile_pixels;
    std::vector<std::uint32_t> interior_page(overview_side * overview_side);
    std::array<Texel, overview_patch * overview_patch> patch{};
    patch.front() = {{255, 0, 0}, 255};
    write_interior_overview_patch(patch, interior_page, {-1, -1}, interior_overview_first_level);
    patch.front() = {{0, 0, 255}, 255};
    write_interior_overview_patch(patch, interior_page, {-8, -8}, interior_overview_first_level);
    check(interior_overview_page({-1, -1}, 3) == TileKey{-1, -1} &&
            interior_page[overview_side - overview_patch] == 0xffff0000u &&
            interior_page[(overview_side - overview_patch) * overview_side] == 0xff0000ffu &&
            interior_page[0] == 0,
        "overview patches preserve both ends of a page and map east/north correctly at negative world coordinates");
    patch[1] = {{255, 0, 0}, 255};
    write_interior_overview_patch(patch, interior_page, {0, 15}, 4);
    check(interior_page[0] == 0xff7f007fu && interior_page[1] == 0,
        "overview downsampling preserves narrow paths and keeps unsurveyed pixels transparent");
    check(interior_overlay_argb({{20, 40, 60}, 0}) == 0 &&
            interior_overlay_argb({{20, 40, 60}, 255}) == 0xff14283cu,
        "detailed floors replace only covered pixels of the surface map");

    const auto stacked_corridors = [](Vec3 from, Vec3 to) -> std::optional<float> {
        if (to.x < -60 || to.x > 240 || to.z < -60 || to.z > 60) return {};
        if (from.z == 0 && to.z == 0 && from.x == 0 && to.x == 60) return {}; // wall
        if (to.z == -60) return 1000.f; // separated vertical shaft
        return (from.y > 320 ? 480.f : 0.f) + to.x * 0.5f;
    };
    InteriorPlanBuilder lower({0, 0, 0}), upper({0, 480, 0});
    for (auto* builder : {&lower, &upper}) {
        while (!builder->complete()) builder->advance(stacked_corridors);
    }
    check(lower.plan().floor_at(240, 0) == 120 && upper.plan().floor_at(240, 0) == 600,
        "the same horizontal position keeps the layer connected to the seed through a ramp");
    InteriorPlanBuilder distant({0, 0, 0}, int(hud_world_radius(hud_min_zoom_percent)));
    while (!distant.complete()) {
        distant.advance([](Vec3, Vec3 to) -> std::optional<float> {
            if (to.z != 0 || to.x < 0) return {};
            return 0.f;
        });
    }
    check(distant.plan().floor_at(14400, 0) == 0 && !distant.plan().floor_at(14460, 0),
        "the connected floor extends to the zoomed-out reach and stops at its configured bound");
    check(lower.plan().floor_at(60, 0) == 30,
        "a blocked edge still lets the plan reach a floor via another route");
    check(!lower.plan().floor_at(0, -60) && !upper.plan().floor_at(0, -60),
        "an opening with too large a vertical step does not extend the plan");
    const InteriorPlan shifted({12, 0, -17});
    check(shifted.floor_at(-29, 29) == 0 && !shifted.floor_at(31, 29),
        "interior floor samples share a fixed world grid across small changes to the seed");
    Preview interior({0, 0, 100}, &lower.plan());
    const MapVertex ia{{-80, -40, 80}, {0, 0}}, ib{{80, 40, 80}, {0, 0}}, ic{{-80, -40, -80}, {0, 0}};
    const auto floor_texture = Texture::decode(TextureFormat::rgb8, 1, 1, 3,
        std::array<std::uint8_t, 3>{12, 230, 41});
    interior.add_surface(ia, ib, ic, red, &floor_texture, false);
    check(interior.pixel(96, 90).g > 150 && interior.pixel(52, 180) == map_background,
        "interior rasterization keeps the real texture only on the reachable sloped floor");
    const auto painted_floor = interior.pixel(96, 90);
    interior.add({-80, 300, 80}, {80, 300, 80}, {-80, 300, -80}, blue);
    check(interior.pixel(96, 90) == painted_floor, "an overlapping roof cannot overwrite the interior floor");
    const auto overlay = interior.overlay_pixels();
    check(overlay[90 * Preview::size + 96].alpha == 255 &&
        overlay[90 * Preview::size + 96].color == painted_floor &&
        overlay[180 * Preview::size + 52].alpha == 0,
        "the interior overlay preserves the original terrain wherever no floor is drawn");
    const InteriorPlan ground_plan({0, 0, 0}), upstairs_plan({0, 240, 0});
    Preview ground_room({0, 0, 100}, &ground_plan);
    Preview upstairs_room({0, 0, 100}, &upstairs_plan);
    const auto room_surface = [](Preview& room, float height, Rgb color, std::optional<float> base = {}) {
        room.add_surface({{-60, height, 60}, {}}, {{60, height, 60}, {}}, {{0, height, -60}, {}},
            color, nullptr, false, false, base);
    };
    room_surface(ground_room, 0, blue);
    room_surface(upstairs_room, 240, blue);
    const auto ground_color = ground_room.pixel(128, 128);
    const auto upstairs_color = upstairs_room.pixel(128, 128);
    room_surface(ground_room, 100, red, 0.f);
    room_surface(upstairs_room, 100, red, 0.f);
    check(ground_room.pixel(128, 128) != ground_color && upstairs_room.pixel(128, 128) == upstairs_color,
        "furniture above the floor slice appears only on its own storey");
    const auto prop_color = ground_room.pixel(128, 128);
    room_surface(ground_room, 340, blue, 240.f);
    room_surface(ground_room, 200, blue);
    check(ground_room.pixel(128, 128) == prop_color && ground_room.overlay_pixels()[106 * Preview::size + 83].alpha == 0,
        "upper-storey furniture and ceiling geometry do not cover the current floor or extend its mask");
    Preview decorations({0, 0, 100});
    const MapVertex da{{-80, 10, 80}, {}}, db{{80, 10, 80}, {}}, dc{{-80, 10, -80}, {}};
    decorations.add_surface(da, db, dc, red, &floor_texture, false);
    const auto model_coverage = decorations.coverage();
    const MapVertex oa{{-80, 0, 80}, {}}, ob{{80, 30, 80}, {}}, oc{{-80, 0, -80}, {}};
    const auto transparent_occluder = Texture::decode(TextureFormat::rgba8, 1, 1, 4,
        std::array<std::uint8_t, 4>{0, 0, 0, 0});
    decorations.add_surface(oa, ob, oc, {}, &transparent_occluder, true, true);
    check(decorations.coverage() == model_coverage, "transparent terrain does not hide scenery");
    decorations.add_surface(oa, ob, oc, {}, nullptr, false, true);
    const auto visible_models = decorations.overlay_pixels();
    check(visible_models[50 * Preview::size + 50].alpha == 255 &&
        visible_models[50 * Preview::size + 170].alpha == 0 &&
        decorations.coverage() < model_coverage && decorations.textured_coverage() == decorations.coverage(),
        "only the part of a textured model below opaque terrain is removed from the overlay");
    const auto half_fade = hud_fade_weight(250, 500);
    const auto fading_floor = hud_mix_overlay({}, {red, 255}, half_fade);
    check(hud_fade_weight(0, 500) == 0 && half_fade == 128 && hud_fade_weight(600, 500) == 255 &&
        fading_floor.alpha == half_fade && fading_floor.color == red,
        "floor animation keeps the underlying terrain visible throughout the crossfade");
    const auto floor_exit = hud_mix_overlay(fading_floor, {}, half_fade);
    check(floor_exit.alpha == 64 && floor_exit.color == red &&
        hud_mix_rgb(blue, floor_exit.color, floor_exit.alpha) == Rgb{68, 3, 185},
        "an interrupted fade-out continues from the currently blended floor");

    const Preview blank({0, 0, 4000});
    const auto background = blank.pixel(0, 0);
    check(hud_marker_pixel(background, {0, -1}, 64, 54, 128) != background &&
        hud_marker_pixel(background, {1, 0}, 64, 54, 128) == background &&
        hud_marker_pixel(background, {1, 0}, 74, 64, 128) != background,
        "live HUD heading rotates in place without moving the viewport");
    check(hud_tile_at(-0.1, -3200) == TileKey{-1, -1} && hud_tile_at(0, 3200) == TileKey{0, 1},
        "HUD tile grid floors negative coordinates and assigns exact boundaries");
    check(hud_world_radius(hud_default_zoom_percent) == union_hud_radius_world &&
        hud_world_radius(hud_min_zoom_percent) == 4 * union_hud_radius_world &&
        hud_world_radius(hud_max_zoom_percent) == 1440,
        "continuous zoom uses exact 25%, 100%, and 250% world radii");
    const double held_zoom = hud_zoom_after_hold(100, 1, 0.125);
    check(held_zoom > 100 && held_zoom < 125 &&
        std::abs(hud_zoom_after_hold(held_zoom, -1, 0.125) - 100) < 1e-9 &&
        hud_zoom_after_hold(25, 1, 4) == 250 && hud_zoom_after_hold(250, -1, 4) == 25,
        "holding a zoom key changes zoom continuously, reversibly, and within exact limits");
    check(legacy_hud_zoom_percent(-1) == 51.2 && legacy_hud_zoom_percent(2) == 100 &&
        legacy_hud_zoom_percent(5) == 195.3125 && legacy_hud_zoom_percent(6) == 100,
        "saved zoom steps preserve their world radius when read as continuous zoom");
    for (float position : {-3200.1f, -3200.0f, -1600.0f, -0.1f, 0.0f, 1600.0f, 3199.9f}) {
        const Vec3 origin{position, 0, -position};
        const auto center = hud_tile_at(origin.x, origin.z);
        constexpr auto widest_radius = hud_world_radius(hud_min_zoom_percent);
        const double radius = widest_radius * HudDial{0.25}.terrain_window_scale();
        const auto [first, last] = hud_tile_bounds(origin, radius + hud_filter_radius(2 * radius / 128) * tile_texel_world);
        check(first.x >= center.x - hud_tile_cache_radius && last.x <= center.x + hud_tile_cache_radius &&
            first.z >= center.z - hud_tile_cache_radius && last.z <= center.z + hud_tile_cache_radius,
            "widest zoom and filter fit in the tile cache on both sides of world seams");
    }
    const auto tile_region = hud_tile_region({-1, 1});
    check(tile_region.x == -1600 && tile_region.z == 4800 && tile_region.radius == 1600,
        "HUD tile region is fixed in world coordinates");
    check(hud_distance_to_tile({-1600, 0, 4800}, {-1, 1}) == 0 &&
        hud_distance_to_tile({-1600, 0, 4800}, {0, 2}) == 1600,
        "the square map reaches a tile when it touches the nearest tile edge or corner");
    const auto stripes = [](TileKey, int x, int) {
        const auto value = std::uint8_t(x % 2 ? 255 : 0);
        return Rgb{value, value, value};
    };
    for (int phase = 0; phase <= 8; ++phase) {
        const auto x = hud_filter_axis<2>(tile_texel_world * phase / 8.0);
        const auto color = hud_filter_pixel(x, hud_filter_axis<2>(0), stripes);
        check(color.r >= 127 && color.r <= 128, "fine stripes stay gray during subpixel motion across a seam");
    }
    const auto seam = hud_filter_axis<2>(0);
    check(seam[0].tile == -1 && seam[0].local == 254 && seam[2].tile == 0 && seam[2].local == 0,
        "area footprint crosses the tile boundary with correct negative indices");
    const auto edge = [](TileKey key, int, int) {
        return key.x < 0 ? Rgb{0, 0, 0} : Rgb{200, 200, 200};
    };
    const auto split = hud_filter_pixel(seam, hud_filter_axis<2>(0), edge);
    check(split == Rgb{100, 100, 100}, "tile border blends source colors by area without clamping to one tile");
    check(hud_filter_pixel(hud_filter_axis<2>(tile_texel_world), seam, edge) == Rgb{175, 175, 175},
        "the filter retains contrast a texel away from a terrain edge");
    const auto fallback_taps = hud_filter_axis<3>(-0.125 * tile_texel_world);
    check(hud_filter_pixel(fallback_taps, fallback_taps, [=](TileKey, int, int) { return red; }) == red,
        "the wider fallback filter preserves constant colors");
    const auto wide_before = hud_filter_axis<7>(-0.1 * tile_texel_world, 4.5);
    const auto wide_after = hud_filter_axis<7>(0.1 * tile_texel_world, 4.5);
    const auto before_pan = hud_filter_pixel(wide_before, wide_before, edge);
    const auto after_pan = hud_filter_pixel(wide_after, wide_after, edge);
    check(before_pan.r < 100 && after_pan.r > 100 && after_pan.r - before_pan.r < 10,
        "the zoomed-out filter blends an edge smoothly as the view pans across it");
    check(hud_filter_radius(tile_texel_world / 2) == 1 &&
        hud_filter_radius(8 * tile_texel_world) > 6, "filter support grows with the world area of an output pixel");
    const auto check_row_filter = [&]<int Radius, int TileSize = Preview::size>() {
        constexpr int width = 24;
        constexpr double texel_world = double(hud_tile_side) / TileSize;
        std::array<std::array<TileTap, 2 * Radius + 1>, width> xs;
        for (int x = 0; x < width; ++x) xs[x] = hud_filter_axis<Radius, TileSize>((x - 11.6) * texel_world);
        unsigned cached_reads{}, reference_reads{};
        const auto color_at = [](TileKey tile, int x, int y) {
            return Rgb{std::uint8_t(x), std::uint8_t(y), std::uint8_t((tile.x + tile.z + 2) * 63)};
        };
        HudRowFilter<width, 2 * Radius + 1, TileSize> filter;
        bool matches = true;
        for (int y = 0; y < width; ++y) {
            const auto zs = hud_filter_axis<Radius, TileSize>((11.3 - y) * texel_world);
            const auto active = filter.prepare(xs, zs, [&](TileKey key, int x, int row) {
                ++cached_reads;
                return color_at(key, x, row);
            });
            for (int x = 0; x < width; ++x) {
                const auto actual = filter.pixel(active, zs, x);
                const auto expected = hud_filter_pixel<TileSize>(xs[x], zs, [&](TileKey key, int column, int row) {
                    ++reference_reads;
                    return color_at(key, column, row);
                });
                matches &= std::abs(actual.r - expected.r) <= 1 &&
                    std::abs(actual.g - expected.g) <= 1 && std::abs(actual.b - expected.b) <= 1;
            }
        }
        check(matches && cached_reads < reference_reads / 2,
            "separable HUD filter preserves colors across tile seams while reusing source rows");
    };
    check_row_filter.operator()<1>();
    check_row_filter.operator()<2, Preview::detail_size>();
    check_row_filter.operator()<2>();
    check_row_filter.operator()<3>();
    check(hud_dial_pixel(red, 64, 64, 128) == 0xfff00214u, "dial center preserves the opaque map");
    check(hud_dial_pixel(red, 0, 0, 128) == 0 && hud_dial_pixel(red, 127, 127, 128) == 0,
        "dial corners are transparent");
    check(hud_dial_pixel(red, 64, 3, 128) == 0xffd0b57du, "dial retains the fixed brass north tick");
    const auto rim_alpha = hud_dial_pixel(red, 64, 1, 128) >> 24;
    check(rim_alpha > 0 && rim_alpha < 255, "dial outer rim fades to transparent");
    check(hud_dial_pixel_256({241, 3, 21}, 128, 128) == 0xfff10315u,
        "supersampled dial preserves all eight bits per channel at the center");
    check(hud_dial_pixel_256(red, 0, 0) == 0, "supersampled dial leaves the corner transparent");
    const auto fringe = hud_dial_pixel_256(red, 128, 3) >> 24;
    check(fringe > 0 && fringe < 255, "supersampled dial preserves partial alpha on the rim");
    unsigned sum{};
    for (int y = 0; y < 4; ++y) {
        for (int x = 0; x < 4; ++x) {
            const auto pixel = hud_argb4444(0x807f7f7fu, x, y);
            sum += pixel & 15;
            check((pixel >> 12) == 8, "dial dithering does not alter alpha");
        }
    }
    check(sum == 120 && hud_argb4444(0x00ffffffu, 0, 0) == 0,
        "dither preserves mean midtone and transparent corners");
    check(hud_terrain_argb1555({255, 128, 0}, 128, 128) == 0xfe00 &&
        hud_terrain_argb1555({255, 128, 0}, 0, 0) == 0x7e00,
        "layered terrain retains five-bit colors and transparent corners");
    check(hud_terrain_argb1555(map_background, 128, 128) ==
        hud_terrain_argb1555(map_background, 129, 128),
        "flat terrain colors are independent of pixel position");
    check(hud_bezel_argb4444(128, 128, 256) == 0 && hud_bezel_argb4444(0, 0, 256) == 0 &&
        (hud_bezel_argb4444(128, 9, 256) >> 12) == 15,
        "bezel overlay leaves the terrain and corners clear and covers the terrain cutoff");
    check(hud_bezel_argb4444(256, 256, 512) == 0 && hud_bezel_argb4444(0, 0, 512) == 0 &&
        (hud_bezel_argb4444(256, 18, 512) >> 12) == 15,
        "512px bezel keeps the same normalized layout");
    check(hud_bezel_argb4444(259, 28, 512) == 0x8cb7 &&
        hud_bezel_argb4444(483, 259, 512) == 0x8cb7 &&
        hud_bezel_argb4444(252, 483, 512) == 0x8cb7 &&
        hud_bezel_argb4444(28, 252, 512) == 0x8cb7,
        "all four compass ticks have the same brass color and smooth edges under rotation");
    const HudDial default_dial{};
    for (const HudDial dial : {HudDial{0.5}, HudDial{2.0}}) {
        const double half = bezel_size / 2.0 * dial.canvas_scale();
        const double world_edge = union_hud_radius_world * dial.terrain_window_scale() * dial.edge() / half;
        check(std::abs(world_edge - union_hud_radius_world * dial_radius) < 1e-6,
            "resizing the dial retains the same visible world span");
        check(std::abs(half - dial.edge() - (bezel_size / 2.0 - default_dial.edge())) < 1e-6,
            "resizing the dial leaves the padding outside the rim fixed");
    }
    check((hud_terrain_argb1555(red, 256, 9, 512, HudDial{2.0}) & 0x8000) != 0 &&
        (hud_terrain_argb1555(red, 256, 7, 512, HudDial{2.0}) & 0x8000) == 0 &&
        (hud_bezel_argb4444(512, 20, 1024, HudDial{2.0}) >> 12) == 15,
        "the enlarged terrain cutoff stays underneath the enlarged bezel");
    check(hud_marker_pixel(background, {0, -1}, 128, 108, 256) != background &&
        hud_marker_pixel(background, {0, -1}, 128, 98, 256) == background,
        "the smaller arrow has a shorter tip at 256 pixels");
    check(hud_marker_pixel(background, {0, -1}, 128, 108, 256, 2.0 / 3.0) == background &&
        hud_marker_pixel(background, {0, -1}, 128, 116, 256, 2.0 / 3.0) != background,
        "larger HUD keeps the arrow smaller relative to the dial");
    const auto tip_edge = hud_marker_pixel({0, 0, 0}, {0, -1}, 128, 103, 256);
    check(tip_edge.r > 0 && tip_edge.r < 0x27, "the arrow tip blends partially covered pixels");

    check(HudRotation::following(heading_on_map({0, 0, 1})) == HudRotation{},
        "facing north preserves the original map orientation");
    const auto east_up = HudRotation::following(heading_on_map({1, 0, 0}));
    const auto forward = east_up.to_world(hud_north);
    const auto north_label = east_up.to_screen(hud_north);
    check(forward.x == 1 && forward.y == 0 && north_label.x == -1 && north_label.y == 0,
        "facing east puts eastern terrain above the hero and moves the north label left");
    const auto diagonal_up = HudRotation::following(heading_on_map({1, 0, -1}));
    const auto screen_offset = diagonal_up.to_screen(diagonal_up.to_world({3, -4}));
    check(std::abs(screen_offset.x - 3) < 1e-6 && std::abs(screen_offset.y + 4) < 1e-6,
        "diagonal rotation preserves terrain scale and uses the inverse transform for compass labels");

    Preview clipped({0, 0, 10});
    clipped.add({-30, -5, 30}, {30, -5, 30}, {-30, -5, -30}, red);
    check(clipped.pixel(0, 0) == red, "triangle crossing map extent is clipped, not discarded");
    const auto bmp = clipped.bmp();
    check(bmp.size() == 54 + 256 * 256 * 3 && bmp[0] == 'B' && bmp[1] == 'M', "BMP header and size");
    check(bmp[22] == 0 && bmp[23] == 255 && bmp[24] == 255 && bmp[25] == 255, "top-down BMP height");
    check(bmp[54] == red.b && bmp[55] == red.g && bmp[56] == red.r, "BMP encodes BGR");

    constexpr std::array<std::uint8_t, 12> rgb565{
        0x00, 0xf8, 0xe0, 0x07, 0xca, 0xfe, 0x1f, 0x00, 0xff, 0xff, 0xca, 0xfe};
    const auto texture = Texture::decode(TextureFormat::rgb565, 2, 2, 6, rgb565);
    check(!texture.has_transparency(), "opaque mips do not need cutout sampling");
    std::array<std::uint8_t, 16> barrier{};
    check(Texture::decode(TextureFormat::dxt3, 4, 4, 16, barrier).fully_transparent(),
        "fully transparent ocean helper can be omitted from bounds");
    barrier[7] = 0xf0;
    check(!Texture::decode(TextureFormat::dxt3, 4, 4, 16, barrier).fully_transparent() &&
        !Texture{}.fully_transparent(), "preserve partially visible and missing helper textures");
    check(texture.sample_repeat(-0.75, 1.25).color == Rgb{255, 0, 0}, "repeat UV wraps negative coordinates");
    check(texture.sample_repeat(0.25, 0.75).color == Rgb{0, 0, 255}, "RGB565 honors padded pitch");
    check(texture.sample_repeat(0.5, 0.25).color == Rgb{128, 128, 0}, "bilinear filter at a texel boundary");
    check(Texture::decode(TextureFormat::rgb565, 2, 2, 3, rgb565).empty() &&
        Texture::decode(TextureFormat::rgb565, 2, 2, 6, std::span(rgb565).first(9)).empty(),
        "bad pitch and truncated rows rejected");
    constexpr std::array<std::uint8_t, 8> bc1{0, 0, 0xff, 0xff, 0x07, 0, 0, 0};
    const auto cutout = Texture::decode(TextureFormat::dxt1, 4, 4, 8, bc1);
    check(cutout.sample_repeat(0.125, 0.125).alpha == 0 &&
        cutout.sample_repeat(0.375, 0.125).color == Rgb{255, 255, 255}, "DXT1 punch-through and color indices");
    constexpr std::array<std::uint8_t, 16> bc2{0xf0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0xff, 0xff, 0xff, 0, 0, 0};
    const auto dxt3 = Texture::decode(TextureFormat::dxt3, 4, 4, 16, bc2);
    check(dxt3.sample_repeat(0.125, 0.125).alpha == 0 && dxt3.sample_repeat(0.375, 0.125).alpha == 255 &&
        dxt3.sample_repeat(0.375, 0.125).color == Rgb{170, 170, 170}, "DXT3 alpha and four-color mode");
    constexpr std::array<std::uint8_t, 16> bc3{0, 200, 0x3e, 0, 0, 0, 0, 0,
        0, 0, 0xff, 0xff, 0, 0, 0, 0};
    const auto dxt5 = Texture::decode(TextureFormat::dxt5, 2, 1, 16, bc3);
    check(dxt5.sample_repeat(0.25, 0.5).alpha == 0 && dxt5.sample_repeat(0.75, 0.5).alpha == 255,
        "DXT5 alpha endpoints and partial block");

    // Two RGB565 levels: a 1x1 green mip followed by a 2x2 red mip.
    std::array<std::uint8_t, 46> ztex{'Z', 'T', 'E', 'X'};
    ztex[8] = 8; ztex[12] = 2; ztex[16] = 2; ztex[20] = 2;
    ztex[36] = 0xe0; ztex[37] = 0x07;
    for (int i = 39; i < int(ztex.size()); i += 2) ztex[i] = 0xf8;
    check(Texture::decode_ztex(ztex).sample_repeat(0.25, 0.25).color == Rgb{255, 0, 0},
        "ZTEX skips the smaller mip before decoding the selected mip");
    check(Texture::decode_ztex(std::span(ztex).first(45)).empty(), "ZTEX rejects truncated mip data");
    ztex[4] = 1;
    check(Texture::decode_ztex(ztex).empty(), "ZTEX rejects an unsupported header version");

    std::vector<std::uint8_t> zoom_mips(36 + (32 * 32 + 64 * 64) * 2);
    std::copy_n("ZTEX", 4, zoom_mips.begin());
    zoom_mips[8] = 8; zoom_mips[12] = 64; zoom_mips[16] = 64; zoom_mips[20] = 2;
    for (std::size_t i = 36 + 32 * 32 * 2; i < zoom_mips.size(); i += 2) zoom_mips[i + 1] = 0xf8;
    check(Texture::decode_ztex(zoom_mips).sample_repeat(0.5, 0.5).color == Rgb{} &&
        Texture::decode_ztex(zoom_mips, true).sample_repeat(0.5, 0.5).color == Rgb{255, 0, 0},
        "normal and detailed tiles choose the 32px and 64px material mips respectively");

    // 4096² DXT1, ten levels down to 8². No full-size image is allocated by the reader.
    std::array<std::uint8_t, 36> hd{};
    std::copy_n("ZTEX", 4, hd.begin());
    hd[8] = 10; hd[13] = hd[17] = 16; hd[20] = 10;
    constexpr std::size_t hd_size = 11184836;
    std::size_t transferred = 0;
    const auto read_hd = [&](std::size_t offset, std::span<std::uint8_t> out) {
        transferred += out.size();
        if (!offset && out.size() == hd.size()) std::copy(hd.begin(), hd.end(), out.begin());
        else if ((offset == 196 && out.size() == 512) || (offset == 708 && out.size() == 2048)) {
            for (std::size_t i = 0; i < out.size(); i += 8) out[i + 1] = 0xf8;
        } else return false;
        return true;
    };
    check(Texture::read_ztex(hd_size, read_hd, 32).sample_repeat(0, 0).color == Rgb{255, 0, 0} &&
        transferred == 548, "4K terrain reads only header and 32px mip");
    transferred = 0;
    check(Texture::read_ztex(hd_size, read_hd, 64).sample_repeat(0, 0).color == Rgb{255, 0, 0} &&
        transferred == 2084, "4K detailed terrain reads only header and 64px mip");
    check(Texture::read_ztex(hd_size - 1, read_hd, 32).empty(), "reject truncated HD tail even when mip exists");
    const Preview normal_view({0, 0, 128}), close_view({0, 0, 128}, nullptr, true);
    std::array<MapVertex, 3> terrain_uv{{{{0, 0, 0}, {0, 0}}, {{64, 0, 0}, {0.125, 0}}, {{0, 0, 64}, {0, 0.125}}}};
    const auto close_side = close_view.texture_side(terrain_uv, true);
    check(normal_view.texture_side(terrain_uv, false) == 512 && close_side == 1024,
        "a fraction of a large terrain texture scales with tile resolution");
    terrain_uv[1].uv.x = terrain_uv[2].uv.y = 8;
    check(normal_view.texture_side(terrain_uv, false) == 32 && close_view.texture_side(terrain_uv, true) == 64,
        "repeated ground texture on the same geometry keeps small mips");
    terrain_uv[1].uv.x = terrain_uv[2].uv.y = 0;
    check(normal_view.texture_side(terrain_uv, false) == 32, "collapsed UVs do not request HD mips");
    const auto large_surface = Texture::read_ztex(hd_size, [&](std::size_t offset, std::span<std::uint8_t> out) {
        if (!offset) return read_hd(offset, out);
        if (offset != 174788 || out.size() != 524288) return false;
        out[1] = 0xf8;
        return true;
    }, close_side);
    check(large_surface.sample_repeat(0.5 / 1024, 0.5 / 1024).color == Rgb{255, 0, 0} &&
        large_surface.sample_repeat(4.5 / 1024, 0.5 / 1024).color == Rgb{},
        "a single DXT block stays distinct in a 1024px terrain mip");
    hd[13] = hd[17] = 32; hd[20] = 1;
    unsigned rows = 0;
    const auto single_hd = Texture::read_ztex(36 + 8192 * 8192 / 2, [&](std::size_t offset, std::span<std::uint8_t> out) {
        if (!offset) std::copy(hd.begin(), hd.end(), out.begin());
        else {
            if (out.size() != 16384 || offset != 36 + (rows * 16 + 8) * 16384) return false;
            ++rows;
            for (std::size_t i = 0; i < out.size(); i += 8) out[i + 1] = 0xf8;
        }
        return true;
    }, 32);
    check(rows == 128 && single_hd.sample_repeat(0, 0).color == Rgb{255, 0, 0},
        "8K single-mip texture uses bounded DXT row sampling");

    // Same dimensions, format and single-mip layout as a shipped palm texture.
    std::vector<std::uint8_t> palm_ztex(36 + 512 * 512, 0);
    std::copy_n("ZTEX", 4, palm_ztex.begin());
    palm_ztex[8] = 12; // DXT3
    palm_ztex[13] = palm_ztex[17] = 2;
    palm_ztex[20] = 1;
    palm_ztex[36] = palm_ztex[37] = 0xff; // One opaque row in the first block.
    palm_ztex[44] = 0xe0;
    palm_ztex[45] = 0x07; // RGB565 green.
    const auto palm = Texture::decode_ztex(palm_ztex);
    const auto leaf = palm.sample_repeat(0.5 / 128, 0.5 / 128);
    const auto leaf_edge = palm.sample_repeat(1.0 / 128, 0.5 / 128);
    check(palm.has_transparency() && leaf.color == Rgb{0, 255, 0} && leaf.alpha == 64 &&
        leaf.alpha >= palm.alpha_cutoff() && leaf_edge.color == leaf.color && leaf_edge.alpha == 32 &&
        palm.sample_repeat(1.5 / 128, 0.5 / 128).alpha == 0,
        "oversized single-mip foliage keeps its color, thin coverage and transparent gaps");
    check(Texture::decode_ztex(std::span(palm_ztex).first(palm_ztex.size() - 1)).empty(),
        "ZTEX rejects truncated data before reducing an oversized mip");

    Preview textured({0, 0, 10});
    const MapVertex a{{-8, 5, 8}, {0, 0.25}}, b{{8, 5, 8}, {1, 0.25}}, c{{-8, 5, -8}, {0, 0.25}};
    textured.add_surface(a, c, b, blue, &texture, false);
    check(textured.pixel(77, 50).r > 240 && textured.pixel(179, 50).g > 240 &&
        textured.coverage() == textured.textured_coverage(), "corner UVs interpolate with reversed winding");
    const auto before_cutout = textured.pixel(77, 50);
    auto transparent = [](MapVertex v) {
        v.position.y += 1;
        v.uv = {0.125, 0.125};
        return v;
    };
    // A white BGRA texel with zero alpha must leave the terrain underneath visible.
    std::array<std::uint8_t, 40> white_ztex{'Z', 'T', 'E', 'X'};
    white_ztex[12] = white_ztex[16] = white_ztex[20] = 1;
    white_ztex[36] = white_ztex[37] = white_ztex[38] = 255;
    const auto transparent_white = Texture::decode_ztex(white_ztex);
    const auto white_texel = transparent_white.sample_repeat(0.5, 0.5);
    check(transparent_white.has_transparency() && white_texel.color == Rgb{255, 255, 255} &&
        white_texel.alpha == 0, "compiled mip identifies transparent white without engine state");
    textured.add_surface(transparent(a), transparent(b), transparent(c), blue,
        &transparent_white, transparent_white.has_transparency());
    check(textured.pixel(77, 50) == before_cutout, "transparent white does not write color or depth");
    auto invalid_uv = transparent(a);
    invalid_uv.uv.x = std::numeric_limits<double>::quiet_NaN();
    textured.add_surface(invalid_uv, transparent(b), transparent(c), blue, &texture, false);
    check(textured.pixel(77, 50).b > 230 && !textured.textured_coverage(), "invalid UV uses fallback and updates coverage");

    const auto standard = hud_layout(1920, 1080), wide = hud_layout(3440, 1080);
    check(standard.half == wide.half && standard.center.y == wide.center.y &&
        wide.center.x - standard.center.x == 1520, "HUD stays circular and right-aligned on widescreen");
    check(hud_layout(0, 0).half == 0, "zero viewport has no HUD");
    TextureWindow uv;
    const Region page{1000, -2000, 4000};
    check(map_window(page, {2000, 700, -1000}, uv) && uv.center.x == 0.625 && uv.center.y == 0.375 &&
        std::abs(uv.radius - 0.3f) < 1e-6f, "HUD scrolls the map under the centered arrow");
    check(!map_window(page, {2600, 0, -2000}, uv), "sampling stops before the texture edge");
    const auto north = heading_on_map({0, 0, 1}), east = heading_on_map({1, 0, 0});
    check(north.y == -1 && east.x == 1, "live arrow uses the same axes as the map");
    check(bezel_pixel(0, 0) >> 24 == 0 && bezel_pixel(128, 128) >> 24 == 0 && bezel_pixel(128, 9) >> 24 > 200,
        "bezel retains transparent corners and center");
    check(arrow_pixel(0, 0) >> 24 == 0 && arrow_pixel(16, 16) >> 24 == 255, "arrow mask has a solid interior");
    const auto live_arrow = [](int x, int y, double screen_size) {
        return arrow_texture_pixel(x, y, arrow_texture_size, screen_size);
    };
    check(live_arrow(0, 0, 48) >> 24 == 0 && live_arrow(55, 64, 48) == 0xfff6d598 &&
        live_arrow(72, 64, 48) == 0xffc49b59, "high-resolution arrow preserves the two gold faces and transparent padding");
    const auto small_edge = live_arrow(87, 64, 24);
    check((small_edge >> 24) > 0 && (small_edge >> 24) < (live_arrow(87, 64, 96) >> 24) &&
        (small_edge & 0x00ffffff) == 0x272017, "small HUD sizes filter the dark arrow edge over the screen pixel");
    const auto white_arrow = [](int x, int y) { return arrow_texture_pixel(x, y, arrow_texture_size, 24, true); };
    check(white_arrow(55, 64) == 0xffffffffu && (white_arrow(87, 64) >> 24) == (small_edge >> 24) &&
        (white_arrow(87, 64) & 0x00ffffff) == 0x252525u, "white cursor preserves the minimap arrow's coverage and dark outline");

    WorldMapCamera atlas{{25, 45, 1225, 645}, {-6000, -3000, 6000, 3000}};
    auto starting_view = atlas;
    constexpr Point hero{1300, -420};
    starting_view.start_at(hero, 2);
    check(starting_view.zoom > 1 &&
        std::abs(starting_view.zoom * starting_view.zoom - starting_view.maximum_zoom(2)) < 1e-8 &&
        starting_view.center.x == hero.x && starting_view.center.y == hero.y,
        "first world map view is halfway through the wheel zoom range and centered on the hero");
    starting_view.start_at({5990, 2950}, 2);
    const auto starting_bounds = starting_view.visible_world();
    check(starting_bounds.right == atlas.bounds.right && starting_bounds.bottom == atlas.bounds.bottom,
        "first world map view near a world edge stays inside the map");
    starting_view.pan({120, 90});
    const double saved_zoom = starting_view.zoom;
    starting_view.center_on_hero({-5990, 2950});
    starting_view.constrain();
    const auto reopened = starting_view.project({-5990, 2950});
    check(reopened.x == 625 && reopened.y == 345 && starting_view.zoom == saved_zoom,
        "reopening centers the current hero even at the edge and preserves zoom across layout");
    starting_view.pan({-40, 20});
    check(starting_view.center.x > -5990 && starting_view.center.y < 2950,
        "opening focus allows manual panning");
    atlas.constrain();
    const Point cursor{775, 420};
    const auto pin = atlas.unproject(cursor);
    atlas.zoom_at(cursor, 2, 8);
    const auto zoomed_pin = atlas.project(pin);
    check(std::hypot(zoomed_pin.x - cursor.x, zoomed_pin.y - cursor.y) < 1e-8,
        "world map sticks to the point under the cursor when zooming");
    atlas.pan({-45, 25});
    const auto dragged_pin = atlas.project(pin);
    check(std::hypot(dragged_pin.x - cursor.x + 45, dragged_pin.y - cursor.y - 25) < 1e-8,
        "world map projection and pin selection use the same camera after dragging");
    atlas.pan({-100000, 100000});
    const auto visible = atlas.visible_world();
    check(visible.right == atlas.bounds.right && visible.top == atlas.bounds.top,
        "dragging cannot move the world out of the viewport");
    const auto atlas_key = world_map_tile_at(-1, -3201, 0);
    const auto atlas_tile = world_map_tile_region(atlas_key, 0), hud_tile = hud_tile_region(atlas_key);
    check(atlas_key == TileKey{-1, -2} && atlas_tile.x == hud_tile.x && atlas_tile.z == hud_tile.z &&
        atlas_tile.radius == hud_tile.radius, "level zero aligns with HUD tiles across the origin");
    const auto fit_level = world_map_detail_level(0.01, 1600, 6, 2);
    {
        const MapRect region{-50000, -45000, 54000, 40000};
        const auto standard = WorldMapPyramid::for_opening_scale(region, 6, 0.06);
        const auto sharper = WorldMapPyramid::for_opening_scale(region, 6, 0.07);
        check(standard.extra_levels() == 0 && sharper.extra_levels() == 1,
            "increase atlas depth only above 1.5 screen pixels per texel");
        const auto plan = WorldMapPyramid::for_opening_scale(region, 6, 0.13);
        const auto slots = plan.archive_order();
        check(plan.extra_levels() == 2 && int(slots.size()) == plan.tile_count() &&
            std::ranges::find(slots, WorldMapTileId{0, world_map_tile_at(region.left, -region.top, 0)}) != slots.end() &&
            std::ranges::find(slots, WorldMapTileId{0, world_map_tile_at(region.right, -region.bottom, 0)}) != slots.end(),
            "extra detail is archived at opposite corners, not only around the player");
        const auto bounded = WorldMapPyramid::for_opening_scale({0, 0, 204800, 204800}, 6, 0.2);
        check(bounded.extra_levels() == 1 && bounded.tile_count() <= 2048,
            "stop before oversized full-world archives");
    }
    check(world_map_detail_level(0.073, 1200, 4, -4) == 0,
        "smaller world map viewports pick sharper tiles before visible upscaling");
    {
        const double boundary = 400.0 / (hud_tile_side * std::sqrt(2.0));
        check(world_map_detail_level(boundary * .99, 1600, 6, -4, 0) == 0 &&
            world_map_detail_level(boundary * 1.01, 1600, 6, -4, 1) == 1 &&
            world_map_detail_level(boundary / 1.25, 1600, 6, -4, 0) == 1,
            "LOD ignores scale jitter but follows a wheel step");
        WorldMapLod lod;
        lod.update(-2, 100, false);
        lod.update(-1, 200, true);
        check(lod.opacity(-2, lod.displayed(290)) == .5 && lod.opacity(-1, lod.displayed(290)) == 1,
            "zoom out fades cached detail over a solid fallback");
        lod.update(-2, 290, true);
        check(lod.displayed(290) == -1.5 && lod.displayed(470) == -2, "reverse a fade without a jump");
        lod.update(3, 500, false);
        check(lod.opacity(-2, lod.displayed(500)) == 0 && lod.opacity(3, lod.displayed(500)) == 1,
            "disabled animations immediately hide HD at wide zoom");
    }
    const auto zoomed_level = world_map_detail_level(1.0, 1600, 6, -3);
    const auto zoomed_key = world_map_tile_at(-1, -401, zoomed_level);
    const auto zoomed_tile = world_map_tile_region(zoomed_key, zoomed_level);
    check(fit_level == 4 && zoomed_level == -3 && zoomed_key == TileKey{-1, -2} &&
        zoomed_tile.x + zoomed_tile.radius == 0 && zoomed_tile.z + zoomed_tile.radius == -400,
        "world map selects sharper tiles at full view and subdivides the grid on deep zoom");
    const WorldMapPyramid pyramid({-1400, -1600, 3700, 400}, 1);
    {
        const auto slots = pyramid.archive_order();
        AtlasWork progress(pyramid, slots, 1000);
        const auto dense = slots.front();
        progress.add(dense, 25000, 2000);
        const int half = progress.percent(dense, 0.5);
        check(progress.percent() == 0 && half > 10 && half < 50, "dense tiles report partial BSP work");
        progress.finish(dense);
        check(progress.percent() > half && progress.percent() < 100, "dense tile weighs more than an empty tile");
        for (std::size_t i = 1; i < slots.size(); ++i) {
            const int before = progress.percent();
            progress.finish(slots[i]);
            check(progress.percent() >= before, "base progress never reverses");
        }
        check(progress.percent() == 99, "last percent waits for archive publication");
        AtlasSchedule schedule(pyramid, slots);
        std::set<WorldMapTileId> complete;
        const Point hero{-605, 105};
        const MapRect moved{2800, -1500, 3100, -1200};
        for (std::size_t n = 0; n < slots.size(); ++n) {
            const auto id = schedule.take(hero, n == 1 ? std::optional{moved} : std::nullopt);
            if (!n) check(id == WorldMapTileId{-3, world_map_tile_at(hero.x, -hero.y, -3)},
                "progressive bake starts at hero across negative coordinates");
            if (n == 1) check(world_map_tile_overlaps(id, moved), "panning prioritizes the newly visible area");
            if (id.level > pyramid.finest_level())
                for (auto child_id : slots)
                    if (child_id.level == id.level - 1 && world_map_parent(child_id.key) == id.key)
                        check(complete.contains(child_id), "parent never precedes an in-bounds quadrant");
            check(complete.insert(id).second, "schedule emits each tile exactly once");
            if (id.level < pyramid.overview_level) schedule.contributed({id.level + 1, world_map_parent(id.key)});
        }
        check(complete == std::set<WorldMapTileId>(slots.begin(), slots.end()), "progressive bake preserves disk slots");
    }
    check(pyramid.finest_level() == -3 && pyramid.contains({-3, {-1, -1}}) &&
        !pyramid.contains({-3, {-20, -1}}), "baked world bounds cap the finest tile grid");
    const double fit_scale = 0.02;
    const double maximum = world_map_max_zoom(fit_scale, 5);
    check(std::abs(maximum * fit_scale * world_map_tile_side(-3) - 1.5 * Preview::detail_size) < 1e-8 &&
        world_map_detail_level(fit_scale * maximum, 1600, 5, world_map_local_finest_level) == -4,
        "wide worlds retain the old maximum zoom and can display smaller local detail tiles");
    std::array<Rgb, 16> child{};
    std::array<Rgb, 16> parent{};
    child[0] = {200, 80, 40};
    world_map_reduce(child, parent, 4, {-1, -1});
    check(world_map_parent({-1, -1}) == TileKey{-1, -1} && parent[2] == Rgb{50, 20, 10} && parent[10] == Rgb{},
        "pyramid averages the actual baked pixels into the northeast quadrant across negative coordinates");
    const WorldMapTileId coarse{0, {-1, -1}};
    const MapRect whole_tile{-3200, 0, 0, 3200}, northeast{-1600, 0, 0, 1600};
    const auto sharp_tiles = [](WorldMapTileId id) {
        return id == WorldMapTileId{-1, {-1, -1}} ||
            (id.level == -2 && id.key.x >= -4 && id.key.x <= -3 && id.key.z >= -2 && id.key.z <= -1);
    };
    check(world_map_has_sharper_coverage(coarse, northeast, -2, sharp_tiles),
        "a coarser map tile can be skipped when sharp coverage fills the visible part");
    check(world_map_has_sharper_coverage(coarse, {-3200, 0, 0, 1600}, -2, sharp_tiles),
        "neighboring map fragments can retain different levels of detail");
    check(!world_map_has_sharper_coverage(coarse, whole_tile, -2, sharp_tiles),
        "the coarse backdrop remains where zooming out exposes uncovered areas");
    Point from{-40, 10}, to{440, 10};
    check(clip_map_segment({0, 0, 400, 30}, from, to) && from.x == 0 && to.x == 400 && from.y == to.y,
        "route segments crossing both sides are clipped to the map frame");
    from = {-40, 35};
    to = {440, 35};
    check(!clip_map_segment({0, 0, 400, 30}, from, to), "route segments outside the map frame are hidden");

    constexpr int stroke_side = 24;
    const auto render_stroke = [](std::initializer_list<Point> points) {
        std::array<RouteCoverage, stroke_side * stroke_side> mask{};
        for (auto point = points.begin() + 1; point != points.end(); ++point) {
            rasterize_route_segment(*(point - 1), *point, {0, 0, stroke_side, stroke_side},
                [&](int x, int y, RouteCoverage sample) {
                    auto& pixel = mask.at(y * stroke_side + x);
                    pixel.outline |= sample.outline;
                    pixel.core |= sample.core;
                });
        }
        std::array<std::uint32_t, mask.size()> pixels;
        std::transform(mask.begin(), mask.end(), pixels.begin(),
            [](auto pixel) { return route_coverage_argb(pixel, {40, 31, 23}, {249, 203, 112}); });
        return pixels;
    };
    const auto diagonal = render_stroke({{-10, 4}, {30, 20}});
    check(diagonal == render_stroke({{-10, 4}, {10, 12}, {30, 20}}),
        "splitting a clipped diagonal into segments leaves identical coverage");
    check(std::any_of(diagonal.begin(), diagonal.end(), [](auto pixel) {
        const auto alpha = pixel >> 24;
        return alpha > 0 && alpha < 255;
    }), "a diagonal route has partially covered edge pixels");
    const auto corner = render_stroke({{4, 17}, {12, 6}, {18, 19}});
    check(corner[6 * stroke_side + 12] == 0xfff9cb70 &&
            corner == render_stroke({{4, 17}, {12, 6}, {18, 19}, {12, 6}, {4, 17}}),
        "rounded route joins keep the gold core and overlapping segments do not increase opacity");
    const auto straight = render_stroke({{0, 12}, {24, 12}});
    check(straight[10 * stroke_side + 12] == 0xfff9cb70 &&
            straight[9 * stroke_side + 12] == 0xff281f17 &&
            straight[8 * stroke_side + 12] >> 24 == 128,
        "the wider core adds a screen pixel row while retaining the dark antialiased border");

    constexpr int pin_center = destination_pin_texture_size / 2;
    const auto stone = destination_pin_texture_pixel(pin_center, 20 * destination_pin_scale);
    check((stone >> 24) == 255 && ((stone >> 16) & 255) > 2 * ((stone >> 8) & 255),
        "the destination pin has an opaque red stone");
    const auto tip = destination_pin_texture_pixel(pin_center, destination_pin_texture_size - 3 * destination_pin_scale - 1) >> 24;
    check(tip > 0 && tip < 255 &&
            destination_pin_texture_pixel(pin_center, destination_pin_texture_size - 1) >> 24 == 0,
        "the destination pin tapers to a point with transparent padding beneath it");
    const auto near_pin = hud_pin_placement({5, -12}, 102, 24);
    check(near_pin.tip.x == 5 && near_pin.tip.y == -12 && near_pin.edge_weight == 0,
        "a minimap pin well inside the dial keeps its exact location and upright orientation");
    const auto far_pin = hud_pin_placement({300, -400}, 102, 24);
    const auto facing = far_pin.outward.to_screen({0, 1});
    check(far_pin.tip.x == 60 && far_pin.tip.y == -80 && far_pin.edge_weight == 1 &&
            std::abs(facing.x - 0.6) < 1e-8 && std::abs(facing.y + 0.8) < 1e-8,
        "an off-map pin follows the radial bearing and points toward the target");
    RouteCoverage at_rim{}, outside{};
    rasterize_route_segment({-230, 10.5}, {200, 10.5}, {-101, -101, 101, 101},
        [&](int x, int y, RouteCoverage sample) {
            if (y != 10) return;
            if (x == 99) at_rim = clip_route_pixel_to_circle(sample, {double(x), double(y)}, 100);
            if (x == 100) outside = clip_route_pixel_to_circle(sample, {double(x), double(y)}, 100);
        });
    check(at_rim.core != 0 && at_rim.core != 0xffff && outside.outline == 0,
        "a route with both endpoints outside retains its gold core right up to the antialiased circular rim");

    std::vector<std::size_t> waypoint_samples;
    const auto bend = round_route({{0, 0}, {1000, 0}, {1000, 0}, {1000, 1000}}, &waypoint_samples);
    const auto middle = bend[bend.size() / 2];
    check(bend.size() > 5 && bend.front().x == 0 && bend.front().y == 0 &&
            bend.back().x == 1000 && bend.back().y == 1000 &&
            bend[1].y == 0 && bend[bend.size() - 2].x == 1000 &&
            std::abs(middle.x - 975) < 1e-8 && std::abs(middle.y - 25) < 1e-8,
        "right-angle bends join both legs and keep endpoints and shortcut distance");
    const auto approaching = route_line_position(bend, waypoint_samples[0], waypoint_samples[1], 0.97);
    const auto cleared = route_line_position(bend, waypoint_samples[2], waypoint_samples[3], 0.02);
    check(waypoint_samples[1] == waypoint_samples[2] && waypoint_samples[1] == bend.size() / 2 &&
            approaching.next <= waypoint_samples[1] && cleared.next > waypoint_samples[2] &&
            approaching.head.y < middle.y && cleared.head.y > middle.y && cleared.head.x <= 1000,
        "minimap progress follows the same rounded curve on either side of a waypoint, including repeated points");
    const auto short_leg = round_route({{0, 0}, {1000, 0}, {1000, 9}, {2000, 9}});
    check(short_leg[short_leg.size() / 2 - 1].y == 3 && short_leg[short_leg.size() / 2].y == 6,
        "neighboring bends leave space between them on a short leg");
    const auto reversal = round_route({{0, 0}, {0, 0}, {100, 0}, {0, 0}});
    check(reversal.size() == 3 && reversal[1].x == 100,
        "repeated points are removed without smoothing away a reversal");
    return failures ? 1 : 0;
}
