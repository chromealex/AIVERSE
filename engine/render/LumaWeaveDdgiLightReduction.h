#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/probe_lamps.h"
#include "LumaWeaveDdgiShadowResolve.h"
namespace nemi::render::hybrid {
inline gfx::ComputeHandle createDdgiLightReductionPipeline(gfx::Device& d){
 if(!d.supportsCompute()||!d.gpuHealthy()||(d.info().backend!=gfx::Backend::Metal&&d.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(d,compute::probe_lamps::sumUp(),"DDGI irradiance reduction");
}
inline bool dispatchDdgiLightReduction(gfx::Device& d,gfx::ComputeHandle pipeline,gfx::BufferHandle candidates,
 gfx::BufferHandle visibility,gfx::BufferHandle output,uint32_t surfaces,uint32_t lights,
 uint32_t candidateCapacity,uint32_t visibilityCapacity,uint32_t outputCapacity,uint64_t maxPairs){
 uint64_t pairs=uint64_t(surfaces)*lights;
 if(!pipeline.valid()||!pairs||pairs>UINT32_MAX||pairs>maxPairs||pairs>candidateCapacity||
 pairs>visibilityCapacity||uint64_t(surfaces)*2>outputCapacity||!d.gpuHealthy())return false;
 gfx::BufferHandle h[]={candidates,visibility,output};
 for(int i=0;i<3;++i){if(!h[i].valid())return false;for(int j=0;j<i;++j)if(h[i].id==h[j].id)return false;}
 if(!d.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{d};
 for(int i=0;i<3;++i)d.setComputeBuffer(i,h[i]);
 uint32_t u[]={surfaces,lights,0,0};d.setComputeUniforms(u,sizeof u);return d.dispatchChecked(surfaces,1);
}
}
