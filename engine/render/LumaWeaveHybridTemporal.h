#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_filter.h"
#include "LumaWeaveHybridLightingDispatch.h"
namespace nemi::render::hybrid {
struct alignas(16) HybridTemporalPixel {
 float value[4],normalDepth[4],motion[4];
 uint32_t identity[4];
};
struct alignas(16) HybridTemporalHistory {
 float value[4],normalDepth[4],moments[4];
 uint32_t identity[4];
};
struct alignas(16) HybridTemporalParams {uint32_t counts[4];float settings[4];};
static_assert(sizeof(HybridTemporalPixel)==64);
static_assert(sizeof(HybridTemporalHistory)==64);
inline gfx::ComputeHandle createHybridTemporal(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::mixed_filter::steady(),
  "Hybrid temporal");
}
inline bool dispatchHybridTemporal(gfx::Device& dev,gfx::ComputeHandle p,HybridLightingBuffer current,HybridLightingBuffer previous,HybridLightingBuffer output,const HybridTemporalParams& u,uint64_t budget){
 uint64_t n=uint64_t(u.counts[0])*u.counts[1];
 if(!p.valid()||!dev.gpuHealthy()||!dev.supportsCompute()||!n||n>UINT32_MAX||n>budget/9||u.counts[0]>2147483646u||u.counts[1]>2147483646u||u.counts[2]>1||!(u.settings[0]>=0&&u.settings[0]<=1&&u.settings[1]>=0&&u.settings[1]<=1&&u.settings[2]>=0&&u.settings[2]<1&&u.settings[3]>=1&&u.settings[3]<=1024))return false;
 HybridLightingBuffer b[]={current,previous,output};
 for(unsigned i=0;i<3;++i){if(!b[i].handle.valid()||n>b[i].bytes/64)return false;for(unsigned j=0;j<i;++j)if(b[i].handle.id==b[j].handle.id)return false;}
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 for(unsigned i=0;i<3;++i)dev.setComputeBuffer(i,b[i].handle);
 dev.setComputeUniforms(&u,sizeof u);return dev.dispatchChecked(uint32_t(n));
}
// Motion.xy maps current pixel index to previous pixel coordinates;
// motion.z is expected previous linear depth, motion.w validity.
// Host certifies same camera/world/effect/exposure and resets on cuts.
// Nonnegative scalar/RGB effects only; signed bent normals need separate path.
}
