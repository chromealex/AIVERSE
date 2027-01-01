// Virtual shadow maps of the forward renderer (Renderer3DVirtualShadows.h).
#include "Renderer3D.h"
#include "VirtualShadowSurfaceLights.h"
#include "Renderer3DDrawUniforms.h"
#include "Renderer3DFrameUniforms.h"
#include "SunShadowReceiverFeedback.h"
#include "VirtualShadowLocalFeedback.h"
#include "SunShadowCasterPages.h"
#include "VirtualShadowLocalCasterPages.h"
#include "VirtualShadowLightRegistry.h"
#include "LumaWeaveShadowGpuPacket.h"
#include "shaders/generated/page_views.h"
#include "SunShadowSampling.h"
#include "engine/render/shaders/generated/lit.h"
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <span>
#include <string>
#include <utility>
#include <vector>
#include "SunShadowBakedSource.h"
#include "SunShadowVertexStreamSource.h"
#include "ModelSamplingPolicy.h"
#include "Animation.h"
#include "ModelVisibility.h"
#include "ModelHostRigidLod.h"
#include "StrataGpuCulling.h"
#include "StrataMetalIcbProbe.h"
#include "StrataPortableRender.h"
#include "StrataMetalIcbRoster.h"
#include "ModelVertexStreamOverride.h"
#include <limits>
#include "Renderer3DModelDetails.h"
#include "Renderer3DModelShadowChecks.h"

