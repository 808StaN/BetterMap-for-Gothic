#pragma once

#include "map/item_search.hpp"

namespace BETTERMAP_ENGINE_NAMESPACE {
class oCWorld;
class zCTexture;
class zCRenderer;
inline minimap::ItemSearch item_search;
void scan_map_items(oCWorld& world, minimap::Vec3 hero);
bool map_item_exists(oCWorld& world, std::uintptr_t token, int instance, minimap::ItemSource source);
zCTexture* upload_item_icons();
void draw_item_icon(zCRenderer& renderer, zCTexture* texture, minimap::ItemKind kind,
    minimap::Point center, float radius, float depth);
}
