#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_surface.h"
#include "LumaWeaveHybridLightingDispatch.h"
namespace nemi::render::hybrid {
struct alignas(16) HybridSurfaceMaterial {
 float baseMetal[4],emissionRoughness[4];
 uint32_t identity[4]; // generation low/high, revision low/high
};
struct alignas(16) HybridSurfaceMaterialQuery {
 uint32_t address[4]; // material index, certified nearest hit, reserved
 uint32_t identity[4];
};
struct alignas(16) HybridSurfaceMaterialResult {
 float baseMetal[4],emissionRoughness[4];
 uint32_t validity[4];
};
static_assert(sizeof(HybridSurfaceMaterial)==48);
static_assert(sizeof(HybridSurfaceMaterialQuery)==32);
static_assert(sizeof(HybridSurfaceMaterialResult)==48);
inline gfx::ComputeHandle createHybridMaterialLookup(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::mixed_surface::materialsOf(),
  "Hybrid surface materials");
}
inline bool dispatchHybridMaterialLookup(gfx::Device& dev,gfx::ComputeHandle p,HybridLightingBuffer materials,HybridLightingBuffer queries,HybridLightingBuffer results,uint32_t count,uint32_t materialCount,uint64_t budget){
 if(!p.valid()||!dev.gpuHealthy()||!dev.supportsCompute()||!count||!materialCount||count>budget||
 !materials.handle.valid()||!queries.handle.valid()||!results.handle.valid()||
 materials.handle.id==queries.handle.id||materials.handle.id==results.handle.id||queries.handle.id==results.handle.id||
 materialCount>materials.bytes/sizeof(HybridSurfaceMaterial)||count>queries.bytes/sizeof(HybridSurfaceMaterialQuery)||count>results.bytes/sizeof(HybridSurfaceMaterialResult))return false;
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 dev.setComputeBuffer(0,materials.handle);dev.setComputeBuffer(1,queries.handle);dev.setComputeBuffer(2,results.handle);
 uint32_t u[4]={count,materialCount,0,0};dev.setComputeUniforms(u,sizeof u);return dev.dispatchChecked(count);
}
// Host supplies certified nearest-hit material identity from geometry.
// SDF distance alone cannot establish material identity. Constant PBR
// parameters only; textured surface evaluation requires UV and texture data.
}
