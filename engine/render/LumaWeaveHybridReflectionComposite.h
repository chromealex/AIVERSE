#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_surface.h"
#include "LumaWeaveHybridLightingDispatch.h"
namespace nemi::render::hybrid {
struct alignas(16) HybridReflectionCompositeInput {
 float scene[4],existingSpecular[4],hybridSpecular[4];
 uint32_t validity[4]; // certified decomposition, hybrid valid, reserved
};
static_assert(sizeof(HybridReflectionCompositeInput)==64);
struct alignas(16) HybridReflectionCompositeParams{uint32_t counts[4];float settings[4];};
inline gfx::ComputeHandle createHybridReflectionComposite(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::mixed_surface::mirrorInto(),
  "Hybrid HDR specular replacement");
}
inline bool dispatchHybridReflectionComposite(gfx::Device& dev,gfx::ComputeHandle p,HybridLightingBuffer in,HybridLightingBuffer out,const HybridReflectionCompositeParams& u,uint64_t budget){
 uint32_t n=u.counts[0];
 if(!p.valid()||!dev.gpuHealthy()||!dev.supportsCompute()||!n||n>budget||!(u.settings[0]>=0&&u.settings[0]<=1)||!in.handle.valid()||!out.handle.valid()||in.handle.id==out.handle.id||n>in.bytes/64||n>out.bytes/16)return false;
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 dev.setComputeBuffer(0,in.handle);dev.setComputeBuffer(1,out.handle);dev.setComputeUniforms(&u,sizeof u);return dev.dispatchChecked(n);
}
// ExistingSpecular must be the exact replaceable indirect specular term
// already included in scene, not direct specular. All values share linear
// HDR exposure. Unknown decomposition preserves scene. Host packs inputs
// and publishes before tone mapping; no native PRISMA call site here.
}
