// Diagnostic Renderer3D adapter using existing opaque and sun-shadow hooks.
// Optional direct-array PBR uses the canonical sun shadow receiver. It
// does not switch WorldScene terrain ownership. Optional explicit material/
// surface receivers, spot casters and explicit planar mirrors reuse ordinary
// geometry. Explicit static temporal mode uses canonical camera motion
// only. Explicit local-light mode uses the canonical LightSystem PBR path.
// Independent GI/RT, moving-surface motion, analytical MACRO light replay
// and water/probe capture parity are not supplied. Host must explicitly
// certify its diagnostic scope and matching main-pass format.
#pragma once
#include "engine/render/TerrainControlVirtualFeedback.h"
#include "engine/render/GeometryClipmapMacroReplay.h"
#include "engine/render/GeometryClipmapImportedView.h"
#include "engine/render/GeometryClipmapTemporalHistory.h"

namespace aiverse::render {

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
        TerrainControlFeedbackCapture feedback={},uint8_t receiverMask=0,
        GeometryClipmapAuxiliaryPasses auxiliary={},const PostProcess* temporalPost=nullptr,
        uint64_t coverageVersion=0,int64_t coverageTileSpanCm=0,
        bool localLighting=false,const PostProcess* localLightingPost=nullptr,
        const PostProcess* checkedReceiverPost=nullptr,uint64_t checkedReceiverGeometryRevision=0) {
    if(!owner||!owner->owns(view)||view->bakedMorph||owner->colourFormat()!=mainPassFormat)
        return false;
    const auto vp=geometryClipmapMatrix(renderer.viewProj());
    for(uint32_t i=0;i<view->window.plan.count;++i)
        (void)makeGeometryClipmapDrawUniforms(view->window.plan,i,vp,origin,morphCells,colour);
    if(view->displacement&&!material)return false;
    if(bool(checkedReceiverPost)!=bool(checkedReceiverGeometryRevision))return false;
    if(checkedReceiverPost){
        if(receiverMask!=kGeometryClipmapReceivers||auxiliary.any()||temporalPost||localLighting||localLightingPost||
           !owner->prepareCheckedReceivers(view,material,origin))return false;
        const auto plan=checkedReceiverPost->planCheckedSurfaceReceivers(checkedReceiverGeometryRevision);
        const auto makePass=[owner,view,&renderer,origin,morphCells,colour,material](GeometryClipmapGpuPass pass){
            return [owner,view,&renderer,origin,morphCells,colour,material,pass](gfx::Device& d){
                return owner->draw(d,view,geometryClipmapMatrix(renderer.viewProj()),origin,
                    pass,morphCells,colour,material,[&renderer]{renderer.bindCustomSunFrame();});
            };
        };
        if(!renderer.drawCheckedSurfaceReceivers(checkedReceiverPost,plan,
            makePass(GeometryClipmapGpuPass::ReceiverColour),
            makePass(GeometryClipmapGpuPass::MaterialReceiver),
            makePass(GeometryClipmapGpuPass::SurfaceReceiver)))return false;
    }else if(receiverMask){if(!owner->prepareReceivers(view,material,origin,receiverMask))return false;}
    else if(material&&!owner->preparePbr(view,material,origin))return false;
    if(auxiliary.any()&&!owner->prepareAuxiliary(view,material,origin,auxiliary))return false;
    if(localLightingPost&&!localLighting)return false;
    if(localLighting){
        if(temporalPost||receiverMask||!renderer.lights.rasterSurfaceLightingAvailable()||
           (localLightingPost&&(!localLightingPost->active()||!localLightingPost->supportsLegacyLocalSurfaceLighting()))||
           !owner->prepareLocalLighting(view,material,origin))return false;
        if(!renderer.drawCustomOpaqueChecked(
            [owner,view,&renderer,origin,morphCells,colour,material,localLightingPost,mainPassFormat](gfx::Device& d){
                if(!renderer.customLocalSurfaceLightingAllowed(localLightingPost,mainPassFormat))return false;
                const auto light=captureGeometryClipmapLocalLighting(d,renderer.lights);
                return light&&owner->draw(d,view,geometryClipmapMatrix(renderer.viewProj()),origin,
                    GeometryClipmapGpuPass::LocalLightsColour,morphCells,colour,material,
                    [&renderer]{renderer.bindCustomSunFrame();},nullptr,{},{},&*light);
            }))return false;
    }
    if(temporalPost){
        if(receiverMask||auxiliary.any()||!owner->prepareStaticTemporal(view,material,origin))return false;
        auto key=makeGeometryClipmapTemporalKey(owner,view,material,origin,morphCells,colour,castSunShadow,
                                               coverageVersion,coverageTileSpanCm);
        if(!key||!renderer.drawStaticSurfaceOpaque(temporalPost,std::move(*key),
            [owner,view,&renderer,origin,morphCells,colour,material](gfx::Device& d){
                return owner->draw(d,view,geometryClipmapMatrix(renderer.viewProj()),origin,
                    GeometryClipmapGpuPass::StaticColour,morphCells,colour,material,
                    [&renderer]{renderer.bindCustomSunFrame();});
            }))return false;
    }
    if(feedback.session&&material&&material->virtualTexture)
        (void)feedback.session->captureNext(*owner,view,material,vp,origin,
            feedback.sceneWidth,feedback.sceneHeight,{},morphCells);
    // Keep both the owner and atlas lease alive through frame callback
    // execution. Do not retain these callbacks beyond Renderer3D's lifetime.
    if(!checkedReceiverPost&&!localLighting&&!temporalPost&&!registerGeometryClipmapMacroReplay(renderer,owner,view,{},material,origin,morphCells,colour,!receiverMask&&!auxiliary.any()))
        renderer.drawCustomOpaque([owner,view,&renderer,origin,morphCells,colour,material](gfx::Device& d) {
        owner->draw(d,view,geometryClipmapMatrix(renderer.viewProj()),origin,
                    GeometryClipmapGpuPass::Colour,morphCells,colour,material,
                    [&renderer]{renderer.bindCustomSunFrame();});
    });
    if(receiverMask&&!checkedReceiverPost){
        const auto makeReceiver=[owner,view,&renderer,origin,morphCells,colour,material](GeometryClipmapGpuPass pass){
            return [owner,view,&renderer,origin,morphCells,colour,material,pass](gfx::Device& d){
                owner->draw(d,view,geometryClipmapMatrix(renderer.viewProj()),origin,
                    pass,morphCells,colour,material,[&renderer]{renderer.bindCustomSunFrame();});
            };
        };
        if(receiverMask&kGeometryClipmapMaterialReceiver)
            renderer.drawCustomMaterialReceiver(makeReceiver(GeometryClipmapGpuPass::MaterialReceiver));
        if(receiverMask&kGeometryClipmapSurfaceReceiver)
            renderer.drawCustomSurfaceReceiver(makeReceiver(GeometryClipmapGpuPass::SurfaceReceiver));
    }
    if(castSunShadow)
        renderer.drawCustomShadow([owner,view,&renderer,origin,morphCells,colour](gfx::Device& d) {
            // Renderer3D calculates the sun matrix before opening this pass.
            owner->draw(d,view,geometryClipmapMatrix(renderer.lightViewProj()),origin,
                        GeometryClipmapGpuPass::DepthOnly,morphCells,colour);
        });
    if(auxiliary.spotCaster)
        renderer.drawCustomSpotShadow([owner,view,&renderer,origin,morphCells,colour](gfx::Device& d){
            return owner->draw(d,view,geometryClipmapMatrix(renderer.lightViewProj()),origin,
                    GeometryClipmapGpuPass::SpotShadow,morphCells,colour);
        });
    if(auxiliary.planarMirror)
        renderer.drawCustomPlanarMirror([owner,view,&renderer,origin,morphCells,colour,material,localLighting,localLightingPost](gfx::Device& d,gfx::PixelFormat format){
            if(owner->colourFormat()!=format)return false;
            if(localLighting){
                if(!renderer.customLocalSurfaceLightingAllowed(localLightingPost,format))return false;
                const auto light=captureGeometryClipmapLocalLighting(d,renderer.lights);
                return light&&owner->draw(d,view,geometryClipmapMatrix(renderer.viewProj()),origin,
                    GeometryClipmapGpuPass::LocalLightsColour,morphCells,colour,material,
                    [&renderer]{renderer.bindCustomSunFrame();},nullptr,{},{},&*light);
            }
            return owner->draw(d,view,
                geometryClipmapMatrix(renderer.viewProj()),origin,GeometryClipmapGpuPass::MirrorColour,
                morphCells,colour,material,[&renderer]{renderer.bindCustomSunFrame();});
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
        TerrainControlFeedbackCapture feedback={},uint8_t receiverMask=0,
        GeometryClipmapAuxiliaryPasses auxiliary={},const PostProcess* temporalPost=nullptr,
        uint64_t coverageVersion=0,int64_t coverageTileSpanCm=0,
        bool localLighting=false,const PostProcess* localLightingPost=nullptr,
        const PostProcess* checkedReceiverPost=nullptr,uint64_t checkedReceiverGeometryRevision=0,
        const GeometryClipmapMacroGrainLease& checkedMacro={}) {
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
    if(bool(checkedReceiverPost)!=bool(checkedReceiverGeometryRevision)||(checkedMacro&&!checkedReceiverPost))return false;
    if(checkedReceiverPost){
        if(receiverMask!=kGeometryClipmapReceivers||auxiliary.any()||temporalPost||localLighting||localLightingPost||
           !owner->prepareCheckedReceivers(view,material,origin,!mask->transition.empty()))return false;
        if(checkedMacro){
            const auto cameraView=renderer.camera().view();
            const auto toward=normalize(float3{cameraView.at(2,0),cameraView.at(2,1),cameraView.at(2,2)});
            if(checkedMacro->projection!=vp||checkedMacro->orthographic!=renderer.camera().ortho||
               checkedMacro->towardCamera.x!=toward.x||checkedMacro->towardCamera.y!=toward.y||
               checkedMacro->towardCamera.z!=toward.z||
               !owner->prepareCheckedMacroReceivers(view,material,origin,checkedMacro,!mask->transition.empty()))return false;
        }
        const auto plan=checkedReceiverPost->planCheckedSurfaceReceivers(checkedReceiverGeometryRevision);
        const auto makePass=[owner,view,mask,&renderer,origin,colour,material,checkedMacro](GeometryClipmapGpuPass pass){
            return [owner,view,mask,&renderer,origin,colour,material,checkedMacro,pass](gfx::Device& d){
                const auto current=geometryClipmapMatrix(renderer.viewProj());
                if(checkedMacro){
                    const auto cameraView=renderer.camera().view();
                    const auto toward=normalize(float3{cameraView.at(2,0),cameraView.at(2,1),cameraView.at(2,2)});
                    if(current!=checkedMacro->projection||checkedMacro->orthographic!=renderer.camera().ortho||
                       checkedMacro->towardCamera.x!=toward.x||checkedMacro->towardCamera.y!=toward.y||
                       checkedMacro->towardCamera.z!=toward.z)return false;
                }
                return owner->drawMasked(d,view,*mask,current,origin,
                    pass,colour,material,[&renderer]{renderer.bindCustomSunFrame();},nullptr,{},checkedMacro);
            };
        };
        if(!renderer.drawCheckedSurfaceReceivers(checkedReceiverPost,plan,
            makePass(GeometryClipmapGpuPass::ReceiverColour),
            makePass(GeometryClipmapGpuPass::MaterialReceiver),
            makePass(GeometryClipmapGpuPass::SurfaceReceiver)))return false;
    }else if(receiverMask){if(!owner->prepareReceivers(view,material,origin,receiverMask,!mask->transition.empty()))return false;}
    else if(material&&!owner->preparePbr(view,material,origin,!mask->transition.empty()))return false;
    if(auxiliary.any()&&!owner->prepareAuxiliary(view,material,origin,auxiliary,!mask->transition.empty()))return false;
    if(localLightingPost&&!localLighting)return false;
    if(localLighting){
        if(temporalPost||receiverMask||!renderer.lights.rasterSurfaceLightingAvailable()||
           (localLightingPost&&(!localLightingPost->active()||!localLightingPost->supportsLegacyLocalSurfaceLighting()))||
           !owner->prepareLocalLighting(view,material,origin,!mask->transition.empty()))return false;
        if(!renderer.drawCustomOpaqueChecked(
            [owner,view,mask,&renderer,origin,colour,material,localLightingPost,mainPassFormat](gfx::Device& d){
                if(!renderer.customLocalSurfaceLightingAllowed(localLightingPost,mainPassFormat))return false;
                const auto light=captureGeometryClipmapLocalLighting(d,renderer.lights);
                return light&&owner->drawMasked(d,view,*mask,geometryClipmapMatrix(renderer.viewProj()),origin,
                    GeometryClipmapGpuPass::LocalLightsColour,colour,material,
                    [&renderer]{renderer.bindCustomSunFrame();},nullptr,{},{},&*light);
            }))return false;
    }
    if(temporalPost){
        if(receiverMask||auxiliary.any()||!owner->prepareStaticTemporal(view,material,origin,!mask->transition.empty()))return false;
        auto key=makeGeometryClipmapTemporalKey(owner,view,material,origin,mask->morphCells,colour,castSunShadow,
                                               coverageVersion,coverageTileSpanCm,mask);
        if(!key||!renderer.drawStaticSurfaceOpaque(temporalPost,std::move(*key),
            [owner,view,mask,&renderer,origin,colour,material](gfx::Device& d){
                return owner->drawMasked(d,view,*mask,geometryClipmapMatrix(renderer.viewProj()),origin,
                    GeometryClipmapGpuPass::StaticColour,colour,material,[&renderer]{renderer.bindCustomSunFrame();});
            }))return false;
    }
    if(feedback.session&&material&&material->virtualTexture)
        (void)feedback.session->captureNext(*owner,view,material,vp,origin,
            feedback.sceneWidth,feedback.sceneHeight,mask);
    if(!checkedReceiverPost&&!localLighting&&!temporalPost&&!registerGeometryClipmapMacroReplay(renderer,owner,view,mask,material,origin,mask->morphCells,colour,!receiverMask&&!auxiliary.any()))
        renderer.drawCustomOpaque([owner,view,mask,&renderer,origin,colour,material](gfx::Device& d){
        owner->drawMasked(d,view,*mask,geometryClipmapMatrix(renderer.viewProj()),origin,
                         GeometryClipmapGpuPass::Colour,colour,material,
                         [&renderer]{renderer.bindCustomSunFrame();});
    });
    if(receiverMask&&!checkedReceiverPost){
        const auto makeReceiver=[owner,view,mask,&renderer,origin,colour,material](GeometryClipmapGpuPass pass){
            return [owner,view,mask,&renderer,origin,colour,material,pass](gfx::Device& d){
                owner->drawMasked(d,view,*mask,geometryClipmapMatrix(renderer.viewProj()),origin,
                    pass,colour,material,[&renderer]{renderer.bindCustomSunFrame();});
            };
        };
        if(receiverMask&kGeometryClipmapMaterialReceiver)
            renderer.drawCustomMaterialReceiver(makeReceiver(GeometryClipmapGpuPass::MaterialReceiver));
        if(receiverMask&kGeometryClipmapSurfaceReceiver)
            renderer.drawCustomSurfaceReceiver(makeReceiver(GeometryClipmapGpuPass::SurfaceReceiver));
    }
    if(castSunShadow)
        renderer.drawCustomShadow([owner,view,mask,&renderer,origin,colour](gfx::Device& d){
            owner->drawMasked(d,view,*mask,geometryClipmapMatrix(renderer.lightViewProj()),origin,
                             GeometryClipmapGpuPass::DepthOnly,colour);
        });
    if(auxiliary.spotCaster)
        renderer.drawCustomSpotShadow([owner,view,mask,&renderer,origin,colour](gfx::Device& d){
            return owner->drawMasked(d,view,*mask,geometryClipmapMatrix(renderer.lightViewProj()),origin,
                    GeometryClipmapGpuPass::SpotShadow,colour);
        });
    if(auxiliary.planarMirror)
        renderer.drawCustomPlanarMirror([owner,view,mask,&renderer,origin,colour,material,localLighting,localLightingPost](gfx::Device& d,gfx::PixelFormat format){
            if(owner->colourFormat()!=format)return false;
            if(localLighting){
                if(!renderer.customLocalSurfaceLightingAllowed(localLightingPost,format))return false;
                const auto light=captureGeometryClipmapLocalLighting(d,renderer.lights);
                return light&&owner->drawMasked(d,view,*mask,geometryClipmapMatrix(renderer.viewProj()),origin,
                    GeometryClipmapGpuPass::LocalLightsColour,colour,material,
                    [&renderer]{renderer.bindCustomSunFrame();},nullptr,{},{},&*light);
            }
            return owner->drawMasked(d,view,*mask,
                geometryClipmapMatrix(renderer.viewProj()),origin,GeometryClipmapGpuPass::MirrorColour,
                colour,material,[&renderer]{renderer.bindCustomSunFrame();});
        });
    return true;
}

} // namespace aiverse::render
