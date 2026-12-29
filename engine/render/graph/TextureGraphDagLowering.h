// Logical typed-buffer lowering; no allocation, dispatch, or GPU ownership.
#pragma once
#include "TextureGraphLiveness.h"
#include "TextureGraphPassSchedule.h"

namespace nemi::render::texture_graph::gpu {
struct MaterializedDagPlan {
    PassSchedule schedule;
    std::vector<size_t> outputSlots; // caller target order, including duplicates
    size_t allocatedBytes=0;
    size_t peakLive=0;
};
// Pipeline IDs are source node indices. Input slots preserve authored port
// order. Slot capacity is sized for all sequential occupants; outputs stay
// pinned until the caller has packed/read them. Reuse assumes GPU barriers.
MaterializedDagPlan lowerDagSlots(
        const std::vector<std::vector<size_t>>& inputs,
        const std::vector<size_t>& order,const std::vector<size_t>& targets,
        const std::vector<size_t>& nodeBytes,size_t budget,size_t maxInputs=3,bool retainAll=false); // engine/fledge/graph_plan.fdg
} // namespace nemi::render::texture_graph::gpu
