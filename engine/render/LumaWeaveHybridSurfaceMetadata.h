#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_surface.h"
#include "LumaWeaveHybridAttributionBvh.h"
#include "LumaWeaveHybridSurfaceMaterials.h"
namespace nemi::render::hybrid {
struct alignas(16) HybridTriangleMetadata {
 float uv01[4],uv2[4],normal0[4],normal1[4],normal2[4];
 uint32_t entity[4],geometry[4],material[4],materialIdentity[4];
};
struct alignas(16) HybridSurfaceMetadataResult {
 float uvDistance[4],normal[4];
 uint32_t entity[4],geometry[4];
 HybridSurfaceMaterialQuery material;
};
static_assert(sizeof(HybridTriangleMetadata)==144);
static_assert(sizeof(HybridSurfaceMetadataResult)==96);
inline gfx::ComputeHandle createHybridMetadata(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::mixed_surface::places(),
  "Surface metadata");
}
inline bool dispatchHybridMetadata(gfx::Device& dev,gfx::ComputeHandle p,HybridLightingBuffer hits,HybridLightingBuffer metadata,HybridLightingBuffer results,uint32_t count,uint32_t triangles,uint64_t budget){
 if(!p.valid()||!dev.gpuHealthy()||!dev.supportsCompute()||!count||!triangles||count>budget)return false;
 HybridLightingBuffer b[]={hits,metadata,results};uint64_t sizes[]={uint64_t(count)*32,uint64_t(triangles)*144,uint64_t(count)*96};
 for(unsigned i=0;i<3;++i){if(!b[i].handle.valid()||b[i].bytes<sizes[i])return false;for(unsigned j=0;j<i;++j)if(b[i].handle.id==b[j].handle.id)return false;}
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 for(unsigned i=0;i<3;++i)dev.setComputeBuffer(i,b[i].handle);
 uint32_t u[4]={count,triangles,0,0};dev.setComputeUniforms(u,sizeof u);return dev.dispatchChecked(count);
}
// Metadata must follow packed BVH triangle order and immutable snapshot.
// Normals are supplied in regional coordinates. No nearest-hit certification.
}
