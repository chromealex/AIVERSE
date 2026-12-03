// Opt-in native diagnostic routing, not a second renderer or ECS owner.
// A complete source-occupancy roster and actual exterior mesh profiles
// come from the host at the same committed terrain/scene barrier.
#pragma once
#include "engine/render/GeometryClipmapCoverage.h"
#include "engine/render/GeometryClipmapRenderer3DBridge.h"
#include "engine/render/GeometryClipmapLumaPublication.h"
#include "engine/world/TerraWeaveTerrainRuntime.h"

namespace aiverse::terraweave {

struct TerraWeaveClipmapDiagnosticScope {
    // False by default. Existing code cannot silently enable diagnostic
    // rendering in a production scene or omit another render owner's mesh.
    bool diagnosticScene=false;
    bool exclusiveTerrainPresentation=false;
    bool opaqueAndSunOnly=false; // no GI/RT/motion/capture/spot receiver requirements
    bool certifiedSurfaceGroup=false; // host has also published matching cave volumes/rims
    bool sparseOccupancyComplete=false; // this authoring roster covers ALL ground owners
    // Explicit alternative to opaqueAndSunOnly. The host certifies the exact
    // post object used by render() and that no other receiver/capture/spot
    // pass needs the suppressed surface. Do not change requests mid-frame.
    bool opaqueSunAndReceiversOnly=false;
    const render::PostProcess* receiverPost=nullptr;
    // Third, mutually exclusive scope: explicitly certified spot-caster
    // and/or planar mirror colour only, optionally the receiver passes.
    // receiverPost must be the same active post as render(), or null for
    // no post. The host still certifies no local light receiver, water,
    // probe, motion, RT or other unrepresented terrain requirement.
    bool opaqueSunAndAuxiliaryOnly=false;
    render::GeometryClipmapAuxiliaryPasses auxiliary{};
    // Canonical PRISMA camera motion only. No analytic fragment depth,
    // VT streaming, moving-surface velocity, external temporal owner,
    // receiver or auxiliary pass in this first temporal scope.
    bool opaqueSunAndStaticTemporalOnly=false;
    // Explicit ordinary PBR local-light mode. The same LightSystem owns
    // all light data. May include spot casting and planar mirror colour;
    // independent Luma/temporal/RT providers are not admitted.
    bool opaqueSunAndLocalLightsOnly=false;
    // Explicit LumaWeave direct/PBR receiver group. The host certifies the
    // published occluder BVH covers the same visible terrain generation.
    // The revision is a real Luma geometry publication, not a coverage hash.
    bool opaqueSunAndLumaReceiversOnly=false;
    uint64_t lumaOccluderRevision=0;
    // Optional source-built publication for the MASKED route only.
    // The host still certifies the complete scene caster roster. This
    // request is borrowed synchronously, never captured by render callbacks.
    std::optional<render::GeometryClipmapLumaPublicationRequest> automaticLuma;
    // Masked presentation only. Explicit additional full-atlas texel
    // budget; nullopt retains the existing native morph path. Zero admits
    // only a matching cached bake (or no active selected morph). For Luma
    // the host MUST build the fresh BVH from the same upgraded lease.
    std::optional<size_t> bakedMorphMaxTexels;
};

// Declare ALR3 demand before ANY masked or sparse preflight. This also
// protects explicit callers of the lower-level hybrid bridge, not only
// the mixed host which already declared its same-view demand.
inline bool requireTerraWeaveTerrainReliefDemand(const TerraWeaveClipmapDiagnosticScope& scope){
    if(!scope.automaticLuma||(!scope.automaticLuma->terrainRelief&&!scope.automaticLuma->modelDisplacedReceivers))return true;
    auto* post=scope.automaticLuma->post;
    return post&&post==scope.receiverPost&&scope.opaqueSunAndLumaReceiversOnly&&
        post->requireCheckedSurfaceView(scope.lumaOccluderRevision);
}

inline std::optional<uint8_t> terraWeaveClipmapDiagnosticReceivers(
        const TerraWeaveClipmapDiagnosticScope& scope,const render::Renderer3D& renderer,
        gfx::PixelFormat mainPassFormat=gfx::PixelFormat::RGBA8) {
    const unsigned modes=unsigned(scope.opaqueAndSunOnly)+unsigned(scope.opaqueSunAndReceiversOnly)+
                         unsigned(scope.opaqueSunAndAuxiliaryOnly)+unsigned(scope.opaqueSunAndStaticTemporalOnly)+
                         unsigned(scope.opaqueSunAndLocalLightsOnly)+unsigned(scope.opaqueSunAndLumaReceiversOnly);
    if(scope.automaticLuma&&!scope.opaqueSunAndLumaReceiversOnly)return {};
    if(scope.bakedMorphMaxTexels&&*scope.bakedMorphMaxTexels>render::kGeometryClipmapMaxHeightTexels)return {};
    if(modes!=1||scope.opaqueSunAndLumaReceiversOnly!=bool(scope.lumaOccluderRevision)||(!scope.opaqueSunAndLocalLightsOnly&&scope.opaqueSunAndAuxiliaryOnly!=scope.auxiliary.any())||
       renderer.surfaceGBufferRequested()||renderer.rayTracingSceneEnabled()||
       renderer.modelReflections()||renderer.dynamicGiOverlayEnabled()||
       (renderer.reflectionProbesEnabled()&&!renderer.reflectionProbes().empty()))return {};
    // Conservatively reject actual configured auxiliary consumers without
    // their explicitly admitted route. A host must finish scene registration
    // before certification and keep the configuration stable until render.
    const bool mirror=std::any_of(renderer.planarMirrors().begin(),renderer.planarMirrors().end(),
                                [](const auto& m){return m.enabled;});
    if((mirror&&!scope.auxiliary.planarMirror)||
       (renderer.lights.spotShadowRequested()&&!scope.auxiliary.spotCaster))return {};
    if(scope.opaqueAndSunOnly)return scope.receiverPost?std::nullopt:std::optional<uint8_t>(0);
    if(scope.opaqueSunAndLumaReceiversOnly){
        const auto* post=scope.receiverPost;
        if(!post||scope.auxiliary.any()||mainPassFormat!=gfx::PixelFormat::RGBA16F||
           !post->active()||
           (scope.automaticLuma?
                !scope.automaticLuma->readyFor(post,scope.lumaOccluderRevision):
                !post->planCheckedSurfaceReceivers(scope.lumaOccluderRevision).valid())||
           post->wantsSurfaceGBuffer()||post->wantsRayTracedReflections()||
           post->wantsObjectMotionVectors()||post->temporalColorResolve()||
           post->temporalShadowResolve())return {};
        float distance=0.f,thickness=0.f;int steps=0;
        if(post->screenReflectionRay(distance,thickness,steps))return {};
        return render::kGeometryClipmapReceivers;
    }
    if(scope.opaqueSunAndLocalLightsOnly){
        if(!renderer.lights.rasterSurfaceLightingAvailable()||
           !render::geometryClipmapMirrorFormat(mainPassFormat))return {};
        const auto* post=scope.receiverPost;
        if(!post&&mainPassFormat!=gfx::PixelFormat::RGBA8)return {};
        if(post){
            if(!post->active()||!post->supportsLegacyLocalSurfaceLighting()||
               post->wantsMaterialReceiverPass()||post->wantsSurfaceReceiverPass()||
               post->wantsSurfaceGBuffer()||post->wantsRayTracedReflections()||
               post->wantsObjectMotionVectors()||post->temporalColorResolve()||
               post->temporalShadowResolve())return {};
            float distance=0.f,thickness=0.f;int steps=0;
            if(post->screenReflectionRay(distance,thickness,steps))return {};
        }
        // Actual negotiated target and exact PostProcess are checked in
        // the colour/mirror callback. Keep all other unrepresented
        // passes excluded by the host's immutable diagnostic scope.
        return uint8_t(0);
    }
    if(scope.opaqueSunAndStaticTemporalOnly){
        const auto* post=scope.receiverPost;
        if(!post||!post->active()||!post->supportsStaticSurfaceHistory()||
           mainPassFormat!=gfx::PixelFormat::RGBA16F||post->wantsSurfaceGBuffer()||
           post->wantsRayTracedReflections()||post->wantsMaterialReceiverPass()||
           post->wantsSurfaceReceiverPass()||post->temporalShadowResolve())return {};
        float distance=0.f,thickness=0.f;int steps=0;
        if(post->screenReflectionRay(distance,thickness,steps))return {};
        return uint8_t(0);
    }
    uint8_t receivers=0;
    if(scope.receiverPost){
        const auto& post=*scope.receiverPost;
        if(!post.active()||post.wantsSurfaceGBuffer()||post.wantsRayTracedReflections()||
           post.wantsObjectMotionVectors()||post.temporalColorResolve()||post.temporalShadowResolve())return {};
        float distance=0.f,thickness=0.f;int steps=0;
        if(post.screenReflectionRay(distance,thickness,steps))return {};
        if(post.wantsMaterialReceiverPass())receivers|=render::kGeometryClipmapMaterialReceiver;
        if(post.wantsSurfaceReceiverPass())receivers|=render::kGeometryClipmapSurfaceReceiver;
        if(receivers&&!post.linearScene())return {};
    }
    if(scope.opaqueSunAndReceiversOnly&&!render::validGeometryClipmapReceivers(receivers))return {};
    if(scope.auxiliary.planarMirror){
        const auto target=scope.receiverPost&&scope.receiverPost->linearScene()?
            gfx::PixelFormat::RGBA16F:gfx::PixelFormat::RGBA8;
        if(target!=mainPassFormat)return {};
    }
    return receivers;
}

enum class TerraWeaveClipmapDiagnosticResult:uint8_t {
    Fallback, ClipmapAndFallback
};

// Call once for this view, after beginScene and successful GPU prepare;
// not inside the active render pass. This replaces the ordinary runtime.draw
// call, never supplements it. Only certified whole tiles are suppressed.
// Other scene-owned authored ground must already be excluded by the existing
// WorldScene binding; caller must also prove no other pass/STRATA owner
// will draw the suppressed ground. No changes to authoritative residency.
//
// If no atlas, stale revisions, protected surfaces or uncertain boundaries:
// submit the complete ordinary runtime draw. A GPU execution failure after
// callbacks have been registered is a diagnostic frame failure, not a
// successful production fallback. The production renderer remains unchanged.
inline TerraWeaveClipmapDiagnosticResult drawTerraWeaveClipmapDiagnostic(
        TerrainMutationCoordinator& terrain,render::Renderer3D& renderer,
        const std::shared_ptr<render::GeometryClipmapGpuRenderer>& gpu,
        const render::GeometryClipmapGpuLease& view,
        render::GeometryClipmapHeightStamp stamp,uint64_t coverageVersion,
        std::span<const render::GeometryClipmapCoverageTile> roster,
        TerraWeaveClipmapDiagnosticScope scope={},
        render::GeometryClipmapRouteSettings settings={},
        TerrainPatchRenderOriginCm origin={},
        gfx::PixelFormat mainPassFormat=gfx::PixelFormat::RGBA8,
        const render::TerrainControlPbrLease& material={},
        render::TerrainControlFeedbackCapture feedback={}) {
    const auto fallback=[&] {
        terrain.draw(renderer,origin);
        return TerraWeaveClipmapDiagnosticResult::Fallback;
    };
    const auto receivers=terraWeaveClipmapDiagnosticReceivers(scope,renderer,mainPassFormat);
    if(!scope.diagnosticScene||!scope.exclusiveTerrainPresentation||!receivers||
       !gpu||!gpu->owns(view)||gpu->colourFormat()!=mainPassFormat||
       gpu->sourceIdentity()!=&terrain.clipmapHeightSource()||
       terrain.soilRevision()!=stamp.revision||terrain.surfaceEpoch()||scope.automaticLuma||scope.bakedMorphMaxTexels||
       terrain.pendingTiles()!=0||!terrain.surfaceGroupReady())
        return fallback();
    if(view->displacement&&view->displacement->terrainTileSpanCm!=int64_t(terrain.terrainCellSizeMetres())*100)
        return fallback();
    auto route=render::planGeometryClipmapCoverage(view->window,stamp,coverageVersion,
        int64_t(terrain.terrainCellSizeMetres())*100,roster,
        [&](int64_t x,int64_t z){return terrain.clipmapHeightSource().sampleHeightCm(x,z);},settings);
    if(!route.selected())return fallback();
    std::vector<world::Cell> suppress;
    suppress.reserve(route.suppressed.size());
    for(const auto& key:route.suppressed)suppress.push_back({key.x,0,key.z});
    if(!terrain.canSuppressClipmapPresentation(suppress,stamp.revision))
        return fallback();
    // Registration and filtered fallback use a single immutable selection
    // at this barrier. Never modify WorldScene's global replacement roster;
    // another LENS observer may still be using the original meshes.
    if(!render::submitGeometryClipmapDiagnostic(renderer,gpu,view,
            {origin.x,origin.y,origin.z},mainPassFormat,true,2.f,{0.28f,0.36f,0.19f},material,feedback,*receivers,scope.auxiliary,
            scope.opaqueSunAndStaticTemporalOnly?scope.receiverPost:nullptr,coverageVersion,route.tileSpanCm,
            scope.opaqueSunAndLocalLightsOnly,scope.opaqueSunAndLocalLightsOnly?scope.receiverPost:nullptr,
            scope.opaqueSunAndLumaReceiversOnly?scope.receiverPost:nullptr,scope.lumaOccluderRevision))
        return fallback();
    terrain.drawClipmapFallback(renderer,origin,suppress,stamp.revision);
    return TerraWeaveClipmapDiagnosticResult::ClipmapAndFallback;
}

// Derive the actual current coverage of the existing sparse authoring
// owner. Borrowed boundary spans are valid ONLY until the next terrain
// mutation/publication. Never cache this roster across scene barriers.
// Absence from the authoritative occupancy roster is empty only when
// the host explicitly proves there is no other ground owner.
inline std::optional<std::vector<render::GeometryClipmapCoverageTile>>
extractTerraWeaveClipmapCoverage(const TerrainMutationCoordinator& terrain,
        const SparseTerrainAuthoring& authoring,const render::GeometryClipmapHeightWindow& window,
        render::GeometryClipmapHeightStamp stamp,uint32_t maxRoster=65536) {
    using namespace render;
    if(&authoring.heightSource()!=&terrain.clipmapHeightSource()||
       authoring.chunkSizeMetres()!=terrain.terrainCellSizeMetres()||
       !stamp.epoch||stamp!=window.stamp||stamp.revision!=terrain.soilRevision()||
       !terrain.clipmapSurfaceGroupEligible()||!maxRoster||maxRoster>65536)
        return std::nullopt;
    validateGeometryClipmapHeightPlan(window.plan,kGeometryClipmapLimitCm);
    const auto& outer=window.plan.levels[window.plan.count-1];
    const int64_t span=int64_t(authoring.chunkSizeMetres())*100;
    const int64_t x0=geometryClipmapFloorDiv(outer.originXcm,span)-1;
    const int64_t z0=geometryClipmapFloorDiv(outer.originZcm,span)-1;
    const int64_t x1=geometryClipmapFloorDiv(outer.originXcm+outer.extentCm-1,span)+1;
    const int64_t z1=geometryClipmapFloorDiv(outer.originZcm+outer.extentCm-1,span)+1;
    const uint64_t count=uint64_t(x1-x0+1)*uint64_t(z1-z0+1);
    if(count>maxRoster)return std::nullopt;
    std::vector<GeometryClipmapCoverageTile> out;
    out.reserve(size_t(count));
    for(int64_t x=x0;x<=x1;++x)for(int64_t z=z0;z<=z1;++z) {
        GeometryClipmapCoverageTile t;
        t.key={int32_t(x),int32_t(z)};t.stamp=stamp;
        const world::Cell cell{t.key.x,0,t.key.z};
        const auto* resident=terrain.clipmapResident(cell);
        const bool occupied=authoring.contains(cell);
        if(!occupied&&!resident) {
            t.kind=GeometryClipmapSurfaceKind::Empty;t.ready=true;
        }else if(occupied&&resident&&resident->resident()&&
                 resident->revision()==stamp.revision&&resident->surfaceEpoch()==terrain.surfaceEpoch()) {
            const auto& cert=resident->clipmapCertificate();
            t.kind=cert.kind;t.ready=true;t.triangles=cert.triangles;t.drawCalls=cert.drawCalls;
            for(size_t side=0;side<4;++side)t.edges[side]=cert.edges[side];
        }
        // Occupied but missing/stale, or an unexpected resident in an
        // unoccupied authored cell: leave Unknown/unready, not Empty.
        out.push_back(t);
    }
    return out;
}

// Same per-view ownership barrier as the stage-4 whole-rectangle route.
// The block mask can leave protected tiles inside any ring. A certified
// Caverns group is allowed only with an explicit host proof that its rim
// and volume presentation is current and remains owned by Caverns.
inline TerraWeaveClipmapDiagnosticResult drawTerraWeaveMaskedClipmapDiagnostic(
        TerrainMutationCoordinator& terrain,render::Renderer3D& renderer,
        const std::shared_ptr<render::GeometryClipmapGpuRenderer>& gpu,
        const render::GeometryClipmapGpuLease& view,
        render::GeometryClipmapHeightStamp stamp,uint64_t coverageVersion,
        std::span<const render::GeometryClipmapCoverageTile> roster,
        TerraWeaveClipmapDiagnosticScope scope={},
        render::GeometryClipmapMaskedSettings settings={},
        TerrainPatchRenderOriginCm origin={},
        gfx::PixelFormat mainPassFormat=gfx::PixelFormat::RGBA8,
        const render::TerrainControlPbrLease& material={},
        render::TerrainControlFeedbackCapture feedback={},bool includeGrass=true) {
    const bool requestedModelMacro=scope.automaticLuma&&scope.automaticLuma->modelDisplacedReceivers;
    const auto fallback=[&] {
        if(requestedModelMacro)renderer.cancelCheckedModelMacroReceivers();
        terrain.draw(renderer,origin,includeGrass);
        return TerraWeaveClipmapDiagnosticResult::Fallback;
    };
    if(!requireTerraWeaveTerrainReliefDemand(scope))return fallback();
    const auto receivers=terraWeaveClipmapDiagnosticReceivers(scope,renderer,mainPassFormat);
    if(!scope.diagnosticScene||!scope.exclusiveTerrainPresentation||!receivers||
       !gpu||!gpu->owns(view)||!gpu->blockTemplates()||gpu->colourFormat()!=mainPassFormat||
       gpu->sourceIdentity()!=&terrain.clipmapHeightSource()||
       terrain.soilRevision()!=stamp.revision||terrain.pendingTiles()!=0||
       !terrain.clipmapSurfaceGroupEligible()||
       (terrain.surfaceEpoch()&&!scope.certifiedSurfaceGroup))
        return fallback();
    auto route=render::planGeometryClipmapMaskedCoverage(*gpu->blockTemplates(),
        view->window,stamp,coverageVersion,int64_t(terrain.terrainCellSizeMetres())*100,
        roster,[&](int64_t x,int64_t z){return terrain.clipmapHeightSource().sampleHeightCm(x,z);},
        settings);
    if(!route.selected())return fallback();
    std::vector<world::Cell> suppress;
    suppress.reserve(route.suppressed.size());
    for(const auto& key:route.suppressed)suppress.push_back({key.x,0,key.z});
    if(!terrain.canSuppressClipmapPresentation(suppress,stamp.revision,scope.certifiedSurfaceGroup))
        return fallback();
    const auto mask=std::make_shared<const render::GeometryClipmapMaskedPlan>(std::move(route));
    // The committed coverage/suppression roster has already been accepted.
    // Never replan it, silently switch an externally published BVH to a
    // different geometry, or suppress fallback on a failed bake. Imported
    // material pairs and mixed scenes pass through this same transaction.
    auto selectedView=view;
    if(scope.automaticLuma&&!gpu->ownsHeightSource(*scope.automaticLuma->pages))
        return fallback();
    if(scope.bakedMorphMaxTexels){
        if(scope.opaqueSunAndLumaReceiversOnly&&!scope.automaticLuma)return fallback();
        selectedView=gpu->prepareSelectedBakedMorph(view,*mask,*scope.bakedMorphMaxTexels);
        if(!selectedView)return fallback();
        // Recheck the committed source after the upload, before BVH writes
        // or registering any render callback that can suppress terrain.
        if(terrain.soilRevision()!=stamp.revision||terrain.pendingTiles()!=0||
           !terrain.clipmapSurfaceGroupEligible()||
           !terrain.canSuppressClipmapPresentation(suppress,stamp.revision,scope.certifiedSurfaceGroup))
            return fallback();
    }
    render::GeometryClipmapMacroGrainLease checkedMacro;
    if(scope.automaticLuma){
        // Finish the real geometry/receiver preflight before replacing the
        // lighting BVH. Both preparation calls are reused by the bridge.
        // On any refusal before publication the prior BVH is untouched.
        const render::GeometryClipmapRenderOriginCm presentation{origin.x,origin.y,origin.z};
        if(!gpu->prepareMasked(selectedView,mask)||
           !gpu->prepareCheckedReceivers(selectedView,material,presentation,!mask->transition.empty()))
            return fallback();
        render::GeometryClipmapMacroGrainLease terrainGrain;
        if(scope.automaticLuma->terrainRelief){
            // One U6 for ray publication and the optional displaced
            // receiver group. Use the actual camera, not a placeholder.
            const auto cameraView=renderer.camera().view();
            const auto toward=render::normalize(render::float3{cameraView.at(2,0),cameraView.at(2,1),cameraView.at(2,2)});
            terrainGrain=gpu->prepareMacroGrains(selectedView,material,presentation,
                render::geometryClipmapMatrix(renderer.viewProj()),toward,renderer.camera().ortho,!mask->transition.empty());
            if(!terrainGrain)return fallback();
            if(scope.automaticLuma->terrainRelief->displacedReceivers){
                if(!gpu->prepareCheckedMacroReceivers(selectedView,material,presentation,
                                                     terrainGrain,!mask->transition.empty()))return fallback();
                checkedMacro=terrainGrain;
            }
        }
        if(!scope.automaticLuma->prepareModelDisplacedReceivers(renderer,scope.lumaOccluderRevision)||
           !scope.automaticLuma->publish(*gpu,selectedView,*mask,presentation,
                scope.receiverPost,scope.lumaOccluderRevision,mask,material,terrainGrain,&renderer))
            return fallback();
        // Re-run the ordinary exact published-revision admission, not
        // provisional publication readiness. Any later registration refusal
        // leaves the replacement BVH checked-only (no wrong fallback light).
        scope.automaticLuma.reset();
        const auto published=terraWeaveClipmapDiagnosticReceivers(scope,renderer,mainPassFormat);
        if(!published||*published!=*receivers)return fallback();
    }
    if(!render::submitGeometryClipmapMaskedDiagnostic(renderer,gpu,selectedView,mask,
            {origin.x,origin.y,origin.z},mainPassFormat,true,{0.28f,0.36f,0.19f},material,feedback,*receivers,scope.auxiliary,
            scope.opaqueSunAndStaticTemporalOnly?scope.receiverPost:nullptr,coverageVersion,mask->tileSpanCm,
            scope.opaqueSunAndLocalLightsOnly,scope.opaqueSunAndLocalLightsOnly?scope.receiverPost:nullptr,
            scope.opaqueSunAndLumaReceiversOnly?scope.receiverPost:nullptr,scope.lumaOccluderRevision,checkedMacro))
        return fallback();
    terrain.drawClipmapFallback(renderer,origin,suppress,stamp.revision,scope.certifiedSurfaceGroup,includeGrass);
    return TerraWeaveClipmapDiagnosticResult::ClipmapAndFallback;
}

inline TerraWeaveClipmapDiagnosticResult drawTerraWeaveSparseMaskedClipmapDiagnostic(
        TerrainMutationCoordinator& terrain,const SparseTerrainAuthoring& authoring,
        render::Renderer3D& renderer,
        const std::shared_ptr<render::GeometryClipmapGpuRenderer>& gpu,
        const render::GeometryClipmapGpuLease& view,
        render::GeometryClipmapHeightStamp stamp,uint64_t coverageVersion,
        TerraWeaveClipmapDiagnosticScope scope={},
        render::GeometryClipmapMaskedSettings settings={},
        TerrainPatchRenderOriginCm origin={},
        gfx::PixelFormat mainPassFormat=gfx::PixelFormat::RGBA8,
        const render::TerrainControlPbrLease& material={},
        render::TerrainControlFeedbackCapture feedback={},bool includeGrass=true) {
    if(requireTerraWeaveTerrainReliefDemand(scope)&&scope.diagnosticScene&&scope.exclusiveTerrainPresentation&&
       terraWeaveClipmapDiagnosticReceivers(scope,renderer,mainPassFormat)&&
       scope.sparseOccupancyComplete&&gpu&&gpu->owns(view)) {
        auto roster=extractTerraWeaveClipmapCoverage(terrain,authoring,view->window,stamp);
        if(roster)return drawTerraWeaveMaskedClipmapDiagnostic(terrain,renderer,gpu,view,
            stamp,coverageVersion,*roster,scope,settings,origin,mainPassFormat,material,feedback,includeGrass);
    }
    terrain.draw(renderer,origin,includeGrass);
    return TerraWeaveClipmapDiagnosticResult::Fallback;
}

// Imported material/geometry pairs enter exactly the same sparse
// ownership and submission barrier. No implicit production activation,
// separate renderer, or suppression based on asset readiness alone.
inline TerraWeaveClipmapDiagnosticResult drawTerraWeaveImportedClipmapDiagnostic(
        TerrainMutationCoordinator& terrain,const SparseTerrainAuthoring& authoring,
        render::Renderer3D& renderer,
        const std::shared_ptr<render::GeometryClipmapGpuRenderer>& gpu,
        const render::GeometryClipmapImportedView& prepared,
        render::GeometryClipmapHeightStamp stamp,uint64_t coverageVersion,
        TerraWeaveClipmapDiagnosticScope scope={},
        render::GeometryClipmapMaskedSettings settings={},
        TerrainPatchRenderOriginCm origin={},
        gfx::PixelFormat mainPassFormat=gfx::PixelFormat::RGBA8,
        render::TerrainControlFeedbackCapture feedback={}) {
    if(prepared.geometry&&prepared.material&&
       render::terrainMacroAssetsMatch(prepared.assets,prepared.material)&&
       render::terrainControlPbrMatches(prepared.material,{origin.x,origin.y,origin.z},
                                        prepared.geometry->observerId)&&
       prepared.displacementApplied==bool(prepared.geometry->displacement)&&
       (!prepared.geometry->displacement||
        (prepared.geometry->displacement->material.lock()==prepared.material&&
         prepared.geometry->displacement->assets==prepared.assets->displacement&&
         prepared.geometry->displacement->residual==prepared.assets->residual)))
        return drawTerraWeaveSparseMaskedClipmapDiagnostic(terrain,authoring,renderer,gpu,
            prepared.geometry,stamp,coverageVersion,scope,settings,origin,mainPassFormat,
            prepared.material,feedback);
    terrain.draw(renderer,origin);
    return TerraWeaveClipmapDiagnosticResult::Fallback;
}

} // namespace aiverse::terraweave
