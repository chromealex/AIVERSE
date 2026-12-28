#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/probe_light.h"
#include "LumaWeaveDdgiRays.h"
#include "LumaWeaveSdfGpuDispatch.h"
namespace nemi::render::hybrid {
struct alignas(16) DdgiRayUniforms {
 uint32_t dims[4]{},batch[4]{}; // first, probes, rays per probe, frame
 float originSpacing[4]{};
};
static_assert(sizeof(DdgiRayUniforms)==48);
inline gfx::ComputeHandle createDdgiRayPipeline(gfx::Device& d){
 if(!d.supportsCompute()||!d.gpuHealthy()||(d.info().backend!=gfx::Backend::Metal&&d.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(d,compute::probe_light::sendRays(),"DDGI probe rays");
}
inline bool dispatchDdgiRays(gfx::Device& d,gfx::ComputeHandle pipeline,gfx::BufferHandle rays,
 const DdgiVolume& volume,DdgiUpdateBatch batch,uint32_t frame,uint32_t capacity,gfx::BufferHandle metadata,uint32_t metadataCapacity){
 uint64_t n=uint64_t(batch.probes)*batch.raysPerProbe;
 if(!metadata.valid()||metadata.id==rays.id||metadataCapacity<volume.size()||!pipeline.valid()||!rays.valid()||!n||n>capacity||n>UINT32_MAX/2u||
 uint64_t(batch.first)+batch.probes>volume.size()||!d.gpuHealthy())return false;
 DdgiRayUniforms u{};auto& v=volume.desc();
 for(int i=0;i<3;++i){u.dims[i]=v.dimensions[i];u.originSpacing[i]=float(v.origin[i]);if(!std::isfinite(u.originSpacing[i]))return false;}
 u.originSpacing[3]=float(v.spacing);if(!std::isfinite(u.originSpacing[3])||u.originSpacing[3]<=0)return false;
 u.batch[0]=batch.first;u.batch[1]=batch.probes;u.batch[2]=batch.raysPerProbe;u.batch[3]=frame;
 if(!d.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{d};
 d.setComputeBuffer(0,rays);d.setComputeBuffer(1,metadata);d.setComputeUniforms(&u,sizeof u);return d.dispatchChecked(uint32_t(n),1);
}
}