namespace nemi::render {
using namespace model_detail;
using renderer3d_detail::DrawUniforms;
using renderer3d_detail::FrameUniforms;
using renderer3d_detail::SunVsmExtendedFrameUniforms;

bool VirtualShadowPass::setSunVsmAudience(Renderer3D& r, const SunVsmAudience& scope){
    if(!scope.unrestricted()||scope.layers!=r.visibilityMask_||sunVsmBorrowRequested_||sunVsmCasterRequested_||
       sunVsmFeedbackEpoch_||localVsmFeedbackEpoch_||r.submissions_.modelDrawInvocation()||
       !r.modelItems_.empty()||!r.items_.empty()||r.submissions_.modelSubmissionMainEncoded())return false;
    sunVsmAudience_=scope;return true;
}

std::weak_ptr<const SunVsmPagePublication> VirtualShadowPass::publishSunVsmForViews(Renderer3D& r, uint64_t ownerPublication){
    if(!r.dev_||!sunVsmLightingStats_.admitted||sunVsmBorrowRequested_||sunVsmAudienceChanged_||
       !sunVsmCasterPages_||!sunVsmReceiverFeedback_||!r.dev_->gpuHealthy())return {};
    const auto& projection=sunVsmReceiverFeedback_->projection();
    if(projection.audience!=sunVsmAudience_||projection.worldEpoch!=sunVsmCasterEpoch_)return {};
    return sunVsmCasterPages_->publishForViews(*r.dev_,projection,ownerPublication);
}

bool VirtualShadowPass::requestBorrowedSunVsmLighting(Renderer3D& r, std::weak_ptr<const SunVsmPagePublication> source,
        const SunVsmAudience& audience,uint64_t ownerPublication,uint64_t worldEpoch){
    auto publication=source.lock();
    if(!r.dev_||!publication||!publication->readable(*r.dev_,audience,ownerPublication,worldEpoch)||
       !r.dev_->gpuHealthy()||!r.geometryMainView_||r.auxiliaryModelPass_||r.sunShadow_.quality()!=ShadowQuality::High||
       sunVsmColourRequested_||sunVsmCasterRequested_||localVsmCasterRequested_||
       r.sunShadow_.hwShadowCompare()||Renderer3D::mobileGlslBackend(*r.dev_)||r.cpuBatches_.modelMultiDrawEnabled()||r.gpuDraws_.gpuAuthoredDrawEnabled()||
       r.dev_->maxUniformBytes()<sizeof(SunVsmExtendedFrameUniforms)||
       r.dev_->maxFragmentTextureSlots()<=(publication->binding.split()?kSunVsmDynamicTableSlot:kSunVsmPageTableSlot)||
       !Renderer3D::vsmBackend(*r.dev_)||
       !setSunVsmAudience(r, audience))return false;
    sunVsmBorrowed_=std::move(source);sunVsmBorrowRequested_=true;
    sunVsmBorrowOwner_=ownerPublication;sunVsmBorrowEpoch_=worldEpoch;
    sunVsmSplitRequested_=publication->binding.split();
    sunVsmColourRequested_=true;sunVsmLightingStats_.requested=true;
    return true;
}

bool VirtualShadowPass::requestCheckedBorrowedSunVsmLighting(Renderer3D& r, std::weak_ptr<const SunVsmPagePublication> source,
        const SunVsmAudience& audience,uint64_t ownerPublication,uint64_t worldEpoch,uint64_t alphaEpoch){
    auto publication=source.lock();
    if(!r.dev_||!publication||!publication->cohort.valid()||!sunVsmCasterPages_||
       !sunVsmCasterPages_->sameFenceOwner(*r.dev_)||!sunVsmCasterPages_->ownsPublication(*publication)||r.modelLod_.modelLodEnabled())return false;
    const bool fixedTerrain=publication->cohort.hasFixedTerrain();
    if(fixedTerrain&&!sunVsmFixedTerrainEye(r.cam_.eye()))return false;
    if(!requestBorrowedSunVsmLighting(r, source,audience,ownerPublication,worldEpoch))return false;
    sunVsmFixedTerrainBase_=fixedTerrain;
    sunVsmBorrowChecked_=true;sunVsmBorrowMatched_=false;
    sunVsmCasterEpoch_=worldEpoch;sunVsmAlphaEpoch_=alphaEpoch;
    // Reuse the reset write-side CPU roster, but never update/allocate atlas.
    sunVsmCasterCollecting_=true;return true;
}

std::shared_ptr<const SunVsmPagePublication> VirtualShadowPass::currentBorrowedSunVsm(const Renderer3D& r)const{
    if(!sunVsmBorrowRequested_||(sunVsmBorrowChecked_&&!sunVsmBorrowMatched_)||!r.dev_||sunVsmAudienceChanged_||
       sunVsmAudience_.layers!=r.visibilityMask_||!r.dev_->gpuHealthy())return {};
    auto source=sunVsmBorrowed_.lock();
    if(!source||!source->readable(*r.dev_,sunVsmAudience_,sunVsmBorrowOwner_,sunVsmBorrowEpoch_)||
       !sunVsmFinitePoint(r.lighting.sunDir)||length(r.lighting.sunDir)<1e-6f||
       !std::isfinite(length(r.lighting.sunDir))||
       !sunVsmSamePoint(normalize(r.lighting.sunDir),source->projection.towardsSun))return {};
    return source;
}

bool VirtualShadowPass::setSunVsmSecondaryDemand(Renderer3D& r, const SunVsmSecondaryDemand& demand){
    if(!sunVsmCasterRequested_||!sunVsmCasterCollecting_||sunVsmBorrowRequested_||localVsmOnly_||
       sunVsmAudienceChanged_||!sunVsmAudience_.unrestricted()||!sunVsmAudience_.audience||
       r.submissions_.modelDrawInvocation()||!r.modelItems_.empty()||!r.items_.empty()||!r.customDraws_.customShadow().empty()||
       !r.customDraws_.customOpaque().empty()||r.submissions_.modelSubmissionMainEncoded()||!demand.bounded())return false;
    for(const auto& view:demand.views)if(view.sourceDevice!=r.dev_)return false;
    if(demand.views.empty()){sunVsmSecondaryDemand_.reset();return true;}
    try{sunVsmSecondaryDemand_=std::make_shared<const SunVsmSecondaryDemand>(demand);}
    catch(...){return false;}
    return true;
}

bool VirtualShadowPass::requestSecondarySunVsmFeedback(Renderer3D& r, std::shared_ptr<SunShadowReceiverFeedback> producer,
        const SunVsmAudience& audience,const SunVsmWorldBounds& bounds,uint64_t epoch){
    if(!r.dev_||!producer||!producer->ready()||!producer->belongsTo(*r.dev_)||
       producer==sunVsmReceiverFeedback_||!epoch||!bounds.valid()||!audience.audience||
       !audience.unrestricted()||audience.layers!=r.visibilityMask_||!r.geometryMainView_||
       r.auxiliaryModelPass_||sunVsmCasterRequested_||sunVsmFeedbackEpoch_||
       sunVsmSecondaryFeedback_||r.submissions_.modelDrawInvocation()||!r.items_.empty()||!r.modelItems_.empty()||
       !r.customDraws_.customShadow().empty()||!r.customDraws_.customOpaque().empty()||r.submissions_.modelSubmissionMainEncoded())return false;
    sunVsmSecondaryFeedback_=std::move(producer);sunVsmSecondaryFeedbackBounds_={true,bounds.lo,bounds.hi};
    sunVsmSecondaryFeedbackAudience_=audience;sunVsmSecondaryFeedbackEpoch_=epoch;return true;
}

bool VirtualShadowPass::setSunVsmSourceBounds(Renderer3D& r, float3 lo,float3 hi){
    if(!SunVsmWorldBounds{lo,hi}.valid())return false;
    if(sunVsmCasterRequested_||sunVsmFeedbackEpoch_)
        return sunVsmCasterRequested_&&sunVsmCasterCollecting_&&sunVsmSourceBounds_.set&&
            !r.submissions_.modelDrawInvocation()&&r.modelItems_.empty()&&r.items_.empty()&&
            r.customDraws_.customShadow().empty()&&r.customDraws_.customOpaque().empty()&&!r.submissions_.modelSubmissionMainEncoded()&&
            sunVsmSamePoint(lo,sunVsmSourceBounds_.lo)&&sunVsmSamePoint(hi,sunVsmSourceBounds_.hi);
    sunVsmSourceBounds_={true,lo,hi};return true;
}

bool VirtualShadowPass::requestSunVsmCasterPages(Renderer3D& r, uint64_t epoch,uint64_t alphaEpoch,bool split,int pageJobs) {
    if(!epoch||!r.dev_||!Renderer3D::vsmBackend(*r.dev_)||!r.dev_->supportsPersistentDepthAtlas()||
       sunVsmBorrowRequested_||!sunVsmAudience_.unrestricted()||sunVsmAudienceChanged_||sunVsmAudience_.layers!=r.visibilityMask_||
       !r.geometryMainView_||r.auxiliaryModelPass_||(!r.sunShadow_.hasShadowBounds()&&!sunVsmSourceBounds_.set)||
       r.sunShadow_.quality()!=ShadowQuality::High||r.submissions_.modelDrawInvocation()||!r.modelItems_.empty()||
       !r.items_.empty()||!r.customDraws_.customShadow().empty()||!r.customDraws_.customOpaque().empty()||r.submissions_.modelSubmissionMainEncoded()||
       sunVsmCasterRequested_)return false;
    const auto source=sunVsmSourceBounds_.set?sunVsmSourceBounds_:r.shadowBoundsState();
    const SunVsmWorldBounds envelope{source.lo,source.hi};
    if(!envelope.valid())return false;
    sunVsmSourceBounds_=source;
    if(!sunVsmCasterPages_)sunVsmCasterPages_=std::make_shared<SunVsmCasterPages>(vsmDirectionalPhysicalPages_);
    sunVsmCasterPages_->begin();
    sunVsmCasterRequested_=sunVsmCasterCollecting_=true;sunVsmCasterEpoch_=epoch;sunVsmAlphaEpoch_=alphaEpoch;sunVsmSplitRequested_=split;
    sunVsmPageJobs_=clampSunVsmPageJobs(pageJobs);
    r.requestSunVsmReceiverFeedback(epoch);
    return true;
}

bool VirtualShadowPass::configureVirtualShadowPagePools(int totalPages,int directionalPerDomain,int localPages){
    if(sunVsmCasterPages_||localVsmCasterPages_)return false;
    const VirtualShadowPoolBudget budget{totalPages,directionalPerDomain,localPages};
    if(!budget.valid())return false;
    vsmDirectionalPhysicalPages_=directionalPerDomain;vsmLocalPhysicalPages_=localPages;
    return true;
}

bool VirtualShadowPass::requestLocalVsmCasterPages(Renderer3D& r, uint64_t epoch,uint64_t alphaEpoch,
        size_t faceBudget,int totalPageJobs){
    if(!epoch||!faceBudget||localVsmCasterRequested_||r.submissions_.modelDrawInvocation()||
       !r.modelItems_.empty()||!r.items_.empty()||r.submissions_.modelSubmissionMainEncoded())return false;
    const int jobs=clampSunVsmPageJobs(totalPageJobs);
    if(sunVsmCasterRequested_){
        if(!sunVsmCasterCollecting_||sunVsmCasterEpoch_!=epoch||
           sunVsmAlphaEpoch_!=alphaEpoch||sunVsmPageJobs_!=jobs)return false;
    }else{
        if(!requestSunVsmCasterPages(r, epoch,alphaEpoch,false,jobs))return false;
        localVsmOnly_=true;sunVsmFeedbackEpoch_=0;
    }
    localVsmCasterRequested_=true;
    r.requestLocalVsmReceiverFeedback(epoch,faceBudget);
    return true;
}

bool VirtualShadowPass::requestLocalVsmSurfaceLighting(Renderer3D& r, uint64_t epoch,uint64_t alphaEpoch,
        size_t faceBudget,int totalPageJobs){
    if(!r.dev_||!localVsmSurfaceSlotsFit(r.dev_->maxFragmentTextureSlots(),sunVsmColourRequested_)||
       r.dev_->maxUniformBytes()<sizeof(LocalVsmSurfaceUniforms)||
       !Renderer3D::vsmBackend(*r.dev_))return false;
    if(!requestLocalVsmCasterPages(r, epoch,alphaEpoch,faceBudget,totalPageJobs))return false;
    localVsmSurfaceRequested_=true;localVsmSurfaceStats_.requested=true;return true;
}

bool VirtualShadowPass::requestLocalVsmLumaCasterPages(Renderer3D& r, const LumaWeaveRegistry& sources,
        uint64_t epoch,uint64_t alphaEpoch,size_t faceBudget,int totalPageJobs,uint64_t geometryRevision){
    // Snapshot the authoritative Luma registry, never enqueue into legacy.
    std::shared_ptr<const LumaWeaveRegistry> snapshot;
    try{snapshot=std::make_shared<const LumaWeaveRegistry>(sources);}catch(...){return false;}
    if(!requestLocalVsmCasterPages(r, epoch,alphaEpoch,faceBudget,totalPageJobs))return false;
    localVsmLumaSources_=std::move(snapshot);localVsmLumaGeometryRevision_=geometryRevision;return true;
}

bool VirtualShadowPass::buildLumaVsmGpuPacket(const Renderer3D& r, const LumaGpuInputPacket& sources,uint64_t geometryRevision,
        LumaVsmGpuPacket& out)const{
    out={};
    if(!r.dev_||!r.dev_->gpuHealthy()||!r.geometryMainView_||r.auxiliaryModelPass_||
       r.lights.count()!=0||!localVsmLumaSources_||!localVsmCasterPages_||!geometryRevision||
       geometryRevision!=localVsmLumaGeometryRevision_||!sunVsmCasterEpoch_||
       !localVsmCasterPages_->stats().complete)return false;
    const auto fence=r.dev_->gpuSubmissionFence();
    const auto binding=localVsmCasterPages_->bindingForFrame(fence);
    return packLumaVsmGpuPacket(*localVsmLumaSources_,sources,binding,
        localVsmCasterPages_->projections(),
        {sunVsmCasterEpoch_,geometryRevision,sources.sourceRevision,fence},out);
}

bool VirtualShadowPass::sunVsmContainsSourceBounds(float3 lo,float3 hi)const noexcept {
    return sunVsmCasterCollecting_&&sunVsmSourceBounds_.set&&
        sunVsmContainsBounds({sunVsmSourceBounds_.lo,sunVsmSourceBounds_.hi},{lo,hi});
}

void VirtualShadowPass::rejectSunVsmCasterSource() noexcept {
    if(sunVsmCasterCollecting_&&sunVsmCasterPages_)
        sunVsmCasterPages_->roster().refuse(SunVsmCasterRefusal::Incomplete);
}

bool VirtualShadowPass::setSunVsmFixedTerrainBase(Renderer3D& r, bool enabled){
    if(sunVsmCasterRequested_||sunVsmCasterCollecting_||sunVsmBorrowRequested_||
       !r.items_.empty()||!r.modelItems_.empty()||!r.customDraws_.customOpaque().empty()||!r.customDraws_.customShadow().empty()||
       r.submissions_.modelDrawInvocation()||r.submissions_.modelSubmissionMainEncoded())return false;
    if(enabled&&(!r.dev_||!r.geometryMainView_||r.auxiliaryModelPass_||!sunVsmFixedTerrainEye(r.cam_.eye())))return false;
    sunVsmFixedTerrainBase_=enabled;return true;
}

bool VirtualShadowPass::addSunVsmTerrainCasterSource(Renderer3D& r, const SunVsmCasterDraw& record){
    if(!sunVsmCasterCollecting_||!sunVsmCasterPages_)return false;
    const auto eye=r.cam_.eye();
    if(!r.dev_||!r.geometryMainView_||r.auxiliaryModelPass_||
       record.layout!=SunVsmCasterLayout::Terrain||!record.valid()||
       record.terrainFence!=r.dev_->gpuSubmissionFence()||
       record.terrainFixedBase!=sunVsmFixedTerrainBase_||
       (record.terrainFixedBase?!sunVsmFixedTerrainEye(eye):
        !sunVsmSamePoint(eye,{record.terrainMorph[0],record.terrainMorph[1],record.terrainMorph[2]}))){
        rejectSunVsmCasterSource();return false;
    }
    return sunVsmCasterPages_->roster().add(record);
}

bool VirtualShadowPass::excludeSunVsmCasterSource(float3 lo,float3 hi) {
    if(!sunVsmCasterCollecting_||!sunVsmCasterPages_)return false;
    return sunVsmCasterPages_->roster().exclude({lo,hi});
}

bool VirtualShadowPass::requestSunVsmLighting(Renderer3D& r, uint64_t epoch,uint64_t alphaEpoch,bool split,int pageJobs) {
    if(!r.dev_||r.dev_->maxFragmentTextureSlots()<=(split?kSunVsmDynamicTableSlot:kSunVsmPageTableSlot)||
       r.dev_->maxUniformBytes()<sizeof(SunVsmExtendedFrameUniforms)||
       r.sunShadow_.hwShadowCompare()||Renderer3D::mobileGlslBackend(*r.dev_)||r.cpuBatches_.modelMultiDrawEnabled()||r.gpuDraws_.gpuAuthoredDrawEnabled())
        return false;
    if(!Renderer3D::vsmBackend(*r.dev_))return false;
    if(!requestSunVsmCasterPages(r, epoch,alphaEpoch,split,pageJobs))return false;
    sunVsmColourRequested_=true;sunVsmLightingStats_.requested=true;
    return true;
}

bool VirtualShadowPass::sunVsmColourResourcesCurrent(const Renderer3D& r)const {
    if(!sunVsmColourPass_||sunVsmAudienceChanged_||sunVsmAudience_.layers!=r.visibilityMask_||
       !r.dev_||!r.dev_->gpuHealthy()||!r.geometryMainView_||r.auxiliaryModelPass_||r.probes_.probeBakePass()||
       r.sunShadow_.quality()!=ShadowQuality::High||!r.sunShadow_.shadowMap().valid())return false;
    const auto borrowed=currentBorrowedSunVsm(r);
    if(sunVsmBorrowRequested_?!borrowed:(!sunVsmCasterPages_||!sunVsmReceiverFeedback_))return false;
    const auto b=borrowed?borrowed->binding:sunVsmCasterPages_->bindingForFrame(r.dev_->gpuSubmissionFence());
    const auto& projection=borrowed?borrowed->projection:sunVsmReceiverFeedback_->projection();
    return b.valid()&&b.split()==sunVsmSplitRequested_&&b.frame.spaceRevision==projection.spaceRevision&&
           b.frameFence==sunVsmLightingStats_.bindingFence;
}

bool VirtualShadowPass::prepareSunVsmColour(Renderer3D& r, const gfx::PassDesc& pass,int w,int h) {
    sunVsmColourPass_=false;
    const auto borrowed=currentBorrowedSunVsm(r);
    if(!sunVsmColourRequested_||(sunVsmBorrowRequested_?!borrowed:(!sunVsmCasterPages_||!sunVsmReceiverFeedback_))||
       !r.dev_||!r.post_||r.sunShadow_.quality()!=ShadowQuality::High||!r.geometryMainView_||r.auxiliaryModelPass_||
       r.probes_.probeBakePass()||r.sunShadow_.hwShadowCompare()||r.gpuDraws_.gpuModelCommandsReady()||!r.gpuDraws_.gpuEncodedBatches().empty()||
       r.gpuDraws_.gpuAuthoredDrawEnabled()||r.cpuBatches_.modelMultiDrawEnabled()||r.drawCallDebug_||r.studioDebugMode_||
       r.selectionOutline_.sceneSelectionOutline()||r.customDraws_.custom().size()!=r.customDraws_.sunVsmRoadOverlayCount()+r.customDraws_.sunVsmGroundOverlayCount()+r.customDraws_.sunVsmGameplayOverlayCount()||r.hasUnqualifiedSunVsmOpaque()||!r.customDraws_.customShadow().empty()||
       r.surfaces_.surfaceGBufferRequested()||r.post_->wantsSurfaceGBuffer()||r.post_->wantsSpecularGBuffer()||
       r.post_->opaqueIndirectDiffuseTargetBudget()||
       ((r.post_->wantsMaterialReceiverPass()||r.post_->wantsSurfaceReceiverPass())&&!r.post_->allowsSunVsmMaterialReceivers())||
       r.post_->temporalShadowResolve()||r.post_->temporalColorResolve()||
       r.macro_.macroSurfaceRayEnabled()||r.macro_.macroSelectedCommands().active()||r.macro_.macroOpaqueTilePass()||r.rayTracing_.rtReflectionsFrame()||
       r.water_.rippleAtlasBinding()||!pass.clearColorEnabled||!pass.clearDepthEnabled||pass.clearDepth!=1.f||
       !pass.colorTarget.valid()||!pass.depthTarget.valid()||w<1||h<1)return false;
    // The existing colour ABI remains unchanged on any failed preflight.
    if(const char* noSample=std::getenv("NEMI_SHADOW_SAMPLE");noSample&&*noSample=='0')return false;
    if(const char* waterDebug=std::getenv("NEMI_NEREID_DIAGNOSTIC");waterDebug&&*waterDebug)return false;
    gfx::TextureInfo colour{},depth{},atlas{},table{};
    const auto fence=r.dev_->gpuSubmissionFence();
    const auto b=borrowed?borrowed->binding:sunVsmCasterPages_->bindingForFrame(fence);
    if(!b.valid()||!r.dev_->textureInfo(pass.colorTarget,colour)||!r.dev_->textureInfo(pass.depthTarget,depth)||
       colour.width!=w||colour.height!=h||depth.width!=w||depth.height!=h||
       colour.sampleCount!=1||depth.sampleCount!=1||depth.format!=gfx::PixelFormat::Depth||
       !depth.depthReplay||(colour.format!=gfx::PixelFormat::RGBA8&&colour.format!=gfx::PixelFormat::RGBA16F)||
       !r.dev_->textureInfo(b.atlas,atlas)||!r.dev_->textureInfo(b.table,table)||
       atlas.format!=gfx::PixelFormat::Depth||atlas.width!=b.layout.width()||atlas.height!=b.layout.height()||
       table.format!=gfx::PixelFormat::RGBA8||table.width!=kSunVsmPagesPerLevel||table.height!=kSunVsmPagesPerLevel)
        return false;
    if(b.split()!=sunVsmSplitRequested_)return false;
    if(b.split()){
        if(r.dev_->maxFragmentTextureSlots()<=kSunVsmDynamicTableSlot||
           !r.dev_->textureInfo(b.dynamicAtlas,atlas)||!r.dev_->textureInfo(b.dynamicTable,table)||
           atlas.format!=gfx::PixelFormat::Depth||atlas.width!=b.layout.width()||atlas.height!=b.layout.height()||
           table.format!=gfx::PixelFormat::RGBA8||table.width!=kSunVsmPagesPerLevel||table.height!=kSunVsmPagesPerLevel)
            return false;
    }
    SunVsmSamplingUniforms check;
    const auto& projection=borrowed?borrowed->projection:sunVsmReceiverFeedback_->projection();
    if(!sunVsmPackSampling(b,projection,fence,w,h,
                           r.clipDepthZeroToOne(),r.sunShadow_.shadowNormalBiasTexels(),check))return false;
    sunVsmLightingStats_.bindingFence=fence;sunVsmLightingStats_.admitted=true;
    sunVsmLightingStats_.borrowedPages=bool(borrowed);
    sunVsmColourPass_=true;return true;
}

bool VirtualShadowPass::bindSunVsmReceiverTextures(Renderer3D& r) {
    if(!sunVsmColourResourcesCurrent(r))return false;
    const auto borrowed=currentBorrowedSunVsm(r);
    if(sunVsmBorrowRequested_&&!borrowed)return false;
    const auto b=borrowed?borrowed->binding:sunVsmCasterPages_->bindingForFrame(r.dev_->gpuSubmissionFence());
    r.dev_->setTexture(kSunVsmAtlasSlot,b.atlas);
    r.dev_->setTexture(kSunVsmPageTableSlot,b.table);
    if(b.split()){
        r.dev_->setTexture(kSunVsmDynamicAtlasSlot,b.dynamicAtlas);
        r.dev_->setTexture(kSunVsmDynamicTableSlot,b.dynamicTable);
    }
    return r.dev_->gpuHealthy();
}

gfx::PipelineHandle VirtualShadowPass::sunVsmLitPipeline(Renderer3D& r, bool combined,bool waterBlend) {
    if(combined&&waterBlend)return {};
    if(!sunVsmColourResourcesCurrent(r)||(combined&&!localVsmSurfaceSlotsFit(r.dev_->maxFragmentTextureSlots(),true)))return {};
    const size_t mode=(sunVsmSplitRequested_?1:0)+(waterBlend?4:(combined?2:0));
    if(!sunVsmLitAttempted_[mode]){
        sunVsmLitAttempted_[mode]=true;
        const std::string how=std::string("#define NEMI_SUN_PAGES 1\n")+(sunVsmSplitRequested_?"#define NEMI_SUN_PAGES_SPLIT 1\n":"")+
            (combined?"#define NEMI_PAGE_LAMPS 1\n":"");
        const std::string vs=how+lit::whole::kVertex,fs=how+lit::whole::kFragment,msl=how+lit::whole::kMetal;
        gfx::ShaderDesc s;s.glslVertex=vs.c_str();s.glslFragment=fs.c_str();s.msl=msl.c_str();
        s.uniformSlots=combined?4:3;s.textureSlots=(combined?kCombinedVsmLocalSpotSlot:(sunVsmSplitRequested_?kSunVsmDynamicTableSlot:kSunVsmPageTableSlot))+1;
        s.requireLinkedProgram=true;s.label=combined?"combined sun/local VSM lit receiver":"sun VSM lit receiver";
        sunVsmLitShader_[mode]=r.dev_->createShader(s);
        if(!sunVsmLitShader_[mode].valid())return {};
        gfx::PipelineDesc p;p.shader=sunVsmLitShader_[mode];
        p.attrs[0]={0,gfx::VertexFormat::Float3,0};p.attrs[1]={1,gfx::VertexFormat::Float3,12};
        p.attrs[2]={2,gfx::VertexFormat::UByte4N,24};p.attrCount=3;
        p.stride=sizeof(MeshVertex);p.indexType=gfx::IndexType::UInt32;
        if(waterBlend){p.blend=gfx::BlendMode::Alpha;p.depthWrite=false;}
        p.label=waterBlend?"sun VSM water blend receiver":"sun VSM lit receiver";
        sunVsmLitPipe_[mode]=r.dev_->createPipeline(p);
    }
    return sunVsmLitPipe_[mode];
}

gfx::PipelineHandle VirtualShadowPass::localVsmSurfaceLitPipeline(Renderer3D& r){
    if(localVsmSurfaceAttempted_)return localVsmSurfacePipe_;
    localVsmSurfaceAttempted_=true;
    const std::string how="#define NEMI_PAGE_LAMPS 1\n";
    const std::string fs=how+lit::whole::kFragment,msl=how+lit::whole::kMetal;
    gfx::ShaderDesc s;s.glslVertex=lit::whole::kVertex;s.glslFragment=fs.c_str();s.msl=msl.c_str();
    s.uniformSlots=4;s.textureSlots=kLocalVsmSurfaceSpotSlot+1;
    s.requireLinkedProgram=true;s.label="local VSM 3D mesh receiver";
    localVsmSurfaceShader_=r.dev_->createShader(s);
    if(!localVsmSurfaceShader_.valid())return {};
    gfx::PipelineDesc p;p.shader=localVsmSurfaceShader_;
    p.attrs[0]={0,gfx::VertexFormat::Float3,0};p.attrs[1]={1,gfx::VertexFormat::Float3,12};
    p.attrs[2]={2,gfx::VertexFormat::UByte4N,24};p.attrCount=3;
    p.stride=sizeof(MeshVertex);p.indexType=gfx::IndexType::UInt32;
    p.label="local VSM 3D mesh receiver";
    localVsmSurfacePipe_=r.dev_->createPipeline(p);return localVsmSurfacePipe_;
}

void VirtualShadowPass::collectSunVsmImmediateCasters(Renderer3D& r, SunVsmCasterRoster& roster){
    // The unversioned custom shadow callbacks can submit arbitrary depth;
    // never publish a partial shadow map if they are present.
    if(!r.customDraws_.customShadow().empty()||r.hasUnqualifiedSunVsmOpaque())
        roster.refuse(SunVsmCasterRefusal::UnsupportedGeometry);
    for(const auto& it:r.items_){
        if(roster.stats().refusal!=SunVsmCasterRefusal::None)break;
        if(it.sunVsmExplicitGroundCaster||it.flags&(kDrawNoCastShadow|kDrawUnlit))continue;
        if(!std::isfinite(it.color.w)){roster.refuse(SunVsmCasterRefusal::UnsupportedMaterial);break;}
        if(it.color.w<.99f)continue;
        if(!it.mesh||it.flags&(kDrawWaterSurface|kDrawNereidCascade)){
            roster.refuse(SunVsmCasterRefusal::UnsupportedGeometry);break;
        }
        if(!it.mesh->indexCount)continue;
        SunVsmCasterDraw record;
        record.vertex=it.mesh->vb;record.index=it.mesh->ib;record.indexCount=it.mesh->indexCount;
        record.layout=SunVsmCasterLayout::Mesh;
        record.geometryRevision=record.materialRevision=sunVsmCasterEpoch_;
        record.staticCaster=(it.flags&kDrawStatic)!=0;
        gfx::BufferInfo ib{},vb{};
        if(!r.dev_->bufferInfo(record.index,ib)||!r.dev_->bufferInfo(record.vertex,vb)||
           uint64_t(record.indexCount)*sizeof(uint32_t)>ib.logicalBytes||vb.logicalBytes<sizeof(MeshVertex)||
           !sunVsmSetCasterTransform(record,it.model,it.mesh->boundsMin,it.mesh->boundsMax)){
            roster.refuse(SunVsmCasterRefusal::InvalidRange);break;
        }
        if(!roster.add(std::move(record)))break;
    }
}

void VirtualShadowPass::renderSunVsmCasterPages(Renderer3D& r) {
    // No writes/suspension of the primary owner during read-only camera
    // replay. A rejected lease simply leaves conventional receivers active.
    if(sunVsmBorrowRequested_){
        if(localVsmCasterPages_)localVsmCasterPages_->suspend();
        if(sunVsmBorrowChecked_){
            sunVsmLightingStats_.borrowCohortChecked=true;
            const auto publication=sunVsmBorrowed_.lock();
            if(r.dev_&&publication&&sunVsmCasterPages_&&!sunVsmAudienceChanged_&&
               !r.modelLod_.modelLodEnabled()&&!r.cpuBatches_.modelMultiDrawEnabled()&&!r.gpuDraws_.gpuAuthoredDrawEnabled()&&
               publication->readable(*r.dev_,sunVsmAudience_,sunVsmBorrowOwner_,sunVsmBorrowEpoch_)){
                auto& roster=sunVsmCasterPages_->roster();
                collectSunVsmImmediateCasters(r, roster);
                const auto started=std::chrono::steady_clock::now();
                const auto result=publication->cohort.compare(roster,r.dev_->gpuSubmissionFence());
                sunVsmLightingStats_.borrowCohortCompareUs=
                    std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-started).count();
                sunVsmLightingStats_.borrowCohortResult=uint8_t(result);
                sunVsmLightingStats_.borrowCohortRecords=publication->cohort.drawCount();
                sunVsmLightingStats_.borrowCohortExclusions=publication->cohort.exclusionCount();
                sunVsmLightingStats_.borrowCohortCpuBytes=publication->cohort.recordStorageBytes();
                sunVsmBorrowMatched_=result==SunVsmCohortComparison::Match;
            }
            sunVsmLightingStats_.borrowCohortMatched=sunVsmBorrowMatched_;
        }
        return;
    }
    if(!sunVsmCasterPages_)return;
    if(sunVsmSecondaryFeedbackPrepared_&&!sunVsmCasterRequested_&&!localVsmCasterRequested_&&
       r.dev_&&sunVsmCasterPages_->sameFenceOwner(*r.dev_)){
        if(localVsmCasterPages_)localVsmCasterPages_->suspend();
        sunVsmLightingStats_.secondaryFeedbackPreservedPrimary=true;
        return;
    }
    const bool common=sunVsmCasterRequested_&&r.geometryMainView_&&!r.auxiliaryModelPass_&&
        !sunVsmAudienceChanged_&&sunVsmAudience_.unrestricted()&&sunVsmAudience_.layers==r.visibilityMask_&&
        r.sunShadow_.quality()==ShadowQuality::High;
    const bool directional=common&&!localVsmOnly_&&sunVsmFeedbackPrepared_&&sunVsmReceiverFeedback_&&
        sunVsmFeedbackEpoch_==sunVsmCasterEpoch_&&
        sunVsmReceiverFeedback_->projection().worldEpoch==sunVsmCasterEpoch_&&
        sunVsmReceiverFeedback_->projection().audience==sunVsmAudience_;
    const bool local=common&&localVsmCasterRequested_&&localVsmRegistry_&&
        localVsmFeedbackEpoch_==sunVsmCasterEpoch_&&
        ((localVsmLumaSources_||localVsmSurfaceRequested_)?(localVsmFeedbackPrepared_&&localVsmFeedback_):localVsmGroundPrepared_);
    if(!local&&localVsmCasterPages_)localVsmCasterPages_->suspend();
    if(!directional&&!local){sunVsmCasterPages_->suspend();return;}
    sunVsmCasterRequested_=false;localVsmCasterRequested_=false;
    auto& roster=sunVsmCasterPages_->roster();
    collectSunVsmImmediateCasters(r, roster);
    // Same production opaque sun-shadow VS and depth bias, specialized
    // only for the existing ModelVertex layout and double-sided material.
    // Do not call ordinary renderModels(0): that queue is camera/LOD culled.
    if(roster.stats().refusal==SunVsmCasterRefusal::None&&!sunVsmCasterPipesAttempted_){
        sunVsmCasterPipesAttempted_=true;
        for(size_t i=0;i<sunVsmRigidModelPipes_.size();++i){
            gfx::PipelineDesc sp;
            sp.shader=r.shadowShader_;sp.attrs[0]={0,gfx::VertexFormat::Float3,0};
            sp.attrCount=1;sp.stride=sizeof(ModelVertex);sp.indexType=gfx::IndexType::UInt32;
            sp.depthOnly=true;sp.cull=i?gfx::CullMode::None:gfx::CullMode::Back;
            sp.depthBiasConstant=2.f;sp.depthBiasSlope=2.5f;
            sp.label="sun VSM rigid caster";
            sunVsmRigidModelPipes_[i]=r.dev_->createPipeline(sp);
        }
    }
    if(!r.shadowPipe_.valid()||!sunVsmRigidModelPipes_[0].valid()||!sunVsmRigidModelPipes_[1].valid())
        roster.refuse(SunVsmCasterRefusal::Pipeline);
    // Even when every requested page is already resident, validate the
    // current certified coverage handles before exposing the old depth.
    for(const auto& record:roster.draws()){
        if(record.layout==SunVsmCasterLayout::Terrain){
            gfx::BufferInfo vb{},ib{};
            if(record.terrainFence!=r.dev_->gpuSubmissionFence()||
               record.terrainFixedBase!=sunVsmFixedTerrainBase_||
               (record.terrainFixedBase?!sunVsmFixedTerrainEye(r.cam_.eye()):
                !sunVsmSamePoint(r.cam_.eye(),{record.terrainMorph[0],record.terrainMorph[1],record.terrainMorph[2]}))||
               !r.dev_->bufferInfo(record.vertex,vb)||!r.dev_->bufferInfo(record.index,ib)||
               uint64_t(record.terrainVertexCount)*kSunVsmTerrainVertexStride>vb.logicalBytes||
               uint64_t(record.indexCount)*sizeof(uint32_t)>ib.logicalBytes){
                roster.refuse(SunVsmCasterRefusal::InvalidRange);break;
            }
            if(!sunVsmTerrainAttempted_){
                sunVsmTerrainAttempted_=true;
                gfx::ShaderDesc sd;
                sd.glslVertex=page_views::ground::kVertex;sd.glslFragment=page_views::ground::kFragment;
                sd.msl=page_views::ground::kMetal;sd.uniformSlots=1;sd.label="VSM terrain CDLOD depth";
                sunVsmTerrainShader_=r.dev_->createShader(sd);
                if(sunVsmTerrainShader_.valid()){
                    gfx::PipelineDesc p;
                    p.shader=sunVsmTerrainShader_;
                    p.attrs[0]={0,gfx::VertexFormat::Float3,0};
                    p.attrs[1]={1,gfx::VertexFormat::Float2,kSunVsmTerrainMorphOffset};
                    p.attrCount=2;p.stride=kSunVsmTerrainVertexStride;p.indexType=gfx::IndexType::UInt32;
                    p.depthOnly=true;p.cull=gfx::CullMode::None;
                    p.depthBiasConstant=2.f;p.depthBiasSlope=2.5f;p.label="VSM terrain CDLOD depth";
                    sunVsmTerrainPipe_=r.dev_->createPipeline(p);
                }
            }
            if(!sunVsmTerrainPipe_.valid()){roster.refuse(SunVsmCasterRefusal::Pipeline);break;}
        }
        if(record.vertexStreamRevision){
            gfx::BufferInfo vb{},ib{};
            if(!r.dev_->bufferInfo(record.vertex,vb)||!r.dev_->bufferInfo(record.index,ib)||
               uint64_t(record.vertexStreamCount)*sizeof(ModelVertex)>vb.logicalBytes||
               (uint64_t(record.firstIndex)+record.indexCount)*sizeof(uint32_t)>ib.logicalBytes){
                roster.refuse(SunVsmCasterRefusal::InvalidRange);break;
            }
        }
        if(record.animation&&record.animation->windRig){
            const auto& a=*record.animation;
            for(size_t i=0;i<2;++i){
                gfx::TextureInfo info{};
                if(!r.dev_->textureInfo(a.windTextures[i],info)||info.format!=gfx::PixelFormat::RGBA8||
                   info.sampleCount!=1||info.width!=wind::kTextureWidth||info.height!=a.windHeights[i]){
                    roster.refuse(SunVsmCasterRefusal::InvalidRange);break;
                }
            }
        }
        if(record.animation&&record.animation->baked){
            gfx::TextureInfo info{};const auto& a=*record.animation;
            if(!r.dev_->textureInfo(a.bakedTexture,info)||info.format!=gfx::PixelFormat::RGBA32F||
               info.sampleCount!=1||info.width!=int(a.bakedJoints*3)||info.height!=int(a.bakedRows)){
                roster.refuse(SunVsmCasterRefusal::InvalidRange);break;
            }
        }
        if(record.animation&&record.animation->morph){
            gfx::TextureInfo info{};const auto& a=*record.animation;
            if(!r.dev_->textureInfo(a.morphTexture,info)||info.format!=gfx::PixelFormat::RGBA32F||
               info.sampleCount!=1||info.width!=int(a.weights[132])||info.height<=0||
               uint64_t(a.weights[128])+uint64_t(a.weights[130])*uint64_t(a.weights[131])*2>
                    uint64_t(info.width)*uint64_t(info.height)){
                roster.refuse(SunVsmCasterRefusal::InvalidRange);break;
            }
        }
        if(!record.alphaEpoch)continue;
        gfx::TextureInfo info{};
        if(record.alphaEpoch!=sunVsmAlphaEpoch_||!r.dev_->textureInfo(record.alphaBase,info)||
           info.sampleCount!=1||info.format==gfx::PixelFormat::Depth||(record.alphaCoverage.valid()&&
           (!r.dev_->textureInfo(record.alphaCoverage,info)||info.sampleCount!=1||info.format!=gfx::PixelFormat::R8))){
            roster.refuse(SunVsmCasterRefusal::UnsupportedMaterial);break;
        }
    }
    if(!(r.diagnosticModelPassMask_&1u))roster.refuse(SunVsmCasterRefusal::Incomplete);
    const auto encode=[&](const SunVsmCasterDraw& record,const mat4& pageMatrix){
            if(record.layout==SunVsmCasterLayout::Terrain){
                if(!r.dev_->setPipelineChecked(sunVsmTerrainPipe_))return false;
                std::array<float,24> u{};
                std::copy(pageMatrix.m,pageMatrix.m+16,u.begin());
                std::copy_n(record.terrainMorph.begin(),3,u.begin()+16);
                u[20]=record.terrainMorph[3];u[21]=record.terrainMorph[4];
                r.dev_->setUniforms(0,u.data(),sizeof u);
                r.dev_->setVertexBuffer(record.vertex);r.dev_->setIndexBuffer(record.index);
                return r.dev_->drawIndexedChecked(record.indexCount,0,0,1,true)&&r.dev_->gpuHealthy();
            }
            const auto pipe=record.animation?record.animationPipeline:record.alphaEpoch?record.alphaPipeline:
                record.layout==SunVsmCasterLayout::Mesh?r.shadowPipe_:
                sunVsmRigidModelPipes_[record.doubleSided?1:0];
            if(!r.dev_->setPipelineChecked(pipe))return false;
            // Bind the existing shadow shader ABI without changing the
            // renderer's conventional near/far matrices or render counters.
            FrameUniforms frame{};
            std::memcpy(frame.lightViewProj,pageMatrix.m,sizeof frame.lightViewProj);
            r.dev_->setUniforms(1,&frame,sizeof frame);
            if(record.animation){
                // Existing animated model shadow vertex shader, plus the
                // same certified material coverage used by rigid masks.
                // Opaque draws retain a zero U2 for unused UV output.
                std::array<float,36> instance{};
                std::copy(record.world.begin(),record.world.end(),instance.begin());
                instance[16]=instance[17]=instance[18]=instance[19]=instance[32]=1.f;
                const std::array<float,40> material{};
                const auto& a=*record.animation;
                if(a.baked)std::copy(a.bakedSample.begin(),a.bakedSample.end(),instance.begin()+28);
                if(a.windRig||a.canopyWind)
                    std::copy(a.windParameters.begin(),a.windParameters.end(),instance.begin()+28);
                if(a.windRig){
                    r.dev_->setTexture(13,a.windTextures[0]);r.dev_->setTexture(14,a.windTextures[1]);
                }
                r.dev_->setUniforms(0,instance.data(),sizeof instance);
                r.dev_->setUniforms(2,record.alphaEpoch?record.alphaU2.data():material.data(),sizeof material);
                if(record.alphaEpoch){
                    r.dev_->setTexture(1,record.alphaBase);
                    if(record.alphaCoverage.valid())r.dev_->setTexture(15,record.alphaCoverage);
                }
                if(a.skin)r.dev_->setUniforms(3,a.joints.data(),sizeof a.joints);
                if(a.baked){
                    r.dev_->setUniforms(3,a.bakedPalette.data(),sizeof a.bakedPalette);
                    r.dev_->setTexture(7,a.bakedTexture);
                }
                if(a.morph){
                    r.dev_->setUniforms(4,a.weights.data(),sizeof a.weights);
                    r.dev_->setTexture(8,a.morphTexture);
                }
            }else if(record.alphaEpoch){
                // Ordinary single-instance model shadow ABI: MU0, MU2,
                // base alpha and optional R8 coverage. No camera/LOD replay.
                gfx::TextureInfo info{};
                if(record.alphaEpoch!=sunVsmAlphaEpoch_||!r.dev_->textureInfo(record.alphaBase,info)||
                   (record.alphaCoverage.valid()&&!r.dev_->textureInfo(record.alphaCoverage,info)))return false;
                std::array<float,36> instance{};
                std::copy(record.world.begin(),record.world.end(),instance.begin());
                instance[16]=instance[17]=instance[18]=instance[19]=instance[32]=1.f;
                r.dev_->setUniforms(0,instance.data(),sizeof instance);
                r.dev_->setUniforms(2,record.alphaU2.data(),sizeof record.alphaU2);
                r.dev_->setTexture(1,record.alphaBase);
                if(record.alphaCoverage.valid())r.dev_->setTexture(15,record.alphaCoverage);
            }else{
                DrawUniforms u{};
                std::copy(record.world.begin(),record.world.end(),u.model);
                r.dev_->setUniforms(0,&u,sizeof u);
            }
            r.dev_->setVertexBuffer(record.vertex);r.dev_->setIndexBuffer(record.index);
            return r.dev_->drawIndexedChecked(record.indexCount,record.firstIndex,
                       int32_t(record.baseVertex),1,true)&&r.dev_->gpuHealthy();
        };
    const SunVsmInstanceDraw encodeInstances=[&](std::span<const SunVsmCasterDraw* const> members,
            const mat4& pageMatrix){
        if(members.size()<2||members.size()>r.instanceLimit_||
           r.instanceLimit_>SunVsmPageAnimationBatch::capacity||!members.front())return false;
        const auto& first=*members.front();
        if(!sunVsmBatchableAnimation(first))return false;
        for(const auto* member:members)
            if(!member||!sunVsmCompatibleAnimationBatch(first,*member))return false;
        // A missing optional PSO was already routed to singles by the
        // page batcher. A checked binding/encode failure refuses this tile;
        // never retry an attempted GPU submission into the same page.
        if(!r.dev_->setPipelineChecked(first.animationInstancedPipeline))return false;
        FrameUniforms frame{};
        std::memcpy(frame.lightViewProj,pageMatrix.m,sizeof frame.lightViewProj);
        r.dev_->setUniforms(1,&frame,sizeof frame);
        std::array<float,SunVsmPageAnimationBatch::capacity*36> rows{};
        for(size_t i=0;i<members.size();++i){
            const auto& record=*members[i];const auto& a=*record.animation;
            auto* row=rows.data()+i*36;
            std::copy(record.world.begin(),record.world.end(),row);
            row[16]=row[17]=row[18]=row[19]=row[32]=1.f;
            const auto& anim=a.baked?a.bakedSample:a.windParameters;
            std::copy(anim.begin(),anim.end(),row+28);
        }
        r.dev_->setUniforms(0,rows.data(),size_t(r.instanceLimit_)*36*sizeof(float));
        const std::array<float,40> material{};
        r.dev_->setUniforms(2,first.alphaEpoch?first.alphaU2.data():material.data(),sizeof material);
        if(first.alphaEpoch){
            r.dev_->setTexture(1,first.alphaBase);
            if(first.alphaCoverage.valid())r.dev_->setTexture(15,first.alphaCoverage);
        }
        const auto& a=*first.animation;
        if(a.baked){
            r.dev_->setUniforms(3,a.bakedPalette.data(),sizeof a.bakedPalette);
            r.dev_->setTexture(7,a.bakedTexture);
        }else{
            r.dev_->setTexture(13,a.windTextures[0]);r.dev_->setTexture(14,a.windTextures[1]);
        }
        r.dev_->setVertexBuffer(first.vertex);r.dev_->setIndexBuffer(first.index);
        return r.dev_->drawIndexedChecked(first.indexCount,first.firstIndex,int32_t(first.baseVertex),
            uint32_t(members.size()),true)&&r.dev_->gpuHealthy();
    };
    const auto fence=r.dev_->gpuSubmissionFence();
    const auto total=size_t(sunVsmPageJobs_);
    std::vector<LocalShadowRequest> groundRequests;
    std::span<const LocalShadowRequest> localRequests;
    if(local){
        if(localVsmLumaSources_||localVsmSurfaceRequested_)localRequests=localVsmFeedback_->requests();
        else if(r.lights.localVsmGroundRequests(localVsmRegistry_->projections(),groundRequests))
            localRequests=groundRequests;
    }
    const bool localDemand=local&&!localRequests.empty();
    const auto directionalBudget=virtualShadowDirectionalQuota(total,directional,localDemand,fence);
    size_t spent=0;
    if(directional){
        const auto& feedback=*sunVsmReceiverFeedback_;
        auto requests=feedback.requests();
        std::vector<SunVsmRequest> merged;
        if(sunVsmSecondaryDemand_){
            SunVsmMultiViewStats demandStats;
            if(sunVsmMergeViewDemand(feedback.projection(),feedback.frame(),requests,
                    *sunVsmSecondaryDemand_,fence,merged,demandStats))requests=merged;
            sunVsmLightingStats_.secondaryDemandViews=demandStats.acceptedViews;
            sunVsmLightingStats_.secondaryDemandRejected=demandStats.rejectedViews;
            sunVsmLightingStats_.secondaryDemandOutside=demandStats.outsideRequests;
            sunVsmLightingStats_.secondaryDemandDuplicates=demandStats.duplicateRequests;
            sunVsmLightingStats_.secondaryDemandOmitted=demandStats.omittedRequests;
        }
        sunVsmCasterPages_->update(*r.dev_,feedback.projection(),feedback.frame(),
            {sunVsmSourceBounds_.lo,sunVsmSourceBounds_.hi},requests,true,
            encode,sunVsmSplitRequested_,int(directionalBudget),encodeInstances,r.instanceLimit_);
        const auto& st=sunVsmCasterPages_->stats();
        if(st.depth.frameFence==fence)spent+=st.depth.jobsScheduled;
        if(sunVsmSplitRequested_&&st.dynamicDepth.frameFence==fence)spent+=st.dynamicDepth.jobsScheduled;
    }
    if(local){
        if(!localVsmCasterPages_)localVsmCasterPages_=std::make_shared<LocalVsmCasterPages>(vsmLocalPhysicalPages_);
        localVsmCasterPages_->update(*r.dev_,localVsmRegistry_->projections(),
            roster.draws(),roster.excludedWorldBounds(),
            {sunVsmSourceBounds_.lo,sunVsmSourceBounds_.hi},sunVsmCasterEpoch_,
            localRequests,sunVsmRemainingPageBudget(total,spent),
            roster.stats().refusal==SunVsmCasterRefusal::None&&(!directional||roster.stats().complete),encode,encodeInstances,r.instanceLimit_);
    }
    if(!directional)sunVsmCasterPages_->suspend();
}

