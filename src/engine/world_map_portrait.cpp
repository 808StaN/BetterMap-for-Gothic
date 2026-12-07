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
#include <vector>

namespace Gothic_II_Addon {
namespace {
using minimap::MapVertex;
using minimap::Vec3;

constexpr int vertex_limit = 16000, face_limit = 20000;

const zCTexture* portrait_texture(zCTexture* texture, const zCModelTexAniState* state) {
    if (!texture) return nullptr;
    if (state && state->nodeTexList) {
        const int slots = (std::min)(state->numNodeTex, int(zCModelTexAniState::zMDL_MAX_TEX));
        for (int slot = 0; slot < slots; ++slot) {
            if (state->nodeTexList[slot] != texture) continue;
            // Model variants use two channels. Resolve the frames locally,
            // leaving the shared material and texture animation state alone.
            const auto* frame = texture;
            for (int channel = 0; channel < zTEX_MAX_ANIS; ++channel) {
                const int requested = channel < zCModelTexAniState::zMDL_MAX_ANI_CHANNELS ?
                    state->actAniFrames[channel][slot] : texture->actAniFrame[channel];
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
    return texture->GetAniTexture();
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
            const zCModelTexAniState* state) {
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
                    points[k] = {{-point[0], point[2], point[1]}, {wedge.texUV[0], wedge.texUV[1]}};
                }
                if (valid) add(points, color, texture);
            }
        }
    }

    zCTexture* upload(bool human, std::optional<Vec3> head) const {
        if (faces.empty()) return nullptr;
        const double height = top - bottom, width = right - left;
        if (height <= 0 || width <= 0) return nullptr;
        // Frame humans around their head and shoulders, and fit creatures
        // with a margin so their silhouette stays recognizable.
        const minimap::Region region = human && head ?
            minimap::Region{head->x, head->z - height * 0.1, height * 0.27} :
            minimap::Region{(left + right) * 0.5, (bottom + top) * 0.5, (std::max)(height, width) * 0.55};
        minimap::Preview preview(region);
        for (const auto& [points, color, texture] : faces)
            preview.add_surface(points[0], points[1], points[2], color, texture, texture && texture->has_transparency());
        if (!preview.coverage()) return nullptr;
        const auto pixels = preview.overlay_pixels();
        std::vector<std::uint32_t> argb;
        argb.reserve(pixels.size());
        for (const auto& [color, alpha] : pixels)
            argb.push_back((std::uint32_t(alpha) << 24) | (std::uint32_t(color.r) << 16) |
                (std::uint32_t(color.g) << 8) | color.b);
        return upload_world_map_argb(argb, minimap::Preview::size);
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
}

zCTexture* upload_map_npc_portrait(oCWorld& world, MapNpcId id) {
    const auto* sample = find_map_npc(id);
    if (!sample || sample->approximate || !world.voblist_npcs) return nullptr;
    oCNpc* npc{};
    for (auto* entry = world.voblist_npcs->next; entry; entry = entry->next) {
        auto* candidate = entry->data;
        if (candidate && reinterpret_cast<std::uintptr_t>(candidate) == id.token && candidate->GetInstance() == id.instance) {
            npc = candidate;
            break;
        }
    }
    if (!npc || npc->GetHomeWorld() != &world) return nullptr;
    auto* visual = npc->GetVisual();
    if (!visual || visual->_GetClassDef() != zCModel::classDef) return nullptr;
    auto& model = *static_cast<zCModel*>(visual);
    if (model.nodeList.GetNum() <= 0 || model.nodeList.GetNum() > 256) return nullptr;

    Portrait portrait;
    std::optional<Vec3> head;
    std::vector<zMAT4> bones;
    bones.reserve(model.nodeList.GetNum());
    for (int i = 0; i < model.nodeList.GetNum(); ++i) {
        auto* node = model.nodeList[i];
        if (!node) return nullptr;
        const auto& transform = bones.emplace_back(model.GetTrafoNodeToModel(node));
        const auto* name = node->protoNode ? node->protoNode->nodeName.ToChar() : nullptr;
        if (name && _stricmp(name, "BIP01 HEAD") == 0) {
            const auto origin = transform * zVEC3(0, 0, 0);
            head = Vec3{-origin[0], origin[2], origin[1]};
        }
        const auto* node_visual = node->nodeVisual;
        if (!node_visual) continue;
        const zCProgMeshProto* mesh{};
        const zVEC3* positions{};
        if (node_visual->_GetClassDef() == zCProgMeshProto::classDef) {
            mesh = static_cast<const zCProgMeshProto*>(node_visual);
            positions = mesh->posList.GetArray();
        } else if (node_visual->_GetClassDef() == zCMorphMesh::classDef) {
            const auto* proto = static_cast<const zCMorphMesh*>(node_visual)->morphProto;
            if (proto) {
                mesh = proto->morphRefMesh;
                positions = proto->morphRefMeshVertPos;
            }
        }
        if (mesh && positions && mesh->posList.GetNum() > 0)
            portrait.add_mesh(*mesh, {positions, std::size_t(mesh->posList.GetNum())}, &transform, &node->texAniState);
    }
    for (int i = 0; i < model.meshSoftSkinList.GetNum(); ++i) {
        const auto* skin = model.meshSoftSkinList[i];
        if (!skin) continue;
        const auto positions = skin_positions(*skin, bones);
        if (positions.empty()) return nullptr;
        portrait.add_mesh(*skin, positions, nullptr, skin_texture_state(model, *skin));
    }
    return portrait.upload(npc->IsHuman() != 0, head);
}
}
