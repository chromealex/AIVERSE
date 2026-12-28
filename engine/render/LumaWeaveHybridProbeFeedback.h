#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_probes.h"
#include "LumaWeaveHybridDirectionalDispatch.h"
namespace nemi::render::hybrid {
struct alignas(16) HybridFeedbackIdentity {uint32_t revisionLo,revisionHi,frame,reserved;};
static_assert(sizeof(HybridFeedbackIdentity)==16);
inline gfx::ComputeHandle createHybridFeedback(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::mixed_probes::found(),
  "GI probe feedback");
}
inline bool dispatchHybridFeedback(gfx::Device& dev,gfx::ComputeHandle p,HybridLightingBuffer resolved,
 HybridLightingBuffer rays,HybridLightingBuffer identities,HybridLightingBuffer updates,uint32_t count,uint64_t budget){
 HybridLightingBuffer b[]={resolved,rays,identities,updates};
 if(!p.valid()||!dev.gpuHealthy()||!dev.supportsCompute()||!count||count>budget||!hybridProbeBindings(b,4)||
 count>resolved.bytes/sizeof(HybridLightingOutput)||count>rays.bytes/sizeof(SdfVolumeGpuRay)||
 count>identities.bytes/sizeof(HybridFeedbackIdentity)||count>updates.bytes/sizeof(HybridProbeUpdate))return false;
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 for(unsigned i=0;i<4;++i)dev.setComputeBuffer(i,b[i].handle);
 uint32_t u[4]={count,0,0,0};dev.setComputeUniforms(u,sizeof u);return dev.dispatchChecked(count);
}
// Host supplies matching identities and contiguous per-probe ranges.
// Cache-only fallback is rejected to avoid uncontrolled energy feedback.
}