void VirtualShadowPass::captureSunVsmModel(Renderer3D& r, const ModelDraw& d,const strata::PortableSource* portable) {
#if !defined(NEMI_STRATA_STAGING_ENABLED)
    (void)portable;
#endif
    if(!sunVsmCasterCollecting_||!sunVsmCasterPages_)return;
    auto& roster=sunVsmCasterPages_->roster();
    if(roster.stats().refusal!=SunVsmCasterRefusal::None||
       !(d.layers&r.visibilityMask_)||(d.flags&(kDrawNoCastShadow|kDrawTransparent)))return;
    if(!std::isfinite(d.tint.w)||!std::isfinite(d.dissolve)){
        roster.refuse(SunVsmCasterRefusal::UnsupportedMaterial);return;
    }
    if((d.tint.w<.99f&&!(d.flags&kDrawKeepShadow))||d.dissolve>0)return;
    const auto* m=d.model;
    const bool predeformed=d.vertexOverride.valid()||d.vertexOverrideCount;
    const bool certifiedStream=predeformed&&sunVsmCertifiedPredeformed(*r.dev_,d);
    const bool certifiedAnimation=sunVsmCertifiedShaderAnimation(d,false,certifiedStream);
    const bool certifiedWind=sunVsmCertifiedShaderAnimation(d,true)&&
        r.windDebugView_==wind::WindDebugView::Off;
    const bool impostor=certifiedWind&&sunVsmCertifiedImpostor(d)&&!portable;
    const bool windHostLod=certifiedWind&&d.hostSelectedRigidLod&&!portable;
    if(d.sunVsmImpostorCaster&&!impostor){roster.refuse(SunVsmCasterRefusal::UnsupportedGeometry);return;}
    float4 bakedRows{};
    if(d.baked&&(!certifiedAnimation||!m||!sunVsmBakedRows(*m,*d.baked,bakedRows))){
        roster.refuse(SunVsmCasterRefusal::UnsupportedGeometry);return;
    }
    if(predeformed&&(!certifiedStream||(d.sunVsmAnimationRevision&&!certifiedAnimation))){
        roster.refuse(SunVsmCasterRefusal::UnsupportedGeometry);return;
    }
    if(!m||!m->vb.valid()||!m->ib.valid()||!m->geometryRevision||!m->materialRevision||
       m->geometry||m->bspVisibility||m->hasPortableImageAlias()||
       ((d.useVertexParameters||d.maxVertexOffsetMetres!=0)&&!certifiedWind)||
       d.gpuIndexed.valid()||!d.gpuIndexedPrimitives.empty()||!d.gpuShadowPrimitives.empty()||
       d.geometry.clusters||d.geometry.shadowClusters||
       ((d.hostSelectedRigidLod||d.lodLevel>0)&&!windHostLod)||
       (d.nodeMask&&(d.nodeMask->size()!=m->nodes.size()||d.persistentId||
                     d.staticCache||(d.flags&kDrawStatic)))||
       (d.variant<0&&!m->materialTechniques.bySource.empty())){
        roster.refuse(SunVsmCasterRefusal::UnsupportedGeometry);return;
    }
    // Original uploaded nodes and primitives, or the exact certified
    // host-selected WindRig mesh. Never camera-selected ModelItems,
    // shadow proxy batches, or a separately registered RT model.
    const auto& pose=d.nodeWorld?*d.nodeWorld:m->bindWorld;
    if(pose.size()!=m->nodes.size()||m->nodes.empty()||m->materials.empty()||
       m->order.size()!=m->nodes.size()||
       m->gpuBaseVertex>uint32_t(std::numeric_limits<int32_t>::max())){
        roster.refuse(SunVsmCasterRefusal::Incomplete);return;
    }
    gfx::BufferInfo vb{},ib{};
    if(!r.dev_->bufferInfo(predeformed?d.vertexOverride:m->vb,vb)||!r.dev_->bufferInfo(m->ib,ib)||
       (predeformed&&uint64_t(d.vertexOverrideCount)*sizeof(ModelVertex)>vb.logicalBytes)){
        roster.refuse(SunVsmCasterRefusal::InvalidRange);return;
    }
    const auto& mats=d.materials&&d.materials->size()>=m->materials.size()?*d.materials:m->materials;
    // Match ordinary rigid node/material routing including live overrides,
    // variants and masks. Masked depth additionally snapshots the resolved
    // phase-0 material bindings and explicit coverage generation.
    for(int nodeIndex:m->order){
        if(nodeIndex<0||size_t(nodeIndex)>=m->nodes.size()){
            roster.refuse(SunVsmCasterRefusal::InvalidRange);return;
        }
        const size_t n=size_t(nodeIndex);
        if(d.nodeMask&&!(*d.nodeMask)[n])continue;
        const auto& node=m->nodes[n];
        if(node.mesh<0)continue;
        if(size_t(node.mesh)>=m->meshes.size()){
            roster.refuse(SunVsmCasterRefusal::InvalidRange);return;
        }
        const int meshIndex=windHostLod?hostRigidLodMesh(*m,node,d.lodLevel):node.mesh;
        if(meshIndex<0||size_t(meshIndex)>=m->meshes.size()){
            roster.refuse(SunVsmCasterRefusal::InvalidRange);return;
        }
        const auto& mesh=m->meshes[size_t(meshIndex)];
        const mat4 world=d.world*pose[n];
        for(size_t i=0;i<mesh.primitives.size();++i){
            const auto& prim=mesh.primitives[i];
            if(!prim.indexCount||(d.primitiveMaterialFilter>=0&&prim.material!=d.primitiveMaterialFilter))continue;
            if(d.materialMask&&(prim.material<0||size_t(prim.material)>=d.materialMask->size()||
                               !(*d.materialMask)[size_t(prim.material)]))continue;
            int material=prim.material;
            if(d.variant>=0&&size_t(d.variant)<prim.variantMaterial.size()&&
               prim.variantMaterial[size_t(d.variant)]>=0)
                material=prim.variantMaterial[size_t(d.variant)];
            if(d.nodeMaterial&&n<d.nodeMaterial->size()&&(*d.nodeMaterial)[n]>=0&& &mats==d.materials)
                material=(*d.nodeMaterial)[n];
            if(material<0||size_t(material)>=mats.size()){
                roster.refuse(SunVsmCasterRefusal::InvalidRange);return;
            }
            const auto& mat=mats[size_t(material)];
            if(!mat.castShadow||mat.transparent||alphaBlended(mat.alpha))continue;
            const bool masked=mat.alpha==AlphaMode::Mask;
            const bool packedWind=mat.shaderGraph==wind::windRigGraph();
            const bool spatialCanopy=impostor&&mat.shaderGraph==terraweave::horizonSpatialWindGraph();
            const bool exactCanopy=impostor&&mat.shaderGraph==terraweave::horizonExactFieldWindGraph();
            const bool canopyCaster=impostor&&(mat.shaderGraph==terraweave::canopyWindGraph()||spatialCanopy||exactCanopy);
            const bool windCaster=packedWind||canopyCaster;
            // Horizon is a caster-only unlit canonical canopy. Do not
            // broaden PBR colour receiver admission or arbitrary graphs.
            const bool unlitCanopy=canopyCaster&&mat.shading==ShadingModel::Unlit&&
                !mat.receiveShadow&&mat.alpha==AlphaMode::Mask&&!mat.transparent&&
                !mat.vertexColors&&!mat.coverageFringe&&mat.team!=TeamMode::BaseAlpha&&
                mat.team!=TeamMode::VertexAlpha&&mat.baseTex>=0&&
                mat.baseColor.w==1.f&&mat.alphaCutoff==.5f&&
                size_t(mat.baseTex)<m->images.size()&&
                m->images[size_t(mat.baseTex)].uploadedAlphaVisibility&&
                m->images[size_t(mat.baseTex)].uploadedAlphaVisibility->texture==m->images[size_t(mat.baseTex)].tex;
            if((mat.alpha!=AlphaMode::Opaque&&(!masked||!sunVsmAlphaEpoch_))||
               (impostor&&(!masked||(!sunVsmEquivalentCutout(mat)&&!unlitCanopy)||packedWind))||
               (mat.shaderGraph&&!windCaster)||(windHostLod&&!packedWind)||
               (mat.macroParticleMix.material>=0&&mat.macroParticleMix.fraction>0)){
                roster.refuse(SunVsmCasterRefusal::UnsupportedMaterial);return;
            }
            const bool skin=node.skin>=0&&!prim.jointPalette.empty();
            const bool bakedSkin=skin&&d.baked&&node.skin==m->baked.skin;
            const bool shaderAnimation=skin||(!predeformed&&(prim.morphTargets>0||windCaster));
            if((node.skin>=0&&!skin)||(!prim.jointPalette.empty()&&!skin)||
               (predeformed&&(windCaster||(skin&&!certifiedAnimation)))||
               (!predeformed&&mesh.deformable&&!shaderAnimation)||
               (windCaster&&(!certifiedWind||skin||prim.morphTargets||mat.vertexColors||
                    (mat.shading!=ShadingModel::Pbr&&!unlitCanopy)||(packedWind&&r.dev_->maxFragmentTextureSlots()<15)))||
               (shaderAnimation&&((windCaster?!certifiedWind:!certifiedAnimation)||portable))||
               ((predeformed||shaderAnimation)&&masked&&!sunVsmEquivalentCutout(mat)&&!unlitCanopy)){

                roster.refuse(SunVsmCasterRefusal::UnsupportedGeometry);return;
            }
            const uint64_t first=uint64_t(m->gpuFirstIndex)+prim.firstIndex;
            const uint64_t end=first+prim.indexCount;
            const uint64_t vertexEnd=uint64_t(m->gpuBaseVertex)+prim.firstVertex+prim.vertexCount;
            if(first>std::numeric_limits<uint32_t>::max()||end>std::numeric_limits<uint32_t>::max()||
               end*sizeof(uint32_t)>ib.logicalBytes||!prim.vertexCount||
               vertexEnd*sizeof(ModelVertex)>vb.logicalBytes){
                roster.refuse(SunVsmCasterRefusal::InvalidRange);return;
            }
            SunVsmCasterDraw record;
            record.vertex=predeformed?d.vertexOverride:m->vb;record.index=m->ib;record.firstIndex=uint32_t(first);
            record.indexCount=prim.indexCount;record.baseVertex=m->gpuBaseVertex;
            record.geometryRevision=m->geometryRevision;record.materialRevision=m->materialRevision;
            record.sourceGeneration=d.sunVsmSourceGeneration;
            if(predeformed){
                record.vertexStreamRevision=d.sunVsmVertexStreamRevision;
                record.vertexStreamCount=d.vertexOverrideCount;
            }
            record.instance=d.persistentId;record.node=uint32_t(n);record.primitive=uint32_t(i);
            record.layout=SunVsmCasterLayout::Model;record.doubleSided=mat.doubleSided;
            record.staticCaster=d.sunVsmStaticCaster||(d.flags&kDrawStatic)!=0;
            if(shaderAnimation){
                if(!roster.animationCapacityAvailable()){
                    roster.refuse(SunVsmCasterRefusal::Capacity);return;
                }
                std::shared_ptr<SunVsmAnimationPacket> packet;
                try{packet=std::make_shared<SunVsmAnimationPacket>();}catch(...){
                    roster.refuse(SunVsmCasterRefusal::Capacity);return;
                }
                if(canopyCaster){
                    packet->canopyWind=true;
                    packet->canopyVariant=exactCanopy?2:(spatialCanopy?1:0);
                    packet->windParameters={d.vertexParameters.x,d.vertexParameters.y,
                        d.vertexParameters.z,d.vertexParameters.w};
                }else if(packedWind){
                    packet->windRig=true;
                    packet->windParameters={d.vertexParameters.x,d.vertexParameters.y,
                        d.vertexParameters.z,d.vertexParameters.w};
                    for(size_t slot=0;slot<2;++slot){
                        const auto texture=resolvedGraphSourceTexture(*m,mat,slot);
                        gfx::TextureInfo info{};
                        if(!texture.valid()||!r.dev_->textureInfo(texture,info)||
                           info.format!=gfx::PixelFormat::RGBA8||info.sampleCount!=1||
                           info.width!=wind::kTextureWidth||info.height<1){
                            roster.refuse(SunVsmCasterRefusal::InvalidRange);return;
                        }
                        packet->windTextures[slot]=texture;packet->windHeights[slot]=info.height;
                    }
                }else if(bakedSkin){
                    gfx::TextureInfo info{};
                    if(!r.dev_->textureInfo(m->baked.tex,info)||info.format!=gfx::PixelFormat::RGBA32F||
                       info.sampleCount!=1||info.width!=m->baked.joints*3||info.height!=m->baked.rows||
                       prim.jointPalette.size()>size_t(kMaxPaletteJoints)){
                        roster.refuse(SunVsmCasterRefusal::InvalidRange);return;
                    }
                    packet->baked=true;packet->bakedTexture=m->baked.tex;
                    packet->bakedJoints=uint32_t(m->baked.joints);packet->bakedRows=uint32_t(m->baked.rows);
                    packet->bakedPaletteCount=uint32_t(prim.jointPalette.size());
                    packet->bakedSample={bakedRows.x,bakedRows.y,bakedRows.z,0};
                    for(size_t j=0;j<prim.jointPalette.size();++j)
                        packet->bakedPalette[j]=float(prim.jointPalette[j]);
                }else if(skin){
                    if(size_t(node.skin)>=m->skins.size()||prim.jointPalette.size()>size_t(kMaxPaletteJoints)){
                        roster.refuse(SunVsmCasterRefusal::UnsupportedGeometry);return;
                    }
                    const auto& skeleton=m->skins[size_t(node.skin)];
                    for(auto joint:prim.jointPalette){
                        if(joint>=skeleton.joints.size()||joint>=skeleton.inverseBind.size()||
                           skeleton.joints[joint]<0||size_t(skeleton.joints[joint])>=pose.size()){
                            roster.refuse(SunVsmCasterRefusal::InvalidRange);return;
                        }
                    }
                    // Identical palette owner and row packing to ordinary
                    // ModelDraw. No second animation evaluation or CPU skin.
                    std::vector<mat4> palette;
                    paletteMatrices(*m,skeleton,prim,pose,palette);
                    if(palette.size()!=prim.jointPalette.size()){
                        roster.refuse(SunVsmCasterRefusal::Incomplete);return;
                    }
                    packet->skin=true;
                    for(size_t j=0;j<palette.size();++j)
                        for(int r=0;r<3;++r)for(int col=0;col<4;++col)
                            packet->joints[j*12+size_t(r)*4+size_t(col)]=palette[j].at(r,col);
                }
                if(!predeformed&&prim.morphTargets>0){
                    gfx::TextureInfo info{};
                    const uint64_t last=uint64_t(prim.morphTexel)+uint64_t(prim.vertexCount)*uint64_t(prim.morphTargets)*2;
                    if(prim.morphTargets>kMaxMorphTargets||!m->morphTex.valid()||
                       !r.dev_->textureInfo(m->morphTex,info)||info.format!=gfx::PixelFormat::RGBA32F||
                       info.sampleCount!=1||info.width!=m->morphTexWidth||info.width<=0||info.height<=0||
                       last>uint64_t(info.width)*uint64_t(info.height)||last>16777216u||
                       uint64_t(prim.firstVertex)+prim.vertexCount>16777216u){
                        roster.refuse(SunVsmCasterRefusal::InvalidRange);return;
                    }
                    const float* weights=d.pose?(*d.pose)[n].w:node.weights;
                    size_t active=0;
                    for(int channel=0;channel<prim.morphTargets;++channel){
                        const float w=weights[channel];
                        if(!std::isfinite(w)){roster.refuse(SunVsmCasterRefusal::InvalidRange);return;}
                        if(w==0.f)continue;
                        packet->weights[active]=w;packet->weights[kMaxMorphTargets+active]=float(channel);++active;
                    }
                    if(active){
                        packet->morph=true;packet->morphTexture=m->morphTex;
                        packet->weights[128]=float(prim.morphTexel);
                        packet->weights[129]=float(prim.firstVertex);
                        packet->weights[130]=float(prim.vertexCount);
                        packet->weights[131]=float(prim.morphTargets);
                        packet->weights[132]=float(m->morphTexWidth);
                        packet->weights[133]=float(active);
                    }
                }
                if(!packet->valid()){roster.refuse(SunVsmCasterRefusal::InvalidRange);return;}
                ModelItem item{};
                item.model=m;item.prim=&prim;item.mat=&mat;
                item.nodeIndex=uint32_t(n);item.meshIndex=uint32_t(meshIndex);
                if(predeformed){item.vertexOverride=d.vertexOverride;item.vertexOverrideCount=d.vertexOverrideCount;}
                item.joints=packet->skin?0:-1;item.morph=packet->morph?0:-1;item.baked=packet->baked;
                item.world=skin?d.world:world;item.tint=d.tint;
                const auto savedError=r.modelError_;
                record.animationPipeline=r.pipelines_.get(r, item,0,false);
                // Optional direct instanced phase-0 permutation. The
                // single PSO remains the mandatory correctness route.
                if(record.animationPipeline.valid()&&r.modelInstancingEnabled_&&r.instanceLimit_>1&&
                   r.instanceLimit_<=SunVsmPageAnimationBatch::capacity&&!packet->skin&&!packet->morph&&
                   (packet->baked||packet->windRig))
                    record.animationInstancedPipeline=r.pipelines_.get(r, item,0,true);
                r.modelError_=savedError;
                if(!record.animationPipeline.valid()){roster.refuse(SunVsmCasterRefusal::Pipeline);return;}
                record.animationRevision=d.sunVsmAnimationRevision;record.animation=std::move(packet);
            }
            if(masked){
                // Reuse ordinary phase-0 shader permutation and U2 pack.
                // No retained Model/Material pointer in either roster snapshot.
                const auto base=resolvedMaterialTexture(*m,mat,&Material::baseTex);
                const auto coverage=resolvedMaterialAlphaCoverage(*m,mat);
                const auto sampling=modelSamplingPlan(r.dev_->maxFragmentTextureSlots(),packedWind?2:0,windCaster,false,
                    false,false,coverage.valid(),false);
                if((windCaster&&!sampling.graph)||
                   modelUsedTextureSlots(sampling,packedWind?2:0,true,false,false)>r.dev_->maxFragmentTextureSlots()){
                    roster.refuse(SunVsmCasterRefusal::UnsupportedMaterial);return;
                }
                record.alphaEpoch=sunVsmAlphaEpoch_;
                record.alphaBase=base.valid()?base:r.white_;
                if(sampling.alphaR8)record.alphaCoverage=coverage;
                gfx::TextureInfo info{};
                // Do not certify a temporarily missing authored texture as
                // opaque white. R8 coverage must also be resident if selected.
                if((mat.baseTex>=0&&!base.valid()&&!record.alphaCoverage.valid())||
                   !r.dev_->textureInfo(record.alphaBase,info)||info.sampleCount!=1||info.format==gfx::PixelFormat::Depth||
                   (record.alphaCoverage.valid()&&(!r.dev_->textureInfo(record.alphaCoverage,info)||
                     info.sampleCount!=1||info.format!=gfx::PixelFormat::R8))||
                   !std::isfinite(mat.alphaCutoff)||mat.alphaCutoff<0||mat.alphaCutoff>1||
                   !std::isfinite(mat.baseColor.w)||mat.baseColor.w<0||mat.baseColor.w>1){
                    roster.refuse(SunVsmCasterRefusal::UnsupportedMaterial);return;
                }
                ModelItem item{};
                item.model=m;item.prim=&prim;item.mat=&mat;item.rigid=true;
                item.nodeIndex=uint32_t(n);item.meshIndex=uint32_t(meshIndex);
                item.joints=item.morph=-1;item.world=world;item.tint=d.tint;
                const auto savedError=r.modelError_;
                // The animation permutation already contains ALPHAMASK
                // and optional R8 coverage; never substitute a rigid PSO.
                record.alphaPipeline=record.animation?record.animationPipeline:r.pipelines_.get(r, item,0,false);
                r.modelError_=savedError;
                if(!record.alphaPipeline.valid()){
                    roster.refuse(SunVsmCasterRefusal::Pipeline);return;
                }
                const auto mu=packModelMaterialU2(mat,resolvedLinearEmissive(*m,mat),
                    resolvedLinearBaseColor(*m,mat),resolvedBc5Normal(*m,mat));
                static_assert(sizeof(mu)==sizeof(record.alphaU2));
                std::memcpy(record.alphaU2.data(),&mu,sizeof mu);
            }
            const float offset=predeformed?d.sunVsmVertexStreamLocalOffset:0.f;
            const float3 margin{offset,offset,offset};
            if(!sunVsmSetCasterTransform(record,skin?d.world:world,
                    shaderAnimation?d.sunVsmAnimationBoundsMin:prim.boundsMin-margin,
                    shaderAnimation?d.sunVsmAnimationBoundsMax:prim.boundsMax+margin)){
                roster.refuse(SunVsmCasterRefusal::Bounds);return;
            }
#if defined(NEMI_STRATA_STAGING_ENABLED)
            // Exact equivalent depth geometry only. Original record remains
            // the invalidation identity and fallback for every page.
            if(portable&&!masked&&!predeformed&&!shaderAnimation)record.strataLeaves=portable->sunVsmLeafBinding(
                *m,uint32_t(node.mesh),uint32_t(i));
#endif
            if(!roster.add(std::move(record)))return;
        }
    }
}

