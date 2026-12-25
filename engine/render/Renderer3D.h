// Forward renderer for unit scenes: lit meshes with real-time sun shadows, plus immediate-mode
// colored lines/triangles for overlays (selection, roads, fog). Built only on the RHI, so it runs on
// every backend unchanged.
//
// Frame:  beginScene(camera) -> drawMesh()/line()/... -> render(pass)  [shadow pass + main pass;
//         the main pass is left open so the caller can draw UI, then calls device.endPass()]
#pragma once
#include "Geometry.h"
#include "MeshBuilder.h"
#include "ModelDraw.h"
#include "ModelRenderStats.h"
#include "PostProcess.h"
#include "RenderSettings.h"
#include "SunShadowAudience.h"
#include "SunShadowFit.h"
#include "SunVsmResidentRasterPolicy.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <array>
#include <span>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <utility>
#include <string>
#include <vector>
#include <deque>
#include "../gfx/Gfx.h"
#include "../gfx/VirtualTextureFeedbackPass.h"
#include "Lights.h"
#include "QualityGovernor.h"
#include "PlanarMirror.h"
#include "ReflectionProbes.h"
#include "Math3D.h"
#include "NereidFlowBinding.h"
#include "NereidRangeBounds.h"
#include "NereidWaveLodPolicy.h"
#include "NereidMobileLite.h"
#include "NereidCapturePolicy.h"
#include "SceneCaptureCachePolicy.h"
#include "NereidRippleAtlas.h"
#include "NereidRippleGpuCull.h"
#include "NereidRippleGpuSelection.h"
#include "NereidRippleScheduler.h"
#include "NereidRippleFeedback.h"
#include "NereidWaterGovernor.h"
#include "PrismaMotionTextureInput.h"
#include "MotionFrame.h"
#include "LumaWeaveAoMotionRaster.h"
#include "HybridAoReceiverRegion.h"
#include "StaticSurfaceHistory.h"
#include "CheckedSurfaceReceiverFrame.h"
#include "PrismaGpuRetirement.h"
#include "Model.h"
#include "MacroScreenDemand.h"
#include "MacroAnalytic.h"
#include "MacroSelectedCommands.h"
#if !defined(NDEBUG) || defined(AIVERSE_MARKUP_RELEASE)
#include "engine/markup/MarkupOpaqueCapture.h"
#include "engine/markup/MarkupReactiveCoverage.h"
#endif
#include "MacroSurfaceRayRasterBudget.h"
#include "MacroTemporalReceivers.h"
#include "MacroFocus.h"
#include "MacroTileScratchPool.h"
#include "ModelVirtualTextureSampling.h"
#include "GpuMaterialResourceTable.h"
#include "ModelStaticEligibility.h"
#include "CpuMdiAdaptivePolicy.h"
#include "AutoCpuBatchPolicy.h"
#include "StaticCrossModelBatchPolicy.h"
#include "PersistentGpuSceneUpload.h"
#include "GpuSceneCulling.h"
#include "GpuSceneDrawCommands.h"
#include "GpuTwoPassOcclusion.h"
#include "RenderDeviceLifetime.h"
#include "GpuProgramRetirement.h"
#include "WindRigShader.h"
#include "Renderer3DPipelines.h"
#include "Renderer3DGpuDraws.h"
#include "Renderer3DCpuBatches.h"
#include "Renderer3DStaticModels.h"
#include "Renderer3DPersistentScene.h"
#include "Renderer3DSubmissionLog.h"
#include "Renderer3DModelLod.h"
#include "Renderer3DMaterialGroups.h"
#include "Renderer3DVirtualShadows.h"
#include "Renderer3DFeedback.h"
#include "Renderer3DBaked.h"
#include "Renderer3DTrace.h"
#include "Renderer3DSunShadow.h"
#include "Renderer3DWater.h"
#include "Renderer3DMotion.h"
#include "Renderer3DRayTracing.h"
#include "Renderer3DAoGeometry.h"
#include "Renderer3DSurfaces.h"
#include "Renderer3DFwd.h"
#include "Renderer3DItems.h"
#include "Renderer3DMirror.h"
#include "Renderer3DProbes.h"
#include "Renderer3DSkyDome.h"
#include "Renderer3DSelection.h"
#include <memory>
#include <utility>
#include <map>
#include <tuple>
#include <array>
#include <unordered_map>

namespace aiverse::game { class TerrainRenderer; class GameGroundFx; class GameOverlays; class GamePaintLayers; }
namespace aiverse::roads { class RoadView; }
namespace aiverse::render {
// Immutable draw parameters for simple geometry emitted by any scene host.
// Mesh GPU handles remain borrowed; the host owns their GPU retirement.
struct CameraGeometryCommand {
    enum class Kind : uint8_t { Mesh, Line, Triangle, Water, Selection };
    Kind kind=Kind::Mesh;
    const Mesh* mesh=nullptr;
    mat4 world{};
    float4 tint{1,1,1,1};
    uint32_t flags=0;
    float specular=.25f,emissive=0.f;
    float3 a{},b{},c{};
    uint32_t rgba=0xffffffffu;
    // The water and selection variants must preserve their additional
    // shader/outline parameters instead of being flattened to DrawMesh.
    std::array<float4,16> ripples{},wakes{};
    float4 wind{},hydraulics{},rapidColor{};
    uint32_t firstIndex=0,indexCount=0;
    float4 selection{};
    NereidFlowBinding waterFlow{};
    NereidRangeBounds waterBounds{};
    NereidRippleSelectionQuery rippleSelection{};
    float waterDiscMorph=0.f;
};

class Renderer3D {
public:
    void setGpuDeviceLease(RenderDeviceLifetime::Lease lease) {
        gpuDeviceLease_=std::move(lease);
    }
    bool init(gfx::Device& dev);
    void shutdown();
    // Call only at a host frame boundary, outside any active graphics pass.
    // A Pending or Failed token never authorizes GPU program destruction.
    size_t pendingProgramRetirements() const noexcept {
        return programRetirement_?programRetirement_->pendingBatches():0;
    }
    bool collectRetiredPrograms() {
        if(!programRetirement_ || !dev_)return true;
        checkGpuDevice(*dev_);
        return programRetirement_->collect();
    }
    size_t pendingTargetRetirements() const noexcept {
        return targetRetirement_?targetRetirement_->pendingPairs():0;
    }
    uint64_t targetRetirementOrphanPairs() const noexcept {
        return (targetRetirement_?targetRetirement_->orphanedPairs():0) +
            unleasedTargetOrphans_;
    }
    // Exceptional use before shared target owner initialization: a failed
    // true-idle barrier never authorizes deleting still-in-flight textures.
    uint64_t unleasedTargetIdleFailures() const noexcept {
        return unleasedTargetIdleFailures_;
    }
    uint64_t targetRetirementEnqueueFailures() const noexcept {
        return targetRetirement_?targetRetirement_->enqueueFailures():0;
    }
    bool collectRetiredTargets() {
        if(!targetRetirement_ || !dev_)return true;
        checkGpuDevice(*dev_);
        return targetRetirement_->collect();
    }
    uint64_t programRetirementOrphanBatches() const noexcept {
        return programRetirement_?programRetirement_->orphanBatches():0;
    }
    // Optional fixed scene bounds for interior/model viewers; clear to use unit ground fitting.
    void setShadowBounds(float3 lo, float3 hi) { sunShadow_.shadowBoundsMin_=lo; sunShadow_.shadowBoundsMax_=hi; sunShadow_.hasShadowBounds_=true; }
    void clearShadowBounds() { sunShadow_.hasShadowBounds_=false; }
    // Optional small-world directional-shadow projection. Defaults retain
    // the historic large-world margin and receiver bias. No shader ABI change.
    // maxFilterTexels > 0 caps the sun PCF/PCSS radius (search and filter) at that many map texels.
    // A centimetre-scale local map has sub-millimetre texels: the world-unit shadowSoftness then
    // spans hundreds of texels, and its fixed tap disk prints offset copies of each blade shadow
    // (blocky chevrons and dark wedges). 0 keeps the world-unit radius.
    bool setShadowPrecision(float lateralMetres,float nearMetres,float farMetres,float biasTexels,float maxFilterTexels=0.f) { return sunShadow_.setPrecision(lateralMetres, nearMetres, farMetres, biasTexels, maxFilterTexels); }
    // Conventional directional map only. Keep the legacy precision setter's
    // 100-unit guard. A distant caster may need a much longer depth interval
    // without increasing lateral texel size or rescaling the entire scene.
    bool setSunShadowFit(const SunShadowFit& fit) { return sunShadow_.setFit(*this, fit); }
    float shadowWorldTexelMetres()const noexcept{return sunShadow_.shadowTexelWorld_;}
    using ShadowBoundsState = SunShadowMapPass::ShadowBoundsState;
    ShadowBoundsState shadowBoundsState() const { return {sunShadow_.hasShadowBounds_, sunShadow_.shadowBoundsMin_, sunShadow_.shadowBoundsMax_}; }
    void restoreShadowBounds(const ShadowBoundsState& s) { sunShadow_.shadowBoundsMin_=s.lo; sunShadow_.shadowBoundsMax_=s.hi; sunShadow_.hasShadowBounds_=s.set; }
    // Opt-in diagnostic reference only. Request after beginScene, for a
    // primary view with explicit scene shadow bounds and resolved PRISMA depth.
    // The host's nonzero epoch distinguishes scene replacement. Does not
    // activate virtual shading, allocate a depth atlas or certify casters.
    void requestSunVsmReceiverFeedback(uint64_t worldEpoch) { virtualShadows_.sunVsmFeedbackEpoch_=worldEpoch; }
    // Set before opening a VSM request; the current reference route only
    // admits unrestricted audiences. Feedback and pages remain per view.
    bool setSunVsmAudience(const SunVsmAudience& value) { return virtualShadows_.setSunVsmAudience(*this, value); }
    const SunVsmAudience& sunVsmAudience()const noexcept{return virtualShadows_.sunVsmAudience_;}
    // Publish only an admitted primary binding. The host token identifies
    // its exact immutable presentation/source cohort, not a camera counter.
    std::weak_ptr<const SunVsmPagePublication> publishSunVsmForViews(uint64_t ownerPublication) { return virtualShadows_.publishSunVsmForViews(*this, ownerPublication); }
    // Caller certifies that the consumer submits the very same complete
    // caster cohort (including omitted regions). Receiver-only, no writes.
    bool requestBorrowedSunVsmLighting(std::weak_ptr<const SunVsmPagePublication> value0, const SunVsmAudience& value1, uint64_t ownerPublication, uint64_t worldEpoch) { return virtualShadows_.requestBorrowedSunVsmLighting(*this, std::move(value0), value1, ownerPublication, worldEpoch); }
    // Same renderer/fence only. Host certifies complete replay submission;
    // renderer independently captures and compares exact caster identities.
    bool requestCheckedBorrowedSunVsmLighting(std::weak_ptr<const SunVsmPagePublication> value0, const SunVsmAudience& value1, uint64_t ownerPublication, uint64_t worldEpoch, uint64_t alphaEpoch=0) { return virtualShadows_.requestCheckedBorrowedSunVsmLighting(*this, std::move(value0), value1, ownerPublication, worldEpoch, alphaEpoch); }
    // Optional bounded, immutable copy of host-collected secondary demand.
    // Set after primary caster request and before submitting geometry.
    bool setSunVsmSecondaryDemand(const SunVsmSecondaryDemand& value) { return virtualShadows_.setSunVsmSecondaryDemand(*this, value); }
    // Independent, receiver-only producer owned by the camera host. Does
    // not certify casters, borrow pages or alter the primary feedback owner.
    bool requestSecondarySunVsmFeedback(std::shared_ptr<SunShadowReceiverFeedback> value0, const SunVsmAudience& value1, const SunVsmWorldBounds& value2, uint64_t worldEpoch) { return virtualShadows_.requestSecondarySunVsmFeedback(*this, std::move(value0), value1, value2, worldEpoch); }
    const SunShadowReceiverFeedback* sunVsmReceiverFeedback() const { return virtualShadows_.sunVsmReceiverFeedback_.get(); }
    // Explicit primary-view local VSM discovery. Actual submitted opt-in
    // lights are registered automatically at render; conventional lighting
    // is unchanged until the local depth/receiver consumer is admitted.
    void requestLocalVsmReceiverFeedback(uint64_t worldEpoch,size_t faceBudget=16){
        virtualShadows_.localVsmFeedbackEpoch_=worldEpoch;virtualShadows_.localVsmFaceBudget_=std::min(faceBudget,size_t(16));
    }
    const VirtualShadowLightRegistry* localVsmLightRegistry()const{return virtualShadows_.localVsmRegistry_.get();}
    const LocalShadowReceiverFeedback* localVsmReceiverFeedback()const{return virtualShadows_.localVsmFeedback_.get();}
    // Opt in before scene draws. If directional VSM is also desired, request
    // it first with the same world/alpha epoch and total page-job budget.
    // Configure before either caster owner is created. Includes capacity
    // reserved for both directional domains, even if split is inactive.
    bool configureVirtualShadowPagePools(int totalPages,int directionalPerDomain,int localPages) { return virtualShadows_.configureVirtualShadowPagePools(totalPages, directionalPerDomain, localPages); }
    bool requestLocalVsmCasterPages(uint64_t worldEpoch,uint64_t alphaEpoch=0,
        size_t faceBudget=16,int totalPageJobs=kSunVsmMaxPageJobs) { return virtualShadows_.requestLocalVsmCasterPages(*this, worldEpoch, alphaEpoch, faceBudget, totalPageJobs); }
    // Explicit alternative full 3D direct-light route for opaque Mesh
    // and qualified ordinary rigid PBR ModelDraw receivers. At most eight submitted lights; other materials keep the
    // ordinary light map. Requires active post depth feedback. Request sun
    // lighting first for the combined route (32 fragment texture slots).
    bool requestLocalVsmSurfaceLighting(uint64_t worldEpoch,uint64_t alphaEpoch=0,
        size_t faceBudget=16,int totalPageJobs=kSunVsmMaxPageJobs) { return virtualShadows_.requestLocalVsmSurfaceLighting(*this, worldEpoch, alphaEpoch, faceBudget, totalPageJobs); }
    using LocalVsmSurfaceStats = VirtualShadowPass::LocalVsmSurfaceStats;
    const LocalVsmSurfaceStats& localVsmSurfaceStats()const{return virtualShadows_.localVsmSurfaceStats_;}
    // geometryRevision is an explicit host certificate that raster and
    // Luma fallback geometry represent the same complete caster domain.
    // Zero retains diagnostic raster only, never publishes a GPU sidecar.
    bool requestLocalVsmLumaCasterPages(const LumaWeaveRegistry& sources,
        uint64_t worldEpoch,uint64_t alphaEpoch=0,size_t faceBudget=16,
        int totalPageJobs=kSunVsmMaxPageJobs,uint64_t geometryRevision=0) { return virtualShadows_.requestLocalVsmLumaCasterPages(*this, sources, worldEpoch, alphaEpoch, faceBudget, totalPageJobs, geometryRevision); }
    bool buildLumaVsmGpuPacket(const LumaGpuInputPacket& sources,uint64_t geometryRevision,
        LumaVsmGpuPacket& out)const { return virtualShadows_.buildLumaVsmGpuPacket(*this, sources, geometryRevision, out); }
    const LocalVsmCasterPages* localVsmCasterPages()const{return virtualShadows_.localVsmCasterPages_.get();}
    // Diagnostic finite-world caster route. Call BEFORE drawModel/drawMesh,
    // after beginScene and setting explicit complete world shadow bounds.
    // The host certifies every relevant offscreen caster is submitted and
    // immutable mesh contents remain unchanged within this world epoch;
    // advance the epoch on resource replacement or untracked in-place writes.
    // Model geometry revisions must follow Model::markGeometryChanged().
    // Unadmitted caster domains refuse the entire VSM view.
    // Nonzero certifiedAlphaEpoch additionally certifies the current contents,
    // lifetime and sampler state of every submitted alpha-mask texture (including
    // R8 coverage); advance it on in-place writes or untracked sampler changes.
    // Zero retains the original whole-view refusal for masked casters.
    // splitStaticDynamic opts into two equal persistent depth pools; all
    // required texels must be resident in both. Default stays combined.
    // pageJobs is the total per-view cap across both pools (0..32). Zero
    // processes invalidation and pending completion but schedules no jobs.
    // Optional view-local complete envelope, independent of conventional
    // shadow fitting. Set after beginScene and before requesting VSM.
    // While collecting, an exact repeat is accepted without changing the
    // existing certificate, allowing a second shadow owner to join.
    bool setSunVsmSourceBounds(float3 lo,float3 hi) { return virtualShadows_.setSunVsmSourceBounds(*this, lo, hi); }
    bool requestSunVsmCasterPages(uint64_t certifiedWorldEpoch,uint64_t certifiedAlphaEpoch=0,
                                  bool splitStaticDynamic=false,int pageJobs=kSunVsmMaxPageJobs) { return virtualShadows_.requestSunVsmCasterPages(*this, certifiedWorldEpoch, certifiedAlphaEpoch, splitStaticDynamic, pageJobs); }
    const SunVsmCasterPages* sunVsmCasterPages()const{return virtualShadows_.sunVsmCasterPages_.get();}
    // Presentation owners must refuse an active certificate when an
    // upstream source cannot be enumerated. Does not change normal draws.
    bool wantsSunVsmCasterSources()const noexcept{return virtualShadows_.sunVsmCasterCollecting_;}
    void rejectSunVsmCasterSource() noexcept { virtualShadows_.rejectSunVsmCasterSource(); }
    // Late dynamic presentation owners must fit the already certified
    // finite envelope; this query never changes the frame projection.
    bool sunVsmContainsSourceBounds(float3 lo,float3 hi)const noexcept { return virtualShadows_.sunVsmContainsSourceBounds(lo, hi); }
    // Explicit current-frame native terrain record; does not certify all chunks
    // or admit custom colour callbacks. Missing coverage must still refuse.
    bool addSunVsmTerrainCasterSource(const SunVsmCasterDraw& record) { return virtualShadows_.addSunVsmTerrainCasterSource(*this, record); }
    // Explicit per-view experiment; set before terrain preflight/draw.
    // Requires a full resident unmorphed base cohort, otherwise no VSM proof.
    bool setSunVsmFixedTerrainBase(bool enabled) { return virtualShadows_.setSunVsmFixedTerrainBase(*this, enabled); }
    bool sunVsmFixedTerrainBase()const noexcept{return virtualShadows_.sunVsmFixedTerrainBase_;}
    bool sunVsmCheckedBorrowing()const noexcept{return virtualShadows_.sunVsmBorrowRequested_&&virtualShadows_.sunVsmBorrowChecked_;}
    // Explicit unavailable-source coverage, NOT a residency inference.
    // Call after requesting VSM, for every omitted source in the complete
    // authored domain. Bounds must cover its possible shadow geometry;
    // the stable source envelope must include them. Every intersecting
    // light-plane page falls back, at all levels and in both depth domains.
    // If any omitted source has unknown bounds, reject the entire view.
    bool excludeSunVsmCasterSource(float3 lo,float3 hi) { return virtualShadows_.excludeSunVsmCasterSource(lo, hi); }
    // Experimental colour consumer. Same COMPLETE finite-world source
    // certificate as requestSunVsmCasterPages; call before any submissions.
    // Requires explicit direct CPU draw policy (GPU-authored/MDI off) and
    // an ordinary resolved single-sample primary scene pass. Default off.
    bool requestSunVsmLighting(uint64_t certifiedWorldEpoch,uint64_t certifiedAlphaEpoch=0,
                               bool splitStaticDynamic=false,int pageJobs=kSunVsmMaxPageJobs) { return virtualShadows_.requestSunVsmLighting(*this, certifiedWorldEpoch, certifiedAlphaEpoch, splitStaticDynamic, pageJobs); }
    using SunVsmLightingStats = VirtualShadowPass::SunVsmLightingStats;
    const SunVsmLightingStats& sunVsmLightingStats()const{return virtualShadows_.sunVsmLightingStats_;}
    void setShadowQuality(ShadowQuality q);
    // Desktop/benchmark override of the High-tier map size (2048 default). Low/Medium keep their sizes.
    int shadowMapSize() const { return sunShadow_.shadowSize_; }
    // Diagnostic-only asynchronous sun shadow DEPTH readback on backends
    // supporting gfx::Device::readDepthTextureAsync. Call after render()
    // and after the main colour pass is ended; never waits on the GPU.
    // A completed GPU failure arrives as an empty byte vector.
    // Does not expose or change shadow texture ownership.
    bool requestSunShadowDepthReadback(gfx::Device::DepthReadFn callback) const;
    // Diagnostic-only: same packed Depth32Float callback, but require the
    // far cascade actually rendered in this view (not a reused cached map).
    bool requestFarSunShadowDepthReadback(gfx::Device::DepthReadFn callback) const;
    // Diagnostic-only readback of the actual LDR planar water reflection
    // RTT (half-resolution). Not a main-screen screenshot or surrogate.
    // Call after render() and closing its main pass; the callback is async.
    bool requestPlanarReflectionColorReadback(gfx::Device::ColorReadFn callback) const;
    bool setShadowMapSize(int size) {
        sunShadow_.highShadowSize_=size;
        setShadowQuality(sunShadow_.quality_);
        // A failed allocation keeps the previous shadow texture alive;
        // report that the requested High resolution was not published.
        return sunShadow_.quality_!=ShadowQuality::High ||
               (sunShadow_.shadowMap_.valid() && sunShadow_.shadowSize_==size);
    }
    // Far sun shadow cascade: a second orthographic depth map of radius farRadius (metres) centred
    // ahead of the eye. Model and lit-mesh shaders read it where the main map does not reach, so
    // forests, buildings and slopes keep cast shadows out to farRadius. 0 = off (default). Needs
    // kSunFarShadowSlot + 1 fragment texture slots (Metal, Vulkan); elsewhere it stays off.
    // Returns false when the device cannot hold it or the depth target could not be created.
    bool setSunShadowCascade(float farRadius, int size = 4096) { return sunShadow_.setCascade(*this, farRadius, size); }
    float sunShadowCascadeRadius() const { return sunShadow_.farShadowRadius_; }
    // True between beginScene and the end of the frame when the far map is fitted this frame.
    bool sunShadowCascadeActive() const { return sunShadow_.farShadowActive_; }
    const mat4& farLightViewProj() const { return sunShadow_.farLightViewProj_; }
    int farShadowMapSize() const { return sunShadow_.farShadowSize_; }
    // Re-render the far map every N frames (1 = every frame). Between renders the shaders keep
    // reading the last map with the matrix it was drawn with; a sun direction change re-renders
    // at once. Far casters move little on screen, so 2..4 hides most of the pass cost.
    void setSunShadowCascadeRefresh(int frames) { sunShadow_.farRefreshFrames_ = std::clamp(frames, 1, 16); }
    int sunShadowCascadeRefresh() const { return sunShadow_.farRefreshFrames_; }
    static constexpr int kSunFarShadowSlot = 24;
    ShadowQuality shadowQuality() const { return sunShadow_.quality_; }
    // Mobile GPUs: Medium / High filter the sun shadow with a fixed 8 / 12-tap disk instead of the
    // 64 / 128-tap stable disk (4 fetches each); the blocker search stays. Set by touch-device hosts.
    void setMobileShadowFilter(bool on) { sunShadow_.mobileShadowFilter_ = on; }
    // GL hosts that set gfx::Device::setGlslPrelude("#define AIVERSE_HW_SHADOW ...") before init:
    // the lit shaders read the shadow map through a compare sampler (Shaders.h). Call before init.
    void setHardwareShadowCompare(bool on) { sunShadow_.hwShadowCompare_ = on; }
    bool hardwareShadowCompare() const { return sunShadow_.hwShadowCompare_; }
    // The sun shadow map for the lit shaders' slot (a compare view with hardwareShadowCompare).
    void bindShadowMap(int slot) { sunShadow_.bind(*this, slot); }
    bool mobileShadowFilter() const { return sunShadow_.mobileShadowFilter_; }
    // Recheck at encoding time. A prepared view can outlive its lighting settings.
    bool mobileSingleCompare() const { return sunShadow_.mobileSingleCompare(*this); }
    // GLSL backends whose mobile shader path (single shadow compare, NEREID mobile water program) applies:
    // GLES3, and Vulkan on a mobile GPU family (GpuTier.h isMobileGpu). Vulkan on the Galaxy A05s ran the
    // desktop path (4-tap manual shadow filter, terrain shadow march) at a quarter of the GLES frame rate.
    static bool mobileGlslBackend(const gfx::Device& dev);
    static bool vsmBackend(const gfx::Device& dev);
    // True only when the optional program exists and the current quality permits it.
    bool nereidWaveLodActive() const { return water_.mobileWaveLod_ && water_.mobileBlendPipe_.valid() && mobileSingleCompare(); }
    const NereidWaveLodDecision& nereidWaveLodDecision() const { return water_.waveLodDecision_; }
    bool nereidOpticsLodActive() const { return water_.mobileOpticsLod_ && water_.mobileBlendPipe_.valid() && mobileSingleCompare(); }
    // NereidMobileLite.h: lite open-water program built (requested and compiled) / NEREID water draws encoded with it
    // and with the full mobile program since startup (diagnostics, renderbench, logcat).
    bool nereidMobileLiteReady() const { return water_.mobileLitePipe_.valid(); }
    uint64_t nereidMobileLiteDraws() const { return water_.mobileLiteDraws_; }
    uint64_t nereidMobileLiteFallbackDraws() const { return water_.mobileLiteFallbackDraws_; }
    const NereidWaveLodDecision& nereidOpticsLodDecision() const { return water_.opticsLodDecision_; }
    const char* nereidOpticsLodStatusName() const {
        return nereidWaveLodStatus(water_.opticsLodDecision_,water_.mobileOpticsLod_&&water_.mobileBlendPipe_.valid(),
                                   nereidOpticsLodActive());
    }
    const char* nereidWaveLodStatusName() const {
        return nereidWaveLodStatus(water_.waveLodDecision_,water_.mobileWaveLod_&&water_.mobileBlendPipe_.valid(),
                                   nereidWaveLodActive());
    }
    // Mobile Low: hosts draw units without casting into the shadow map (contact blobs instead).
    // AIVERSE_UNIT_SHADOWS=1 keeps them casting.
    bool blobUnitShadows() const {
        static const bool keep = [] { const char* e = std::getenv("AIVERSE_UNIT_SHADOWS"); return e && *e == '1'; }();
        return sunShadow_.mobileShadowFilter_ && sunShadow_.quality_ == ShadowQuality::Low && !keep;
    }
    static ShadowQuality defaultQualityFor(const gfx::Device& dev, bool mobile);

