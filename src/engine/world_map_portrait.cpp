#include <Windows.h>
#include <ZenGin/zGothicAPI.h>

#include "core/log.hpp"
#include "engine/renderer_surface.hpp"
#include "engine/world_map.hpp"
#include "engine/world_map_portrait.hpp"
#include "engine/world_texture.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <limits>
#include <map>
#include <memory>
#include <set>
#include <string_view>
#include <utility>
#include <vector>

namespace BETTERMAP_ENGINE_NAMESPACE {
namespace {
using minimap::MapVertex;
using minimap::Vec3;

constexpr int vertex_limit = 16000, face_limit = 20000;
constexpr int render_side = 2 * npc_portrait_size;
constexpr ULONGLONG portrait_interval = 85;
constexpr std::size_t portrait_limit = 8192;
struct Pixels {
    std::vector<std::uint32_t> argb;
    int first_column = npc_portrait_size, end_column{};
    std::uint64_t key{};
};
struct CreatureAppearance {
    int instance;
    std::uint64_t details;
    auto operator<=>(const CreatureAppearance&) const = default;
};
struct CreaturePortrait {
    std::string model_asset;
    std::weak_ptr<const Pixels> pixels;
    bool ambiguous{};
};
struct PortraitAppearance {
    std::uint64_t exact{};
    std::optional<CreatureAppearance> creature;
};
struct CachedPortrait {
    PortraitAppearance appearance;
    bool has_model{};
    std::shared_ptr<const Pixels> pixels;
};
std::map<MapNpcId, CachedPortrait> portraits;
std::map<std::uint64_t, std::weak_ptr<const Pixels>> shared_portraits;
std::set<std::uint64_t> unavailable_detached;
std::map<CreatureAppearance, CreaturePortrait> creature_portraits;
std::set<std::pair<int, std::string_view>> logged_portrait_status;
std::set<MapNpcId> pending;
ULONGLONG next_portrait{};
std::shared_ptr<const Pixels> uploaded_pixels;
zCTexture* uploaded_texture{};
ULONGLONG next_upload{};

zCModel* npc_model(oCNpc& npc) {
    auto* visual = npc.GetVisual();
    return visual && visual->_GetClassDef() == zCModel::classDef ? static_cast<zCModel*>(visual) : nullptr;
}

const zSTRING* model_asset(const zCModel* model) {
    if (!model || model->modelProtoList.GetNum() <= 0 || !model->modelProtoList[0]) return nullptr;
    const auto& asset = model->modelProtoList[0]->GetModelProtoFileName();
    return asset.Length() > 0 ? &asset : nullptr;
}

PortraitAppearance inspect_appearance(oCNpc& npc, const zCModel* model, MapNpcId id) {
    std::uint64_t hash = 14695981039346656037ull;
    const auto add = [&](const void* data, std::size_t count) {
        const auto* bytes = static_cast<const unsigned char*>(data);
        for (std::size_t i = 0; i < count; ++i) hash = (hash ^ bytes[i]) * 1099511628211ull;
        hash *= 1099511628211ull;
    };
    const auto name = [&](const zSTRING& value) {
        if (value.Length() > 0) add(value.ToChar(), value.Length());
        else add(nullptr, 0);
    };
    name(npc.body_visualName);
    name(npc.head_visualName);
    const auto* armor = npc.GetEquippedArmor();
    if (armor) name(armor->visual_change);
    const bool human = npc.IsHuman() != 0;
    const int variants[]{npc.body_TexVarNr, npc.body_TexColorNr, npc.head_TexVarNr, npc.teeth_TexVarNr,
        armor ? armor->visual_skin : 0, human};
    add(variants, sizeof(variants));
    const auto scale_factor = [](float value) { return std::isfinite(value) && value > 0 ? value : 1.f; };
    const float scale[]{scale_factor(npc.model_scale[0]), scale_factor(npc.model_scale[1]),
        scale_factor(npc.model_scale[2]), npc.model_fatness};
    add(scale, sizeof(scale));
    PortraitAppearance appearance;
    if (!human && id.instance >= 0) appearance.creature = CreatureAppearance{id.instance, hash};
    if (npc.mds_name.Length() > 0) {
        name(npc.mds_name);
    } else if (model) {
        // A visual with no saved asset name must not alias an unrelated NPC.
        add(&id.instance, sizeof(id.instance));
        if (const auto* asset = model_asset(model)) name(*asset);
        else add(&id.token, sizeof(id.token));
    } else {
        return appearance;
    }
    appearance.exact = hash;
    return appearance;
}

void log_portrait_status(MapNpcId id, oCNpc& source, const char* status) {
    if (logged_portrait_status.size() >= 128 || !logged_portrait_status.emplace(id.instance, status).second) return;
    const auto name = source.GetName(0);
    const char* asset = source.mds_name.Length() > 0 ? source.mds_name.ToChar() : "-";
    const char* body = source.body_visualName.Length() > 0 ? source.body_visualName.ToChar() : "-";
    const char* head = source.head_visualName.Length() > 0 ? source.head_visualName.ToChar() : "-";
    char message[300];
    std::snprintf(message, sizeof(message), "world-map: portrait instance=%d name=%.48s model=%.40s body=%.40s head=%.40s: %s",
        id.instance, name.Length() > 0 ? name.ToChar() : "-", asset, body, head, status);
    log_line(message);
}

struct ReleaseVisual {
    void operator()(zCVisual* visual) const noexcept { visual->Release(); }
};
using DetachedModel = std::unique_ptr<zCModel, ReleaseVisual>;

struct ReleasePrototype {
    void operator()(zCModelPrototype* prototype) const noexcept { prototype->Release(); }
};

bool has_compiled_visual(const zSTRING& source, std::string_view extension) {
    const auto vdfs = GetModuleHandleW(L"Vdfs32g.dll");
    if (!vdfs || source.Length() <= 0) return false;
    using Exists = int (__cdecl*)(const char*, int);
    const auto exists = reinterpret_cast<Exists>(GetProcAddress(vdfs, "vdf_fexists"));
    if (!exists) return false;
    std::string name(source.ToChar());
    const auto separator = name.find_last_of("/\\");
    if (separator != std::string::npos) name.erase(0, separator + 1);
    const auto dot = name.find_last_of('.');
    if (dot != std::string::npos) name.resize(dot);
    name.append(extension);
    for (auto& ch : name) if (ch >= 'a' && ch <= 'z') ch = char(ch - 'a' + 'A');
    constexpr int virtual_files = 1, physical_files = 2;
    return exists(name.c_str(), virtual_files | physical_files) > 0;
}

DetachedModel load_detached_npc_model(oCNpc& npc, const char*& failure) {
    const auto* armor = npc.GetEquippedArmor();
    const auto& body = armor && armor->visual_change.Length() > 0 ? armor->visual_change : npc.body_visualName;
#ifdef __G1
    // Classic ships model scripts alongside compiled skeletons, not MSB files.
    if (!has_compiled_visual(npc.mds_name, ".MDS") || !has_compiled_visual(npc.mds_name, ".MDH")) {
        failure = "model script or compiled skeleton (.MDS/.MDH) unavailable";
        return {};
    }
#else
    if (!has_compiled_visual(npc.mds_name, ".MSB")) {
        failure = "compiled model script (.MSB) unavailable";
        return {};
    }
#endif
    if (body.Length() > 0 && !has_compiled_visual(body, ".MDM")) {
        failure = "compiled body or armor (.MDM) unavailable";
        return {};
    }
    if (npc.head_visualName.Length() > 0 && !has_compiled_visual(npc.head_visualName, ".MMB")) {
        failure = "compiled head (.MMB) unavailable";
        return {};
    }
    std::string model_name(npc.mds_name.ToChar());
    const auto separator = model_name.find_last_of("/\\");
    const auto extension = model_name.find_last_of('.');
    if (extension == std::string::npos || (separator != std::string::npos && extension < separator)) {
        model_name += ".MDS";
    } else if (_stricmp(model_name.c_str() + extension, ".MSB") == 0) {
        model_name.replace(extension, std::string::npos, ".MDS");
    }

    // Follow zCModel::LoadVisualVirtual directly. It loads a prototype and
    // transfers the acquired reference to a new zCModel without a world vob.
    std::unique_ptr<zCModelPrototype, ReleasePrototype> prototype(
        zCModelPrototype::Load(zSTRING(model_name.c_str()), nullptr));
    if (!prototype) {
        failure = "ZenGin could not load the compiled model prototype";
        return {};
    }
    DetachedModel visual(new zCModel(prototype.get()));
    prototype.release();
    auto& model = *visual;

    if (body.Length() > 0) {
        model.RemoveMeshLibAll();
        if (!model.ApplyMeshLib(body)) {
            failure = "could not apply body or armor";
            return {};
        }
        zSTRING body_channel("BODY"), armor_channel("ARMOR");
        model.SetMeshLibTexture(body, 0, npc.body_TexVarNr, &body_channel);
        model.SetMeshLibTexture(body, 1, npc.body_TexColorNr, &body_channel);
        model.SetMeshLibTexture(body, 0, armor ? armor->visual_skin : 0, &armor_channel);
    }
    if (npc.head_visualName.Length() > 0) {
        auto* node = model.SearchNode(zSTRING("BIP01 HEAD"));
        std::unique_ptr<zCMorphMesh, ReleaseVisual> head(node ? zCMorphMesh::Load(npc.head_visualName) : nullptr);
        if (!head) {
            failure = "could not attach head";
            return {};
        }
        model.SetNodeVisual(node, head.get(), 0);
        zSTRING head_channel("HEAD"), teeth_channel("TEETH");
        head->SetTextureVar(0, npc.head_TexVarNr, &head_channel);
        head->SetTextureVar(1, npc.body_TexColorNr, &head_channel);
        head->SetTextureVar(0, npc.teeth_TexVarNr, &teeth_channel);
    }
    return visual;
}

const zCTexture* portrait_texture(zCTexture* texture, const zCModelTexAniState* state) {
    if (!texture) return nullptr;
    if (state && state->nodeTexList) {
        const int slots = (std::min)(state->numNodeTex, int(zCModelTexAniState::zMDL_MAX_TEX));
        for (int slot = 0; slot < slots; ++slot) {
            if (state->nodeTexList[slot] != texture) continue;
            // Model variants use two channels. Resolve the frames locally,
            // leaving the shared material and texture animation state alone.
            const auto* frame = texture;
            for (int channel = 0; channel < zCModelTexAniState::zMDL_MAX_ANI_CHANNELS; ++channel) {
                const int requested = state->actAniFrames[channel][slot];
                const int count = frame->numAniFrames[channel];
                if (requested <= 0 || count <= 0) continue;
                for (int i = 0, steps = (std::min)(requested, count - 1); i < steps; ++i) {
                    if (!frame->nextAni[channel]) break;
                    frame = frame->nextAni[channel];
                }
            }
            return frame;
        }
    }
    return texture;
}

std::vector<zVEC3> skin_positions(const zCMeshSoftSkin& skin, std::span<const zMAT4> bones) {
    const auto* stream = skin.vertWeightStream;
    const int count = skin.posList.GetNum();
    if (!stream || count <= 0 || count > vertex_limit) return {};
    std::vector<zVEC3> positions;
    positions.reserve(count);
    // The pinned ZenGin ABI stores a count per vertex followed by packed
    // zTWeightEntry records. Read without touching the model's shared iterator.
    static_assert(sizeof(zCMeshSoftSkin::zTWeightEntry) == 17);
    for (int i = 0; i < count; ++i) {
        int weights;
        std::memcpy(&weights, stream, sizeof(weights));
        stream += sizeof(weights);
        if (weights < 1 || weights > int(bones.size())) return {};
        zVEC3 position(0, 0, 0);
        for (int w = 0; w < weights; ++w, stream += sizeof(zCMeshSoftSkin::zTWeightEntry)) {
            float values[4]; // weight, then bone-local XYZ
            std::memcpy(values, stream, sizeof(values));
            const auto bone = stream[sizeof(values)];
            if (bone >= bones.size() || !std::isfinite(values[0])) return {};
            const auto transformed = bones[bone] * zVEC3(values[1], values[2], values[3]);
            position += transformed * values[0];
        }
        positions.push_back(position);
    }
    return positions;
}

#ifdef __G1
// Classic has sparse colour variants. Some missing faces are solid red
// placeholders, not missing files. Keep the face index when changing colour.
minimap::Texture classic_face(int variant, int color) {
    if (variant < 0 || color < 0) return {};
    const auto load = [variant](int skin) {
        auto texture = read_compiled_world_texture("HUM_HEAD_V" + std::to_string(variant) +
            "_C" + std::to_string(skin) + "-C.TEX", nullptr, true);
        if (texture.empty()) return texture;
        for (int y = 0; y < 4; ++y)
            for (int x = 0; x < 4; ++x)
                if (texture.sample_repeat((x + .5) / 4, (y + .5) / 4).color != minimap::Rgb{255, 0, 0})
                    return texture;
        return minimap::Texture{};
    };
    auto texture = load(color);
    if (texture.empty() && color != 1) texture = load(1);
    return texture;
}
#endif

struct Portrait {
    struct Face {
        std::array<MapVertex, 3> points;
        minimap::Rgb color;
        const minimap::Texture* texture;
    };
    std::vector<Face> faces;
    std::map<const zCTexture*, minimap::Texture> textures;
#ifdef __G1
    int face_variant{-1}, face_color{-1};
    std::optional<minimap::Texture> face_texture;
#endif
    float left = (std::numeric_limits<float>::max)(), right = -left, bottom = left, top = -left;

