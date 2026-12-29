#pragma once
#include "LumaWeaveHybridViewRuntime.h"
#include "LumaWeaveHybridResolution.h"
#include "LumaWeaveHybridResolutionGovernor.h"
#include <memory>
namespace nemi::render::hybrid {
// Kernels and the pictures of up to 32 cameras of a device. engine/fledge/mixed_screen.fdg
class HybridCoordinator {
 std::unique_ptr<HybridViews> all_;
public:
 HybridCoordinator();
 ~HybridCoordinator();
 HybridCoordinator(const HybridCoordinator&)=delete;
 HybridCoordinator& operator=(const HybridCoordinator&)=delete;
 bool init(gfx::Device& dev,uint64_t budget);
 uint64_t bytes() const;
 // Observe once per completed frame, not once per camera.
 bool observeFrame(float gpuMs,float targetMs,bool thermalPressure);
 // One completed sample per device frame, never per camera.
 bool observeMobileFrame(uint64_t serial,float gpuMs,float targetMs,ThermalPressure thermal,bool memoryPressure);
 void setMobileQualityCeiling(ResolutionTier tier);
 TraceExtent traceExtent(uint32_t w,uint32_t h)const;
 // Auxiliary cameras may use a lower quality ceiling without changing global telemetry.
 HybridViewRuntime* acquireMobileView(const ViewResourceKey& key,uint32_t limit,
   uint64_t completedFence,ResolutionTier ceiling,uint32_t modes=7);
 HybridViewRuntime* acquireAdaptive(const ViewResourceKey& key,uint32_t limit,
                                    uint64_t completedFence,uint32_t modes=7);
 const HybridPipelines& pipelines() const;
 bool extendedComposite()const;
 gfx::ComputeHandle compositePipeline() const;
 // Resize is admitted only after the previous GPU uses are complete.
 // Host must not call during unsubmitted work involving the old view.
 HybridViewRuntime* acquire(const ViewResourceKey& key,uint32_t w,uint32_t h,
                            uint32_t limit,uint64_t completedFence,uint32_t modes=7);
 // Mark every encoded use after submission, including partial failures.
 void markSubmitted(uint64_t fence);
 bool remove(uint64_t world,uint64_t camera,uint64_t completedFence);
 bool shutdown(uint64_t completedFence);
 // Only after full queue idle; never substitute frame count.
 void shutdownAfterGpuIdle();
};
}
