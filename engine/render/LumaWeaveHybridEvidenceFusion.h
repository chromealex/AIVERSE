#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_rays.h"
#include "LumaWeaveHybridNativeQuery.h"
#include <cmath>
namespace nemi::render::hybrid {
struct alignas(16) HybridTraceEvidence {
 float interval[4]; // certified nearest distance bounds, unused
 uint32_t flags[4]; // known, occluded, nearest certified, conflict
};
static_assert(sizeof(HybridTraceEvidence)==32);
inline gfx::ComputeHandle createHybridEvidenceFusion(gfx::Device& dev){
 if(!dev.gpuHealthy()||!dev.supportsCompute()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::mixed_rays::fuse(),
  "Hybrid evidence fusion");
}
inline bool dispatchHybridEvidenceFusion(gfx::Device& dev,gfx::ComputeHandle p,HybridLightingBuffer in,HybridLightingBuffer out,uint32_t count,uint64_t budget){
 if(!p.valid()||!dev.gpuHealthy()||!dev.supportsCompute()||!count||count>UINT32_MAX/4||count>budget/4||!in.handle.valid()||!out.handle.valid()||in.handle.id==out.handle.id||count>in.bytes/128||count>out.bytes/32)return false;
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 dev.setComputeBuffer(0,in.handle);dev.setComputeBuffer(1,out.handle);uint32_t u[4]={count,0,0,0};dev.setComputeUniforms(u,sizeof u);return dev.dispatchChecked(count);
}
// Four records per ray: screen, native, SDF, BVH. Missing sources zeroed.
// Host certifies identical ray, scene snapshot, material semantics and
// complete coverage for clear/nearest claims. Cache/environment are radiance
// sources, not geometry evidence. Conflict never becomes a certified miss.
}
