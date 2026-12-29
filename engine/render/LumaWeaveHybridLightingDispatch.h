#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/field_trace.h"
#include "engine/compute/shaders/generated/mixed_rays.h"
#include "LumaWeaveHybridLightingResolver.h"
namespace nemi::render::hybrid {
inline gfx::ComputeHandle createHybridLightingResolve(gfx::Device& dev,bool evidence){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,evidence?compute::field_trace::answers():compute::mixed_rays::lightOf(),
  evidence?"SDF evidence":"Hybrid lighting");
}
struct HybridLightingBuffer {gfx::BufferHandle handle{};uint64_t bytes{};};
bool dispatchHybridLightingResolve(gfx::Device& dev,gfx::ComputeHandle pipeline,bool evidence,
 HybridLightingBuffer input,HybridLightingBuffer sdf,HybridLightingBuffer output,uint32_t count,uint64_t budget);   // engine/fledge/mixed_rays.fdg
}