    // Shader presentation clock only; never changes simulation/current velocity.
    // Negative resumes the steady clock. Set before beginScene on the render thread.
    void setPresentationTime(float seconds);
    void beginScene(const Camera3D& cam, int fbW, int fbH);
    using OpaqueAoGeometryProvider = OpaqueAoGeometry::OpaqueAoGeometryProvider;
    void setOpaqueAoGeometryProvider(OpaqueAoGeometryProvider source){cancelAutomaticOpaqueAoGeometry();aoGeometry_.opaqueAoGpuGeometryProvider_={};aoGeometry_.opaqueAoGeometryProvider_=std::move(source);}
    bool queryOpaqueAoGeometry(uint64_t token,hybrid::HybridAoGeometrySnapshot& out)const{
        return token&&aoGeometry_.opaqueAoGeometryProvider_&&aoGeometry_.opaqueAoGeometryProvider_(token,out);
    }
    using OpaqueAoGpuGeometryProvider = OpaqueAoGeometry::OpaqueAoGpuGeometryProvider;
    void setOpaqueAoGpuGeometryProvider(OpaqueAoGpuGeometryProvider source){
        cancelAutomaticOpaqueAoGeometry();aoGeometry_.opaqueAoGeometryProvider_={};aoGeometry_.opaqueAoGpuGeometryProvider_=std::move(source);
    }
    bool queryOpaqueAoGpuGeometry(uint64_t token,hybrid::HybridAoGpuGeometrySnapshot& out)const{
        return token&&aoGeometry_.opaqueAoGpuGeometryProvider_&&aoGeometry_.opaqueAoGpuGeometryProvider_(token,out);
    }
    bool hasOpaqueAoGpuGeometryProvider()const{return bool(aoGeometry_.opaqueAoGpuGeometryProvider_);}
    // Opt-in automatic pre-culling capture, after beginScene and before draws.
    // Host certifies world coverage and the supported opaque AO policy.
    bool beginAutomaticOpaqueAoGeometry(const hybrid::HybridAoAutomaticCaptureSettings& settings) { return aoGeometry_.begin(*this, settings); }
    hybrid::HybridAoAutomaticCaptureStats automaticOpaqueAoStats()const;
    hybrid::HybridAoReceiverRegion automaticOpaqueAoReceiverRegion()const noexcept;
    void cancelAutomaticOpaqueAoGeometry() noexcept { aoGeometry_.cancel(); }
    // Camera layer mask for model draws of the current view (LENS
    // CameraComponent::visibilityMask). beginScene resets it to all layers;
    // set it after beginScene. Meshes, sprites and terrain ignore it.
    void setVisibilityMask(uint32_t mask) {
        if(mask!=visibilityMask_&&(virtualShadows_.sunVsmCasterRequested_||virtualShadows_.sunVsmFeedbackEpoch_||virtualShadows_.sunVsmBorrowRequested_)){
            rejectSunVsmCasterSource();virtualShadows_.sunVsmAudienceChanged_=true;
        }
        visibilityMask_=mask;
    }
    uint32_t visibilityMask() const { return visibilityMask_; }
    bool modelPacketDeviceMatches(const gfx::Device& dev)const noexcept{return dev_==&dev;}
    // Conservative graph-admission proof for the checked texture-free
    // rigid wind reference (canopy and both Horizon variants). No competing lightmap anim payload, GI sampler budget or
    // environment shader route. Native shader parity is separate.
    bool checkedTextureFreeVertexMotionAvailable()const noexcept{
        return dev_&&dev_->gpuHealthy()&&
            (dev_->info().backend==gfx::Backend::Metal||dev_->info().backend==gfx::Backend::Vulkan)&&
            dev_->maxFragmentTextureSlots()>=13&&int(matQuality_)>=0&&
            !bakedActive()&&!dynamicGiAtlas_.valid()&&!modelEnvironment_.valid()&&
            !rayTracing_.rtScene_&&windDebugView_==wind::WindDebugView::Off;
    }
    bool checkedCanopyVertexMotionAvailable()const noexcept{return checkedTextureFreeVertexMotionAvailable();}
    // Prepass policy for checked ray-only MACRO relief on retained rigid
    // ModelDraws. Does not certify displaced colour/depth/receiver parity
    // or a future optional shader permutation's successful compilation.
    bool checkedMacroReliefVisibilityAvailable()const noexcept{
        return checkedTextureFreeVertexMotionAvailable()&&dev_->maxFragmentTextureSlots()>=14&&
            matQuality_!=MaterialQuality::Low&&!surfaces_.surfaceGBufferRequested_&&!reflectionProbesBound()&&
            !drawCallDebug_&&studioDebugMode_==0&&!rayTracing_.rtReflectionsFrame_;
    }
    // Explicit, synchronous checked scene preflight of actual selected
    // rigid ModelItems. The callback certifies each selected material in
    // the sealed caster roster. Never retain the callback or the roster.
    bool prepareCheckedModelMacroReceivers(CheckedSurfaceReceiverPlan plan,
        const std::function<bool(const Model&,const Material&)>& retainedSource);
    void cancelCheckedModelMacroReceivers()noexcept;
    bool checkedModelMacroReceiversPrepared(CheckedSurfaceReceiverPlan plan)const noexcept{
        return plan.valid()&&checkedModelMacroPlan_==plan&&!checkedModelMacroItems_.empty();
    }
    // Two actual vertex graph texture sources, on the same live device.
    bool checkedPackedWindRigAvailable()const noexcept{
        return checkedTextureFreeVertexMotionAvailable()&&dev_->maxFragmentTextureSlots()>=15;
    }
    // Before render only: drop borrowed packets/callbacks of a failed host
    // preparation before destroying its private CPU owners. No RHI work.
    void discardSceneSubmission() noexcept;
    void drawMeshSnapshot(const Mesh& m, const mat4& model, float4 color, uint32_t flags = 0, float specular = 0.25f, float emissive = 0.0f);

    // Explicit per-view opt-in for CPU dynamic GI on ordinary PBR ModelDraws.
    // Call AFTER beginScene and BEFORE render. Shader Graph and GPU ICB paths
    // remain excluded; runtime never enables this for a view automatically.
    // The host retains the GI owner and its atlas until GPU completion.
    bool setDynamicGiOverlay(const GiMainCpuBridge& bridge);
    bool setDynamicGiOverlay(const GiMainGpuBridge& bridge);
    void clearDynamicGiOverlay() noexcept { dynamicGiAtlas_={}; }
    bool dynamicGiOverlayEnabled() const noexcept { return dynamicGiAtlas_.valid(); }
    // Generic custom terrain/foliage/mesh hook: call ONLY inside a valid
    // custom graphics draw, after its shader pipeline has been bound.
    // That shader must explicitly include GiDynamicShaders.h and declare
    // U6 + tex13 (GLSL) / buffer(7) + texture(13) (Metal). No implicit
    // material inference, no sampling during a shadow/depth-only pass.
    // The producer must stay alive through the GPU completion fence.
    bool bindDynamicGiForCustom() { return bindDynamicGiForCustomAt(13); }
    // Reserve the sampled atlas texture slot explicitly. Models use 13;
    // the stock high-terrain shaders already own 13 for cliff albedo,
    // so their Metal/Vulkan GI variant must use 21 instead.
    // Compact GLES3 terrain uses tex8 only when splat/baked/trace are off.
    bool bindDynamicGiForCustomAt(int textureSlot) {
        if(!dev_ || !dynamicGiAtlas_.valid() ||
           (textureSlot!=8 && textureSlot!=13 && textureSlot!=21))return false;
        dev_->setUniforms(6,dynamicGiUniforms_.data(),
                          dynamicGiUniforms_.size()*sizeof(float));
        dev_->setTexture(textureSlot,dynamicGiAtlas_);
        return true;
    }
    void drawMesh(const Mesh& m, const mat4& model, float4 color, uint32_t flags = 0, float specular = 0.25f, float emissive = 0.0f);
    using FeedbackMeshBinder = VirtualTextureFeedback::FeedbackMeshBinder;
    bool collectMeshFeedbackDraws(
        std::vector<gfx::VirtualTextureFeedbackDraw>& out,
        gfx::PipelineHandle pipeline,
        const FeedbackMeshBinder& bind) const { return feedback_.collectMeshDraws(*this, out, pipeline, bind); }

