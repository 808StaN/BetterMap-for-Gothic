#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace minimap {

struct Vec3 { float x, y, z; };
struct Point { double x, y; };
struct Rgb {
    std::uint8_t r, g, b;
    bool operator==(const Rgb&) const = default;
};

// ZenGin uses Y as elevation. This diagnostic orientation is +Z up, +X right.
struct Region {
    double x, z, radius;
    bool overlaps(double min_x, double min_z, double max_x, double max_z) const;
    Point project(Vec3 point, int size) const;
};

class Preview {
public:
    static constexpr int size = 256;
    explicit Preview(Region region);
    void add(Vec3 a, Vec3 b, Vec3 c, Rgb color);
    void mark_origin(Vec3 forward);
    std::vector<std::uint8_t> bmp() const;
    std::size_t coverage() const { return coverage_; }
    Rgb pixel(int x, int y) const { return pixels_[y * size + x]; }

private:
    Region region_;
    std::vector<Rgb> pixels_;
    std::vector<double> height_;
    std::size_t coverage_{};
};

} // namespace minimap
