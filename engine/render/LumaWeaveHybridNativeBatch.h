#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_rays.h"
#include "LumaWeaveHybridTraceFrame.h"
namespace nemi::render::hybrid {
struct alignas(16) HybridNativePackParams {uint32_t counts[4];float settings[4];};
// counts: rays, certified material records, complete coverage, reserved.
// settings.x: certified absolute distance error.
inline gfx::ComputeHandle createHybridNativePack(gfx::Device& dev){
 if(!dev.gpuHealthy()||!dev.supportsCompute()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::mixed_rays::hardwareAnswers(),
  "Hybrid native evidence packing");
}
inline bool dispatchHybridNativePack(gfx::Device& dev,gfx::ComputeHandle p,const HybridTraceFrameBuffers& b,const HybridNativePackParams& u,uint64_t budget){
 uint32_t n=u.counts[0];
 if(!p.valid()||!dev.gpuHealthy()||!dev.supportsCompute()||!n||n>UINT32_MAX/4||n>budget/4||u.counts[1]>1||u.counts[2]>1||!(u.settings[0]>=0&&u.settings[0]<=1e6))return false;
 HybridLightingBuffer all[]={b.nativeHits,b.rays,b.evidence};uint64_t sizes[]={uint64_t(n)*32,uint64_t(n)*32,uint64_t(n)*128};
 for(unsigned i=0;i<3;++i){if(!all[i].handle.valid()||all[i].bytes<sizes[i])return false;for(unsigned j=0;j<i;++j)if(all[i].handle.id==all[j].handle.id)return false;}
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 for(unsigned i=0;i<3;++i)dev.setComputeBuffer(i,all[i].handle);
 dev.setComputeUniforms(&u,sizeof u);return dev.dispatchChecked(n);
}
template<class Order>
bool encodeHybridNativeBatch(gfx::Device& dev,const RtFrameResources& scene,gfx::ComputeHandle query,gfx::ComputeHandle pack,gfx::ComputeHandle fuse,const HybridTraceFrameBuffers& b,const HybridNativePackParams& u,uint64_t budget,Order order){
 uint64_t n=u.counts[0];if(!n||n>budget/9||!query.valid()||!pack.valid()||!fuse.valid())return false;
 HybridLightingBuffer all[]={b.rays,b.nativeHits,b.evidence,b.fused};uint64_t sizes[]={n*32,n*32,n*128,n*32};
 for(unsigned i=0;i<4;++i){if(!all[i].handle.valid()||all[i].bytes<sizes[i])return false;for(unsigned j=0;j<i;++j)if(all[i].handle.id==all[j].handle.id)return false;}
 return dispatchHybridMaterialQuery(dev,query,scene,b.rays,b.nativeHits,uint32_t(n),n)&&order()&&dispatchHybridNativePack(dev,pack,b,u,n*4)&&order()&&dispatchHybridEvidenceFusion(dev,fuse,b.evidence,b.fused,uint32_t(n),n*4)&&order();
}
// Native-only batch. Complete coverage must include material semantics,
// excluded transmission policy, ray region and current scene snapshot.
// Default zero certification produces unknown, never false visibility.
}
