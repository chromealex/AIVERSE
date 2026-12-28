#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/ao_screen.h"
#include "LumaWeaveHybridLightingDispatch.h"
namespace nemi::render::hybrid {
struct alignas(16) HybridAoRange {uint32_t offset,count,reserved[2];};
struct alignas(16) HybridAoResult {float visibility,confidence,lower,upper;};
static_assert(sizeof(HybridAoResult)==16);
inline gfx::ComputeHandle createHybridAo(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::ao_screen::shares(),"Hybrid AO visibility");
}
inline bool dispatchHybridAo(gfx::Device& dev,gfx::ComputeHandle p,HybridLightingBuffer resolved,HybridLightingBuffer ranges,HybridLightingBuffer output,const uint32_t (&counts)[4],uint64_t budget){
 if(!p.valid()||!dev.gpuHealthy()||!dev.supportsCompute()||!counts[0]||!counts[1]||!counts[2]||counts[2]>1024||counts[0]>budget/counts[2])return false;
 HybridLightingBuffer b[]={resolved,ranges,output};uint64_t sizes[]={uint64_t(counts[1])*sizeof(HybridLightingOutput),uint64_t(counts[0])*16,uint64_t(counts[0])*16};
 for(unsigned i=0;i<3;++i){if(!b[i].handle.valid()||b[i].bytes<sizes[i])return false;for(unsigned j=0;j<i;++j)if(b[i].handle.id==b[j].handle.id)return false;}
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 for(unsigned i=0;i<3;++i)dev.setComputeBuffer(i,b[i].handle);
 dev.setComputeUniforms(counts,sizeof counts);return dev.dispatchChecked(counts[0]);
}
// Equal-weight cosine-distributed hemisphere rays within AO radius.
// Bounds describe sampled visibility, not statistical confidence intervals.
// Unknown rays are not misses; host blends using coverage and supplies rays.
}
