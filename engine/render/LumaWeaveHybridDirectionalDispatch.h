#pragma once
#include "LumaWeaveHybridDirectionalSample.h"
#include "LumaWeaveHybridLightingDispatch.h"
namespace aiverse::render::hybrid {
struct alignas(16) HybridProbeUpdateParams {uint32_t counts[4];float settings[4];};
static_assert(sizeof(HybridProbeUpdateParams)==32);
inline gfx::ComputeHandle createHybridDirectionalPipeline(gfx::Device& dev,bool update){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 auto m=update?hybridDirectionalUpdateMetal():hybridDirectionalSampleMetal();
 auto g=update?hybridDirectionalUpdateGLSL():hybridDirectionalSampleGLSL();
 gfx::ComputeDesc d{};d.msl=m.c_str();d.glsl=g.c_str();d.label=update?"GI probe update":"GI probe sample";
 d.vulkanLayout=gfx::VulkanComputeLayout::StorageUniforms;d.storageUniformSlots=9;d.localSizeX=64;d.localSizeY=1;
 return dev.createCompute(d);
}
inline bool hybridProbeBindings(const HybridLightingBuffer* b,unsigned n){
 for(unsigned i=0;i<n;++i){if(!b[i].handle.valid())return false;
 for(unsigned j=0;j<i;++j)if(b[i].handle.id==b[j].handle.id)return false;}
 return true;
}
inline bool dispatchHybridProbeUpdate(gfx::Device& dev,gfx::ComputeHandle p,
 HybridLightingBuffer probes,HybridLightingBuffer updates,HybridLightingBuffer ranges,
 const HybridProbeUpdateParams& u,uint64_t budget){
 HybridLightingBuffer b[]={probes,updates,ranges};
 uint64_t n=u.counts[0],m=u.counts[1],cap=u.counts[2];
 if(!p.valid()||!dev.supportsCompute()||!dev.gpuHealthy()||!hybridProbeBindings(b,3)||
 !n||!m||!cap||cap>1024||n>budget/6/cap||n>probes.bytes/sizeof(HybridDirectionalProbe)||
 m>updates.bytes/sizeof(HybridProbeUpdate)||n>ranges.bytes/8||
 !std::isfinite(u.settings[0])||u.settings[0]<=0)return false;
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 for(unsigned i=0;i<3;++i)dev.setComputeBuffer(i,b[i].handle);
 dev.setComputeUniforms(&u,sizeof u);return dev.dispatchChecked(uint32_t(n));
}
inline bool dispatchHybridProbeSample(gfx::Device& dev,gfx::ComputeHandle p,
 HybridLightingBuffer probes,HybridLightingBuffer queries,HybridLightingBuffer candidates,
 HybridLightingBuffer output,const uint32_t (&counts)[4],uint64_t budget){
 HybridLightingBuffer b[]={probes,queries,candidates,output};
 uint64_t n=counts[0],np=counts[1],nc=counts[2],cap=counts[3];
 if(!p.valid()||!dev.supportsCompute()||!dev.gpuHealthy()||!hybridProbeBindings(b,4)||
 !n||!np||!nc||!cap||cap>256||n>budget/6/cap||np>probes.bytes/sizeof(HybridDirectionalProbe)||
 n>queries.bytes/sizeof(HybridProbeQuery)||nc>candidates.bytes/sizeof(HybridProbeCandidate)||n>output.bytes/16)return false;
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 for(unsigned i=0;i<4;++i)dev.setComputeBuffer(i,b[i].handle);
 dev.setComputeUniforms(counts,sizeof counts);return dev.dispatchChecked(uint32_t(n));
}
// Host validates payloads, initializes probes, orders storage access and retains buffers through completion.
}
