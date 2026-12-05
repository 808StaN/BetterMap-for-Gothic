#include "map/preview.hpp"
#include "map/hud_layout.hpp"

#include <cmath>
#include <iostream>
#include <limits>

int main() {
    using namespace minimap;
    int failures = 0;
    const auto check = [&failures](bool condition, const char* message) {
        if (!condition) { std::cerr << message << '\n'; ++failures; }
    };

    const Region region{1000, -2000, 100};
    const auto p = region.project({1025, 800, -1950}, Preview::size);
    check(p.x == 160 && p.y == 64, "+X right, +Z up, Y ignored; translated origin");
    check(region.overlaps(1100, -2000, 1200, -1900), "touching bounds overlap");
    check(!region.overlaps(1101, -2000, 1200, -1900), "outside bounds rejected");

    Preview map({0, 0, 10});
    const Rgb red{240, 2, 20}, blue{10, 4, 240};
    auto triangle = [&map](float left_y, float right_y, Rgb color, bool reverse = false) {
        Vec3 a{-8, left_y, 8}, b{8, right_y, 8}, c{-8, left_y, -8};
        map.add(a, reverse ? c : b, reverse ? b : c, color);
    };
    triangle(10, 10, red);
    triangle(0, 20, blue, true);
    check(map.pixel(50, 50) == red, "near left edge, flat triangle is higher");
    check(map.pixel(170, 50) == blue, "interpolated slope wins on right, reversed winding accepted");
    check(map.pixel(220, 220) != blue, "no fill outside triangle");
    const auto covered = map.coverage();
    map.add({0, 0, 0}, {0, 5, 0}, {0, 0, 3}, red);
    map.add({0, std::numeric_limits<float>::quiet_NaN(), 0}, {2, 0, 0}, {0, 0, 3}, red);
    map.add({20, 2, 20}, {30, 2, 20}, {20, 2, 30}, red);
    check(covered > 0 && map.coverage() == covered, "vertical, nonfinite and out-of-region triangles rejected");
    map.mark_origin({0, 0, 1});
    check(map.pixel(128, 120) == Rgb{241, 202, 115} && map.pixel(128, 136) != Rgb{241, 202, 115},
        "forward +Z points toward top, not bottom");
    check(map.coverage() == covered, "marker does not count as geometry");

    Preview clipped({0, 0, 10});
    clipped.add({-30, -5, 30}, {30, -5, 30}, {-30, -5, -30}, red);
    check(clipped.pixel(0, 0) == red, "triangle crossing map extent is clipped, not discarded");
    const auto bmp = clipped.bmp();
    check(bmp.size() == 54 + 256 * 256 * 3 && bmp[0] == 'B' && bmp[1] == 'M', "BMP header and size");
    check(bmp[22] == 0 && bmp[23] == 255 && bmp[24] == 255 && bmp[25] == 255, "top-down BMP height");
    check(bmp[54] == red.b && bmp[55] == red.g && bmp[56] == red.r, "BMP encodes BGR");

    const auto standard = hud_layout(1920, 1080), wide = hud_layout(3440, 1080);
    check(standard.half == wide.half && standard.center.y == wide.center.y &&
        wide.center.x - standard.center.x == 1520, "HUD stays circular and right-aligned on widescreen");
    check(hud_layout(0, 0).half == 0, "zero viewport has no HUD");
    TextureWindow uv;
    const Region page{1000, -2000, 4000};
    check(map_window(page, {2000, 700, -1000}, uv) && uv.center.x == 0.625 && uv.center.y == 0.375 &&
        std::abs(uv.radius - 0.3f) < 1e-6f, "HUD scrolls the map under the centered arrow");
    check(!map_window(page, {2600, 0, -2000}, uv), "sampling stops before the texture edge");
    const auto north = heading_on_map({0, 0, 1}), east = heading_on_map({1, 0, 0});
    check(north.y == -1 && east.x == 1, "live arrow uses the same axes as the map");
    check(bezel_pixel(0, 0) >> 24 == 0 && bezel_pixel(128, 128) >> 24 == 0 && bezel_pixel(128, 9) >> 24 > 200,
        "bezel retains transparent corners and center");
    check(arrow_pixel(0, 0) >> 24 == 0 && arrow_pixel(16, 16) >> 24 == 255, "arrow mask has a solid interior");
    return failures ? 1 : 0;
}