    // Opt-in per-surface ripple normals. Positions are render-origin-relative
    // X/Z; z = propagating radius, w = signed amplitude. No new RHI buffers.
    void drawNereidRippleMesh(const Mesh& mesh,const mat4& model,float4 color,
                              float specular,float refraction,
                              const std::array<float4,16>& ripples,
                              uint32_t firstIndex=0,uint32_t indexCount=0,
                              const std::array<float4,16>& wakeShapes={},
                              float4 wind={},float4 hydraulics={},
                               float4 rapidColor={0.84f,0.93f,0.94f,1.f},
                               NereidFlowBinding flow={},NereidRangeBounds bounds={},
                               NereidRippleSelectionQuery rippleSelection={},float discMorph=0.f);
    // Editor Scene only: render selected geometry into a depth-tested mask
    // and composite its exterior silhouette in screen pixels.
    void setSceneSelectionOutline(bool enabled) { selectionOutline_.sceneSelectionOutline_ = enabled; }
    bool sceneSelectionOutlineEnabled() const { return selectionOutline_.sceneSelectionOutline_; }
    void drawSelectionMesh(const Mesh& m, const mat4& model,
                           float4 color, float4 selection);
    void line(float3 a, float3 b, uint32_t color);
    void triangle(float3 a, float3 b, float3 c, uint32_t color);    // flat, alpha-blended
    void quadXZ(float3 a, float3 b, float width, uint32_t color, float y = 0.02f);
    void circleXZ(float3 c, float radius, uint32_t color, int segments = 40, float y = 0.03f);
    using PipelineWarmStatus = ModelPipelineCache::PipelineWarmStatus;
    using PipelineWarmForms = ModelPipelineCache::PipelineWarmForms;
    PipelineWarmStatus warmModelPipelinesChecked(
        const Model& model,const std::vector<Material>* materials=nullptr) { return pipelines_.warmChecked(*this, model, materials); }
    PipelineWarmStatus warmModelPipelinesChecked(
        const Model& model,const std::vector<Material>* materials,const PipelineWarmForms& forms) { return pipelines_.warmChecked(*this, model, materials, forms); }
    using PipelineWarmVariants = ModelPipelineCache::PipelineWarmVariants;
    void setPipelineWarmVariants(const PipelineWarmVariants& v) { pipelines_.warmVariants_ = v; }
    const PipelineWarmVariants& pipelineWarmVariants() const { return pipelines_.warmVariants_; }
    // Poll only jobs already staged by a previous candidate. This lets
    // editor hot-reload hold the last-good appearance without reimporting
    // scratch Models/textures every time a GPU compiler is still Pending.
    bool hasPendingModelPipelineJobs() const noexcept { return pipelines_.hasPendingJobs(); }
    // Interactive hosts (walk mode, games): a model shader/pipeline first needed while rendering is compiled
    // asynchronously like the warm-up does and its draws are skipped until it is ready, instead of blocking
    // the frame on a source compile (seconds per variant on a cold Metal cache). Off by default: offline
    // captures and benchmarks keep complete frames.
    void setAsyncPipelineCompiles(bool on) noexcept { pipelines_.asyncPipelineCompiles_ = on; }
    bool asyncPipelineCompiles() const noexcept { return pipelines_.asyncPipelineCompiles_; }
    bool pollPendingModelPipelineJobs() { return pipelines_.pollPendingJobs(*this); }
    using GpuWarmStats = ModelPipelineCache::GpuWarmStats;
    GpuWarmStats gpuWarmStats() const noexcept { return pipelines_.gpuWarmStats(); }
    bool warmModelPipelines(const Model& model, const std::vector<Material>* materials = nullptr) { return pipelines_.warm(*this, model, materials); }
    void drawModel(const ModelDraw& d);
    // Explicit native checked borrower route. Retain the immutable packet
    // and its original/sidecar through all CPU consumers and the GPU fence.
    // False means no source capture or colour submission; caller may draw
    // the original once. Exact leaf coverage only, not a coarse LOD path.
    bool submitCheckedSunVsmResidentPacket(const strata::ResidentViewPacket& value0, const Model& original, const mat4& world, uint32_t layers=1) { return virtualShadows_.submitCheckedSunVsmResidentPacket(*this, value0, original, world, layers); }
    // Diagnostic-only split raster route. The coarse receipt is NOT an
    // exact receiver proof. Original owns all shadows and auxiliary colour.
    // Conventional is the default; explicit DiagnosticDirectional samples
    // the checked borrowed atlas at the selected approximate surface only.
    // No automatic host; same packet/source/sidecar lifetime as exact route.
    bool submitDiagnosticSunVsmCoarseResidentPacket(const strata::ResidentViewPacket& value0, const Model& original, const mat4& world, uint32_t layers=1, SunVsmCoarseReceiverMode mode=SunVsmCoarseReceiverMode::Conventional) { return virtualShadows_.submitDiagnosticSunVsmCoarseResidentPacket(*this, value0, original, world, layers, mode); }
    // Diagnostic-only per-ModelDraw Strata preflight (legacy draws untouched).
    // Only GeometryScene's opt-in native static scene calls this in Stage 10.
    // No render pass, GPU commands, source cache or ECS state is mutated.
    struct StrataPreviewStats {
        uint64_t modelDraws=0, attempted=0, ready=0, rejected=0;
        uint64_t selectedClusters=0, fullyCulled=0, skippedUnsafeDraws=0;
    };
    void previewStrataModel(const ModelDraw& d, const strata::ModelAsset& staged,
                           const strata::GpuMetadataScene& pooled,
                           const std::string& sourceKey);
    StrataPreviewStats strataPreviewStats() const { return strataPreviewStats_; }
    // Explicit diagnostic view capture after beginScene, outside encoders.
    // Main and current near sun view only; auxiliary callers must supply
    // their own exact camera/dimensions rather than reuse the main view.
    size_t strataMetalIcbOriginalCount()const{return modelItems_.size();}
    bool strataSpatialDiagnosticPass(const gfx::Device& device,
        GpuIndexedPass pass,float errorPixels,uint32_t capacity,
        strata::GpuPassConfig& out) const;
    // Experimental bounded per-item native Metal PBR route. The caller retains
    // the staged source, selector and probe through the last GPU fence.
    // Queue after drawModel and before render; the renderer packs its own
    // exact instance/material state. Acceptance gates are independent.
    bool queueStrataMetalIcbProbe(strata::StrataMetalIcbProbe& probe,
        const strata::GpuClusterCulling& selector,const strata::GpuMetadataScene& owner,
        const std::string& sourceKey,const Model& source,const strata::ModelAsset& asset,
        const strata::GpuSceneInstance& instance,const strata::GpuPassConfig& pass,
        const strata::GpuSelectionSubmission& selection,bool selectionVerified,
        bool rasterVerified,bool costVerified);
    // Optional VT sampling for built-in model material shaders. Resolver
    // returns the physical atlas/page-table domain for a given model and
    // material; it must only query existing GPU allocations (render thread).
    // Shader Graph materials keep their existing texture slot contract.
    using ModelVirtualTextureResolver = std::function<bool(
        const Model&, const Material&, ModelVirtualTextureBinding&)>;
    void setModelVirtualTextureResolver(ModelVirtualTextureResolver resolver) {
        modelVirtualTextureResolver_ = std::move(resolver);
    }
    void clearModelVirtualTextureResolver() {
        modelVirtualTextureResolver_ = {};
    }
    bool resolveModelVirtualTexture(const Model& model,
                                    const Material& material,
                                    ModelVirtualTextureBinding& out) const {
        out = {};
        // A custom resolver must not resurrect a retired or stale tracked
        // base slot through its external VT domain.
        if(material.baseTex>=0&&size_t(material.baseTex)<model.images.size()&&
           !resolveMaterialImage(model,material,&Material::baseTex))return false;
        if (!modelVirtualTextureResolver_ ||
            !modelVirtualTextureResolver_(model,material,out) ||
            !out.valid()) {
            out = {};
            return false;
        }
        return true;
    }
    using StaticModelCacheStats = StaticModelCaches::StaticModelCacheStats;
    StaticModelCacheStats staticModelCacheStats() const {
        auto stats = staticModels_.staticModelCacheStats_;
        stats.live = staticModels_.staticModelCaches_.size();
        return stats;
    }
    using StaticEligibilityStats = StaticModelCaches::StaticEligibilityStats;
    StaticEligibilityStats staticEligibilityStats() const {
        auto stats = staticModels_.staticEligibilityStats_;
        stats.live = staticModels_.staticModelEligibility_.size();
        return stats;
    }
    // Call before/after in-place model geometry or bind-hierarchy edits, or
    // after an asset reload retaining the same model pointer and GPU handles.
    void invalidateStaticModelCaches() {
        clearCpuMdiRollingHistory(); // a full scene reload starts a new comparison window
        staticModels_.staticModelCaches_.clear();
        staticModels_.staticRenderPackets_.clear();
        staticModels_.staticModelEligibility_.clear();
        staticModels_.staticMaterialOwners_.clear();
        cpuBatches_.cpuMdiPages_.clear(); // reset page-specific costs on whole-scene reload
        cpuBatches_.cpuMdiAdaptive_ = {};
        cpuBatches_.autoCpuBatch_ = {};
        cpuBatches_.staticCrossPreflight_.release(); // retire temporary scene identities/capacity
        cpuBatches_.clearLayouts(); // release borrowed primitive/model references
        staticModels_.staticRenderPacketBytes_ = 0;
        staticModels_.staticMaterialOwnerBytes_ = 0;
    }
    // Targeted cache retirement for native ECS entity destruction/streaming.
    // Invoke on the renderer thread before Model resources are released and
    // before starting another draw submission; no GPU resources are owned here.
    void invalidateStaticModelCache(uint64_t persistentId) { staticModels_.invalidate(persistentId); }
    void invalidateModelCachesFor(const Model* model);
    // Known renderer-owned CPU roots. Never dereference a borrowed
    // previous-scene Material pointer. False means unresolved replay/raw
    // table references, so a complete native root certificate is forbidden.
    // Returned spans are valid only until the next renderer mutation.
    bool appendGraphImageRoots(const Model& model,std::vector<std::span<const Material>>& roots) const;
    // Explicit host contract: final CPU submission and all replay/provenance
    // consumers of the scene are finished. Invalidates the old scene only,
    // never destroys GPU resources or waits for GPU completion.
    // Non-mutating preflight for hosts with more than one renderer. All
    // participants must agree before any previous-scene state is discarded.
    bool canDetachCompletedGraphImageReplay() const noexcept;
    bool detachCompletedGraphImageReplay() noexcept;
    // Explicit end-of-view CPU reader barrier, after render, resolvePostFx
    // and endPass. Keeps the primary VSM page owner/publication alive.
    // No new render or replay of this view is allowed before beginScene.
    bool detachCompletedSunVsmViewReplay() noexcept;
    // Hierarchical wind masks (WindRigShader.h). Scene wind drives every
    // rigged draw that does not supply its own vertexParameters; the debug
    // view (editors only) recolours rigged materials by part/depth/weight.
    void setSceneWind(const wind::SceneWind& value) { sceneWind_ = value; }
    const wind::SceneWind& sceneWind() const { return sceneWind_; }
    void setWindRigDebugView(wind::WindDebugView view) {
        if (view != windDebugView_) windDebugMaterials_.clear();
        windDebugView_ = view;
    }
    wind::WindDebugView windRigDebugView() const { return windDebugView_; }
    // Drop one shared material-owner signature before its native source is
    // replaced or destroyed. Existing packets automatically rebuild when the
    // owner returns with a new signature serial; other owners are unaffected.
    void invalidateSharedMaterialState(const Model* model, uint64_t materialOwnerKey) { staticModels_.invalidateSharedMaterialState(model, materialOwnerKey); }
    using StaticRenderPacketStats = StaticModelCaches::StaticRenderPacketStats;
    using SharedMaterialStateStats = StaticModelCaches::SharedMaterialStateStats;
    SharedMaterialStateStats sharedMaterialStateStats() const {
        auto stats = staticModels_.sharedMaterialStateStats_;
        stats.live = staticModels_.staticMaterialOwners_.size();
        stats.retainedBytes = staticModels_.staticMaterialOwnerBytes_;
        return stats;
    }
    StaticRenderPacketStats staticRenderPacketStats() const {
        auto s = staticModels_.staticRenderPacketStats_;
        s.live = staticModels_.staticRenderPackets_.size();
        s.retainedBytes = staticModels_.staticRenderPacketBytes_;
        return s;
    }
    using ModelViewPrimitive = ModelSubmissionLog::ModelViewPrimitive;
    using ModelViewProvenance = ModelSubmissionLog::ModelViewProvenance;
    // Source-owned introspection; no cached parallel picking scene database.
    // Does not dereference async data or issue RHI operations.
    ModelViewProvenance modelViewProvenance(const Model& model) const { return submissions_.viewProvenance(*this, model); }
    using ModelSubmissionKind = ModelSubmissionLog::ModelSubmissionKind;
    using ModelSubmittedPrimitive = ModelSubmissionLog::ModelSubmittedPrimitive;
    using ModelSubmissionProvenance = ModelSubmissionLog::ModelSubmissionProvenance;
    static constexpr auto kMaxTrackedSubmissionModels = ModelSubmissionLog::kMaxTrackedSubmissionModels;
    void trackModelSubmissionsMany(
        std::span<const Model* const> models) noexcept { submissions_.track(models); }
    // Compatible with existing 7AW single and 7AZ paired callers.
    void trackModelSubmissions(const Model* model,
                               const Model* occluder=nullptr) noexcept {
        const std::array<const Model*,2> models{{model,occluder}};
        trackModelSubmissionsMany(
            std::span<const Model* const>(models.data(),
                                        occluder?2u:1u));
    }
    ModelSubmissionProvenance modelSubmissionProvenance(
        const Model& model) const { return submissions_.provenance(*this, model); }
    using PersistentSceneStats = PersistentSceneStaging::PersistentSceneStats;
    PersistentSceneStats persistentSceneStats() const { return persistent_.persistentStats_; }
    using GpuModelDrawStats = GpuModelDraws::GpuModelDrawStats;
    GpuModelDrawStats gpuModelDrawStats() const { return gpuDraws_.stats(); }
    void render(const gfx::PassDesc& screenPass, PostProcess* post = nullptr); // shadow pass + opens the main pass and draws everything
    // With a post hook: ends the scene pass, runs the effects into screenPass (left open). No-op otherwise.
    // Call after everything that belongs to the 3D scene (particles), before UI.
    void resolvePrisma(); // canonical image processing resolve; leaves UI pass open
    // Frame sections (render .. resolvePrisma): the GPU pass label (Device::setGpuPassLabel) and the CPU
    // time of each section. A frame whose render + resolve CPU time exceeds AIVERSE_RENDER_SLOW_MS (default
    // 100) prints its section breakdown to stderr ("[render] slow frame ..."); last frame: renderSections().
    struct RenderSection { const char* name = ""; double ms = 0; };
    const std::vector<RenderSection>& renderSections() const { return renderSections_; }
    void section(const char* name);
private:
    void cpuSection(const char* name); // subdivide CPU timings without relabeling GPU encoders
    void closeSections();
    std::vector<RenderSection> renderSections_;
    const char* sectionName_ = nullptr;
    std::chrono::steady_clock::time_point sectionStart_{};
public:
    // One-shot consumer of real main depth, after its writer ends, only on
    // the offscreen post-process path. Callback must finish any compute pass.
    using SceneDepthConsumer=std::function<void(gfx::Device&,gfx::TextureHandle,const mat4&,float3)>;
    void consumeResolvedSceneDepth(SceneDepthConsumer fn){sceneDepthConsumer_=std::move(fn);}
    // Presentation-only camera cut / teleport / view replacement hooks.
    // Invalidating a view keeps GPU target allocations but discards all
    // previous transform and deformation history. No ECS mutation.
    void resetObjectMotionHistory(uint64_t viewId) { motion_.resetHistory(viewId); }
    void resetAllObjectMotionHistory() { motion_.resetAllHistory(); }
    // Explicit view closure after GPU-idle synchronization. NEVER call while
    // submissions referencing the view textures can still be in flight.
    void releaseObjectMotionViewAfterGpuIdle(uint64_t viewId) { motion_.releaseViewAfterGpuIdle(*this, viewId); }
    // Optional non-blocking GPU-lifetime path. Fence tokens MUST be issued
    // by the backend for the last GPU submission that may use a texture.
    // Never use CPU frameSerial() or a guessed frame delay as completion.
    void setObjectMotionSubmittedFence(uint64_t lastSubmittedFence) {
        motion_.motionLastSubmittedFence_ = lastSubmittedFence;
    }
    void retireObjectMotionView(uint64_t viewId, uint64_t lastSubmittedFence = 0) { motion_.retireView(*this, viewId, lastSubmittedFence); }
    // Call at the end of a host frame with ALL live presentation camera IDs.
    // Retire orphaned per-view motion targets behind backend submission fence
    // (or quarantine until confirmed idle if the backend supplies no token).
    // Cameras sharing pixel dimensions remain independent by ID.
    size_t retireUnregisteredObjectMotionViews(
        const std::vector<uint64_t>& liveViewIds) { return motion_.retireUnregisteredViews(*this, liveViewIds); }
    size_t collectCompletedObjectMotion(uint64_t completedGpuFence) { return motion_.collectCompleted(*this, completedGpuFence); }
    // Valid only after the host has explicitly confirmed GPU idle.
    size_t drainObjectMotionAfterGpuIdle() { return motion_.drainAfterGpuIdle(*this); }
    using ObjectMotionStats = ObjectMotionPass::ObjectMotionStats;
    const ObjectMotionStats& objectMotionStats() const { return motion_.objectMotionStats_; }
    using MotionRetirementStats = ObjectMotionPass::MotionRetirementStats;
    MotionRetirementStats motionRetirementStats() const { return motion_.retirementStats(*this); }
    // Read-only lower-bound of GPU resources owned DIRECTLY by Renderer3D.
    // Unique texture/buffer handles are counted once, including scene
    // capture aliases and per-view motion buffers; deferred motion is
    // reported separately. Excludes externally owned Model/Material assets,
    // External Model/Material assets and PRISMA are always excluded;
    // LightSystem, scene upload, culling and GPU-authored pools are included
    // via their exclusive owner telemetry, never through borrowed aliases.
    struct ResidentMemoryStats {
        uint64_t liveTextureKnownBytes = 0;
        uint64_t liveBufferKnownBytes = 0;
        uint64_t sceneCaptureKnownBytes = 0;
        uint64_t objectMotionKnownBytes = 0;
        uint64_t pendingMotionKnownBytes = 0;
        // Subowners not part of the direct Renderer3D handle list; each
        // owns disjoint allocations and must not include borrowed assets.
        uint64_t lightSystemKnownBytes = 0;
        uint64_t persistentUploadKnownBytes = 0;
        uint64_t persistentCullKnownBytes = 0;
        uint64_t gpuAuthoredKnownBytes = 0;
        size_t liveTextures = 0, liveBuffers = 0;
        size_t unknownTextures = 0, unknownBuffers = 0;
        size_t multiVersionBuffers = 0;
    };
    ResidentMemoryStats residentMemoryStats() const;
    using MotionReactiveDraw = ObjectMotionPass::MotionReactiveDraw;
    void addMotionReactiveDraw(MotionReactiveDraw fn) {
        if (fn) motion_.motionReactiveDraws_.push_back(std::move(fn));
    }
    // Frame-scoped display-referred draws after PRISMA resolve and before UI.
    // Callback only submits to the open output pass, with original scene depth
    // available read-only. Width/height describe OUTPUT pixels (depth UV is normalized).
    // Returns false without an active postprocessor: the host must use its LDR path.
    using DisplayDraw = MotionReactiveDraw;
    bool addDisplayDraw(DisplayDraw fn) {
        if(!post_ || !resolvedDepthSource_.valid() || !fn)return false;
        displayDraws_.push_back(std::move(fn));return true;
    }
    void resolvePostFx() { resolvePrisma(); } // legacy API
    // Extra renderers (sprites, tiles) that draw with their own pipelines inside the main pass: run
    // after opaque and translucent meshes, before overlays (fog of war stays on top).
    // Cleared by beginScene.
    using CustomDraw = std::function<void(gfx::Device&)>;
    void drawCustom(CustomDraw fn) { custom_.push_back(std::move(fn)); }
    // Opt-in opaque scene colour for custom draws that refract what is behind them (LIQUA liquids): between
    // beginScene and render, asks this frame's main view to capture its opaque pass (the same capture NEREID water
    // uses). Inside drawCustom callbacks of that frame, opaqueCaptureColor() is that colour target (same size as
    // the main pass); an invalid handle when the capture could not be taken (draw without refraction then).
    void requestOpaqueCapture() { sceneCapture_.customCaptureDemand_ = true; }
    gfx::TextureHandle opaqueCaptureColor() const { return sceneCapture_.customCaptureTaken_ ? sceneCapture_.sceneColor_ : gfx::TextureHandle{}; }
    // Depth of the same capture, 0..1 as the main pass keeps it; valid together with the colour.
    gfx::TextureHandle opaqueCaptureDepth() const { return sceneCapture_.customCaptureTaken_ ? sceneCapture_.sceneDepth_ : gfx::TextureHandle{}; }
    // Inside a custom draw: bind what the lit shaders share (U1 frame, U2 + tex1 point lights, tex0
    // shadow map), so custom lit shaders built on AIVERSE_*_SHADOW / AIVERSE_*_LIGHTS get the same lighting.
    void bindLitFrame();
    // Custom material passes that share U1 and the sun shadow filter but
    // own U2 / texture slot 1 themselves. Call inside an active custom draw.
    // Snapshot exact U1 for a replayable opaque source. Keep a fixed
    // bounded byte buffer to avoid allocating a new frame uniform per draw.
    struct CustomSunFrame {
        std::array<uint8_t,4096> bytes{};
        size_t size=0;
        uint64_t fence=0;
        gfx::TextureHandle shadow{};
        bool hardwareCompare=false;
    };
    void bindCustomSunFrame(CustomSunFrame* snapshot=nullptr) {
        uploadFrameUniforms(false,snapshot);bindShadowMap(0);
    }
    bool rebindCustomSunFrame(const CustomSunFrame& snapshot);
    // Opaque custom renderers (terrain): run first in the main pass, before meshes and models, so
    // translucent meshes (water) blend over them. Same lifetime rules as drawCustom.
    // Optional per-view native surface callbacks for LumaWeave:
    // - Material: RGBA16F (linear diffuse base RGB, metallic A)
    // - Surface:  RGBA16F (signed world normal XYZ, roughness A)
    // Both callbacks must draw the EXACT same frontmost opaque geometry and
    // depth as their main scene submission; they never execute on default
    // PostProcess paths that did not request the corresponding receiver pass.
    // Call after beginScene; callbacks are cleared automatically next beginScene.
    void drawCustomMaterialReceiver(CustomDraw fn) {
        customMaterialReceiver_.push_back(std::move(fn));
    }
    void drawCustomSurfaceReceiver(CustomDraw fn) {
        customSurfaceReceiver_.push_back(std::move(fn));
    }
    // Audited custom producer, not a global customSourcesCertified bypass.
    // Always queue the ordinary draw. During automatic AO the indexed
    // sources must describe its complete opaque domain. Replay writes
    // identical HDR colour, oct normal and indirect diffuse in the existing
    // three-attachment depth-equal, read-only-depth pass.
    using CustomAoReplay=std::function<bool(gfx::Device&)>;
    void drawCustomOpaqueAo(CustomDraw draw,std::span<const RtSourceItem> sources,
                            CustomAoReplay replay);
    // Audited non-occluding background: depth writes disabled.
    void drawCustomAoBackground(CustomDraw draw);
    // Register the three ordinary opaque passes as one checked group.
    // The consumer gets actual encode evidence before resolve; absent
    // target/pass, wrong post, duplicate callback or failed draw refuses it.
    bool drawCheckedSurfaceReceivers(const PostProcess* post,CheckedSurfaceReceiverPlan plan,
            std::function<bool(gfx::Device&)> colour,
            std::function<bool(gfx::Device&)> material,
            std::function<bool(gfx::Device&)> surface) {
        if(!post||!plan.valid()||post->planCheckedSurfaceReceivers(plan.geometryRevision)!=plan||
           !colour||!material||!surface||submissions_.modelSubmissionMainEncoded_||
           customOpaque_.size()>=macro::maxSelectedOpaqueCommands||
           !checkedReceiverFrame_.begin(plan))return false;
        checkedReceiverPost_=post;
        auto wrap=[this](CheckedSurfacePass pass,std::function<bool(gfx::Device&)> fn){
            return [this,pass,fn=std::move(fn)](gfx::Device& d){
                // If the negotiated target is not HDR, these pipelines
                // cannot safely encode. Failure stays a diagnostic error.
                const bool ok=hdrFrame_&&fn(d)&&d.gpuHealthy();
                checkedReceiverFrame_.encoded(pass,ok&&post_==checkedReceiverPost_);
                if(!ok||post_!=checkedReceiverPost_)++customAuxiliaryStats_.receiverFailed;
                ++customAuxiliaryStats_.receiverAttempted;
            };
        };
        drawCustomOpaque(wrap(CheckedSurfacePass::Colour,std::move(colour)));
        drawCustomMaterialReceiver(wrap(CheckedSurfacePass::Material,std::move(material)));
        drawCustomSurfaceReceiver(wrap(CheckedSurfacePass::Surface,std::move(surface)));
        return true;
    }
    using CustomOpaqueRecord=std::function<bool(macro::SelectedOpaqueCommand)>;
    using ReplayableCustomOpaqueDraw=std::function<bool(gfx::Device&,const CustomOpaqueRecord&)>;
    using ReplayableCustomOpaqueBind=std::function<bool(
        gfx::Device&,const macro::TileReplayContext&,const macro::SelectedOpaqueCommand&)>;
    void drawCustomOpaque(CustomDraw fn) {customOpaque_.push_back({std::move(fn),{}, {}});}
    // Checked ordinary opaque extension. Remains a MACRO replay blocker.
    bool drawCustomOpaqueChecked(std::function<bool(gfx::Device&)> fn) {
        if(!fn||submissions_.modelSubmissionMainEncoded_||customOpaque_.size()>=macro::maxSelectedOpaqueCommands)return false;
        drawCustomOpaque([this,fn=std::move(fn)](gfx::Device& d){
            ++customAuxiliaryStats_.opaqueAttempted;
            if(!fn(d)||!d.gpuHealthy())++customAuxiliaryStats_.opaqueFailed;
        });
        return true;
    }
    bool customLocalSurfaceLightingAllowed(const PostProcess* expected,gfx::PixelFormat format)const {
        return dev_&&dev_->gpuHealthy()&&post_==expected&&
            !surfaces_.surfaceGBufferRequested_&&!dynamicGiAtlas_.valid()&&!rayTracing_.rtReflectionsFrame_&&
            !rayTracingSceneEnabled()&&!modelReflections()&&
            (!post_||(post_->supportsLegacyLocalSurfaceLighting()&&
                !post_->wantsMaterialReceiverPass()&&!post_->wantsSurfaceReceiverPass()&&
                !post_->wantsSurfaceGBuffer()&&!post_->wantsRayTracedReflections()&&
                !post_->wantsObjectMotionVectors()&&!post_->temporalColorResolve()&&!post_->temporalShadowResolve()))&&
            (hdrFrame_?gfx::PixelFormat::RGBA16F:gfx::PixelFormat::RGBA8)==format;
    }
    // Exact static-surface continuity; not an object velocity overlay.
    bool drawStaticSurfaceOpaque(const PostProcess* post,StaticSurfaceHistoryKey key,
            std::function<bool(gfx::Device&)> fn) {
        if(!post||!post->supportsStaticSurfaceHistory()||!fn||submissions_.modelSubmissionMainEncoded_||
           (staticSurfacePost_&&staticSurfacePost_!=post))return false;
        const auto id=staticSurfaceFrame_.add(std::move(key));if(!id)return false;
        staticSurfacePost_=post;
        drawCustomOpaque([this,id=*id,fn=std::move(fn)](gfx::Device& d){
            const bool ok=fn(d);
            staticSurfaceFrame_.encoded(id,ok&&d.gpuHealthy()&&hdrFrame_&&post_==staticSurfacePost_);
        });
        return true;
    }
    // Same ordering and lifetime as drawCustomOpaque. Record only actual
    // encoded index ranges. The binder must never draw or reselect LOD.
    // Unknown custom draws still block the complete scene inventory.
    bool drawCustomOpaqueReplayable(ReplayableCustomOpaqueDraw draw,ReplayableCustomOpaqueBind bind) {
        if(!draw||!bind||submissions_.modelSubmissionMainEncoded_||
           customOpaque_.size()>=macro::maxSelectedOpaqueCommands)return false;
        customOpaque_.push_back({{},std::move(draw),std::move(bind)});return true;
    }
    bool macroTileReplayRequested() const noexcept {
        return bool(macroOpaqueTilePass_)&&!submissions_.modelSubmissionMainEncoded_;
    }
    gfx::PixelFormat macroTileReplaySampleFormat() const noexcept {
        return macroOpaqueTileSampleFormat_;
    }
    using FeedbackModelBinder = VirtualTextureFeedback::FeedbackModelBinder;
    void setVirtualTextureModelFeedback(gfx::PipelineHandle pipeline,
                                        FeedbackModelBinder binder) { feedback_.setModel(pipeline, binder); }
    void clearVirtualTextureModelFeedback() { feedback_.clearModel(); }

