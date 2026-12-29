// Bones that an author moves, over a pose and in the skeleton itself. In Fledge: engine/fledge/people_rig.fdg.
#include "BindPoseRebind.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <stdexcept>

namespace nemi::vivid {
using namespace fledge::detail;
namespace {
void need(bool ok, const char* what) {
    if (!ok) throw std::invalid_argument(what);
}
std::vector<int> parentsOf(const render::Model& model) {
    std::vector<int> out;
    out.reserve(model.nodes.size());
    for (const auto& node : model.nodes) out.push_back(node.parent);
    return out;
}
} // namespace

bool RigAuthoring::apply(const render::Model& model, std::span<const render::mat4> input, std::span<render::mat4> output) const {
    if (input.size() != model.nodes.size() || output.size() != input.size() || output.data() == input.data()) return false;
    std::vector<int> bones;
    std::vector<render::float3> by;
    for (const auto& [name, offset] : edits_) {
        bones.push_back(model.findNode(name));
        if (bones.back() < 0) return false;
        by.push_back(offset);
    }
    std::vector<render::mat4> staged(input.begin(), input.end());
    const auto parents = parentsOf(model);
    const ThreadMemory memory;
    if (!nemi_fdg_joints_move(items(std::span(staged)), items(std::span(parents)), items(std::span(bones)), items(std::span(by)))) return false;
    std::copy(staged.begin(), staged.end(), output.begin());
    return true;
}

BindPoseRebind::Result BindPoseRebind::apply(render::Model& model, const RigAuthoring& edits) {
    need(!model.nodes.empty() && model.nodes.size() <= 65536 && model.skins.size() <= 4096 && !model.vb.valid() && !model.ib.valid() && !model.geometryPoolPage,
         "VIVID bind rebind: requires pre-upload owned CPU model");
    std::vector<BoneRest> rest;
    rest.reserve(model.nodes.size());
    std::vector<render::float3> places;
    places.reserve(model.nodes.size());
    for (const auto& node : model.nodes) {
        rest.push_back({{node.r.x, node.r.y, node.r.z, node.r.w}, {node.t.x, node.t.y, node.t.z}, {node.s.x, node.s.y, node.s.z}, node.parent});
        places.push_back(node.t);
    }
    Result stats;
    for (const auto& [name, offset] : edits.edits()) {
        const int index = model.findNode(name);
        need(index >= 0, "VIVID bind rebind: missing authored bone");
        auto& v = places[std::size_t(index)];
        v = v + offset;
        need(std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z), "VIVID bind rebind: invalid local transform");
        ++stats.editedNodes;
    }
    std::vector<int> counts, joints;
    std::vector<render::mat4> back, world(model.nodes.size());
    for (const auto& skin : model.skins) {
        need(skin.joints.size() == skin.inverseBind.size(), "VIVID bind rebind: invalid skin joint/matrix counts");
        counts.push_back(int(skin.joints.size()));
        joints.insert(joints.end(), skin.joints.begin(), skin.joints.end());
        back.insert(back.end(), skin.inverseBind.begin(), skin.inverseBind.end());
    }
    const ThreadMemory memory;
    if (nemi_fdg_joints_rebind(items(std::span(rest)), items(std::span(places)), items(std::span(counts)), items(std::span(joints)),
                               items(std::span(back)), items(std::span(world))) != 0)
        throw std::invalid_argument(nemi_fdg_error());
    stats.reboundSkins = model.skins.size();
    std::vector<SkinPiece> pieces;
    std::vector<int> palettes;
    for (const auto& node : model.nodes) {
        if (node.skin < 0) continue;
        need(std::size_t(node.skin) < model.skins.size() && node.mesh >= 0 && std::size_t(node.mesh) < model.meshes.size(), "VIVID bind rebind: invalid skinned node");
        for (const auto& p : model.meshes[std::size_t(node.mesh)].primitives) {
            need(!p.jointPalette.empty(), "VIVID bind rebind: missing joint palette");
            need(p.firstIndex <= model.indices.size() && p.indexCount <= model.indices.size() - p.firstIndex, "VIVID bind rebind: index range invalid");
            pieces.push_back({int(p.firstIndex), int(p.indexCount), int(palettes.size()), int(p.jointPalette.size()), counts[std::size_t(node.skin)]});
            palettes.insert(palettes.end(), p.jointPalette.begin(), p.jointPalette.end());
        }
    }
    std::int32_t held = 0;
    if (nemi_fdg_joints_held(items(std::span(model.vertices)), view(model.indices), items(std::span(pieces)), items(std::span(palettes)), &held) != 0)
        throw std::invalid_argument(nemi_fdg_error());
    stats.influencedVertices = std::size_t(held);
    // Nothing below can fail: a model that is refused stays as it was.
    for (std::size_t i = 0; i < model.nodes.size(); ++i) model.nodes[i].t = places[i];
    model.bindWorld = std::move(world);
    const auto* at = back.data();
    for (auto& skin : model.skins) {
        std::copy(at, at + skin.inverseBind.size(), skin.inverseBind.begin());
        at += skin.inverseBind.size();
    }
    return stats;
}
} // namespace nemi::vivid
