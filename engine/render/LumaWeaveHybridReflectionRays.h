#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_surface.h"
#include "LumaWeaveHybridLightingDispatch.h"
namespace nemi::render::hybrid {
struct alignas(16) HybridReflectionReceiver {
 float positionMax[4],normalRoughness[4],viewEpsilon[4],randomBias[4]; // xi.xy, origin bias z
};
struct alignas(16) HybridReflectionSample {float directionPdf[4];};
static_assert(sizeof(HybridReflectionReceiver)==64);
static_assert(sizeof(HybridReflectionSample)==16);
inline gfx::ComputeHandle createHybridReflectionRays(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::mixed_surface::mirrorRays(),
  "GGX reflection rays");
}
inline bool dispatchHybridReflectionRays(gfx::Device& dev,gfx::ComputeHandle p,HybridLightingBuffer receivers,HybridLightingBuffer rays,HybridLightingBuffer samples,uint32_t count,uint64_t budget){
 if(!p.valid()||!dev.gpuHealthy()||!dev.supportsCompute()||!count||count>budget||
 !receivers.handle.valid()||!rays.handle.valid()||!samples.handle.valid()||
 receivers.handle.id==rays.handle.id||receivers.handle.id==samples.handle.id||rays.handle.id==samples.handle.id||
 count>receivers.bytes/sizeof(HybridReflectionReceiver)||count>rays.bytes/sizeof(SdfVolumeGpuRay)||count>samples.bytes/sizeof(HybridReflectionSample))return false;
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 dev.setComputeBuffer(0,receivers.handle);dev.setComputeBuffer(1,rays.handle);dev.setComputeBuffer(2,samples.handle);
 uint32_t u[4]={count,0,0,0};dev.setComputeUniforms(u,sizeof u);return dev.dispatchChecked(count);
}
// Rejected samples have zero PDF and invalid ray. Host supplies regional
// receivers and random samples, orders dispatches and preserves zero contributions.
}
