#pragma once

#include "map/hud_layout.hpp"
#include "map/texture.hpp"
#include "map/world_map.hpp"

#include <cmath>
#include <cstdint>
#include <iomanip>
#include <istream>
#include <locale>
#include <optional>
#include <ostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace BETTERMAP_ENGINE_NAMESPACE {
class zCTexture;

namespace map_pins {
inline constexpr int icon_count = 18;
inline constexpr int route_icon = icon_count + 4;
inline constexpr std::size_t limit = 512, title_limit = 48, description_limit = 160;

struct Pin {
    std::uint64_t world{};
    minimap::Point point;
    std::optional<float> floor;
    int icon{};
    bool hidden{};
    std::string title, description;
};

inline std::vector<Pin> current, pending;

zCTexture* upload_art();
void draw_icon(zCTexture* art, minimap::Point center, int icon, minimap::Rgb color, double size);
void draw_marker(zCTexture* art, minimap::Point tip, int icon, double size,
    bool active = false, minimap::HudRotation rotation = {});

inline bool write(std::ostream& out, std::uint64_t fingerprint) {
    out.imbue(std::locale::classic());
    out << "BetterMapPins 1 " << fingerprint << ' ' << current.size() << '\n'
        << std::setprecision(17);
    for (const auto& pin : current)
        out << pin.world << ' ' << pin.point.x << ' ' << pin.point.y << ' ' << pin.floor.has_value()
            << ' ' << pin.floor.value_or(0) << ' ' << pin.icon << ' ' << pin.hidden << ' '
            << std::quoted(pin.title) << ' ' << std::quoted(pin.description) << '\n';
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
            version != 1 || stamp != fingerprint || count > limit) return false;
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
        loaded.push_back(std::move(pin));
    }
    pending = std::move(loaded);
    return true;
}
}
}
