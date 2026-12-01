// Opt-in synchronous host transaction for one checked Luma terrain view.
// Actual world/geometry/ECS submissions, not another scene traversal.
#pragma once
#include "engine/render/GeometryScene.h"
#include "engine/render/LumaMixedSceneOwners.h"
#include "engine/world/TerraWeaveClipmapHybrid.h"
#include "engine/world/TerraWeaveLumaWorldCasters.h"

namespace aiverse::terraweave {
// Explicit migration switches: previous manual embedded-owner contracts
// remain source-compatible. Opted-in providers MUST NOT appear again in
// the named external roster.
struct TerraWeaveMixedLumaEmbeddedOwners {
    bool buildings=false;
    bool grass=false;
    bool forest=false;
    bool alphaVisibility=false; // opt-in UV-aware checked publication; not legacy paged cache
    bool horizon=false; // actual embedded Horizon owner, when configured before streaming
    bool macroVisibility=false; // explicit standalone grain ray-only diagnostic
    bool macroReliefVisibility=false; // explicit ALR2 ModelDraw ray-only diagnostic
    std::optional<render::GeometryClipmapTerrainReliefOptions> terrainRelief; // ALR3, independent of ModelDraw opt-in
    bool modelDisplacedReceivers=false;
};
struct TerraWeaveMixedLumaSceneResult {
    bool submitted=false; // false: invalid plan, no scene draw attempted
    bool rosterBound=false; // CPU admission, NOT GPU execution/status
    TerraWeaveClipmapDiagnosticResult terrain=TerraWeaveClipmapDiagnosticResult::Fallback;
    render::LumaMixedCasterRosterStats casterStats{};
    bool alphaVisibilityBound=false; // checked host binding only; no GPU completion claim
    bool macroVisibilityBound=false;
    bool macroReliefVisibilityBound=false;
    bool terrainReliefVisibilityBound=false; // successful checked ALR3 registration, not GPU completion
    bool modelDisplacedReceiversBound=false; // preflight/registration only
};

// Call once AFTER beginScene/beginView and committed world/terrain/STRATA
// preparation, BEFORE render(), instead of all ordinary scene draw calls.
// The host provides the exact diagnostic scope and current owner proof;
// no mode or receiver is enabled implicitly. The proof covers all embedded
// or absent providers and the immutable GeometryScene generation, and
// explicitly certifies that no other caster owners are omitted/duplicated.
// Any external caster not represented by the ModelDraw tap needs an exact
// Explicit receipt. A NonCaster route is a host assertion, not a heuristic.
// GeometryScene instance matrices must already be in the supplied rebase;
// its native draw API does not transform absolute world coordinates here.
// The owner list, callbacks and source resources remain immutable/alive
// through the synchronous barrier; actual GPU resources through completion.
inline TerraWeaveMixedLumaSceneResult drawTerraWeaveMixedLumaScene(
        const gfx::Device& device,world::WorldScene& worldScene,
        TerrainMutationCoordinator& terrain,const SparseTerrainAuthoring& authoring,
        render::Renderer3D& renderer,render::GeometryScene* geometry,
        std::span<const render::LumaMixedSceneOwner> owners,
        const std::function<bool()>& remainingOwnersCurrent,
        world::Cell originCell,int originCellSize,
        const std::shared_ptr<render::GeometryClipmapGpuRenderer>& gpu,
        const render::GeometryClipmapGpuLease& view,
        render::GeometryClipmapHeightStamp stamp,uint64_t coverageVersion,
        TerraWeaveClipmapDiagnosticScope scope,
        render::LumaWeavePostProcess& post,render::GeometryClipmapHeightPages& pages,
        uint64_t sceneToken,size_t maxTriangles=render::GiGpuBvh::kMaxTriangles,
        render::GiGpuPagedCasterPacket* paged=nullptr,render::RtDeform* deform=nullptr,
        render::GeometryClipmapMaskedSettings settings={},
        const render::TerrainControlPbrLease& material={},
        render::TerrainControlFeedbackCapture feedback={},TerraWeaveMixedLumaEmbeddedOwners embedded={}){
    TerraWeaveMixedLumaSceneResult result;
    if(originCellSize<=0||originCellSize>4096||scope.automaticLuma||
       !render::lumaMixedSceneOwnerPlanValid(&worldScene,&terrain,geometry,owners))
        return result;
    for(const auto& owner:owners){
        if((embedded.buildings&&worldScene.lumaOwnsEmbeddedBuilding(owner.identity))||
           (embedded.grass&&owner.identity==&terrain.grassRenderer())||
           (embedded.forest&&owner.identity==worldScene.forestScene())||
           (embedded.horizon&&owner.identity==worldScene.horizonScene()))return result;
    }
    const int64_t factor=int64_t(originCellSize)*100;
    const render::GeometryClipmapRenderOriginCm origin{
        int64_t(originCell.x)*factor,int64_t(originCell.y)*factor,int64_t(originCell.z)*factor};
    const TerrainPatchRenderOriginCm terrainOrigin{origin.x,origin.y,origin.z};
    // Declare the checked-only lighting demand before capture can refuse.
    // The ordinary terrain/raster fallback remains unchanged, but must not
    // accidentally composite an older ordinary Luma packet in this view.
    const bool checkedDemand=scope.opaqueSunAndLumaReceiversOnly&&
        scope.receiverPost==&post&&post.requireCheckedSurfaceView(scope.lumaOccluderRevision);
    const auto grassRevision=terrain.grassRenderer().lumaPresentationRevision();
    const auto surfaceEpoch=terrain.surfaceEpoch(),soilRevision=terrain.soilRevision();
    const auto proof=[&]{
        return (!embedded.alphaVisibility||renderer.checkedTextureFreeVertexMotionAvailable())&&
               (!embedded.macroReliefVisibility||renderer.checkedMacroReliefVisibilityAvailable())&&
               (!embedded.grass||terrain.grassRenderer().lumaPresentationRevision()==grassRevision)&&
               terrain.surfaceEpoch()==surfaceEpoch&&terrain.soilRevision()==soilRevision&&
               render::lumaMixedSceneSurfaceGroupCurrent(owners,surfaceEpoch,soilRevision)&&
               render::lumaMixedSceneOwnersCurrent(owners,remainingOwnersCurrent);
    };
    render::LumaMixedCasterRoster roster(device,origin,sceneToken,scope.lumaOccluderRevision,
        renderer.visibilityMask(),renderer.modelLodEnabled(),maxTriangles,deform);
    // Fail closed on missing view/certificate; still draw the complete
    // ordinary scene. The masked bridge remains the sole suppression owner.
    if(((embedded.horizon||embedded.macroVisibility||embedded.macroReliefVisibility)&&!embedded.alphaVisibility)||
       (embedded.alphaVisibility&&(paged||!renderer.checkedTextureFreeVertexMotionAvailable()||
                                   !roster.enableAlphaVisibility()))||
       (embedded.terrainRelief&&(paged||!material||!material->assets||!material->macroAppearance||
          !material->assets->macroPalette||material->virtualTexture||material->farControl||
          material->assets->textureMode!=render::TerrainControlTextureMode::Direct||
          (embedded.terrainRelief->contrast&&embedded.terrainRelief->contrast->materialAssets!=material->assets)))||
       (embedded.modelDisplacedReceivers&&(!embedded.alphaVisibility||
          (!embedded.macroVisibility&&!embedded.macroReliefVisibility)))||
       (embedded.macroVisibility&&!roster.enableMacroVisibility())||
       (embedded.macroReliefVisibility&&(!renderer.checkedMacroReliefVisibilityAvailable()||
                                         !roster.enableMacroReliefVisibility()))||
       !checkedDemand||!scope.diagnosticScene||!scope.exclusiveTerrainPresentation||
       !scope.sparseOccupancyComplete||!gpu||!gpu->owns(view)||
       !gpu->ownsHeightSource(pages)||gpu->sourceIdentity()!=&terrain.clipmapHeightSource()||
       gpu->colourFormat()!=gfx::PixelFormat::RGBA16F||
       view->window.stamp!=stamp||terrain.soilRevision()!=stamp.revision||
       terrain.pendingTiles()!=0||!terrain.clipmapSurfaceGroupEligible()||
       (terrain.surfaceEpoch()&&!scope.certifiedSurfaceGroup)||
       !render::geometryClipmapReceiverRouteStable(material)||
       !render::terrainControlPbrMatches(material,origin,view->observerId)||
       !post.canPublishFreshCheckedGeometry(scope.lumaOccluderRevision,sceneToken)||
       !roster.ownerAppendReady(renderer,origin))
        roster.rejectOwner();
    else {
        // The small type-erased proof allocation is optional diagnostic work.
        // On refusal, ordinary submissions still happen.
        try{roster.setHostCurrent(proof);}
        catch(...){roster.rejectOwner();}
    }

    // Ordinary scene registration order: world, geometry, explicit owners,
    // then the one terrain suppression/publication barrier. No short circuit
    // may skip a later ordinary draw after an earlier roster refusal.
    if(roster.failed())worldScene.draw(renderer,originCell,originCellSize);
    else if(!drawTerraWeaveWorldWithLumaMixedCasters(worldScene,terrain,renderer,
                originCell,originCellSize,roster,true,scope.certifiedSurfaceGroup,embedded.buildings,embedded.forest,embedded.horizon))
        roster.rejectOwner();
    if(geometry){
        if(roster.failed())geometry->draw(renderer);
        else if(!geometry->drawWithLumaMixedCasters(renderer,roster,origin))
            roster.rejectOwner();
    }
    for(const auto& o:owners){
        const auto submit=[&]{o.submit(renderer,origin);};
        if(roster.failed()){submit();continue;}
        if(o.route==render::LumaMixedSceneOwnerRoute::ModelDraw){
            if(!roster.captureNamedModelDraws(o.identity,renderer,origin,submit))
                roster.rejectOwner();
        }else if(o.route==render::LumaMixedSceneOwnerRoute::CheckedGeometry){
            // The checked path is the actual ordinary draw plus synchronous
            // capture. False is admission refusal, not permission to redraw.
            if(!roster.beginDisjointOwner(o.identity,renderer,origin))submit();
            else if(!o.submitChecked(renderer,origin,roster))roster.rejectOwner();
        }else{
            const bool admitted=roster.beginDisjointOwner(o.identity,renderer,origin);
            submit(); // real exceptions propagate; never retry the raster
            if(admitted&&o.route==render::LumaMixedSceneOwnerRoute::Explicit){
                try{if(!o.append(roster))roster.rejectOwner();}
                catch(...){roster.rejectOwner();}
            }
        }
        if(!roster.ownerAppendReady(renderer,origin)||!roster.hostOwnersCurrent())
            roster.rejectOwner();
    }
    // Register the exact grass ModelDraws BEFORE sealing. The terrain
    // barrier skips grass on BOTH selected and refused routes after this
    // point; no second draw and no regeneration of grass geometry.
    bool includeGrass=true;
    if(embedded.grass&&!roster.failed()){
        includeGrass=false;
        if(!roster.captureNamedModelDraws(&terrain.grassRenderer(),renderer,origin,[&]{
                terrain.drawGrass(renderer,terrainOrigin);
            }))roster.rejectOwner();
    }
    result.casterStats=roster.stats();
    if(roster.ownerAppendReady(renderer,origin)&&roster.hasMaskedCpuOwner()&&
       roster.seal(true)){
        render::GeometryClipmapLumaPublicationRequest request;
        request.post=&post;request.pages=&pages;request.sceneToken=sceneToken;
        request.maxTriangles=maxTriangles;request.paged=paged;request.terrainRelief=embedded.terrainRelief;
        request.modelDisplacedReceivers=embedded.modelDisplacedReceivers;
        if(request.bindMixedRoster(roster)){
            scope.automaticLuma=std::move(request);
            result.rosterBound=true;
            result.alphaVisibilityBound=roster.alphaVisibilityEnabled();
            result.macroVisibilityBound=roster.macroVisibilityEnabled();
            result.macroReliefVisibilityBound=roster.macroReliefVisibilityEnabled();
        }
    }
    if(result.rosterBound){
        // The exact sparse mask/receiver preflight, publish, registration and
        // filtered fallback order stays in the existing hybrid bridge.
        result.terrain=drawTerraWeaveSparseMaskedClipmapDiagnostic(terrain,authoring,
            renderer,gpu,view,stamp,coverageVersion,std::move(scope),settings,
            terrainOrigin,gfx::PixelFormat::RGBA16F,material,feedback,includeGrass);
        result.terrainReliefVisibilityBound=bool(embedded.terrainRelief)&&
            result.terrain==TerraWeaveClipmapDiagnosticResult::ClipmapAndFallback&&
            post.screen().terrainReliefGeometryActive()&&post.screen().geometryCurrentForScene(sceneToken);
        result.modelDisplacedReceiversBound=embedded.modelDisplacedReceivers&&
            result.terrain==TerraWeaveClipmapDiagnosticResult::ClipmapAndFallback&&
            renderer.checkedModelMacroReceiversPrepared({sceneToken,post.screen().geometryRevision()});
    }else{
        terrain.draw(renderer,terrainOrigin,includeGrass);
    }
    result.submitted=true;
    return result;
}
} // namespace aiverse::terraweave
