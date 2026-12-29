#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/ao_screen.h"
#include "LumaWeaveHybridLightingDispatch.h"
#include "LumaWeaveHybridAoComputeBackend.h"
namespace nemi::render::hybrid {
struct alignas(16) HybridAoReceiver {float positionRadius[4],normalBias[4],settings[4];};
static_assert(sizeof(HybridAoReceiver)==48);
inline gfx::ComputeHandle createHybridAoRays(gfx::Device& dev){
 if(!hybridAoComputeBackend(dev,3))return {};
 return compute::createPipeline(dev,compute::ao_screen::spread(),"Hybrid AO rays");
}
inline bool dispatchHybridAoRays(gfx::Device& dev,gfx::ComputeHandle p,HybridLightingBuffer receivers,HybridLightingBuffer rays,HybridLightingBuffer ranges,uint32_t count,uint32_t perReceiver,uint32_t frame,uint64_t budget){
 uint64_t n=uint64_t(count)*perReceiver;
 if(!p.valid()||!dev.gpuHealthy()||!dev.supportsCompute()||!count||!perReceiver||perReceiver>1024||n>UINT32_MAX||n>budget)return false;
 HybridLightingBuffer b[]={receivers,rays,ranges};uint64_t sizes[]={uint64_t(count)*48,n*32,uint64_t(count)*16};
 for(unsigned i=0;i<3;++i){if(!b[i].handle.valid()||b[i].bytes<sizes[i])return false;for(unsigned j=0;j<i;++j)if(b[i].handle.id==b[j].handle.id)return false;}
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 for(unsigned i=0;i<3;++i)dev.setComputeBuffer(i,b[i].handle);
 uint32_t u[]={uint32_t(n),perReceiver,frame,0u};dev.setComputeUniforms(u,sizeof u);return dev.dispatchChecked(uint32_t(n));
}
// Invalid receivers emit invalid rays; downstream must preserve unknown.
// Equal-weight cosine hemisphere samples, frame-rotated azimuth.
}
