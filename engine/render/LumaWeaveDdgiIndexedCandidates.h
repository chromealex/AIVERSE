#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/probe_lamps.h"
#include "LumaWeaveDdgiLightCandidates.h"
namespace nemi::render::hybrid {
struct alignas(16) DdgiIndexedCandidateUniforms {
 uint32_t tile[4]{},counts[4]{};float params[4]{};
};
inline gfx::ComputeHandle createDdgiIndexedCandidatesPipeline(gfx::Device& d){
 if(!d.supportsCompute()||!d.gpuHealthy()||(d.info().backend!=gfx::Backend::Metal&&d.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(d,compute::probe_lamps::fromNearLamps(),"DDGI indexed candidates");
}
inline bool dispatchDdgiIndexedCandidates(gfx::Device& d,gfx::ComputeHandle pipeline,
 gfx::BufferHandle surfaces,gfx::BufferHandle lights,gfx::BufferHandle output,gfx::BufferHandle cells,gfx::BufferHandle indices,
 const DdgiIndexedCandidateUniforms& u,uint32_t surfaceCapacity,uint32_t lightCapacity,uint32_t cellCapacity,
 uint32_t indexCapacity,uint32_t pairCapacity,uint64_t maxPairs){
 uint64_t pairs=uint64_t(u.tile[1])*u.tile[3];
 if(!pipeline.valid()||!pairs||pairs>pairCapacity||pairs>maxPairs||uint64_t(u.tile[0])+u.tile[1]>surfaceCapacity||
 uint64_t(u.tile[2])+u.tile[3]>UINT32_MAX||u.counts[0]>lightCapacity||u.counts[1]>cellCapacity||
 u.counts[3]>indexCapacity||u.counts[2]>u.counts[3]||!std::isfinite(u.params[0])||u.params[0]<=0||
 !std::isfinite(u.params[1])||u.params[1]<=0||!d.gpuHealthy())return false;
 gfx::BufferHandle h[]={surfaces,lights,output,cells,indices};
 for(int i=0;i<5;++i){if(!h[i].valid())return false;for(int j=0;j<i;++j)if(h[i].id==h[j].id)return false;}
 if(!d.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{d};
 for(int i=0;i<5;++i)d.setComputeBuffer(i,h[i]);
 d.setComputeUniforms(&u,sizeof u);return d.dispatchChecked(uint32_t(pairs),1);
}
}
