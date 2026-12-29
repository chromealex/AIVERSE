// MotionWeave work-cost heuristics and deterministic chunk boundaries.
// Only presentation work is scheduled; never modifies simulation state.
#pragma once
#include "engine/animation/fledge/PoseChange.h"
#include "engine/render/AnimationGraph.h"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <vector>

namespace nemi::lib::animation {
struct AnimationWorkHintComponent {
    float multiplier=1.f;  // rendering-only cost hint, clamped to [0.25,16]
    bool mainThread=false; // host explicitly requires a serial callback lane
};
inline uint32_t estimateAnimationWork(const render::AnimationGraph& graph) {
    const size_t bones=graph.model()?graph.model()->nodes.size():0;
    uint64_t cost=1+bones/8;
    for(const auto& node:graph.nodes()) {
        using K=render::AnimationGraph::Kind;
        switch(node.kind) {
            case K::Clip: cost+=3+bones/16;break;
            case K::Blend:
            case K::Additive: cost+=2+bones/32;break;
            case K::TwoBoneIK: cost+=15;break;
            case K::MotionMatching: cost+=24;break;
            case K::Controller: cost+=12;break;
            case K::Rig:
            case K::Stack: cost+=25;break;
            case K::Native: cost+=8;break;
            case K::Subgraph:
                cost+=node.subgraph?estimateAnimationWork(*node.subgraph):1;
                break;
            default:++cost;break;
        }
    }
    return uint32_t(std::clamp<uint64_t>(cost,1,4096));
}
inline uint32_t scaledAnimationCost(uint32_t cost,float multiplier) {
    const float m=std::isfinite(multiplier)?
        std::clamp(multiplier,.25f,16.f):1.f;
    return uint32_t(std::clamp<float>(std::ceil(float(cost)*m),1.f,65536.f));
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
