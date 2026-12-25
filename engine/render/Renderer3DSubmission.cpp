#include "CompositeMesh.h"
#include "Renderer3D.h"
#include "RtScene.h"
#include "StaticModelCachePolicy.h"
#include "SunShadowReceiverFeedback.h"
#include "VirtualShadowLocalFeedback.h"
#include "SunShadowCasterPages.h"
#include "VirtualShadowLocalCasterPages.h"
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace aiverse::render {

namespace {
constexpr float kPi = 3.14159265358979f;
} // namespace

void Renderer3D::invalidateModelCachesFor(const Model* model) {
    if (!model) return;
    if (rayTracing_.rtScene_) rayTracing_.rtScene_->invalidateOwner(model);
    aoGeometry_.invalidateModels();
    for (auto it = rayTracing_.rtRegistered_.begin(); it != rayTracing_.rtRegistered_.end();)
        it = it->second.model == model ? rayTracing_.rtRegistered_.erase(it) : std::next(it);
    for(auto it=windDebugMaterials_.begin();it!=windDebugMaterials_.end();){
        if(it->first==model||it->second.model==model)it=windDebugMaterials_.erase(it);else ++it;
    }
    for (auto it = staticModels_.staticMaterialOwners_.begin(); it != staticModels_.staticMaterialOwners_.end();) {
        if (it->first.model == model) {
            staticModels_.staticMaterialOwnerBytes_ -= it->second.hashes.size() * sizeof(uint64_t);
            it = staticModels_.staticMaterialOwners_.erase(it);
            ++staticModels_.sharedMaterialStateStats_.evicted;
        } else ++it;
    }
    if (staticModels_.staticModelEligibility_.erase(model))
        ++staticModels_.staticEligibilityStats_.evicted;
    // Compare pointer identity only, never dereference a model being released.
    for (auto it = staticModels_.staticModelCaches_.begin(); it != staticModels_.staticModelCaches_.end();) {
        if (it->second.cache.model == model) {
            it = staticModels_.staticModelCaches_.erase(it);
            ++staticModels_.staticModelCacheStats_.evicted;
        } else ++it;
    }
    for (auto it = staticModels_.staticRenderPackets_.begin(); it != staticModels_.staticRenderPackets_.end();) {
        if (it->second.draw.model == model) {
            staticModels_.staticRenderPacketBytes_ -= StaticModelCaches::staticPacketBytes(it->second);
            it = staticModels_.staticRenderPackets_.erase(it);
            ++staticModels_.staticRenderPacketStats_.evicted;
        } else ++it;
    }
    // A mixed-model command layout borrows every source Model pointer.
    // Asset unload must not leave any of those pointers in a layout cache.
    cpuBatches_.retireLayoutsFor(model);
}

bool Renderer3D::appendGraphImageRoots(const Model& model,std::vector<std::span<const Material>>& roots)const{
    // Capture callbacks may retain additional external roots. Do not infer
    // that they are finished merely because there are no current items.
    if(capture_||modelPacketTap_||geometryPacketTap_)return false;
    for(const auto& item:modelItems_)if(item.model==&model)return false;
    for(const auto& command:submissions_.modelSubmitted_)if(command.source.model==&model)return false;
    for(const auto& image:model.images){
        if(image.proceduralGraphImage&&!image.proceduralGraphRetired&&image.tex.valid()&&
           gpuDraws_.gpuMaterialResources_.referencesTexture(image.tex))return false;
    }
    for(const auto& [id,packet]:staticModels_.staticRenderPackets_){(void)id;
        if(packet.draw.model==&model&&!packet.materialsSnapshot.empty())roots.emplace_back(packet.materialsSnapshot);
    }
    for(const auto& [key,entry]:windDebugMaterials_){(void)key;
        if(entry.model==&model&&!entry.materials.empty())roots.emplace_back(entry.materials);
    }
    return true;
}
bool Renderer3D::canDetachCompletedGraphImageReplay()const noexcept{
    return !capture_&&!modelPacketTap_&&!geometryPacketTap_;
}
bool Renderer3D::detachCompletedGraphImageReplay()noexcept{
    if(!canDetachCompletedGraphImageReplay())return false;
    // This discards CPU replay/diagnostic references, not submitted GPU work.
    // The existing image retirement queue still fences all previous use.
    discardSceneSubmission();
    detachSceneCpuReplayReferences();
    return true;
}

bool Renderer3D::detachCompletedSunVsmViewReplay()noexcept{
    if(!dev_||!dev_->gpuHealthy()||!canDetachCompletedGraphImageReplay()||
       !submissions_.modelSubmissionMainEncoded_||post_||virtualShadows_.sunVsmColourPass_||virtualShadows_.sunVsmCasterCollecting_||
       !geometryMainView_||auxiliaryModelPass_||probes_.probeBakePass_||rayTracingSceneEnabled())return false;
    // The host certifies all external readers and post encoders are done.
    // Clear the same CPU submission roots as broad detachment without
    // suspending the page owner or revoking the primary publication.
    discardSceneCpuSubmission();
    detachSceneCpuReplayReferences();
    surfaces_.resetAoReplay();
    return true;
}

void Renderer3D::detachSceneCpuReplayReferences()noexcept{
    customDraws_.customMaterialReceiver_.clear();customDraws_.customSurfaceReceiver_.clear();
    submissions_.modelSubmitted_.clear();submissions_.trackedModels_.fill(nullptr);submissions_.trackedModelCount_=0;
    submissions_.modelSubmissionTruncated_=true;submissions_.modelSubmissionMainEncoded_=false;
    gpuDraws_.gpuMaterialResources_.reset();gpuDraws_.gpuEncodedBatches_.clear();gpuDraws_.gpuEncodedCovered_.clear();
    gpuDraws_.gpuModelCommandsReady_=false;gpuDraws_.gpuBatchPlan_.signature.clear();gpuDraws_.gpuBatchPlan_.groups.clear();
    lastItem_=nullptr;
}

void Renderer3D::setPresentationTime(float seconds) {
    if(!std::isfinite(seconds))throw std::invalid_argument("nonfinite presentation time");
    presentationTime_=seconds;
}

void Renderer3D::beginScene(const Camera& cam, int fbW, int fbH) {
    strataProbe_.strataMetalIcbRequests_.clear();
    virtualShadows_.beginScene();
    water_.rippleSchedulerLoad_={};water_.waterGovernorBudget_={};
    customDraws_.clearScene();cancelCheckedModelMacroReceivers();
    visibilityMask_ = ~0u;
    if(dev_)checkGpuDevice(*dev_);
    // Atlas identity is per VIEW, never inherited by a different camera.
    dynamicGiAtlas_={};
    // Query backend-confirmed GPU completion before allocating new targets;
    // this is nonblocking and never guesses an N-frame CPU delay.
    if (dev_) collectCompletedObjectMotion(dev_->gpuCompletedFence());
    persistent_.beginScene();
    cpuBatches_.beginScene();
    staticModels_.beginScene();
    bakedGi_.bakedLightmapped_ = bakedGi_.bakedCountLm_; bakedGi_.bakedProbed_ = bakedGi_.bakedCountPr_; bakedGi_.bakedCountLm_ = bakedGi_.bakedCountPr_ = 0;   // agent-lightbake
    const double now = std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
    if(graphEpoch_ < 0) graphEpoch_ = now;
    graphTime_ = presentationTime_>=0?presentationTime_:float(now - graphEpoch_);
    sceneW_ = fbW; sceneH_ = fbH; // viewport of the main pass (screen or an offscreen target of this size)
    float aspect = fbH > 0 ? float(fbW) / float(fbH) : 1.0f;
    viewProj_ = cam.proj(aspect, dev_->info().clipDepthZeroToOne) * cam.view();
    invViewProj_ = viewProj_.inverse();
    camPos_ = cam.eye();
    camFwd_ = normalize(cam.target - camPos_);
    cam_ = cam;
    sceneCapture_.ssrThisFrame_ = false;
    sceneCapture_.captureTransferStats_={};
    macro_.macroSlabCaptureReady_=false;macro_.macroSlabDraws_=0;
    water_.reflectionPlaneValid_ = false;
    water_.reflectionPlaneY_ = 0.f;
    aoGeometry_.opaqueAoGeometryProvider_={};aoGeometry_.opaqueAoGpuGeometryProvider_={};
    aoGeometry_.reset();aoGeometry_.automaticAoCaptureAllowed_=true;
    items_.clear(); meshSnapshots_.clear(); lines_.clear(); tris_.clear(); feedback_.clearCustom();
    sceneCapture_.customCaptureDemand_=sceneCapture_.customCaptureTaken_=false;
    motion_.motionReactiveDraws_.clear();
    modelItems_.clear(); jointData_.clear(); morphData_.clear(); modelStats_ = {};
    macro_.clearScene(); // never carry another view's demands
    const char* autoDetail=std::getenv("AIVERSE_MACRO_AUTO_DETAIL");
    macro_.macroAutoDetail_=autoDetail&&std::strcmp(autoDetail,"1")==0;
    const char* surfaceRay=std::getenv("AIVERSE_MACRO_SURFACE_RAY");
    setMacroSurfaceRay(surfaceRay&&std::strcmp(surfaceRay,"1")==0);
    const char* adaptiveRay=std::getenv("AIVERSE_MACRO_SURFACE_RAY_ADAPTIVE");
    setMacroSurfaceRayAdaptive(adaptiveRay&&std::strcmp(adaptiveRay,"1")==0);
    const char* temporalRay=std::getenv("AIVERSE_MACRO_SURFACE_RAY_TEMPORAL");
    setMacroSurfaceRayTemporal(temporalRay&&std::strcmp(temporalRay,"1")==0);
    const char* historyRay=std::getenv("AIVERSE_MACRO_SURFACE_RAY_HISTORY");
    setMacroSurfaceRayHistory(historyRay&&std::strcmp(historyRay,"1")==0);
#if !defined(NDEBUG) || defined(AIVERSE_MARKUP_RELEASE)
    markupOpaqueRequest_={};markupOpaqueResult_.reset();
    markupReactiveRequest_={};markupReactiveResult_.reset();
#endif
    if (rayTracing_.rtScene_) rayTracing_.beginFrame();   // ray tracing sources + pose jobs of this scene (drawModel, addRayTracingSource)
    strataPreviewStats_ = {}; // diagnostic preflight never persists across scenes
    strataDiagnosticViewFrame_=dev_?dev_->frameSerial():0;
    cpuBatches_.maintainLayouts(); // prune unused layouts even in empty scenes
    submissions_.beginScene();
    // Explicit diagnostic/native-size opt-in for existing hosts. No local
    // scene composition is enabled; never change resolution or depth here.
    if(const char* demand=std::getenv("AIVERSE_MACRO_TILE_DEMANDS");demand&&std::strcmp(demand,"1")==0)
        beginMacroTileDemandCollection();
    modelLod_.lodDebugSample_ = {}; // selected instance is tracked per viewport beginScene
    modelLod_.modelLodReport_.clear(); // per-draw LOD report is per beginScene too
    // ModelItem pointers are valid only within this scene; never reuse their
    // material identity across frames, asset reloads or another viewport.
    materialGroups_.clear();
    geometryStats_ = {}; profile_ = {}; geometryMainView_ = true;
    Camera shadowCamera = cam; shadowCamera.jitter = {};
    sunShadow_.fit(*this, shadowCamera, aspect);
    sunShadow_.fitFar(*this, shadowCamera);
    geometryShadowSize_=sunShadow_.shadowSize_;
    lights.begin(cam, aspect);
    probes_.beginScene(*this);
}

void Renderer3D::discardSceneSubmission() noexcept {
    strataProbe_.strataMetalIcbRequests_.clear();
    strataDiagnosticViewFrame_=0;
    virtualShadows_.discardScene();
    discardSceneCpuSubmission();
}

void Renderer3D::discardSceneCpuSubmission() noexcept {
    aoGeometry_.opaqueAoGeometryProvider_={};aoGeometry_.opaqueAoGpuGeometryProvider_={};
    aoGeometry_.reset();
    dynamicGiAtlas_={};
    sceneCapture_.heightField_={};
    items_.clear(); meshSnapshots_.clear();lines_.clear();tris_.clear();
    feedback_.clearCustom();
    customDraws_.clearScene();cancelCheckedModelMacroReceivers();
    motion_.motionReactiveDraws_.clear();
    modelItems_.clear();jointData_.clear();morphData_.clear();
    macro_.clearScene();
    setMacroSurfaceRay(false);setMacroSurfaceRayAdaptive(false);setMacroSurfaceRayTemporal(false);setMacroSurfaceRayHistory(false);
#if !defined(NDEBUG) || defined(AIVERSE_MARKUP_RELEASE)
    markupOpaqueRequest_={};markupOpaqueResult_.reset();
    markupReactiveRequest_={};markupReactiveResult_.reset();
#endif
    materialGroups_.clear();
    modelStats_={};geometryStats_={};
}

void Renderer3D::drawMeshSnapshot(const Mesh& mesh,const mat4& model,float4 color,
        uint32_t flags,float specular,float emissive) {
    meshSnapshots_.push_back(mesh);
    drawMesh(meshSnapshots_.back(),model,color,flags,specular,emissive);
}
void Renderer3D::drawMesh(const Mesh& m, const mat4& model, float4 color, uint32_t flags, float specular, float emissive) {
    items_.push_back({&m, model, color, flags, specular, emissive});
    // Specialized water/selection draw variants carry extra state that a
    // plain mesh packet cannot replay; skip those until their own packets exist.
    // A NEREID cascade sheet is a plain drawMesh (no ripple/wake/hydraulic
    // state), so its Mesh packet with the original flags replays exactly.
    const bool plainWater=(flags&kDrawNereidCascade)!=0;
    if(geometryPacketTap_ && !suppressGeometryTap_ &&
       (!(flags&kDrawWaterSurface) || plainWater))
        geometryPacketTap_({CameraGeometryCommand::Kind::Mesh,&m,model,
                            color,flags & ~detail::kCompositeMainView,specular,emissive});
}
void Renderer3D::drawNereidRippleMesh(const Mesh& mesh,const mat4& model,
        float4 color,float specular,float refraction,
        const std::array<float4,16>& ripples,
        uint32_t firstIndex,uint32_t indexCount,
        const std::array<float4,16>& wakeShapes,float4 wind,
        float4 hydraulics,float4 rapidColor,NereidFlowBinding flow,NereidRangeBounds bounds,NereidRippleSelectionQuery rippleSelection,float discMorph) {
    if(!flow.validForReplay())return;
    discMorph=std::isfinite(discMorph)?std::clamp(discMorph,0.f,1.f):0.f;
    if(color.w>=.99f||indexCount||firstIndex||bounds.valid)discMorph=0.f;
    if(rippleSelection.deferred&&!rippleSelection.canDefer())rippleSelection.deferred=false;
    drawMesh(mesh,model,color,kDrawNoCastShadow|kDrawWaterSurface,
             specular,refraction);
    if(geometryPacketTap_ && !suppressGeometryTap_) {
        CameraGeometryCommand packet;
        packet.kind=CameraGeometryCommand::Kind::Water;
        packet.mesh=&mesh;packet.world=model;packet.tint=color;
        packet.flags=kDrawNoCastShadow|kDrawWaterSurface;
        packet.specular=specular;packet.emissive=refraction;
        packet.ripples=ripples;packet.wakes=wakeShapes;packet.wind=wind;
        packet.hydraulics=hydraulics;packet.rapidColor=rapidColor;
        packet.waterFlow=flow;
        packet.waterBounds=bounds;
        packet.rippleSelection=rippleSelection;
        packet.waterDiscMorph=discMorph;
        packet.firstIndex=firstIndex;packet.indexCount=indexCount;
        geometryPacketTap_(packet);
    }
    if(!items_.empty()) {
        items_.back().waterRipples=ripples;
        items_.back().waterWakeShapes=wakeShapes;
        items_.back().waterWind=wind;
        items_.back().waterHydraulics=hydraulics;
        items_.back().waterRapidColor=rapidColor;
        items_.back().waterFlow=std::move(flow);
        items_.back().waterBounds=bounds;
        items_.back().rippleSelection=std::move(rippleSelection);
        items_.back().waterDiscMorph=discMorph;
        items_.back().waterFirstIndex=firstIndex;
        items_.back().waterIndexCount=indexCount;
        // Opaque draws and hosts without the optional program cannot defer.
        if(color.w>=.99f||!nereidRippleSelectionRequested())
            water_.materializeDeferredPacket(items_.back());
    }
}

void Renderer3D::line(float3 a, float3 b, uint32_t c) {
    lines_.push_back({a,c});lines_.push_back({b,c});
    if(geometryPacketTap_) {
        CameraGeometryCommand packet;
        packet.kind=CameraGeometryCommand::Kind::Line;
        packet.a=a;packet.b=b;packet.rgba=c;
        geometryPacketTap_(packet);
    }
}
void Renderer3D::triangle(float3 a, float3 b, float3 c, uint32_t col) {
    tris_.push_back({a,col});tris_.push_back({b,col});tris_.push_back({c,col});
    if(geometryPacketTap_) {
        CameraGeometryCommand packet;
        packet.kind=CameraGeometryCommand::Kind::Triangle;
        packet.a=a;packet.b=b;packet.c=c;packet.rgba=col;
        geometryPacketTap_(packet);
    }
}

void Renderer3D::quadXZ(float3 a, float3 b, float w, uint32_t c, float y) {
    float3 d = b - a; d.y = 0;
    float len = length(d);
    if (len < 1e-5f) return;
    float3 side = float3{-d.z, 0, d.x} * (w * 0.5f / len);
    a.y = b.y = y;
    triangle(a - side, b - side, b + side, c);
    triangle(a - side, b + side, a + side, c);
}

void Renderer3D::circleXZ(float3 c, float r, uint32_t col, int seg, float y) {
    for (int i = 0; i < seg; ++i) {
        float a0 = 2 * kPi * i / seg, a1 = 2 * kPi * (i + 1) / seg;
        line({c.x + std::cos(a0) * r, y, c.z + std::sin(a0) * r}, {c.x + std::cos(a1) * r, y, c.z + std::sin(a1) * r}, col);
    }
}

} // namespace aiverse::render
