#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_filter.h"
#include "LumaWeaveHybridTemporal.h"
namespace nemi::render::hybrid {
struct alignas(16) HybridAtrousParams {uint32_t counts[4];float settings[4];};
inline gfx::ComputeHandle createHybridAtrous(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::mixed_filter::smoothed(),
  "Hybrid variance atrous");
}
inline bool dispatchHybridAtrous(gfx::Device& dev,gfx::ComputeHandle p,HybridLightingBuffer guides,HybridLightingBuffer values,HybridLightingBuffer output,const HybridAtrousParams& u,uint64_t budget){
 uint64_t n=uint64_t(u.counts[0])*u.counts[1];uint32_t step=u.counts[2];
 if(!p.valid()||!dev.gpuHealthy()||!dev.supportsCompute()||!n||n>UINT32_MAX||n>budget/25||u.counts[0]>2147483000u||u.counts[1]>2147483000u||!step||step>64||(step&(step-1))||
 !(u.settings[0]>0&&u.settings[0]<=1&&u.settings[1]>0&&u.settings[1]<=256&&u.settings[2]>0&&u.settings[2]<=64&&u.settings[3]>0&&u.settings[3]<=1e10f))return false;
 HybridLightingBuffer b[]={guides,values,output};uint64_t sizes[]={n*64,n*16,n*16};
 for(unsigned i=0;i<3;++i){if(!b[i].handle.valid()||b[i].bytes<sizes[i])return false;for(unsigned j=0;j<i;++j)if(b[i].handle.id==b[j].handle.id)return false;}
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 for(unsigned i=0;i<3;++i)dev.setComputeBuffer(i,b[i].handle);
 dev.setComputeUniforms(&u,sizeof u);return dev.dispatchChecked(uint32_t(n));
}
// Fixed temporal moments guide all iterations. Host extracts history values
// into separate buffer, ping-pongs values with steps 1,2,4,... and orders
// passes. Nonnegative RGB/scalar only; invalid center remains unchanged.
}