bool VirtualShadowPass::submitCheckedSunVsmResidentPacket(Renderer3D& r, const strata::ResidentViewPacket& packet,
        const Model& original,const mat4& world,uint32_t layers){
#if defined(NEMI_STRATA_STAGING_ENABLED)
    if(!r.dev_||!r.sunVsmCheckedBorrowing()||!sunVsmCasterCollecting_||!sunVsmCasterPages_||
       !r.geometryMainView_||r.auxiliaryModelPass_||r.probes_.probeBakePass()||r.submissions_.modelSubmissionMainEncoded()||
       sunVsmAudienceChanged_||sunVsmAudience_.layers!=r.visibilityMask_||
       !(layers&r.visibilityMask_)||r.modelLod_.modelLodEnabled()||r.cpuBatches_.modelMultiDrawEnabled()||
       r.gpuDraws_.gpuAuthoredDrawEnabled()||r.modelInstancingEnabled_||r.capture_||r.modelPacketTap_||
       r.rayTracingSceneEnabled()||r.aoGeometry_.captureActive()||
       !packet.matchesExactReceiver(*r.dev_,original,sunVsmAudience_.view,world,
           r.viewProj_,r.sceneW_,r.sceneH_,r.clipDepthZeroToOne()))return false;
    ModelDraw source;source.model=&original;source.world=world;source.layers=layers;
    source.sunVsmStaticCaster=true;
    captureSunVsmModel(r, source);
    // The full-resolution original is the only caster identity. The alias
    // contains the exact same oriented triangles, so even if cohort or
    // shader admission fails it remains a valid conventional indexed draw.
    ModelDraw colour;colour.model=&packet.model();colour.world=world;
    colour.layers=layers;colour.flags=kDrawStatic;
    const auto first=r.modelItems_.size();
    r.drawModelImpl(colour,false);
    for(size_t i=first;i<r.modelItems_.size();++i)
        if(r.modelItems_[i].model==colour.model)r.modelItems_[i].sunVsmResidentPacket=&packet;
    return true;
#else
    (void)r;(void)packet;(void)original;(void)world;(void)layers;return false;
#endif
}

