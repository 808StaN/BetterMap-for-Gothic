#include "map/preview.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace minimap {
namespace {

constexpr double empty = -std::numeric_limits<double>::infinity();

double edge(Point a, Point b, Point p) {
    return (b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x);
}

bool finite(Vec3 p) {
    return std::isfinite(p.x) && std::isfinite(p.y) && std::isfinite(p.z);
}

} // namespace

bool Region::overlaps(double min_x, double min_z, double max_x, double max_z) const {
    return min_x <= x + radius && max_x >= x - radius && min_z <= z + radius && max_z >= z - radius;
}

Point Region::project(Vec3 point, int size) const {
    const double half = size * 0.5;
    return {half + (point.x - x) / radius * half, half - (point.z - z) / radius * half};
}

Preview::Preview(Region region)
    : region_(region), pixels_(size * size, {25, 27, 24}), height_(size * size, empty) {
    if (!std::isfinite(region.x) || !std::isfinite(region.z) ||
        !std::isfinite(region.radius) || region.radius <= 0) {
        throw std::invalid_argument("invalid map region");
    }
}

void Preview::add(Vec3 a, Vec3 b, Vec3 c, Rgb color) {
    if (!finite(a) || !finite(b) || !finite(c)) return;
    const auto pa = region_.project(a, size);
    auto pb = region_.project(b, size);
    auto pc = region_.project(c, size);
    auto area = edge(pa, pb, pc);
    if (!std::isfinite(area) || std::abs(area) < 1e-9) return;
    if (area < 0) {
        std::swap(b, c);
        std::swap(pb, pc);
        area = -area;
    }

    const double left = std::max(0.0, std::floor(std::min({pa.x, pb.x, pc.x})));
    const double top = std::max(0.0, std::floor(std::min({pa.y, pb.y, pc.y})));
    const double right = std::min(double(size - 1), std::floor(std::max({pa.x, pb.x, pc.x})));
    const double bottom = std::min(double(size - 1), std::floor(std::max({pa.y, pb.y, pc.y})));
    if (left > right || top > bottom) return;
    for (int y = static_cast<int>(top); y <= bottom; ++y) {
        for (int x = static_cast<int>(left); x <= right; ++x) {
            const Point p{x + 0.5, y + 0.5};
            const double wa = edge(pb, pc, p), wb = edge(pc, pa, p), wc = edge(pa, pb, p);
            if (wa < 0 || wb < 0 || wc < 0) continue;
            const double h = (wa * a.y + wb * b.y + wc * c.y) / area;
            const auto idx = y * size + x;
            if (h <= height_[idx]) continue;
            if (height_[idx] == empty) ++coverage_;
            height_[idx] = h;
            pixels_[idx] = color;
        }
    }
}

void Preview::mark_origin(Vec3 forward) {
    if (!finite(forward)) return;
    const double length = std::hypot(double(forward.x), double(forward.z));
    if (length < 1e-6) return;
    const double dx = forward.x / length, dy = -forward.z / length;
    const int center = size / 2;
    for (int y = -10; y <= 10; ++y) {
        for (int x = -10; x <= 10; ++x) {
            const double along = x * dx + y * dy;
            const double across = x * -dy + y * dx;
            if (along >= -5 && along <= 9 && std::abs(across) <= (9 - along) * 0.35) {
                pixels_[(center + y) * size + center + x] = {241, 202, 115};
            }
        }
    }
}

std::vector<std::uint8_t> Preview::bmp() const {
    constexpr int header = 54;
    constexpr int stride = (size * 3 + 3) & ~3;
    std::vector<std::uint8_t> image(header + stride * size);
    const auto put = [&image](int offset, std::uint32_t value, int bytes = 4) {
        for (int i = 0; i < bytes; ++i) image[offset + i] = static_cast<std::uint8_t>(value >> (i * 8));
    };
    image[0] = 'B'; image[1] = 'M';
    put(2, static_cast<std::uint32_t>(image.size()));
    put(10, header);
    put(14, 40);
    put(18, size);
    put(22, static_cast<std::uint32_t>(-size)); // Top-down rows.
    put(26, 1, 2);
    put(28, 24, 2);
    put(34, stride * size);
    for (int y = 0; y < size; ++y) {
        for (int x = 0; x < size; ++x) {
            const auto [r, g, b] = pixel(x, y);
            const auto offset = header + y * stride + x * 3;
            image[offset] = b;
            image[offset + 1] = g;
            image[offset + 2] = r;
        }
    }
    return image;
}

} // namespace minimap
