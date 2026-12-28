#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_surface.h"
#include "LumaWeaveHybridAoWeighted.h"
namespace nemi::render::hybrid {
struct alignas(16) HybridOcclusionCompositeInput {
 float indirectDiffuse[4],directLight[4],existing[4],ao[4],contact[4];
 uint32_t validity[4]; // decomposition, AO, contact, reserved
};
struct alignas(16) HybridOcclusionCompositeOutput {float indirectDiffuse[4],directLight[4];};
static_assert(sizeof(HybridOcclusionCompositeInput)==96);
static_assert(sizeof(HybridOcclusionCompositeOutput)==32);
struct alignas(16) HybridOcclusionCompositeParams{uint32_t counts[4];float strength[4];};
inline gfx::ComputeHandle createHybridOcclusionComposite(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::mixed_surface::darken(),
  "Hybrid occlusion composite");
}
inline bool dispatchHybridOcclusionComposite(gfx::Device& dev,gfx::ComputeHandle p,HybridLightingBuffer in,HybridLightingBuffer out,const HybridOcclusionCompositeParams& u,uint64_t budget){
 uint32_t n=u.counts[0];
 if(!p.valid()||!dev.gpuHealthy()||!dev.supportsCompute()||!n||n>budget||!in.handle.valid()||!out.handle.valid()||in.handle.id==out.handle.id||n>in.bytes/96||n>out.bytes/32||!(u.strength[0]>=0&&u.strength[0]<=1&&u.strength[1]>=0&&u.strength[1]<=1))return false;
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 dev.setComputeBuffer(0,in.handle);dev.setComputeBuffer(1,out.handle);dev.setComputeUniforms(&u,sizeof u);return dev.dispatchChecked(n);
}
// Per-light direct contribution only; never multiply the whole HDR scene.
// min shadow fusion is a heuristic, not joint visibility integration.
// Host certifies unoccluded decomposition and preserves original lighting
// when decomposition is unavailable. Invalid decomposition output is passthrough.
}
