#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/ao_screen.h"
#include "LumaWeaveHybridAoRays.h"
namespace nemi::render::hybrid {
struct alignas(16) HybridAoEvidence {float distance[4];uint32_t validity[4];};
struct alignas(16) HybridAoWeightedResult {float visibility[4],bentNormal[4];};
static_assert(sizeof(HybridAoEvidence)==32);
static_assert(sizeof(HybridAoWeightedResult)==32);
inline gfx::ComputeHandle createHybridAoWeighted(gfx::Device& dev){
 if(!hybridAoComputeBackend(dev,4))return {};
 return compute::createPipeline(dev,compute::ao_screen::sums(),"Weighted AO and bent normal");
}
inline bool dispatchHybridAoWeighted(gfx::Device& dev,gfx::ComputeHandle p,HybridLightingBuffer evidence,HybridLightingBuffer rays,HybridLightingBuffer ranges,HybridLightingBuffer output,const uint32_t (&counts)[4],uint64_t budget){
 if(!p.valid()||!dev.gpuHealthy()||!dev.supportsCompute()||!counts[0]||!counts[1]||!counts[2]||counts[2]>1024||counts[3]>1||counts[0]>budget/counts[2])return false;
 HybridLightingBuffer b[]={evidence,rays,ranges,output};uint64_t sizes[]={uint64_t(counts[1])*32,uint64_t(counts[1])*32,uint64_t(counts[0])*16,uint64_t(counts[0])*32};
 for(unsigned i=0;i<4;++i){if(!b[i].handle.valid()||b[i].bytes<sizes[i])return false;for(unsigned j=0;j<i;++j)if(b[i].handle.id==b[j].handle.id)return false;}
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 for(unsigned i=0;i<4;++i)dev.setComputeBuffer(i,b[i].handle);
 dev.setComputeUniforms(counts,sizeof counts);return dev.dispatchChecked(counts[0]);
}
// Dedicated evidence ABI: known, occluded or fractional mode (2),
// certified nearest distance or bounded visibility, conflict. Host must populate; not interchangeable with SDF evidence.
// Bent direction is a visibility-weighted cosine-sample estimate.
}