bool VirtualShadowPass::submitDiagnosticSunVsmCoarseResidentPacket(Renderer3D& r,
        const strata::ResidentViewPacket& packet,const Model& original,
        const mat4& world,uint32_t layers,SunVsmCoarseReceiverMode mode){
#if defined(NEMI_STRATA_STAGING_ENABLED)
    // Keep this separate from exact admission. Refuse before any draw or
    // roster mutation if the explicit checked native experiment is unsafe.
    if((mode!=SunVsmCoarseReceiverMode::Conventional&&
        mode!=SunVsmCoarseReceiverMode::DiagnosticDirectional)||
       !r.dev_||!r.sunVsmCheckedBorrowing()||!sunVsmCasterCollecting_||!sunVsmCasterPages_||
       !r.geometryMainView_||r.auxiliaryModelPass_||r.probes_.probeBakePass()||r.submissions_.modelSubmissionMainEncoded()||
       sunVsmAudienceChanged_||sunVsmAudience_.layers!=r.visibilityMask_||
       !(layers&r.visibilityMask_)||r.modelLod_.modelLodEnabled()||r.cpuBatches_.modelMultiDrawEnabled()||
       r.gpuDraws_.gpuAuthoredDrawEnabled()||r.modelInstancingEnabled_||r.capture_||r.modelPacketTap_||
       r.rayTracingSceneEnabled()||r.aoGeometry_.captureActive()||
       r.macro_.macroSurfaceRayEnabled()||r.macro_.macroAutoDetail()||r.macro_.macroOpaqueTilePass()||
       original.geometry||original.bspVisibility||!original.materialTechniques.bySource.empty()||
       !packet.matchesCoarseReceiver(*r.dev_,original,sunVsmAudience_.view,world,
           r.viewProj_,r.sceneW_,r.sceneH_,r.clipDepthZeroToOne()))return false;
    // Keep the first native split limited to plain, opaque rigid materials.
    // Do not admit graph, relief, particle-mix or surface-ray variants.
    for(const auto& mat:original.materials)
        if(mat.transparent||mat.alpha!=AlphaMode::Opaque||mat.shaderGraph||
           macro::analyticSurfaceEnabled(mat.macro)||macro::heightReliefProfileEnabled(mat.macro)||
           mat.macroSurfaceRay||mat.macroParticleMix.material>=0)return false;

    ModelDraw source;source.model=&original;source.world=world;source.layers=layers;
    source.flags=kDrawStatic;source.sunVsmStaticCaster=true;
    const auto first=r.modelItems_.size();
    // Exactly one original capture, before ordinary shadow or camera culls.
    r.drawModelImpl(source,true);
    for(size_t i=first;i<r.modelItems_.size();++i){
        auto& item=r.modelItems_[i];
        item.sunVsmResidentRasterRole=SunVsmResidentRasterRole::OriginalShadowAndAuxiliary;
        // Suppress primary-view provenance, motion, AO and other readers
        // of the ordinary camera visibility bit. Auxiliary selection uses
        // its own frustum and the explicit role, never this bit alone.
        item.inView=false;
    }

    ModelDraw colour;colour.model=&packet.model();colour.world=world;
    colour.layers=layers;colour.flags=kDrawStatic|kDrawNoCastShadow;
    const auto receiverFirst=r.modelItems_.size();
    r.drawModelImpl(colour,false); // never add a simplified caster to the roster
    for(size_t i=receiverFirst;i<r.modelItems_.size();++i){
        auto& item=r.modelItems_[i];
        item.sunVsmResidentRasterRole=SunVsmResidentRasterRole::CameraReceiver;
        item.inShadow=false;item.castShadow=false;
        // The exact receipt is never assigned to a coarse draw.
        if(mode==SunVsmCoarseReceiverMode::DiagnosticDirectional&&item.model==colour.model)
            item.sunVsmCoarseResidentPacket=&packet;
    }
    return true;
#else
    (void)r;(void)packet;(void)original;(void)world;(void)layers;(void)mode;return false;
#endif
}

