#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/probe_light.h"
#include "LumaWeaveDdgiSpatialGpu.h"
#include "LumaWeaveDdgiUpdatePass.h"
namespace nemi::render::hybrid {
inline gfx::ComputeHandle createDdgiHitQueryPipeline(gfx::Device& d){
 if(!d.supportsCompute()||!d.gpuHealthy()||(d.info().backend!=gfx::Backend::Metal&&d.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(d,compute::probe_light::hitQueries(),"DDGI hit queries");
}
inline bool dispatchDdgiHitQueries(gfx::Device& d,gfx::ComputeHandle pipeline,gfx::BufferHandle rays,gfx::BufferHandle hits,
 gfx::BufferHandle queries,uint32_t count,uint32_t capacity,uint32_t gridSlot,uint64_t revision){
 if(!pipeline.valid()||!count||count>capacity||count>UINT32_MAX/2||!revision||!d.gpuHealthy())return false;
 gfx::BufferHandle h[]={rays,hits,queries};
 for(int i=0;i<3;++i){if(!h[i].valid())return false;for(int j=0;j<i;++j)if(h[i].id==h[j].id)return false;}
 if(!d.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{d};
 for(int i=0;i<3;++i)d.setComputeBuffer(i,h[i]);
 uint32_t u[]={count,gridSlot,uint32_t(revision),uint32_t(revision>>32)};
 d.setComputeUniforms(u,sizeof u);return d.dispatchChecked(count,1);
}
// Callable provider for runDdgiUpdate; borrowed resources must share device and lifetime.
struct DdgiHitProvider {
 DdgiSpatialGpu& cache;
 gfx::ComputeHandle queryPipeline;
 gfx::BufferHandle queries;
 uint32_t capacity{},gridSlot{};
 uint64_t lighting{},maxOps{};
 float facing{0.5f};
 bool operator()(gfx::Device& d,const DdgiVolume& v,DdgiUpdateBatch batch,
 gfx::BufferHandle rays,gfx::BufferHandle hits,gfx::BufferHandle surfaces,uint32_t count){
  if(uint64_t(batch.probes)*batch.raysPerProbe!=count||!surfaces.valid()||
   surfaces.id==rays.id||surfaces.id==hits.id||surfaces.id==queries.id)return false;
  return dispatchDdgiHitQueries(d,queryPipeline,rays,hits,queries,count,capacity,gridSlot,v.revision())&&
   cache.dispatch(queries,surfaces,count,capacity,v.desc().grid,gridSlot,v.revision(),lighting,facing,maxOps);
 }
};
}
