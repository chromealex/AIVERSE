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
inline bool dispatchHybridAoComposite(gfx::Device& dev,gfx::ComputeHandle pipeline,
 gfx::TextureHandle scene,gfx::TextureHandle depth,gfx::TextureHandle surface,
 HybridLightingBuffer ao,const HybridAoCompositeInput& input,const HybridAoCompositeUniforms& u){
 uint64_t n=uint64_t(u.extent[2])*u.extent[3];
 if(!pipeline.valid()||!input.valid()||!dev.gpuHealthy()||!dev.supportsCompute()||
  u.extent[0]!=input.width||u.extent[1]!=input.height||!n||u.extent[2]>input.width||
  u.extent[3]>input.height||!ao.handle.valid()||u.flags[3]>1||n>UINT32_MAX/5||
  n>ao.bytes/(u.flags[3]?sizeof(HybridAoHistoryPixel):sizeof(HybridAoWeightedResult))||
  u.flags[0]>1||u.flags[1]>1||u.flags[2]!=(input.darkenOnly?1u:0u)||u.depthSettings[1]!=(input.referenceSurface.valid()?1.f:0.f)||!(u.depthSettings[0]>=0&&u.depthSettings[0]<=1)||
  u.settings[0]!=input.strength||u.settings[1]!=input.worldPlaneTolerance||
  u.settings[2]!=input.worldDistanceTolerance||u.settings[3]!=input.normalThreshold)return false;
 if(u.depthSettings[2]!=(input.receiverRegion.enabled?1.f:0.f)||
    u.depthSettings[3]!=(input.receiverRegion.boundedY?1.f:0.f)||
    !std::equal(input.receiverRegion.bounds.begin(),input.receiverRegion.bounds.end(),u.receiverBounds)||
    !std::equal(input.receiverRegion.yBounds.begin(),input.receiverRegion.yBounds.end(),u.receiverYBounds)||
    u.receiverYBounds[2]!=0||u.receiverYBounds[3]!=0)return false;
 for(float v:u.inverseViewProjection)if(!std::isfinite(v))return false;
 gfx::TextureHandle textures[]={scene,input.indirectDiffuse,depth,surface,input.output};
 for(unsigned i=0;i<5;++i){
  gfx::TextureInfo info{};
  if(!textures[i].valid()||!dev.textureInfo(textures[i],info)||info.width!=int(input.width)||
   info.height!=int(input.height)||info.format!=(i==2?gfx::PixelFormat::Depth:gfx::PixelFormat::RGBA16F))return false;
  for(unsigned j=0;j<i;++j)if(textures[i].id==textures[j].id)return false;
 }
 if(input.referenceSurface.valid()){
  gfx::TextureInfo info{};
  if(!dev.textureInfo(input.referenceSurface,info)||info.format!=gfx::PixelFormat::RGBA16F||info.width!=int(input.width)||info.height!=int(input.height)||input.referenceSurface.id==input.output.id)return false;
 }
 gfx::BufferInfo info{};
 const uint64_t required=n*(u.flags[3]?sizeof(HybridAoHistoryPixel):sizeof(HybridAoWeightedResult));
 if(!dev.bufferInfo(ao.handle,info)||info.logicalBytes<required||
    (dev.info().backend==gfx::Backend::GLES3&&!info.computeStorageBindable))return false;
 if(!dev.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 if(!dev.bindComputeStorageTexture(0,input.output))return false;
 const auto slots=compute::ao_screen::apply();
 const bool metal=dev.info().backend==gfx::Backend::Metal;
 for(int i=0;i<4;++i)dev.setComputeTexture(slots.textureSlot(metal,i),textures[i]);
 dev.setComputeTexture(slots.textureSlot(metal,4),input.referenceSurface.valid()?input.referenceSurface:surface);
 dev.setComputeBuffer(0,ao.handle);dev.setComputeUniforms(&u,sizeof u);
 return dev.dispatchChecked(input.width,input.height);
}
}
