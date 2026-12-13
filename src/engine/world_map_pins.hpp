#pragma once

#include "engine/world_map_npcs.hpp"
#include "map/hud_layout.hpp"
#include "map/texture.hpp"
#include "map/world_map.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <istream>
#include <locale>
#include <optional>
#include <ostream>
#include <sstream>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace BETTERMAP_ENGINE_NAMESPACE {
class zCTexture;

namespace map_pins {
inline constexpr int icon_columns = 9, icon_rows = 3;
inline constexpr int icon_count = icon_columns * icon_rows;
inline constexpr int route_icon = icon_count + 4;
inline constexpr std::size_t limit = 512, title_limit = 48, description_limit = 160;

struct NpcLink {
    std::string symbol;
    bool unique{};
    std::optional<MapNpcId> session; // Never serialized.
};

struct Pin {
    std::uint64_t world{};
    minimap::Point point;
    std::optional<float> floor;
    int icon{};
    bool hidden{};
    std::string title, description;
    std::optional<NpcLink> npc;
};

inline std::vector<Pin> current, pending;

inline const MapNpc* unique_instance(std::span<const MapNpc> roster, std::string_view symbol) {
    if (symbol.empty()) return nullptr;
    const MapNpc* match = nullptr;
    for (const auto& npc : roster) {
        if (npc.script_instance != symbol) continue;
        if (match) return nullptr;
        match = &npc;
    }
    return match;
}

inline void follow(Pin& pin, const MapNpc& npc) {
    pin.point = npc.on_map();
    pin.floor = npc.position.y;
}

inline void refresh_links(std::uint64_t world, std::span<const MapNpc> roster) {
    for (auto& pin : current) {
        if (pin.world != world || !pin.npc) continue;
        auto& link = *pin.npc;
        if (!link.session && link.unique) {
            if (const auto* match = unique_instance(roster, link.symbol)) link.session = match->id;
        }
        if (!link.session) continue;
        const auto it = std::ranges::lower_bound(roster, *link.session, {}, &MapNpc::id);
        if (it != roster.end() && it->id == *link.session && it->script_instance == link.symbol)
            follow(pin, *it);
    }
}

zCTexture* upload_art();
void draw_icon(zCTexture* art, minimap::Point center, int icon, minimap::Rgb color, double size);
void draw_marker(zCTexture* art, minimap::Point tip, int icon, double size,
    bool active = false, minimap::HudRotation rotation = {});

inline bool write(std::ostream& out, std::uint64_t fingerprint) {
    out.imbue(std::locale::classic());
    out << "BetterMapPins 2 " << fingerprint << ' ' << current.size() << '\n'
        << std::setprecision(17);
    for (const auto& pin : current) {
        out << pin.world << ' ' << pin.point.x << ' ' << pin.point.y << ' ' << pin.floor.has_value()
            << ' ' << pin.floor.value_or(0) << ' ' << pin.icon << ' ' << pin.hidden << ' '
            << std::quoted(pin.title) << ' ' << std::quoted(pin.description) << ' ' << pin.npc.has_value();
        if (pin.npc) out << ' ' << pin.npc->unique << ' ' << std::quoted(pin.npc->symbol);
        out << '\n';
    }
    return bool(out);
}

inline bool read(std::istream& in, std::uint64_t fingerprint) {
    in.imbue(std::locale::classic());
    std::string line, magic;
    if (!std::getline(in, line)) return false;
    std::istringstream header(line);
    int version{};
    std::uint64_t stamp{};
    std::size_t count{};
    if (!(header >> magic >> version >> stamp >> count) || magic != "BetterMapPins" ||
            (version != 1 && version != 2) || stamp != fingerprint || count > limit) return false;
    std::vector<Pin> loaded;
    loaded.reserve(count);
    for (std::size_t i = 0; i < count; ++i) {
        if (!std::getline(in, line)) return false;
        std::istringstream row(line);
        row.imbue(std::locale::classic());
        Pin pin;
        bool has_floor{};
        float floor{};
        if (!(row >> pin.world >> pin.point.x >> pin.point.y >> has_floor >> floor >> pin.icon >> pin.hidden >>
                std::quoted(pin.title) >> std::quoted(pin.description)) ||
                !std::isfinite(pin.point.x) || !std::isfinite(pin.point.y) || !std::isfinite(floor) ||
                pin.icon < 0 || pin.icon >= icon_count || pin.title.empty() ||
                pin.title.size() > title_limit || pin.description.size() > description_limit) return false;
        if (has_floor) pin.floor = floor;
        if (version == 2) {
            bool linked{};
            if (!(row >> linked)) return false;
            if (linked) {
                auto& link = pin.npc.emplace();
                if (!(row >> link.unique >> std::quoted(link.symbol)) || link.symbol.size() > 1024 ||
                        (link.unique && link.symbol.empty())) return false;
            }
        }
        loaded.push_back(std::move(pin));
    }
    pending = std::move(loaded);
    return true;
}
}
}