    // Optional material-aware pipeline for alpha-masked rigid models.
    // This pipeline MUST discard fragments using the same alpha texture,
    // UV transform and cutoff as the regular model material shader.
    // Without this explicit pipeline, masked geometry is excluded.
    void setVirtualTextureMaskedModelFeedback(
        gfx::PipelineHandle pipeline, FeedbackModelBinder binder) { feedback_.setMaskedModel(pipeline, binder); }
    void clearVirtualTextureMaskedModelFeedback() { feedback_.clearMaskedModel(); }
    using FeedbackPixelGrid = VirtualTextureFeedback::FeedbackPixelGrid;
    FeedbackPixelGrid feedbackPixelGrid(const gfx::VirtualTextureFeedbackPass& pass) const { return feedback_.pixelGrid(*this, pass); }
    using FeedbackLodBinder = VirtualTextureFeedback::FeedbackLodBinder;
    void setVirtualTextureLodModelFeedback(
        gfx::PipelineHandle pipeline, FeedbackLodBinder binder) { feedback_.setLodModel(pipeline, binder); }
    void clearVirtualTextureLodModelFeedback() { feedback_.clearLodModel(); }

    // Combined alpha-test + LOD dither feedback variant. The binder must
    // reproduce both the base-color alpha cutoff and screen-space LOD
    // coverage of the main material shader.
    void setVirtualTextureMaskedLodModelFeedback(
        gfx::PipelineHandle pipeline, FeedbackLodBinder binder) { feedback_.setMaskedLodModel(pipeline, binder); }
    void clearVirtualTextureMaskedLodModelFeedback() { feedback_.clearMaskedLodModel(); }
    using FeedbackDeformedModel = VirtualTextureFeedback::FeedbackDeformedModel;
    using FeedbackDeformedModelDraw = VirtualTextureFeedback::FeedbackDeformedModelDraw;
    void setVirtualTextureDeformedModelFeedback(
        FeedbackDeformedModelDraw draw) { feedback_.setDeformedModel(std::move(draw)); }
    void clearVirtualTextureDeformedModelFeedback() { feedback_.clearDeformedModel(); }
    using FeedbackCustomDraw = VirtualTextureFeedback::FeedbackCustomDraw;
    void drawCustomFeedback(FeedbackCustomDraw fn) {
        if (fn) feedback_.customFeedback_.push_back(std::move(fn));
    }

    // Must be called after beginScene/geometry submission and outside
    // any render pass. This combines the regular opaque mesh queue with
    // custom terrain/foliage feedback producers in one depth-tested pass.
    // ModelItem geometry still requires its own feedback bridge.
    bool renderVirtualTextureFeedback(
        gfx::VirtualTextureFeedbackPass& pass,
        gfx::PipelineHandle meshPipeline,
        const FeedbackMeshBinder& bind) { return feedback_.render(*this, pass, meshPipeline, bind); }

    // Opt-in automatic feedback submission during Renderer3D::render(),
    // after shadow passes and before the main scene pass begins.
    // The feedback pass and its GPU resources must outlive this renderer.
    // Only enable when the owning application has initialized the pass
    // and configured a compatible material feedback pipeline.
    void setVirtualTextureFeedback(
        gfx::VirtualTextureFeedbackPass* pass,
        gfx::PipelineHandle meshPipeline,
        FeedbackMeshBinder binder) { feedback_.set(pass, meshPipeline, binder); }
    void clearVirtualTextureFeedback() {
        feedback_.feedbackPass_ = nullptr;
        feedback_.feedbackMeshPipeline_ = {};
        feedback_.feedbackMeshBinder_ = {};
        clearVirtualTextureModelFeedback();
    }
    using VirtualTextureFeedbackScheduler = VirtualTextureFeedback::VirtualTextureFeedbackScheduler;
    void setVirtualTextureFeedbackScheduler(VirtualTextureFeedbackScheduler fn) {
        feedback_.feedbackScheduler_ = std::move(fn);
    }
    void clearVirtualTextureFeedbackScheduler() { feedback_.feedbackScheduler_ = {}; }

    // Extra shadow casters (sprites): run inside the sun shadow pass (only when shadows are on) with
    // the target bound; draw depth with lightViewProj(). Same lifetime rules as drawCustom.
    void drawCustomShadow(CustomDraw fn) { customShadow_.push_back(std::move(fn)); }
    // Separate checked auxiliary passes; legacy sun casters and ordinary
    // custom opaque draws never become spot/mirror draws implicitly.
    using CheckedCustomDepthDraw=std::function<bool(gfx::Device&)>;
    using CheckedCustomColourDraw=std::function<bool(gfx::Device&,gfx::PixelFormat)>;
    void drawCustomSpotShadow(CheckedCustomDepthDraw fn) {
        if(fn)customSpotShadow_.push_back(std::move(fn));
    }
    void drawCustomPlanarMirror(CheckedCustomColourDraw fn) {
        if(fn)customPlanarMirror_.push_back(std::move(fn));
    }
    struct CustomAuxiliaryStats {
        uint32_t spotAttempted=0,spotFailed=0,mirrorAttempted=0,mirrorFailed=0;
        uint32_t opaqueAttempted=0,opaqueFailed=0;
        uint32_t receiverAttempted=0,receiverFailed=0;
    };
    const CustomAuxiliaryStats& customAuxiliaryStats()const noexcept{return customAuxiliaryStats_;}
    const mat4& lightViewProj() const { return sunShadow_.lightViewProj_; }
    const Camera3D& camera() const { return cam_; }
    float4 actorReveal{}; // world-space actor centre + aperture radius, zero disables

