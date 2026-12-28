#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_screen.h"
#include "LumaWeaveHybridDepthScratch.h"
#include "../gfx/Gfx.h"
namespace nemi::render::hybrid {
// mode 0: normalize original depth; 1: reduce original depth;
// 2: reduce normalized scratch; 3: copy normalized scratch.
inline gfx::ComputeHandle createStreamingDepthPipeline(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy())return {};
 if(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan)return {};
 return compute::createPipeline(dev,compute::mixed_screen::makeLevel(),
  "Hybrid streaming depth");
}
inline bool dispatchStreamingDepth(gfx::Device& dev,gfx::ComputeHandle pipeline,
 gfx::TextureHandle src,gfx::TextureHandle dst,uint32_t sw,uint32_t sh,
 uint32_t dw,uint32_t dh,uint32_t x,uint32_t y,uint32_t mode,bool reversed){
 if(!pipeline.valid()||!src.valid()||!dst.valid()||src.id==dst.id||
 !sw||!sh||!dw||!dh||mode>3||!dev.gpuHealthy())return false;
 if(!dev.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 if(!dev.bindComputeStorageTexture(0,dst))return false;
 dev.setComputeTexture(dev.info().backend==gfx::Backend::Metal?1:0,src);
 uint32_t u[8]={sw,sh,dw,dh,x,y,mode,reversed?1u:0u};
 dev.setComputeUniforms(u,sizeof u);
 return dev.dispatchChecked(dw,dh);
}
// Host guarantees physical extents and visibility between dispatches.
inline bool buildStreamingDepth(gfx::Device& dev,gfx::ComputeHandle pipeline,
 gfx::TextureHandle source,gfx::TextureHandle atlas,const CompactAtlas& layout,
 const gfx::TextureHandle (&scratch)[2],bool reversed){
 if(!planDepthScratch(layout,~uint64_t(0)))return false;
 const auto& base=layout.levels[0];
 if(!dispatchStreamingDepth(dev,pipeline,source,atlas,base.width,base.height,
 base.width,base.height,base.x,base.y,0,reversed))return false;
 for(uint32_t i=1;i<layout.count;++i){
  const auto& prev=layout.levels[i-1];const auto& r=layout.levels[i];
  auto dst=scratch[(i-1)%2];auto src=i==1?source:scratch[(i-2)%2];
  if(!dispatchStreamingDepth(dev,pipeline,src,dst,prev.width,prev.height,
  r.width,r.height,0,0,i==1?1:2,reversed))return false;
  if(!dispatchStreamingDepth(dev,pipeline,dst,atlas,r.width,r.height,
  r.width,r.height,r.x,r.y,3,false))return false;
 }
 return true;
}
}
