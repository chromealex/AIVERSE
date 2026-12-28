#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/probe_lamps.h"
#include "LumaWeaveDdgiLightReduction.h"
namespace nemi::render::hybrid {
inline gfx::ComputeHandle createDdgiLightAccumulationPipeline(gfx::Device& d,bool publish){
 if(!d.supportsCompute()||!d.gpuHealthy()||(d.info().backend!=gfx::Backend::Metal&&d.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(d,publish?compute::probe_lamps::publish():compute::probe_lamps::addSums(),"DDGI light accumulation");
}
inline bool dispatchDdgiLightAccumulation(gfx::Device& d,gfx::ComputeHandle pipeline,gfx::BufferHandle batch,gfx::BufferHandle accum,
 uint32_t first,uint32_t count,uint32_t batchFloat4Capacity,uint32_t accumFloat4Capacity,bool reset){
 if(!pipeline.valid()||!batch.valid()||!accum.valid()||batch.id==accum.id||!count||
 uint64_t(count)*2>batchFloat4Capacity||(uint64_t(first)+count)*2>accumFloat4Capacity||!d.gpuHealthy())return false;
 if(!d.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{d};
 d.setComputeBuffer(0,batch);d.setComputeBuffer(1,accum);
 uint32_t u[]={first,count,reset?1u:0u,0};d.setComputeUniforms(u,sizeof u);return d.dispatchChecked(count,1);
}
inline bool dispatchDdgiLightPublication(gfx::Device& d,gfx::ComputeHandle pipeline,gfx::BufferHandle accum,gfx::BufferHandle source,gfx::BufferHandle dst,
 uint32_t first,uint32_t count,uint32_t accumFloat4Capacity,uint32_t surfaceCapacity){
 uint64_t endIndex=uint64_t(first)+count;
 if(!pipeline.valid()||!count||endIndex>surfaceCapacity||endIndex*2>accumFloat4Capacity||!d.gpuHealthy())return false;
 gfx::BufferHandle h[]={accum,source,dst};
 for(int i=0;i<3;++i){if(!h[i].valid())return false;for(int j=0;j<i;++j)if(h[i].id==h[j].id)return false;}
 if(!d.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{d};
 for(int i=0;i<3;++i)d.setComputeBuffer(i,h[i]);
 uint32_t u[]={first,count,0,0};d.setComputeUniforms(u,sizeof u);return d.dispatchChecked(count,1);
}
}
