#pragma once

#include <cstdint>
#include <functional>
#include <span>
#include <vector>

namespace minimap {

struct Rgb {
    std::uint8_t r, g, b;
    bool operator==(const Rgb&) const = default;
};

struct Texel { Rgb color; std::uint8_t alpha; };

enum class TextureFormat {
    bgra8, rgba8, abgr8, argb8, bgr8, rgb8, argb4444, argb1555, rgb565, pal8, dxt1, dxt3, dxt5
};

class Texture {
public:
    static constexpr int max_side = 128;
    static Texture decode(TextureFormat format, int width, int height, int pitch,
        std::span<const std::uint8_t> data, std::span<const std::uint8_t> palette = {});
    static Texture decode_ztex(std::span<const std::uint8_t> data, bool detailed = false);
    using ReadAt = std::function<bool(std::size_t, std::span<std::uint8_t>)>;
    static constexpr unsigned max_mip_side = 1024;
    static Texture read_ztex(std::size_t length, const ReadAt& read, unsigned target_side, const char** failure = nullptr);
    std::size_t pixel_bytes() const { return pixels_.capacity() * sizeof(Texel); }
    bool empty() const { return pixels_.empty(); }
    bool has_transparency() const { return has_transparency_; }
    bool fully_transparent() const;
    int alpha_cutoff() const { return alpha_cutoff_; }
    Texel sample_repeat(double u, double v) const;

private:
    static Texture decode_mip(TextureFormat format, int width, int height, int pitch,
        std::span<const std::uint8_t> data, std::span<const std::uint8_t> palette, int reduction);
    int width_{}, height_{};
    std::vector<Texel> pixels_;
    bool has_transparency_{};
    int alpha_cutoff_ = 128;
};

} // namespace minimap
