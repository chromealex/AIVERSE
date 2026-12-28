#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/probe_lamps.h"
#include "LumaWeaveDdgiLightCandidates.h"
namespace nemi::render::hybrid {
struct alignas(16) DdgiShadowRay {float origin[4]{},direction[4]{};uint32_t source[4]{};};
static_assert(sizeof(DdgiShadowRay)==48);
inline gfx::ComputeHandle createDdgiShadowQueuePipeline(gfx::Device& d){
 if(!d.supportsCompute()||!d.gpuHealthy()||(d.info().backend!=gfx::Backend::Metal&&d.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(d,compute::probe_lamps::shadowRays(),"DDGI shadow queue");
}
// Counter records attempted reservations; consumer must clamp to queue capacity.
// Caller owns actual capacities and ordered resource lifetime.
inline bool dispatchDdgiShadowQueue(gfx::Device& d,gfx::ComputeHandle pipeline,gfx::BufferHandle candidates,
 gfx::BufferHandle rays,gfx::BufferHandle counter,uint32_t count,uint32_t candidateCapacity,uint32_t queueCapacity,uint64_t maxPairs){
 if(!pipeline.valid()||!count||count>candidateCapacity||count>maxPairs||!queueCapacity||!d.gpuHealthy())return false;
 gfx::BufferHandle h[]={candidates,rays,counter};
 for(int i=0;i<3;++i){if(!h[i].valid())return false;for(int j=0;j<i;++j)if(h[i].id==h[j].id)return false;}
 uint32_t zero=0;if(!d.updateStorageBufferChecked(counter,&zero,sizeof zero))return false;
 if(!d.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{d};
 for(int i=0;i<3;++i)d.setComputeBuffer(i,h[i]);
 uint32_t u[]={count,queueCapacity,0,0};d.setComputeUniforms(u,sizeof u);
 return d.dispatchChecked(count,1);
}
}
