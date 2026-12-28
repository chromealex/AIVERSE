#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_surface.h"
#include "LumaWeaveHybridSurfaceMaterials.h"
namespace nemi::render::hybrid {
struct alignas(16) HybridPbrInput {
 float baseFactor[4],emissionMetal[4],roughAoNormalAlpha[4];
 float baseSample[4],ormSample[4],emissionSample[4],normalSample[4];
 float normal[4],tangent[4];
 uint32_t validity[4]; // certified surface, required mask, available mask, reserved
};
struct alignas(16) HybridPbrOutput {
 float baseMetal[4],emissionRoughness[4],normalAo[4],alpha[4];
 uint32_t validity[4];
};
static_assert(sizeof(HybridPbrInput)==160);
static_assert(sizeof(HybridPbrOutput)==80);
inline gfx::ComputeHandle createHybridPbrEvaluate(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::mixed_surface::surfaces(),
  "Hybrid PBR evaluate");
}
inline bool dispatchHybridPbrEvaluate(gfx::Device& dev,gfx::ComputeHandle p,HybridLightingBuffer in,HybridLightingBuffer out,uint32_t count,uint64_t budget){
 if(!p.valid()||!dev.gpuHealthy()||!dev.supportsCompute()||!count||count>budget||!in.handle.valid()||!out.handle.valid()||in.handle.id==out.handle.id||count>in.bytes/sizeof(HybridPbrInput)||count>out.bytes/sizeof(HybridPbrOutput))return false;
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 dev.setComputeBuffer(0,in.handle);dev.setComputeBuffer(1,out.handle);uint32_t u[4]={count,0,0,0};dev.setComputeUniforms(u,sizeof u);return dev.dispatchChecked(count);
}
// Linear base/emission samples, ORM=occlusion/roughness/metallic.
// Host certifies texture availability, tangent frame and surface identity.
// Alpha is output only; cutout continuation and transmission not implemented.
}
