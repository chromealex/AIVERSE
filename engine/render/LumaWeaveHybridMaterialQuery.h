#pragma once
#include "LumaWeaveHybridNativeQuery.h"
#include "RtReflections.h"
#include "engine/compute/Pipeline.h"
#include "engine/render/shaders/generated/ray_asks.h"
namespace nemi::render::hybrid {
inline gfx::ComputeHandle createHybridMaterialQuery(gfx::Device& dev,uint32_t capacity){
#if defined(__EMSCRIPTEN__)
 (void)dev;(void)capacity;return {};
#else
 if(!dev.gpuHealthy()||!dev.supportsCompute()||!dev.info().rayTracing||!capacity)return {};
 auto caps=dev.textureTableCaps();if(!caps.supported||capacity>caps.maxTextures)return {};
 return compute::createPipeline(dev,compute::withTextures(compute::ray_asks::thingsMet(),capacity),"Hybrid material query");
#endif
}
bool dispatchHybridMaterialQuery(gfx::Device& dev,gfx::ComputeHandle p,const RtFrameResources& scene,HybridLightingBuffer rays,HybridLightingBuffer hits,uint32_t count,uint64_t budget);   // engine/fledge/mixed_rays.fdg
// Opaque + cutout mask only. Caller certifies all table records and texture
// indices, residency, coverage and snapshot; skipped invalid records are
// not certified misses. Transmission is excluded. No native frame hook.
}
