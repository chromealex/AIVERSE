#pragma once
#include "LumaWeaveDdgiVolumeRuntime.h"
#include "LumaWeaveDdgiTracePass.h"
#include "LumaWeaveDdgiRadiance.h"
namespace aiverse::render::hybrid {
inline gfx::ComputeHandle createDdgiRadiancePipeline(gfx::Device& d){
 if(!d.supportsCompute()||!d.gpuHealthy()||(d.info().backend!=gfx::Backend::Metal&&d.info().backend!=gfx::Backend::Vulkan))return {};
 auto m=ddgiRadianceSource(true),g=ddgiRadianceSource(false);
 gfx::ComputeDesc desc{};desc.msl=m.c_str();desc.glsl=g.c_str();desc.label="DDGI radiance";
 desc.vulkanLayout=gfx::VulkanComputeLayout::TextureResources;return d.createCompute(desc);
}
inline bool dispatchDdgiRadiance(gfx::Device& d,gfx::ComputeHandle pipeline,gfx::BufferHandle rays,gfx::BufferHandle hits,
 gfx::BufferHandle surfaces,gfx::BufferHandle output,DdgiRadianceUniforms u,uint32_t capacity){
 if(!pipeline.valid()||!u.counts[0]||u.counts[0]>capacity||u.counts[0]>UINT32_MAX/2||!d.gpuHealthy())return false;
 for(int i=0;i<4;++i)if(!std::isfinite(u.sky[i])||!std::isfinite(u.ground[i]))return false;
 gfx::BufferHandle h[]={rays,hits,surfaces,output};
 for(int i=0;i<4;++i){if(!h[i].valid())return false;for(int j=0;j<i;++j)if(h[i].id==h[j].id)return false;}
 if(!d.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{d};
 for(int i=0;i<4;++i)d.setComputeBuffer(i,h[i]);
 d.setComputeUniforms(&u,sizeof u);return d.dispatchChecked(u.counts[0],1);
}
struct DdgiUpdatePipelines {gfx::ComputeHandle rays,radiance,irradiance,visibility;};
struct DdgiUpdateBuffers {gfx::BufferHandle rays,hits,surfaces,radiance;uint32_t capacity{};};
struct DdgiUpdateLimits {uint64_t raySteps{},integrationOps{},temporalTexels{};};
// Provider encodes per-ray surface lighting after trace; false prevents publication.
template<class Provider>
bool runDdgiUpdate(gfx::Device& d,SparseSdfRuntime& sdf,DdgiVolumeRuntime& runtime,
 const DdgiAtlasLayout& ia,const DdgiAtlasLayout& va,DdgiUpdateBatch batch,
 const DdgiUpdatePipelines& p,const DdgiUpdateBuffers& b,SdfGpuTraceUniforms trace,
 DdgiRadianceUniforms radiance,DdgiTemporalPolicy temporal,DdgiUpdateLimits limits,
 uint64_t frame,uint64_t lighting,float visibilityExponent,Provider&& provider){
 const auto& v=runtime.volume();
 uint64_t n=uint64_t(batch.probes)*batch.raysPerProbe;
 if(!lighting||!n||n>b.capacity||uint64_t(batch.first)+batch.probes>v.size()||
 !validDdgiAtlas(ia)||!validDdgiAtlas(va)||ia.probes!=v.size()||va.probes!=v.size())return false;
 uint64_t opsPerRay=uint64_t(ia.stride)*ia.stride+uint64_t(va.stride)*va.stride;
 if(n>limits.integrationOps/opsPerRay)return false;
 auto meta=runtime.metadata();if(!meta.valid())return false;
 if(!runDdgiTrace(d,sdf,v,batch,p.rays,b.rays,b.hits,b.capacity,b.capacity,trace,limits.raySteps,frame,meta,uint32_t(v.size())))return false;
 if(!provider(d,v,batch,b.rays,b.hits,b.surfaces,uint32_t(n)))return false;
 radiance.counts[0]=uint32_t(n);
 if(!dispatchDdgiRadiance(d,p.radiance,b.rays,b.hits,b.surfaces,b.radiance,radiance,b.capacity))return false;
 if(!dispatchDdgiIrradiance(d,p.irradiance,runtime.freshIrradiance(),b.rays,b.radiance,ia,batch,b.capacity,b.capacity,limits.integrationOps))return false;
 if(!dispatchDdgiVisibility(d,p.visibility,runtime.freshVisibility(),b.rays,b.hits,va,batch,b.capacity,b.capacity,trace.params[0],visibilityExponent,limits.integrationOps))return false;
 return runtime.publish(batch,temporal,lighting,limits.temporalTexels);
}
}
