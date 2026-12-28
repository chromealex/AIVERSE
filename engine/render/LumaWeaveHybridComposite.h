#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_screen.h"
#include "engine/gfx/Gfx.h"
#include <string>
namespace nemi::render::hybrid {
// Inputs must be disjoint lighting lobes in linear HDR.
// specularWeight is the existing material BRDF weight, environment is the
// already weighted environment contribution, direct is the selected light only.
inline gfx::ComputeHandle createCompositePipeline(gfx::Device& dev,bool extended=false){
 if(!dev.supportsCompute()||!dev.gpuHealthy())return {};
 if(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan)return {};
 return compute::createPipeline(dev,extended||dev.info().backend==gfx::Backend::Metal?compute::mixed_screen::composeGuided():compute::mixed_screen::compose(),
  "Hybrid PBR composite");
}
// All eight bindings must be valid, including neutral placeholders for disabled
// modes. Host guarantees matching full-resolution lobe extents and disjointness.
inline bool dispatchComposite(gfx::Device& dev,gfx::ComputeHandle pipeline,
 const gfx::TextureHandle (&inputs)[8],gfx::TextureHandle output,
 uint32_t w,uint32_t h,uint32_t modes,gfx::TextureHandle depth={},gfx::TextureHandle surface={},bool extended=false){
 if(!pipeline.valid()||!output.valid()||!w||!h||modes>7||
 !dev.supportsCompute()||!dev.gpuHealthy())return false;
 for(auto t:inputs)if(!t.valid()||t.id==output.id)return false;
 if(!dev.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 if(!dev.bindComputeStorageTexture(0,output))return false;
 int base=dev.info().backend==gfx::Backend::Metal?1:0;
 for(int i=0;i<8;++i)dev.setComputeTexture(base+i,inputs[i]);
 bool metal=dev.info().backend==gfx::Backend::Metal;
 bool guided=(metal||extended)&&depth.valid()&&surface.valid();
 if(guided&&(depth.id==output.id||surface.id==output.id))return false;
 if(metal||extended){
  dev.setComputeTexture(base+8,guided?depth:inputs[0]);
  dev.setComputeTexture(base+9,guided?surface:inputs[0]);
 }
 uint32_t u[4]={w,h,modes,guided?1u:0u};dev.setComputeUniforms(u,sizeof u);
 return dev.dispatchChecked(w,h);
}
}
