#pragma once

#include "engine/world_map_npcs.hpp"
#include "map/npc_navigation.hpp"
#include "map/world_map.hpp"

#include <filesystem>
#include <istream>
#include <map>
#include <ostream>

namespace BETTERMAP_ENGINE_NAMESPACE::visits {
struct World {
    std::string name;
    minimap::MapRect bounds{};
    int level{};
    int extra_levels{};
    std::uint64_t revision{};
    minimap::Point center{};
    std::vector<MapNpc> npcs;
    std::vector<minimap::Rgb> preview;

    minimap::Region region() const {
        return {(bounds.left + bounds.right) / 2, -(bounds.top + bounds.bottom) / 2,
            (std::max)(bounds.width(), bounds.height()) / 2};
    }
};
using Registry = std::map<std::uint64_t, World>;
inline Registry current, pending;
void import_save_worlds(const std::filesystem::path& directory);
inline constexpr unsigned preview_size = minimap::Preview::detail_size * minimap::Preview::detail_size;
inline constexpr unsigned max_worlds = 512, max_npcs = 100000;

// Snapshot only values. The synthetic IDs index this visit, never live engine objects.
inline void snapshot(World& world, std::span<const MapNpc> roster, auto portrait_key) {
    world.npcs.assign(roster.begin(), roster.end());
    std::uintptr_t index = 0;
    for (auto& npc : world.npcs) {
        npc.portrait_key = portrait_key(npc.id);
        npc.id = {++index, 0};
        npc.previous_position = npc.position;
    }
}

inline bool write(std::ostream& out, std::uint64_t fingerprint, const Registry& worlds) {
    const auto put = [&](const auto& value) {
        out.write(reinterpret_cast<const char*>(&value), sizeof(value));
    };
    const auto text = [&](const std::string& value) {
        put(std::uint32_t(value.size()));
        out.write(value.data(), value.size());
    };
    const bool adaptive = std::ranges::any_of(worlds, [](const auto& pair) { return pair.second.extra_levels != 0; });
    put(adaptive ? 0x33574d42u : 0x32574d42u); // BMW3 also records the atlas depth.
    put(fingerprint);
    // Unresolved legacy entries are rediscovered from the slot's native SAV files.
    put(std::uint32_t(std::ranges::count_if(worlds, [](const auto& pair) { return pair.second.bounds.width() > 0; })));
    unsigned remaining = max_npcs, previews = 64;
    if (worlds.size() > max_worlds) return false;
    for (const auto& [id, world] : worlds) {
        if (world.bounds.width() <= 0) continue;
        if (world.npcs.size() > remaining || world.name.size() > 1024) return false;
        remaining -= unsigned(world.npcs.size());
        put(id);
        text(world.name);
        put(world.bounds);
        put(world.level);
        if (adaptive) put(world.extra_levels);
        put(world.revision);
        put(world.center);
        const bool include_preview = !world.preview.empty() && previews;
        put(include_preview ? std::uint32_t(world.preview.size()) : 0u);
        if (include_preview) {
            --previews;
            out.write(reinterpret_cast<const char*>(world.preview.data()), world.preview.size() * sizeof(minimap::Rgb));
        }
        put(std::uint32_t(world.npcs.size()));
        for (const auto& npc : world.npcs) {
            if (npc.name.size() > 1024) return false;
            text(npc.name);
            put(npc.position);
            put(unsigned(npc.approximate));
            put(int(npc.attitude));
            put(npc.portrait_key);
        }
    }
    return bool(out);
}

inline bool read(std::istream& in, std::uint64_t fingerprint, Registry& result) {
    const auto get = [&](auto& value) {
        return bool(in.read(reinterpret_cast<char*>(&value), sizeof(value)));
    };
    const auto text = [&](std::string& value) {
        unsigned length{};
        if (!get(length) || !length || length > 1024) return false;
        value.resize(length);
        return in.read(value.data(), length) && value.find('\0') == std::string::npos;
    };
    unsigned magic{}, count{}, remaining = max_npcs;
    std::uint64_t stamp{};
    if (!get(magic) || (magic != 0x31574d42u && magic != 0x32574d42u && magic != 0x33574d42u) ||
            !get(stamp) || stamp != fingerprint ||
            !get(count) || count > max_worlds) return false;
    Registry loaded;
    for (unsigned i = 0; i < count; ++i) {
        std::uint64_t id{};
        if (!get(id) || loaded.contains(id)) return false;
        auto& world = loaded[id];
        auto& b = world.bounds;
        unsigned pixels{}, size{};
        if (!text(world.name) || !get(b) || !get(world.level) ||
                (magic == 0x33574d42u && !get(world.extra_levels)) || world.extra_levels < 0 ||
                world.extra_levels > minimap::WorldMapPyramid::max_extra || !get(world.revision) ||
                !get(world.center) || !get(pixels) || (pixels && pixels != preview_size) ||
                world.level < 0 || world.level > 12 || !std::isfinite(world.center.x) ||
                !std::isfinite(world.center.y)) return false;
        const auto side = minimap::world_map_tile_side(world.level);
        if (!(b.width() > 0 && b.height() > 0 && b.width() <= side * 1.04 && b.height() <= side * 1.04 &&
                std::abs(b.left) < 1.1e8 && std::abs(b.top) < 1.1e8)) return false;
        world.preview.resize(pixels);
        if (pixels && !in.read(reinterpret_cast<char*>(world.preview.data()), pixels * sizeof(minimap::Rgb))) return false;
        minimap::normalize_cached_background(world.preview);
        if (!get(size) || size > remaining) return false;
        remaining -= size;
        for (unsigned j = 0; j < size; ++j) {
            MapNpc npc{};
            unsigned approximate{}, attitude{};
            auto& p = npc.position;
            if (!text(npc.name) || !get(p) || !get(approximate) || approximate > 1 || !get(attitude) ||
                    attitude > unsigned(MapNpcAttitude::hostile) || !(std::abs(p.x) < 1e8 &&
                    std::abs(p.y) < 1e8 && std::abs(p.z) < 1e8)) return false;
            if (magic != 0x31574d42u && !get(npc.portrait_key)) return false;
            npc.id = {j + 1, 0};
            npc.search_key = minimap::npc_search_key(npc.name);
            npc.previous_position = p;
            npc.approximate = approximate != 0;
            npc.attitude = MapNpcAttitude(attitude);
            world.npcs.push_back(std::move(npc));
        }
    }
    if (in.peek() != std::char_traits<char>::eof()) return false;
    result = std::move(loaded);
    return true;
}
}
