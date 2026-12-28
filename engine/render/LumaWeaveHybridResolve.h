#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_screen.h"
#include "../gfx/Gfx.h"
#include <string>
namespace nemi::render::hybrid {
inline gfx::ComputeHandle createResolvePipeline(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy())return {};
 if(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan)return {};
 return compute::createPipeline(dev,compute::mixed_screen::colours(),
  "LumaWeave hybrid resolve");
}
// Caller supplies pre-effect linear HDR scene color, matching hit/output
// extents and an RGBA16F storage output. Never feed this output back as scene.
inline bool dispatchResolve(gfx::Device& dev,gfx::ComputeHandle pipeline,
 gfx::TextureHandle hits,gfx::TextureHandle scene,gfx::TextureHandle output,
 uint32_t w,uint32_t h,uint32_t mode){
 if(!pipeline.valid()||!hits.valid()||!scene.valid()||!output.valid()||
 output.id==hits.id||output.id==scene.id||!w||!h||mode>2||
 !dev.supportsCompute()||!dev.gpuHealthy())return false;
 if(!dev.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 if(!dev.bindComputeStorageTexture(0,output))return false;
 int base=dev.info().backend==gfx::Backend::Metal?1:0;
 dev.setComputeTexture(base,hits);dev.setComputeTexture(base+1,scene);
 uint32_t u[4]={w,h,mode,0};dev.setComputeUniforms(u,sizeof u);
 return dev.dispatchChecked(w,h);
}
}
