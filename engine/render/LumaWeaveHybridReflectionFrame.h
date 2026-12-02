#pragma once
#include "LumaWeaveHybridReflectionResolve.h"
namespace aiverse::render::hybrid {
struct HybridReflectionFrameBuffers {
 HybridLightingBuffer receivers,rays,samples,resolveInputs,output;
};
// TraceAndPack must encode tracing, visibility resolution and packing of
// matching receiver/sample/incident-radiance records. Unknown visibility
// must remain unknown; it is not evidence of an environment miss.
// Its budget is a separate upper bound on tracing and packing work.
template<class TraceAndPack,class Order>
bool encodeHybridReflectionFrame(gfx::Device& dev,gfx::ComputeHandle generate,
 gfx::ComputeHandle resolve,const HybridReflectionFrameBuffers& b,
 const HybridReflectionResolveParams& params,uint64_t budget,uint64_t traceBudget,
 TraceAndPack traceAndPack,Order order){
 uint64_t n=params.counts[0];
 if(!n||traceBudget>budget||n>(budget-traceBudget)/2||!traceBudget||
 !(params.settings[0]>0&&params.settings[0]<=1e10f))return false;
 HybridLightingBuffer all[]={b.receivers,b.rays,b.samples,b.resolveInputs,b.output};
 for(unsigned i=0;i<5;++i){
  if(!all[i].handle.valid())return false;
  for(unsigned j=0;j<i;++j)if(all[i].handle.id==all[j].handle.id)return false;
 }
 if(n>b.receivers.bytes/sizeof(HybridReflectionReceiver)||
 n>b.rays.bytes/sizeof(SdfVolumeGpuRay)||n>b.samples.bytes/sizeof(HybridReflectionSample)||
 n>b.resolveInputs.bytes/sizeof(HybridReflectionResolveInput)||n>b.output.bytes/16)return false;
 if(!dispatchHybridReflectionRays(dev,generate,b.receivers,b.rays,b.samples,uint32_t(n),n)||!order())return false;
 if(!traceAndPack(b,uint32_t(n),traceBudget)||!order())return false;
 if(!dispatchHybridReflectionResolve(dev,resolve,b.resolveInputs,b.output,params,n))return false;
 return order();
}
// Host owns actual buffer capacities, barriers, submission and lifetime.
// Failed frames must not publish partially written outputs.
}