    const minimap::Texture* texture_for(const zCMaterial* material, const zCModelTexAniState* state) {
#ifdef __G1
        // Use the NPC's saved pair directly. Traversing the shared texture
        // animation chains can select a different face on the same head mesh.
        if (face_variant >= 0 && material && material->texture &&
                compiled_world_texture_name(*material->texture).starts_with("HUM_HEAD_V")) {
            if (!face_texture) face_texture = classic_face(face_variant, face_color);
            if (!face_texture->empty()) return &*face_texture;
        }
#endif
        const auto* texture = material ? portrait_texture(material->texture, state) : nullptr;
        if (!texture) return nullptr;
        auto entry = textures.find(texture);
        if (entry == textures.end()) {
            if (textures.size() >= 32) return nullptr;
            auto decoded = read_compiled_world_texture(compiled_world_texture_name(*texture), nullptr, true);
            entry = textures.emplace(texture, std::move(decoded)).first;
        }
        return entry->second.empty() ? nullptr : &entry->second;
    }

    void add(const std::array<MapVertex, 3>& points, minimap::Rgb color, const minimap::Texture* texture) {
        for (const auto& [p, uv] : points)
            if (!std::isfinite(p.x) || !std::isfinite(p.y) || !std::isfinite(p.z)) return;
        for (const auto& [p, uv] : points) {
            left = (std::min)(left, p.x);
            right = (std::max)(right, p.x);
            bottom = (std::min)(bottom, p.z);
            top = (std::max)(top, p.z);
        }
        faces.push_back({points, color, texture});
    }

