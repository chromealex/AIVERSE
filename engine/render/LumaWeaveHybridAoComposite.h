#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/ao_screen.h"
#include "LumaWeaveHybridAoWeighted.h"
#include "LumaWeaveHybridAoTemporal.h"
#include "LumaWeaveHybridAoRigidMotion.h"
#include "LumaWeaveHybridAoSoftwareOwner.h"
#include "HybridAoReceiverRegion.h"
#include <cmath>
#include <algorithm>
namespace nemi::render::hybrid {
// RGB is the unoccluded indirect DIFFUSE radiance, already weighted by
// material/BRDF; alpha is the exact previous AO multiplier in the HDR
// scene. Negative alpha denotes an uncertified pixel (including overlays).
// No direct/specular/emissive/transmission contribution is permitted.
struct HybridAoCompositeInput {
 gfx::TextureHandle indirectDiffuse{},output{},referenceSurface{}; // optional original opaque surface for replay validation
 uint64_t sceneToken{},workBudget{};
 uint32_t width{},height{};
 float strength{1},worldPlaneTolerance{0.05f},worldDistanceTolerance{0.5f},normalThreshold{0.85f};
 bool exactLobe{},darkenOnly{};
 HybridAoReceiverRegion receiverRegion{};
 bool valid()const{
  uint64_t n=uint64_t(width)*height;
  return receiverRegion.valid()&&exactLobe&&sceneToken&&indirectDiffuse.valid()&&output.valid()&&
   indirectDiffuse.id!=output.id&&n&&width<=16384&&height<=16384&&n<=workBudget/4&&
   strength>=0&&strength<=1&&worldPlaneTolerance>0&&worldPlaneTolerance<=1e6&&
   worldDistanceTolerance>=worldPlaneTolerance&&worldDistanceTolerance<=1e6&&
   normalThreshold>=0&&normalThreshold<1;
 }
};
// Native renderer option: separate memory and reconstruction work budgets.
// The renderer allocates the same-pass lobe and HDR copy target itself.
struct HybridAoPbrSettings {
 uint64_t targetBudget{},workBudget{};
 HybridAoTemporalSettings temporal{};
 HybridAoMotionInput motion{}; // optional GPU guide, borrowed through the view fence
 HybridAoRigidMotionSettings rigidMotion{};
 HybridAoSoftwareScene software{}; // optional same-view immutable BVH snapshot
 bool softwareOnly{};
 bool allowReflectionReplay{true};
 uint32_t maxReplayDraws{4096},maxReplayInstances{32768};
 uint64_t replayTriangleBudget{4000000};
 float strength{1},worldPlaneTolerance{0.05f},worldDistanceTolerance{0.5f},normalThreshold{0.85f};
 // Deferred automatic static history needs a current renderer proof.
 // It cannot enter direct PBR configuration with a provisional revision.
 bool automaticStaticTemporal{};
 bool automaticReactiveTemporal{};
 bool automaticDeformedTemporal{};
 HybridAoReceiverRegion receiverRegion{};
 HybridAoReactiveHistory reactiveHistory{};
 // Independent opt-in native experiment budgets. Hardware evidence is
 // never accepted directly; prefix mode still requires software proof.
 uint64_t nativeValidationGeometryBytes{},nativeValidationScratchBytes{},nativeValidationBuildWork{},nativeValidationWork{};
 bool nativeAssist{},nativeAssistAdaptive{};
 bool nativeExperimentRequested()const{return nativeValidationGeometryBytes&&nativeValidationScratchBytes&&nativeValidationBuildWork&&nativeValidationWork;}
 bool nativeValidationRequested()const{return nativeExperimentRequested()&&!nativeAssist;}
 bool nativeAssistRequested()const{return nativeExperimentRequested()&&nativeAssist;}
 bool valid() const {return !automaticStaticTemporal&&(!softwareOnly||software.valid())&&baseValid();}
 bool baseValid() const {
  if(nativeAssistAdaptive&&!nativeAssistRequested())return false;
  if((nativeAssist||nativeValidationGeometryBytes||nativeValidationScratchBytes||nativeValidationBuildWork||nativeValidationWork)&&
     (!nativeExperimentRequested()||!softwareOnly||temporal.enabled||receiverRegion.enabled||rigidMotion.enabled||motion.certified))return false;
  if(!reactiveHistory.valid()||(automaticReactiveTemporal&&!automaticStaticTemporal)||
     (automaticDeformedTemporal&&!automaticReactiveTemporal)||
     temporal.reactiveGeometryCertified!=reactiveHistory.enabled()||
     (reactiveHistory.enabled()&&(!softwareOnly||!reactiveHistory.matches(temporal.world,temporal.sceneRevision,temporal.sequence)))||
     (reactiveHistory.gpuBounds&&(!software.instanced()||software.cutout()||
      !software.reactiveNodes.matches(reactiveHistory,software.submissionFence,software.nodeCount))))return false;
  if(!receiverRegion.valid()||(receiverRegion.enabled&&(!softwareOnly||temporal.enabled||rigidMotion.enabled||motion.certified)))return false;
  if(automaticStaticTemporal&&(!softwareOnly||!temporal.valid()||
     !temporal.staticGeometryCertified||rigidMotion.enabled||motion.certified))return false;
  return (!allowReflectionReplay||(maxReplayDraws&&maxReplayDraws<=16384&&maxReplayInstances&&maxReplayInstances<=262144&&replayTriangleBudget))&&(!temporal.enabled||temporal.valid())&&(!rigidMotion.enabled||(rigidMotion.valid()&&temporal.valid()&&temporal.motionGeometryCertified&&!motion.certified))&&targetBudget>=16&&workBudget>=4&&strength>=0&&strength<=1&&
   worldPlaneTolerance>0&&worldPlaneTolerance<=1e6&&
   worldDistanceTolerance>=worldPlaneTolerance&&worldDistanceTolerance<=1e6&&
   normalThreshold>=0&&normalThreshold<1;
 }
 HybridAoCompositeInput input(gfx::TextureHandle lobe,gfx::TextureHandle output,uint64_t token,uint32_t w,uint32_t h)const{
  HybridAoCompositeInput in{};in.indirectDiffuse=lobe;in.output=output;in.sceneToken=token;
  in.workBudget=workBudget;in.width=w;in.height=h;in.strength=strength;
  in.worldPlaneTolerance=worldPlaneTolerance;in.worldDistanceTolerance=worldDistanceTolerance;in.normalThreshold=normalThreshold;
  in.exactLobe=true;in.darkenOnly=true;in.receiverRegion=receiverRegion;return in;
 }
};
struct alignas(16) HybridAoCompositeUniforms {
 float inverseViewProjection[16];
 uint32_t extent[4]; // full w,h, low w,h
 float settings[4]; // strength, plane threshold, distance threshold, normal threshold
 uint32_t flags[4]; // flip Y, zero-to-one depth, darken only, history layout
 float depthSettings[4]; // clear depth, original/replay match, region enabled, vertical bound
 float receiverBounds[4]{};
 float receiverYBounds[4]{};
};
static_assert(sizeof(HybridAoCompositeUniforms)==160);
// GLES uses the original same-pass diffuse sideband, native imageStore and
// an exact same-format HDR blit. Do not equate compute support with MRT/HDR.
inline bool hybridAoCompositeBackend(const gfx::Device& dev){
 if(!hybridAoComputeBackend(dev,4,5))return false;
 if(dev.info().backend!=gfx::Backend::GLES3)return true;
 return dev.supports(gfx::PixelFormat::RGBA16F)&&dev.supportsRenderTargetPasses()&&
  dev.supportsStorageTexture(gfx::PixelFormat::RGBA16F,gfx::TextureDimension::Texture2D);
}
inline gfx::ComputeHandle createHybridAoComposite(gfx::Device& dev){
 if(!hybridAoCompositeBackend(dev))return {};
 return compute::createPortablePicturePipeline(dev,compute::ao_screen::apply(),"Hybrid guided AO diffuse replacement");
}
bool dispatchHybridAoComposite(gfx::Device& dev,gfx::ComputeHandle pipeline,
 gfx::TextureHandle scene,gfx::TextureHandle depth,gfx::TextureHandle surface,
 HybridLightingBuffer ao,const HybridAoCompositeInput& input,const HybridAoCompositeUniforms& u);
}
