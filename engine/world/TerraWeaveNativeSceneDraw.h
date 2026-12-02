#pragma once
#include "engine/world/TerraWeaveMixedLumaScene.h"

namespace aiverse::terraweave {
// Borrowed only for WorldScene::draw. All references belong to the same committed
// host frame. The underlying renderer pins GPU resources until its submission fence.
struct NativeTerrainSceneFrame {
    const gfx::Device& device;
    TerrainMutationCoordinator& terrain;
    const SparseTerrainAuthoring& authoring;
    render::GeometryScene* geometry;
    std::span<const render::LumaMixedSceneOwner> owners;
    std::function<bool()> remainingOwnersCurrent;
    std::shared_ptr<render::GeometryClipmapGpuRenderer> gpu;
    render::GeometryClipmapGpuLease view;
    render::GeometryClipmapHeightStamp stamp;
    uint64_t coverageVersion;
    TerraWeaveClipmapDiagnosticScope scope;
    render::LumaWeavePostProcess& post;
    render::GeometryClipmapHeightPages& pages;
    uint64_t sceneToken;
    size_t maxTriangles=render::GiGpuBvh::kMaxTriangles;
    render::GiGpuPagedCasterPacket* paged=nullptr;
    render::RtDeform* deform=nullptr;
    render::GeometryClipmapMaskedSettings settings{};
    render::TerrainControlPbrLease material{};
    render::TerrainControlFeedbackCapture feedback{};
    TerraWeaveMixedLumaEmbeddedOwners embedded{};
};
}

namespace aiverse::world {
inline terraweave::TerraWeaveMixedLumaSceneResult WorldScene::draw(
        render::Renderer3D& renderer,Cell origin,int size,const terraweave::NativeTerrainSceneFrame& frame) {
    auto scope=frame.scope;
    auto settings=frame.settings;
    const auto& policy=geometryClipmapManifest();
    scope.diagnosticScene=policy&&policy->mode!=render::GeometryClipmapRouteMode::Disabled&&
        frame.gpu&&frame.gpu->settings()==policy->topology;
    if(scope.diagnosticScene)settings.route.mode=policy->mode;
    else scope.opaqueSunAndLumaReceiversOnly=false;
    const auto result=terraweave::drawTerraWeaveMixedLumaScene(frame.device,*this,frame.terrain,frame.authoring,
        renderer,frame.geometry,frame.owners,frame.remainingOwnersCurrent,origin,size,frame.gpu,frame.view,
        frame.stamp,frame.coverageVersion,scope,frame.post,frame.pages,frame.sceneToken,frame.maxTriangles,
        frame.paged,frame.deform,settings,frame.material,frame.feedback,frame.embedded);
    clipmapLastFrame_=GeometryClipmapFrameStatus{frame.sceneToken,result.submitted,result.rosterBound,
        result.terrain==terraweave::TerraWeaveClipmapDiagnosticResult::ClipmapAndFallback,
        result.terrainReliefVisibilityBound,result.modelDisplacedReceiversBound};
    return result;
}
}
