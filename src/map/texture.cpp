#include "map/texture.hpp"

#include <algorithm>
#include <bit>
#include <array>
#include <cmath>

namespace minimap {
bool Texture::fully_transparent() const {
    return !empty() && std::ranges::all_of(pixels_, [](const Texel& pixel) { return pixel.alpha == 0; });
}

namespace {

using Byte = std::uint8_t;

unsigned little16(const Byte* p) { return p[0] | (unsigned(p[1]) << 8); }

Byte expand(unsigned value, unsigned max) {
    return static_cast<Byte>(((value & max) * 255 + max / 2) / max);
}

Rgb rgb565(unsigned value) {
    return {expand(value >> 11, 31), expand(value >> 5, 63), expand(value, 31)};
}

Rgb mix(Rgb a, Rgb b, unsigned wa, unsigned wb) {
    const auto channel = [=](Byte x, Byte y) { return Byte((wa * x + wb * y) / (wa + wb)); };
    return {channel(a.r, b.r), channel(a.g, b.g), channel(a.b, b.b)};
}

Texel unpack(TextureFormat format, const Byte* p, std::span<const Byte> palette) {
    switch (format) {
    case TextureFormat::bgra8: return {{p[2], p[1], p[0]}, p[3]};
    case TextureFormat::rgba8: return {{p[0], p[1], p[2]}, p[3]};
    case TextureFormat::abgr8: return {{p[3], p[2], p[1]}, p[0]};
    case TextureFormat::argb8: return {{p[1], p[2], p[3]}, p[0]};
    case TextureFormat::bgr8: return {{p[2], p[1], p[0]}, 255};
    case TextureFormat::rgb8: return {{p[0], p[1], p[2]}, 255};
    case TextureFormat::argb4444: return {{expand(p[1], 15), expand(p[0] >> 4, 15),
        expand(p[0], 15)}, expand(p[1] >> 4, 15)};
    case TextureFormat::argb1555: {
        const auto v = little16(p);
        return {{expand(v >> 10, 31), expand(v >> 5, 31), expand(v, 31)}, expand(v >> 15, 1)};
    }
    case TextureFormat::rgb565: return {rgb565(little16(p)), 255};
    case TextureFormat::pal8: {
        const int index = *p * 3;
        return {{palette[index], palette[index + 1], palette[index + 2]}, 255};
    }
    default: return {};
    }
}

std::array<Texel, 16> unpack_block(TextureFormat format, const Byte* p) {
    const auto* colors = p + (format == TextureFormat::dxt1 ? 0 : 8);
    const auto lo = little16(colors), hi = little16(colors + 2);
    const auto a = rgb565(lo), b = rgb565(hi);
    const bool cutout = format == TextureFormat::dxt1 && lo <= hi;
    const std::array<Rgb, 4> ramp{a, b, cutout ? mix(a, b, 1, 1) : mix(a, b, 2, 1),
        cutout ? Rgb{} : mix(a, b, 1, 2)};
    std::array<Byte, 8> alpha{};
    std::uint64_t selectors = 0;
    if (format == TextureFormat::dxt5) {
        alpha[0] = p[0]; alpha[1] = p[1];
        const int steps = p[0] > p[1] ? 7 : 5;
        for (int i = 1; i < steps; ++i) alpha[i + 1] = Byte(((steps - i) * p[0] + i * p[1]) / steps);
        if (steps == 5) alpha[7] = 255;
        for (int i = 0; i < 6; ++i) selectors |= std::uint64_t(p[i + 2]) << (8 * i);
    }
    std::array<Texel, 16> block;
    for (int i = 0; i < 16; ++i) {
        const auto index = (colors[4 + i / 4] >> ((i % 4) * 2)) & 3;
        Byte opacity = cutout && index == 3 ? 0 : 255;
        if (format == TextureFormat::dxt3) opacity = expand(p[i / 2] >> ((i % 2) * 4), 15);
        if (format == TextureFormat::dxt5) opacity = alpha[(selectors >> (i * 3)) & 7];
        block[i] = {ramp[index], opacity};
    }
    return block;
}

} // namespace

Texture Texture::decode(TextureFormat format, int width, int height, int pitch,
    std::span<const Byte> data, std::span<const Byte> palette) {
    if (width <= 0 || height <= 0 || width > max_side || height > max_side) return {};
    return decode_mip(format, width, height, pitch, data, palette, 1);
}

Texture Texture::decode_mip(TextureFormat format, int width, int height, int pitch,
    std::span<const Byte> data, std::span<const Byte> palette, int reduction) {
    int bytes = 0, unit = 1;
    switch (format) {
    case TextureFormat::bgra8: case TextureFormat::rgba8: case TextureFormat::abgr8: case TextureFormat::argb8:
        bytes = 4; break;
    case TextureFormat::bgr8: case TextureFormat::rgb8: bytes = 3; break;
    case TextureFormat::argb4444: case TextureFormat::argb1555: case TextureFormat::rgb565: bytes = 2; break;
    case TextureFormat::pal8:
        if (palette.size() < 256 * 3) return {};
        bytes = 1; break;
    case TextureFormat::dxt1: case TextureFormat::dxt3: case TextureFormat::dxt5:
        unit = 4; bytes = format == TextureFormat::dxt1 ? 8 : 16; break;
    }
    const int row = ((width + unit - 1) / unit) * bytes, rows = (height + unit - 1) / unit;
    if (!bytes || pitch < row || data.size() < std::size_t(pitch) * (rows - 1) + row) return {};

    Texture result;
    result.width_ = std::max(1, width / reduction);
    result.height_ = std::max(1, height / reduction);
    result.pixels_.resize(result.width_ * result.height_);
    struct Sum { unsigned red{}, green{}, blue{}, alpha{}; };
    std::vector<Sum> sums;
    if (reduction > 1) sums.resize(result.pixels_.size());
    const int stride_x = width / result.width_;
    const int stride_y = height / result.height_;
    const int shift_x = std::countr_zero(unsigned(stride_x));
    const int shift_y = std::countr_zero(unsigned(stride_y));
    const auto store = [&](int x, int y, Texel texel) {
        if (sums.empty()) {
            result.pixels_[y * width + x] = texel;
            return;
        }
        auto& sum = sums[(y >> shift_y) * result.width_ + (x >> shift_x)];
        sum.red += texel.color.r * texel.alpha;
        sum.green += texel.color.g * texel.alpha;
        sum.blue += texel.color.b * texel.alpha;
        sum.alpha += texel.alpha;
    };
    for (int y = 0; y < height; y += unit) {
        const auto* src = data.data() + std::size_t(y / unit) * pitch;
        for (int x = 0; x < width; x += unit, src += bytes) {
            if (unit == 1) store(x, y, unpack(format, src, palette));
            else {
                const auto block = unpack_block(format, src);
                for (int dy = 0; dy < std::min(4, height - y); ++dy)
                    for (int dx = 0; dx < std::min(4, width - x); ++dx)
                        store(x + dx, y + dy, block[dy * 4 + dx]);
            }
        }
    }
    if (!sums.empty()) {
        const unsigned samples = stride_x * stride_y;
        for (std::size_t i = 0; i < sums.size(); ++i) {
            const auto& [r, g, b, alpha] = sums[i];
            if (!alpha) continue;
            const auto color = [alpha](unsigned sum) { return Byte((sum + alpha / 2) / alpha); };
            result.pixels_[i] = {{color(r), color(g), color(b)}, Byte((alpha + samples / 2) / samples)};
        }
        // Box filtering turns narrow opaque leaves into partial coverage.
        // Keep texels with at least a quarter coverage in the cutout rasterizer.
        result.alpha_cutoff_ = 64;
    }
    result.has_transparency_ = std::any_of(result.pixels_.begin(), result.pixels_.end(),
        [](const Texel& texel) { return texel.alpha < 255; });
    return result;
}

Texel Texture::sample_repeat(double u, double v) const {
    if (empty() || !std::isfinite(u) || !std::isfinite(v)) return {};
    const auto x = (u - std::floor(u)) * width_ - 0.5;
    const auto y = (v - std::floor(v)) * height_ - 0.5;
    const int ix = static_cast<int>(std::floor(x)), iy = static_cast<int>(std::floor(y));
    const auto tx = x - ix, ty = y - iy;
    const auto pixel = [&](int px, int py) {
        return pixels_[((py + height_) % height_) * width_ + (px + width_) % width_];
    };
    const auto a = pixel(ix, iy), b = pixel(ix + 1, iy), c = pixel(ix, iy + 1), d = pixel(ix + 1, iy + 1);
    if (alpha_cutoff_ < 128 && has_transparency_) {
        const auto wa = a.alpha * (1 - tx) * (1 - ty), wb = b.alpha * tx * (1 - ty);
        const auto wc = c.alpha * (1 - tx) * ty, wd = d.alpha * tx * ty;
        const auto alpha = wa + wb + wc + wd;
        if (alpha < 0.5) return {};
        const auto color = [&](Byte Rgb::* channel) {
            return Byte((wa * (a.color.*channel) + wb * (b.color.*channel) +
                wc * (c.color.*channel) + wd * (d.color.*channel)) / alpha + 0.5);
        };
        return {{color(&Rgb::r), color(&Rgb::g), color(&Rgb::b)}, Byte(alpha + 0.5)};
    }
    const auto blend = [&](Byte p, Byte q, Byte r, Byte s) {
        return Byte(std::lerp(std::lerp(p, q, tx), std::lerp(r, s, tx), ty) + 0.5);
    };
    return {{blend(a.color.r, b.color.r, c.color.r, d.color.r), blend(a.color.g, b.color.g, c.color.g, d.color.g),
        blend(a.color.b, b.color.b, c.color.b, d.color.b)}, blend(a.alpha, b.alpha, c.alpha, d.alpha)};
}

Texture Texture::decode_ztex(std::span<const Byte> data, bool detailed) {
    return read_ztex(data.size(), [&](std::size_t offset, std::span<Byte> out) {
        if (offset > data.size() || out.size() > data.size() - offset) return false;
        std::copy_n(data.data() + offset, out.size(), out.data());
        return true;
    }, detailed ? 64 : 32);
}

Texture Texture::read_ztex(std::size_t length, const ReadAt& read, unsigned target_side, const char** failure) {
    if (failure) *failure = nullptr;
    const auto fail = [&](const char* reason) {
        if (failure) *failure = reason;
        return Texture{};
    };
    constexpr int header = 36;
    std::array<Byte, header> data;
    if (length < header || !read(0, data)) return fail("short ZTEX header");
    if (data[0] != 'Z' || data[1] != 'T' || data[2] != 'E' || data[3] != 'X') return fail("not ZTEX");
    const auto field = [&](int pos) {
        return std::uint32_t(little16(data.data() + pos)) |
            (std::uint32_t(little16(data.data() + pos + 2)) << 16);
    };
    const auto width = field(12), height = field(16), levels = std::max(1u, field(20));
    const auto valid_side = [](unsigned n) { return n <= 16384 && std::has_single_bit(n); };
    if (field(4) != 0) return fail("unsupported ZTEX version");
    if (!valid_side(width) || !valid_side(height) || levels > 15) return fail("invalid ZTEX dimensions or levels");
    struct Layout { TextureFormat format; int bytes, block; };
    using F = TextureFormat;
    constexpr Layout formats[] = {{F::bgra8, 4, 1}, {F::rgba8, 4, 1}, {F::abgr8, 4, 1}, {F::argb8, 4, 1},
        {F::bgr8, 3, 1}, {F::rgb8, 3, 1}, {F::argb4444, 2, 1}, {F::argb1555, 2, 1}, {F::rgb565, 2, 1},
        {F::pal8, 1, 1}, {F::dxt1, 8, 4}, {}, {F::dxt3, 16, 4}, {}, {F::dxt5, 16, 4}};
    const auto type = field(8);
    if (type >= std::size(formats) || !formats[type].bytes) return fail("unsupported ZTEX format");
    const auto [format, bytes, block] = formats[type];

    std::array<Byte, 256 * 3> palette;
    std::size_t offset = header;
    if (format == F::pal8) {
        std::array<Byte, 256 * 4> colors;
        if (length - offset < colors.size() || !read(offset, colors)) return fail("short ZTEX palette");
        for (int i = 0; i < 256; ++i) {
            const auto* p = colors.data() + i * 4;
            palette[i * 3] = p[2]; palette[i * 3 + 1] = p[1]; palette[i * 3 + 2] = p[0];
        }
        offset += 256 * 4;
    }
    // ZTEX stores the smallest mip first. Choose by projected texture footprint.
    // If even the smallest mip is oversized, reduce it while decoding.
    int selected = 0;
    const unsigned preferred_side = std::bit_floor(std::clamp(target_side, 32u, max_mip_side));
    while (selected + 1 < int(levels) && (std::max(width, height) >> selected) > preferred_side) ++selected;
    std::size_t start = 0, selected_size = 0;
    int selected_w = 0, selected_h = 0, selected_pitch = 0;
    for (int mip = int(levels) - 1; mip >= 0; --mip) {
        const int w = int(std::max(1u, width >> mip)), h = int(std::max(1u, height >> mip));
        const int pitch = ((w + block - 1) / block) * bytes;
        const auto size = std::size_t(pitch) * ((h + block - 1) / block);
        if (size > length - offset) return fail("truncated ZTEX mip chain");
        if (mip == selected) {
            start = offset; selected_size = size;
            selected_w = w; selected_h = h; selected_pitch = pitch;
        }
        offset += size;
    }
    std::vector<Byte> pixels;
    if (selected_size <= 4 * 1024 * 1024) {
        pixels.resize(selected_size);
        if (!read(start, pixels)) return fail("short ZTEX mip read");
    } else {
        // HD packs without small mips: sample a bounded grid of whole texels/DXT blocks.
        // Read one source row at a time, never allocate the full source image.
        const int grid = std::max(512, int(preferred_side));
        const int w = std::min(selected_w, grid), h = std::min(selected_h, grid);
        const int pitch = w / block * bytes;
        const int dx = selected_w / w, dy = selected_h / h;
        std::vector<Byte> row(selected_pitch);
        pixels.resize(pitch * (h / block));
        for (int y = 0; y < h / block; ++y) {
            if (!read(start + std::size_t(y * dy + dy / 2) * selected_pitch, row))
                return fail("short ZTEX row read");
            for (int x = 0; x < w / block; ++x)
                std::copy_n(row.data() + (x * dx + dx / 2) * bytes, bytes, pixels.data() + y * pitch + x * bytes);
        }
        selected_w = w; selected_h = h; selected_pitch = pitch;
    }
    int reduction = 1;
    const int limit = std::max(max_side, int(preferred_side));
    while (std::max(selected_w, selected_h) / reduction > limit) reduction *= 2;
    return decode_mip(format, selected_w, selected_h, selected_pitch, pixels,
        format == F::pal8 ? std::span<const Byte>(palette) : std::span<const Byte>(), reduction);
}

} // namespace minimap
