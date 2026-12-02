#pragma once
#include "LumaWeaveSdfGpuKernel.h"
#include "LumaWeaveSdfGpuBuffers.h"
namespace aiverse::render::hybrid {
inline gfx::ComputeHandle createSdfTracePipeline(gfx::Device& d){
 if(!d.supportsCompute()||!d.gpuHealthy()||
 (d.info().backend!=gfx::Backend::Metal&&d.info().backend!=gfx::Backend::Vulkan))return {};
 auto m=sdfGpuKernelSource(true),g=sdfGpuKernelSource(false);
 gfx::ComputeDesc desc{};desc.msl=m.c_str();desc.glsl=g.c_str();
 desc.label="LumaWeave SDF batch trace";desc.vulkanLayout=gfx::VulkanComputeLayout::TextureResources;
 return d.createCompute(desc);
}
inline gfx::BufferHandle allocateSdfRayBuffer(gfx::Device& d,uint32_t count,uint64_t budget,bool output){
 uint64_t bytes=uint64_t(count)*32;
 if(!count||bytes>budget||bytes>SIZE_MAX||!d.gpuHealthy())return {};
 gfx::BufferDesc desc{};desc.type=gfx::BufferType::Storage;desc.usage=gfx::Usage::Dynamic;
 desc.size=size_t(bytes);desc.label=output?"SDF hits":"SDF rays";
 return d.createBuffer(desc);
}
// Caller owns ray/hit capacity and lifetime and marks all referenced residency slots.
// A failed dispatch invalidates output; encoded partial work still needs a fence.
inline bool dispatchSdfTrace(gfx::Device& d,gfx::ComputeHandle pipeline,SdfGpuBuffers& pool,
 uint32_t version,gfx::BufferHandle rays,gfx::BufferHandle hits,uint32_t rayCapacity,
 uint32_t pageCapacity,uint32_t brickCapacity,const SdfGpuTraceUniforms& u,uint64_t maxRaySteps){
 if(!pipeline.valid()||!rays.valid()||!hits.valid()||rays.id==hits.id||
 !pool.brickBuffer().valid()||!pool.pageBuffer(version).valid()||
 rays.id==pool.brickBuffer().id||hits.id==pool.brickBuffer().id||
 rays.id==pool.pageBuffer(version).id||hits.id==pool.pageBuffer(version).id||
 !u.counts[0]||u.counts[0]>rayCapacity||!u.counts[1]||u.counts[1]>16||
 pageCapacity<2||(pageCapacity&(pageCapacity-1))||u.counts[2]!=pageCapacity-1||
 !brickCapacity||brickCapacity>UINT32_MAX/256u||u.counts[3]!=brickCapacity||
 !u.limits[0]||u.limits[0]>256||uint64_t(u.counts[0])*u.limits[0]>maxRaySteps||
 !d.gpuHealthy())return false;
 for(float p:u.params)if(!std::isfinite(p))return false;
 if(u.params[0]<=0||u.params[1]<=0||u.params[2]<=0||u.params[3]<0)return false;
 for(uint32_t l=0;l<u.counts[1];++l){
  for(float p:u.levels[l])if(!std::isfinite(p))return false;
  if(u.levels[l][3]<=0)return false;
 }
 if(!pool.markUsed(version)||!d.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{d};
 d.setComputeBuffer(0,pool.pageBuffer(version));d.setComputeBuffer(1,pool.brickBuffer());
 d.setComputeBuffer(2,rays);d.setComputeBuffer(3,hits);
 d.setComputeUniforms(&u,sizeof u);
 return d.dispatchChecked(u.counts[0],1);
}
}
