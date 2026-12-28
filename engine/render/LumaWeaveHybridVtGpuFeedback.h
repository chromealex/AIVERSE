#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_surface.h"
#include "LumaWeaveHybridVirtualTexture.h"
#include "LumaWeaveHybridVtFeedback.h"
namespace nemi::render::hybrid {
struct alignas(16) HybridVtGpuRequest {uint32_t key[4];float priority[4];};
static_assert(sizeof(HybridVtGpuRequest)==32);
struct alignas(16) HybridVtFeedbackParams{uint32_t counts[4],extra[4];};
inline gfx::ComputeHandle createHybridVtFeedback(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::mixed_surface::pagesOf(),
  "Hybrid VT feedback");
}
inline bool dispatchHybridVtFeedback(gfx::Device& dev,gfx::ComputeHandle p,HybridLightingBuffer queries,HybridLightingBuffer weights,HybridLightingBuffer requests,const HybridVtFeedbackParams& u,uint64_t budget){
 uint32_t n=u.counts[0];
 if(!p.valid()||!dev.gpuHealthy()||!dev.supportsCompute()||!n||n>UINT32_MAX/2||n>budget/2||!u.counts[1]||u.counts[1]>(1u<<20)||!u.counts[2]||u.counts[2]>(1u<<20)||!u.counts[3]||u.counts[3]>30||!u.extra[0]||u.extra[0]>(1u<<16))return false;
 HybridLightingBuffer b[]={queries,weights,requests};uint64_t sizes[]={uint64_t(n)*64,uint64_t(n)*4,uint64_t(n)*64};
 for(unsigned i=0;i<3;++i){if(!b[i].handle.valid()||b[i].bytes<sizes[i])return false;for(unsigned j=0;j<i;++j)if(b[i].handle.id==b[j].handle.id)return false;}
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 for(unsigned i=0;i<3;++i)dev.setComputeBuffer(i,b[i].handle);
 dev.setComputeUniforms(&u,sizeof u);return dev.dispatchChecked(n);
}
// Fixed two records per ray, zero priority means invalid. No atomics.
// Host retains resource snapshot and filters resident/pending pages.
}
