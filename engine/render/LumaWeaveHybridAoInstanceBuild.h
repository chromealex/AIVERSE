#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/ao_tree.h"
#include "LumaWeaveHybridAoInstanceAbi.h"
#include "LumaWeaveHybridAoRegionalArena.h"

namespace nemi::render::hybrid {
inline constexpr uint32_t kHybridAoInstanceBatch=16;
struct alignas(16) HybridAoGpuInstanceParams {
 uint32_t counts[4]{}; // row count, node capacity, instance capacity, reserved
 HybridAoGpuInstanceBuildRow rows[kHybridAoInstanceBatch]{};
};
static_assert(sizeof(HybridAoGpuInstanceParams)==2064);

// Leaves, trees and records are all in the buffers and nothing is written twice (engine/fledge/ao_ranges.fdg).
bool hybridAoInstanceRowsGood(std::span<const HybridAoGpuInstanceBuildRow> rows,uint32_t nodes,uint32_t records);
inline gfx::ComputeHandle createHybridAoGpuInstanceLeaves(gfx::Device& d){
 return compute::createPipeline(d,compute::ao_tree::copies(),"Hybrid AO instance leaves");
}
}
