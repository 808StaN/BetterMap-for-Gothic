#pragma once

#include "engine/tile_disk_cache.hpp"
#include "map/world_map.hpp"

#include <array>
#include <bit>
#include <cstring>

namespace BETTERMAP_ENGINE_NAMESPACE {
struct WorldGeometry {
    std::uint32_t polygons{}, leaves{};
    minimap::Vec3 low{}, high{};

    double span() const {
        return (std::max)(double(high.x) - low.x, double(high.z) - low.z);
    }
    bool valid() const {
        return high.x > low.x && high.y > low.y && high.z > low.z && span() > 1 && span() < 1e7 &&
            low.x > -1e8 && low.y > -1e8 && low.z > -1e8 && high.x < 1e8 && high.y < 1e8 && high.z < 1e8;
    }
    minimap::MapRect bounds() const {
        const double padding = span() * .018;
        return {low.x - padding, -high.z - padding, high.x + padding, -low.z + padding};
    }
    int level() const { return (std::max)(0, int(std::ceil(std::log2(span() / minimap::hud_tile_side)))); }

    std::uint64_t revision(bool physical_first, std::span<const minimap::WorldMapTileId> order) const {
        TileFingerprint hash;
        hash.add(2); // Decoration rendering revision (canopy underside culling).
        hash.add(polygons);
        hash.add(leaves);
        hash.add(physical_first);
        for (const float v : {low.x, high.x, low.y, high.y, low.z, high.z})
            hash.add(std::bit_cast<std::uint32_t>(v));
        for (const auto& id : order) {
            hash.add(id.level);
            hash.add(id.key.x);
            hash.add(id.key.z);
        }
        return hash.value;
    }
};

inline bool is_world_save(std::string_view header) {
    return header.starts_with("ZenGin Archive") && header.find("saveGame 1") != header.npos &&
        header.find("oCWorld:zCWorld") != header.npos;
}

// Older saves contain the world name but not its projection. Skip mesh payloads
// and recover the same BSP root bounds and counts used by the live atlas.
inline std::optional<WorldGeometry> read_world_geometry(int size, auto read_at) {
    std::array<char, 512> bytes{};
    if (size < int(bytes.size()) || !read_at(0, bytes.data(), int(bytes.size()))) return {};
    const std::string_view header(bytes.data(), bytes.size());
    constexpr std::string_view marker = "[MeshAndBsp % 0 0]";
    const auto start = header.find(marker);
    if (!header.starts_with("ZenGin Archive") || start == header.npos) return {};
    int offset = int(start + marker.size()) + 8;
    WorldGeometry result;
    for (int i = 0; i < 32 && offset <= size - 6; ++i) {
        if (!read_at(offset, bytes.data(), 6)) return {};
        std::uint16_t type{};
        std::uint32_t length{};
        std::memcpy(&type, bytes.data(), 2);
        std::memcpy(&length, bytes.data() + 2, 4);
        offset += 6;
        if (length > unsigned(size - offset)) return {};
        if (type == 0xc010) {
            if (length < 4 || !read_at(offset, &result.polygons, 4)) return {};
        } else if (type == 0xc040) {
            if (!result.polygons || length < 32 || !read_at(offset, bytes.data(), 32)) return {};
            std::memcpy(&result.leaves, bytes.data() + 4, 4);
            std::memcpy(&result.low, bytes.data() + 8, 12);
            std::memcpy(&result.high, bytes.data() + 20, 12);
            if (!result.leaves || !result.valid()) return {};
            return result;
        }
        offset += int(length);
    }
    return {};
}
}
