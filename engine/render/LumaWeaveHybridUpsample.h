#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_screen.h"
#include "../gfx/Gfx.h"
#include <string>
namespace nemi::render::hybrid {
inline gfx::ComputeHandle createUpsamplePipeline(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy())return {};
 if(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan)return {};
 return compute::createPipeline(dev,compute::mixed_screen::enlarge(),
  "Hybrid edge aware upsample");
}
struct alignas(16) UpsampleUniforms{uint32_t extent[4];float params[4];};
inline bool dispatchUpsample(gfx::Device& dev,gfx::ComputeHandle pipeline,
 gfx::TextureHandle low,gfx::TextureHandle depth,gfx::TextureHandle surface,gfx::TextureHandle dst,
 uint32_t w,uint32_t h,uint32_t lw,uint32_t lh,float depthScale,float normalPower,bool contact){
 if(!pipeline.valid()||!dst.valid()||!w||!h||!lw||!lh||lw>w||lh>h||
 !(depthScale>=0)||!(normalPower>0)||!dev.gpuHealthy())return false;
 for(auto t:{low,depth,surface})if(!t.valid()||t.id==dst.id)return false;
 if(!dev.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 if(!dev.bindComputeStorageTexture(0,dst))return false;
 int b=dev.info().backend==gfx::Backend::Metal?1:0;
 dev.setComputeTexture(b,low);dev.setComputeTexture(b+1,depth);dev.setComputeTexture(b+2,surface);
 UpsampleUniforms u{{w,h,lw,lh},{depthScale,normalPower,contact?1.f:0.f,0}};
 dev.setComputeUniforms(&u,sizeof u);return dev.dispatchChecked(w,h);
}
}
