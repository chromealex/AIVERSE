#pragma once
#include "LumaWeaveHybridSdfClipTrace.h"
namespace aiverse::render::hybrid {
inline gfx::ComputeHandle createSdfClipTracePipeline(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 auto m=sdfClipTraceMetal(),g=sdfClipTraceGLSL();gfx::ComputeDesc d{};
 d.msl=m.c_str();d.glsl=g.c_str();d.label="SDF clipmap traversal";
 d.vulkanLayout=gfx::VulkanComputeLayout::StorageUniforms;d.storageUniformSlots=9;d.localSizeX=64;d.localSizeY=1;
 return dev.createCompute(d);
}
struct SdfClipTraceBuffers {
 gfx::BufferHandle words{},rays{},hits{},levels{},pages{},identities{},revisions{};
 uint64_t wordBytes{},rayBytes{},hitBytes{},levelBytes{},pageBytes{},identityBytes{},revisionBytes{};
};
inline bool dispatchSdfClipTrace(gfx::Device& dev,gfx::ComputeHandle p,
 const SdfClipTraceBuffers& b,const SdfClipTraceParams& u,uint64_t lookupBudget){
 if(!p.valid()||!dev.supportsCompute()||!dev.gpuHealthy()||
 (dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return false;
 gfx::BufferHandle handles[]={b.words,b.rays,b.hits,b.levels,b.pages,b.identities,b.revisions};
 for(unsigned i=0;i<7;++i){
  if(!handles[i].valid())return false;
  for(unsigned j=0;j<i;++j)if(handles[i].id==handles[j].id)return false;
 }
 uint64_t rays=u.counts[0],levels=u.counts[1],pages=u.counts[2],slots=u.counts[3],steps=u.limits[0];
 if(!rays||!levels||levels>16||!pages||!slots||!steps||steps>1024||
 rays>lookupBudget/steps/levels||rays>b.rayBytes/sizeof(SdfVolumeGpuRay)||
 rays>b.hitBytes/sizeof(SdfVolumeGpuHit)||levels>b.levelBytes/sizeof(SdfGpuClipLookupLevel)||
 pages>b.pageBytes/sizeof(SdfGpuPage)||!u.limits[1]||u.limits[1]>b.wordBytes/4||
 pages>b.identityBytes/16||pages>b.revisionBytes/4)return false;
 for(float f:u.settings)if(!std::isfinite(f))return false;
 if(u.settings[0]<1||u.settings[1]<0)return false;
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 for(unsigned i=0;i<7;++i)dev.setComputeBuffer(i,handles[i]);
 dev.setComputeUniforms(&u,sizeof u);return dev.dispatchChecked(uint32_t(rays));
}
// Host validates descriptor payload, uniform brick size, slot ownership,
// complete global distance bounds and immutable buffers through GPU completion.
}
