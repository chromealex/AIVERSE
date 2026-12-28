#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_surface.h"
#include "LumaWeaveHybridReflectionRays.h"
namespace nemi::render::hybrid {
struct alignas(16) HybridReflectionResolveInput {
 float normalRoughness[4],view[4],baseMetal[4],directionPdf[4],radiance[4];
};
static_assert(sizeof(HybridReflectionResolveInput)==80);
struct alignas(16) HybridReflectionResolveParams{uint32_t counts[4];float settings[4];};
inline gfx::ComputeHandle createHybridReflectionResolve(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::mixed_surface::mirrorLight(),
  "GGX reflection resolve");
}
inline bool dispatchHybridReflectionResolve(gfx::Device& dev,gfx::ComputeHandle p,HybridLightingBuffer in,HybridLightingBuffer out,const HybridReflectionResolveParams& u,uint64_t budget){
 uint32_t n=u.counts[0];float cap=u.settings[0];
 if(!p.valid()||!dev.gpuHealthy()||!dev.supportsCompute()||!in.handle.valid()||!out.handle.valid()||in.handle.id==out.handle.id||!n||n>budget||n>in.bytes/sizeof(HybridReflectionResolveInput)||n>out.bytes/16||!(cap>0&&cap<=1e10f))return false;
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 dev.setComputeBuffer(0,in.handle);dev.setComputeBuffer(1,out.handle);dev.setComputeUniforms(&u,sizeof u);return dev.dispatchChecked(n);
}
// Linear HDR Monte Carlo contribution, not final composited color.
// Clamp introduces bias; zero-PDF samples contribute zero, not resampling.
}
