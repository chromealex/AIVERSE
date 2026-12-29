#pragma once
#include "HybridAoScenePolicy.h"
#include "LumaHost.h"
#include <atomic>
#include <array>
#include <cmath>
#include <limits>
#include <string>

namespace nemi::render::hybrid {
// One controller per primary presentation renderer. No simulation state,
// no camera re-entry, no additional animation tick. Call after beginScene
// and before any geometry submission, then finish after post resolve.
class SceneAoController {
 SceneAoPolicy policy_{};
 SceneAoPlan plan_{};
 uint64_t sourceId_{},sequence_{},cameraEpoch_{1};
 SceneAoEye lastCamera_{};
 bool admitted_{};
 std::string status_{"off"};
 gfx::Backend backend_{gfx::Backend::GL33};
 // High namespace reserved for automatic presentation hosts. Monotonic
 // across map/doc reloads and independently owned controllers.
 inline static std::atomic<uint64_t> nextDomain_{uint64_t(1)<<63};
 static uint64_t newDomain(){
  auto n=nextDomain_.load(std::memory_order_relaxed);
  while(n!=UINT64_MAX){
   if(nextDomain_.compare_exchange_weak(n,n+1,std::memory_order_relaxed))return n;
  }
  return 0;
 }
public:
 const SceneAoPolicy& policy()const{return policy_;}
 const SceneAoPlan& plan()const{return plan_;}
 const std::string& status()const{return status_;}
 bool requested()const{return policy_.mode!=SceneAoMode::Off;}
 bool admitted()const{return admitted_;}
 void configure(const SceneAoPolicy& policy){
  policy_=policy;sourceId_=requested()?newDomain():0;admitted_=false;plan_={};
  cameraEpoch_=1;lastCamera_.known=false;
  status_=requested()?"waiting for view":"off";
 }
 bool begin(LumaHost& host,gfx::Device& d,Renderer3D& renderer,PostProcess& downstream,
            uint32_t width,uint32_t height,bool coverageReady,const HybridAoReceiverRegion& region={}){
  admitted_=false;
  const bool replay=downstream.wantsSpecularGBuffer();
  const bool supported=downstream.active()&&hybridAoCompositeBackend(d)&&hybridAoTraceBackend(d,true,policy_.cutout())&&
   (!replay||d.supportsExactDepthReplay());
  coverageReady=coverageReady&&region.valid()&&(!region.enabled||(policy_.regionalWorld&&!policy_.cutout()&&!policy_.customSourcesCertified));
  plan_=planSceneAo(policy_,width,height,supported,coverageReady,replay);
  status_=sceneAoAdmissionName(plan_.status);
  if(!sourceId_||sequence_==UINT64_MAX)return false;
  // A refused requested view is a sequence gap, not a history hit.
  const uint64_t token=++sequence_;
  if(!plan_.ready()){
   if(host.pipeline)host.pipeline->invalidateHybridNativeAoHistory(sourceId_,1);
   lastCamera_.known=false;return false;
  }
  try{
   if(!host.mobileAoAvailable()&&!host.enableMobileSoftwareAoOnly(d,downstream,renderer.lights)){
    status_="AO wrapper unavailable";
    if(!host.softwareAoSetupError.empty())status_+=": "+host.softwareAoSetupError;
    return false;
   }
   auto& post=*host.pipeline;
   post.beginView(token);
   HybridAoViewRequest request{};
   request.width=plan_.width;request.height=plan_.height;request.samples=policy_.samples;
   request.memoryBudget=plan_.scratchBytes;request.workBudget=plan_.traceWork;
   request.radius=policy_.radius;request.bias=policy_.bias;request.epsilon=policy_.epsilon;
   request.distanceError=policy_.distanceError;request.certifiedMaterialRecords=request.completeCoverage=true;
   HybridAoPbrSettings settings{};
   settings.targetBudget=plan_.targetBytes;settings.workBudget=plan_.traceWork;
   settings.strength=policy_.strength;settings.allowReflectionReplay=d.supportsExactDepthReplay();
   // Native RT registrations can describe a different domain (e.g. hidden
   // objects). Until native and current presentation coverage are proven
   // equivalent, auto selects the available portable software RHI only.
   settings.softwareOnly=true;settings.receiverRegion=region;
   // Static camera reprojection uses current receiver guides and the exact
   // captured source proof, never the assumption that a game world is static.
   // Map/doc reconfiguration changes sourceId. Large camera jumps or a
   // projection-mode change conservatively reset history as well.
   if(!region.enabled&&plan_.historyBytes&&plan_.historyWork){
    const auto& camera=renderer.camera();
    const auto eye=camera.eye();
    const SceneAoEye now{{eye.x,eye.y,eye.z},{camera.target.x,camera.target.y,camera.target.z},camera.ortho,true};
    const auto move=sceneAoEyeMove(lastCamera_,now,policy_.radius);
    const bool finite=move!=SceneAoEyeMove::Lost;
    if(move!=SceneAoEyeMove::Near){
     post.invalidateHybridNativeAoHistory(sourceId_,1);
     if(cameraEpoch_!=UINT64_MAX)++cameraEpoch_;
    }
    lastCamera_=now;lastCamera_.known=finite;
    if(finite&&cameraEpoch_!=UINT64_MAX){
     auto& t=settings.temporal;
     t.enabled=t.staticGeometryCertified=true;
     t.world=sourceId_;t.camera=1;t.epoch=cameraEpoch_;t.sequence=token;
     // Resolved from the automatic snapshot before any MRT or AO dispatch.
     t.sceneRevision=token;t.memoryBudget=plan_.historyBytes;t.workBudget=plan_.historyWork;
     t.historyWeight=policy_.historyWeight;t.maxFrames=policy_.historyFrames;
     settings.automaticStaticTemporal=true;
     settings.automaticReactiveTemporal=policy_.reactiveTemporal;
     settings.automaticDeformedTemporal=settings.automaticReactiveTemporal&&policy_.deformedTemporal;
    }
   }else{
    post.invalidateHybridNativeAoHistory(sourceId_,1);lastCamera_.known=false;
   }
   HybridAoAutomaticCaptureSettings capture{};
   capture.sourceId=sourceId_;capture.arenaTriangles=policy_.triangles;
   capture.arenaNodes=policy_.nodes;capture.arenaInstances=policy_.instances;
   capture.maxPrimitives=policy_.maxPrimitives;capture.poseByteBudget=plan_.poseBytes;
   capture.poseVertexBudget=plan_.poseBytes/sizeof(ModelVertex);
   capture.customSourcesCertified=policy_.customSourcesCertified;
   capture.includeRegisteredSources=false;capture.excludePostOpaqueOverlays=true;
   capture.trackStableSceneRevision=!region.enabled;
   capture.prepareNativeOpaquePlan=(policy_.nativeValidation||policy_.nativeAssist)&&policy_.mode==SceneAoMode::Auto&&
     d.info().rayTracingHardware&&d.info().rayTracing&&!region.enabled&&
     !policy_.cutout()&&!policy_.customSourcesCertified&&!policy_.temporal;
   if(capture.prepareNativeOpaquePlan){
    settings.nativeAssist=policy_.nativeAssist&&!policy_.nativeValidation;
    settings.nativeAssistAdaptive=settings.nativeAssist&&policy_.nativeAssistAdaptive;
    settings.nativeValidationGeometryBytes=sceneAoMiB(policy_.nativeValidationGeometryMiB);
    settings.nativeValidationScratchBytes=sceneAoMiB(policy_.nativeValidationScratchMiB);
    settings.nativeValidationBuildWork=uint64_t(policy_.nativeValidationBuildMegaWork)*1000000;
    settings.nativeValidationWork=uint64_t(policy_.nativeValidationMegaWork)*1000000;
    capture.nativeStageBytes=settings.nativeValidationGeometryBytes;
    capture.nativeStageWork=settings.nativeValidationBuildWork;
   }
   capture.trackReactiveHistory=settings.automaticReactiveTemporal;
   capture.trackDeformedHistory=settings.automaticDeformedTemporal;
   if(capture.trackReactiveHistory)capture.reactiveHalo=std::nextafter(float(
    hybridAoRegionMinHalo(policy_.radius,policy_.bias,policy_.epsilon,policy_.distanceError,policy_.boundsPadding)
      +settings.temporal.worldTolerance),1024.f);
   capture.receiverRegion=region;
   capture.excludeNonOpaque=true;
   auto& cert=capture.certificate;
   cert.sceneToken=token;cert.geometryRevision=token;cert.maxVisits=policy_.maxVisits;
   cert.boundsPadding=policy_.boundsPadding;cert.distanceError=policy_.distanceError;
   cert.barycentricGuard=policy_.barycentricGuard;cert.parallelGuard=policy_.parallelGuard;
   cert.snapshotCertified=cert.opaqueTwoSided=cert.completeCoverage=cert.numericsCertified=true;
   cert.alphaCutoutCertified=policy_.cutout();cert.transmissionCertified=policy_.transmission();
   if(policy_.cutout()){
    capture.resourceAlpha.enabled=true;
    capture.resourceAlpha.mode=HybridAoResourceAlphaMode::SpatialMipEnvelope;
   }
   if(!host.configureMobileAutomaticAoPbr(renderer,request,settings,capture,plan_.geometryBytes,plan_.buildWork)){
    post.cancelHybridNativeAo();renderer.cancelAutomaticOpaqueAoGeometry();
    status_="view request rejected";return false;
   }
   backend_=d.info().backend;admitted_=true;status_="pending";return true;
  }catch(...){
   renderer.cancelAutomaticOpaqueAoGeometry();
   if(host.pipeline)host.pipeline->cancelHybridNativeAo();
   status_="view setup failed";return false;
  }
 }
 void finish(LumaHost& host,Renderer3D& renderer){
  if(!admitted_)return;
  admitted_=false;
  const auto capture=renderer.automaticOpaqueAoStats();
  if(!host.pipeline){status_="AO wrapper unavailable";return;}
  auto& post=*host.pipeline;
  const auto stats=post.hybridNativeAoStats();
  if(!stats.consumed)post.invalidateHybridNativeAoHistory(sourceId_,1);
  if(stats.consumed){
   SceneAoTold t{};
   t.native=post.hybridAoBackend()==HybridTraceBackend::NativeRayQuery;t.backend=uint8_t(backend_);
   t.width=plan_.width;t.height=plan_.height;t.regional=renderer.automaticOpaqueAoReceiverRegion().enabled;
   t.assist=policy_.nativeAssist;t.validation=policy_.nativeValidation;
   if(policy_.nativeAssist&&!policy_.nativeValidation){
    const auto a=post.hybridAoNativeAssistReport();
    t.assistEncoded=a.encoded;t.assistScene=a.sceneReady;t.assistRequested=a.requested;
    t.assistAdaptive=a.adaptive;t.assistComparable=a.comparable;t.assistSelected=a.selected;
    t.softwareSamples=a.timing.softwareSamples;t.assistSamples=a.timing.assistSamples;
    t.softwareMs=a.timing.softwareMs;t.assistMs=a.timing.assistMs;
    const auto& c=a.completed;
    t.assistCounts=c.valid;t.view=c.view;t.fence=c.fence;t.prefix=c.accepted;
    t.noPrefixFallback=c.noPrefixFallback;t.prefixFallback=c.prefixFallback;t.invalid=c.invalid;
   }
   if(policy_.nativeValidation){
    const auto v=post.hybridAoNativeValidationReport();
    t.validationSubmitted=v.submitted;t.validationScene=v.sceneReady;t.validationRequested=v.requested;
    const auto& c=v.completed;
    t.validationCounts=c.valid;t.validationGeometry=c.geometryValid;t.validationView=c.view;t.validationFence=c.fence;
    t.hits=c.agreedHits;t.misses=c.agreedMisses;t.conflicts=c.conflicts;t.unknown=c.unknown;
   }
   if(policy_.temporal){
    const auto h=post.hybridNativeAoTemporalStats();
    t.temporal=true;t.temporalConsumed=h.consumed;t.historyUsed=h.historyUsed;t.deformed=policy_.deformedTemporal;
    t.reactiveRevision=capture.reactiveHistoryRevision;t.reactiveBoxes=capture.reactiveBoxes;t.poseSources=capture.reactivePoseSources;
   }
   status_=sceneAoStatus(t);
  }else if(capture.rejected){
   status_="geometry coverage rejected: ";
   status_+=hybridAoCaptureRejectionName(capture.rejection);
   status_+=" (captured primitives="+std::to_string(capture.primitives)+")";
  }else if(!capture.published)status_="geometry publication unavailable";
  else status_="AO budget, receiver or composite rejected";
  // A published capture is sealed; a late failure must not survive the
  // next view. Clear any pending provider without affecting completed GPU
  // resources, which remain owned by the fence-aware regional owner.
  renderer.cancelAutomaticOpaqueAoGeometry();
 }
};
}
