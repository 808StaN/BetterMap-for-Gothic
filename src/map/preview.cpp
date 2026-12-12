#include "map/preview.hpp"
#include "map/interior_plan.hpp"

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

double slope_shade(Vec3 a, Vec3 b, Vec3 c) {
    const double ux = double(b.x) - a.x, uy = double(b.y) - a.y, uz = double(b.z) - a.z;
    const double vx = double(c.x) - a.x, vy = double(c.y) - a.y, vz = double(c.z) - a.z;
    const double nx = uy * vz - uz * vy, ny = uz * vx - ux * vz, nz = ux * vy - uy * vx;
    const double length = std::hypot(nx, ny, nz);
    if (length == 0) return 1;
    // Fixed light from the upper left on the map, independent of game time and winding.
    const double light = (-0.45 * nx + 0.79 * ny + 0.42 * nz) * (ny < 0 ? -1 : 1) / length;
    return 0.64 + 0.46 * std::clamp(light, 0.0, 1.0);
}

} // namespace

bool Region::overlaps(double min_x, double min_z, double max_x, double max_z) const {
    return min_x <= x + radius && max_x >= x - radius && min_z <= z + radius && max_z >= z - radius;
}

Point Region::project(Vec3 point, int size) const {
    const double half = size * 0.5;
    return {half + (point.x - x) / radius * half, half - (point.z - z) / radius * half};
}

Preview::Preview(Region region, const InteriorPlan* interior, bool detailed)
    : Preview(region, interior, detailed ? detail_size : size) {}

Preview::Preview(Region region, int side) : Preview(region, nullptr, side) {}

Preview::Preview(Region region, const InteriorPlan* interior, int side)
    : region_(region), side_(side > 0 && side <= detail_size ? side : throw std::invalid_argument("invalid preview size")),
      pixels_(side_ * side_, map_background),
      height_(side_ * side_, empty), textured_(side_ * side_) {
    if (!std::isfinite(region.x) || !std::isfinite(region.z) ||
        !std::isfinite(region.radius) || region.radius <= 0) {
        throw std::invalid_argument("invalid map region");
    }
    if (interior) {
        floor_.resize(side_ * side_, float(empty));
        constexpr float cell_half = InteriorPlan::spacing * 0.5f;
        const auto min = interior->mins(), max = interior->maxs();
        const auto top_left = region.project({min.x - cell_half, 0, max.z + cell_half}, side_);
        const auto bottom_right = region.project({max.x + cell_half, 0, min.z - cell_half}, side_);
        const auto limit = [this](double coordinate) { return int(std::clamp(coordinate, 0.0, double(side_))); };
        const int first_x = limit(top_left.x), end_x = limit(std::ceil(bottom_right.x));
        const int first_z = limit(top_left.y), end_z = limit(std::ceil(bottom_right.y));
        const double step = 2 * region.radius / side_;
        for (int z = first_z; z < end_z; ++z) {
            for (int x = first_x; x < end_x; ++x) {
                floor_[z * side_ + x] = interior->floor_at(float(region.x - region.radius + (x + 0.5) * step),
                    float(region.z + region.radius - (z + 0.5) * step)).value_or(float(empty));
            }
        }
    }
}

unsigned Preview::texture_side(std::span<const MapVertex> points, bool detailed) const {
    unsigned target = detailed ? 64 : 32;
    if (points.size() < 3) return target;
    // Estimate pixels per UV repeat, independent of tile clipping and mesh subdivision.
    // Sum squared edge lengths so a single collapsed UV edge cannot force a huge mip.
    double world = 0, uv = 0;
    const auto* previous = &points.back();
    for (const auto& point : points) {
        const double dx = double(point.position.x) - previous->position.x;
        const double dz = double(point.position.z) - previous->position.z;
        const double du = point.uv.x - previous->uv.x, dv = point.uv.y - previous->uv.y;
        world += dx * dx + dz * dz;
        uv += du * du + dv * dv;
        previous = &point;
    }
    if (!(uv > 1e-14) || !std::isfinite(uv) || !std::isfinite(world)) return target;
    const double scale = side_ / (2 * region_.radius);
    const double footprint = world * scale * scale / uv;
    while (target < Texture::max_mip_side && target * target < footprint) target *= 2;
    return target;
}

void Preview::add(Vec3 a, Vec3 b, Vec3 c, Rgb color) {
    rasterize({a, {}}, {b, {}}, {c, {}}, color, nullptr, false, 1);
}

std::vector<Texel> Preview::overlay_pixels() const {
    std::vector<Texel> result(pixels_.size());
    for (std::size_t i = 0; i < pixels_.size(); ++i)
        if (height_[i] != empty) result[i] = {pixels_[i], 255};
    return result;
}

void Preview::add_surface(MapVertex a, MapVertex b, MapVertex c, Rgb fallback,
    const Texture* texture, bool cutout, bool occlude, std::optional<float> prop_base) {
    if (!finite(a.position) || !finite(b.position) || !finite(c.position)) return;
    const auto finite_uv = [](Point p) { return std::isfinite(p.x) && std::isfinite(p.y); };
    if (texture && (texture->empty() || !finite_uv(a.uv) || !finite_uv(b.uv) || !finite_uv(c.uv))) texture = nullptr;
    rasterize(a, b, c, fallback, texture, cutout, occlude ? 1 : slope_shade(a.position, b.position, c.position),
        occlude, prop_base);
}

