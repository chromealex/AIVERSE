#pragma once
#include "LumaWeaveHybridFallbackTrace.h"
#include "LumaWeaveSdfGpuBuffers.h"
namespace aiverse::render::hybrid {
inline gfx::ComputeHandle createFallbackTracePipeline(gfx::Device& d){
 if(!d.supportsCompute()||!d.gpuHealthy()||(d.info().backend!=gfx::Backend::Metal&&d.info().backend!=gfx::Backend::Vulkan))return {};
 auto m=fallbackTraceSource(true),g=fallbackTraceSource(false);
 gfx::ComputeDesc desc{};desc.msl=m.c_str();desc.glsl=g.c_str();
 desc.label="LumaWeave SDF fallback trace";desc.vulkanLayout=gfx::VulkanComputeLayout::StorageUniforms;desc.storageUniformSlots=9;
 return d.createCompute(desc);
}
inline bool dispatchFallbackTrace(gfx::Device& d,gfx::ComputeHandle pipeline,SdfGpuBuffers& pool,uint32_t version,
 gfx::BufferHandle queue,gfx::BufferHandle counter,gfx::BufferHandle hits,gfx::BufferHandle args,
 const FallbackTraceUniforms& u,uint32_t queueCapacity,uint32_t hitCapacity,uint64_t maxRaySteps){
 if(!pipeline.valid()||!d.gpuHealthy()||!u.counts[0]||u.counts[0]>queueCapacity||u.counts[0]>hitCapacity||
 !u.counts[1]||u.counts[1]>16||!u.counts[3]||u.counts[3]>UINT32_MAX/256u||
 !u.limits[0]||u.limits[0]>256||uint64_t(u.counts[0])*u.limits[0]>maxRaySteps)return false;
 gfx::BufferHandle handles[]={pool.pageBuffer(version),pool.brickBuffer(),queue,counter,hits};
 for(int i=0;i<5;++i){if(!handles[i].valid()||(args.valid()&&args.id==handles[i].id))return false;
 for(int j=0;j<i;++j)if(handles[i].id==handles[j].id)return false;}
 for(float p:u.params)if(!std::isfinite(p))return false;
 if(u.params[0]<=0||u.params[1]<=0||u.params[2]<=0||u.params[3]<0)return false;
 for(uint32_t l=0;l<u.counts[1];++l){for(float p:u.levels[l])if(!std::isfinite(p))return false;if(u.levels[l][3]<=0)return false;}
 for(int i=0;i<3;++i){
  for(float p:u.rows[i])if(!std::isfinite(p))return false;
  for(int j=0;j<=i;++j){float dot=0;for(int k=0;k<3;++k)dot+=u.rows[i][k]*u.rows[j][k];
   if(std::abs(dot-(i==j?1.0f:0.0f))>0.001f)return false;}
 }
 if(!pool.markUsed(version)||!d.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{d};
 for(int i=0;i<5;++i)d.setComputeBuffer(i,handles[i]);
 d.setComputeUniforms(&u,sizeof u);
 if(args.valid()&&d.supportsGpuComputeIndirect())return d.dispatchGpuIndirect(args);
 return d.dispatchChecked(u.counts[0],1);
}
}
