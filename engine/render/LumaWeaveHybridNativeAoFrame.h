#pragma once
#include "LumaWeaveHybridNativeRuntime.h"
#include "LumaWeaveHybridAoWeighted.h"
namespace aiverse::render::hybrid {
// Fused evidence layout differs from AO evidence: nearest interval must
// be reduced to a certified distance estimate by the conversion callback.
template<class Convert,class Order>
bool encodeHybridNativeAoFrame(gfx::Device& dev,HybridNativeRuntime& runtime,
 const RtFrameResources& scene,gfx::ComputeHandle generate,gfx::ComputeHandle resolve,
 HybridLightingBuffer receivers,HybridLightingBuffer ranges,HybridLightingBuffer aoEvidence,HybridLightingBuffer output,
 uint32_t count,uint32_t samples,uint32_t frame,uint64_t completed,
 HybridNativePackParams params,uint64_t budget,Convert convert,Order order){
 uint64_t n=uint64_t(count)*samples;
 if(!n||samples>1024||n>UINT32_MAX/4||n>budget/12||!generate.valid()||!resolve.valid())return false;
 HybridLightingBuffer rays;
 if(!runtime.acquire(completed,rays))return false;
 params.counts[0]=uint32_t(n);
 uint32_t counts[]={count,uint32_t(n),samples,0};
 return dispatchHybridAoRays(dev,generate,receivers,rays,ranges,count,samples,frame,n)&&order()&&
 runtime.encode(scene,params,n*9,order)&&convert(runtime.result(),aoEvidence,uint32_t(n))&&order()&&
 dispatchHybridAoWeighted(dev,resolve,aoEvidence,rays,ranges,output,counts,n)&&order();
}
// After successful acquire, caller must finish runtime with submission fence
// even if later encoding fails. Conversion must not certify uncertain distance.
// Caller owns receiver generation, auxiliary buffers and final composition.
}
