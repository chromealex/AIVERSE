#pragma once
#include "LumaWeaveHybridSdfSurfaceHit.h"
#include "LumaWeaveHybridSdfClipTraceDispatch.h"
namespace aiverse::render::hybrid {
inline gfx::ComputeHandle createSdfSurfaceHitPipeline(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 auto m=sdfSurfaceHitMetal(),g=sdfSurfaceHitGLSL();gfx::ComputeDesc d{};
 d.msl=m.c_str();d.glsl=g.c_str();d.label="SDF surface refinement";
 d.vulkanLayout=gfx::VulkanComputeLayout::StorageUniforms;d.storageUniformSlots=9;d.localSizeX=64;d.localSizeY=1;
 return dev.createCompute(d);
}
template<class Order>
bool dispatchSdfTraceSurface(gfx::Device& dev,gfx::ComputeHandle trace,gfx::ComputeHandle refine,
 const SdfClipTraceBuffers& b,const SdfClipTraceParams& u,uint64_t lookupBudget,Order order){
 uint64_t rays=u.counts[0],levels=u.counts[1],steps=u.limits[0],refinement=u.limits[2];
 if(!trace.valid()||!refine.valid()||!rays||!levels||levels>16||!steps||steps>1024||
 !refinement||refinement>64||!std::isfinite(u.settings[2])||u.settings[2]<=0||
 !std::isfinite(u.settings[3])||u.settings[3]<=0)return false;
 // Two bracket samples, bounded bisection and six normal samples.
 uint64_t cost=steps+refinement+8;
 if(rays>lookupBudget/levels/cost)return false;
 if(!dispatchSdfClipTrace(dev,trace,b,u,rays*levels*steps)||!order())return false;
 // Reuse checked binding path; its step budget is a conservative proxy
 // for the number of refinement samples. Shader uses limits.z.
 auto params=u;params.limits[0]=uint32_t(refinement+8);
 if(!dispatchSdfClipTrace(dev,refine,b,params,rays*levels*(refinement+8)))return false;
 return order();
}
// Order must encode actual storage visibility between passes and consumers.
// On failure discard output; host owns pipelines, snapshot leases and fences.
}
