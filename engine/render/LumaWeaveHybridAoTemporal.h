#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/ao_screen.h"
#include "LumaWeaveHybridAoOwner.h"
#include "LumaWeaveHybridAoComputeBackend.h"
#include "HybridAoReactiveHistory.h"
#include "LumaWeaveHybridAoPoseHistoryBounds.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <functional>
#include <memory>
namespace nemi::render::hybrid {
// Stable view identity + explicit host revision of ALL relevant occluders,
// receiver transforms/materials, streaming and world origin. Camera cuts
// increment epoch; sequence advances once per presented view, including gaps.
// Camera-only reprojection is unsafe for independently moving geometry unless
// the host invalidates this revision. Motion mode needs a certified per-pixel
// correspondence and unchanged relevant AO transport (or reactive rejection).
struct HybridAoTemporalSettings {
 bool enabled{},staticGeometryCertified{},motionGeometryCertified{};
 uint64_t world{},camera{},epoch{},sceneRevision{},sequence{},memoryBudget{},workBudget{};
 float worldTolerance{0.15f},normalThreshold{0.9f},historyWeight{0.85f},minConfidence{0.5f};
 uint32_t maxFrames{16};
 bool reactiveGeometryCertified{}; // camera-only reprojection outside changed source support
 bool valid()const{
  return enabled&&(unsigned(staticGeometryCertified)+unsigned(motionGeometryCertified)+unsigned(reactiveGeometryCertified)==1)&&world&&camera&&epoch&&sceneRevision&&sequence&&
   memoryBudget>=3*80&&workBudget>=10&&worldTolerance>0&&worldTolerance<=1e6&&
   normalThreshold>=0&&normalThreshold<=1&&historyWeight>=0&&historyWeight<1&&
   minConfidence>0&&minConfidence<=1&&maxFrames>=1&&maxFrames<=64;
 }
};
// GPU-authored per LOW receiver pixel, matching the exact receiver center.
// identity: persistent entity ID low/high, stable surface/primitive ID,
// nonzero generation. The same identity is required across history frames.
// previousPosition.w=1 and previousNormal.w=1 certify the preceding surface
// correspondence and locally compatible AO transport; 0 rejects reuse (new,
// occluded, reactive or changed occluders). Previous normal is in world space.
// A valid current identity can still seed history when previous data is absent.
struct alignas(16) HybridAoMotionGuide {
 float previousPosition[4],previousNormal[4];
 uint32_t identity[4];
};
static_assert(sizeof(HybridAoMotionGuide)==48);
struct HybridAoMotionInput {
 HybridLightingBuffer guides{};
 uint64_t world{},camera{},epoch{},sceneRevision{},sequence{},previousSequence{};
 uint32_t width{},height{},fullWidth{},fullHeight{};
 bool certified{};
 bool matches(const HybridAoTemporalSettings& s,uint32_t w,uint32_t h,
              uint32_t fw,uint32_t fh) const {
  uint64_t n=uint64_t(w)*h;
  return certified&&s.motionGeometryCertified&&guides.handle.valid()&&n&&n<=guides.bytes/48&&
   world==s.world&&camera==s.camera&&epoch==s.epoch&&sceneRevision==s.sceneRevision&&
   sequence==s.sequence&&sequence!=0&&previousSequence==sequence-1&&
   width==w&&height==h&&fullWidth==fw&&fullHeight==fh;
 }
};
// The first two float4s are exactly the weighted AO result ABI. The next
// two are the geometry guide + age. Visibility.x/bent normal are filtered
// estimates; y/z/w remain CURRENT-frame evidence, never accumulated proof.
struct alignas(16) HybridAoHistoryPixel {
 HybridAoWeightedResult ao;
 float positionAge[4],normal[4];
 uint32_t identity[4];
};
static_assert(sizeof(HybridAoHistoryPixel)==80);
struct alignas(16) HybridAoTemporalUniforms {
 float previousViewProjection[16];
 uint32_t extent[4]; // low w,h, previous valid, flip Y
 float settings[4]; // distance, normal, blend, minimum confidence
 uint32_t control[4]; // max age, zero-to-one clip, motion mode, reactive box count
 float reactiveLo[kHybridAoReactiveBoxes][4]{};
 float reactiveHi[kHybridAoReactiveBoxes][4]{};
 uint32_t gpuControl[4]{}; // extra pose-bounds trailer present, reserved
};
static_assert(kHybridAoReactiveBoxes==8&&kHybridAoPoseHistoryBoxes==4&&sizeof(HybridAoTemporalUniforms)==384);
inline gfx::ComputeHandle createHybridAoTemporal(gfx::Device& dev){
 if(!hybridAoComputeBackend(dev,5))return {};
 return compute::createPipeline(dev,compute::ao_screen::steady(),"Hybrid AO temporal reprojection");
}
bool dispatchHybridAoTemporal(gfx::Device& dev,gfx::ComputeHandle p,HybridLightingBuffer raw,HybridLightingBuffer receivers,
 HybridLightingBuffer prev,HybridLightingBuffer out,const HybridAoTemporalUniforms& u,uint64_t budget,
 HybridLightingBuffer motion={});
struct HybridAoTemporalResult {bool encoded{},historyUsed{},consumed{};};
// Bounded per-view GPU history. Four views, three slots per view. Reuse
// never overwrites a slot before its last read/write fence completes.
// Reading immediately preceding GPU-authored history on the same ordered
// queue is safe (RHI Metal encoder order / Vulkan compute memory barriers).
// No CPU waits, CPU readback or cross-device use.
class HybridAoTemporalOwner {
 struct Kept;
 std::unique_ptr<Kept> kept_; // engine/fledge/ao_steady.fdg
public:
 HybridAoTemporalOwner();
 ~HybridAoTemporalOwner();
 HybridAoTemporalOwner(const HybridAoTemporalOwner&)=delete;
 HybridAoTemporalOwner& operator=(const HybridAoTemporalOwner&)=delete;
 uint64_t bytes()const;
 void invalidate(uint64_t world,uint64_t camera);
 HybridAoTemporalResult run(gfx::Device& dev,HybridLightingBuffer raw,HybridLightingBuffer receivers,
  const HybridAoViewRequest& request,const HybridAoTemporalSettings& settings,const HybridAoReceiverParams& receiver,
  const float (&viewProjection)[16],uint64_t tableRevision,const std::function<bool(HybridLightingBuffer)>& consume,const HybridAoMotionInput& motion={},uint32_t traceSource=0,const HybridAoReactiveHistory& reactive={},const HybridAoPoseHistoryInput& pose={});
 bool canShutdown(uint64_t completed)const;
 void shutdownAfterGpuIdle();
};
}