    void add_mesh(const zCProgMeshProto& mesh, std::span<const zVEC3> positions, const zMAT4* transform,
            const zCModelTexAniState* state, Vec3 scale) {
        if (!mesh.subMeshList || positions.empty() || positions.size() > vertex_limit) return;
        for (int i = 0; i < mesh.numSubMeshes && faces.size() < face_limit; ++i) {
            const auto& part = mesh.subMeshList[i];
            if (!part.triList.GetArray() || !part.wedgeList.GetArray()) continue;
            const auto* texture = texture_for(part.material, state);
            const auto color = part.material ?
                minimap::Rgb{part.material->color.r, part.material->color.g, part.material->color.b} :
                minimap::Rgb{178, 160, 128};
            const int count = (std::min)(part.triList.GetNum(), face_limit);
            for (int j = 0; j < count && faces.size() < face_limit; ++j) {
                std::array<MapVertex, 3> points;
                bool valid = true;
                for (int k = 0; k < 3; ++k) {
                    const auto index = part.triList[j].wedge[k];
                    if (index >= part.wedgeList.GetNum()) { valid = false; break; }
                    const auto& wedge = part.wedgeList[index];
                    if (wedge.position >= positions.size()) { valid = false; break; }
                    const auto point = transform ? *transform * positions[wedge.position] : positions[wedge.position];
                    // Preview looks down +Y. See the model from its local +Z,
                    // with +Y up and the character's right on our left.
                    points[k] = {{-point[0] * scale.x, point[2] * scale.z, point[1] * scale.y},
                        {wedge.texUV[0], wedge.texUV[1]}};
                }
                if (valid) add(points, color, texture);
            }
        }
    }

