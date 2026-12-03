// Frame preparation for asset-time imported MACRO terrain materials.
// Independent of Renderer3D and scene callbacks; uses the existing
// material/phase/control and geometry atlas owners.
#pragma once
#include "engine/render/GeometryClipmapGpuRenderer.h"
#include "engine/render/TerrainControlMacroAssetPublication.h"

namespace aiverse::render {
struct GeometryClipmapImportedViewSettings {
    float heightBlendStrength=2.f;
    uint8_t macroDetailCap=3;
    std::optional<TerrainDisplacementSettings> displacement;
    size_t maxHeightTexels=kGeometryClipmapMaxHeightTexels;
};
struct GeometryClipmapImportedView {
    TerrainMacroAssetLease assets;
    TerrainControlPbrLease material;
    GeometryClipmapGpuLease geometry;
    bool displacementRequested=false;
    bool displacementApplied=false;
};

// Frame preparation consumes only the immutable asset publication. The
// normal solve, relief upload and exact red-byte proof happened earlier.
// Reuse the previous exact material/displacement generation for a stationary
// observer; never reuse it across a changed source stamp, origin or palette.
// No terrain ownership is transferred until the existing diagnostic
// submission/coverage barrier accepts the prepared pair.
inline std::optional<GeometryClipmapImportedView> prepareGeometryClipmapImportedView(
        gfx::Device& d,GeometryClipmapGpuRenderer& gpu,GeometryClipmapHeightPages& pages,
        const GeometryClipmapPlan& plan,uint64_t observerId,const TerrainControlMap& control,
        const std::shared_ptr<TerrainControlAtlasPool>& atlasOwner,const TerrainControlAtlasLease& atlas,
        const std::shared_ptr<TerrainControlPhasePool>& phaseOwner,
        const TerrainMacroAssetLease& assets,GeometryClipmapRenderOriginCm origin,
        GeometryClipmapImportedViewSettings settings={},
        const std::shared_ptr<TerrainControlFarPool>& farOwner={},const TerrainControlFarLease& farControl={},
        const GeometryClipmapImportedView* previous=nullptr){
    if(!assets||!assets->material||!observerId||!d.gpuHealthy()||
       !d.gpuSubmissionFence()||!d.canUpdateSharedBuffers()||
       !atlasOwner||!atlasOwner->owns(atlas)||atlas->observerId!=observerId||
       atlas->window.source!=&control||atlas->window.stamp!=control.stamp()||
       control.palette()!=assets->terrainPalette||!phaseOwner||
       settings.macroDetailCap>3||!std::isfinite(settings.heightBlendStrength)||
       settings.heightBlendStrength<0.f||settings.heightBlendStrength>8.f||
       settings.maxHeightTexels>kGeometryClipmapMaxHeightTexels)return {};
    TerrainControlPbrLease material;
    if(previous&&previous->assets==assets&&previous->material){
        const auto& p=previous->material;
        // A missing Auto VT lease may become available; prepare again
        // rather than permanently pinning a prior direct fallback.
        const bool sameTextureMode=assets->material->textureMode==TerrainControlTextureMode::Direct?
            !p->virtualTexture:terrainControlVirtualCurrent(p->virtualTexture);
        const uint8_t cap=assets->material->macroPalette?settings.macroDetailCap:0;
        if(p->atlasOwner==atlasOwner&&p->atlas==atlas&&p->phaseOwner==phaseOwner&&
           p->assets==assets->material&&p->farOwner==farOwner&&p->farControl==farControl&&
           p->macroDetailCap==cap&&p->uniforms.params[0]==settings.heightBlendStrength&&
           sameTextureMode&&terrainControlPbrMatches(p,origin,observerId))material=p;
    }
    if(!material)material=prepareTerrainControlPbr(d,control,atlasOwner,atlas,phaseOwner,
        assets->material,origin,settings.heightBlendStrength,farOwner,farControl,settings.macroDetailCap);
    if(!material)return {};
    GeometryClipmapDisplacementLease displacement;
    if(settings.displacement){
        const auto old=previous&&previous->geometry?previous->geometry->displacement:GeometryClipmapDisplacementLease{};
        displacement=prepareTerrainMacroAssetDisplacement(plan,observerId,material,
            assets,*settings.displacement,old);
    }
    auto geometry=gpu.prepare(d,pages,observerId,plan,settings.maxHeightTexels,displacement);
    // Optional displacement cannot suppress the canonical geometry.
    // Retry only before registration and only on a healthy Device.
    if(!geometry&&displacement&&d.gpuHealthy())
        geometry=gpu.prepare(d,pages,observerId,plan,settings.maxHeightTexels);
    if(!geometry)return {};
    return GeometryClipmapImportedView{assets,material,geometry,bool(settings.displacement),
        bool(geometry->displacement)};
}
} // namespace aiverse::render
