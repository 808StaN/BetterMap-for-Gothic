#pragma once

#include "map/preview.hpp"

#include <compare>
#include <span>
#include <string>

namespace Gothic_II_Addon {
class oCWorld;
class oCNpc;
class zCRenderer;
class zCTexture;

struct MapNpcId {
    // Opaque identity for this world session; never converted back to an engine pointer.
    std::uintptr_t token{};
    int instance{};
    auto operator<=>(const MapNpcId&) const = default;
};

struct MapNpc {
    MapNpcId id;
    std::string name, search_key;
    minimap::Vec3 position, previous_position;
    bool approximate;

    minimap::Point on_map() const { return {position.x, -position.z}; }
    minimap::Vec3 marker_position(double fraction) const noexcept;
};

bool refresh_map_npcs(oCWorld& world, oCNpc& hero);
void reset_map_npcs() noexcept;
std::span<const MapNpc> map_npcs() noexcept;
double map_npc_marker_fraction() noexcept;
const MapNpc* find_map_npc(MapNpcId id) noexcept;
zCTexture* upload_map_npc_marker();
void draw_map_npc(zCRenderer& renderer, zCTexture& white, zCTexture* marker, minimap::Point center, float radius);
}