    // Traced lighting ("trace" tier, Renderer3DTrace.cpp): sun rays marched over the terrain height
    // field (long soft shadows of cliffs and mountains, every lit shader) and screen-space
    // reflections on water. On by default with High shadows; AIVERSE_TRACE=off|on overrides.
    void setTraceEnabled(bool on) { sceneCapture_.traceWanted_ = on; }
    void setModelReflectionsEnabled(bool on) { modelReflections_ = on; }
    // Ray of those screen-space reflections (water and glossy models, Shaders.h AIVERSE_*_SSR): length
    // and thickness behind a surface in world units, screen steps 4..64. While the frame's PRISMA
    // settings hold a "screenSpaceReflections" effect, its maxDistance/thickness/steps win (one
    // recipe for both paths). Invalid values are ignored.
    void setScreenReflections(float maxDistance, float thickness, int steps) { sceneCapture_.setScreenReflections(maxDistance, thickness, steps); }
    float screenReflectionDistance() const { return sceneCapture_.ssrDistance_; }
    float screenReflectionThickness() const { return sceneCapture_.ssrThickness_; }
    int screenReflectionSteps() const { return sceneCapture_.ssrSteps_; }
    // Forward model SSR this frame: enabled and not replaced by the RT reflections of the post chain.
    bool modelReflections() const { return modelReflections_ && !rayTracing_.rtReflectionsFrame_; }
    // ---- Shared surface G-buffer (SurfaceGBuffer.h, rt/materials stage 3). Requested by this flag
    // (RT reflection pass, tools) or by the frame's PostProcess (PRISMA SSR surfaceGBuffer = 1).
    // Written only for HDR post frames on devices with render-target (MRT) passes: the main pass is
    // split around the opaque model draw (load colour/depth, clear the G-buffer). Released as soon as
    // nobody requests it.
    void setSurfaceGBufferRequested(bool on) { surfaces_.surfaceGBufferRequested_ = on; }
    bool surfaceGBufferRequested() const { return surfaces_.surfaceGBufferRequested_; }
    using SurfaceGBufferStatus = SurfaceOutputPass::SurfaceGBufferStatus;
    // Valid after render() for the frame that wrote it (also handed to PostProcess::acceptSurfaceGBuffer).
    gfx::TextureHandle surfaceGBuffer() const { return surfaces_.surfaceGBufferStatus_.written ? surfaces_.surfaceGBuffer_ : gfx::TextureHandle{}; }
    const SurfaceGBufferStatus& surfaceGBufferStatus() const { return surfaces_.surfaceGBufferStatus_; }
    // ---- RT material tables (RtMaterials.h) built from the RtScene of the last render(): one draw
    // object per TLAS instance, row = RtScene userId (TLAS custom index). Empty when the scene is off.
    void rayTracingDrawObjects(std::vector<rt::RtDrawObject>& out) const { rayTracing_.drawObjects(out); }
    using RtInstanceInfo = RayTracingPass::RtInstanceInfo;
    std::vector<RtInstanceInfo> rayTracingInstanceInfo() const { return rayTracing_.instanceInfo(); }
    // RT reflections (RtReflections.h): what the last render() published to the post chain.
    const RtFrameResources* rayTracingFrame() const { return rayTracing_.rtFrame_.get(); }
    const rt::RtSceneTables* rayTracingTables() const { return rayTracing_.rtTables_.get(); }
    bool traceEnabled() const { return sceneCapture_.traceWanted_; }
    bool traceActive() const;                              // this frame: wanted, High shadows, height field bound
    static bool defaultTraceFor(const gfx::Device& dev, bool mobile);
    void setHeightField(const HeightField& hf) { sceneCapture_.heightField_ = hf; }   // the terrain renderer owns the texture
    const HeightField& heightField() const { return sceneCapture_.heightField_; }
    // Inside a custom lit draw (terrain): bind the height field for AIVERSE_*_TRACE_AT(slot).
    void bindTrace(int textureSlot);
    bool ssrActive() const { return sceneCapture_.ssrThisFrame_; }       // the scene targets are bound this frame (water SSR)
    const NereidWaveLodDecision& nereidCaptureDecision() const { return sceneCapture_.captureDecision_; }
    const NereidCaptureTransferStats& nereidCaptureTransferStats() const { return sceneCapture_.captureTransferStats_; }
    const NereidRippleAtlasStats& nereidRippleAtlasStats()const{return water_.rippleAtlasStats_;}
    bool nereidRippleSelectionRequested()const{return water_.rippleSelectionShader_&&water_.rippleAtlasPipe_.valid();}
    // Optional measured host load for the current view. Set after beginScene;
    // missing/invalid samples remain unknown, not fabricated utilization.
    void setNereidRippleSchedulerLoad(RippleSchedulerLoad load){water_.rippleSchedulerLoad_=load;}
    // Host applies one immutable quality tier after beginScene, per view.
    void setNereidWaterTier(NereidWaterTier tier){water_.waterGovernorBudget_=nereidWaterBudget(tier);}
    // Host-provided per-view presentation budget, including transition values.
    void setNereidWaterBudget(const NereidWaterBudget& budget){water_.waterGovernorBudget_=budget;}
    const NereidWaterBudget& nereidWaterGovernorBudget()const{return water_.waterGovernorBudget_;}
    // True once the dual fresh-reflection pipeline is compiled for the current target format
    // (prepared after the first reflected NEREID water surface, before any transition needs it).
    bool nereidDualReflectionWarm()const{return water_.nereidDualReflectionWarm_;}
    // Soft resident-cache budget, applied on the next successful capture.
    // Zero retains only the current full-size pair; retired GPU memory is separate.
    void setSceneCaptureCacheBudget(uint64_t bytes) { sceneCapture_.sceneCaptureCacheBudget_=bytes; }
    // Independent diagnostic switches permit transfer-only or demand-only A/B.
    void setNereidCaptureTransferDisabled(bool off) { sceneCapture_.captureTransferDisabled_=off; }
    void setNereidCaptureDemandDisabled(bool off) { sceneCapture_.captureDemandDisabled_=off; }
    // Diagnostic only: retain water capture demand, skip only translucent NEREID
    // mesh draws in the main view. Never enable for a gameplay or visual capture.
    void setNereidCaptureOnlyDiagnostic(bool on) { water_.nereidCaptureOnlyDiagnostic_=on; }
    // Native diagnostic A/B: disable only conservative range rejection.
    void setNereidRangeCullingEnabled(bool on) { water_.nereidRangeCullingEnabled_=on; }
    void setNereidRangeBatchingEnabled(bool on) { water_.nereidRangeBatchingEnabled_=on; }
    using NereidCaptureControlStats = NereidWaterPass::NereidCaptureControlStats;
    NereidCaptureControlStats nereidCaptureControlStats() const { return water_.nereidCaptureControlStats_; }

    // Hardware ray tracing scene (engine/render/RtScene.h). Off by default: no allocation and no
    // GPU work. On: every frame the rigid opaque/transparent/alpha-tested model primitives and
    // meshes this renderer draws become TLAS instances (BLAS cached per mesh). False when the
    // device has no ray tracing (DeviceInfo::rayTracing) -- the scene then stays off.
    bool setRayTracingScene(bool enabled) { return rayTracing_.setScene(*this, enabled); }
    bool rayTracingSceneEnabled() const { return rayTracing_.rtScene_ != nullptr; }
    // Diagnostic full-screen ray-query view of the TLAS (hit instance / distance / mask /
    // primitive). Requires setRayTracingScene(true); Off restores normal output.
    void setRayTracingDebugView(RtDebugView view) { rayTracing_.rtDebugView_ = view; }
    RtDebugView rayTracingDebugView() const { return rayTracing_.rtDebugView_; }
    // Scene of the last render(): TLAS, instance order and stable object ids (null when off).
    const RtScene* rayTracingScene() const { return rayTracing_.rtScene_.get(); }
    // Extension point for geometry drawn by custom renderers (terrain chunks, voxel meshes):
    // frame-scoped, after beginScene and before render(). Ignored when both consumers are off.
    void addRayTracingSource(const RtSourceItem& item,bool includeAutomatic=true) { rayTracing_.addSource(*this, item, includeAutomatic); }
    // Custom producers can publish independent full-coverage software geometry
    // without enabling native RT or changing native reflection LOD policy.
    bool wantsAutomaticOpaqueAoGeometry()const{return aoGeometry_.captureActive();}
    void addAutomaticOpaqueAoSource(const RtSourceItem& item) { aoGeometry_.addSource(*this, item); }
    void rejectAutomaticOpaqueAoSource() noexcept { aoGeometry_.rejectSource(); }
    // RT selection is independent of frustum / shadow culling: every rigid primitive submitted
    // with drawModel (before culling), every drawMesh, every registered object and every
    // addRayTracingSource whose world bounds come within rayDistance of the camera (default 64 m).
    // Whole scene: everything submitted/registered while it fits RtSceneSettings::maxInstances,
    // otherwise the nearest objects. Off-screen reflectors therefore stay in the TLAS.
    void setRayTracingDistance(float metres) { rayTracing_.rtDistance_ = metres; }
    float rayTracingDistance() const { return rayTracing_.rtDistance_; }
    void setRayTracingWholeScene(bool on) { rayTracing_.rtWholeScene_ = on; }
    // Persistent geometry sources (register once at load / spawn, no draw needed): the object is
    // traced every frame while registered and in range. objectId must be unique and nonzero; the
    // same id as ModelDraw::persistentId deduplicates with a drawn copy. The Model / Mesh must
    // stay alive (and uploaded) until unregistered; releasing a Model through
    // invalidateModelCachesFor drops its registrations.
    void registerRayTracingModel(uint64_t objectId, const Model* model, const mat4& world) { rayTracing_.registerModel(objectId, model, world); }
    // Skinned / morphed / baked-animation draws and compute vertex streams (VIVID) are traced
    // through per-object pose buffers (RtDeform, compute) and updatable BLAS refit when the pose
    // changed. Budget: refits per frame, full rate within fullRateDistance (else every
    // ceil(d / fullRateDistance) frames, at most maxInterval), rebuild after rebuildAfterRefits.
    void setRayTracingRefitBudget(uint32_t maxRefitsPerFrame, float fullRateDistance = 16.0f,
                                  uint32_t maxInterval = 8, uint32_t rebuildAfterRefits = 120) {
        rayTracing_.rtMaxRefits_ = maxRefitsPerFrame; rayTracing_.rtRefitDistance_ = fullRateDistance;
        rayTracing_.rtRefitInterval_ = maxInterval; rayTracing_.rtRebuildAfter_ = rebuildAfterRefits;
    }
    // Grass / small plants (kDrawRtFoliage draws, RtSourceClass::Foliage sources): off by default.
    void setRayTracingFoliage(bool on) { rayTracing_.rtFoliage_ = on; }
    bool rayTracingFoliage() const { return rayTracing_.rtFoliage_; }
    using RtSourceProvider = RayTracingPass::RtSourceProvider;
    void addRayTracingProvider(uint64_t id, RtSourceProvider provider) { if (id && provider) rayTracing_.rtProviders_[id] = std::move(provider); }
    void removeRayTracingProvider(uint64_t id) { rayTracing_.rtProviders_.erase(id); }
    size_t rayTracingProviders() const { return rayTracing_.rtProviders_.size(); }
    const RtDeform* rayTracingDeform() const { return rayTracing_.rtDeform_.get(); }
    void registerRayTracingMesh(uint64_t objectId, const Mesh* mesh, const mat4& world) { rayTracing_.registerMesh(objectId, mesh, world); }
    void unregisterRayTracingObject(uint64_t objectId) { rayTracing_.rtRegistered_.erase(objectId); }
    size_t rayTracingRegisteredObjects() const { return rayTracing_.rtRegistered_.size(); }

    void setMaterialScheme(std::string scheme) { materialScheme_ = std::move(scheme); }
    const std::string& materialScheme() const { return materialScheme_; }
    void setMaterialQuality(MaterialQuality q);
    // Borrowed linear RGBA16F EnvironmentIbl atlas (130x330 legacy or
    // 130x460 with integrated BRDF LUT); caller retains it until
    // all renderer GPU reads complete. No ownership or scene-wide fallback.
    bool setModelEnvironment(gfx::TextureHandle atlas,float rotation=0.f,float intensity=1.f){
        if(atlas.valid()&&(!dev_||dev_->maxFragmentTextureSlots()<14||!dev_->supports(gfx::PixelFormat::RGBA16F)||
            !std::isfinite(rotation)||!std::isfinite(intensity)||intensity<0.f||intensity>8.f))return false;
        modelEnvironment_=atlas;modelEnvironmentRotation_=rotation;modelEnvironmentIntensity_=intensity;return true;
    }
    MaterialQuality materialQuality() const { return matQuality_; }
    static MaterialQuality defaultMaterialQualityFor(const gfx::Device& dev, bool mobile);
    void clearModelError() { modelError_.clear(); }
    const std::string& modelError() const { return modelError_; }   // last model shader failure

