#pragma once
// Cuts the skinned meshes of a VIVID actor into the 14 zones of the body, and each zone into three pieces that keep its look
// (fledge/cuts.fdg).

#include "Called.h"
#include "VividEnemyTypes.h"
#include <array>
#include <cstdint>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace nemi::demo::anatomy_fps {

inline constexpr int kBodyZones = 14;
inline constexpr int kZonePieces = 3;

// The zones of `nodes`, their own or that of the next node above them that has one, else `other`.
inline std::vector<int32_t> bodyZones(const render::Model& model, const std::vector<int>& nodes, int other) {
    std::string names;
    std::vector<int32_t> parents;
    for (const render::Node& node : model.nodes) {
        if (!parents.empty()) names += '\n';
        names += node.name;
        parents.push_back(node.parent);
    }
    std::vector<int32_t> joints(nodes.begin(), nodes.end());
    const fl_arr_int made = nemi_anatomy_zones(called::given(names), called::whole(parents), called::whole(joints), other);
    return {made.ptr, made.ptr + made.len};
}

namespace vivid_slicer_detail {

inline int addPart(render::Model& model, int like, std::string name, std::vector<render::Primitive> primitives) {
    render::MeshDef mesh;
    mesh.name = name;
    mesh.primitives = std::move(primitives);
    mesh.deformable = true;
    render::Node node;
    const render::Node& from = model.nodes[size_t(like)];
    node.name = std::move(name);
    node.parent = from.parent;
    node.t = from.t;
    node.r = from.r;
    node.s = from.s;
    node.skin = from.skin;
    node.mesh = int(model.meshes.size());
    node.runtimeMutable = true;
    model.meshes.push_back(std::move(mesh));

    const int at = int(model.nodes.size());
    const int parent = node.parent;
    model.nodes.push_back(std::move(node));
    if (parent >= 0 && parent < at) model.nodes[size_t(parent)].children.push_back(at);
    return at;
}

} // namespace vivid_slicer_detail

inline void sliceSkinnedModelByAnatomyZone(render::Model& model,
                                           std::map<int64_t, std::vector<int>>& outZoneNodes,
                                           std::map<int64_t, std::array<std::vector<int>, 3>>& outSubChunkNodes,
                                           std::map<int64_t, std::array<render::float3, 3>>& outSubChunkBindCenter,
                                           std::vector<uint8_t>& outSubChunkFlags,
                                           int& outPortraitNode) {
    outZoneNodes.clear();
    outSubChunkNodes.clear();
    outSubChunkBindCenter.clear();
    outPortraitNode = -1;

    std::vector<int> skinned;
    for (size_t i = 0; i < model.nodes.size(); ++i) {
        render::Node& node = model.nodes[i];
        if (node.mesh < 0 || size_t(node.mesh) >= model.meshes.size()) continue;
        const render::MeshDef& mesh = model.meshes[size_t(node.mesh)];
        if (mesh.name == "VividHead" || node.name == "Portrait" || !mesh.morphTargetNames.empty()) {
            node.runtimeMutable = true;
            outZoneNodes[4].push_back(int(i));
            outPortraitNode = int(i);
        } else if (node.skin < 0 || size_t(node.skin) >= model.skins.size()) {
            node.runtimeMutable = true;
            outZoneNodes[bodyZones(model, {int(i)}, 3)[0]].push_back(int(i));
        } else {
            skinned.push_back(int(i));
        }
    }

    std::array<float, size_t(kBodyZones * kZonePieces * 4)> middles{};
    std::vector<int> pieces;
    for (const int at : skinned) {
        const std::vector<render::Primitive> before = model.meshes[size_t(model.nodes[size_t(at)].mesh)].primitives;
        std::vector<int32_t> zones = bodyZones(model, model.skins[size_t(model.nodes[size_t(at)].skin)].joints, 1);
        std::vector<int32_t> parts, palette;
        std::vector<const render::Primitive*> from;
        for (const render::Primitive& part : before) {
            if (size_t(part.firstIndex) + part.indexCount > model.indices.size()) continue;
            parts.insert(parts.end(), {int32_t(part.firstIndex), int32_t(part.indexCount), int32_t(palette.size()),
                                       int32_t(part.jointPalette.size())});
            palette.insert(palette.end(), part.jointPalette.begin(), part.jointPalette.end());
            from.push_back(&part);
        }

        const fl_arr_int made = nemi_anatomy_cut(called::corners(model.vertices), called::whole(model.indices), called::whole(parts),
                                                 called::whole(palette), called::whole(zones), {middles.data(), int64_t(middles.size())});

        // for each zone the whole of it, then its pieces
        std::array<std::array<std::vector<render::Primitive>, 1 + kZonePieces>, 1 + kBodyZones> sorted;
        uint32_t first = uint32_t(model.indices.size());
        const int32_t* const end = made.ptr + made.len - 1;
        const int32_t* const rows = end - int64_t(*end) * 4;
        for (const int32_t* row = rows; row < end; row += 4) {
            render::Primitive part = *from[size_t(row[0])];
            part.firstIndex = first;
            part.indexCount = uint32_t(row[3]);
            part.shadowBatched = false;
            first += part.indexCount;
            sorted[size_t(row[1])][size_t(1 + row[2])].push_back(std::move(part));
        }
        model.indices.insert(model.indices.end(), static_cast<const int32_t*>(made.ptr), rows);

        for (int zone = 1; zone <= kBodyZones; ++zone) {
            for (int piece = -1; piece < kZonePieces; ++piece) {
                auto& list = sorted[size_t(zone)][size_t(1 + piece)];
                if (list.empty()) continue;
                const std::string number = std::to_string(zone);
                if (piece < 0) {
                    outZoneNodes[zone].push_back(vivid_slicer_detail::addPart(model, at, "anatomy_zone_" + number, std::move(list)));
                    continue;
                }
                pieces.push_back(vivid_slicer_detail::addPart(
                    model, at, "anatomy_sub_" + number + "_" + std::to_string(piece), std::move(list)));
                outSubChunkNodes[zone][size_t(piece)].push_back(pieces.back());
            }
        }
        model.nodes[size_t(at)].mesh = -1;
    }

    for (int k = 0; k < kBodyZones * kZonePieces; ++k) {
        const float* sum = &middles[size_t(k) * 4];
        if (sum[3] > 0.0f) {
            outSubChunkBindCenter[1 + k / kZonePieces][size_t(k % kZonePieces)] = called::vec(sum) * (1.0f / sum[3]);
        }
    }
    model.finalize();
    outSubChunkFlags.assign(model.nodes.size(), 0u);
    for (const int i : pieces) outSubChunkFlags[size_t(i)] = 1u;
}

} // namespace nemi::demo::anatomy_fps
