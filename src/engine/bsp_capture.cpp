#include <Windows.h>
#include <ZenGin/zGothicAPI.h>

#include "core/log.hpp"
#include "engine/bsp_capture.hpp"
#include "engine/renderer_surface.hpp"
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
#include "engine/exploration.hpp"
#include "engine/interior_map.hpp"
#include "engine/ram_overlay.hpp"
#include "engine/union_hud_probe.hpp"
#include "engine/world_map.hpp"
#include "engine/world_map_autorun.hpp"
#include "engine/world_map_disk.hpp"
#include "engine/visited_worlds.hpp"
#include "engine/world_archive.hpp"
#include "map/atlas_schedule.hpp"
#include "map/hud_layout.hpp"
#include "map/interior_plan.hpp"
#include "map/world_map_interior.hpp"
#endif

#include <algorithm>
#include <array>
#include <bit>
#include <bitset>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <deque>
#include <list>
#include <optional>
#include <span>
#include <stdexcept>
#include <unordered_map>
#include <unordered_set>
#include <utility>

namespace BETTERMAP_ENGINE_NAMESPACE {
namespace {

using minimap::Rgb;
using minimap::Vec3;
using Clock = std::chrono::steady_clock;

constexpr double capture_radius = 4000; // 80 m across in the usual ZenGin centimeter scale.
constexpr unsigned reference_limit = 250000;
constexpr std::size_t polygon_limit = 20000;
#ifdef GOTHIC_MINIMAP_UNION_HUD
constexpr unsigned tile_work_limit = 1000000;
constexpr unsigned tile_polygon_limit = 80000;
constexpr unsigned overview_work_limit = 6000000;
constexpr unsigned overview_polygon_limit = 500000;
struct WorldTextureCache {
    static constexpr std::size_t budget = 40 * 1024 * 1024;
    using Order = std::list<std::string>;
    struct Entry {
        minimap::Texture texture;
        Order::iterator position;
    };
    Order order;
    std::unordered_map<std::string, Entry> textures;
    std::size_t bytes{};

    const minimap::Texture* find(const std::string& key) {
        const auto it = textures.find(key);
        if (it == textures.end()) return nullptr;
        order.splice(order.end(), order, it->second.position);
        return &it->second.texture;
    }

    const minimap::Texture* insert(std::string key, minimap::Texture texture) {
        const auto cost = texture.pixel_bytes();
        while (!order.empty() && (bytes + cost > budget || order.size() >= 4096)) {
            const auto oldest = textures.find(order.front());
            bytes -= oldest->second.texture.pixel_bytes();
            textures.erase(oldest);
            order.pop_front();
        }
        order.push_back(key);
        try {
            const auto it = textures.emplace(std::move(key), Entry{std::move(texture), std::prev(order.end())}).first;
            bytes += cost;
            return &it->second.texture;
        } catch (...) { order.pop_back(); throw; }
    }
};
WorldTextureCache world_textures;
std::unordered_set<std::string> unavailable_textures;
#elif defined(GOTHIC_MINIMAP_UNION_PAIR)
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
#ifndef __G1
    case zMAT_GROUP_SNOW:  return {174, 178, 169};
#endif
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

struct PolygonBounds {
    double min_x{}, min_z{}, max_x{}, max_z{};

