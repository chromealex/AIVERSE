#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/probe_lamps.h"
#include "LumaWeaveDdgiGpuLights.h"
#include "../gfx/Gfx.h"
namespace nemi::render::hybrid {
struct alignas(16) DdgiGpuLightCandidate {float origin[4]{},direction[4]{},irradiance[4]{};};
static_assert(sizeof(DdgiGpuLightCandidate)==48);
struct alignas(16) DdgiLightCandidateUniforms {
 uint32_t counts[4]{}; // first surfel, surfel count, first light, light count
 uint32_t reserved[4]{};
 float params[4]{}; // normal bias
};
inline gfx::ComputeHandle createDdgiLightCandidatesPipeline(gfx::Device& d){
 if(!d.supportsCompute()||!d.gpuHealthy()||(d.info().backend!=gfx::Backend::Metal&&d.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(d,compute::probe_lamps::fromLamps(),"DDGI light candidates");
}
inline bool dispatchDdgiLightCandidates(gfx::Device& d,gfx::ComputeHandle pipeline,gfx::BufferHandle surfaces,
 gfx::BufferHandle lights,gfx::BufferHandle candidates,const DdgiLightCandidateUniforms& u,
 uint32_t surfaceCapacity,uint32_t lightCapacity,uint32_t candidateCapacity,uint64_t maxPairs){
 uint64_t n=uint64_t(u.counts[1])*u.counts[3];
 if(!pipeline.valid()||!n||n>candidateCapacity||n>maxPairs||n>UINT32_MAX||
 uint64_t(u.counts[0])+u.counts[1]>surfaceCapacity||uint64_t(u.counts[2])+u.counts[3]>lightCapacity||
 !std::isfinite(u.params[0])||u.params[0]<=0||!d.gpuHealthy())return false;
 gfx::BufferHandle h[]={surfaces,lights,candidates};
 for(int i=0;i<3;++i){if(!h[i].valid())return false;for(int j=0;j<i;++j)if(h[i].id==h[j].id)return false;}
 if(!d.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{d};
 for(int i=0;i<3;++i)d.setComputeBuffer(i,h[i]);
 d.setComputeUniforms(&u,sizeof u);return d.dispatchChecked(uint32_t(n),1);
}
}
