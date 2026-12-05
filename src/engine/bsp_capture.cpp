#include <Windows.h>
#include <ZenGin/zGothicAPI.h>

#include "core/log.hpp"
#include "engine/bsp_capture.hpp"
#include "engine/hud.hpp"
#include "map/hud_layout.hpp"
#include "map/preview.hpp"

#include <array>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <optional>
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

bool write_preview(const minimap::Preview& preview, unsigned number) {
    wchar_t path[32768];
    if (!system_path(path, ARRAYSIZE(path), L"GothicMinimap")) return false;
    if (!CreateDirectoryW(path, nullptr) && GetLastError() != ERROR_ALREADY_EXISTS) return false;
    if (GetFileAttributesW(path) & FILE_ATTRIBUTE_REPARSE_POINT) return false;

    wchar_t file[96];
    swprintf_s(file, L"GothicMinimap\\bsp-%lu-%llu-%u.bmp",
        GetCurrentProcessId(), GetTickCount64(), number);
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
    int leaf_index = 0, poly_index = 0;
    unsigned work = 0, faces = 0, frames = 0;
    double peak_ms = 0;

    Capture(Vec3 origin, Vec3 direction)
        : region{origin.x, origin.z, capture_radius}, preview(region), forward(direction) {}

    void add(const zCPolygon& poly) {
        if (poly.flags.portalPoly || poly.flags.ghostOccluder || !poly.vertex ||
            poly.polyNumVert < 3 || poly.polyNumVert > zMAX_POLY_VERTS) return;
        std::array<Vec3, zMAX_POLY_VERTS> points;
        for (int i = 0; i < poly.polyNumVert; ++i) {
            if (!poly.vertex[i]) return;
            points[i] = copy_vector(poly.vertex[i]->position);
        }
        if (!seen.insert(reinterpret_cast<std::uintptr_t>(&poly)).second) return;
        const auto color = palette(poly.material);
        for (int i = 1; i + 1 < poly.polyNumVert; ++i) preview.add(points[0], points[i], points[i + 1], color);
        ++faces;
    }

    bool step(const zCBspTree& tree) {
        const auto start = Clock::now();
        const auto deadline = start + std::chrono::milliseconds(1);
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
        capture.emplace(pos, forward);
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
            "BSP capture #%u %s: %u faces, %zu/%d pixels, %u scan frames, peak scan %.2f ms%s",
            capture_number, saved ? "BMP written" : coverage ? "could not write BMP" : "empty",
            capture->faces, coverage, minimap::Preview::size * minimap::Preview::size,
            capture->frames, capture->peak_ms, capture->leaf_index < tree.numLeafs ? " (budget truncated)" : "");
        log_line(message);
    }
    if (coverage) set_minimap_page(std::move(capture->preview), capture->region);
    attempted = true;
    capture.reset();
}

} // namespace

void begin_minimap_load() noexcept {
    if (load_depth++ == 0) invalidate();
}

void end_minimap_load() noexcept { --load_depth; }
bool minimap_is_loading() noexcept { return load_depth != 0; }
void reset_minimap_capture() noexcept { invalidate(); }

void capture_minimap_frame(oCGame& game) noexcept {
    if (load_depth != 0) return;
    try { update(game); }
    catch (...) {
        capture.reset();
        attempted = true;
        log_line("BSP capture stopped: C++ error while building preview");
    }
}

} // namespace Gothic_II_Addon
