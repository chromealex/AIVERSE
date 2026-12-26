#include "Renderer3D.h"

namespace aiverse::render {

bool CustomDrawQueue::drawCheckedSurfaceReceivers(Renderer3D& r, const PostProcess* post, CheckedSurfaceReceiverPlan plan, std::function<bool(gfx::Device&)> colour, std::function<bool(gfx::Device&)> material, std::function<bool(gfx::Device&)> surface) {
    if(!post||!plan.valid()||post->planCheckedSurfaceReceivers(plan.geometryRevision)!=plan||
       !colour||!material||!surface||r.submissions_.modelSubmissionMainEncoded()||
       customOpaque_.size()>=macro::maxSelectedOpaqueCommands||
       !checkedReceiverFrame_.begin(plan))return false;
    checkedReceiverPost_=post;
    auto wrap=[this,&r](CheckedSurfacePass pass,std::function<bool(gfx::Device&)> fn){
        return [this,&r,pass,fn=std::move(fn)](gfx::Device& d){
            // If the negotiated target is not HDR, these pipelines
            // cannot safely encode. Failure stays a diagnostic error.
            const bool ok=r.hdrFrame_&&fn(d)&&d.gpuHealthy();
            checkedReceiverFrame_.encoded(pass,ok&&r.post_==checkedReceiverPost_);
            if(!ok||r.post_!=checkedReceiverPost_)++customAuxiliaryStats_.receiverFailed;
            ++customAuxiliaryStats_.receiverAttempted;
        };
    };
    r.drawCustomOpaque(wrap(CheckedSurfacePass::Colour,std::move(colour)));
    r.drawCustomMaterialReceiver(wrap(CheckedSurfacePass::Material,std::move(material)));
    r.drawCustomSurfaceReceiver(wrap(CheckedSurfacePass::Surface,std::move(surface)));
    return true;
}

bool CustomDrawQueue::drawOpaqueChecked(Renderer3D& r, std::function<bool(gfx::Device&)> fn) {
    if(!fn||r.submissions_.modelSubmissionMainEncoded()||customOpaque_.size()>=macro::maxSelectedOpaqueCommands)return false;
    r.drawCustomOpaque([this,fn=std::move(fn)](gfx::Device& d){
        ++customAuxiliaryStats_.opaqueAttempted;
        if(!fn(d)||!d.gpuHealthy())++customAuxiliaryStats_.opaqueFailed;
    });
    return true;
}

bool CustomDrawQueue::drawStaticSurfaceOpaque(Renderer3D& r, const PostProcess* post, StaticSurfaceHistoryKey key, std::function<bool(gfx::Device&)> fn) {
    if(!post||!post->supportsStaticSurfaceHistory()||!fn||r.submissions_.modelSubmissionMainEncoded()||
       (staticSurfacePost_&&staticSurfacePost_!=post))return false;
    const auto id=staticSurfaceFrame_.add(std::move(key));if(!id)return false;
    staticSurfacePost_=post;
    r.drawCustomOpaque([this,&r,id=*id,fn=std::move(fn)](gfx::Device& d){
        const bool ok=fn(d);
        staticSurfaceFrame_.encoded(id,ok&&d.gpuHealthy()&&r.hdrFrame_&&r.post_==staticSurfacePost_);
    });
    return true;
}

bool CustomDrawQueue::drawOpaqueReplayable(Renderer3D& r, Renderer3D::ReplayableCustomOpaqueDraw draw, Renderer3D::ReplayableCustomOpaqueBind bind) {
    if(!draw||!bind||r.submissions_.modelSubmissionMainEncoded()||
       customOpaque_.size()>=macro::maxSelectedOpaqueCommands)return false;
    customOpaque_.push_back({{},std::move(draw),std::move(bind)});return true;
}

void CustomDrawQueue::clearScene() noexcept {
    custom_.clear();customOpaque_.clear();customShadow_.clear();
    sunVsmRoadOverlayCount_=sunVsmGroundOverlayCount_=sunVsmGameplayOverlayCount_=0;
    customMaterialReceiver_.clear();customSurfaceReceiver_.clear();
    customSpotShadow_.clear();customPlanarMirror_.clear();customAuxiliaryStats_={};
    customAoReplays_.clear();customAoCertifiedOpaque_=0;customAoReplayFailed_=false;
    staticSurfaceFrame_.clear();staticSurfacePost_=nullptr;
    checkedReceiverFrame_.clear();checkedReceiverPost_=nullptr;
    displayDraws_.clear();
}

} // namespace aiverse::render
