#include <Windows.h>
#include <ZenGin/zGothicAPI.h>

#include "core/log.hpp"
#include "engine/bsp_capture.hpp"
#ifndef GOTHIC_MINIMAP_UNION_BMP
#include "engine/hud.hpp"
#include "map/hud_layout.hpp"
#endif
#if !defined(GOTHIC_MINIMAP_UNION_BMP) || defined(GOTHIC_MINIMAP_UNION_PAIR)
#include "engine/world_texture.hpp"
#define GOTHIC_MINIMAP_CAPTURE_TEXTURES
#endif
#include "map/preview.hpp"
#ifdef GOTHIC_MINIMAP_UNION_HUD
#include "engine/union_hud_probe.hpp"
#include "map/hud_layout.hpp"
#endif

#include <array>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <optional>
#include <unordered_map>
#include <unordered_set>
#include <utility>

namespace Gothic_II_Addon {
namespace {

using minimap::Rgb;
using minimap::Vec3;
using Clock = std::chrono::steady_clock;

constexpr double capture_radius = 4000; // 80 m across in the usual ZenGin centimeter scale.
constexpr unsigned reference_limit = 250000;
constexpr std::size_t polygon_limit = 20000;
#ifdef GOTHIC_MINIMAP_UNION_PAIR
constexpr std::size_t texture_limit = 32;
#elif defined(GOTHIC_MINIMAP_CAPTURE_TEXTURES)
constexpr std::size_t texture_limit = 256;
bool flat_map{};
#endif

Vec3 copy_vector(const zVEC3& v) { return {v[0], v[1], v[2]}; }

Rgb palette(const zCMaterial* material) {
    switch (material ? material->matGroup : zMAT_GROUP_UNDEF) {
    case zMAT_GROUP_EARTH: return {114, 110, 75};
    case zMAT_GROUP_STONE: return {115, 113, 104};
    case zMAT_GROUP_WOOD:  return {138, 108, 76};
    case zMAT_GROUP_WATER: return {69, 105, 117};
    case zMAT_GROUP_SNOW:  return {174, 178, 169};
    case zMAT_GROUP_METAL: return {132, 133, 129};
    default:               return {107, 118, 89};
    }
}

bool write_preview(const minimap::Preview& preview, unsigned number, const wchar_t* prefix = L"bsp") {
    wchar_t path[32768];
    if (!system_path(path, ARRAYSIZE(path), L"GothicMinimap")) return false;
    if (!CreateDirectoryW(path, nullptr) && GetLastError() != ERROR_ALREADY_EXISTS) return false;
    if (GetFileAttributesW(path) & FILE_ATTRIBUTE_REPARSE_POINT) return false;

    wchar_t file[96];
    swprintf_s(file, L"GothicMinimap\\%ls-%lu-%llu-%u.bmp",
        prefix, GetCurrentProcessId(), GetTickCount64(), number);
    if (!system_path(path, ARRAYSIZE(path), file)) return false;
    const auto bytes = preview.bmp();
    const auto output = CreateFileW(path, GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_NEW,
        FILE_ATTRIBUTE_NORMAL, nullptr);
    if (output == INVALID_HANDLE_VALUE) return false;
    DWORD written = 0;
    const bool ok = WriteFile(output, bytes.data(), static_cast<DWORD>(bytes.size()), &written, nullptr)
        && written == bytes.size();
    CloseHandle(output);
    if (!ok) DeleteFileW(path);
    return ok;
}

struct Capture {
    minimap::Region region;
    minimap::Preview preview;
    Vec3 forward;
    std::unordered_set<std::uintptr_t> seen; // IDs only; never dereferenced or kept through a load.
#ifdef GOTHIC_MINIMAP_CAPTURE_TEXTURES
    std::unordered_map<std::uintptr_t, minimap::Texture> textures;
#endif
    bool flat;
    int leaf_index = 0, poly_index = 0;
    unsigned work = 0, faces = 0, frames = 0, decoded = 0;
    double peak_ms = 0;

    Capture(Vec3 origin, Vec3 direction, bool flat)
        : region{origin.x, origin.z, capture_radius}, preview(region), forward(direction), flat(flat) {}

#ifdef GOTHIC_MINIMAP_CAPTURE_TEXTURES
    const minimap::Texture* texture_for(zCTexture* source) {
        if (!source) return nullptr;
        const auto key = reinterpret_cast<std::uintptr_t>(source);
        auto entry = textures.find(key);
        if (entry == textures.end()) {
            if (textures.size() >= texture_limit) return nullptr;
            entry = textures.emplace(key, read_world_texture(*source)).first;
            if (!entry->second.empty()) ++decoded;
        }
        return entry->second.empty() ? nullptr : &entry->second;
    }
#endif