    const mat4& viewProj() const { return viewProj_; }
    const float3& cameraPos() const { return camPos_; }
    Lighting lighting;
    LightSystem lights;   // dynamic point lights: add between beginScene() and render()
    struct GeometryStats { uint32_t clustersTested=0, clustersCulled=0, coarseClusters=0, occluded=0, occluderTriangles=0; };
    const GeometryStats& geometryStats() const { return geometryStats_; }
    bool clipDepthZeroToOne() const { return dev_&&dev_->info().clipDepthZeroToOne; }
    // Opt-in once per beginScene, before render(). The dimensions are the
    // actual current scene viewport, not a second render target. Intended
    // for native-size local tile planning (do not combine with whole-view SSAA).
    // Only encoded MACRO depth draws contribute; bounds are conservative
    // demand, NOT frontmost coverage or permission to write colour/depth.
    bool beginMacroTileDemandCollection(
            uint32_t demandCap=macro::maxScreenTileDemands,
            uint32_t visitCap=macro::maxScreenDemandVisits) {
        if(!dev_||submissions_.modelSubmissionMainEncoded_||sceneW_<=0||sceneH_<=0)return false;
        return macroTileDemandCollector_.begin(uint32_t(sceneW_),uint32_t(sceneH_),demandCap,visitCap);
    }
    // Optional custom opaque native-depth route. Evaluate inside the actual
    // main encoder, after negotiated HDR/scene-capture admission. Receiver
    // and surface MRT parity is not available for custom analytical depth.
    bool macroCustomNativeDepthAllowed()const noexcept {
        return dev_&&hdrFrame_&&macroSelectedCommands_.active()&&
            !macroSelectedCommands_.blockers()&&!submissions_.modelSubmissionMainEncoded_&&
            !drawCallDebug_&&studioDebugMode_==0&&!surfaces_.surfaceGBufferRequested_&&
            !dynamicGiAtlas_.valid()&&!modelEnvironment_.valid()&&!rayTracing_.rtReflectionsFrame_&&
            post_&&!post_->wantsSurfaceGBuffer()&&!post_->wantsMaterialReceiverPass()&&
            !post_->wantsSurfaceReceiverPass();
    }
    // Call only AFTER an actual compatible custom main draw. Demand is
    // conservative and bounded by the same scene collector as model MACRO.
    // It is not a new visibility source or a guarantee of scratch work.
    bool noteCustomMacroTileDemand(float3 lo,float3 hi,uint32_t priority,uint32_t rate) {
        if(!macroCustomNativeDepthAllowed()||!macroTileDemandCollector_.active())return false;
        return macroTileDemandCollector_.add(viewProj_,lo,hi,clipDepthZeroToOne(),priority,rate);
    }
    const macro::ScreenDemandStats& macroTileDemandStats()const noexcept {
        return macroTileDemandCollector_.stats();
    }
    bool planMacroTiles(uint64_t sampleBudget,uint32_t maxJobs,macro::ScreenTilePlan& out,
                        macro::ScreenTileOrder order=macro::ScreenTileOrder::Scanline,
                        std::span<const macro::ScreenTilePreference> history={},
                        macro::ScreenTileQualityPolicy quality=macro::ScreenTileQualityPolicy::QualityFirst)const {
        return submissions_.modelSubmissionMainEncoded_&&macroTileDemandCollector_.plan(sampleBudget,maxJobs,out,order,history,quality);
    }
    // Experimental per-view replay hook. Registered after beginScene and
    // before render, consumed once after the final opaque draw (including
    // mirrors) and before transparency. No default producer is installed.
    // The producer MUST replay the same selected geometry, projection and
    // every occluder, publish native centre metadata and use the exact
    // fence/epoch/viewport below. The borrowed scene depth is READ ONLY.
    // Callback may encode its own offscreen passes/compute; it must return
    // with all encoders closed and keep resources alive through the fence.
    struct MacroOpaqueTileContext {
        uint64_t fence=0,viewEpoch=0;
        gfx::TextureHandle sceneColor{},sceneDepth{};
        mat4 viewProjection{};
        bool clipDepthZeroToOne=true;
        const macro::ScreenTilePlan& plan;
        // Actual encoded main-opaque command members, including occluders.
        // Borrowed only for this callback; never retain source slots or GPU handles across views.
        std::span<const macro::SelectedOpaqueCommand> selectedCommands{};
        float sceneClear[4]{}; // actual scene-linear opaque clear colour
        macro::ScreenTileHistory* schedulingHistory=nullptr; // borrowed for this callback only
    };
    using MacroOpaqueTilePass=std::function<void(gfx::Device&,const MacroOpaqueTileContext&)>;
    bool setMacroOpaqueTilePass(uint64_t tileSampleBudget,uint32_t maxJobs,MacroOpaqueTilePass fn,
                               macro::ScreenTileOrder order=macro::ScreenTileOrder::Scanline,
                               gfx::PixelFormat sampleFormat=gfx::PixelFormat::RGBA16F) {
        if((sampleFormat!=gfx::PixelFormat::RGBA16F&&sampleFormat!=gfx::PixelFormat::RGBA32F)||
           !dev_||submissions_.modelSubmissionMainEncoded_||!fn||!tileSampleBudget||
           tileSampleBudget>macro::maxScreenTileSampleBudget||!maxJobs||maxJobs>macro::maxScreenTileJobs)return false;
        if(!macroTileDemandCollector_.active()&&!beginMacroTileDemandCollection())return false;
        macroOpaqueTilePass_=std::move(fn);macroOpaqueTileSampleBudget_=tileSampleBudget;
        macroOpaqueTileMaxJobs_=maxJobs;macroOpaqueTileOrder_=order;
        macroOpaqueTileSampleFormat_=sampleFormat;
        macroLocalTilesRequested_=false;return true;
    }
    // Bind one exact selected model in an OPEN local tile pass. Only valid
    // during the current opaque callback; the replay helper owns the draw.
    // False means the entire scratch pass must be rejected.
    bool bindMacroTileModel(const macro::TileReplayContext& context,
                            const macro::SelectedOpaqueCommand& command);
    // Opt-in once per view after beginScene. The existing native scene
    // remains intact when any selected source lacks an exact binder.
    bool enableMacroLocalTiles(uint64_t sampleBudget=8ull*32u*32u*16u,
                               uint32_t maxJobs=macro::maxTileScratchSlots);
    struct MacroLocalTileStats {
        uint32_t planned=0,encoded=0,failed=0,scratchUnavailable=0;
        uint32_t surfaceRayBudgetSkipped=0; // no scratch/pass was attempted
        uint32_t retainedTiles=0,deferredPromotions=0,submissionJobLimit=0;
        uint64_t drawAttempts=0;
        // Planned/encoded work counters, not GPU completion or refined-pixel coverage.
        uint32_t replayJobLimit=0,drawLimitedJobs=0,uniqueDemands=0,skippedTiles=0,downgradedTiles=0;
        uint64_t replayDrawsPerPass=0,plannedSamples=0,plannedPixels=0,encodedSamples=0,encodedPixels=0;
        macro::AdaptiveReplayLimits adaptive{};
        uint64_t adaptiveSampleBudget=0;
        macro::ReplayFairGrant fairness{};
        macro::TileScratchAcquireStats scratch{};
        bool unsupportedScene=false;
    };
    const MacroLocalTileStats& macroLocalTileStats()const noexcept{return macroLocalTileStats_;}
    // Opt in after beginScene, before render, for authored world-metric
    // charts. beginScene resets to AIVERSE_MACRO_AUTO_DETAIL=1 or false.
    void setMacroAutoDetail(bool enabled) noexcept {macroAutoDetail_=enabled;}
    bool macroAutoDetail()const noexcept{return macroAutoDetail_;}
    // Explicit native experiment, set after beginScene and before render.
    // The default remains baked; automatic physical admission operates
    // within this per-view opt-in, not on incompatible receiver paths.
    void setMacroSurfaceRay(bool enabled,uint64_t rasterSites=macro::defaultSurfaceRayRasterSites)noexcept{
        macroSurfaceRayEnabled_=enabled;
        macroSurfaceRayBudget_.reset(enabled?rasterSites:0);
    }
    // Separate opt-in: adapt only from this view's completed scoped GPU
    // samples, never a CPU/FPS estimate or another camera's timing.
    void setMacroSurfaceRayAdaptive(bool enabled)noexcept{macroSurfaceRayAdaptive_=enabled;}
    void setMacroSurfaceRayTemporal(bool enabled)noexcept{macroSurfaceRayTemporal_=enabled;}
    // Separate opt-in: only the labelled receiver route may accumulate
    // certified full graph hits on the same native physical ray grid.
    void setMacroSurfaceRayHistory(bool enabled)noexcept{macroSurfaceRayHistory_=enabled;}
    const macro::SurfaceRayRasterStats& macroSurfaceRayStats()const noexcept{return macroSurfaceRayBudget_.stats;}
    // Actual encoded main-opaque MACRO-authored model members by logical
    // Base/Macro1/2/3 tier; not visibility, pixel coverage or GPU completion.
    const std::array<uint64_t,4>& macroDetailDraws()const noexcept{return macroDetailDraws_;}
    // First admission refusal per main-pass pipeline request for authored MACRO materials.
    const std::map<std::string,uint64_t>& macroRefusals()const noexcept{return macroRefusals_;}
    const std::array<uint64_t,4>& macroWindDetailDraws()const noexcept{return macroWindDetailDraws_;}
    const std::array<uint64_t,4>& macroThinDetailDraws()const noexcept{return macroThinDetailDraws_;}
    // Optional per-material counters for the inspected model, using the same
    // encoded draw events as the aggregate counters. No per-draw allocation.
    void inspectMacroMaterials(const Model& model){
        macroInspectedModel_=&model;
        macroInspectedTiers_.assign(model.materials.size(),{});
    }
    const auto& inspectedMacroTiers()const noexcept{return macroInspectedTiers_;}
    const std::array<uint64_t,4>& macroGranularDetailDraws()const noexcept{return macroGranularDetailDraws_;}
    uint64_t macroSlabDraws()const noexcept{return macroSlabDraws_;}
    uint32_t macroOpaqueReplayBlockers()const noexcept{return macroSelectedCommands_.blockers();}
#if !defined(NDEBUG) || defined(AIVERSE_MARKUP_RELEASE)
    // One primary-view request, after beginScene and before render. World
    // identity is supplied by the host; local session epoch qualifies it.
    void requestMarkupOpaqueCapture(std::uint64_t epoch,std::uint64_t world,int w,int h) {
        markupOpaqueRequest_={epoch,world,w,h,markup::PixelOwnerDomain::RuntimeEcs};markupOpaqueResult_.reset();
    }
    void requestMarkupAuthoredCapture(std::uint64_t epoch,int w,int h) {
        markupOpaqueRequest_={epoch,epoch,w,h,markup::PixelOwnerDomain::AuthoredScene};markupOpaqueResult_.reset();
    }
    markup::OpaqueMetadataReadback::Ptr takeMarkupOpaqueCapture() {
        return std::exchange(markupOpaqueResult_,{});
    }
    // Optional read-only capture of an already encoded primary reactive mask.
    void requestMarkupReactiveCapture(markup::FrameKey frame) {
        markupReactiveRequest_=frame;markupReactiveResult_.reset();
    }
    std::shared_ptr<markup::ReactiveCoverage> takeMarkupReactiveCapture() {
        return std::exchange(markupReactiveResult_,{});
    }
#endif
    int sceneWidth() const { return sceneW_; }
    int sceneHeight() const { return sceneH_; }
    uint32_t drawCalls() const { return drawCalls_; }
    // Studio Scene diagnostic: true colours each main-pass GPU draw submission.
    // One instanced batch is one colour. This does not change gameplay or simulation.
    void setDrawCallDebug(bool enabled) { drawCallDebug_ = enabled; }
    bool drawCallDebug() const { return drawCallDebug_; }
    // Scene-only visualization. 0: shaded, 1: draw calls, 2..9: GPU material/geometry views,
    // 10 (kStudioDebugLodLevels): each model drawn in the colour of its selected LOD level
    // (lodDebugColor; dithered LOD transitions show both colours), simply lit from the camera.
    static constexpr int kStudioDebugLodLevels = 10;
    static constexpr int kStudioDebugModeCount = 11;
    void setStudioDebugMode(int mode) { studioDebugMode_ = mode; drawCallDebug_ = mode == 1; }
    // Shared LOD palette (linear RGB): 0 green, 1 yellow, 2 orange, 3 red, 4+ magenta;
    // fractional levels blend neighbours; negative (no LOD chain) grey. LOD-levels view and legends.
    static float3 lodDebugColor(float level);
    int studioDebugMode() const { return studioDebugMode_; }
    void setModelCullingEnabled(bool on) { modelCullingEnabled_ = on; }
    void setModelInstancingEnabled(bool on) { modelInstancingEnabled_ = on; }
    void setModelMultiDrawEnabled(bool on) { cpuBatches_.modelMultiDrawEnabled_ = on; }
    // Diagnostic-only CPU MDI compatible-run cap; 0 means current renderer
    // instance limit. Does not resize shader uniform arrays or change pipes.
    // Never exposed as a production batching quality setting.
    void setDiagnosticCpuMdiGroupCap(uint32_t cap) {
        cpuBatches_.diagnosticCpuMdiGroupCap_ = cap == 0 ? 0 : std::clamp(cap, 16u, 256u);
    }
    // Diagnostic only: control which *model* phases emit GPU draws while
    // retaining both render encoders, other scene draws and pass clears.
    // Bit 0 = shadow models, bit 1 = main opaque models. Defaults to both.
    // Do not expose this as a quality setting or use it for production frames.
    void setDiagnosticModelPassMask(uint8_t mask) { diagnosticModelPassMask_ = mask & 3u; }
    using StaticCrossModelBatchMode = CpuModelBatches::StaticCrossModelBatchMode;
    void setStaticCrossModelBatchMode(StaticCrossModelBatchMode mode) {
        cpuBatches_.staticCrossModelBatchMode_ = mode;
    }
    StaticCrossModelBatchMode staticCrossModelBatchMode() const {
        return cpuBatches_.staticCrossModelBatchMode_;
    }
    bool staticCrossModelBatchesEnabled() const {
        return cpuBatches_.staticCrossModelBatchesEnabled_;
    }
    using CpuMdiPolicyMode = CpuModelBatches::CpuMdiPolicyMode;
    void setCpuMdiAdaptiveMode(CpuMdiPolicyMode mode) { cpuBatches_.cpuMdiAdaptiveMode_ = mode; }
    void setMdiLayoutCacheMode(CpuMdiPolicyMode mode) { cpuBatches_.mdiLayoutCacheMode_ = mode; }
    void setMdiGeometrySortMode(CpuMdiPolicyMode mode) { cpuBatches_.mdiGeometrySortMode_ = mode; }
    CpuMdiPolicyMode cpuMdiAdaptiveMode() const { return cpuBatches_.cpuMdiAdaptiveMode_; }
    CpuMdiPolicyMode mdiLayoutCacheMode() const { return cpuBatches_.mdiLayoutCacheMode_; }
    CpuMdiPolicyMode mdiGeometrySortMode() const { return cpuBatches_.mdiGeometrySortMode_; }
    bool mdiLayoutCacheEnabled() const { return cpuBatches_.mdiLayoutCacheEnabled_; }
    bool mdiGeometrySortRequested() const { return cpuBatches_.mdiGeometrySortRequested_; }
    // 0 means follow AIVERSE_CPU_MDI_MAX_US_PER_COMMAND, otherwise accept
    // the same conservative [1,1000] microseconds-per-command range.
    // This is an admission-policy budget, NOT a GPU timing guarantee.
    void setCpuMdiAdaptiveBudgetOverrideUs(double us) {
        if (us == 0.0 || (us >= 1.0 && us <= 1000.0))
            cpuBatches_.cpuMdiAdaptiveBudgetOverrideUs_ = us;
    }
    double cpuMdiAdaptiveBudgetOverrideUs() const {
        return cpuBatches_.cpuMdiAdaptiveBudgetOverrideUs_;
    }
    // Reusable game-independent context namespace: two independent camera
    // hosts may share a GPU geometry page yet have different CPU costs.
    // Zero preserves legacy behavior. Used only in the per-page adaptive
    // feedback key; never in a shader or actual draw command.
    void setCpuMdiAdaptiveScope(uint64_t scope) { cpuBatches_.cpuMdiAdaptiveScope_ = scope; }
    uint64_t cpuMdiAdaptiveScope() const { return cpuBatches_.cpuMdiAdaptiveScope_; }
    using CpuMdiPolicyOverrides = CpuModelBatches::CpuMdiPolicyOverrides;
    CpuMdiPolicyOverrides cpuMdiPolicyOverrides() const {
        return {cpuBatches_.staticCrossModelBatchMode_, cpuBatches_.cpuMdiAdaptiveMode_,
            cpuBatches_.mdiLayoutCacheMode_, cpuBatches_.mdiGeometrySortMode_,
            cpuBatches_.cpuMdiAdaptiveBudgetOverrideUs_, cpuBatches_.cpuMdiAdaptiveScope_};
    }
    void setCpuMdiPolicyOverrides(const CpuMdiPolicyOverrides& value) {
        setStaticCrossModelBatchMode(value.crossModel);
        setCpuMdiAdaptiveMode(value.adaptive);
        setMdiLayoutCacheMode(value.layoutCache);
        setMdiGeometrySortMode(value.geometrySort);
        setCpuMdiAdaptiveBudgetOverrideUs(value.adaptiveBudgetUs);
        setCpuMdiAdaptiveScope(value.adaptiveScope);
    }
    // Scoped policy override for any native render host (game-module/editor/etc).
    // Snapshot only CPU batching configuration, not transient GPU/scene state.
    // Nested scopes restore in LIFO order, including on an exception or an
    // early return. The host must not outlive the referenced Renderer3D.
    class ScopedCpuMdiPolicyOverride {
    public:
        ScopedCpuMdiPolicyOverride(Renderer3D& renderer,
                                   const CpuMdiPolicyOverrides& overrides)
            : renderer_(renderer), saved_(renderer.cpuMdiPolicyOverrides()) {
            renderer_.setCpuMdiPolicyOverrides(overrides);
        }
        ~ScopedCpuMdiPolicyOverride() {
            renderer_.setCpuMdiPolicyOverrides(saved_);
        }
        ScopedCpuMdiPolicyOverride(const ScopedCpuMdiPolicyOverride&) = delete;
        ScopedCpuMdiPolicyOverride& operator=(const ScopedCpuMdiPolicyOverride&) = delete;
        ScopedCpuMdiPolicyOverride(ScopedCpuMdiPolicyOverride&&) = delete;
        ScopedCpuMdiPolicyOverride& operator=(ScopedCpuMdiPolicyOverride&&) = delete;
    private:
        Renderer3D& renderer_;
        CpuMdiPolicyOverrides saved_;
    };
    // Independently control GPU-authored draws for 3-way Scene benchmarking.
    // Native disables and explicit environment opt-outs override Metal auto selection.
    // Requires the Metal GPU-authored static opaque draw path.
    void setGpuTwoPassOcclusionEnabled(bool on) { gpuDraws_.gpuHiZEnabled_=on; }
    uint32_t gpuOcclusionRetestSlots() const { return gpuDraws_.gpuHiZRetests_; }
    GpuTwoPassOcclusion::Debug gpuOcclusionDebug() const { return gpuDraws_.gpuHiZ_.debug(); }
    void setGpuAuthoredDrawEnabled(bool on) { gpuDraws_.gpuAuthoredDrawEnabled_ = on; }
    bool modelMultiDrawSupported() const { return dev_ && dev_->supportsMultiDrawIndirect(); }
    const ModelRenderStats& modelStats() const { return modelStats_; }
    const AutoCpuBatchPolicy& autoCpuBatchStats() const { return cpuBatches_.autoCpuBatch_; }
    static constexpr auto kCpuMdiRollingWindow = CpuModelBatches::kCpuMdiRollingWindow;
    static constexpr auto kCpuMdiSpikeMinSamples = CpuModelBatches::kCpuMdiSpikeMinSamples;
    static constexpr auto kCpuMdiSpikeMinP95Ms = CpuModelBatches::kCpuMdiSpikeMinP95Ms;
    static constexpr auto kCpuMdiSpikeMinExcessMs = CpuModelBatches::kCpuMdiSpikeMinExcessMs;
    static constexpr auto kCpuMdiSpikeP95ToMeanRatio = CpuModelBatches::kCpuMdiSpikeP95ToMeanRatio;
    static constexpr auto kCpuMdiSustainedMinMedianMs = CpuModelBatches::kCpuMdiSustainedMinMedianMs;
    static constexpr auto kCpuMdiSustainedMinMeanShare = CpuModelBatches::kCpuMdiSustainedMinMeanShare;
    using CpuMdiRollingSummary = CpuModelBatches::CpuMdiRollingSummary;
    CpuMdiRollingSummary cpuMdiRollingSummary(size_t phase) const { return cpuBatches_.rollingSummary(phase); }
    // Read-only history reset for a new world/scene. Does not touch any
    // cached geometry, render commands, in-flight resources or profiling.
    void clearCpuMdiRollingHistory() { cpuBatches_.cpuMdiRolling_ = {}; }
    using IndirectLayoutCacheStats = CpuModelBatches::IndirectLayoutCacheStats;
    // Retained CPU layout storage only; does not include GPU command buffers.
    IndirectLayoutCacheStats indirectLayoutCacheStats() const { return cpuBatches_.layoutCacheStats(); }
    // Backend-observed CPU memcpy/memcmp and snapshot/version allocation
    // counts for our own dynamic indirect buffer, cumulative since creation.
    // Unsupported backends or an as-yet-uncreated buffer return unavailable.
    gfx::BufferUpdateStats indirectBufferUpdateStats() const {
        return dev_ && cpuBatches_.indirectCommands_.valid()
            ? dev_->bufferUpdateStats(cpuBatches_.indirectCommands_) : gfx::BufferUpdateStats{};
    }
    // 0 = sun shadow, 1 = opaque main view; CPU time only, no GPU timestamps.
    const std::array<CpuMdiAdaptiveFeedback, 2>& cpuMdiAdaptiveFeedback() const {
        return cpuBatches_.cpuMdiAdaptive_;
    }
    bool cpuMdiAdaptiveEnabled() const { return cpuBatches_.cpuMdiAdaptiveEnabled_; }
    double cpuMdiAdaptiveBudgetUs() const { return cpuBatches_.cpuMdiAdaptiveBudgetUs_; }
    using CpuMdiPageStats = CpuModelBatches::CpuMdiPageStats;
    CpuMdiPageStats cpuMdiPageStats() const { return cpuBatches_.pageStats(); }
    struct RenderProfile {
        double submitMs=0,occlusionMs=0;
        std::array<double,5> selectMs{},sortMs{},drawMs{};
        std::array<uint32_t,5> draws{},instances{},triangles{};
        // One current-camera colour view only (opaque + blended).
        // Excludes shadow/reflection, extra capture of opaque, outlines and
        // depth-only passes. Drawn instances count multiplicatively.
        // Custom renderers (terrain, sprites etc.) are not accounted for.
        uint64_t cameraModelTriangles=0;
        uint64_t cameraMeshTriangles=0;
        uint64_t cameraOverlayTriangles=0;
        uint32_t cachedModels=0,lodNodes=0,lodTransitionNodes=0;
    };
    void setProfiling(bool enabled) { profiling_=enabled; }
    const RenderProfile& profile() const { return profile_; }
    // Set before rendering; zero chooses the backend limit (28 with 4 KB uniforms / 256 Metal).
    void setInstanceLimit(uint32_t limit);
    uint32_t instanceLimit() const { return instanceLimit_; }
    using LodDebugSample = ModelLodSettings::LodDebugSample;
    void setLodDebugTarget(uint64_t id) { modelLod_.lodDebugTarget_ = id; }
    using ModelLodReportEntry = ModelLodSettings::ModelLodReportEntry;
    void setModelLodReportEnabled(bool enabled) { modelLod_.modelLodReportEnabled_ = enabled; if (!enabled) modelLod_.modelLodReport_.clear(); }
    bool modelLodReportEnabled() const { return modelLod_.modelLodReportEnabled_; }
    const std::vector<ModelLodReportEntry>& modelLodReport() const { return modelLod_.modelLodReport_; }
    void setLodDiagnosticsEnabled(bool enabled) { modelLod_.lodDiagnosticsEnabled_ = enabled; }
    const LodDebugSample& lodDebugSample() const { return modelLod_.lodDebugSample_; }
    void setModelLodEnabled(bool enabled) { modelLod_.modelLodEnabled_=enabled; }
    // Per-view LOD0 triangle allowance for ordinary independent-shadow rigid
    // chains. Zero preserves authored selection. Shadows use at most LOD1.
    // Opt-in foliage depth prepass (see depthPrepassEnabled_). Changes no image, only overdraw cost.
    void setFoliageDepthPrepass(bool on) { depthPrepassEnabled_ = on; }
    bool foliageDepthPrepass() const { return depthPrepassEnabled_; }
    void setRigidHeroTriangleBudget(uint64_t triangles, float radiusMetres=0) {
        modelLod_.rigidHeroTriangleBudget_ = triangles;
        modelLod_.rigidHeroRadius_ = std::isfinite(radiusMetres) ? std::max(radiusMetres, 0.f) : 0.f;
    }
    bool modelLodEnabled() const { return modelLod_.modelLodEnabled_; }
    // Relative screen-size band around each threshold; 0 restores instant switches.
    void setModelLodFadeWidth(float width) { modelLod_.modelLodFadeWidth_=std::clamp(width,0.0f,0.49f); }
    // Multiplier on the projected size used for LOD selection: <1 switches to
    // coarser authored/generated levels sooner (all passes). 1 = unchanged.
    void setModelLodScale(float scale) { if(std::isfinite(scale)) modelLod_.modelLodScale_=std::clamp(scale,0.05f,4.0f); }
    float modelLodScale() const { return modelLod_.modelLodScale_; }
    // Extra multiplier for the sun shadow pass only (shadows rarely need the
    // camera's detail). 1 = unchanged.
    void setShadowLodScale(float scale) { if(std::isfinite(scale)) modelLod_.shadowLodScale_=std::clamp(scale,0.05f,4.0f); }
    float shadowLodScale() const { return modelLod_.shadowLodScale_; }
    // Planar water reflection: skip rigid model parts smaller than this many
    // projected pixels in the mirrored view. 0 = draw everything.
    void setReflectionCullPixels(float px) { modelLod_.reflectionCullPixels_=std::isfinite(px)?std::clamp(px,0.f,4096.f):0.f; }
    float reflectionCullPixels() const { return modelLod_.reflectionCullPixels_; }
    // Planar mirrors (PlanarMirror.h, Renderer3DMirror.cpp): persistent scene data, any game.
    // Each frame the most visible mirror gets one extra scene pass at its resolutionScale.
    void setPlanarMirrors(std::vector<PlanarMirror> mirrors) { mirrors_.planarMirrors_=std::move(mirrors); }
    const std::vector<PlanarMirror>& planarMirrors() const { return mirrors_.planarMirrors_; }
    const PlanarMirrorStats& planarMirrorStats() const { return mirrors_.mirrorStats_; }
    // Local reflection probes (ReflectionProbes.h, Renderer3DProbes.cpp): persistent scene data, any
    // game (map / recipe "reflectionProbes"). Invalid probes are dropped and reported in
    // reflectionProbeStats().error. Baking runs inside render(), before the sun shadow pass, a few
    // frames after the probes are set (so light maps and streamed models are in place):
    // six cube faces per probe from its position, prefiltered into the shared GGX atlas.
    // Glossy models inside a probe box then reflect the box-projected probe instead of the
    // global environment / sky hemisphere when SSR misses.
    void setReflectionProbes(std::vector<ReflectionProbe> probes) { probes_.set(*this, std::move(probes)); }
    const std::vector<ReflectionProbe>& reflectionProbes() const { return probes_.reflectionProbes_; }
    // Re-capture every probe (time of day changed, lights switched, scene edited). Not per frame.
    void rebakeReflectionProbes(int delayFrames = 1) { probes_.rebake(delayFrames); }
    void setReflectionProbesEnabled(bool on) { probes_.reflectionProbesEnabled_ = on; }
    bool reflectionProbesEnabled() const { return probes_.reflectionProbesEnabled_; }
    // Probes baked per frame (0 = all pending at once). 1 spreads a rebake over several frames.
    void setReflectionProbeBakeBudget(int perFrame) { probes_.probeBakeBudget_ = std::clamp(perFrame, 0, reflection_probe::kMaxProbes); }
    // true: only models drawn with kDrawStatic are captured (characters, props in motion skipped).
    // Skinned / morphing models are never captured.
    void setReflectionProbeStaticOnly(bool on) { probes_.probeStaticOnly_ = on; }
    const ReflectionProbeStats& reflectionProbeStats() const { return probes_.probeStats_; }
    float modelLodFadeWidth() const { return modelLod_.modelLodFadeWidth_; }

