#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_rays.h"
#include "LumaWeaveHybridNativeAoFrame.h"
namespace nemi::render::hybrid {
inline gfx::ComputeHandle createHybridEvidenceConvert(gfx::Device& dev){
 if(!dev.gpuHealthy()||!dev.supportsCompute()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::mixed_rays::oneDistance(),
  "Hybrid AO evidence conversion");
}
bool dispatchHybridEvidenceConvert(gfx::Device& dev,gfx::ComputeHandle p,HybridLightingBuffer in,HybridLightingBuffer out,uint32_t count,float maxWidth,uint64_t budget);   // engine/fledge/mixed_rays.fdg
bool encodeHybridNativeAoGpu(gfx::Device& dev,HybridNativeRuntime& runtime,const RtFrameResources& scene,
 gfx::ComputeHandle generate,gfx::ComputeHandle convert,gfx::ComputeHandle resolve,
 HybridLightingBuffer receivers,HybridLightingBuffer ranges,HybridLightingBuffer evidence,HybridLightingBuffer output,
 uint32_t count,uint32_t samples,uint32_t frame,uint64_t completed,HybridNativePackParams params,float maxWidth,uint64_t budget,const HybridOrder& order);
// Midpoint is a bounded approximation (error <= maxWidth/2), not exact distance.
// Caller chooses tolerance and retains runtime lease through submission.
}