bool VirtualShadowPass::localVsmSurfaceModelCurrent(const Renderer3D& r)const{
    const auto* p=localVsmSurfaceModelPacket_;
    return p&&p->valid()&&r.dev_&&r.dev_->gpuHealthy()&&
        p->fence==r.dev_->gpuSubmissionFence()&&r.geometryMainView_&&!r.auxiliaryModelPass_&&
        !r.lumaMaterialCapture_&&!r.lumaSurfaceCapture_&&
        !r.surfaces_.surfaceGBufferPass()&&!r.surfaces_.specularGBufferPass()&&!r.surfaces_.aoReplayExecuting();
}
bool VirtualShadowPass::bindLocalVsmSurfaceModel(Renderer3D& r, bool combined){
    if(!localVsmSurfaceModelCurrent(r)||!localVsmSurfaceSlotsFit(r.dev_->maxFragmentTextureSlots(),combined))return false;
    const auto& p=*localVsmSurfaceModelPacket_;
    r.dev_->setUniforms(kLocalVsmModelUniformSlot,&p.uniforms,sizeof(p.uniforms));
    r.dev_->setTexture(localVsmSurfaceAtlasSlot(combined),p.atlas);
    r.dev_->setTexture(localVsmSurfaceTableSlot(combined),p.table);
    r.dev_->setTexture(localVsmSurfaceSpotSlot(combined),p.spot);
    return r.dev_->gpuHealthy();
}