    void add(const zCPolygon& poly) {
        if (poly.flags.portalPoly || poly.flags.ghostOccluder || !poly.vertex ||
            poly.polyNumVert < 3 || poly.polyNumVert > zMAX_POLY_VERTS) return;
        if (!seen.insert(reinterpret_cast<std::uintptr_t>(&poly)).second) return;
        std::array<minimap::MapVertex, zMAX_POLY_VERTS> points;
#ifdef GOTHIC_MINIMAP_CAPTURE_TEXTURES
        bool have_uv = !flat && poly.feature != nullptr;
#endif
        double min_x{}, min_z{}, max_x{}, max_z{};
        for (int i = 0; i < poly.polyNumVert; ++i) {
            if (!poly.vertex[i]) return;
            const auto p = copy_vector(poly.vertex[i]->position);
            if (!std::isfinite(p.x) || !std::isfinite(p.y) || !std::isfinite(p.z)) return;
            if (i == 0) { min_x = max_x = p.x; min_z = max_z = p.z; }
            else {
                if (p.x < min_x) min_x = p.x;
                if (p.x > max_x) max_x = p.x;
                if (p.z < min_z) min_z = p.z;
                if (p.z > max_z) max_z = p.z;
            }
#ifndef GOTHIC_MINIMAP_CAPTURE_TEXTURES
            points[i] = {p, {}};
#else
            const auto* feature = have_uv ? poly.feature[i] : nullptr;
            if (!feature || !std::isfinite(feature->texu) || !std::isfinite(feature->texv)) have_uv = false;
            points[i] = {p, have_uv ? minimap::Point{feature->texu, feature->texv} : minimap::Point{}};
#endif
        }
        if (!region.overlaps(min_x, min_z, max_x, max_z)) return;

        const auto* material = poly.material;
        auto color = palette(material);
#ifndef GOTHIC_MINIMAP_CAPTURE_TEXTURES
        for (int i = 1; i + 1 < poly.polyNumVert; ++i)
            preview.add(points[0].position, points[i].position, points[i + 1].position, color);
#else
        auto* source = !flat && material ? material->texture : nullptr;
        const auto* texture = have_uv ? texture_for(source) : nullptr;
        if (!flat && material && !source) color = {material->color.r, material->color.g, material->color.b};
        const bool cutout = texture && source->hasAlpha && material->matGroup != zMAT_GROUP_WATER;
        for (int i = 1; i + 1 < poly.polyNumVert; ++i) {
            if (flat) preview.add(points[0].position, points[i].position, points[i + 1].position, color);
            else preview.add_surface(points[0], points[i], points[i + 1], color, texture, cutout);
        }
#endif
        ++faces;
    }

