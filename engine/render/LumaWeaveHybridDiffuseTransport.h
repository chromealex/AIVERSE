#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_rays.h"
#include "LumaWeaveHybridProbeFeedback.h"
namespace nemi::render::hybrid {
struct alignas(16) HybridDiffuseSurface {
 float baseMetal[4],emission[4],directIrradiance[4],previousIrradiance[4];
 uint32_t validity[4]; // certified surface, direct valid, previous valid, reserved
};
static_assert(sizeof(HybridDiffuseSurface)==80);
struct alignas(16) HybridDiffuseParams{uint32_t counts[4];float settings[4];};
inline gfx::ComputeHandle createHybridDiffuseTransport(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::mixed_rays::sentOn(),
  "GI diffuse transport");
}
inline bool dispatchHybridDiffuseTransport(gfx::Device& dev,gfx::ComputeHandle p,HybridLightingBuffer in,HybridLightingBuffer out,const HybridDiffuseParams& u,uint64_t budget){
 uint64_t n=u.counts[0];float gain=u.settings[0],cap=u.settings[1];
 if(!p.valid()||!dev.gpuHealthy()||!dev.supportsCompute()||!in.handle.valid()||!out.handle.valid()||in.handle.id==out.handle.id||
 !n||n>budget||n>in.bytes/sizeof(HybridDiffuseSurface)||n>out.bytes/16||
 !(gain>=0&&gain<1)||!(cap>0&&cap<=1e20f))return false;
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 dev.setComputeBuffer(0,in.handle);dev.setComputeBuffer(1,out.handle);dev.setComputeUniforms(&u,sizeof u);return dev.dispatchChecked(uint32_t(n));
}
// Inputs are irradiance (not directional radiance), linear HDR and previous
// immutable bounce snapshot. Host must supply certified surface/material,
// visibility and irradiance integration; gain/cap are stability controls,
// not proof of convergence for arbitrary host estimators.
}