    bool overlaps(const minimap::Region& region) const {
        return region.overlaps(min_x, min_z, max_x, max_z);
    }
};

struct PolygonSurface {
    std::array<minimap::MapVertex, zMAX_POLY_VERTS> points;
    PolygonBounds bounds;
    bool have_uv{};
};

bool map_polygon(const zCPolygon& poly) {
    return !poly.flags.portalPoly && !poly.flags.ghostOccluder && poly.vertex &&
        poly.polyNumVert >= 3 && poly.polyNumVert <= zMAX_POLY_VERTS;
}

bool read_polygon_surface(const zCPolygon& poly, bool flat, PolygonSurface& surface) {
    auto& [points, bounds, have_uv] = surface;
#ifdef GOTHIC_MINIMAP_CAPTURE_TEXTURES
    have_uv = !flat && poly.feature != nullptr;
#endif
    auto& [min_x, min_z, max_x, max_z] = bounds;
    for (int i = 0; i < poly.polyNumVert; ++i) {
        if (!poly.vertex[i]) return false;
        const auto p = copy_vector(poly.vertex[i]->position);
        if (!std::isfinite(p.x) || !std::isfinite(p.y) || !std::isfinite(p.z)) return false;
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
    return true;
}

#ifdef GOTHIC_MINIMAP_UNION_HUD
bool is_baked_canopy_backface(const zCPolygon& poly) {
    if (poly.polyPlane.normal[1] >= 0 || !poly.material || !poly.material->texture) return false;
    const auto* name = poly.material->GetName().ToChar();
    // Some instances of the large tree were compiled into the world mesh.
    // Match their canopy material, leaving the branches and other trees alone.
    return name && _stricmp(name, "NW_NATURE_TREE_04") == 0 &&
        compiled_world_texture_name(*poly.material->texture) == "NW_NATURE_TREE_04-C.TEX";
}

std::uint64_t fingerprint_polygon(const zCPolygon& poly, const PolygonSurface& surface) {
    TileFingerprint hash;
    const auto* material = poly.material;
    const auto* texture = material ? material->texture : nullptr;
    hash.add(poly.polyNumVert);
    hash.add(material ? material->matGroup : zMAT_GROUP_UNDEF);
    hash.add(material ?
        (material->color.r | std::uint32_t(material->color.g) << 8 | std::uint32_t(material->color.b) << 16) : 0);
    hash.add(texture != nullptr);
    hash.add(surface.have_uv);
    if (texture && surface.have_uv) {
        const auto* name = texture->GetObjectName().ToChar();
        hash.add_text<char>(name ? name : "");
    }
    for (int i = 0; i < poly.polyNumVert; ++i) {
        const auto& [p, uv] = surface.points[i];
        hash.add(std::bit_cast<std::uint32_t>(p.x));
        hash.add(std::bit_cast<std::uint32_t>(p.y));
        hash.add(std::bit_cast<std::uint32_t>(p.z));
        if (surface.have_uv) {
            hash.add(std::bit_cast<std::uint32_t>(static_cast<float>(uv.x)));
            hash.add(std::bit_cast<std::uint32_t>(static_cast<float>(uv.y)));
        }
    }
    return hash.value;
}

bool overlaps_leaf(const minimap::Region& region, const zCBspLeaf& leaf) {
    return region.overlaps(leaf.bbox3D.mins[0], leaf.bbox3D.mins[2], leaf.bbox3D.maxs[0], leaf.bbox3D.maxs[2]);
}
#endif

struct Capture {
    minimap::Region region;
    minimap::Preview preview;
    Vec3 forward;
    std::unordered_set<std::uintptr_t> seen; // IDs only; never dereferenced or kept through a load.
#if defined(GOTHIC_MINIMAP_CAPTURE_TEXTURES) && !defined(GOTHIC_MINIMAP_UNION_HUD)
    std::unordered_map<std::uintptr_t, minimap::Texture> textures;
#endif
    bool flat;
    int leaf_index = 0, poly_index = 0;
    unsigned work = 0, faces = 0, frames = 0, decoded = 0;
    double peak_ms = 0;
    bool detailed;

    Capture(Vec3 origin, Vec3 direction, bool flat, double radius = capture_radius, bool detailed = false)
        : region{origin.x, origin.z, radius}, preview(region, nullptr, detailed), forward(direction), flat(flat),
          detailed(detailed) {}

#ifdef GOTHIC_MINIMAP_UNION_HUD
    TileFingerprint geometry;
    std::optional<std::pair<float, float>> floor_band;
    unsigned reads{}, unavailable{}, cutouts_before_cache_in{};
    bool missing_texture{};
    bool occlude_models{};
    bool fingerprint = true;
    Capture(minimap::Region region, const minimap::InteriorPlan& plan, bool detailed = false, int side = 0)
        : region(region), preview(region, &plan, side ? side : detailed ? minimap::Preview::detail_size : minimap::Preview::size),
          forward{}, flat(false), detailed(detailed),
          floor_band{{plan.mins().y - minimap::Preview::interior_below_floor,
              plan.maxs().y + minimap::Preview::interior_above_floor}} {}

    bool overlaps(const zTBBox3D& bounds) const {
        return region.overlaps(bounds.mins[0], bounds.mins[2], bounds.maxs[0], bounds.maxs[2]) &&
            (!floor_band || (bounds.mins[1] <= floor_band->second && bounds.maxs[1] >= floor_band->first));
    }

    const minimap::Texture* texture_for(zCTexture* source, std::span<const minimap::MapVertex> points) {
        if (!source) return nullptr;
        auto name = compiled_world_texture_name(*source);
        if (name.empty() || unavailable_textures.contains(name)) {
            missing_texture = true;
            return nullptr;
        }
        const auto side = preview.texture_side(points, detailed);
        auto key = name;
        key.push_back(char(std::countr_zero(side)));
        if (auto* cached = world_textures.find(key)) return cached;
        const char* failure = nullptr;
        auto texture = read_compiled_world_texture(name, &failure, side);
        ++reads;
        if (texture.empty()) {
            ++unavailable;
            char message[224];
            std::snprintf(message, sizeof(message), "union-hud: texture=%.160s unavailable: %s",
                name.c_str(), failure ? failure : "empty mip");
            log_line(message);
            if (unavailable_textures.size() < 4096) unavailable_textures.insert(name);
            missing_texture = true;
            return nullptr;
        }
        return world_textures.insert(std::move(key), std::move(texture));
    }
#elif defined(GOTHIC_MINIMAP_CAPTURE_TEXTURES)
    const minimap::Texture* texture_for(zCTexture* source, std::span<const minimap::MapVertex>) {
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
        if (!map_polygon(poly)) return;
        if (!seen.insert(reinterpret_cast<std::uintptr_t>(&poly)).second) return;
#ifdef GOTHIC_MINIMAP_UNION_HUD
        if (is_baked_canopy_backface(poly)) return;
#endif
        PolygonSurface surface;
        if (!read_polygon_surface(poly, flat, surface) || !surface.bounds.overlaps(region)) return;
        const auto points = std::span(surface.points).first(poly.polyNumVert);
#ifdef GOTHIC_MINIMAP_UNION_HUD
        if (fingerprint && !floor_band && !occlude_models) geometry.add_wide(fingerprint_polygon(poly, surface));
#endif
        draw_surface(points, surface.have_uv, poly.material);
    }

    void draw_surface(std::span<const minimap::MapVertex> points, bool have_uv, const zCMaterial* material,
            [[maybe_unused]] std::optional<float> prop_base = {}) {
#ifdef GOTHIC_MINIMAP_UNION_HUD
        if (floor_band && !prop_base) {
            const auto [low, high] = std::ranges::minmax_element(points, {}, [](const auto& p) { return p.position.y; });
            if (low->position.y > floor_band->second || high->position.y < floor_band->first) return;
        }
#endif
        auto color = palette(material);
#ifndef GOTHIC_MINIMAP_CAPTURE_TEXTURES
        for (std::size_t i = 1; i + 1 < points.size(); ++i)
            preview.add(points[0].position, points[i].position, points[i + 1].position, color);
#else
        auto* source = !flat && material ? material->texture : nullptr;
        const auto* texture = have_uv ? texture_for(source, points) : nullptr;
        if (!flat && material && !source) color = {material->color.r, material->color.g, material->color.b};
#ifdef GOTHIC_MINIMAP_UNION_HUD
        // The mip is read directly from VDFS; ZenGin may not have cached the texture
        // and initialized hasAlpha yet, especially on the first world load.
        const bool cutout = texture && texture->has_transparency() && material->matGroup != zMAT_GROUP_WATER;
        if (cutout && !source->hasAlpha) ++cutouts_before_cache_in;
#else
        const bool cutout = texture && source->hasAlpha && material->matGroup != zMAT_GROUP_WATER;
#endif
        for (std::size_t i = 1; i + 1 < points.size(); ++i) {
            if (flat) preview.add(points[0].position, points[i].position, points[i + 1].position, color);
#ifdef GOTHIC_MINIMAP_UNION_HUD
            else if (occlude_models)
                preview.add_surface(points[0], points[i], points[i + 1], {}, cutout ? texture : nullptr, cutout, true);
#endif
            else preview.add_surface(points[0], points[i], points[i + 1], color, texture, cutout, false, prop_base);
        }
#endif
        ++faces;
    }

#ifdef GOTHIC_MINIMAP_UNION_HUD
    const char* step_tile(const zCBspTree& tree, Clock::time_point deadline, bool overview = false) {
        const auto work_limit = overview ? overview_work_limit : tile_work_limit;
        const auto face_limit = overview ? overview_polygon_limit : tile_polygon_limit;
        while (leaf_index < tree.numLeafs) {
            if (work >= work_limit) return "work-limit";
            if (faces >= face_limit) return "polygon-limit";
            if (Clock::now() >= deadline) return nullptr;
            ++work;
            const auto& leaf = tree.leafList[leaf_index];
            if (!leaf.polyList || poly_index >= leaf.numPolys || (poly_index == 0 && !overlaps(leaf.bbox3D))) {
                ++leaf_index;
                poly_index = 0;
            } else if (const auto* poly = leaf.polyList[poly_index++]) {
                add(*poly);
            }
        }
        return "complete";
    }
#else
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
#endif
};

#ifdef GOTHIC_MINIMAP_UNION_HUD
void draw_model_surface(Capture& capture, std::span<const minimap::MapVertex> points,
        bool have_uv, const zCMaterial* material, std::optional<float> prop_base) {
    const auto [left, right] = std::ranges::minmax_element(points, {}, [](const auto& p) { return p.position.x; });
    const auto [bottom, top] = std::ranges::minmax_element(points, {}, [](const auto& p) { return p.position.z; });
    if (capture.region.overlaps(left->position.x, bottom->position.z, right->position.x, top->position.z))
        capture.draw_surface(points, have_uv, material, prop_base);
}

struct TileModels {
    int leaf_index{}, vob_index{}, node_index{}, submesh{}, face{};
    unsigned work{};
    unsigned supported{}, unsupported{}, excluded{};
    std::array<char, 96> unsupported_example{};
    // Reacquire the object and visual from the current leaf on every step.
    // IDs only guard against a changed list entry or a duplicate across leaves.
    std::uintptr_t vob_id{}, visual_id{}, node_visual_id{};
    std::unordered_set<std::uintptr_t> seen;
    std::optional<float> prop_base;
    bool front_facing_canopy{};

    bool draw_mesh(Capture& capture, const zMAT4& transform, const zCMesh& mesh) {
        if (!mesh.polyList || face >= mesh.numPoly) return true;
        const auto* poly = mesh.polyList[face++];
        PolygonSurface surface;
        if (poly && map_polygon(*poly) && read_polygon_surface(*poly, false, surface)) {
            auto points = std::span(surface.points).first(poly->polyNumVert);
            for (auto& [p, uv] : points) p = copy_vector(transform * zVEC3(p.x, p.y, p.z));
            draw_model_surface(capture, points, surface.have_uv, poly->material, prop_base);
        }
        return false;
    }

    bool draw_mesh(Capture& capture, const zMAT4& transform, const zCProgMeshProto& mesh,
            const zVEC3* reference_positions = nullptr) {
        if (!mesh.subMeshList || submesh >= mesh.numSubMeshes) return true;
        const auto& part = mesh.subMeshList[submesh];
        if (!part.triList.GetArray() || face >= part.triList.GetNum()) {
            ++submesh;
            face = 0;
            return false;
        }
        if (face == 0) {
            const auto* name = mesh.GetObjectName().ToChar();
            front_facing_canopy = name &&
                (_stricmp(name, "NW_NATURE_BIGTREE_356P") == 0 ||
                 _stricmp(name, "NW_NATURE_BIGTREE_356P.3DS") == 0 ||
                 _stricmp(name, "NW_NATURE_BIGTREE_356P.MRM") == 0) &&
                part.material && part.material->texture &&
                compiled_world_texture_name(*part.material->texture) == "NW_NATURE_TREE_04-C.TEX";
        }
        const auto& triangle = part.triList[face++];
        if (!part.wedgeList.GetArray() || !mesh.posList.GetArray()) return false;
        std::array<minimap::MapVertex, 3> points;
        for (int i = 0; i < 3; ++i) {
            const int index = triangle.wedge[i];
            if (index >= part.wedgeList.GetNum()) return false;
            const auto& wedge = part.wedgeList[index];
            if (wedge.position >= mesh.posList.GetNum()) return false;
            const auto& position = reference_positions ? reference_positions[wedge.position] : mesh.posList[wedge.position];
            points[i] = {copy_vector(transform * position),
                {wedge.texUV[0], wedge.texUV[1]}};
        }
        if (front_facing_canopy) {
            // ZenGin mesh triangles wind clockwise from the front. The large
            // underside faces of this crown should not occlude it from above.
            const auto& a = points[0].position;
            const auto& b = points[1].position;
            const auto& c = points[2].position;
            const double projected_winding = (double(b.x) - a.x) * (double(c.z) - a.z) -
                (double(b.z) - a.z) * (double(c.x) - a.x);
            if (projected_winding <= 0) return false;
        }
        draw_model_surface(capture, points, true, part.material, prop_base);
        return false;
    }

    bool draw_rigid_model(Capture& capture, const zMAT4& transform, zCModel& model) {
        if (node_index >= model.nodeList.GetNum()) return true;
        auto* node = model.nodeList[node_index];
        const auto* visual = node ? node->nodeVisual : nullptr;
        const auto token = reinterpret_cast<std::uintptr_t>(visual);
        if (node_visual_id != token) {
            submesh = face = 0;
            node_visual_id = token;
        }
        if (visual) {
            const auto* kind = visual->_GetClassDef();
            if (kind == zCMesh::classDef || kind == zCProgMeshProto::classDef) {
                auto object_to_world = transform;
                const auto matrix = object_to_world * model.GetTrafoNodeToModel(node);
                const bool done = kind == zCMesh::classDef ?
                    draw_mesh(capture, matrix, *static_cast<const zCMesh*>(visual)) :
                    draw_mesh(capture, matrix, *static_cast<const zCProgMeshProto*>(visual));
                if (!done) return false;
            }
        }
        ++node_index;
        submesh = face = 0;
        node_visual_id = 0;
        return false;
    }

    bool draw_vob(Capture& capture, const zCVob* vob) {
        if (!vob || !capture.overlaps(vob->bbox3D)) return true;
        const auto id = reinterpret_cast<std::uintptr_t>(vob);
        if (seen.contains(id)) return true;
        const bool scenery = vob->type == zVOB_TYPE_NORMAL || vob->type == zVOB_TYPE_LEVEL_COMPONENT ||
            vob->type == zVOB_TYPE_MOB;
        if (!vob->showVisual || !scenery) {
            ++excluded;
            return true;
        }
        auto* visual = vob->GetVisual();
        if (!visual) return true;
        const auto visual_token = reinterpret_cast<std::uintptr_t>(visual);
        const bool starting = id != vob_id || visual_token != visual_id;
        if (starting) {
            vob_id = id;
            visual_id = visual_token;
            node_visual_id = 0;
            node_index = submesh = face = 0;
            prop_base.reset();
            if (capture.floor_band && vob->type != zVOB_TYPE_LEVEL_COMPONENT) {
                const auto base = vob->bbox3D.mins[1];
                const auto height = vob->bbox3D.maxs[1] - base;
                if (height >= 0 && height <= minimap::Preview::prop_max_height)
                    prop_base = base;
            }
        }
        // Check the engine's exact class, avoiding cross-module C++ RTTI.
        const auto* kind = visual->_GetClassDef();
        const auto& transform = vob->trafoObjToWorld;
        if (kind == zCMesh::classDef) {
            supported += starting;
            return draw_mesh(capture, transform, *static_cast<const zCMesh*>(visual));
        }
        if (kind == zCProgMeshProto::classDef) {
            supported += starting;
            return draw_mesh(capture, transform, *static_cast<const zCProgMeshProto*>(visual));
        }
        if (kind == zCMorphMesh::classDef) {
            const auto* proto = static_cast<const zCMorphMesh*>(visual)->morphProto;
            if (proto && proto->morphRefMesh) {
                supported += starting;
                return draw_mesh(capture, transform, *proto->morphRefMesh, proto->morphRefMeshVertPos);
            }
        }
        if (kind == zCModel::classDef) {
            auto& model = *static_cast<zCModel*>(visual);
            if (model.meshSoftSkinList.GetNum() == 0) {
                supported += starting;
                return draw_rigid_model(capture, transform, model);
            }
        }
        ++unsupported;
        if (unsupported == 1) {
            const auto name = visual->GetVisualName();
            if (const auto* text = name.ToChar())
                std::snprintf(unsupported_example.data(), unsupported_example.size(), "%.95s", text);
        }
        return true;
    }

    bool step(Capture& capture, const zCBspTree& tree, Clock::time_point deadline, bool atlas = false) {
        while (leaf_index < tree.numLeafs) {
            // Atlas tiles must finish before they are cached. The deadline still
            // slices dense tiles across frames; the HUD keeps its total limits.
            if (!atlas && (work >= tile_work_limit || capture.faces >= tile_polygon_limit)) return true;
            if (Clock::now() >= deadline) return false;
            ++work;
            const auto& leaf = tree.leafList[leaf_index];
            if ((vob_index == 0 && !overlaps_leaf(capture.region, leaf)) ||
                vob_index >= leaf.leafVobList.GetNumInList()) {
                ++leaf_index;
                vob_index = 0;
                vob_id = visual_id = 0;
                continue;
            }
            const auto* vob = leaf.leafVobList[vob_index];
            if (draw_vob(capture, vob)) {
                if (vob && capture.overlaps(vob->bbox3D)) seen.insert(reinterpret_cast<std::uintptr_t>(vob));
                ++vob_index;
                vob_id = visual_id = 0;
            }
        }
        return true;
    }
};
#endif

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
std::optional<Capture> tile_job;
minimap::TileKey job_key{};
std::uintptr_t world_token{}, leaf_token{};
int world_leaf_count{};
std::uint64_t exploration_world{};
std::optional<std::uint64_t> world_locator;
std::optional<minimap::HudTileBounds> last_disk_bounds;

struct TileValidation {
    struct Candidate {
        CachedHudTile cached;
        minimap::Region region;
        TileFingerprint geometry;
    };

    static constexpr int span = 2 * minimap::hud_tile_cache_radius + 1;
    struct PolygonStamp {
        PolygonBounds bounds;
        std::uint64_t geometry{};
        bool renderable{};
        std::bitset<span * span> applied;
    };

    std::vector<Candidate> candidates;
    std::vector<std::size_t> active;
    // Store numeric IDs for deduplication, not geometry pointers. Reset before
    // a world changes, and use only values copied from the live BSP.
    std::unordered_map<std::uintptr_t, PolygonStamp> polygons;
    int leaf_index{}, poly_index{};
    unsigned work{};
    double read_ms{}, verify_ms{};
    Clock::time_point started = Clock::now();

    explicit TileValidation(DiskTileBatch batch) : read_ms(batch.read_ms) {
        if (batch.tiles.size() > span * span) return;
        candidates.reserve(batch.tiles.size());
        active.reserve(batch.tiles.size());
        for (auto& tile : batch.tiles) {
            const auto region = minimap::hud_tile_region(tile.tile.key);
            candidates.push_back({std::move(tile), region, {}});
        }
    }

    void add(const zCPolygon& poly) {
        auto [entry, inserted] = polygons.try_emplace(reinterpret_cast<std::uintptr_t>(&poly));
        auto& stamp = entry->second;
        if (inserted) {
            PolygonSurface surface;
            if (!is_baked_canopy_backface(poly) && read_polygon_surface(poly, false, surface)) {
                stamp.bounds = surface.bounds;
                stamp.geometry = fingerprint_polygon(poly, surface);
                stamp.renderable = true;
            }
        }
        if (!stamp.renderable) return;
        for (const auto i : active) {
            auto& candidate = candidates[i];
            if (stamp.applied[i] || !stamp.bounds.overlaps(candidate.region)) continue;
            stamp.applied.set(i);
            candidate.geometry.add_wide(stamp.geometry);
        }
    }

    bool step(const zCBspTree& tree, Clock::time_point deadline) {
        while (leaf_index < tree.numLeafs && !candidates.empty()) {
            if (Clock::now() >= deadline) return false;
            const auto& leaf = tree.leafList[leaf_index];
            if (poly_index == 0) {
                active.clear();
                if (leaf.polyList) {
                    for (std::size_t i = 0; i < candidates.size(); ++i)
                        if (overlaps_leaf(candidates[i].region, leaf)) active.push_back(i);
                }
            }
            while (!active.empty() && poly_index < leaf.numPolys) {
                if (work++ >= tile_work_limit || polygons.size() >= 200000) {
                    candidates.clear();
                    return true;
                }
                const auto* poly = leaf.polyList[poly_index++];
                if (poly && map_polygon(*poly)) add(*poly);
                if (poly_index % 32 == 0 && Clock::now() >= deadline) return false;
            }
            ++leaf_index;
            poly_index = 0;
        }
        return true;
    }
};

std::optional<TileValidation> tile_validation;

struct InteriorTileStamp {
    std::uint64_t hash{};
    unsigned cells{};
};

InteriorTileStamp interior_stamp(const minimap::InteriorPlan& plan, minimap::Region region) {
    constexpr int spacing = minimap::InteriorPlan::spacing;
    constexpr double half = spacing * 0.5;
    const double first_x = std::ceil((region.x - region.radius - half) / spacing) * spacing;
    const double first_z = std::ceil((region.z - region.radius - half) / spacing) * spacing;
    TileFingerprint hash;
    unsigned cells{};
    unsigned index{};
    for (double z = first_z; z < region.z + region.radius + half; z += spacing) {
        for (double x = first_x; x < region.x + region.radius + half; x += spacing, ++index) {
            if (const auto y = plan.floor_at(float(x), float(z))) {
                hash.add(index);
                hash.add(std::bit_cast<std::uint32_t>(*y));
                ++cells;
            }
        }
    }
    return {hash.value, cells};
}

struct InteriorTileEntry {
    InteriorTileStamp stamp;
    InteriorTilePixels pixels;
};
using InteriorTileCache = std::map<minimap::TileKey, InteriorTileEntry>;

struct InteriorTileCapture {
    InteriorMapSnapshot snapshot;
    std::vector<minimap::TileKey> keys;
    std::optional<Capture> capture;
    InteriorTileStamp stamp;
    TileModels models;
    bool bsp_done{};

    explicit InteriorTileCapture(const InteriorMapSnapshot& map) : snapshot(map) {
        constexpr float cell_half = minimap::InteriorPlan::spacing * 0.5f;
        const auto min = snapshot.plan->mins(), max = snapshot.plan->maxs();
        const auto first = minimap::hud_tile_at(min.x - cell_half, min.z - cell_half);
        const auto last = minimap::hud_tile_at(max.x + cell_half, max.z + cell_half);
        for (int z = first.z; z <= last.z; ++z) {
            for (int x = first.x; x <= last.x; ++x) keys.push_back({x, z});
        }
        const auto seed = snapshot.plan->seed();
        const auto center = minimap::hud_tile_at(seed.x, seed.z);
        std::ranges::sort(keys, [&](auto a, auto b) {
            if (a == center || b == center) return a != center;
            return minimap::hud_distance_to_tile(seed, a) > minimap::hud_distance_to_tile(seed, b);
        });
    }

    bool step(const zCBspTree& tree, InteriorTileCache& tiles, Clock::time_point deadline) {
        while (!capture && !keys.empty() && Clock::now() < deadline) {
            const auto key = keys.back();
            const auto region = minimap::hud_tile_region(key);
            stamp = interior_stamp(*snapshot.plan, region);
            const auto found = tiles.find(key);
            const bool reusable = found != tiles.end() && (found->second.stamp.hash == stamp.hash ||
                (!snapshot.complete && found->second.stamp.cells >= stamp.cells));
            if (stamp.cells && !reusable) capture.emplace(region, *snapshot.plan);
            else keys.pop_back();
        }
        if (!capture || Clock::now() >= deadline) return false;
        const auto key = keys.back();
        if (!bsp_done) {
            bsp_done = capture->step_tile(tree, deadline) != nullptr;
            if (!bsp_done) return false;
        }
        if (!models.step(*capture, tree, deadline)) return false;

        char message[320];
        std::snprintf(message, sizeof(message),
            "union-hud: interior tile=%d,%d y=%.0f covered=%zu textured=%zu model_refs=%u "
            "models=%u unsupported=%u example=%.95s",
            key.x, key.z, snapshot.plan->seed().y, capture->preview.coverage(),
            capture->preview.textured_coverage(), models.work, models.supported, models.unsupported,
            models.unsupported_example.data());
        log_line(message);
        auto pixels = capture->preview.coverage() ?
            std::make_shared<const std::vector<minimap::Texel>>(capture->preview.overlay_pixels()) : nullptr;
        tiles.insert_or_assign(key, InteriorTileEntry{stamp, std::move(pixels)});
        keys.pop_back();
        capture.reset();
        models = TileModels{};
        bsp_done = false;
        return true;
    }
};

std::optional<InteriorTileCapture> interior_job;
InteriorTileCache interior_cache;
unsigned shown_interior_layer{};

struct WorldInteriorCapture {
    WorldMapInteriorTileRequest request;
    Capture capture;
    TileModels models;
    bool bsp_done{};

    explicit WorldInteriorCapture(WorldMapInteriorTileRequest tile)
        : request(tile), capture(make_capture(tile)) {}

    static Capture make_capture(WorldMapInteriorTileRequest tile) {
        const auto region = minimap::world_map_tile_region(tile.key, tile.detail_level);
        const auto& plan = *world_map_interior_plan();
        const auto floor = minimap::InteriorPlan::sample_region(region,
            [&](float x, float z) { return plan.floor_at(x, z); });
        const bool detailed = tile.overview_level == 0;
        return Capture(region, floor, detailed, detailed ? minimap::Preview::detail_size : minimap::interior_overview_tile_pixels);
    }

    bool step(const zCBspTree& tree, Clock::time_point deadline) {
        if (!bsp_done) {
            bsp_done = capture.step_tile(tree, deadline) != nullptr;
            if (!bsp_done) return false;
        }
        if (!models.step(capture, tree, deadline)) return false;
        if (request.overview_level) {
            set_world_map_interior_overview(request, capture.preview.overlay_pixels());
            return true;
        }

        std::vector<std::uint32_t> pixels;
        if (capture.preview.coverage()) {
            const auto image = capture.preview.overlay_pixels();
            pixels.resize(image.size());
            std::ranges::transform(image, pixels.begin(), minimap::interior_overlay_argb);
        }
        set_world_map_interior_tile(request, std::move(pixels));
        return true;
    }
};

std::optional<WorldInteriorCapture> world_interior_job;

void prepare_world_interior(const zCBspTree& tree, Clock::time_point deadline) {
    for (int tiles = 0; tiles < 3 && Clock::now() < deadline; ++tiles) {
        if (!world_interior_job) {
            const auto request = world_map_interior_tile_request();
            if (!request) return;
            world_interior_job.emplace(*request);
        }
        // Finish a snapshot even when the survey adds more floor to this
        // tile; the next request will carry the newer revision.
        if (!world_interior_job->step(tree, deadline)) return;
        world_interior_job.reset();
    }
}

void update_interior_tiles(const InteriorMapSnapshot& snapshot, const zCBspTree& tree,
        Vec3 origin, double reach, Clock::time_point deadline) {
    if (!snapshot.plan) {
        if (interior_job) {
            interior_job.reset();
            interior_cache.clear();
            shown_interior_layer = 0;
            set_union_hud_interior(std::nullopt, true);
        }
        return;
    }
    const bool new_job_layer = !interior_job || interior_job->snapshot.layer != snapshot.layer;
    if (new_job_layer ||
        (interior_job->keys.empty() && interior_job->snapshot.plan != snapshot.plan)) {
        interior_job.emplace(snapshot);
        if (new_job_layer) interior_cache.clear();
    }
    auto& job = *interior_job;
    const auto [first, last] = minimap::hud_tile_bounds(origin,
        (std::max)(reach + 2 * minimap::hud_tile_side, double(job.snapshot.plan->reach())));
    const bool trimmed = std::erase_if(interior_cache, [&](const auto& entry) {
        const auto key = entry.first;
        return key.x < first.x || key.x > last.x || key.z < first.z || key.z > last.z;
    }) != 0;
    const bool changed = job.step(tree, interior_cache, deadline);
    const bool new_layer = shown_interior_layer != job.snapshot.layer;
    if (changed || trimmed || (new_layer && job.keys.empty())) {
        InteriorTileSet tiles;
        for (const auto& [key, entry] : interior_cache)
            if (entry.pixels) tiles.emplace(key, entry.pixels);
        set_union_hud_interior(std::move(tiles), new_layer);
        shown_interior_layer = job.snapshot.layer;
    }
}

struct DecorationCapture {
    minimap::TileKey key;
    Capture capture;
    TileModels models;
    bool models_done{};
    bool complete{};
    DecorationTilePixels pixels;

    explicit DecorationCapture(minimap::TileKey key, minimap::Region region, bool detailed = false)
        : key(key), capture({float(region.x), 0, float(region.z)}, {}, false, region.radius, detailed) {}

    bool step(const zCBspTree& tree, Clock::time_point deadline) {
        if (!models_done) {
            if (!models.step(capture, tree, deadline)) return false;
            models_done = true;
            capture.occlude_models = true;
            capture.faces = 0;
        }
        const auto* stop = capture.preview.coverage() ? capture.step_tile(tree, deadline) : "complete";
        if (!stop) return false;
        complete = std::string_view(stop) == "complete";
        if (complete && capture.preview.coverage())
            pixels = std::make_shared<const std::vector<minimap::Texel>>(capture.preview.overlay_pixels());
        if (!capture.detailed && (models.supported || models.unsupported || !complete)) {
            char message[320];
            std::snprintf(message, sizeof(message),
                "union-hud: decorations tile=%d,%d models=%u unsupported=%u excluded=%u example=%.95s "
                "covered=%zu textured=%zu model_stop=%s depth_stop=%s",
                key.x, key.z, models.supported, models.unsupported, models.excluded, models.unsupported_example.data(),
                capture.preview.coverage(), capture.preview.textured_coverage(),
                models.leaf_index < tree.numLeafs ? "limit" : "complete", stop);
            log_line(message);
        }
        return true;
    }
};

struct AtlasCapture {
    Capture capture;
    TileModels models;
    bool terrain_done{};

    explicit AtlasCapture(minimap::Region region) :
        capture({float(region.x), 0, float(region.z)}, {}, false, region.radius, true) {
        capture.fingerprint = false;
    }

    bool step(const zCBspTree& tree, Clock::time_point deadline) {
        if (!terrain_done) {
            const auto* stop = capture.step_tile(tree, deadline, true);
            if (!stop) return false;
            if (std::string_view(stop) != "complete") throw std::runtime_error("atlas terrain work limit");
            terrain_done = true;
            capture.faces = 0;
        }
        return models.step(capture, tree, deadline, true);
    }
};

struct AtlasBake {
    using Id = minimap::WorldMapTileId;
    enum class State { checking, building, ready, failed };

    const minimap::WorldMapPyramid plan = world_map_pyramid();
    std::vector<Id> order;
    std::map<Id, std::size_t> slots;
    std::map<Id, std::vector<Rgb>> parents;
    std::optional<minimap::AtlasSchedule> schedule;
    std::optional<Id> baking;
    unsigned bake_frames{};
    std::optional<AtlasCapture> leaf;
    std::optional<Id> local;
    std::optional<AtlasCapture> local_capture;
    unsigned prewarm_remaining = 24;
    std::optional<minimap::DetailFrontier> frontier;
    std::optional<Id> speculative;
    std::optional<AtlasCapture> speculative_capture;
    std::size_t probes{};
    bool prewarm_done{};
    std::size_t next{};
    std::uint64_t identity, revision;
    State state = State::checking;
    bool disk_busy = true, rebuilding{}, detail_write_failed{};

    AtlasBake(const zCBspTree& tree, std::uint64_t world) : order(plan.archive_order()), identity(world) {
        for (std::size_t i = 0; i < order.size(); ++i) slots.emplace(order[i], i);
        const auto& box = tree.bspRoot->bbox3D;
        const WorldGeometry geometry{unsigned(tree.numPolys), unsigned(tree.numLeafs),
            copy_vector(box.mins), copy_vector(box.maxs)};
        revision = geometry.revision(zFILE_VDFS::s_physical_first != 0, order);
        visits::current.at(identity).revision = revision;
        open_atlas_archive(identity, revision, order.size());
    }

    void fail(int status) {
        state = State::failed;
        disk_busy = false;
        leaf.reset();
        schedule.reset();
        baking.reset();
        frontier.reset();
        speculative.reset();
        speculative_capture.reset();
        local.reset();
        local_capture.reset();
        parents.clear();
        discard_atlas_disk_work();
        set_world_map_progress(status);
        log_line(status == world_map_cache_failed ? "world-map: atlas cache operation failed" :
            "world-map: atlas generation failed");
    }

    void finish_disk(AtlasDiskResult result) {
        disk_busy = false;
        if (result.operation == AtlasDiskOperation::probe_detail) {
            if (!result.ok || result.ready) speculative.reset();
            if (!result.ok) {
                prewarm_done = true;
                frontier.reset();
            }
            return;
        }
        if (result.operation == AtlasDiskOperation::read_detail) {
            if (local && result.detail) {
                set_world_map_tile(local->level, {local->key, std::move(result.detail)});
                local.reset();
            }
            return; // A miss starts a new capture, subject to the frame budget.
        }
        if (result.operation == AtlasDiskOperation::write_detail) {
            if (!result.ok && !std::exchange(detail_write_failed, true))
                log_line("world-map: could not cache a detailed tile");
            return;
        }
        if (!result.ok) {
            if (result.operation == AtlasDiskOperation::read && !rebuilding) {
                log_line("world-map: rebuilding damaged atlas");
                clear_world_map_tiles();
                rebuilding = disk_busy = true;
                state = State::checking;
                set_world_map_progress(-1);
                next = 0;
                speculative.reset();
                speculative_capture.reset();
                local.reset();
                local_capture.reset();
                open_atlas_archive(identity, revision, order.size(), true);
            } else {
                fail(world_map_cache_failed);
            }
            return;
        }
        switch (result.operation) {
        case AtlasDiskOperation::open:
            state = result.ready ? State::ready : State::building;
            if (!result.ready) schedule.emplace(plan, order);
            set_world_map_progress(result.ready ? 100 : 0);
            log_line(result.ready ? "world-map: opened baked atlas" : "world-map: baking atlas");
            break;
        case AtlasDiskOperation::write:
            ++next;
            set_world_map_progress(int(99 * next / order.size()));
            break;
        case AtlasDiskOperation::publish:
            state = State::ready;
            schedule.reset();
            set_world_map_progress(100);
            log_line("world-map: atlas baked and saved");
            break;
        case AtlasDiskOperation::read:
            for (auto& [slot, pixels] : result.tiles) {
                const auto& id = order[slot];
                set_world_map_tile(id.level, {id.key, std::move(pixels)});
            }
            break;
        case AtlasDiskOperation::read_detail:
        case AtlasDiskOperation::probe_detail:
        case AtlasDiskOperation::write_detail:
        case AtlasDiskOperation::discard:
            break;
        }
    }

    void bake(const zCBspTree& tree, Vec3 origin, Clock::time_point deadline) {
        if (next == order.size()) {
            publish_atlas_archive();
            disk_busy = true;
            return;
        }

        constexpr int side = minimap::Preview::detail_size;
        const auto visible = world_map_visible_area();
        const minimap::Point hero{origin.x, -origin.z};
        if (!baking) baking = schedule->take(hero, visible);
        const auto id = *baking;
        std::vector<Rgb> pixels;
        if (id.level == plan.finest_level()) {
            if (!leaf) leaf.emplace(minimap::world_map_tile_region(id.key, id.level));
            if (!leaf->step(tree, deadline)) return;
            pixels = std::move(leaf->capture.preview).take_pixels();
            leaf.reset();
        } else {
            auto parent = parents.extract(id);
            if (parent.empty()) throw std::runtime_error("missing atlas tile quadrants");
            pixels = std::move(parent.mapped());
        }
        if (id.level < plan.overview_level) {
            const Id parent{id.level + 1, minimap::world_map_parent(id.key)};
            auto entry = parents.try_emplace(parent, side * side, minimap::map_background).first;
            minimap::world_map_reduce(pixels, entry->second, side, id.key);
            schedule->contributed(parent);
        }
        auto baked = std::make_shared<const std::vector<Rgb>>(std::move(pixels));
        // Make finished fragments usable before publishing the complete archive.
        // With the map closed only retain the overview and nearby tiles.
        if (id.level == plan.overview_level || minimap::tile_distance_squared(id, hero) <= 9 ||
                (visible && minimap::world_map_tile_overlaps(id, *visible)))
            set_world_map_tile(id.level, {id.key, baked});
        write_atlas_tile(slots.at(id), std::move(baked));
        baking.reset();
        disk_busy = true;
    }

    void read_visible(WorldMapTileRequest request) {
        std::ranges::stable_sort(request.keys, {}, [&](minimap::TileKey key) {
            return std::abs(key.x - request.nearest.x) + std::abs(key.z - request.nearest.z);
        });
        std::vector<std::size_t> wanted;
        for (const auto& key : request.keys) {
            const auto entry = slots.find({request.level, key});
            if (entry != slots.end()) wanted.push_back(entry->second);
            if (wanted.size() == 8) break;
        }
        if (wanted.empty()) return;
        read_atlas_tiles(std::move(wanted));
        disk_busy = true;
    }

    void step_local(const zCBspTree& tree, const std::optional<WorldMapTileRequest>& request, Clock::time_point deadline) {
        const bool prewarm = !world_map_is_open();
        if (prewarm && !prewarm_remaining && !local) return;
        const bool still_needed = request && local && request->level == local->level &&
            std::ranges::binary_search(request->keys, local->key);
        if (!still_needed) {
            local.reset();
            local_capture.reset();
        }
        if (!request) return;
        if (!local) {
            if (prewarm && !prewarm_remaining) return;
            const auto nearest = std::ranges::min_element(request->keys, {}, [&](minimap::TileKey key) {
                return std::abs(key.x - request->nearest.x) + std::abs(key.z - request->nearest.z);
            });
            local = Id{request->level, *nearest};
            if (prewarm) --prewarm_remaining;
            read_atlas_detail(*local);
            disk_busy = true;
            return;
        }
        if (Clock::now() >= deadline) return;
        const auto id = *local;
        try {
            if (!local_capture) local_capture.emplace(minimap::world_map_tile_region(id.key, id.level));
            if (!local_capture->step(tree, deadline)) return;
            auto pixels = std::make_shared<const std::vector<Rgb>>(std::move(local_capture->capture.preview).take_pixels());
            set_world_map_tile(id.level, {id.key, pixels});
            write_atlas_detail(id, std::move(pixels));
            disk_busy = true;
        } catch (const std::exception& error) {
            log_line(error.what());
            skip_world_map_detail(id);
        }
        local.reset();
        local_capture.reset();
    }

    void prewarm(const zCBspTree& tree, Vec3 origin, Clock::time_point deadline) {
        if (prewarm_done || detail_write_failed || Clock::now() >= deadline) return;
        if (!speculative) {
            if (!frontier) frontier.emplace(plan, order, world_map_bounds(),
                minimap::Point{origin.x, -origin.z}, world_map_prewarm_level());
            if (probes >= background_detail_limit || !(speculative = frontier->take())) {
                prewarm_done = true;
                frontier.reset();
                return;
            }
            ++probes;
            probe_atlas_detail(*speculative);
            disk_busy = true;
            return;
        }
        // Disk-only prefetch never evicts a resident tile. A foreground request
        // can interrupt this work at any frame boundary.
        const auto id = *speculative;
        try {
            if (!speculative_capture) speculative_capture.emplace(minimap::world_map_tile_region(id.key, id.level));
            if (!speculative_capture->step(tree, deadline)) return;
            auto pixels = std::make_shared<const std::vector<Rgb>>(
                std::move(speculative_capture->capture.preview).take_pixels());
            write_atlas_detail(id, std::move(pixels));
            disk_busy = true;
        } catch (const std::exception& error) {
            log_line(error.what());
            prewarm_done = true;
            frontier.reset();
        }
        speculative_capture.reset();
        speculative.reset();
    }

    void step(const zCBspTree& tree, Vec3 origin, Clock::time_point deadline) {
        if (disk_busy) {
            auto result = take_atlas_disk_result();
            if (!result) return;
            finish_disk(std::move(*result));
        }
        if (disk_busy) return;
        if (state == State::building && Clock::now() < deadline) {
            // Share the existing frame budget, keeping the base archive moving
            // even while a deeply zoomed viewport needs many local tiles.
            if (world_map_is_open() && ++bake_frames % 3 == 0) {
                step_local(tree, world_map_tile_request(origin, true), deadline);
                if (disk_busy || local) return;
            }
            bake(tree, origin, deadline);
        }
        if (state == State::ready) {
            auto request = world_map_tile_request(origin);
            if (request && request->level >= plan.finest_level()) read_visible(std::move(*request));
            else {
                if (speculative && request && (world_map_is_open() || prewarm_remaining) &&
                        request->level == speculative->level &&
                        std::ranges::binary_search(request->keys, speculative->key)) {
                    speculative.reset();
                    speculative_capture.reset();
                }
                step_local(tree, request, deadline);
                if (!disk_busy && !local) prewarm(tree, origin, deadline);
            }
        }
    }
};

std::optional<AtlasBake> atlas_bake;
std::optional<Capture> visit_preview;

// Keep a small, portable fallback for indoor worlds and unfinished or evicted archives.
void prepare_visit_preview(const zCBspTree& tree, std::uint64_t id) {
    auto it = visits::current.find(id);
    if (it == visits::current.end() || !it->second.preview.empty()) return;
    auto& visit = it->second;
    if (!visit_preview) {
        const auto region = visit.region();
        visit_preview.emplace(Vec3{float(region.x), 0, float(region.z)}, Vec3{}, false, region.radius, true);
        visit_preview->detailed = false; // Allow the smallest mip for the single-page fallback.
        visit_preview->fingerprint = false;
    }
    if (visit_preview->step_tile(tree, Clock::now() + std::chrono::microseconds(200), true)) {
        visit.preview = std::move(visit_preview->preview).take_pixels();
        visit_preview.reset();
    }
}
bool atlas_start_failed{};

void prepare_atlas(oCWorld& world, Vec3 origin, Clock::time_point deadline) noexcept {
    if (atlas_start_failed) return;
    try {
        if (!prepare_world_map(world)) return;
        if (!atlas_bake) atlas_bake.emplace(world.bspTree, world_map_identity());
        atlas_bake->step(world.bspTree, origin, deadline);
    } catch (const std::exception& error) {
        log_line(error.what());
        if (atlas_bake) atlas_bake->fail(world_map_generation_failed);
        else {
            atlas_start_failed = true;
            set_world_map_progress(world_map_generation_failed);
        }
    }
}

std::optional<DecorationCapture> decoration_job;

void update_decoration_tiles(const zCBspTree& tree, Vec3 origin, double reach, Clock::time_point deadline) {
    if (Clock::now() >= deadline) return;
    const auto [first, last] = minimap::hud_tile_bounds(origin, reach);
    if (decoration_job) {
        const auto key = decoration_job->key;
        if (key.x < first.x || key.z < first.z || key.x > last.x || key.z > last.z ||
            !needs_union_hud_decorations(key)) decoration_job.reset();
    }
    if (!decoration_job) {
        std::optional<minimap::TileKey> best;
        double best_score{};
        for (int z = first.z; z <= last.z; ++z) {
            for (int x = first.x; x <= last.x; ++x) {
                const minimap::TileKey key{x, z};
                if (!needs_union_hud_decorations(key)) continue;
                const double score = minimap::hud_distance_to_tile(origin, key);
                if (!best || score < best_score) { best = key; best_score = score; }
            }
        }
        if (best) decoration_job.emplace(*best, minimap::hud_tile_region(*best));
    }
    if (decoration_job && decoration_job->step(tree, deadline)) {
        set_union_hud_decorations(decoration_job->key, std::move(decoration_job->pixels));
        decoration_job.reset();
    }
}

struct DetailCapture {
    minimap::TileKey key;
    InteriorTilePixels floor;
    std::optional<Capture> capture;
    HudTilePixels terrain;
    std::optional<DecorationCapture> decorations;
    TileModels floor_models;
    bool bsp_done{};

    explicit DetailCapture(minimap::TileKey key) : key(key) {
        const auto region = minimap::hud_tile_region(key);
        capture.emplace(Vec3{float(region.x), 0, float(region.z)}, Vec3{}, false, region.radius, true);
    }

    DetailCapture(minimap::TileKey key, InteriorTilePixels floor, const minimap::InteriorPlan& plan)
        : key(key), floor(std::move(floor)), capture(std::in_place, minimap::hud_tile_region(key), plan, true) {}

    bool needed() const noexcept {
        return floor ? needs_union_hud_floor_detail(key, floor) : needs_union_hud_detail(key);
    }

    bool step(const zCBspTree& tree, Clock::time_point deadline) {
        if (!bsp_done) {
            const auto* stop = capture->step_tile(tree, deadline);
            if (!stop) return false;
            if (std::string_view(stop) != "complete" || !capture->preview.coverage()) {
                if (floor) set_union_hud_floor_detail(key, floor, {});
                else set_union_hud_detail(key, {}, {});
                return true;
            }
            bsp_done = true;
        }
        if (Clock::now() >= deadline) return false;
        if (floor) {
            if (!floor_models.step(*capture, tree, deadline)) return false;
            auto pixels = std::make_shared<const std::vector<minimap::Texel>>(capture->preview.overlay_pixels());
            set_union_hud_floor_detail(key, floor, std::move(pixels));
        } else {
            if (!decorations) {
                terrain = std::make_shared<const std::vector<Rgb>>(std::move(capture->preview).take_pixels());
                capture.reset();
                decorations.emplace(key, minimap::hud_tile_region(key), true);
            }
            if (!decorations->step(tree, deadline)) return false;
            if (!decorations->complete) terrain.reset();
            set_union_hud_detail(key, std::move(terrain), std::move(decorations->pixels));
        }
        return true;
    }
};

std::optional<DetailCapture> detail_job;

void update_detail_tiles(const zCBspTree& tree, Vec3 origin, double reach, Clock::time_point deadline) {
    if (!reach) {
        detail_job.reset();
        return;
    }
    if (Clock::now() >= deadline) return;
    const auto [first, last] = minimap::hud_tile_bounds(origin, reach);
    if (detail_job) {
        const auto [x, z] = detail_job->key;
        if (x < first.x || x > last.x || z < first.z || z > last.z || !detail_job->needed())
            detail_job.reset();
    }
    if (!detail_job) {
        std::optional<minimap::TileKey> best;
        const InteriorTileEntry* best_floor = nullptr;
        double best_score{};
        for (int z = first.z; z <= last.z; ++z) {
            for (int x = first.x; x <= last.x; ++x) {
                const minimap::TileKey key{x, z};
                const double score = minimap::hud_distance_to_tile(origin, key);
                if (best && score >= best_score) continue;
                const auto floor = interior_cache.find(key);
                if (interior_job && floor != interior_cache.end() && needs_union_hud_floor_detail(key, floor->second.pixels) &&
                        floor->second.stamp.hash == interior_stamp(*interior_job->snapshot.plan, minimap::hud_tile_region(key)).hash) {
                    best_floor = &floor->second;
                } else if (needs_union_hud_detail(key)) {
                    best_floor = nullptr;
                } else continue;
                best = key;
                best_score = score;
            }
        }
        if (best_floor) detail_job.emplace(*best, best_floor->pixels, *interior_job->snapshot.plan);
        else if (best) detail_job.emplace(*best);
    }
    if (detail_job && detail_job->step(tree, deadline)) detail_job.reset();
}

void reset_tile_capture() noexcept {
    reset_world_map();
    world_interior_job.reset();
    reset_world_map_interiors();
    atlas_bake.reset();
    visit_preview.reset();
    atlas_start_failed = false;
    discard_atlas_disk_work();
    tile_job.reset();
    decoration_job.reset();
    detail_job.reset();
    world_textures = {};
    unavailable_textures.clear();
    world_token = leaf_token = 0;
    world_leaf_count = 0;
    world_locator.reset();
    last_disk_bounds.reset();
    tile_validation.reset();
    reset_interior_map();
    interior_job.reset();
    interior_cache.clear();
    shown_interior_layer = 0;
    discard_tile_disk_reads();
    remove_union_hud_probe();
}

std::uint64_t world_cache_key(const oCWorld& world) {
    TileFingerprint hash;
    const char* filename = world.worldFilename.ToChar();
    if (!filename || !*filename) filename = world.worldName.ToChar();
    std::string_view name = filename ? filename : "";
    const auto separator = name.find_last_of("/\\");
    hash.add_text(separator == std::string_view::npos ? name : name.substr(separator + 1));
    if (zoptions) {
        const auto mod = zoptions->ParmValue(zSTRING("GAME"));
        const auto* profile = mod.ToChar();
        hash.add_text<char>(profile ? profile : "");
    }
    hash.add(zFILE_VDFS::s_physical_first != 0);
    return hash.value;
}

void request_visible_disk_tiles(minimap::Vec3 origin, double radius) {
    const auto bounds = minimap::hud_tile_bounds(origin, radius);
    if (!last_disk_bounds || bounds.first != last_disk_bounds->first || bounds.last != last_disk_bounds->last) {
        std::vector<minimap::TileKey> keys;
        for (int z = bounds.first.z; z <= bounds.last.z; ++z) {
            for (int x = bounds.first.x; x <= bounds.last.x; ++x) {
                if (!has_union_hud_tile({x, z})) keys.push_back({x, z});
            }
        }
        if (!keys.empty()) request_disk_tiles(*world_locator, std::move(keys));
        last_disk_bounds = bounds;
    }
}

void apply_verified_disk_tiles(const TileValidation& validation, minimap::HudTileBounds capture_bounds) {
    unsigned hits{}, changed{};
    const auto& [first, last] = capture_bounds;
    for (const auto& candidate : validation.candidates) {
        const auto& tile = candidate.cached.tile;
        const auto [x, z] = tile.key;
        if (x < first.x || x > last.x || z < first.z || z > last.z) continue;
        if (candidate.cached.geometry != candidate.geometry.value) ++changed;
        else if (set_union_hud_tile(tile)) ++hits;
    }
    if (hits || changed) {
        char message[216];
        std::snprintf(message, sizeof(message),
            "union-hud: restored %u terrain tiles from disk (changed=%u, read=%.2fms, verify=%.2f/%.2fms work/elapsed, tick=%llu)",
            hits, changed, validation.read_ms, validation.verify_ms,
            std::chrono::duration<double, std::milli>(Clock::now() - validation.started).count(), GetTickCount64());
        log_line(message);
    }
}
}

void __cdecl begin_union_hud_load() noexcept {
    if (union_load_depth++ == 0) {
        remove_ram_overlay();
        update_union_hud_zoom_input(false);
        reset_tile_capture();
        log_line("union-hud: world load started");
    }
}

void __cdecl end_union_hud_load() noexcept {
    if (union_load_depth && --union_load_depth == 0) log_line("union-hud: world load finished");
}

void update_union_hud_probe() noexcept {
    const bool can_update = !union_load_depth && ogame && player && !ogame->inLoadSaveGame &&
        !ogame->inLevelChange && !ogame->load_screen && screen && zrenderer;
    auto* world = can_update ? ogame->GetGameWorld() : nullptr;
    const bool in_world = world && player->GetHomeWorld() == world;
    if (!in_world) {
        remove_ram_overlay();
        close_world_map();
        pause_world_map_autorun();
        update_union_hud_zoom_input(false);
        return;
    }
    const auto& tree = world->bspTree;
    if (!tree.leafList || tree.numLeafs <= 0) {
        close_world_map();
        pause_world_map_autorun();
        return;
    }
    const auto origin = copy_vector(player->GetPositionWorld());
    if (!std::isfinite(origin.x) || !std::isfinite(origin.y) || !std::isfinite(origin.z) ||
            std::abs(origin.x) > 1e8 || std::abs(origin.z) > 1e8) {
        close_world_map();
        pause_world_map_autorun();
        return;
    }
    const auto heading = copy_vector(player->GetAtVectorWorld());
    const auto world_id = reinterpret_cast<std::uintptr_t>(world);
    const auto leaves_id = reinterpret_cast<std::uintptr_t>(tree.leafList);
    if (world_id != world_token || leaves_id != leaf_token || tree.numLeafs != world_leaf_count) {
        reset_tile_capture();
        world_token = world_id;
        leaf_token = leaves_id;
        world_leaf_count = tree.numLeafs;
        exploration_world = world_map_identity_for(*world);
    }
    update_ram_overlay(world_textures.bytes);
    update_exploration(exploration_world, origin, !world_map_is_open() && !ogame->IsOnPause());

    try {
        const auto survey_budget = world_map_is_open() ? std::chrono::microseconds(1900) : std::chrono::microseconds(350);
        try {
            const auto interior_epoch = world_map_interior_epoch();
            update_world_map_interiors(*world, *player, origin, Clock::now() + survey_budget);
            if (world_map_interior_epoch() != interior_epoch) world_interior_job.reset();
        } catch (...) {
            reset_tile_capture();
            log_line("world-map: C++ error while surveying interior");
            return;
        }
        if (update_world_map(*world, origin, heading)) {
            update_union_hud_zoom_input(false);
            if (browsing_world()) return;
            const auto start = Clock::now();
            const bool surface = tree.bspTreeMode != zBSP_MODE_INDOOR;
            if (world_map_shows_interior())
                prepare_world_interior(tree, start + std::chrono::milliseconds(surface ? 2 : 4));
            if (surface) prepare_atlas(*world, origin, start + std::chrono::milliseconds(4));
            return;
        }
        if (!ogame->IsOnPause() && !renderer_surface_lost(*zrenderer)) prepare_visit_preview(tree, exploration_world);
    } catch (...) {
        close_world_map();
        pause_world_map_autorun();
        log_line("world-map: C++ error while updating map");
    }
    update_union_hud_zoom_input(true);
    const bool hud_visible = refresh_union_hud_presentation();
    if (ogame->IsOnPause()) return;
    constexpr auto atlas_background_budget = std::chrono::microseconds(650);
    const bool enclosed_world = tree.bspTreeMode == zBSP_MODE_INDOOR;
    if (!hud_visible) {
        if (!union_hud_enabled() && !enclosed_world && !renderer_surface_lost(*zrenderer))
            prepare_atlas(*world, origin, Clock::now() + atlas_background_budget);
        return;
    }

    const auto capture_start = Clock::now();
    const auto center = minimap::hud_tile_at(origin.x, origin.z);
    const auto deadline = capture_start + std::chrono::milliseconds(2);
    const auto radius = union_hud_capture_radius();
    bool scanning_interior{};
    try {
        const auto& plan = update_interior_map(*world, *player, origin, radius, capture_start + std::chrono::milliseconds(1));
        update_interior_tiles(plan, tree, origin, radius, capture_start + std::chrono::microseconds(1400));
        scanning_interior = plan.active;
    } catch (...) {
        reset_interior_map();
        interior_job.reset();
        interior_cache.clear();
        shown_interior_layer = 0;
        set_union_hud_interior(std::nullopt, true);
        log_line("union-hud: C++ error while building interior plan");
    }
    try {
        const double reach = (std::min)(radius + minimap::hud_tile_side,
            double(minimap::hud_tile_cache_radius * minimap::hud_tile_side));
        trim_union_hud_tiles(center, reach);
        const auto bounds = minimap::hud_tile_bounds(origin, reach);
        const auto [first, last] = bounds;
        if (has_union_hud_tile(center)) {
            try {
                const auto decoration_deadline = Clock::now() + std::chrono::microseconds(400);
                update_decoration_tiles(tree, origin, radius, (std::min)(deadline, decoration_deadline));
            } catch (...) {
                if (decoration_job) set_union_hud_decorations(decoration_job->key, {});
                decoration_job.reset();
                log_line("union-hud: C++ error while building decoration tile");
            }
        }
        if (!world_locator) world_locator = world_cache_key(*world);
        request_visible_disk_tiles(origin, radius);
        if (!tile_validation) {
            if (auto batch = take_disk_tiles(); batch && !batch->tiles.empty())
                tile_validation.emplace(std::move(*batch));
        }
        if (tile_validation) {
            // Share the usual 2 ms budget. Generate the first tile normally
            // while verification is pending, then favor the cached terrain.
            const auto start = Clock::now();
            const auto budget = std::chrono::microseconds(has_union_hud_tile(center) ? 1500 : 500);
            const auto validation_deadline = scanning_interior ?
                (std::min)(start + std::chrono::microseconds(300), deadline) : capture_start + budget;
            const bool ready = tile_validation->step(tree, validation_deadline);
            tile_validation->verify_ms += std::chrono::duration<double, std::milli>(Clock::now() - start).count();
            if (ready) {
                apply_verified_disk_tiles(*tile_validation, bounds);
                tile_validation.reset();
            }
        }
        try {
            const auto detail_deadline = Clock::now() + std::chrono::microseconds(500);
            update_detail_tiles(tree, origin, union_hud_detail_radius(), (std::min)(deadline, detail_deadline));
        } catch (...) {
            if (detail_job) {
                if (detail_job->floor) set_union_hud_floor_detail(detail_job->key, detail_job->floor, {});
                else set_union_hud_detail(detail_job->key, {}, {});
            }
            detail_job.reset();
            log_line("union-hud: C++ error while building detailed tile");
        }
        if (tile_job && (job_key.x < first.x || job_key.x > last.x ||
                job_key.z < first.z || job_key.z > last.z || has_union_hud_tile(job_key))) tile_job.reset();
        if (!tile_job) {
            std::optional<minimap::TileKey> best;
            double best_score{};
            for (int z = first.z; z <= last.z; ++z) {
                for (int x = first.x; x <= last.x; ++x) {
                    const minimap::TileKey key{x, z};
                    if (has_union_hud_tile(key)) continue;
                    const double score = minimap::hud_distance_to_tile(origin, key);
                    if (!best || score < best_score) { best = key; best_score = score; }
                }
            }
            if (best) {
                job_key = *best;
                const auto region = minimap::hud_tile_region(job_key);
                tile_job.emplace(Vec3{float(region.x), 0, float(region.z)}, Vec3{}, false, region.radius);
            }
        }
        if (tile_job) {
            auto& capture = *tile_job;
            if (const auto* stop = capture.step_tile(tree, deadline)) {
                const auto* filename = world->worldFilename.ToChar();
                if (!filename || !*filename) filename = world->worldName.ToChar();
                char message[384];
                std::snprintf(message, sizeof(message),
                    "union-hud: tile=%d,%d world=%.100s covered=%zu textured=%zu work=%u polygons=%u "
                     "texture_reads=%u unavailable=%u cutouts_without_engine_alpha=%u cached=%zu stop=%s",
                    job_key.x, job_key.z, filename ? filename : "(unnamed)", capture.preview.coverage(),
                    capture.preview.textured_coverage(), capture.work, capture.faces,
                     capture.reads, capture.unavailable, capture.cutouts_before_cache_in, world_textures.textures.size(), stop);
                const bool cacheable = !capture.missing_texture && std::string_view(stop) == "complete";
                const auto geometry = capture.geometry.value;
                HudTile tile{job_key, std::make_shared<const std::vector<Rgb>>(std::move(capture.preview).take_pixels())};
                set_union_hud_tile(tile);
                tile_job.reset();
                log_line(message);
                if (cacheable) save_disk_tile(*world_locator, {std::move(tile), geometry});
            }
        }
    } catch (...) {
        tile_job.reset();
        tile_validation.reset();
        log_line("union-hud: C++ error while building tile");
    }
    const double capture_ms = std::chrono::duration<double, std::milli>(Clock::now() - capture_start).count();
    redraw_union_hud(origin, heading, capture_ms, enclosed_world, exploration_world);
    if (!enclosed_world && union_hud_surface_ready() && has_union_hud_tile(center)) {
        // The small map gets its normal budget first. Disk work may still be
        // queued when there's no frame time left for engine geometry.
        const auto background_deadline = (std::min)(deadline, Clock::now() + atlas_background_budget);
        prepare_atlas(*world, origin, background_deadline);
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

} // namespace BETTERMAP_ENGINE_NAMESPACE
