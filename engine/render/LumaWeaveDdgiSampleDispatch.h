#pragma once
#include "LumaWeaveDdgiSamplePass.h"
#include "LumaWeaveDdgiIrradianceDispatch.h"
namespace aiverse::render::hybrid {
inline gfx::ComputeHandle createDdgiSamplePipeline(gfx::Device& d){
 if(!d.supportsCompute()||!d.gpuHealthy()||(d.info().backend!=gfx::Backend::Metal&&d.info().backend!=gfx::Backend::Vulkan))return {};
 auto m=ddgiSamplePassSource(true),g=ddgiSamplePassSource(false);
 gfx::ComputeDesc desc{};desc.msl=m.c_str();desc.glsl=g.c_str();desc.label="DDGI spatial sample";
 desc.vulkanLayout=gfx::VulkanComputeLayout::TextureResources;return d.createCompute(desc);
}
inline gfx::BufferHandle allocateDdgiSampleBuffer(gfx::Device& d,uint32_t count,bool query,uint64_t budget){
 uint64_t bytes=uint64_t(count)*(query?sizeof(GpuSpatialRadianceQuery):16);
 if(!count||bytes>budget||bytes>SIZE_MAX||!d.gpuHealthy())return {};
 gfx::BufferDesc desc{};desc.type=gfx::BufferType::Storage;desc.usage=gfx::Usage::Dynamic;
 desc.size=size_t(bytes);desc.label=query?"DDGI queries":"DDGI sampled irradiance";return d.createBuffer(desc);
}
// Borrowed handles; caller validates actual resource extents and ordered history identity.
inline bool dispatchDdgiSample(gfx::Device& d,gfx::ComputeHandle pipeline,
 gfx::TextureHandle irr,gfx::TextureHandle vis,gfx::BufferHandle metadata,gfx::BufferHandle queries,gfx::BufferHandle output,
 const DdgiVolume& volume,const DdgiAtlasLayout& ia,const DdgiAtlasLayout& va,
 uint32_t gridSlot,uint32_t count,uint32_t metadataCapacity,uint32_t queryCapacity,uint32_t outputCapacity,
 float traceDistance,float normalBias,float minVariance,float exponent,uint64_t maxProbeReads){
 if(!pipeline.valid()||!irr.valid()||!vis.valid()||irr.id==vis.id||!metadata.valid()||!queries.valid()||!output.valid()||
 metadata.id==queries.id||metadata.id==output.id||queries.id==output.id||
 !count||count>queryCapacity||count>outputCapacity||uint64_t(count)*8>maxProbeReads||
 !validDdgiAtlas(ia)||!validDdgiAtlas(va)||ia.probes!=volume.size()||va.probes!=volume.size()||
 volume.size()>metadataCapacity||!volume.revision()||!d.gpuHealthy())return false;
 for(float x:{traceDistance,normalBias,minVariance,exponent})if(!std::isfinite(x))return false;
 if(traceDistance<=0||normalBias<0||minVariance<=0||minVariance>1||exponent<=0||exponent>128)return false;
 DdgiSampleUniforms u{};auto& v=volume.desc();
 for(int i=0;i<3;++i){if(v.dimensions[i]<2)return false;u.dims[i]=v.dimensions[i];u.originSpacing[i]=float(v.origin[i]);if(!std::isfinite(u.originSpacing[i]))return false;}
 u.originSpacing[3]=float(v.spacing);if(!std::isfinite(u.originSpacing[3])||u.originSpacing[3]<=0)return false;
 u.dims[3]=count;
 auto tile=[](uint32_t* t,const DdgiAtlasLayout& a){t[0]=a.resolution;t[1]=a.stride;t[2]=a.columns;t[3]=a.probes;};
 tile(u.irrTile,ia);tile(u.visTile,va);
 u.identity[0]=gridSlot;u.identity[1]=uint32_t(volume.revision());u.identity[2]=uint32_t(volume.revision()>>32);
 u.params[0]=traceDistance;u.params[1]=normalBias;u.params[2]=minVariance;u.params[3]=exponent;
 if(!d.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{d};
 int base=d.info().backend==gfx::Backend::Metal?4:0;
 d.setComputeTexture(base,irr);d.setComputeTexture(base+1,vis);
 d.setComputeBuffer(0,metadata);d.setComputeBuffer(1,queries);d.setComputeBuffer(2,output);
 d.setComputeUniforms(&u,sizeof u);return d.dispatchChecked(count,1);
}
}