void VirtualShadowPass::resetScene() noexcept {
    sunVsmColourRequested_=sunVsmColourPass_=false;sunVsmLightingStats_={};
    sunVsmFixedTerrainBase_=false;
    localVsmFeedbackEpoch_=0;localVsmFeedbackPrepared_=false;localVsmGroundPrepared_=false;localVsmFaceBudget_=16;
    localVsmCasterRequested_=localVsmOnly_=false;localVsmLumaSources_.reset();localVsmLumaGeometryRevision_=0;
    localVsmSurfaceRequested_=false;localVsmSurfaceStats_={};
    sunVsmFeedbackEpoch_=0;sunVsmFeedbackPrepared_=false;sunVsmSourceBounds_={};sunVsmAudience_={};sunVsmAudienceChanged_=false;
    sunVsmSecondaryDemand_.reset();
    sunVsmSecondaryFeedback_.reset();sunVsmSecondaryFeedbackBounds_={};
    sunVsmSecondaryFeedbackAudience_={};sunVsmSecondaryFeedbackEpoch_=0;sunVsmSecondaryFeedbackPrepared_=false;
    sunVsmBorrowRequested_=false;sunVsmBorrowed_.reset();sunVsmBorrowOwner_=sunVsmBorrowEpoch_=0;
    sunVsmBorrowChecked_=sunVsmBorrowMatched_=false;
    sunVsmCasterRequested_=sunVsmCasterCollecting_=false;sunVsmCasterEpoch_=sunVsmAlphaEpoch_=0;sunVsmSplitRequested_=false;sunVsmPageJobs_=kSunVsmMaxPageJobs;
}

