#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/probe_light.h"
#include "LumaWeaveDdgiScroll.h"
#include "LumaWeaveDdgiIrradianceDispatch.h"
namespace nemi::render::hybrid {
inline gfx::ComputeHandle createDdgiScrollPipeline(gfx::Device& d){
 if(!d.supportsCompute()||!d.gpuHealthy()||(d.info().backend!=gfx::Backend::Metal&&d.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(d,compute::probe_light::scroll(),"DDGI atlas scroll");
}
inline bool dispatchDdgiScroll(gfx::Device& d,gfx::ComputeHandle pipeline,gfx::TextureHandle src,
 gfx::TextureHandle dst,gfx::BufferHandle remap,const DdgiAtlasLayout& a,uint32_t remapCapacity,uint64_t maxTexels){
 if(!validDdgiAtlas(a)||!pipeline.valid()||!src.valid()||!dst.valid()||src.id==dst.id||
 !remap.valid()||remapCapacity<a.probes||!d.gpuHealthy())return false;
 uint64_t n=uint64_t(a.width)*a.height;if(n>maxTexels||n>UINT32_MAX)return false;
 uint32_t u[8]={a.width,a.height,0,0,a.stride,a.columns,a.probes,0};
 if(!d.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{d};
 if(!d.bindComputeStorageTexture(0,dst))return false;
 d.setComputeTexture(d.info().backend==gfx::Backend::Metal?1:0,src);
 d.setComputeBuffer(0,remap);d.setComputeUniforms(u,sizeof u);
 return d.dispatchChecked(uint32_t(n),1);
}
}
