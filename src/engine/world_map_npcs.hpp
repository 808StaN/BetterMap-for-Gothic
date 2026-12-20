#pragma once

#include "map/preview.hpp"

#include <array>
#include <compare>
#include <span>
#include <string>
#include <vector>

namespace BETTERMAP_ENGINE_NAMESPACE {
class oCWorld;
class oCNpc;
class zCRenderer;
class zCTexture;

enum class MapNpcAttitude { friendly, neutral, angry, hostile };

struct MapNpcId {
    // Opaque identity for this world session; never converted back to an engine pointer.
    std::uintptr_t token{};
    int instance{};
    auto operator<=>(const MapNpcId&) const = default;
};

struct MapNpcDamage {
    std::array<int, 8> by_type{};
    unsigned types{};
    int total{};
    int maximum{};
    std::string type_label;
};

struct MapNpcAttack {
    std::string name;
    MapNpcDamage damage;
    bool base_spell_damage{};
    int spell_levels{};
};

struct MapNpc {
    MapNpcId id;
    std::string name, search_key;
    minimap::Vec3 position, previous_position;
    bool approximate;
    MapNpcAttitude attitude = MapNpcAttitude::neutral;
    std::uint64_t portrait_key{}; // Content key in a saved roster; never an engine address.
    std::string script_instance;
    std::string guild;
    int hp{}, max_hp{}, mana{}, max_mana{}, strength{}, dexterity{};
    bool can_talk{};
    bool has_weapon{};
    bool has_immunity_marker{};
    bool separate_melee_protection{}, piercing_protection{};
    std::array<int, 8> protection{};
    MapNpcDamage base_damage;
    std::vector<MapNpcAttack> attacks;

    bool hostile() const noexcept { return attitude == MapNpcAttitude::hostile; }
    minimap::Point on_map() const { return {position.x, -position.z}; }
    minimap::Vec3 marker_position(double fraction) const noexcept;
};

enum class MapNpcServiceKind { trade, training };

struct MapNpcService {
    MapNpcServiceKind kind;
    std::string label;
};

bool refresh_map_npcs(oCWorld& world, oCNpc& hero, bool force = false);
std::vector<MapNpcService> map_npc_services(const MapNpc& npc);
void reset_map_npcs() noexcept;
std::span<const MapNpc> map_npcs() noexcept;
bool map_npc_category_visible(bool hostile) noexcept;
void set_map_npc_category_visible(bool hostile, bool visible);
double map_npc_marker_fraction() noexcept;
const MapNpc* find_map_npc(MapNpcId id) noexcept;
zCTexture* upload_map_npc_marker();
void draw_map_npc(zCRenderer& renderer, zCTexture& white, zCTexture* marker, minimap::Point center, float radius,
    MapNpcAttitude attitude, float depth = 1.0f);
}