void Preview::rasterize(MapVertex a, MapVertex b, MapVertex c, Rgb color,
        const Texture* texture, bool cutout, double shade, bool occlude, std::optional<float> prop_base) {
    if (!finite(a.position) || !finite(b.position) || !finite(c.position)) return;
    const auto pa = region_.project(a.position, side_);
    auto pb = region_.project(b.position, side_);
    auto pc = region_.project(c.position, side_);
    auto area = edge(pa, pb, pc);
    if (!std::isfinite(area) || std::abs(area) < 1e-9) return;
    if (area < 0) {
        std::swap(b, c);
        std::swap(pb, pc);
        area = -area;
    }

    const double left = std::max(0.0, std::floor(std::min({pa.x, pb.x, pc.x})));
    const double top = std::max(0.0, std::floor(std::min({pa.y, pb.y, pc.y})));
    const double right = std::min(double(side_ - 1), std::floor(std::max({pa.x, pb.x, pc.x})));
    const double bottom = std::min(double(side_ - 1), std::floor(std::max({pa.y, pb.y, pc.y})));
    if (left > right || top > bottom) return;
    const auto shaded = [shade](Rgb rgb) {
        const auto channel = [shade](std::uint8_t c) { return std::uint8_t(std::min(255.0, c * shade + 0.5)); };
        return Rgb{channel(rgb.r), channel(rgb.g), channel(rgb.b)};
    };
    const double inverse_area = 1 / area;
    const auto fallback = shaded(color);
    for (int y = static_cast<int>(top); y <= bottom; ++y) {
        for (int x = static_cast<int>(left); x <= right; ++x) {
            const Point p{x + 0.5, y + 0.5};
            const double wa = edge(pb, pc, p), wb = edge(pc, pa, p), wc = edge(pa, pb, p);
            if (wa < 0 || wb < 0 || wc < 0) continue;
            const double h = (wa * a.position.y + wb * b.position.y + wc * c.position.y) * inverse_area;
            const auto idx = y * side_ + x;
            double priority = h;
            if (!floor_.empty()) {
                const auto floor = floor_[idx];
                const double offset = h - floor;
                if (prop_base) {
                    if (std::abs(*prop_base - floor) > prop_floor_tolerance || offset < -prop_floor_tolerance) continue;
                    // A supported prop is drawn above the floor slice; nearer
                    // prop surfaces still win when multiple models overlap.
                    priority = prop_floor_tolerance + 1 + offset;
                } else {
                    if (offset > interior_above_floor || offset < -interior_below_floor) continue;
                    priority = -std::abs(offset);
                }
            }
            if (occlude ? (height_[idx] == empty || priority < height_[idx]) : priority <= height_[idx]) continue;
            auto pixel = fallback;
            if (texture) {
                const double u = (wa * a.uv.x + wb * b.uv.x + wc * c.uv.x) * inverse_area;
                const double v = (wa * a.uv.y + wb * b.uv.y + wc * c.uv.y) * inverse_area;
                const auto texel = texture->sample_repeat(u, v);
                if (cutout && texel.alpha < texture->alpha_cutoff()) continue;
                pixel = shaded(texel.color);
            }
            if (occlude) {
                --coverage_;
                if (textured_[idx]) --textured_coverage_;
                height_[idx] = empty;
                textured_[idx] = false;
                continue;
            }
            textured_coverage_ += texture != nullptr;
            textured_coverage_ -= textured_[idx];
            textured_[idx] = texture != nullptr;
            if (height_[idx] == empty) ++coverage_;
            height_[idx] = priority;
            pixels_[idx] = pixel;
        }
    }
}

void Preview::mark_origin(Vec3 forward) {
    if (!finite(forward)) return;
    const double length = std::hypot(double(forward.x), double(forward.z));
    if (length < 1e-6) return;
    const double dx = forward.x / length, dy = -forward.z / length;
    const int center = side_ / 2;
    for (int y = -10; y <= 10; ++y) {
        for (int x = -10; x <= 10; ++x) {
            const double along = x * dx + y * dy;
            const double across = x * -dy + y * dx;
            if (along >= -5 && along <= 9 && std::abs(across) <= (9 - along) * 0.35) {
                pixels_[(center + y) * side_ + center + x] = {241, 202, 115};
            }
        }
    }
}

std::vector<std::uint8_t> Preview::bmp() const {
    constexpr int header = 54;
    const int stride = (side_ * 3 + 3) & ~3;
    std::vector<std::uint8_t> image(header + stride * side_);
    const auto put = [&image](int offset, std::uint32_t value, int bytes = 4) {
        for (int i = 0; i < bytes; ++i) image[offset + i] = static_cast<std::uint8_t>(value >> (i * 8));
    };
    image[0] = 'B'; image[1] = 'M';
    put(2, static_cast<std::uint32_t>(image.size()));
    put(10, header);
    put(14, 40);
    put(18, side_);
    put(22, static_cast<std::uint32_t>(-side_)); // Top-down rows.
    put(26, 1, 2);
    put(28, 24, 2);
    put(34, stride * side_);
    for (int y = 0; y < side_; ++y) {
        for (int x = 0; x < side_; ++x) {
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
