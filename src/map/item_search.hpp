#pragma once

#include "map/npc_navigation.hpp"

#include <array>
#include <bitset>
#include <map>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace minimap {
enum class ItemKind { plant, weapon, armor, potion, food, spell, jewelry, document, ammo, other, chest, treasure };
inline constexpr std::array item_labels{"Plants", "Weapons", "Armor", "Potions", "Food",
    "Runes & scrolls", "Jewelry", "Books & documents", "Ammunition", "Miscellaneous",
    "Chests", "Buried treasures"};

enum class ItemSource { ground, chest, treasure };

// Herbs share the food flag with ordinary food. Use script IDs, not translated names.
inline bool plant_instance(std::string_view id) {
    return id.starts_with("ITPL_") || id.starts_with("ITPLANT_") || id.starts_with("ITFO_PLANTS_");
}

inline std::string item_key(std::string_view name, unsigned page) {
    if (page == 1250) return npc_search_key(name);
    std::string result;
    for (unsigned char ch : name) {
        if (ch >= 'A' && ch <= 'Z') ch += 32;
        if (page == 1251) {
            if (ch >= 0xc0 && ch <= 0xdf) ch += 32;
            else if (ch == 0xa8 || ch == 0xaa || ch == 0xaf) ch += 16;
            else if (ch == 0xb2 || ch == 0xa5) ++ch;
            if (ch == 0xa6) ch = 0xb4;
        } else if (ch >= 0xc0 && ch <= 0xde && ch != 0xd7) ch += 32;
        result += char(ch);
    }
    return result;
}

struct GroundItem {
    std::uintptr_t token;
    int instance;
    ItemKind kind;
    Vec3 position;
    std::string name, key;
    double meters;
    ItemSource source = ItemSource::ground;
    int amount = 1;
    bool locked{};
    bool empty_site{};
    Point point() const { return {position.x, -position.z}; }
    ItemKind icon() const {
        return source == ItemSource::chest ? ItemKind::chest :
            source == ItemSource::treasure ? ItemKind::treasure : kind;
    }
    std::string label(unsigned page) const {
        return amount > 1 ? name + (page == 1251 ? " x" : " \xD7") + std::to_string(amount) : name;
    }
};

struct ItemGroup {
    Point center;
    int index, count;
};

struct ItemSearch {
    std::string text;
    std::bitset<item_labels.size()> categories;
    std::array<int, item_labels.size()> counts{};
    std::vector<GroundItem> items;
    std::unordered_map<std::uintptr_t, std::string> container_names;
    std::vector<int> hits;
    std::vector<int> locations;
    bool minimap{}, open{}, dirty{};
    unsigned page = 1250;
    int first{}, selected{};
    std::vector<ItemGroup> groups;
    double grouped_scale{};

    bool active() const { return categories.any() || !text.empty(); }
    void filter() {
        grouped_scale = 0;
        groups.clear();
        hits.clear();
        locations.clear();
        counts.fill(0);
        std::unordered_set<std::uintptr_t> sites;
        const auto query = item_key(text, page);
        for (int i = 0; i < int(items.size()); ++i) {
            const auto& item = items[i];
            const auto category = std::size_t(item.kind);
            if (item.instance >= 0) ++counts[category];
            if (item.source != ItemSource::ground && sites.insert(item.token).second)
                ++counts[std::size_t(item.icon())];
            const bool checked = categories[category] || categories[std::size_t(item.icon())];
            if (categories.any() ? !checked : query.empty()) continue;
            if (item.key.find(query) != std::string::npos) hits.push_back(i);
        }
        std::ranges::sort(hits, [&](int a, int b) {
            return items[a].meters == items[b].meters ? a < b : items[a].meters < items[b].meters;
        });
        // Keep one marker per container, even when several different stacks match.
        sites.clear();
        for (int i : hits)
            if (items[i].source == ItemSource::ground || sites.insert(items[i].token).second)
                locations.push_back(i);
        first = selected = 0;
        dirty = false;
    }

    // Work in world coordinates. Camera position and viewport clipping must never
    // influence membership, including when part of a group is off screen.
    const std::vector<ItemGroup>& groups_at(double scale) {
        if (scale == grouped_scale) return groups;
        groups.clear();
        grouped_scale = scale;
        if (!(scale > 0)) return groups;
        const double width = 38 / scale, height = 26 / scale;
        std::map<std::pair<int, int>, ItemGroup> cells;
        for (int index : locations) {
            ItemGroup group{items[index].point(), index, 1};
            for (;;) {
                const int x = int(std::floor(group.center.x / width));
                const int y = int(std::floor(group.center.y / height));
                auto overlap = cells.end();
                for (int dx = -1; dx <= 1 && overlap == cells.end(); ++dx) {
                    for (int dy = -1; dy <= 1; ++dy) {
                        const auto it = cells.find({x + dx, y + dy});
                        if (it == cells.end()) continue;
                        const auto p = it->second.center;
                        if (std::abs(p.x - group.center.x) < width && std::abs(p.y - group.center.y) < height) {
                            overlap = it;
                            break;
                        }
                    }
                }
                if (overlap == cells.end()) {
                    cells.emplace(std::pair{x, y}, group);
                    break;
                }
                // Recheck the new centroid against neighbours, even across cell boundaries.
                const auto& other = overlap->second;
                group.count += other.count;
                const double weight = double(other.count) / group.count;
                group.center.x += (other.center.x - group.center.x) * weight;
                group.center.y += (other.center.y - group.center.y) * weight;
                if (items[other.index].meters <= items[group.index].meters) group.index = other.index;
                cells.erase(overlap);
            }
        }
        for (const auto& entry : cells) groups.push_back(entry.second);
        return groups;
    }
};
}
