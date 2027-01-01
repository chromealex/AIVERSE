#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/ao_hardware.h"
#include "LumaWeaveHybridAoNativeOpaqueValidation.h"
#include <memory>

namespace nemi::render::hybrid {
// Diagnostic-only full-batch concordance. No second software traversal,
// no HDR writes and no CPU readback of geometry, rays or per-ray evidence.
struct HybridAoNativeRays; // engine/render/fledge/AoHardware.cpp
struct HybridAoNativeDiagnosticLayout {
 uint32_t rays{},aWords{},bWords{}; // words here are uint4 records
 uint64_t bytes{},work{};
 bool valid()const{return rays&&bytes&&work;}
};
HybridAoNativeDiagnosticLayout hybridAoNativeDiagnosticLayout(uint64_t rays); // engine/fledge/ao_ahead.fdg
inline gfx::ComputeHandle createHybridAoNativeDiagnosticReduce(gfx::Device& d){
 if(!hybridAoComputeBackend(d,3))return {};
 return compute::createPipeline(d,compute::ao_hardware::answers(),"Native AO diagnostic counts");
}
struct HybridAoNativeDiagnosticCompleted {
 uint64_t sourceId{},view{},fence{},revision{};
 uint32_t agreedHits{},agreedMisses{},conflicts{},unknown{},rays{};
 bool valid{},geometryValid{};
};
struct HybridAoNativeDiagnosticReport {
 uint64_t sourceId{},submittedView{},submittedFence{};
 uint32_t submittedRays{};
 bool requested{},sceneReady{},submitted{};
 HybridAoNativeDiagnosticCompleted completed{};
};
class HybridAoNativeDiagnosticOwner {
public:
 HybridAoNativeDiagnosticOwner();
 ~HybridAoNativeDiagnosticOwner();
 HybridAoNativeDiagnosticOwner(const HybridAoNativeDiagnosticOwner&)=delete;
 HybridAoNativeDiagnosticOwner& operator=(const HybridAoNativeDiagnosticOwner&)=delete;
 uint64_t bytes()const;
 HybridAoNativeDiagnosticCompleted latest(uint64_t world)const;
 void collect(uint64_t completed);
 bool submit(gfx::Device& d,const HybridAoNativeOpaquePublication& native,const HybridAoSoftwareScene& software,
  uint64_t token,HybridLightingBuffer rays,HybridLightingBuffer reference,uint32_t count,float error,float tolerance,
  uint64_t memoryBudget,uint64_t workBudget);
 void trimCompleted();
 bool canShutdown(uint64_t completed)const;
 void shutdownAfterGpuIdle();
private:
 std::unique_ptr<HybridAoNativeRays> kept_;
};
}
