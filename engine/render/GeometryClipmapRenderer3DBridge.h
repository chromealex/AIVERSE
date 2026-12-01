// Diagnostic Renderer3D adapter using existing opaque and sun-shadow hooks.
// Optional direct-array PBR uses the canonical sun shadow receiver. It
// does not switch WorldScene terrain ownership or provide all GI/RT,
// motion, spot-shadow or capture replay parity. Host must explicitly
// certify its diagnostic scope and matching main-pass format.
#pragma once
#include "engine/render/TerrainControlVirtualFeedback.h"
#include "engine/render/GeometryClipmapMacroReplay.h"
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

inline std::array<float,16> geometryClipmapMatrix(const mat4& matrix) {
    std::array<float,16> out{};
    std::copy_n(matrix.m,16,out.begin());
    return out;
}

inline bool submitGeometryClipmapDiagnostic(Renderer3D& renderer,
        const std::shared_ptr<GeometryClipmapGpuRenderer>& owner,
        const GeometryClipmapGpuLease& view,
        GeometryClipmapRenderOriginCm origin,
        gfx::PixelFormat mainPassFormat,
        bool castSunShadow=true,float morphCells=2.f,
        std::array<float,3> colour={0.28f,0.36f,0.19f},
        const TerrainControlPbrLease& material={},
        TerrainControlFeedbackCapture feedback={}) {
    if(!owner||!owner->owns(view)||owner->colourFormat()!=mainPassFormat)
        return false;
    const auto vp=geometryClipmapMatrix(renderer.viewProj());
    for(uint32_t i=0;i<view->window.plan.count;++i)
        (void)makeGeometryClipmapDrawUniforms(view->window.plan,i,vp,origin,morphCells,colour);
    if(view->displacement&&!material)return false;
    if(material&&!owner->preparePbr(view,material,origin))return false;
    if(feedback.session&&material&&material->virtualTexture)
        (void)feedback.session->captureNext(*owner,view,material,vp,origin,
            feedback.sceneWidth,feedback.sceneHeight,{},morphCells);
    // Keep both the owner and atlas lease alive through frame callback
    // execution. Do not retain these callbacks beyond Renderer3D's lifetime.
    if(!registerGeometryClipmapMacroReplay(renderer,owner,view,{},material,origin,morphCells,colour))
        renderer.drawCustomOpaque([owner,view,&renderer,origin,morphCells,colour,material](gfx::Device& d) {
        owner->draw(d,view,geometryClipmapMatrix(renderer.viewProj()),origin,
                    GeometryClipmapGpuPass::Colour,morphCells,colour,material,
                    [&renderer]{renderer.bindCustomSunFrame();});
    });
    if(castSunShadow)
        renderer.drawCustomShadow([owner,view,&renderer,origin,morphCells,colour](gfx::Device& d) {
            // Renderer3D calculates the sun matrix before opening this pass.
            owner->draw(d,view,geometryClipmapMatrix(renderer.lightViewProj()),origin,
                        GeometryClipmapGpuPass::DepthOnly,morphCells,colour);
        });
    return true; // registered, not GPU acceptance
}

inline bool submitGeometryClipmapMaskedDiagnostic(Renderer3D& renderer,
        const std::shared_ptr<GeometryClipmapGpuRenderer>& owner,
        const GeometryClipmapGpuLease& view,
        const std::shared_ptr<const GeometryClipmapMaskedPlan>& mask,
        GeometryClipmapRenderOriginCm origin,gfx::PixelFormat mainPassFormat,
        bool castSunShadow=true,std::array<float,3> colour={0.28f,0.36f,0.19f},
        const TerrainControlPbrLease& material={},
        TerrainControlFeedbackCapture feedback={}) {
    if(!owner||!mask||!owner->ownsMasked(view,*mask)||owner->colourFormat()!=mainPassFormat)
        return false;
    const auto vp=geometryClipmapMatrix(renderer.viewProj());
    for(uint32_t i=0;i<view->window.plan.count;++i)
        (void)makeGeometryClipmapDrawUniforms(view->window.plan,i,vp,origin,
                                              mask->morphCells,colour,mask->tileSpanCm);
    // Resolve every resource before registering draws and allowing the
    // caller to suppress fallback tiles. A rejected upload keeps fallback.
    if(!owner->prepareMasked(view,mask))return false;
    if(view->displacement&&!material)return false;
    if(material&&!owner->preparePbr(view,material,origin,!mask->transition.empty()))return false;
    if(feedback.session&&material&&material->virtualTexture)
        (void)feedback.session->captureNext(*owner,view,material,vp,origin,
            feedback.sceneWidth,feedback.sceneHeight,mask);
    if(!registerGeometryClipmapMacroReplay(renderer,owner,view,mask,material,origin,mask->morphCells,colour))
        renderer.drawCustomOpaque([owner,view,mask,&renderer,origin,colour,material](gfx::Device& d){
        owner->drawMasked(d,view,*mask,geometryClipmapMatrix(renderer.viewProj()),origin,
                         GeometryClipmapGpuPass::Colour,colour,material,
                         [&renderer]{renderer.bindCustomSunFrame();});
    });
    if(castSunShadow)
        renderer.drawCustomShadow([owner,view,mask,&renderer,origin,colour](gfx::Device& d){
            owner->drawMasked(d,view,*mask,geometryClipmapMatrix(renderer.lightViewProj()),origin,
                             GeometryClipmapGpuPass::DepthOnly,colour);
        });
    return true;
}

} // namespace aiverse::render
