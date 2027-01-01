#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/ao_hardware.h"
#include "LumaWeaveHybridAoNativeOpaqueValidation.h"
#include "LumaWeaveHybridAoNativeAssistAdaptive.h"
#include <memory>

namespace nemi::render::hybrid {
// Hardware hits are distance hints only. Trace a shorter segment with the
// existing conservative opaque BVH algorithm, then accept only a proved
// nearest HIT strictly inside that prefix. No native miss is trusted.
// Otherwise run the original full traversal for this ray. The original
// rays, radius, evidence ABI and single HDR consumer remain unchanged.
struct HybridAoNativeRays; // engine/render/fledge/AoHardware.cpp
struct HybridAoNativeAssistLayout {
 uint32_t rays{},prefixVisits{};
 uint64_t bytes{},work{};
 bool valid()const{return rays&&prefixVisits&&bytes&&work;}
};
HybridAoNativeAssistLayout hybridAoNativeAssistLayout(uint64_t rays,uint32_t maxVisits); // engine/fledge/ao_ahead.fdg
inline gfx::ComputeHandle createHybridAoNativePrefix(gfx::Device& d){
 if(!d.info().rayTracingHardware||!hybridAoComputeBackend(d,3))return {};
 return compute::createPipeline(d,compute::ao_hardware::shorter(),"Native AO prefix rays");
}
struct HybridAoNativeAssistCompleted {
 uint64_t sourceId{},revision{},view{},fence{};
 uint32_t rays{},invalid{},noPrefixFallback{},accepted{},prefixFallback{};
 bool valid{};
};
struct HybridAoNativeAssistReport {
 bool requested{},sceneReady{},encoded{},countsSubmitted{}; // submission, not measured speedup
 bool adaptive{},comparable{},selected{},warmGeometry{},attempted{};
 HybridAoNativeAssistTimingReport timing{};
 uint64_t sourceId{},revision{},view{},fence{};
 uint32_t rays{};
 HybridAoNativeAssistCompleted completed{};
};
// Exact histogram of the decision words from the actual fallback kernel.
// Distinct input/output buffers; first pass consumes uint decisions,
// later passes consume uint4 partial sums. Final 32 bytes include count
// and reserved zero words for validation after asynchronous readback.
inline gfx::ComputeHandle createHybridAoNativeAssistReduce(gfx::Device& d){
 if(!hybridAoComputeBackend(d,2))return {};
 return compute::createPipeline(d,compute::ao_hardware::decisions(),"Native AO actual prefix decision counts");
}
class HybridAoNativeAssistOwner {
public:
 HybridAoNativeAssistOwner();
 ~HybridAoNativeAssistOwner();
 HybridAoNativeAssistOwner(const HybridAoNativeAssistOwner&)=delete;
 HybridAoNativeAssistOwner& operator=(const HybridAoNativeAssistOwner&)=delete;
 uint64_t bytes()const;
 void collect(uint64_t completed);
 HybridAoNativeAssistCompleted latest(uint64_t source,uint64_t revision)const;
 // Writes only final AO evidence. Caller may overwrite the entire output
 // with the ordinary software path after a healthy refusal, BEFORE HDR.
 bool run(gfx::Device& d,const HybridAoNativeOpaquePublication& native,const HybridAoSoftwareScene& software,
          uint64_t token,HybridLightingBuffer rays,HybridLightingBuffer evidence,uint32_t count,
          float error,float tolerance,uint64_t memoryBudget,uint64_t workBudget,bool* countsSubmitted=nullptr);
 void trimCompleted();
 bool canShutdown(uint64_t completed)const;
 void shutdownAfterGpuIdle();
private:
 std::unique_ptr<HybridAoNativeRays> kept_;
};
}
