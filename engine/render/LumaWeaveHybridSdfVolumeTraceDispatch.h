#pragma once
#include "LumaWeaveHybridSdfGpuVolumeTrace.h"
namespace aiverse::render::hybrid {
inline gfx::ComputeHandle createSdfVolumeTracePipeline(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 auto m=sdfVolumeGpuTraceMetal(),g=sdfVolumeGpuTraceGLSL();gfx::ComputeDesc d{};
 d.msl=m.c_str();d.glsl=g.c_str();d.label="Volumetric SDF trace";
 d.vulkanLayout=gfx::VulkanComputeLayout::StorageUniforms;d.storageUniformSlots=9;d.localSizeX=64;
 return dev.createCompute(d);
}
inline bool dispatchSdfVolumeTrace(gfx::Device& dev,gfx::ComputeHandle p,
 gfx::BufferHandle words,uint64_t wordBytes,gfx::BufferHandle rays,uint64_t rayBytes,
 gfx::BufferHandle hits,uint64_t hitBytes,const SdfVolumeGpuTraceParams& u,uint64_t budget){
 uint64_t n=u.counts[0],r=u.counts[1],steps=u.limits[0];
 if(!p.valid()||!dev.supportsCompute()||!dev.gpuHealthy()||!words.valid()||!rays.valid()||!hits.valid()||
 words.id==rays.id||words.id==hits.id||rays.id==hits.id||
 n<7||n>35||!r||!steps||steps>1024||r>budget/steps||
 r>rayBytes/sizeof(SdfVolumeGpuRay)||r>hitBytes/sizeof(SdfVolumeGpuHit)||
 (u.counts[3]!=1&&u.counts[3]!=5)||u.limits[1]>wordBytes/4||
 uint64_t(u.counts[2])+(n*n*n+1)/2>u.limits[1])return false;
 for(float f:u.originVoxel)if(!std::isfinite(f))return false;
 for(float f:u.settings)if(!std::isfinite(f))return false;
 if(u.originVoxel[3]<=0||u.settings[0]<=0||u.settings[1]<0||u.settings[2]<1)return false;
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 dev.setComputeBuffer(0,words);dev.setComputeBuffer(1,rays);dev.setComputeBuffer(2,hits);
 dev.setComputeUniforms(&u,sizeof u);return dev.dispatchChecked(uint32_t(r));
}
// Host validates resident page identity, ray payload and numeric error,
// and holds immutable atlas and ray buffers until submission completion.
}
