#pragma once
#include "LumaWeaveHybridNativeRuntime.h"
#include "LumaWeaveHybridAoWeighted.h"
namespace nemi::render::hybrid {
// Fused evidence layout differs from AO evidence: nearest interval must
// be reduced to a certified distance estimate by the conversion callback.
using HybridNativeAoConvert=std::function<bool(HybridLightingBuffer,HybridLightingBuffer,uint32_t)>;
bool encodeHybridNativeAoFrame(gfx::Device& dev,HybridNativeRuntime& runtime,
 const RtFrameResources& scene,gfx::ComputeHandle generate,gfx::ComputeHandle resolve,
 HybridLightingBuffer receivers,HybridLightingBuffer ranges,HybridLightingBuffer aoEvidence,HybridLightingBuffer output,
 uint32_t count,uint32_t samples,uint32_t frame,uint64_t completed,
 HybridNativePackParams params,uint64_t budget,const HybridNativeAoConvert& convert,const HybridOrder& order);   // engine/fledge/mixed_rays.fdg
// After successful acquire, caller must finish runtime with submission fence
// even if later encoding fails. Conversion must not certify uncertain distance.
// Caller owns receiver generation, auxiliary buffers and final composition.
}
