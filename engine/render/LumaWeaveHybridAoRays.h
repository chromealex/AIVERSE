#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/ao_screen.h"
#include "LumaWeaveHybridLightingDispatch.h"
#include "LumaWeaveHybridAoComputeBackend.h"
namespace nemi::render::hybrid {
struct alignas(16) HybridAoReceiver {float positionRadius[4],normalBias[4],settings[4];};
static_assert(sizeof(HybridAoReceiver)==48);
inline gfx::ComputeHandle createHybridAoRays(gfx::Device& dev){
 if(!hybridAoComputeBackend(dev,3))return {};
 return compute::createPipeline(dev,compute::ao_screen::spread(),"Hybrid AO rays");
}
bool dispatchHybridAoRays(gfx::Device& dev,gfx::ComputeHandle p,HybridLightingBuffer receivers,HybridLightingBuffer rays,HybridLightingBuffer ranges,uint32_t count,uint32_t perReceiver,uint32_t frame,uint64_t budget);
// Invalid receivers emit invalid rays; downstream must preserve unknown.
// Equal-weight cosine hemisphere samples, frame-rotated azimuth.
}
