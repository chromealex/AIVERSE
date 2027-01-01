#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/probe_light.h"
#include "LumaWeaveDdgiSampleDispatch.h"
namespace nemi::render::hybrid {
inline gfx::ComputeHandle createDdgiPbrPipeline(gfx::Device& d){
 if(!d.supportsCompute()||!d.gpuHealthy()||(d.info().backend!=gfx::Backend::Metal&&d.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(d,compute::probe_light::changes(),"DDGI diffuse PBR delta");
}
inline bool dispatchDdgiPbr(gfx::Device& d,gfx::ComputeHandle pipeline,gfx::BufferHandle irradiance,
 gfx::BufferHandle material,gfx::BufferHandle weight,gfx::BufferHandle baseline,gfx::TextureHandle dst,
 uint32_t width,uint32_t height,uint32_t capacity,bool baselineExact){
 uint64_t n=uint64_t(width)*height;
 if(!baselineExact||!pipeline.valid()||!dst.valid()||!n||n>capacity||n>UINT32_MAX||!d.gpuHealthy())return false;
 gfx::BufferHandle h[]={irradiance,material,weight,baseline};
 for(int i=0;i<4;++i){if(!h[i].valid())return false;for(int j=0;j<i;++j)if(h[i].id==h[j].id)return false;}
 if(!d.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{d};
 if(!d.bindComputeStorageTexture(0,dst))return false;
 for(int i=0;i<4;++i)d.setComputeBuffer(i,h[i]);
 uint32_t u[4]={width,height,0,0};d.setComputeUniforms(u,sizeof u);
 return d.dispatchChecked(uint32_t(n),1);
}
}
