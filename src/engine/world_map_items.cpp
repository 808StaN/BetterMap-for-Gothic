#include <Windows.h>
#include <ZenGin/zGothicAPI.h>

#include "engine/world_map_items.hpp"
#include "engine/exploration.hpp"
#include "engine/world_map.hpp"
#include "localization/language.hpp"
#include "map/treasure_script.hpp"

#include <unordered_map>

namespace BETTERMAP_ENGINE_NAMESPACE {
namespace {
using minimap::ItemKind;
using minimap::ItemSource;
using bettermap::language::tr;

ItemKind classify(std::string symbol, int cat, int flags) {
    for (auto& ch : symbol) if (ch >= 'a' && ch <= 'z') ch -= 32;
    if (minimap::plant_instance(symbol)) return ItemKind::plant;
    if (flags & (ITM_FLAG_RING | ITM_FLAG_AMULET
#ifndef BETTERMAP_G1
        | ITM_FLAG_BELT
#endif
        )) return ItemKind::jewelry;
    if (cat & (ITM_CAT_NF | ITM_CAT_FF)) return ItemKind::weapon;
    if (cat & ITM_CAT_ARMOR) return ItemKind::armor;
    if (cat & ITM_CAT_POTION) return ItemKind::potion;
    if (cat & ITM_CAT_FOOD) return ItemKind::food;
    if (cat & ITM_CAT_RUNE) return ItemKind::spell;
    if (cat & ITM_CAT_DOCS) return ItemKind::document;
    if (cat & ITM_CAT_MUN) return ItemKind::ammo;
    return ItemKind::other;
}

namespace script = minimap::treasure;
static_assert(script::push_int == zPAR_TOK_PUSHINT && script::push_var == zPAR_TOK_PUSHVAR &&
    script::external == zPAR_TOK_CALLEXTERN && script::assign_string == zPAR_TOK_ASSIGNSTR);

zCPar_Symbol* symbol_at(int index) {
    return parser && index >= 0 && index < parser->symtab.table.GetNumInList() ? parser->GetSymbol(index) : nullptr;
}

std::span<const unsigned char> instructions(zCPar_Symbol* symbol) {
    if (!symbol || (symbol->type != zPAR_TYPE_FUNC && symbol->type != zPAR_TYPE_INSTANCE &&
            symbol->type != zPAR_TYPE_PROTOTYPE) ||
            !(symbol->flags & zPAR_FLAG_CONST) || (symbol->flags & (zPAR_FLAG_EXTERNAL | zPAR_FLAG_CLASSVAR))) return {};
    int start = -1;
    symbol->GetStackPos(start, 0);
    const auto& code = parser->stack;
    if (!code.stack || start < 0 || start >= code.stacksize) return {};
    return {code.stack + start, std::size_t((std::min)(code.stacksize - start, 16384))};
}

std::string literal(int index) {
    auto* symbol = symbol_at(index);
    if (!symbol || symbol->type != zPAR_TYPE_STRING || symbol->ele != 1 ||
            !(symbol->flags & zPAR_FLAG_CONST) || (symbol->flags & zPAR_FLAG_CLASSVAR)) return {};
    zSTRING value;
    symbol->GetValue(value, 0);
    return value.ToChar() ? value.ToChar() : "";
}

struct RewardSite {
    minimap::Vec3 position;
    std::vector<int> instances;
};

std::vector<RewardSite> read_rewards(oCWorld& world) {
    std::vector<RewardSite> sites;
    if (!parser || !world.wayNet) return sites;
    const int insert = parser->GetIndex(zSTRING("WLD_INSERTITEM"));
    const auto code = instructions(parser->GetSymbol(zSTRING("B_SCGETTREASURE_S1")));
    if (insert < 0 || code.empty()) return sites;
    // Each literal Wld_InsertItem(instance, waypoint) belongs to that waypoint,
    // not to the subsequent visual-effect call (which repeats the last item).
    std::unordered_map<std::string, std::size_t> known;
    const bool complete = script::inspect(code, [&](auto first, int wp, auto last) {
        if (last.op != script::external || last.value != insert || first.op != script::push_int) return;
        const auto name = literal(wp);
        if (name.empty()) return;
        auto it = known.find(name);
        if (it == known.end()) {
            auto* waypoint = world.wayNet->GetWaypoint(zSTRING(name.c_str()));
            if (!waypoint) return;
            const auto& p = waypoint->GetPositionWorld();
            it = known.emplace(name, sites.size()).first;
            sites.push_back({{p[0], p[1], p[2]}, {}});
        }
        sites[it->second].instances.push_back(first.value);
    });
    if (!complete) sites.clear();
    return sites;
}

struct ItemFields {
    int name = parser->GetIndex(zSTRING("C_ITEM.NAME"));
    int description = parser->GetIndex(zSTRING("C_ITEM.DESCRIPTION"));
    int category = parser->GetIndex(zSTRING("C_ITEM.MAINFLAG"));
    int flags = parser->GetIndex(zSTRING("C_ITEM.FLAGS"));
    zCPar_Symbol* base = parser->GetSymbol(zSTRING("C_ITEM"));
};

bool read_reward(int index, const ItemFields& fields, minimap::GroundItem& item) {
    auto* instance = symbol_at(index);
    if (!instance || !fields.base || instance->type != zPAR_TYPE_INSTANCE) return false;
    auto* prototype = instance->parent;
    if (prototype != fields.base && (!prototype || prototype->type != zPAR_TYPE_PROTOTYPE ||
            prototype->parent != fields.base)) return false;
    std::string name, title;
    int category{}, flags{};
    const auto assignment = [&](auto first, int field, auto last) {
        if (last.op == script::assign_string && first.op == script::push_var) {
            if (field == fields.name) name = literal(first.value);
            if (field == fields.description) title = first.value == fields.name ? name : literal(first.value);
        } else if (last.op == script::assign && (field == fields.category || field == fields.flags)) {
            int value = first.value;
            if (first.op == script::push_var) {
                auto* constant = symbol_at(first.value);
                if (!constant || constant->type != zPAR_TYPE_INT || constant->ele != 1 ||
                        !(constant->flags & zPAR_FLAG_CONST) || (constant->flags & zPAR_FLAG_CLASSVAR)) return;
                constant->GetValue(value, 0);
            }
            (field == fields.category ? category : flags) = value;
        }
    };
    // Stone tablets inherit the focus name and category from their prototype.
    if (prototype != fields.base) script::inspect(instructions(prototype), assignment);
    if (!script::inspect(instructions(instance), assignment) || (title.empty() && name.empty())) return false;
    item.instance = index;
    item.name = title.empty() ? name : title;
    item.key = minimap::item_key(item.name, item_search.page);
    if (!name.empty() && name != item.name) item.key += '\n' + minimap::item_key(name, item_search.page);
    item.kind = classify(instance->name.ToChar() ? instance->name.ToChar() : "", category, flags);
    return true;
}

double distance_to(const zVEC3& p, minimap::Vec3 point) {
    return std::hypot(p[0] - point.x, p[1] - point.y, p[2] - point.z);
}

bool near_waypoint(oCWorld& world, const zVEC3& p, const char* name) {
    auto* wp = world.wayNet ? world.wayNet->GetWaypoint(zSTRING(name)) : nullptr;
    if (!wp) return false;
    const auto& pos = wp->GetPositionWorld();
    return distance_to(p, {pos[0], pos[1], pos[2]}) < 1000;
}

bool on_ground(oCItem* item, oCWorld& world) {
    return item && item->homeWorld == &world && item->showVisual &&
        !(item->flags & (ITM_FLAG_NFOCUS | ITM_FLAG_ACTIVE));
}

bool dig_site(oCMobInter& mob) {
    const auto* name = mob.onStateFuncName.ToChar();
    // Both games use non-rewinding state 0 -> 1 interactions. Archolos also
    // uses invisible interaction models under decorative rocks.
    return name && (!_stricmp(name, "B_SCGETTREASURE") || !_stricmp(name, "B_ARCHOLOSTREASURES"));
}

bool dig_site_is_buried(oCWorld& world, const oCMobInter& mob) {
    const auto& bounds = mob.bbox3D;
    for (int axis = 0; axis < 3; ++axis)
        if (!std::isfinite(bounds.mins[axis]) || !std::isfinite(bounds.maxs[axis]) ||
                bounds.mins[axis] >= bounds.maxs[axis]) return false;

    // Test above the whole mound, leaving room for ordinary ground clipping.
    // Keep probes local so terrain above a cave is not treated as its floor.
    const float top = bounds.maxs[1] + 8;
    const float bottom = bounds.mins[1] - 100;
    constexpr float cover_reach = 600;
    constexpr int flags = zTRACERAY_STAT_POLY | zTRACERAY_VOB_IGNORE | zTRACERAY_POLY_IGNORE_TRANSP;
    const auto hits_ground = [&](float x, float z, float dy, int sides) {
        const auto previous = world.traceRayReport;
        const bool hit = world.TraceRayNearestHit(zVEC3(x, top, z), zVEC3(0, dy, 0),
            static_cast<zCVob*>(nullptr), flags | sides) != 0;
        const auto* poly = hit ? world.traceRayReport.foundPoly : nullptr;
        world.traceRayReport = previous;
        return poly && poly->polyPlane.normal[1] >= 0.42f &&
            (!poly->material || (!poly->material->noCollDet && poly->material->matGroup != zMAT_GROUP_WATER));
    };

    // Require cover across the footprint, with no local floor below any probe.
    // A downward-facing ceiling, an opening or a mound on a cave floor stays visible.
    constexpr float samples[][2]{{0.5f, 0.5f}, {0.1f, 0.1f}, {0.9f, 0.1f}, {0.1f, 0.9f}, {0.9f, 0.9f}};
    for (const auto& sample : samples) {
        const float x = std::lerp(bounds.mins[0], bounds.maxs[0], sample[0]);
        const float z = std::lerp(bounds.mins[2], bounds.maxs[2], sample[1]);
        if (!hits_ground(x, z, cover_reach, zTRACERAY_POLY_2SIDED) ||
                hits_ground(x, z, bottom - top, 0)) return false;
    }
    return true;
}

oCMobContainer* treasure_box(zCTree<zCVob>* node) {
    // A mod can attach a real container to an interaction. Do not infer
    // ownership from distance: nearby unrelated chests must stay separate.
    for (auto* child = node->firstChild; child; child = child->next)
        if (child->data && child->data->_GetClassDef() == oCMobContainer::classDef)
            return static_cast<oCMobContainer*>(child->data);
    return nullptr;
}

template<class Visit>
void visit_sites(oCWorld& world, Visit visit) {
    // Moritz's final chest is moved by a separate trigger, not parented to
    // the dig interaction. Defer it so it cannot produce two map markers.
    oCMobContainer* gold_chest{};
    bool linked = false;
    if (auto* object = world.SearchVobByName(zSTRING("GOLDCHEST_TREASURE"));
            object && object->_GetClassDef() == oCMobContainer::classDef)
        gold_chest = static_cast<oCMobContainer*>(object);
    auto* root = &world.globalVobTree;
    for (auto* node = root->firstChild; node;) {
        auto* vob = node->data;
        if (vob && vob->homeWorld == &world) {
            const auto* type = vob->_GetClassDef();
            if (type == oCMobContainer::classDef) {
                auto& box = *static_cast<oCMobContainer*>(vob);
                auto* parent = node->parent->data;
                const bool attached = parent && parent->_GetClassDef() == oCMobInter::classDef &&
                    dig_site(*static_cast<oCMobInter*>(parent)) && treasure_box(node->parent) == &box;
                if (!attached && &box != gold_chest && !box.isDestroyed && box.containList.next) {
                    if (dig_site(box)) {
                        if (!box.state && visit(box, &box, ItemSource::treasure)) return;
                    } else if (visit(box, &box, ItemSource::chest)) return;
                }
            } else if (type == oCMobInter::classDef) {
                auto& mob = *static_cast<oCMobInter*>(vob);
                if (!mob.isDestroyed && mob.state == 0 && dig_site(mob)) {
                    auto* box = treasure_box(node);
                    if (!box && gold_chest && !_stricmp(mob.onStateFuncName.ToChar(), "B_ARCHOLOSTREASURES") &&
                            near_waypoint(world, mob.GetPositionWorld(), "PART11_MORITZ_REAL_TREASURE")) {
                        box = gold_chest;
                        linked = true;
                    }
                    if (visit(mob, box && !box->isDestroyed && box->containList.next ? box : nullptr,
                            ItemSource::treasure)) return;
                }
            }
        }
        if (node->firstChild) node = node->firstChild;
        else {
            while (node != root && !node->next) node = node->parent;
            if (node == root) break;
            node = node->next;
        }
    }
    if (gold_chest && !linked && !gold_chest->isDestroyed && gold_chest->containList.next)
        visit(*gold_chest, gold_chest, ItemSource::chest);
}
}

bool map_item_exists(oCWorld& world, std::uintptr_t token, int instance, ItemSource source) {
    if (source != ItemSource::ground) {
        bool found = false;
        visit_sites(world, [&](oCMobInter& mob, oCMobContainer* box, ItemSource kind) {
            if (kind != source || reinterpret_cast<std::uintptr_t>(&mob) != token) return false;
            if (kind == ItemSource::treasure && dig_site_is_buried(world, mob)) return true;
            if (!box) found = kind == ItemSource::treasure;
            else {
                for (auto* node = box->containList.next; node; node = node->next)
                    if (node->data && (instance < 0 || node->data->GetInstance() == instance)) {
                        found = true;
                        break;
                    }
            }
            return true;
        });
        return found;
    }
    if (const auto* list = world.voblist_items)
        for (auto* node = list->next; node; node = node->next)
            if (reinterpret_cast<std::uintptr_t>(node->data) == token)
                return on_ground(node->data, world) && node->data->GetInstance() == instance;
    return false;
}

void scan_map_items(oCWorld& world, minimap::Vec3 hero) {
    auto& items = item_search.items;
    item_search.page = bettermap::language::game_code_page();
    items.clear();
    item_search.site_names.clear();
    std::unordered_map<int, ItemKind> kinds;
    const auto visible = [](const zVEC3& p) {
        return std::abs(p[0]) < 1e8f && std::abs(p[1]) < 1e8f && std::abs(p[2]) < 1e8f &&
            exploration_visible(p[0], p[2]);
    };
    const auto add = [&](oCItem& item, const zVEC3& p, std::uintptr_t token, ItemSource source, bool locked) {
        const char* short_name = item.name.ToChar();
        const char* title = item.description.ToChar();
        if (!title || !*title) title = short_name;
        const int instance = item.GetInstance();
        if (!title || !*title || instance < 0) return;
        auto [entry, added] = kinds.try_emplace(instance);
        if (added) {
            const auto symbol = item.GetInstanceName();
            entry->second = classify(symbol.ToChar() ? symbol.ToChar() : "", item.mainflag, item.flags);
        }
        auto key = minimap::item_key(title, item_search.page);
        if (short_name && *short_name && std::string_view(short_name) != title)
            key += '\n' + minimap::item_key(short_name, item_search.page);
        items.push_back({token, instance, entry->second, {p[0], p[1], p[2]}, title, std::move(key),
            std::hypot(p[0] - hero.x, p[2] - hero.z) / 100.0, source, (std::max)(1, item.amount), locked});
    };
    if (const auto* list = world.voblist_items) {
        for (auto* node = list->next; node; node = node->next) {
            auto* item = node->data;
            if (!on_ground(item, world)) continue;
            const auto p = item->GetPositionWorld();
            if (visible(p)) add(*item, p, reinterpret_cast<std::uintptr_t>(item), ItemSource::ground, false);
        }
    }
    std::optional<std::vector<RewardSite>> rewards;
    std::optional<ItemFields> fields;
    visit_sites(world, [&](oCMobInter& mob, oCMobContainer* box, ItemSource source) {
        const auto p = mob.GetPositionWorld();
        if (!visible(p)) return false;
        if (source == ItemSource::treasure && dig_site_is_buried(world, mob)) return false;
        const auto token = reinterpret_cast<std::uintptr_t>(&mob);
        const auto name = mob.GetName();
        if (const char* title = name.ToChar(); title && *title)
            item_search.site_names.try_emplace(token, title);
        if (!box) {
            const auto* label = tr("Buried treasure");
            minimap::GroundItem site{token, -1, ItemKind::treasure, {p[0], p[1], p[2]}, label,
                minimap::item_key(label, item_search.page), std::hypot(p[0] - hero.x, p[2] - hero.z) / 100.0,
                ItemSource::treasure};
            const auto before = items.size();
            if (!_stricmp(mob.onStateFuncName.ToChar(), "B_SCGETTREASURE")) {
                if (!rewards) rewards = read_rewards(world);
                const RewardSite* closest{};
                double limit = 200; // G2's digging distance, in world units
                for (const auto& candidate : *rewards) {
                    const double distance = distance_to(p, candidate.position);
                    if (distance < limit) { closest = &candidate; limit = distance; }
                }
                if (closest) {
                    if (!fields) fields.emplace();
                    for (int id : closest->instances) {
                        auto duplicate = std::find_if(items.begin() + before, items.end(),
                            [id](const auto& entry) { return entry.instance == id; });
                        if (duplicate != items.end()) { ++duplicate->amount; continue; }
                        auto item = site;
                        if (read_reward(id, *fields, item)) items.push_back(std::move(item));
                    }
                }
            } else if (near_waypoint(world, p, "PART15_MORITZ_TREASURE_01") ||
                    near_waypoint(world, p, "PART13_MORITZ_TREASURE_01") ||
                    near_waypoint(world, p, "PART11_PATH_124")) {
                site.empty_site = true;
            }
            if (items.size() == before) items.push_back(std::move(site));
            return false;
        }
        // 'contains' is the original spawn recipe and can remain after looting.
        // Only inspect live contents; never call Open/CreateContents or run scripts.
        std::unordered_map<int, std::size_t> stacks;
        for (auto* node = box->containList.next; node; node = node->next) {
            auto* item = node->data;
            if (!item) continue;
            const int instance = item->GetInstance();
            if (const auto it = stacks.find(instance); it != stacks.end()) {
                items[it->second].amount += (std::max)(1, item->amount);
                continue;
            }
            const auto before = items.size();
            add(*item, p, token, source, box->locked != 0);
            if (items.size() > before) stacks.emplace(instance, before);
        }
        return false;
    });
    item_search.filter();
}

// 9x9 silhouettes with a dark outline in padded 16px atlas cells.
zCTexture* upload_item_icons() {
    constexpr unsigned glyphs[][9]{
        {0, 15, 31, 59, 119, 111, 94, 32, 64},
        {3, 7, 14, 28, 184, 112, 96, 144, 256},
        {198, 495, 511, 186, 56, 124, 124, 254, 0},
        {56, 16, 16, 56, 68, 254, 254, 124, 56},
        {12, 16, 238, 511, 511, 511, 254, 108, 0},
        {16, 56, 84, 146, 273, 146, 84, 56, 16},
        {56, 56, 68, 130, 130, 130, 68, 56, 0},
        {0, 254, 130, 188, 130, 184, 130, 254, 0},
        {15, 7, 15, 21, 32, 64, 224, 192, 160},
        {0, 238, 124, 56, 124, 254, 254, 124, 0},
        {0, 254, 387, 511, 16, 495, 387, 511, 0},
        {257, 387, 198, 108, 56, 108, 198, 387, 257}
    };
    constexpr unsigned colors[]{0x93e16c, 0xe6e9ef, 0x8dbcea, 0xff6863, 0xffaa4d,
        0xd695ff, 0xffd456, 0xf8e0b0, 0xd69560, 0xffffff, 0xffbc53, 0xff5945};
    static_assert(std::size(glyphs) == minimap::item_labels.size());
    std::array<std::uint32_t, 64 * 64> pixels{};
    for (int i = 0; i < int(minimap::item_labels.size()); ++i) {
        const int base = (i / 4 * 16 + 3) * 64 + i % 4 * 16 + 3;
        for (int y = 0; y < 9; ++y) for (int x = 0; x < 9; ++x) {
            if (!(glyphs[i][y] & (256u >> x))) continue;
            const int index = base + y * 64 + x;
            for (int dy = -1; dy <= 1; ++dy) for (int dx = -1; dx <= 1; ++dx) {
                auto& pixel = pixels[index + dy * 64 + dx];
                if (!pixel) pixel = 0xff211a12;
            }
            pixels[index] = 0xff000000 | colors[i];
        }
    }
    return upload_world_map_argb(pixels, 64);
}

void draw_item_icon(zCRenderer& renderer, zCTexture* texture, ItemKind kind,
        minimap::Point center, float radius, float depth) {
    if (!texture) return;
    const float u = (int(kind) % 4 * 16 + 2) / 64.f, v = (int(kind) / 4 * 16 + 2) / 64.f;
    const float x = float(center.x), y = float(center.y);
    renderer.DrawTile(texture, zVEC2(x - radius, y - radius), zVEC2(x + radius, y + radius),
        depth, zVEC2(u, v), zVEC2(u + 11.f / 64, v + 11.f / 64), zCOLOR(255, 255, 255, 255));
}
}
