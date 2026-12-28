#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_screen.h"
#include "LumaWeaveHybridCompactAtlas.h"
#include "LumaWeaveHybridDepthResources.h"
namespace nemi::render::hybrid {
inline gfx::ComputeHandle createPackPipeline(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()) return {};
 if(dev.info().backend!=gfx::Backend::Metal && dev.info().backend!=gfx::Backend::Vulkan) return {};
 return compute::createPipeline(dev,compute::mixed_screen::placeLevel(),
  "LumaWeave compact atlas pack");
}
// Caller owns atlas and pipeline; atlas must match layout and use RG32F storage.
// Call outside render pass, after successful depth build.
inline bool packDepthAtlas(gfx::Device& dev,gfx::ComputeHandle pipeline,
 const DepthResources& src,gfx::TextureHandle atlas,const CompactAtlas& layout){
 if(!pipeline.valid()||!atlas.valid()||!layout.count||
 layout.count>layout.levels.size()||layout.count!=src.count()||!dev.gpuHealthy()) return false;
 for(uint32_t i=0;i<layout.count;++i){
  auto t=src.level(i);const auto& r=layout.levels[i];
  if(!t.valid()||t.id==atlas.id||!r.width||!r.height||
   uint64_t(r.x)+r.width>layout.width||uint64_t(r.y)+r.height>layout.height) return false;
 }
 for(uint32_t i=0;i<layout.count;++i){
  const auto& r=layout.levels[i];
  if(!dev.beginCompute(pipeline)) return false;
  struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
  if(!dev.bindComputeStorageTexture(0,atlas)) return false;
  dev.setComputeTexture(dev.info().backend==gfx::Backend::Metal?1:0,src.level(i));
  const uint32_t rect[4]={r.x,r.y,r.width,r.height};
  dev.setComputeUniforms(rect,sizeof rect);
  if(!dev.dispatchChecked(r.width,r.height)) return false;
 }
 return true;
}
}
