#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_surface.h"
#include "LumaWeaveHybridReflectionFrame.h"
namespace nemi::render::hybrid {
inline gfx::ComputeHandle createHybridReflectionPack(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::mixed_surface::mirrorInputs(),
  "Reflection input packing");
}
inline bool dispatchHybridReflectionPack(gfx::Device& dev,gfx::ComputeHandle p,HybridLightingBuffer receivers,HybridLightingBuffer resolved,HybridLightingBuffer materials,HybridLightingBuffer samples,HybridLightingBuffer output,uint32_t count,uint64_t budget){
 HybridLightingBuffer b[]={receivers,resolved,materials,samples,output};
 const size_t stride[]={sizeof(HybridReflectionReceiver),sizeof(HybridLightingOutput),16,sizeof(HybridReflectionSample),sizeof(HybridReflectionResolveInput)};
 if(!p.valid()||!dev.gpuHealthy()||!dev.supportsCompute()||!count||count>budget)return false;
 for(unsigned i=0;i<5;++i){if(!b[i].handle.valid()||count>b[i].bytes/stride[i])return false;for(unsigned j=0;j<i;++j)if(b[i].handle.id==b[j].handle.id)return false;}
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 for(unsigned i=0;i<5;++i)dev.setComputeBuffer(i,b[i].handle);
 uint32_t u[4]={count,0,0,0};dev.setComputeUniforms(u,sizeof u);return dev.dispatchChecked(count);
}
template<class Order>
bool encodeHybridReflectionLighting(gfx::Device& dev,gfx::ComputeHandle evidence,gfx::ComputeHandle lighting,gfx::ComputeHandle pack,
 const HybridReflectionFrameBuffers& b,HybridLightingBuffer hits,HybridLightingBuffer sdf,HybridLightingBuffer incident,HybridLightingBuffer resolved,HybridLightingBuffer materials,uint32_t count,uint64_t budget,Order order){
 if(!count||count>budget/3)return false;
 HybridLightingBuffer all[]={b.receivers,b.rays,b.samples,b.resolveInputs,b.output,hits,sdf,incident,resolved,materials};
 for(unsigned i=0;i<10;++i){if(!all[i].handle.valid())return false;for(unsigned j=0;j<i;++j)if(all[i].handle.id==all[j].handle.id)return false;}
 return dispatchHybridLightingResolve(dev,evidence,true,hits,{},sdf,count,count)&&order()&&
 dispatchHybridLightingResolve(dev,lighting,false,incident,sdf,resolved,count,count)&&order()&&
 dispatchHybridReflectionPack(dev,pack,b.receivers,resolved,materials,b.samples,b.resolveInputs,count,count)&&order();
}
// Host supplies matching SDF hits and incident screen/cache/environment
// radiance, receiver material values, real barriers and resource leases.
}
