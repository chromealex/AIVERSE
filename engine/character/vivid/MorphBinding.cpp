#include "MorphBinding.h"

#include "engine/render/PoseCalls.h"

#include <algorithm>
#include <stdexcept>

namespace nemi::vivid {
using namespace fledge::detail;

std::vector<MorphRoute> namedMorphRoutes(const render::Model& model) {
    std::vector<MorphRoute> routes;
    for (std::size_t n = 0; n < model.nodes.size(); ++n) {
        const int meshIndex = model.nodes[n].mesh;
        if (meshIndex < 0 || static_cast<std::size_t>(meshIndex) >= model.meshes.size()) continue;
        const auto& mesh = model.meshes[static_cast<std::size_t>(meshIndex)];
        int targets = 0;
        for (const auto& primitive : mesh.primitives) targets = std::max(targets, primitive.morphTargets);
        const std::size_t count = std::min({mesh.morphTargetNames.size(), std::size_t(targets),
                                            std::size_t(render::kMaxMorphTargets)});
        for (std::size_t k = 0; k < count; ++k) {
            Channel channel{};
            if (channelFromName(mesh.morphTargetNames[k], channel))
                routes.push_back({channel, int(n), int(k), 1.0f});
        }
    }
    return routes;
}

MorphBinding MorphBinding::compile(const render::Model& model, std::span<const MorphRoute> routes) {
    MorphBinding binding;
    binding.nodeCount_ = model.nodes.size();
    for (const MorphRoute& r : routes) binding.routes_.push_back({std::int32_t(r.channel), r.node, r.target, r.scale});
    std::vector<int> meshes, shapes;
    for (const auto& node : model.nodes) meshes.push_back(node.mesh);
    for (const auto& mesh : model.meshes) {
        int most = 0;
        for (const auto& primitive : mesh.primitives) most = std::max(most, primitive.morphTargets);
        shapes.push_back(most);
    }
    const ThreadMemory memory;
    switch (nemi_fdg_face_routes_fault(items(std::span(binding.routes_)), render::whole(meshes), render::whole(shapes))) {
        case RouteFault_None: return binding;
        case RouteFault_NoChannel: throw std::invalid_argument("VIVID: invalid facial channel");
        case RouteFault_NoNode: throw std::invalid_argument("VIVID: route node out of bounds");
        case RouteFault_NoTarget: throw std::invalid_argument("VIVID: target outside Model morph palette");
        case RouteFault_WrongGain: throw std::invalid_argument("VIVID: route scale must be finite and within [0,4]");
        case RouteFault_NoMesh: throw std::invalid_argument("VIVID: route node has no valid mesh");
        case RouteFault_NotInMesh: throw std::invalid_argument("VIVID: morph target missing from node mesh");
        case RouteFault_Twice: break;
    }
    throw std::invalid_argument("VIVID: multiple channels drive one morph destination");
}

bool MorphBinding::apply(const FaceFrame& frame, render::Pose& pose, float influence,
                         MorphApply mode) const noexcept {
    return pose.size() == nodeCount_ && (mode == MorphApply::Override || mode == MorphApply::Additive) &&
           nemi_fdg_face_bend(items(std::span(routes_)), items(std::span(frame.values)), render::numbers(pose), influence, mode == MorphApply::Additive);
}

} // namespace nemi::vivid
