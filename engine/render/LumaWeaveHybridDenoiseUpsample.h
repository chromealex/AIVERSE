#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_filter.h"
#include "LumaWeaveHybridAtrous.h"
namespace nemi::render::hybrid {
struct alignas(16) HybridUpsampleGuide {float normalDepth[4];uint32_t identity[4];};
struct alignas(16) HybridUpsampleParams {uint32_t counts[4];float settings[4];};
static_assert(sizeof(HybridUpsampleGuide)==32);
inline gfx::ComputeHandle createHybridDenoiseUpsample(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::mixed_filter::larger(),
  "Hybrid denoise upsample");
}
inline bool dispatchHybridDenoiseUpsample(gfx::Device& dev,gfx::ComputeHandle p,HybridLightingBuffer low,HybridLightingBuffer full,HybridLightingBuffer values,HybridLightingBuffer output,const HybridUpsampleParams& u,uint64_t budget){
 uint64_t l=uint64_t(u.counts[0])*u.counts[1],n=uint64_t(u.counts[2])*u.counts[3];
 if(!p.valid()||!dev.gpuHealthy()||!dev.supportsCompute()||!l||!n||l>UINT32_MAX||n>UINT32_MAX||n>budget/16||u.counts[0]>u.counts[2]||u.counts[1]>u.counts[3]||!(u.settings[0]>0&&u.settings[0]<=1&&u.settings[1]>=0&&u.settings[1]<=1))return false;
 for(unsigned i=0;i<4;++i)if(u.counts[i]>16777216u)return false;
 HybridLightingBuffer b[]={low,full,values,output};uint64_t sizes[]={l*32,n*32,l*16,n*16};
 for(unsigned i=0;i<4;++i){if(!b[i].handle.valid()||b[i].bytes<sizes[i])return false;for(unsigned j=0;j<i;++j)if(b[i].handle.id==b[j].handle.id)return false;}
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 for(unsigned i=0;i<4;++i)dev.setComputeBuffer(i,b[i].handle);
 dev.setComputeUniforms(&u,sizeof u);return dev.dispatchChecked(uint32_t(n));
}
// Guides must represent corresponding pixel centers and same identity space.
// Zero confidence means no reconstruction; composition must preserve fallback.
}
