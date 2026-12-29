#include "ScalpSkinning.h"

#include "engine/render/PoseCalls.h"
#include <stdexcept>

namespace nemi::vivid {
using namespace fledge::detail;

ScalpSkinning ScalpSkinning::compile(const render::Model& model, std::size_t meshId, std::size_t nodeId, std::span<const std::uint32_t> sourceIds) {
    if (meshId >= model.meshes.size() || nodeId >= model.nodes.size() || model.nodes[nodeId].mesh != int(meshId) || model.nodes[nodeId].skin < 0 ||
        std::size_t(model.nodes[nodeId].skin) >= model.skins.size() || sourceIds.empty() || sourceIds.size() > 16384 ||
        model.vertices.size() > kMost || model.indices.size() > kMost)
        throw std::invalid_argument("VIVID scalp skin: invalid mesh/node or vertex count");
    const auto& skin = model.skins[std::size_t(model.nodes[nodeId].skin)];
    if (skin.joints.size() != skin.inverseBind.size()) throw std::invalid_argument("VIVID scalp skin: invalid bind matrices");
    std::vector<SkinPart> parts;
    std::vector<std::int32_t> palettes;
    for (const auto& p : model.meshes[meshId].primitives) {
        if (p.firstIndex > kMost || p.indexCount > kMost) throw std::invalid_argument("VIVID scalp skin: indices outside model");
        parts.push_back({int(p.firstIndex), int(p.indexCount), int(palettes.size()), int(p.jointPalette.size())});
        palettes.insert(palettes.end(), p.jointPalette.begin(), p.jointPalette.end());
    }
    ScalpSkinning out;
    out.holds_.resize(sourceIds.size());
    const ThreadMemory memory;
    static constexpr const char* wrong[] = {"", "vertex outside source stream", "repeated compact vertex", "rigid primitive or indices outside model",
                                            "missing joint node", "conflicting shared vertex palettes", "unassigned source vertex"};
    const int state = nemi_fdg_people_scalp_holds(items(std::span(model.vertices)), items(std::span(model.indices)), items(std::span(parts)), items(std::span(palettes)),
                                                  int(skin.joints.size()), items(sourceIds), items(std::span(out.holds_)));
    if (state != 0) throw std::invalid_argument(std::string("VIVID scalp skin: ") + wrong[state > 0 && state < 7 ? state : 1]);
    for (const std::uint32_t id : sourceIds) out.points_.push_back(model.vertices[id].pos);
    out.nodes_.assign(skin.joints.begin(), skin.joints.end());
    out.back_ = skin.inverseBind;
    out.used_.resize(out.nodes_.size());
    for (const Hold& h : out.holds_)
        for (int k = 0; k < 4; ++k)
            if (h.weights[k] > 0) out.used_[std::size_t(h.joints[k])] = 1;
    for (std::size_t j = 0; j < out.nodes_.size(); ++j)
        if (out.used_[j] && (out.nodes_[j] < 0 || std::size_t(out.nodes_[j]) >= model.nodes.size()))
            throw std::invalid_argument("VIVID scalp skin: missing joint node");
    return out;
}

bool ScalpSkinning::evaluate(std::span<const render::mat4> nodeWorld, const render::mat4& headRigidWorld, std::span<render::float3> output) const {
    if (output.size() != points_.size() || nodeWorld.empty()) return false;
    const SmallMemory memory;
    return nemi_fdg_people_scalp(items(std::span(holds_)), items(std::span(points_)), items(std::span(used_)), items(std::span(nodes_)), items(std::span(back_)),
                                 items(nodeWorld), render::given(headRigidWorld), items(output));
}
} // namespace nemi::vivid
