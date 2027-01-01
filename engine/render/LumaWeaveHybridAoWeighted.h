#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/ao_screen.h"
#include "LumaWeaveHybridAoRays.h"
namespace nemi::render::hybrid {
struct alignas(16) HybridAoEvidence {float distance[4];uint32_t validity[4];};
struct alignas(16) HybridAoWeightedResult {float visibility[4],bentNormal[4];};
static_assert(sizeof(HybridAoEvidence)==32);
static_assert(sizeof(HybridAoWeightedResult)==32);
inline gfx::ComputeHandle createHybridAoWeighted(gfx::Device& dev){
 if(!hybridAoComputeBackend(dev,4))return {};
 return compute::createPipeline(dev,compute::ao_screen::sums(),"Weighted AO and bent normal");
}
bool dispatchHybridAoWeighted(gfx::Device& dev,gfx::ComputeHandle p,HybridLightingBuffer evidence,HybridLightingBuffer rays,HybridLightingBuffer ranges,HybridLightingBuffer output,const uint32_t (&counts)[4],uint64_t budget);
// Dedicated evidence ABI: known, occluded or fractional mode (2),
// certified nearest distance or bounded visibility, conflict. Host must populate; not interchangeable with SDF evidence.
// Bent direction is a visibility-weighted cosine-sample estimate.
}
