#include "ActorMouth.h"

#include "engine/fledge/Call.h"

namespace nemi::vivid {
using namespace fledge::detail;

void ActorMouth::bind(const render::Model& model) {
    *this = ActorMouth{};
    const int skin = model.findMaterial("Skin");
    if (skin < 0 || model.findMaterial("Teeth") < 0 || model.findMaterial("Tongue") < 0) return;
    const ThreadMemory memory;
    for (std::size_t n = 0; n < model.nodes.size(); ++n) {
        const int index = model.nodes[n].mesh;
        if (index < 0 || std::size_t(index) >= model.meshes.size() || model.meshes[std::size_t(index)].name != "VividHead") continue;
        for (const auto& p : model.meshes[std::size_t(index)].primitives) {
            if (p.material != skin || p.morphTargets <= 0 || p.morphTargets > render::kMaxMorphTargets ||
                std::size_t(p.firstVertex) + p.vertexCount > model.vertices.size() || p.morphDeltas.size() != std::size_t(p.morphTargets) * p.vertexCount * 6)
                continue;
            std::vector<float> gaps(3 * std::size_t(p.morphTargets + 1));
            if (!nemi_fdg_mouth_seam(items(std::span(model.vertices)), int(p.firstVertex), int(p.vertexCount), view(p.morphDeltas), p.morphTargets, view(gaps)))
                continue;
            gaps_ = std::move(gaps);
            node_ = int(n);
            return;
        }
    }
}

float ActorMouth::opening(std::span<const render::NodePose> pose) const {
    if (node_ < 0 || std::size_t(node_) >= pose.size()) return -1;
    const SmallMemory memory;
    return nemi_fdg_mouth_opening(view(gaps_), items(std::span(pose[std::size_t(node_)].w)));
}

const std::vector<render::Material>* ActorMouth::overrideFor(const render::Model& model, std::span<const render::NodePose> pose, const HumanAppearance& look) {
    const float gap = opening(pose);
    if (gap < 0) return nullptr;
    if (revision_ != model.materialRevision || materials_.size() != model.materials.size()) {
        materials_ = model.materials;
        revision_ = model.materialRevision;
        teeth_ = model.findMaterial("Teeth");
        tongue_ = model.findMaterial("Tongue");
    }
    bool active = false;
    for (const int slot : {teeth_, tongue_}) {
        if (slot < 0) continue;
        auto& dst = materials_[std::size_t(slot)];
        dst.baseColor = model.materials[std::size_t(slot)].baseColor;
        const auto role = look.materials.find(dst.name);
        if (role == look.materials.end() || role->second != (slot == teeth_ ? "teeth" : "oral")) continue;
        const float light = nemi_fdg_mouth_seen(gap, slot == teeth_);
        dst.baseColor.x *= light;
        dst.baseColor.y *= light;
        dst.baseColor.z *= light;
        active = true;
    }
    return active ? &materials_ : nullptr;
}

} // namespace nemi::vivid
