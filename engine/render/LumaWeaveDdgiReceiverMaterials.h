#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/probe_light.h"
#include "LumaWeaveDdgiGBufferQueries.h"
namespace nemi::render::hybrid {
inline gfx::ComputeHandle createDdgiReceiverPipeline(gfx::Device& d){
 if(!d.supportsCompute()||!d.gpuHealthy()||(d.info().backend!=gfx::Backend::Metal&&d.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(d,compute::probe_light::receivers(),"DDGI receiver materials");
}
inline bool dispatchDdgiReceiver(gfx::Device& d,gfx::ComputeHandle pipeline,gfx::TextureHandle mat,
 gfx::TextureHandle energy,gfx::TextureHandle indirect,gfx::BufferHandle queries,gfx::BufferHandle material,
 gfx::BufferHandle weight,gfx::BufferHandle baseline,uint32_t width,uint32_t height,uint32_t capacity,bool baselineExact){
 uint64_t n=uint64_t(width)*height;
 if(!baselineExact||!pipeline.valid()||!mat.valid()||!energy.valid()||!indirect.valid()||!n||n>capacity||n>UINT32_MAX||!d.gpuHealthy())return false;
 gfx::BufferHandle h[]={queries,material,weight,baseline};
 for(int i=0;i<4;++i){if(!h[i].valid())return false;for(int j=0;j<i;++j)if(h[i].id==h[j].id)return false;}
 if(!d.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{d};
 const int base=0;
 d.setComputeTexture(base,mat);d.setComputeTexture(base+1,energy);d.setComputeTexture(base+2,indirect);
 for(int i=0;i<4;++i)d.setComputeBuffer(i,h[i]);
 uint32_t u[4]={width,height,0,0};d.setComputeUniforms(u,sizeof u);return d.dispatchChecked(uint32_t(n),1);
}
}
