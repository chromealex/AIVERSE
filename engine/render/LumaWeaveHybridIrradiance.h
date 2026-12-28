#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_probes.h"
#include "LumaWeaveHybridDiffuseTransport.h"
namespace nemi::render::hybrid {
struct alignas(16) HybridIrradianceQuery {
 float normal[4];
 uint32_t identity[4]; // revision low/high, frame, max age
 uint32_t range[4]; // candidate offset/count
};
static_assert(sizeof(HybridIrradianceQuery)==48);
inline gfx::ComputeHandle createHybridIrradiance(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::mixed_probes::fallsFromProbes(),
  "GI irradiance");
}
inline bool dispatchHybridIrradiance(gfx::Device& dev,gfx::ComputeHandle p,HybridLightingBuffer probes,HybridLightingBuffer queries,HybridLightingBuffer candidates,HybridLightingBuffer output,const uint32_t (&counts)[4],uint64_t budget){
 static_assert(sizeof(HybridIrradianceQuery)==sizeof(HybridProbeQuery));
 return dispatchHybridProbeSample(dev,p,probes,queries,candidates,output,counts,budget);
}
// Six-axis cosine-weighted approximation, exact for constant radiance only
// (below clamp). Not an unbiased hemisphere integral. Host supplies spatial
// candidates, independently established visibility and consistent revisions.
}
