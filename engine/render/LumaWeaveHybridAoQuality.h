#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/ao_tree.h"
#include "LumaWeaveHybridAoGpuBuild.h"

namespace nemi::render::hybrid {
// Each probe samples at most 64 internal heap nodes. This is a relative
// spatial-quality heuristic, not a measured traversal time or exact SAH.
inline constexpr uint32_t kHybridAoQualitySamples=64,kHybridAoQualityProbes=32;
uint64_t hybridAoQualityWork(uint32_t internal); // engine/fledge/ao_build.fdg
struct alignas(16) HybridAoGpuQualitySample {
 float cost{},overlap{},samples{},valid{};
 bool usable()const;
};
static_assert(sizeof(HybridAoGpuQualitySample)==16);
struct HybridAoGpuQualityState {
 HybridAoGpuQualitySample baseline{},latest{};
 bool wantsRebuild(const HybridAoGpuQualityPolicy& p,uint32_t refits)const;
};
struct alignas(16) HybridAoGpuQualityRange {uint32_t root{},internal{},nodes{},reserved{};};
struct alignas(16) HybridAoGpuQualityParams {
 uint32_t counts[4]{}; // probes, node capacity, reserved
 HybridAoGpuQualityRange ranges[kHybridAoQualityProbes]{};
};
static_assert(sizeof(HybridAoGpuQualityParams)==528);
inline gfx::ComputeHandle createHybridAoGpuQuality(gfx::Device& d){
 return compute::createPipeline(d,compute::ao_tree::quality(),"Hybrid AO BVH quality");
}
}
