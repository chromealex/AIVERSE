#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_surface.h"
#include "LumaWeaveHybridLightingDispatch.h"
namespace nemi::render::hybrid {
struct alignas(16) HybridAttributionHit {float distanceBary[4];uint32_t status[4];};
static_assert(sizeof(HybridAttributionHit)==32);
inline gfx::ComputeHandle createHybridAttributionBvh(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::mixed_surface::nearest(),
  "Surface BVH attribution");
}
inline bool dispatchHybridAttributionBvh(gfx::Device& dev,gfx::ComputeHandle p,HybridLightingBuffer triangles,HybridLightingBuffer nodes,HybridLightingBuffer rays,HybridLightingBuffer hits,const uint32_t (&counts)[4],uint64_t budget){
 if(!p.valid()||!dev.gpuHealthy()||!dev.supportsCompute()||!counts[0]||!counts[1]||!counts[2]||!counts[3]||counts[0]>budget/8/counts[3])return false;
 HybridLightingBuffer b[]={triangles,nodes,rays,hits};uint64_t required[]={uint64_t(counts[1])*48,uint64_t(counts[2])*48,uint64_t(counts[0])*32,uint64_t(counts[0])*32};
 for(unsigned i=0;i<4;++i){if(!b[i].handle.valid()||b[i].bytes<required[i])return false;for(unsigned j=0;j<i;++j)if(b[i].handle.id==b[j].handle.id)return false;}
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 for(unsigned i=0;i<4;++i)dev.setComputeBuffer(i,b[i].handle);
 dev.setComputeUniforms(counts,sizeof counts);return dev.dispatchChecked(counts[0]);
}
// Candidate only: status.x=1, status.y=packed triangle index. Zero is
// unknown, including exhausted traversal. Host certifies bounds, topology,
// numerical error and nearest hit before material attribution.
}