    // Native renderer hosts may choose different instancing/indirect/LOD
    // settings per view. Save the configured state, not resolved GPU commands.
    struct ModelRenderPolicyOverrides {
        bool instancing = true;
        bool multiDraw = true;
        bool gpuAuthored = true;
        bool culling = true;
        bool lod = true;
        float lodFadeWidth = 0.15f;
    };
    ModelRenderPolicyOverrides modelRenderPolicyOverrides() const {
        return {modelInstancingEnabled_, cpuBatches_.modelMultiDrawEnabled_,
                gpuDraws_.gpuAuthoredDrawEnabled_, modelCullingEnabled_,
                modelLod_.modelLodEnabled_, modelLod_.modelLodFadeWidth_};
    }
    void setModelRenderPolicyOverrides(const ModelRenderPolicyOverrides& value) {
        setModelInstancingEnabled(value.instancing);
        setModelMultiDrawEnabled(value.multiDraw);
        setGpuAuthoredDrawEnabled(value.gpuAuthored);
        setModelCullingEnabled(value.culling);
        setModelLodEnabled(value.lod);
        setModelLodFadeWidth(value.lodFadeWidth);
    }
    // Restores the original model batching and culling/LOD settings on
    // any exit, even when the view's benchmark changes them mid-scope.
    // This does not restore instanceLimit (shader-pipeline setting), caches
    // or diagnostics; the referenced renderer must outlive the guard.
    class ScopedModelRenderPolicyOverride {
    public:
        explicit ScopedModelRenderPolicyOverride(Renderer3D& renderer)
            : renderer_(renderer), saved_(renderer.modelRenderPolicyOverrides()) {}
        ScopedModelRenderPolicyOverride(
            Renderer3D& renderer, const ModelRenderPolicyOverrides& overridePolicy)
            : ScopedModelRenderPolicyOverride(renderer) {
            renderer_.setModelRenderPolicyOverrides(overridePolicy);
        }
        ~ScopedModelRenderPolicyOverride() {
            renderer_.setModelRenderPolicyOverrides(saved_);
        }
        ScopedModelRenderPolicyOverride(const ScopedModelRenderPolicyOverride&) = delete;
        ScopedModelRenderPolicyOverride& operator=(const ScopedModelRenderPolicyOverride&) = delete;
        ScopedModelRenderPolicyOverride(ScopedModelRenderPolicyOverride&&) = delete;
        ScopedModelRenderPolicyOverride& operator=(ScopedModelRenderPolicyOverride&&) = delete;
    private:
        Renderer3D& renderer_;
        ModelRenderPolicyOverrides saved_;
    };

    // Baked global illumination (agent-lightbake): lightmaps for static models (matched by model path,
    // node and world transform), light probes for everything else, mixed with the realtime sun by the
    // set's mode (indirect / shadowmask / subtractive). Null = realtime only. The set must outlive its use.
    void setBakedLighting(const BakedLighting* b) { bakedGi_.baked_ = b; }
    const BakedLighting* bakedLighting() const { return bakedGi_.baked_; }
    void setBakedQuality(BakedQuality q) { bakedGi_.setQuality(*this, q); }
    BakedQuality bakedQuality() const { return bakedGi_.bakedQuality_; }
    static BakedQuality defaultBakedQualityFor(const gfx::Device& dev, bool mobile);
    bool bakedActive() const { return bakedGi_.baked_ && bakedGi_.bakedQuality_ != BakedQuality::Off; }
    // model primitives of the last scene that took a lightmap / the probes (diagnostics, lightbake_status)
    uint32_t bakedLightmapped() const { return bakedGi_.bakedLightmapped_; }
    uint32_t bakedProbed() const { return bakedGi_.bakedProbed_; }
    // Light baker capture: every drawModel with kDrawStatic is reported (world matrix per node) until reset.
    using ModelCapture = std::function<void(const ModelDraw& d, const std::vector<mat4>& nodeWorld)>;
    void setModelCapture(ModelCapture fn) { capture_ = std::move(fn); }
    // Synchronous tap for finalized models, animations and attachments.
    // Copy borrowed pointers before drawModel returns; not light-baker capture.
    using ModelPacketTap = std::function<void(const ModelDraw&)>;
    void setModelPacketTap(ModelPacketTap tap) { modelPacketTap_=std::move(tap); }
    ModelPacketTap exchangeModelPacketTap(ModelPacketTap tap){return std::exchange(modelPacketTap_,std::move(tap));}
    // Optional synchronous capture of mesh/line/triangle commands.
    // No callbacks retained by the renderer across frames; client removes it.
    using GeometryPacketTap=std::function<void(const CameraGeometryCommand&)>;
    void setGeometryPacketTap(GeometryPacketTap tap) {
        geometryPacketTap_=std::move(tap);
    }
    // Inside a custom lit draw (terrain): bind the terrain lightmap for AIVERSE_*_BAKED_TERRAIN (BakedShaders.h):
    // uniform block `uniformSlot`, RGBM page at `lightmapSlot`, shadow mask at `maskSlot` (placeholders when none).
    void bindBakedTerrain(int uniformSlot, int lightmapSlot, int maskSlot) { bakedGi_.bindTerrain(*this, uniformSlot, lightmapSlot, maskSlot); }

private:
    wind::SceneWind sceneWind_{};
    wind::WindDebugView windDebugView_ = wind::WindDebugView::Off;
    struct WindDebugMaterials { const Model* model=nullptr; uint64_t revision = 0; size_t count = 0; std::vector<Material> materials; };
    std::unordered_map<const void*, WindDebugMaterials> windDebugMaterials_;
    bool applyWindRig(const ModelDraw& d,bool captureVsm);
    using DrawItem = renderer3d_detail::DrawItem;
    using ModelItem = renderer3d_detail::ModelItem;
    // Only the explicit checked MACRO route keeps a bounded per-view
    // snapshot of the actual selected direct primitive. No new GPU mesh.
    struct CheckedModelMacroItem {
        uint32_t slot=0;
        uint8_t mode=0,seen=0;
        ModelItem selected{};
        Material material{};
        uint64_t geometryRevision=0,materialRevision=0;
        gfx::BufferHandle vb{},ib{};
        uint32_t gpuFirstIndex=0,gpuBaseVertex=0;
        std::array<gfx::TextureHandle,6> textures{};
        std::shared_ptr<const UploadedMacroHeightGeneration> height;
        macro::AnalyticGpuParams params{};
    };
    static bool modelMacroReceiverCandidate(const ModelItem&)noexcept;
    bool checkedModelMacroItemCurrent(const CheckedModelMacroItem&)const;
    bool checkedModelMacroViewCurrent()const;
    bool checkedModelMacroReceiversComplete()const noexcept;
    bool encodeCheckedModelMacroReceivers();
    void initModels();
    void shutdownModels();
    void retireRenderTargets(gfx::TextureHandle color,
                             gfx::TextureHandle depth={});
    bool macroSlabCandidate(const ModelItem& item)const;
    void noteMacroTileDemand(const ModelItem& item,int phase,uint8_t appliedMacro,bool gpuSelection=false,
                            bool surfaceGraph=false);
    void recordMacroSelectedModel(uint32_t sourceSlot,int phase,
            macro::SelectedOpaqueCommand command);
    bool canBindMacroTileModel(const macro::SelectedOpaqueCommand& command)const;
    bool canBindMacroTileCustom(const macro::SelectedOpaqueCommand& command)const;
    bool canBindMacroTileMesh(const macro::SelectedOpaqueCommand& command)const;
    bool bindMacroTileMesh(const macro::TileReplayContext& context,
                          const macro::SelectedOpaqueCommand& command);
    bool initMacroTileMeshPipelines();
    bool bindMeshDrawState(const DrawItem& item);
    void runMacroLocalTiles(const MacroOpaqueTileContext& context);
    void replayMacroTemporalReceivers(PostProcess& post,const gfx::PassDesc& mainPass,int w,int h);
    bool canSubmitStrataGpuPacket(const ModelItem& item,const GpuIndexedSelectionPacket& packet,int phase) const;
    uint32_t macroStrataRayBound(const ModelItem& item,const GpuIndexedSelectionPacket& packet)const;
    bool macroPortableReceiverCandidate(const ModelItem& item) const;
    bool makeMacroTemporalReceiverSource(const macro::SelectedOpaqueCommand& cmd,
            macro::TemporalReceiverSource& source,bool allowFrameLocal=false) const;
    // GPU ICB group index refers to the current frame's prepared token,
    // never to a CPU draw reconstructed from its source range.
    struct MacroReceiverBatch {
        uint32_t count=0; bool cpuMdi=false; bool gpuStrata=false;
        uint32_t gpuIcbGroup=UINT32_MAX;
    };
    bool macroBatchAnalyticEligible(const uint32_t* items,uint32_t count,int phase) const;
    uint8_t macroBatchScreenDetail(const uint32_t* items,uint32_t count,int phase) const;
    bool macroGpuIcbMaterialEligible(const ModelItem& item) const;
    bool canSubmitHomogeneousGpuIcbGroup(uint32_t group,std::span<const uint32_t> members,
            bool requireReceiverOwners)const;
    uint64_t macroIcbRayIndices(uint32_t group,std::span<const uint32_t> members)const;
    bool renderMacroReceiverMrt(const gfx::PassDesc& mainPass,int w,int h,
            std::span<const uint32_t> sorted,std::span<const MacroReceiverBatch> batches);
    uint64_t packModelIndirectCommands(const uint32_t* items,uint32_t count,
            std::vector<gfx::DrawIndexedIndirectCommand>& out) const;
    bool drawModelBatch(const uint32_t* items, uint32_t count, int phase,
                        bool submit = true, bool gpuInstances = false,
                        bool instancePalette = false,uint8_t* appliedMacro=nullptr,
                        const macro::TileModelUniforms* tileUniforms=nullptr,uint8_t tilePass=0,int forcedMacroMode=-1,
                        uint8_t* appliedScreenDetail=nullptr,
                        std::shared_ptr<const macro::SurfaceRayShaderSource> forcedSurfaceRay={},
                        uint32_t selectedRayIndexBound=0,macro::SelectedOpaqueCommand* boundGraph=nullptr,
                        macro::SurfaceRayBatchReceipt* batchGraph=nullptr,bool checkedMacro=false,
                        bool checkedStrataIcb=false);
    void packModelInstance(const ModelItem& item, int phase,
                           const float4& callColour, float* destination,
                           uint32_t instanceMaterial = 0) const;
    bool drawModelIndirectBatch(const uint32_t* items, uint32_t count, int phase,
                                bool instancePalette = false);
    bool prepareStrataMetalIcbProbe();
    bool submitStrataMetalIcbProbe(uint32_t item,int phase);
    bool strataMetalIcbItemEligible(uint32_t item,const strata::StrataMetalRendererRequest& request)const;
    strata::StrataMetalRendererRequest* findStrataMetalIcbRequest(uint32_t item)const;
    void renderModels(int phase);   // 0 shadow, 1 opaque, 2 blended, 3 outlines, 4 depth of transparent objects
    // Stage16.4c: compute for auxiliary cameras ONLY outside the active
    // render pass; no duplicate graphics submission or CPU GPU wait.
    void prepareStrataAuxiliaryGpuPackets(GpuIndexedPass pass,
                                          const mat4& projection,
                                          int width,int height);
    // Main-view passes scheduled by render(). MainViewFrame (private header Renderer3DMainView.h) carries the
    // per-frame target, size and opaque mesh encoder state between them.
    struct MainViewFrame;
    void renderMainOpaque(MainViewFrame& frame);                                          // Renderer3DMainOpaque.cpp
    void drawMainMeshItem(MainViewFrame& frame, const DrawItem& item, uint32_t mergedIndexCount);   // same file
    void renderTransparentMeshes(MainViewFrame& frame);                                   // Renderer3DTransparent.cpp
    void renderOverlays(const gfx::PassDesc& mainPass, int sw, int sh, bool rtPublished);
    // MACRO opaque finalize of render() (Renderer3DOpaqueReplay.cpp): temporal proof / receiver replay, local tiles.
    void finishMacroTemporalOpaque(const gfx::PassDesc& mainPass, int sw, int sh,
                                   bool rigidInventory, bool receiverInventory, bool macroCommandsComplete);
    void renderMacroOpaqueTiles(const gfx::PassDesc& mainPass, int sw, int sh, bool macroCommandsComplete);

