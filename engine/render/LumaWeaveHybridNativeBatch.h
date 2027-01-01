#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_rays.h"
#include "LumaWeaveHybridTraceFrame.h"
namespace nemi::render::hybrid {
struct alignas(16) HybridNativePackParams {uint32_t counts[4];float settings[4];};
// counts: rays, certified material records, complete coverage, reserved.
// settings.x: certified absolute distance error.
inline gfx::ComputeHandle createHybridNativePack(gfx::Device& dev){
 if(!dev.gpuHealthy()||!dev.supportsCompute()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::mixed_rays::hardwareAnswers(),
  "Hybrid native evidence packing");
}
bool dispatchHybridNativePack(gfx::Device& dev,gfx::ComputeHandle p,const HybridTraceFrameBuffers& b,const HybridNativePackParams& u,uint64_t budget);   // engine/fledge/mixed_rays.fdg
bool encodeHybridNativeBatch(gfx::Device& dev,const RtFrameResources& scene,gfx::ComputeHandle query,gfx::ComputeHandle pack,gfx::ComputeHandle fuse,const HybridTraceFrameBuffers& b,const HybridNativePackParams& u,uint64_t budget,const HybridOrder& order);
// Native-only batch. Complete coverage must include material semantics,
// excluded transmission policy, ray region and current scene snapshot.
// Default zero certification produces unknown, never false visibility.
}