    bool step(const zCBspTree& tree, std::chrono::milliseconds budget = std::chrono::milliseconds(1)) {
        const auto start = Clock::now();
        const auto deadline = start + budget;
        while (leaf_index < tree.numLeafs && work < reference_limit && seen.size() < polygon_limit) {
            ++work;
            const auto& leaf = tree.leafList[leaf_index];
            if (!leaf.polyList || poly_index >= leaf.numPolys || (poly_index == 0 &&
                !region.overlaps(leaf.bbox3D.mins[0], leaf.bbox3D.mins[2],
                    leaf.bbox3D.maxs[0], leaf.bbox3D.maxs[2]))) {
                ++leaf_index;
                poly_index = 0;
            } else if (const auto* poly = leaf.polyList[poly_index++]) {
                add(*poly);
            }
            if (Clock::now() >= deadline) break;
        }
        ++frames;
        const auto ms = std::chrono::duration<double, std::milli>(Clock::now() - start).count();
        if (ms > peak_ms) peak_ms = ms;
        return leaf_index >= tree.numLeafs || work >= reference_limit || seen.size() >= polygon_limit;
    }
};

#ifndef GOTHIC_MINIMAP_UNION_BMP
std::optional<Capture> capture;
std::uintptr_t world_id{}, leaves_id{};
int leaf_count{}, load_depth{};
unsigned capture_number{};
bool attempted{};
Vec3 last_origin{};

void invalidate() noexcept {
    capture.reset();
    clear_minimap_page();
    world_id = leaves_id = 0;
    leaf_count = 0;
    attempted = false;
}

void update(oCGame& game) {
    auto* world = game.GetGameWorld();
    if (!world || !player || player->GetHomeWorld() != world) return;
    const auto& tree = world->bspTree;
    if (!tree.leafList || tree.numLeafs <= 0) return;
    const auto current_world = reinterpret_cast<std::uintptr_t>(world);
    const auto current_leaves = reinterpret_cast<std::uintptr_t>(tree.leafList);
    if (world_id != current_world || leaves_id != current_leaves || leaf_count != tree.numLeafs) {
        invalidate();
        world_id = current_world;
        leaves_id = current_leaves;
        leaf_count = tree.numLeafs;
    }

    char message[512];
    if (!capture) {
        const auto pos = copy_vector(player->GetPositionWorld());
        if (!std::isfinite(pos.x) || !std::isfinite(pos.y) || !std::isfinite(pos.z)) return;
        if (attempted && std::abs(pos.x - last_origin.x) < minimap::recenter_distance &&
            std::abs(pos.z - last_origin.z) < minimap::recenter_distance) return;
        const auto forward = copy_vector(player->GetAtVectorWorld());
        last_origin = pos;
        if (!attempted) {
            const auto* filename = world->worldFilename.ToChar();
            if (!filename || !*filename) filename = world->worldName.ToChar();
            std::snprintf(message, sizeof(message),
                "BSP capture #%u world=%.180s leaves=%d position=(%.1f, %.1f, %.1f) forward=(%.3f, %.3f, %.3f)",
                ++capture_number, filename ? filename : "(unnamed)", tree.numLeafs,
                pos.x, pos.y, pos.z, forward.x, forward.y, forward.z);
            log_line(message);
        }
        capture.emplace(pos, forward, flat_map);
    }
    if (!capture->step(tree)) return;

    const auto coverage = capture->preview.coverage();
    if (!attempted) {
        // Keep the diagnostic arrow out of the texture used by the live HUD.
        bool saved = false;
        if (coverage) {
            auto diagnostic = capture->preview;
            diagnostic.mark_origin(capture->forward);
            saved = write_preview(diagnostic, capture_number);
        }
        std::snprintf(message, sizeof(message),
            "BSP capture #%u %s: %u faces, %zu/%d pixels (%zu textured, %u/%zu textures read), %u scan frames, peak scan %.2f ms%s",
            capture_number, saved ? "BMP written" : coverage ? "could not write BMP" : "empty",
            capture->faces, coverage, minimap::Preview::size * minimap::Preview::size,
            capture->preview.textured_coverage(), capture->decoded, capture->textures.size(),
            capture->frames, capture->peak_ms, capture->leaf_index < tree.numLeafs ? " (budget truncated)" : "");
        log_line(message);
    }
    if (coverage) set_minimap_page(std::move(capture->preview), capture->region);
    attempted = true;
    capture.reset();
}
#endif

} // namespace

#ifdef GOTHIC_MINIMAP_UNION_BMP
#ifdef GOTHIC_MINIMAP_UNION_HUD
namespace {
unsigned union_load_depth{};
std::optional<Vec3> last_hud_origin;
Clock::time_point next_hud_attempt{};
}

void __cdecl begin_union_hud_load() noexcept {
    if (union_load_depth++ == 0) {
        remove_union_hud_probe();
        last_hud_origin.reset();
        next_hud_attempt = {};
        log_line("union-hud: world load started");
    }
}

void __cdecl end_union_hud_load() noexcept {
    if (union_load_depth && --union_load_depth == 0) log_line("union-hud: world load finished");
}

void update_union_hud_probe() noexcept {
    if (union_load_depth || !ogame || !player || ogame->inLoadSaveGame || ogame->inLevelChange ||
        ogame->load_screen || ogame->IsOnPause() || !screen || !zrenderer) return;
    const auto now = Clock::now();
    if (now < next_hud_attempt) return;
    const auto* world = ogame->GetGameWorld();
    if (!world || player->GetHomeWorld() != world) return;
    const auto& tree = world->bspTree;
    if (!tree.leafList || tree.numLeafs <= 0) return;
    const auto origin = copy_vector(player->GetPositionWorld());
    if (!std::isfinite(origin.x) || !std::isfinite(origin.y) || !std::isfinite(origin.z)) return;
    if (last_hud_origin && std::hypot(origin.x - last_hud_origin->x, origin.z - last_hud_origin->z) <
        minimap::recenter_distance) return;

    next_hud_attempt = now + std::chrono::milliseconds(750);
    const bool refresh = last_hud_origin.has_value();
    log_line(refresh ? "union-hud: movement refresh started" : "union-hud: initial capture started");
    try {
        Capture capture(origin, copy_vector(player->GetAtVectorWorld()), false);
        capture.step(tree, std::chrono::milliseconds(25));
        if (!capture.preview.coverage()) {
            log_line("union-hud: capture empty; keeping current view");
            return;
        }
        capture.preview.mark_origin(capture.forward);
        if (show_union_hud_probe(capture.preview)) {
            last_hud_origin = origin;
            char message[224];
            std::snprintf(message, sizeof(message),
                "union-hud: capture at X=%.0f Z=%.0f; %zu covered pixels, %zu textured; scan %.2f ms%s",
                origin.x, origin.z, capture.preview.coverage(), capture.preview.textured_coverage(), capture.peak_ms,
                capture.leaf_index < tree.numLeafs ? " (budget truncated)" : "");
            log_line(message);
        }
    } catch (...) {
        log_line("union-hud: C++ error while building preview");
    }
}
#else
void capture_union_bmp_once() noexcept {
    static bool attempted{};
    if (attempted || !ogame || !player) return;
    const auto* world = ogame->GetGameWorld();
    if (!world || player->GetHomeWorld() != world) return;
    const auto& tree = world->bspTree;
    if (!tree.leafList || tree.numLeafs <= 0) return;
    const auto origin = copy_vector(player->GetPositionWorld());
    if (!std::isfinite(origin.x) || !std::isfinite(origin.y) || !std::isfinite(origin.z)) return;

    attempted = true;
    const auto direction = copy_vector(player->GetAtVectorWorld());
    const auto run = [&](bool flat, const wchar_t* prefix) {
        // All engine reads finish in this callback, even when the time budget truncates the scan.
        Capture capture(origin, direction, flat);
        capture.step(tree, std::chrono::milliseconds(25));
        const auto coverage = capture.preview.coverage();
        bool saved = false;
        if (coverage) {
            capture.preview.mark_origin(capture.forward);
            saved = write_preview(capture.preview, 1, prefix);
        }
        char message[256];
        std::snprintf(message, sizeof(message),
            "union-bmp: %s; leaves=%d/%d faces=%u pixels=%zu scan=%.2f ms%s",
            saved ? "BMP written" : coverage ? "could not write BMP" : "empty",
            capture.leaf_index, tree.numLeafs, capture.faces, coverage, capture.peak_ms,
            capture.leaf_index < tree.numLeafs ? " (budget truncated)" : "");
        log_line(message);
#ifdef GOTHIC_MINIMAP_UNION_PAIR
        if (!flat) {
            std::snprintf(message, sizeof(message), "union-bmp: %zu textured pixels; %u/%zu textures decoded (limit %zu)",
                capture.preview.textured_coverage(), capture.decoded, capture.textures.size(), texture_limit);
            log_line(message);
        }
#endif
    };
    log_line("union-bmp: starting one-shot flat BSP capture");
    try {
        run(true, L"union-bsp");
    } catch (...) {
        log_line("union-bmp: C++ error while building flat preview");
    }
#ifdef GOTHIC_MINIMAP_UNION_PAIR
    log_line("union-bmp: starting textured BSP capture");
    try {
        run(false, L"union-textured");
    } catch (...) {
        log_line("union-bmp: C++ error while building textured preview");
    }
#endif
}
#endif
#else
void begin_minimap_load() noexcept {
    if (load_depth++ == 0) invalidate();
}

void end_minimap_load() noexcept { --load_depth; }
bool minimap_is_loading() noexcept { return load_depth != 0; }
void reset_minimap_capture() noexcept { invalidate(); }
void set_flat_minimap(bool flat) noexcept { flat_map = flat; }

void capture_minimap_frame(oCGame& game) noexcept {
    if (load_depth != 0) return;
    try { update(game); }
    catch (...) {
        capture.reset();
        attempted = true;
        log_line("BSP capture stopped: C++ error while building preview");
    }
}
#endif

} // namespace Gothic_II_Addon
