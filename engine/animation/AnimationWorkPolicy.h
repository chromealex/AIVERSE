// MotionWeave work-cost heuristics and deterministic chunk boundaries.
// Only presentation work is scheduled; never modifies simulation state.
#pragma once
#include "engine/animation/fledge/ClipRules.h"
#include "engine/render/AnimationGraph.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace nemi::lib::animation {
struct AnimationWorkHintComponent {
    float multiplier=1.f;  // rendering-only cost hint, clamped to [0.25,16]
    bool mainThread=false; // host explicitly requires a serial callback lane
};
inline uint32_t estimateAnimationWork(const render::AnimationGraph& graph) {
    std::vector<int> kinds;
    std::vector<int64_t> inner;
    for(const auto& node:graph.nodes()) {
        kinds.push_back(int(node.kind));
        inner.push_back(node.subgraph?estimateAnimationWork(*node.subgraph):1);
    }
    return uint32_t(fledge::animationWork(kinds,inner,graph.model()?graph.model()->nodes.size():0));
}
inline uint32_t scaledAnimationCost(uint32_t cost,float multiplier) {
    return uint32_t(fledge::scaledWork(cost,multiplier));
}
struct AnimationWorkChunk {
    size_t begin=0,end=0;
    uint64_t estimatedCost=0;
};
// Stable contiguous output ranges (engine/fledge/work_shares.fdg). Heavy actors
// get smaller batches and an atomic work queue distributes them to CPU threads.
inline std::vector<AnimationWorkChunk> partitionAnimationWork(
        const std::vector<uint32_t>& cost,size_t preferredChunks,
        size_t minimumActorsPerChunk=1) {
    if(cost.empty())return {};
    const size_t most=std::clamp<size_t>(preferredChunks,1,cost.size());
    std::vector<fledge::WorkShare> shares(most);
    shares.resize(size_t(fledge::workShares(cost,int64_t(most),int64_t(std::min(minimumActorsPerChunk,cost.size())),shares)));
    std::vector<AnimationWorkChunk> chunks;
    chunks.reserve(shares.size());
    for(const auto& s:shares)chunks.push_back({size_t(s.begin),size_t(s.end),uint64_t(s.cost)});
    return chunks;
}
} // namespace nemi::lib::animation