    void renderReflection();        // water planar reflection (Renderer3DReflect.cpp, lighting agent)
    void renderSpotShadow();        // depth of the casters seen from the main spot light (same file)
    bool reflectionProbesBound() const { return (probes_.reflectionProbesEnabled_ && probes_.probeAtlas_.valid() && probes_.probeStats_.baked > 0) || pipelines_.warmProbeVariant_; }
    // GeometryScene alone can separate one complete original caster
    // source from its camera-selected portable raster submissions.
    friend class GeometryScene;
    friend class ModelMaterialGroups;
    friend class ModelLodSettings;
    friend class ModelSubmissionLog;
    friend class PersistentSceneStaging;
    friend class StaticModelCaches;
    friend class CpuModelBatches;
    friend class GpuModelDraws;
    friend class ModelPipelineCache;
    friend class BakedLightingBinding;
    friend class VirtualTextureFeedback;
    friend class VirtualShadowPass;
    friend class SunShadowMapPass;
    friend class SceneCapturePass;
    friend class SurfaceOutputPass;
    friend class OpaqueAoGeometry;
    friend class RayTracingPass;
    friend class ObjectMotionPass;
    friend class NereidWaterPass;
    friend class SelectionOutlinePass;
    friend class SkyDomePass;
    friend class ReflectionProbePass;
    friend class PlanarMirrorPass;
    friend class ::aiverse::game::TerrainRenderer;
    friend class ::aiverse::game::GameGroundFx;
    friend class ::aiverse::game::GameOverlays;
    friend class ::aiverse::game::GamePaintLayers;
    bool addSunVsmGroundMesh(const SunVsmCasterDraw&);
    void drawSunVsmGroundRock(const Mesh&);
    friend class ::aiverse::roads::RoadView;
    // Only the audited road owner may register its conventional colour-only overlay.
    bool queueSunVsmRoadOverlay(CustomDraw fn);
    bool queueSunVsmGroundOverlay(CustomDraw fn);
    // Audited GameOverlays / GamePaintLayers: blended colour only, no depth writes.
    void queueSunVsmGameplayOverlay(CustomDraw fn);
    // Restricted lane: only the native terrain owner can mark its exact
    // prepared draw after successful all-chunk submission.
    bool queueSunVsmTerrainOpaque(CustomDraw fn);
    bool hasUnqualifiedSunVsmOpaque()const;
    void drawModelImpl(const ModelDraw& d,bool captureVsm);
    const SunShadowReceiverFeedback* sunVsmStreamingFeedback()const;
    void discardSceneCpuSubmission() noexcept;
    void detachSceneCpuReplayReferences() noexcept;
    void closeSunVsmColour()noexcept{virtualShadows_.sunVsmColourPass_=false;}
    // Sun caster culling: the main map or, when active, the far cascade sees the box.
    bool sunCasterVisible(const mat4& world, float3 mn, float3 mx) const;
    void uploadFrameUniforms(bool forShadow,CustomSunFrame* snapshot=nullptr);

    void checkGpuDevice(const gfx::Device& dev) const {
        if(gpuDeviceLease_.device() && !gpuDeviceLease_.validFor(dev))
            throw std::logic_error("Renderer3D GPU device generation expired");
    }
    RenderDeviceLifetime::Lease gpuDeviceLease_;
    std::unique_ptr<GpuProgramRetirement> programRetirement_;
    // One render-target owner is shared with LightSystem. It must outlive
    // the light, trace and selection GPU resource owners.
    std::unique_ptr<OffscreenTargetRetirement> targetRetirement_;
    uint64_t unleasedTargetOrphans_=0,unleasedTargetIdleFailures_=0;
    gfx::Device* dev_ = nullptr;
    gfx::ShaderHandle litShader_, shadowShader_, colorShader_;
    NereidWaterPass water_;   // Renderer3DWater.h
    using RippleCullSlot = NereidWaterPass::RippleCullSlot;
    using RippleFeedbackPending = NereidWaterPass::RippleFeedbackPending;
    using RippleSelectionSlot = NereidWaterPass::RippleSelectionSlot;
    std::array<gfx::ShaderHandle,3> macroTileMeshShaders_{};
    std::array<gfx::PipelineHandle,3> macroTileMeshPipes_{};
    bool macroTileMeshAttempted_=false;
    gfx::PipelineHandle litPipe_, litBlendPipe_, shadowPipe_, linePipe_, triPipe_;
    gfx::BufferHandle lineVB_, triVB_;
    SunShadowMapPass sunShadow_;   // Renderer3DSunShadow.h
    SelectionOutlinePass selectionOutline_;   // Renderer3DSelection.h
    SkyDomePass skyDome_;   // Renderer3DSkyDome.h
    // Depth-only replay of heavy opaque foliage (two-sided / subsurface) before the colour
    // models, so their expensive shading runs about once per pixel under heavy overdraw.
    // Off by default; a scene opts in (modelOptimization.depthPrepass); AIVERSE_DEPTH_PREPASS=0|1
    // overrides. depthPrepass_ is true only while the depth-only replay is being recorded.
    bool depthPrepassEnabled_ = false;
    bool depthPrepass_ = false;
    VirtualShadowPass virtualShadows_;   // Renderer3DVirtualShadows.h
    std::vector<DrawItem> items_;
    std::deque<Mesh> meshSnapshots_;
    std::vector<ColorVertex> lines_, tris_;
    bool lumaMaterialCapture_=false,lumaSurfaceCapture_=false;
    std::vector<std::pair<float3,float3>> receiverBoxes_;   // PostProcess::receiverBounds this frame
    ModelPipelineCache pipelines_;   // Renderer3DPipelines.h
    SurfaceOutputPass surfaces_;   // Renderer3DSurfaces.h
    using AoReplayBatch = SurfaceOutputPass::AoReplayBatch;
    using AoMotionDeformedPose = SurfaceOutputPass::AoMotionDeformedPose;
    using AoMotionRigidPose = SurfaceOutputPass::AoMotionRigidPose;
    using AoMotionKey = SurfaceOutputPass::AoMotionKey;
    using AoMotionView = SurfaceOutputPass::AoMotionView;
    std::vector<CustomDraw> customMaterialReceiver_,customSurfaceReceiver_;
    std::vector<CustomAoReplay> customAoReplays_;
    size_t customAoCertifiedOpaque_{};
    bool customAoReplayFailed_{};
    struct CustomOpaqueItem {
        CustomDraw ordinary;
        ReplayableCustomOpaqueDraw selected;
        ReplayableCustomOpaqueBind bind;
        bool sunVsmTerrain=false;
    };
    std::vector<CustomDraw> custom_, customShadow_;
    size_t sunVsmRoadOverlayCount_=0,sunVsmGroundOverlayCount_=0,sunVsmGameplayOverlayCount_=0;
    std::vector<CheckedCustomDepthDraw> customSpotShadow_;
    std::vector<CheckedCustomColourDraw> customPlanarMirror_;
    CustomAuxiliaryStats customAuxiliaryStats_{};
    std::vector<CustomOpaqueItem> customOpaque_;
    StaticSurfaceHistoryFrame staticSurfaceFrame_;
    const PostProcess* staticSurfacePost_=nullptr; // borrowed only for this scene
    CheckedSurfaceReceiverFrame checkedReceiverFrame_;
    const PostProcess* checkedReceiverPost_=nullptr; // borrowed only for this scene
    CheckedSurfaceReceiverPlan checkedModelMacroPlan_{};
    std::vector<CheckedModelMacroItem> checkedModelMacroItems_;
    uint64_t checkedModelMacroFrame_=0,checkedModelMacroFence_=0;
    mat4 checkedModelMacroVP_{};
    float3 checkedModelMacroEye_{},checkedModelMacroToward_{};
    bool checkedModelMacroOrtho_=false;
    int checkedModelMacroQuality_=0;
    VirtualTextureFeedback feedback_;   // Renderer3DFeedback.h
    ModelVirtualTextureResolver modelVirtualTextureResolver_;
    Camera3D cam_;
    mat4 viewProj_;
    float3 camPos_;
    uint32_t drawCalls_ = 0;
    bool drawCallDebug_ = false;
    int studioDebugMode_ = 0;
    uint32_t debugMainDrawId_ = 0;
    static float4 drawCallDebugColor(uint32_t drawId);
    int sceneW_ = 0, sceneH_ = 0;
    uint64_t strataDiagnosticViewFrame_=0; // captured only by beginScene
    PostProcess* post_ = nullptr;      // set by render() when the hook is active, cleared by resolvePrisma()
    gfx::PassDesc postOut_;
    gfx::TextureHandle resolvedDepthSource_;
    SceneDepthConsumer sceneDepthConsumer_;
    SceneCapturePass sceneCapture_;   // Renderer3DTrace.h
    ReflectionProbePass probes_;   // Renderer3DProbes.h
    PlanarMirrorPass mirrors_;   // Renderer3DMirror.h
    bool planarMirrorPass_ = false;
    gfx::TextureHandle modelEnvironment_{};
    float modelEnvironmentRotation_=0.f,modelEnvironmentIntensity_=1.f;
    bool modelReflections_ = false; // opt-in opaque PBR SSR; High trace + HDR only
    bool hdrFrame_ = false;
    using SceneTarget = SceneCapturePass::SceneTarget;
    double graphEpoch_ = -1;
    float graphTime_ = 0;
    float presentationTime_ = -1;
    mat4 invViewProj_;
    float3 camFwd_;

    // models
    ModelRenderStats modelStats_;
    using CpuMdiRollingHistory = CpuModelBatches::CpuMdiRollingHistory;
    CpuModelBatches cpuBatches_;   // Renderer3DCpuBatches.h
    using IndirectLayoutItem = CpuModelBatches::IndirectLayoutItem;
    using IndirectLayoutEntry = CpuModelBatches::IndirectLayoutEntry;
    static constexpr auto kMaxMdiLayoutsPerPhase = CpuModelBatches::kMaxMdiLayoutsPerPhase;
    static constexpr auto kMaxMdiCachedItems = CpuModelBatches::kMaxMdiCachedItems;
    static constexpr auto kMdiLayoutIdleScenes = CpuModelBatches::kMdiLayoutIdleScenes;
    uint8_t diagnosticModelPassMask_ = 3u; // full output by default
    using CpuMdiPageEntry = CpuModelBatches::CpuMdiPageEntry;
    GpuModelDraws gpuDraws_;   // Renderer3DGpuDraws.h
    bool modelCullingEnabled_ = true, modelInstancingEnabled_ = true;
    bool auxiliaryModelPass_ = false;
    bool farShadowPass_ = false;   // renderFarSunShadow: skip casters smaller than a few far texels
    ModelLodSettings modelLod_;   // Renderer3DModelLod.h
    bool profiling_=false;
    RenderProfile profile_;
    uint32_t instanceLimit_=32;
    GeometryStats geometryStats_;
    GeometryOcclusion geometryOcclusion_;
    void prepareOcclusion();
    void drawGeometryBatch(const uint32_t* items, uint32_t count, int phase);
    bool geometryMainView_ = true;
    int geometryShadowSize_=0;
    std::string materialScheme_ = "default";
    MaterialQuality matQuality_ = MaterialQuality::High;
    std::vector<ModelItem> modelItems_;
    std::vector<std::shared_ptr<strata::StrataMetalRendererRequest>> strataMetalIcbRequests_;
    StrataPreviewStats strataPreviewStats_{};
    using StaticPacketEntry = StaticModelCaches::StaticPacketEntry;
    using StaticPacketNodeState = StaticModelCaches::StaticPacketNodeState;
    StaticModelCaches staticModels_;   // Renderer3DStaticModels.h
    using MaterialOwnerKey = StaticModelCaches::MaterialOwnerKey;
    using MaterialOwnerKeyHash = StaticModelCaches::MaterialOwnerKeyHash;
    using SharedMaterialEntry = StaticModelCaches::SharedMaterialEntry;
    using StaticCacheEntry = StaticModelCaches::StaticCacheEntry;
    using StaticEligibilityEntry = StaticModelCaches::StaticEligibilityEntry;
    using MotionDeformPose = ObjectMotionPass::MotionDeformPose;
    using MotionRigidPose = ObjectMotionPass::MotionRigidPose;
    using ObjectMotionHistory = ObjectMotionPass::ObjectMotionHistory;
    ObjectMotionPass motion_;   // Renderer3DMotion.h
    std::vector<DisplayDraw> displayDraws_;
    OpaqueAoGeometry aoGeometry_;   // Renderer3DAoGeometry.h
    RayTracingPass rayTracing_;   // Renderer3DRayTracing.h
    using RtRegisteredObject = RayTracingPass::RtRegisteredObject;
    ModelSubmissionLog submissions_;   // Renderer3DSubmissionLog.h
    macro::ScreenDemandCollector macroTileDemandCollector_;
    macro::SelectedOpaqueCommands macroSelectedCommands_;
#if !defined(NDEBUG) || defined(AIVERSE_MARKUP_RELEASE)
    struct MarkupOpaqueRequest {
        std::uint64_t epoch=0,world=0;
        int width=0,height=0;
        markup::PixelOwnerDomain domain=markup::PixelOwnerDomain::RuntimeEcs;
    } markupOpaqueRequest_;
    markup::OpaqueMetadataReadback::Ptr markupOpaqueResult_;
    markup::FrameKey markupReactiveRequest_{};
    std::shared_ptr<markup::ReactiveCoverage> markupReactiveResult_;
    void captureMarkupOpaque(const gfx::PassDesc& mainPass,int w,int h);
    bool bindMarkupOpaqueModel(const macro::SelectedOpaqueCommand& command,std::uint32_t token);
#endif
    MacroOpaqueTilePass macroOpaqueTilePass_;
    uint64_t macroOpaqueTileSampleBudget_=0;
    uint32_t macroOpaqueTileMaxJobs_=0;
    macro::ScreenTileOrder macroOpaqueTileOrder_=macro::ScreenTileOrder::Scanline;
    gfx::PixelFormat macroOpaqueTileSampleFormat_=gfx::PixelFormat::RGBA16F;
    bool macroLocalTilesRequested_=false;
    uint64_t macroTileActiveViewEpoch_=0;
    macro::TileScratchPool macroTileScratch_;
    macro::ReplayViewScheduler macroReplayViewScheduler_;
    MacroLocalTileStats macroLocalTileStats_{};
    bool macroAutoDetail_=false;
    const Model* macroInspectedModel_=nullptr;
    std::vector<std::array<uint64_t,4>> macroInspectedTiers_;
    std::map<std::string,uint64_t> macroRefusals_;
    std::array<uint64_t,4> macroDetailDraws_{},macroThinDetailDraws_{},macroGranularDetailDraws_{},macroWindDetailDraws_{};
    bool macroSlabCaptureReady_=false;
    uint64_t macroSlabDraws_=0;
    bool macroSurfaceRayEnabled_=false,macroSurfaceRayMainPass_=false,macroSurfaceRayAdaptive_=false;
    bool macroSurfaceRayTemporal_=false,macroSurfaceRayHistory_=false;
    uint32_t macroSurfaceRayWidth_=0,macroSurfaceRayHeight_=0;
    macro::SurfaceRayRasterBudget macroSurfaceRayBudget_;
    std::shared_ptr<macro::SurfaceRaySourceCache> macroSurfaceRaySources_;
    macro::TemporalStamp macroTemporalStamp_{},macroTemporalIdentityStamp_{};
    macro::RigidTemporalFrame macroRigidMotion_{};
    std::vector<macro::TemporalReceiverSource> macroReceiverSources_;
    macro::TemporalReceiverFrame macroReceiverFrame_{};
    // Armed only around the original main opaque renderModels invocation.
    const gfx::PassDesc* macroReceiverMrtPass_=nullptr;
    bool macroTemporalTracking_=false;
    bool macroPortableReplaySeen_=false; // always veto canonical fallback after local replay
    using MaterialStatePointer = ModelMaterialGroups::MaterialStatePointer;
    using MaterialStatePointerHash = ModelMaterialGroups::MaterialStatePointerHash;
    ModelMaterialGroups materialGroups_;   // Renderer3DMaterialGroups.h
    using GpuBatchPlanItem = GpuModelDraws::GpuBatchPlanItem;
    using GpuBatchPlan = GpuModelDraws::GpuBatchPlan;
    using GpuEncodedBatch = GpuModelDraws::GpuEncodedBatch;
    PersistentSceneStaging persistent_;   // Renderer3DPersistentScene.h
    using PersistentEntry = PersistentSceneStaging::PersistentEntry;
    std::vector<float> jointData_, morphData_, instData_;
    const ModelItem* lastItem_ = nullptr;   // state already bound (material, model textures, palette)
    std::vector<mat4> palette_;
    struct ParticleOwnerUniform {
        macro::AnalyticGpuParams surface;
        float4 scaleOffset, rotation;
    } particleOwner_;
    uint8_t particleOwnerMode_=0;
    gfx::TextureHandle particleOwnerHeight_, particleOwnerNormal_;
    std::vector<uint32_t> order_;
    std::vector<std::pair<uint32_t,uint32_t>> geometryRuns_;
    using ModelShaderKey = ModelPipelineCache::ModelShaderKey;
    using ShaderEntry = ModelPipelineCache::ShaderEntry;
    gfx::TextureHandle white_, black_, flatNormal_;
    // One-view borrowed atlas; beginScene drops it before the next view.
    // U6 (nine float4, GiDynamicShaders.h): per cascade origin+1/spacing,
    // dimensions+probe offset, ring(+cascade count in cascade 0).
    gfx::TextureHandle dynamicGiAtlas_{};
    std::array<float,36> dynamicGiUniforms_{};
    gfx::PipelineHandle currentPipe_;
    std::string modelError_;
    BakedLightingBinding bakedGi_;   // Renderer3DBaked.h
    ModelCapture capture_;
    ModelPacketTap modelPacketTap_;
    GeometryPacketTap geometryPacketTap_;
    bool suppressGeometryTap_=false;
    uint32_t visibilityMask_ = ~0u;
};

} // namespace aiverse::render
