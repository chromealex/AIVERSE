// Dependency-only execution plan for the shared texture graph evaluator.
#pragma once
#include <cstddef>
#include <cstdint>
#include <string_view>
#include <vector>

namespace nemi::render::texture_graph {
struct DagLifetimeStep {
    size_t node=0;
    std::vector<size_t> releaseAfter;
};
struct DagLifetimePlan {
    std::vector<DagLifetimeStep> steps;
    size_t peakLive=0;
    size_t retainedOutputs=0;
};
// Input edges are consumer -> producer. Targets are pinned until packing;
// duplicate target or input edges must not prematurely release storage.
DagLifetimePlan planDagLifetime(const std::vector<std::vector<size_t>>& inputs,
        const std::vector<size_t>& order,const std::vector<size_t>& targets); // engine/fledge/graph_plan.fdg
} // namespace nemi::render::texture_graph
