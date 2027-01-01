// Conservative pointwise regions; no shader or device ownership.
#pragma once
#include "TextureGraphLiveness.h"

namespace nemi::render::texture_graph::gpu {
struct FusionRegion {
    std::vector<size_t> nodes; // topological order, ending at the root
    std::vector<size_t> inputs; // external nodes in stable first-use order
};
struct FusionPlan {
    std::vector<FusionRegion> regions; // original root index, empty if absorbed/unreachable
    std::vector<std::vector<size_t>> edges; // reduced DAG, original node indices
    size_t reachable=0,passes=0;
};
inline constexpr size_t maxFusionNodes=8,maxFusionInputs=3;
// A candidate has one reachable consumer and no named output of its own.
FusionPlan planPointwiseFusion(const std::vector<std::vector<size_t>>& inputs,
        const std::vector<size_t>& order,const std::vector<size_t>& targets,
        const std::vector<bool>& pointwise,size_t nodeLimit=maxFusionNodes); // engine/fledge/graph_plan.fdg
} // namespace nemi::render::texture_graph::gpu
