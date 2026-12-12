#pragma once

#include "map/hud_tile.hpp"

#include <memory>
#include <optional>
#include <filesystem>
#include <string_view>
#include <type_traits>

namespace BETTERMAP_ENGINE_NAMESPACE {
using HudTilePixels = std::shared_ptr<const std::vector<minimap::Rgb>>;

struct HudTile {
    minimap::TileKey key;
    HudTilePixels pixels;
};

struct CachedHudTile {
    HudTile tile;
    std::uint64_t geometry;
};

struct DiskTileBatch {
    std::vector<CachedHudTile> tiles;
    double read_ms{};
};

struct TileFingerprint {
    std::uint64_t value = 14695981039346656037ull;

    void add(std::uint32_t word) noexcept {
        value = (value ^ word) * 1099511628211ull;
    }

    void add_wide(std::uint64_t word) noexcept {
        add(static_cast<std::uint32_t>(word));
        add(static_cast<std::uint32_t>(word >> 32));
    }

    template<class Char>
    void add_text(std::basic_string_view<Char> text) noexcept {
        add(static_cast<std::uint32_t>(text.size()));
        for (auto ch : text) add(static_cast<std::make_unsigned_t<Char>>(ch));
    }
};

void start_tile_disk_cache() noexcept;
void discard_tile_disk_reads() noexcept;
void stop_tile_disk_cache() noexcept;
void request_disk_tiles(std::uint64_t world, std::vector<minimap::TileKey> keys, int side = minimap::Preview::size);
std::optional<DiskTileBatch> take_disk_tiles() noexcept;
void save_disk_tile(std::uint64_t world, CachedHudTile tile);
std::uint64_t map_installation_fingerprint(const std::filesystem::path& system, bool workshop);
std::uint32_t map_tile_checksum(const std::vector<minimap::Rgb>& pixels) noexcept;
}
