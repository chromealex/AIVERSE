#pragma once
#include "LumaWeaveSdfRuntime.h"
#include "LumaWeaveHybridFallbackDispatch.h"
#include "LumaWeaveHybridFallbackArgs.h"
namespace aiverse::render::hybrid {
// Borrowed resources and pipelines must survive the current GPU submission.
// The caller owns ray export and must invalidate outputs on any failure.
inline bool runHybridFallback(gfx::Device& d,SparseSdfRuntime& sdf,
 gfx::ComputeHandle compact,gfx::ComputeHandle argsPipeline,gfx::ComputeHandle trace,
 gfx::TextureHandle screen,gfx::BufferHandle rays,gfx::BufferHandle queue,
 gfx::BufferHandle counter,gfx::BufferHandle args,gfx::BufferHandle hits,
 uint32_t width,uint32_t height,uint32_t capacity,uint64_t rayCapacity,
 uint32_t queueCapacity,uint32_t hitCapacity,float confidence,
 FallbackTraceUniforms uniforms,uint64_t maxRaySteps,uint64_t frame){
 if(!trace.valid()||!hits.valid()||!capacity||capacity>hitCapacity||
 !uniforms.limits[0]||uniforms.limits[0]>256||
 uint64_t(capacity)*uniforms.limits[0]>maxRaySteps)return false;
 gfx::BufferHandle handles[]={rays,queue,counter,hits,args};
 for(int i=0;i<5;++i)if(handles[i].valid())for(int j=0;j<i;++j)
  if(handles[j].valid()&&handles[i].id==handles[j].id)return false;
 if(!dispatchFallbackQueue(d,compact,screen,rays,queue,counter,width,height,capacity,rayCapacity,queueCapacity,confidence))return false;
 gfx::BufferHandle indirect{};
 if(args.valid()&&argsPipeline.valid()&&d.supportsGpuComputeIndirect()){
  if(!dispatchFallbackArgs(d,argsPipeline,counter,args,capacity))return false;
  indirect=args;
 }
 uniforms.counts[0]=capacity;
 return sdf.traceFallback(trace,queue,counter,hits,indirect,uniforms,queueCapacity,hitCapacity,maxRaySteps,frame);
}
}
