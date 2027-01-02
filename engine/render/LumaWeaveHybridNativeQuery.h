#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/render/shaders/generated/ray_asks.h"
#include "LumaWeaveHybridLightingDispatch.h"
namespace nemi::render::hybrid {
struct alignas(16) HybridNativeHit {float distanceBary[4];uint32_t status[4];};
static_assert(sizeof(HybridNativeHit)==32);
// status: 0 unknown, 1 candidate hit, 2 candidate miss; instance, primitive.
// Candidate geometry only. Force opaque semantics: never certify alpha-tested
// or transmissive hits. Miss requires independent TLAS coverage certification.
// Pipeline creation and resource layout binding follow in native adapter.

inline gfx::ComputeHandle createHybridNativeQuery(gfx::Device& dev){
#if defined(__EMSCRIPTEN__)
 (void)dev;return {};
#else
 if(!dev.gpuHealthy()||!dev.supportsCompute()||!dev.info().rayTracing||
 (dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::ray_asks::triangles(),"Hybrid native triangle query");
#endif
}
bool dispatchHybridNativeQuery(gfx::Device& dev,gfx::ComputeHandle p,gfx::AccelerationStructureHandle tlas,
 HybridLightingBuffer rays,HybridLightingBuffer hits,uint32_t count,uint32_t mask,uint64_t budget);   // engine/fledge/mixed_rays.fdg
// Host owns TLAS snapshot and lifetime; ray budget is not traversal budget.
}
