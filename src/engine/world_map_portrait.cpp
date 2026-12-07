#include <Windows.h>
#include <ZenGin/zGothicAPI.h>

#include "engine/world_map.hpp"
#include "engine/world_map_portrait.hpp"
#include "engine/world_texture.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <limits>
#include <map>
#include <memory>
#include <set>
#include <string_view>
#include <utility>
#include <vector>

namespace Gothic_II_Addon {
namespace {
using minimap::MapVertex;
using minimap::Vec3;

constexpr int vertex_limit = 16000, face_limit = 20000;
constexpr int portrait_side = 64, render_side = 2 * portrait_side;
constexpr ULONGLONG portrait_interval = 85;
constexpr std::size_t portrait_limit = 8192; // At most 128 MiB of unique CPU pixels per world.
using Pixels = std::vector<std::uint32_t>;
struct CachedPortrait {
    std::uint64_t appearance{};
    bool has_model{};
    std::shared_ptr<const Pixels> pixels;
};
std::map<MapNpcId, CachedPortrait> portraits;
std::map<std::uint64_t, std::weak_ptr<const Pixels>> shared_portraits;
std::set<MapNpcId> pending;
ULONGLONG next_portrait{};
std::shared_ptr<const Pixels> uploaded_pixels;
zCTexture* uploaded_texture{};
ULONGLONG next_upload{};

zCModel* npc_model(oCNpc& npc) {
    auto* visual = npc.GetVisual();
    return visual && visual->_GetClassDef() == zCModel::classDef ? static_cast<zCModel*>(visual) : nullptr;
}

std::uint64_t appearance_signature(oCNpc& npc, const zCModel* model) {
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
    name(npc.mds_name);
    name(npc.body_visualName);
    name(npc.head_visualName);
    const auto* armor = npc.GetEquippedArmor();
    if (armor) name(armor->visual_change);
    const int variants[]{npc.body_TexVarNr, npc.body_TexColorNr, npc.head_TexVarNr, npc.teeth_TexVarNr,
        armor ? armor->visual_skin : 0, npc.IsHuman()};
    add(variants, sizeof(variants));
    const float scale[]{npc.model_scale[0], npc.model_scale[1], npc.model_scale[2], npc.model_fatness};
    add(scale, sizeof(scale));
    if (npc.mds_name.Length() == 0 && model) {
        // A custom visual may have no durable MDS descriptor on its NPC.
        // Keep it independent of other NPCs and track its attached asset name.
        const int instance = npc.GetInstance();
        add(&instance, sizeof(instance));
        if (model->modelProtoList.GetNum() > 0 && model->modelProtoList[0])
            name(model->modelProtoList[0]->GetModelProtoFileName());
    }
    return hash;
}

struct ReleaseVisual {
    void operator()(zCVisual* visual) const noexcept { visual->Release(); }
};
using DetachedVisual = std::unique_ptr<zCVisual, ReleaseVisual>;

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

DetachedVisual load_detached_npc_model(oCNpc& npc) {
    const auto* armor = npc.GetEquippedArmor();
    const auto& body = armor && armor->visual_change.Length() > 0 ? armor->visual_change : npc.body_visualName;
    // Only use compiled assets here: a normal game load can still supply a
    // custom visual later without asking the map to compile its source files.
    if (!has_compiled_visual(npc.mds_name, ".MSB") ||
            (body.Length() > 0 && !has_compiled_visual(body, ".MDM")) ||
            (npc.head_visualName.Length() > 0 && !has_compiled_visual(npc.head_visualName, ".MMB"))) return {};
    std::string model_name(npc.mds_name.ToChar());
    if (model_name.find('.') == std::string::npos) model_name += ".MDS";
    DetachedVisual visual(zCVisual::LoadVisual(zSTRING(model_name.c_str())));
    if (!visual || visual->_GetClassDef() != zCModel::classDef) return {};
    auto& model = *static_cast<zCModel*>(visual.get());

    if (body.Length() > 0) {
        model.RemoveMeshLibAll();
        if (!model.ApplyMeshLib(body)) return {};
        zSTRING body_channel("BODY"), armor_channel("ARMOR");
        model.SetMeshLibTexture(body, 0, npc.body_TexVarNr, &body_channel);
        model.SetMeshLibTexture(body, 1, npc.body_TexColorNr, &body_channel);
        model.SetMeshLibTexture(body, 0, armor ? armor->visual_skin : 0, &armor_channel);
    }
    if (npc.head_visualName.Length() > 0) {
        auto* node = model.SearchNode(zSTRING("BIP01 HEAD"));
        std::unique_ptr<zCMorphMesh, ReleaseVisual> head(node ? zCMorphMesh::Load(npc.head_visualName) : nullptr);
        if (!head) return {};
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

struct Portrait {
    struct Face {
        std::array<MapVertex, 3> points;
        minimap::Rgb color;
        const minimap::Texture* texture;
    };
    std::vector<Face> faces;
    std::map<const zCTexture*, minimap::Texture> textures;
    float left = (std::numeric_limits<float>::max)(), right = -left, bottom = left, top = -left;

    const minimap::Texture* texture_for(const zCMaterial* material, const zCModelTexAniState* state) {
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

    Pixels rasterize(bool human, std::optional<Vec3> head) const {
        if (faces.empty()) return {};
        const double height = top - bottom, width = right - left;
        if (height <= 0 || width <= 0) return {};
        // Frame humans around their head and shoulders, and fit creatures
        // with a margin so their silhouette stays recognizable.
        const minimap::Region region = human && head ?
            minimap::Region{head->x, head->z - height * 0.1, height * 0.27} :
            minimap::Region{(left + right) * 0.5, (bottom + top) * 0.5, (std::max)(height, width) * 0.55};
        minimap::Preview preview(region, render_side);
        for (const auto& [points, color, texture] : faces)
            preview.add_surface(points[0], points[1], points[2], color, texture, texture && texture->has_transparency());
        if (!preview.coverage()) return {};
        const auto pixels = preview.overlay_pixels();
        Pixels argb(portrait_side * portrait_side);
        for (int y = 0; y < portrait_side; ++y) {
            for (int x = 0; x < portrait_side; ++x) {
                unsigned hits{}, red{}, green{}, blue{};
                for (int dy = 0; dy < 2; ++dy) {
                    for (int dx = 0; dx < 2; ++dx) {
                        const auto& [color, alpha] = pixels[(2 * y + dy) * render_side + 2 * x + dx];
                        if (!alpha) continue;
                        ++hits;
                        red += color.r;
                        green += color.g;
                        blue += color.b;
                    }
                }
                if (hits) argb[y * portrait_side + x] = ((hits * 255 / 4) << 24) |
                    ((red / hits) << 16) | ((green / hits) << 8) | (blue / hits);
            }
        }
        return argb;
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

Pixels render_portrait(oCNpc& npc) {
    auto* loaded = npc_model(npc);
    auto detached = loaded ? DetachedVisual{} : load_detached_npc_model(npc);
    const auto* model = loaded ? loaded : static_cast<zCModel*>(detached.get());
    if (!model) return {};
    const auto bones = standing_bones(*model);
    if (bones.empty()) return {};

    const auto unit_scale = [](float scale) { return std::isfinite(scale) && scale > 0 ? scale : 1.f; };
    const Vec3 scale{unit_scale(npc.model_scale[0]), unit_scale(npc.model_scale[1]), unit_scale(npc.model_scale[2])};
    Portrait portrait;
    std::optional<Vec3> head;
    for (int i = 0; i < model->nodeList.GetNum(); ++i) {
        const auto* node = model->nodeList[i];
        const auto& transform = bones[i];
        const auto* name = node->protoNode->nodeName.ToChar();
        if (name && _stricmp(name, "BIP01 HEAD") == 0) {
            const auto origin = transform * zVEC3(0, 0, 0);
            head = Vec3{-origin[0] * scale.x, origin[2] * scale.z, origin[1] * scale.y};
        }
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
        if (positions.empty()) return {};
        portrait.add_mesh(*skin, positions, nullptr, skin_texture_state(*model, *skin), scale);
    }
    return portrait.rasterize(npc.IsHuman() != 0, head);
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

std::shared_ptr<const Pixels> portrait_pixels(MapNpcId id) noexcept {
    const auto found = portraits.find(id);
    return found == portraits.end() ? nullptr : found->second.pixels;
}
}

void observe_map_npc_portrait(oCNpc& npc, MapNpcId id) {
    const auto* model = npc_model(npc);
    auto old = portraits.find(id);
    if (!model && old != portraits.end() && old->second.pixels) {
        // Deactivation can drop the visual and the equipped slot together.
        // Keep the last known appearance until the NPC can show a new one.
        return;
    }
    if (!model && npc.mds_name.Length() <= 0) return;
    if (old == portraits.end() && portraits.size() >= portrait_limit) return;
    const auto signature = appearance_signature(npc, model);
    auto [entry, added] = portraits.try_emplace(id);
    auto& portrait = entry->second;
    if (added || portrait.appearance != signature || (!portrait.pixels && !portrait.has_model && model)) {
        portrait.appearance = signature;
        pending.insert(id);
    }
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
        portraits.at(id).appearance = 0;
        return;
    }
    if (auto* npc = find_portrait_npc(world, id)) {
        auto& portrait = portraits.at(id);
        const auto* model = npc_model(*npc);
        portrait.appearance = appearance_signature(*npc, model);
        portrait.has_model = model != nullptr;
        if (const auto found = shared_portraits.find(portrait.appearance); found != shared_portraits.end()) {
            if (auto pixels = found->second.lock()) {
                portrait.pixels = std::move(pixels);
                return;
            }
        }
        auto pixels = render_portrait(*npc);
        portrait.pixels.reset();
        if (!pixels.empty()) {
            portrait.pixels = std::make_shared<const Pixels>(std::move(pixels));
            if (shared_portraits.size() >= portrait_limit)
                std::erase_if(shared_portraits, [](const auto& entry) { return entry.second.expired(); });
            shared_portraits[portrait.appearance] = portrait.pixels;
        }
        next_portrait = GetTickCount64() + portrait_interval;
    } else {
        portraits.at(id).appearance = 0;
    }
}

zCTexture* map_npc_portrait_texture(MapNpcId id) noexcept {
    return portrait_pixels(id) == uploaded_pixels ? uploaded_texture : nullptr;
}

void upload_map_npc_portrait(MapNpcId id) {
    const auto pixels = portrait_pixels(id);
    const auto now = GetTickCount64();
    if (!pixels || pixels == uploaded_pixels || now < next_upload || zrenderer->GetSurfaceLost()) return;
    // The uploader consumes the reusable texture if locking or uploading fails.
    auto* reusable = std::exchange(uploaded_texture, nullptr);
    if (auto* texture = upload_world_map_argb(*pixels, portrait_side, reusable)) {
        uploaded_texture = texture;
        uploaded_pixels = pixels;
    } else {
        release_map_npc_portrait_texture();
        next_upload = now + 500;
    }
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
    next_portrait = 0;
}
}