    Pixels rasterize() const {
        if (faces.empty()) return {};
        const double height = top - bottom, width = right - left;
        if (height <= 0 || width <= 0) return {};
        const minimap::Region region{
            (left + right) * 0.5, (bottom + top) * 0.5, (std::max)(height, width) * 0.55};
        minimap::Preview preview(region, render_side);
        for (const auto& [points, color, texture] : faces)
            preview.add_surface(points[0], points[1], points[2], color, texture, texture && texture->has_transparency());
        if (!preview.coverage()) return {};
        const auto samples = preview.overlay_pixels();
        Pixels pixels{std::vector<std::uint32_t>(npc_portrait_size * npc_portrait_size)};
        for (int y = 0; y < npc_portrait_size; ++y) {
            for (int x = 0; x < npc_portrait_size; ++x) {
                unsigned hits{}, red{}, green{}, blue{};
                for (int dy = 0; dy < 2; ++dy) {
                    for (int dx = 0; dx < 2; ++dx) {
                        const auto& [color, alpha] = samples[(2 * y + dy) * render_side + 2 * x + dx];
                        if (!alpha) continue;
                        ++hits;
                        red += color.r;
                        green += color.g;
                        blue += color.b;
                    }
                }
                if (!hits) continue;
                pixels.first_column = (std::min)(pixels.first_column, x);
                pixels.end_column = (std::max)(pixels.end_column, x + 1);
                pixels.argb[y * npc_portrait_size + x] = ((hits * 255 / 4) << 24) |
                    ((red / hits) << 16) | ((green / hits) << 8) | (blue / hits);
            }
        }
        return pixels;
    }
};

const zCModelTexAniState* skin_texture_state(const zCModel& model, const zCMeshSoftSkin& skin) {
    for (int i = model.meshLibList.GetNum() - 1; i >= 0; --i) {
        const auto* entry = model.meshLibList[i];
        if (!entry || !entry->meshLib) continue;
        const auto& skins = entry->meshLib->meshSoftSkinList;
        for (int j = 0; j < skins.GetNum(); ++j)
            if (skins[j] == &skin) return &entry->texAniState;
    }
    return nullptr;
}

const zCModelAni* standing_animation(const zCModel& model) {
    if (model.modelProtoList.GetNum() <= 0 || !model.modelProtoList[0]) return nullptr;
    for (const char* name : {"S_STAND", "S_IDLE", "S_RUN"}) {
        const auto* ani = model.modelProtoList[0]->SearchAni(zSTRING(name));
        if (ani && ani->aniType == zMDL_ANI_TYPE_NORMAL && ani->numFrames > 0 && ani->numNodes > 0 &&
                ani->aniSampleMatrix && ani->nodeIndexList.GetNum() == ani->numNodes) return ani;
    }
    return nullptr;
}

std::vector<zMAT4> standing_bones(const zCModel& model) {
    const auto& nodes = model.nodeList;
    const int count = nodes.GetNum();
    if (count <= 0 || count > 256) return {};
    std::vector<zMAT4> bones;
    bones.reserve(count);
    for (int i = 0; i < count; ++i) {
        const auto* node = nodes[i];
        if (!node || !node->protoNode) return {};
        bones.push_back(node->protoNode->trafo);
    }
    if (const auto* idle = standing_animation(model)) {
        // Decode frame zero without starting an animation or firing its events.
        for (int i = 0; i < idle->numNodes; ++i) {
            const int index = idle->nodeIndexList[i];
            if (index < 0 || index >= count) continue;
            idle->GetQuat(0, i).QuatToMatrix4(bones[index]);
            const auto& sample = idle->aniSampleMatrix[i];
            const auto decode = [&](int axis) { return sample.position[axis] * idle->samplePosScaler + idle->samplePosRangeMin; };
            bones[index].SetTranslation(zVEC3(decode(0), decode(1), decode(2)));
        }
    }
    for (int i = 0; i < count; ++i) {
        const auto* parent = nodes[i]->parentNode;
        if (!parent) continue;
        const auto* first = nodes.GetArray();
        const auto* found = std::find(first, first + i, parent);
        if (found == first + i) return {};
        bones[i] = bones[found - first] * bones[i];
    }
    return bones;
}

Pixels render_portrait(oCNpc& npc, const char*& failure) {
    auto* loaded = npc_model(npc);
    auto detached = loaded ? DetachedModel{} : load_detached_npc_model(npc, failure);
    const auto* model = loaded ? loaded : detached.get();
    if (!model) return {};
    const auto bones = standing_bones(*model);
    if (bones.empty()) {
        failure = "unsupported skeleton";
        return {};
    }

    const auto unit_scale = [](float scale) { return std::isfinite(scale) && scale > 0 ? scale : 1.f; };
    const Vec3 scale{unit_scale(npc.model_scale[0]), unit_scale(npc.model_scale[1]), unit_scale(npc.model_scale[2])};
    Portrait portrait;
#ifdef __G1
    portrait.face_variant = npc.head_TexVarNr;
    portrait.face_color = npc.body_TexColorNr;
#endif
    for (int i = 0; i < model->nodeList.GetNum(); ++i) {
        const auto* node = model->nodeList[i];
        const auto& transform = bones[i];
        const auto* node_visual = node->nodeVisual;
        if (!node_visual) continue;
        const zCProgMeshProto* mesh{};
        const zVEC3* positions{};
        const auto* texture_state = &node->texAniState;
        if (node_visual->_GetClassDef() == zCProgMeshProto::classDef) {
            mesh = static_cast<const zCProgMeshProto*>(node_visual);
            positions = mesh->posList.GetArray();
        } else if (node_visual->_GetClassDef() == zCMorphMesh::classDef) {
            const auto* morph = static_cast<const zCMorphMesh*>(node_visual);
            const auto* proto = morph->morphProto;
            if (proto) {
                mesh = proto->morphRefMesh;
                positions = proto->morphRefMeshVertPos;
                texture_state = &morph->texAniState;
            }
        }
        if (mesh && positions && mesh->posList.GetNum() > 0)
            portrait.add_mesh(*mesh, {positions, std::size_t(mesh->posList.GetNum())}, &transform, texture_state, scale);
    }
    for (int i = 0; i < model->meshSoftSkinList.GetNum(); ++i) {
        const auto* skin = model->meshSoftSkinList[i];
        if (!skin) continue;
        const auto positions = skin_positions(*skin, bones);
        if (positions.empty()) {
            failure = "unsupported skin weights";
            return {};
        }
        portrait.add_mesh(*skin, positions, nullptr, skin_texture_state(*model, *skin), scale);
    }
    auto pixels = portrait.rasterize();
    if (pixels.argb.empty()) failure = "no renderable portrait geometry";
    return pixels;
}

oCNpc* find_portrait_npc(oCWorld& world, MapNpcId id) {
    const auto matches = [&](oCNpc* npc) {
        return npc && reinterpret_cast<std::uintptr_t>(npc) == id.token && npc->GetInstance() == id.instance &&
            (!npc->GetHomeWorld() || npc->GetHomeWorld() == &world);
    };
    if (const auto* list = world.voblist_npcs) {
        for (auto* entry = list->next; entry; entry = entry->next)
            if (matches(entry->data)) return entry->data;
    }
    if (rtnMan && rtnMan->world == &world) {
        for (auto* entry = rtnMan->rtnList.next; entry; entry = entry->next)
            if (entry->data && matches(entry->data->npc)) return entry->data->npc;
    }
    if (const auto* manager = ogame->GetSpawnManager()) {
        for (int i = 0; i < manager->spawnList.GetNumInList(); ++i) {
            const auto* node = manager->spawnList[i];
            if (node && matches(node->npc)) return node->npc;
        }
    }
    return nullptr;
}

std::shared_ptr<const Pixels> exact_portrait(std::uint64_t appearance) noexcept {
    const auto found = shared_portraits.find(appearance);
    return found == shared_portraits.end() ? nullptr : found->second.lock();
}

void remember_creature_portrait(const CachedPortrait& portrait, const zCModel* model, MapNpcId id, oCNpc& npc) {
    const auto* asset = model_asset(model);
    if (!asset || !portrait.appearance.creature || !portrait.pixels) return;
    const auto key = *portrait.appearance.creature;
    if (creature_portraits.size() >= portrait_limit && !creature_portraits.contains(key)) return;
    auto [found, added] = creature_portraits.try_emplace(key, CreaturePortrait{asset->ToChar(), {}, false});
    auto& candidate = found->second;
    // Two models on the same script instance mean the saved data does not
    // distinguish those variants. Only exact portraits are reliable then.
    if (!added && _stricmp(candidate.model_asset.c_str(), asset->ToChar()) != 0) {
        candidate.ambiguous = true;
        candidate.pixels.reset();
        log_portrait_status(id, npc, "multiple models share this creature appearance; inferred portrait disabled");
    }
    if (!candidate.ambiguous) candidate.pixels = portrait.pixels;
}

std::shared_ptr<const Pixels> portrait_pixels(MapNpcId id) noexcept {
    const auto found = portraits.find(id);
    if (found == portraits.end()) return {};
    const auto& portrait = found->second;
    if (portrait.pixels) return portrait.pixels;
    if (portrait.appearance.exact) return exact_portrait(portrait.appearance.exact);
    if (!portrait.appearance.creature) return {};
    const auto inferred = creature_portraits.find(*portrait.appearance.creature);
    return inferred != creature_portraits.end() && !inferred->second.ambiguous ? inferred->second.pixels.lock() : nullptr;
}
}

void observe_map_npc_portrait(oCNpc& npc, MapNpcId id) {
    const auto* model = npc_model(npc);
    const auto old = portraits.find(id);
    if (!model && old != portraits.end() && old->second.pixels) {
        // Deactivation can drop the visual and the equipped slot together.
        // Keep the last known appearance until the NPC can show a new one.
        return;
    }
    if (old == portraits.end() && portraits.size() >= portrait_limit) return;
    const auto appearance = inspect_appearance(npc, model, id);
    auto [entry, added] = portraits.try_emplace(id);
    auto& portrait = entry->second;
    const bool became_available = model && !portrait.has_model;
    if (!appearance.exact) {
        pending.erase(id);
        if (added || portrait.appearance.exact) log_portrait_status(id, npc, "no model asset before activation");
    } else if (added || portrait.appearance.exact != appearance.exact ||
            (became_available && (appearance.creature || !portrait.pixels))) {
        pending.insert(id);
    }
    portrait.appearance = appearance;
    portrait.has_model = model != nullptr;
}

void prepare_map_npc_portrait(oCWorld& world, std::optional<MapNpcId> preferred) {
    const auto now = GetTickCount64();
    if (pending.empty() || now < next_portrait) return;
    auto job = preferred ? pending.find(*preferred) : pending.end();
    if (job == pending.end()) job = pending.begin();
    const auto id = *job;
    pending.erase(job);
    if (!find_map_npc(id)) {
        portraits.at(id).appearance.exact = 0;
        return;
    }
    if (auto* npc = find_portrait_npc(world, id)) {
        auto& portrait = portraits.at(id);
        const auto* model = npc_model(*npc);
        portrait.appearance = inspect_appearance(*npc, model, id);
        portrait.has_model = model != nullptr;
        if (!portrait.appearance.exact) {
            log_portrait_status(id, *npc, "no model asset before activation");
            return;
        }
        portrait.pixels = exact_portrait(portrait.appearance.exact);
        if (!portrait.pixels) {
            if (!model && unavailable_detached.contains(portrait.appearance.exact)) return;
            const char* failure = "model unavailable";
            auto pixels = render_portrait(*npc, failure);
            next_portrait = GetTickCount64() + portrait_interval;
            if (pixels.argb.empty()) {
                if (!model && unavailable_detached.size() < portrait_limit)
                    unavailable_detached.insert(portrait.appearance.exact);
                log_portrait_status(id, *npc, failure);
                return;
            }
            pixels.key = cache_portrait(pixels.argb);
            portrait.pixels = std::make_shared<const Pixels>(std::move(pixels));
            if (shared_portraits.size() >= portrait_limit)
                std::erase_if(shared_portraits, [](const auto& entry) { return entry.second.expired(); });
            shared_portraits[portrait.appearance.exact] = portrait.pixels;
            if (!model && portrait.appearance.creature)
                log_portrait_status(id, *npc, "portrait prepared from compiled assets before activation");
        }
        remember_creature_portrait(portrait, model, id, *npc);
    } else {
        portraits.at(id).appearance.exact = 0;
    }
}

std::uint64_t map_npc_portrait_key(MapNpcId id) noexcept {
    const auto pixels = portrait_pixels(id);
    return pixels ? pixels->key : 0;
}

static std::optional<NpcPortraitTexture> uploaded_portrait() noexcept {
    if (!uploaded_texture || !uploaded_pixels) return {};
    constexpr double side = npc_portrait_size;
    return NpcPortraitTexture{uploaded_texture, {uploaded_pixels->first_column / side, 0,
        uploaded_pixels->end_column / side, 1}};
}

std::optional<NpcPortraitTexture> map_npc_portrait_texture(MapNpcId id) noexcept {
    return portrait_pixels(id) == uploaded_pixels ? uploaded_portrait() : std::nullopt;
}

std::optional<NpcPortraitTexture> saved_portrait_texture(std::uint64_t key) noexcept {
    return key && uploaded_pixels && uploaded_pixels->key == key ? uploaded_portrait() : std::nullopt;
}

static void upload_pixels(const std::shared_ptr<const Pixels>& pixels) {
    const auto now = GetTickCount64();
    if (!pixels || pixels == uploaded_pixels || now < next_upload || renderer_surface_lost(*zrenderer)) return;
    // The uploader consumes the reusable texture if locking or uploading fails.
    auto* reusable = std::exchange(uploaded_texture, nullptr);
    if (auto* texture = upload_world_map_argb(pixels->argb, npc_portrait_size, reusable)) {
        uploaded_texture = texture;
        uploaded_pixels = pixels;
    } else {
        release_map_npc_portrait_texture();
        next_upload = now + 500;
    }
}

void upload_map_npc_portrait(MapNpcId id) { upload_pixels(portrait_pixels(id)); }

void upload_saved_portrait(std::uint64_t key) {
    if (!key || saved_portrait_texture(key) || GetTickCount64() < next_upload || renderer_surface_lost(*zrenderer)) return;
    Pixels pixels{read_cached_portrait(key)};
    if (pixels.argb.empty()) {
        next_upload = GetTickCount64() + 500;
        return;
    }
    pixels.key = key;
    for (std::size_t i = 0; i < pixels.argb.size(); ++i) {
        if (!(pixels.argb[i] >> 24)) continue;
        const int x = int(i % npc_portrait_size);
        pixels.first_column = (std::min)(pixels.first_column, x);
        pixels.end_column = (std::max)(pixels.end_column, x + 1);
    }
    if (pixels.end_column > pixels.first_column)
        upload_pixels(std::make_shared<const Pixels>(std::move(pixels)));
}

void release_map_npc_portrait_texture() noexcept {
    if (uploaded_texture) uploaded_texture->Release();
    uploaded_texture = nullptr;
    uploaded_pixels.reset();
    next_upload = 0;
}

void reset_map_npc_portraits() noexcept {
    release_map_npc_portrait_texture();
    pending.clear();
    portraits.clear();
    shared_portraits.clear();
    unavailable_detached.clear();
    creature_portraits.clear();
    logged_portrait_status.clear();
    next_portrait = 0;
}
}