void VirtualShadowPass::beginScene() {
    resetScene();
    if(localVsmCasterPages_)localVsmCasterPages_->begin();
    if(sunVsmCasterPages_)sunVsmCasterPages_->begin();
}

void VirtualShadowPass::discardScene() noexcept {
    resetScene();
    if(localVsmCasterPages_)localVsmCasterPages_->suspend();
    if(sunVsmCasterPages_)sunVsmCasterPages_->suspend();
}

void VirtualShadowPass::shutdown(Renderer3D& r) {
    if(localVsmFeedback_){localVsmFeedback_->releaseAfterIdle();localVsmFeedback_.reset();}
    localVsmRegistry_.reset();
    if(localVsmCasterPages_){localVsmCasterPages_->releaseAfterIdle();localVsmCasterPages_.reset();}
    if(sunVsmReceiverFeedback_) {
        sunVsmReceiverFeedback_->releaseAfterIdle();
        sunVsmReceiverFeedback_.reset();
    }
    resetScene();
    if(sunVsmCasterPages_){sunVsmCasterPages_->releaseAfterIdle();sunVsmCasterPages_.reset();}
    for(auto& pipe:sunVsmRigidModelPipes_){if(pipe.valid())r.dev_->destroyPipeline(pipe);pipe={};}
    if(sunVsmTerrainPipe_.valid())r.dev_->destroyPipeline(sunVsmTerrainPipe_);
    if(sunVsmTerrainShader_.valid())r.dev_->destroyShader(sunVsmTerrainShader_);
    sunVsmTerrainPipe_={};sunVsmTerrainShader_={};sunVsmTerrainAttempted_=false;
    sunVsmCasterPipesAttempted_=false;
    for(auto pipe:sunVsmLitPipe_)if(pipe.valid())r.dev_->destroyPipeline(pipe);
    if(localVsmSurfacePipe_.valid())r.dev_->destroyPipeline(localVsmSurfacePipe_);
    if(localVsmSurfaceShader_.valid())r.dev_->destroyShader(localVsmSurfaceShader_);
    localVsmSurfacePipe_={};localVsmSurfaceShader_={};localVsmSurfaceAttempted_=false;
    for(auto shader:sunVsmLitShader_)if(shader.valid())r.dev_->destroyShader(shader);
    sunVsmLitPipe_={};sunVsmLitShader_={};sunVsmLitAttempted_={};
}

} // namespace nemi::render
