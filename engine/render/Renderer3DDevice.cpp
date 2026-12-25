#include "Renderer3D.h"
#include "SunShadowReceiverFeedback.h"
#include "VirtualShadowLocalFeedback.h"
#include "SunShadowCasterPages.h"
#include "VirtualShadowLocalCasterPages.h"
#include "LodDebugPalette.h"
#include "MobileGlslPolicy.h"
#include "RtScene.h"
#include "../gfx/GpuTier.h"
#include "Shaders.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>

namespace aiverse::render {

bool Renderer3D::mobileGlslBackend(const gfx::Device& dev) {
    return detail::mobileGlslBackend(dev);
}

// Virtual shadow maps (sun and local): Metal, Vulkan and WebGPU's desktop tier (W6f).
bool Renderer3D::vsmBackend(const gfx::Device& dev) {
    const gfx::Backend b = dev.info().backend;
    return b == gfx::Backend::Metal || b == gfx::Backend::Vulkan || (b == gfx::Backend::WebGPU && !mobileGlslBackend(dev));
}

ShadowQuality Renderer3D::defaultQualityFor(const gfx::Device& dev, bool mobile) {
    if (const char* q = std::getenv("AIVERSE_SHADOWS")) { // testing override: off|low|medium|high
        std::string v = q;
        return v == "off" ? ShadowQuality::Off : v == "low" ? ShadowQuality::Low : v == "high" ? ShadowQuality::High : ShadowQuality::Medium;
    }
    const std::string& n = dev.info().name;
    if (n.find("llvmpipe") != std::string::npos || n.find("SwiftShader") != std::string::npos) return ShadowQuality::Low;
    if (mobile) {
        if (gfx::isWeakMobileGpu(n)) return ShadowQuality::Low;   // GpuTier.h
        return ShadowQuality::Medium;
    }
    return ShadowQuality::High;
}

bool Renderer3D::init(gfx::Device& dev) {
    checkGpuDevice(dev);
    // Reinitializing the same instance without shutdown would overwrite live
    // GPU handles and the retirement owners borrowed by LightSystem.
    if(dev_)throw std::logic_error("Renderer3D init: already initialized; call shutdown first");
    if(programRetirement_ && programRetirement_->pendingBatches()!=0)
        throw std::logic_error("Renderer3D cannot reinitialize with pending GPU programs");
    if(targetRetirement_ && targetRetirement_->pendingPairs()!=0)
        throw std::logic_error("Renderer3D cannot reinitialize with pending GPU targets");
    programRetirement_=std::make_unique<GpuProgramRetirement>(
        dev,gpuDeviceLease_);
    targetRetirement_=std::make_unique<OffscreenTargetRetirement>(
        dev,gpuDeviceLease_);
    lights.setTargetRetirement(targetRetirement_.get());
    dev_ = &dev;

    // Allocate as a single transaction. An unsuccessful shader, buffer,
    // texture, LightSystem or trace setup must not leave a half-initialized
    // renderer that a host can mistakenly render or initialize again.
    // Rollback requires a real GPU idle barrier, even for async backends.
    bool initialized = false;
    try {
        initialized = [&]() -> bool {
            gfx::ShaderDesc ls; ls.glslVertex = shaders::kLitVS; ls.glslFragment = shaders::kLitFS; ls.msl = shaders::kLitMSL;
            // Explicit read-only water inspection; no scene/material mutation.
            const char* diagnostic=std::getenv("AIVERSE_NEREID_DIAGNOSTIC");
            const int diagnosticMode=diagnostic && std::string(diagnostic)=="depth"?1:
                diagnostic && std::string(diagnostic)=="coefficients"?2:
                diagnostic && std::string(diagnostic)=="basecolor"?3:
                diagnostic && std::string(diagnostic)=="transmission"?4:
                diagnostic && std::string(diagnostic)=="coverage"?5:
                diagnostic && std::string(diagnostic)=="flow"?6:0;
            std::string diagnosticGlsl,diagnosticMsl;
            if(diagnosticMode){
                const auto prefix="#define AIVERSE_NEREID_DIAGNOSTIC "+std::to_string(diagnosticMode)+"\n";
                diagnosticGlsl=prefix+ls.glslFragment;diagnosticMsl=prefix+ls.msl;
                ls.glslFragment=diagnosticGlsl.c_str();ls.msl=diagnosticMsl.c_str();
            }
            ls.uniformSlots = 3; ls.textureSlots = 7; ls.label = "lit"; // 6: immutable NEREID local flow
            litShader_ = dev.createShader(ls);
            gfx::ShaderDesc ss; ss.glslVertex = shaders::kShadowVS; ss.glslFragment = shaders::kShadowFS; ss.msl = shaders::kShadowMSL;
            ss.uniformSlots = 2; ss.label = "shadow";
            shadowShader_ = dev.createShader(ss);
            gfx::ShaderDesc cs; cs.glslVertex = shaders::kColorVS; cs.glslFragment = shaders::kColorFS; cs.msl = shaders::kColorMSL;
            cs.uniformSlots = 2; cs.label = "color";
            colorShader_ = dev.createShader(cs);
            if (!litShader_.valid() || !shadowShader_.valid() || !colorShader_.valid()) return false;

            gfx::PipelineDesc mp;
            mp.shader = litShader_;
            mp.attrs[0] = {0, gfx::VertexFormat::Float3, 0};
            mp.attrs[1] = {1, gfx::VertexFormat::Float3, 12};
            mp.attrs[2] = {2, gfx::VertexFormat::UByte4N, 24};
            mp.attrCount = 3; mp.stride = sizeof(MeshVertex);
            mp.indexType = gfx::IndexType::UInt32;
            litPipe_ = dev.createPipeline(mp);
            mp.blend = gfx::BlendMode::Alpha; mp.depthWrite = false;
            litBlendPipe_ = dev.createPipeline(mp);
            const char* waveLod=std::getenv("AIVERSE_NEREID_WAVE_LOD");
            water_.waveLodDecision_=chooseNereidWaveLodForDevice(
                parseNereidWaveLodMode(waveLod?waveLod:""),
                mobileGlslBackend(dev),diagnosticMode!=0,dev.info().name);
            const char* opticsLod=std::getenv("AIVERSE_NEREID_OPTICS_LOD");
            water_.opticsLodDecision_=chooseNereidOpticsLodForDevice(
                parseNereidWaveLodMode(opticsLod?opticsLod:""),
                mobileGlslBackend(dev),diagnosticMode!=0,dev.info().name);
            gateNereidCombinedLod(water_.waveLodDecision_,water_.opticsLodDecision_,
                                  nereidCombinedLodAccepted(dev.info().name));
            const char* captureMode=std::getenv("AIVERSE_NEREID_CAPTURE_OPT");
            sceneCapture_.captureDecision_=chooseNereidCaptureForDevice(
                parseNereidWaveLodMode(captureMode?captureMode:""),
                mobileGlslBackend(dev),diagnosticMode!=0,dev.info().name);
            if (mobileGlslBackend(dev) && !diagnosticMode) {
                // Optional sibling of the ordinary transparent mesh pipeline (GLES and Vulkan on mobile GPUs).
                // With deferred GL builds the candidates are not linked here: a blocking link of each one cost
                // the boot frame most of a second on weak phones (#329). resolveNereidMobilePrograms checks them.
                const bool lazyMobile=dev.deferredShaderBuild();
                water_.nereidMobileBaseShader_=ls;water_.nereidMobilePipeDesc_=mp;
                const auto tryMobile=[&](bool waveLod,bool opticsLod) {
                    const std::string fs=std::string("#define AIVERSE_MOBILE_SINGLE_COMPARE 1\n")+
                        (waveLod?"#define AIVERSE_NEREID_WAVE_LOD 1\n":"")+
                        (opticsLod?"#define AIVERSE_NEREID_OPTICS_LOD 1\n":"")+ls.glslFragment;
                    auto desc=ls;
                    desc.glslFragment=fs.c_str();
                    desc.requireLinkedProgram=!lazyMobile;
                    water_.mobileBlendShader_=dev.createShader(desc);
                    if(water_.mobileBlendShader_.valid()){
                        mp.shader=water_.mobileBlendShader_;
                        water_.mobileBlendPipe_=dev.createPipeline(mp);
                    }
                    if(water_.mobileBlendPipe_.valid())return true;
                    // Startup transaction: no draws have used this shader.
                    if(water_.mobileBlendShader_.valid())dev.destroyShader(water_.mobileBlendShader_);
                    water_.mobileBlendShader_={};
                    return false;
                };
                const auto selected=selectNereidMobileLodProgram(
                    water_.waveLodDecision_.requestProgram,water_.opticsLodDecision_.requestProgram,tryMobile);
                water_.mobileWaveLod_=selected.wave;
                water_.mobileOpticsLod_=selected.optics;
                if(water_.waveLodDecision_.requestProgram&&!water_.mobileWaveLod_)
                    std::fprintf(stderr,"[nereid] wave LOD experiment unavailable; using full waves\n");
                if(water_.opticsLodDecision_.requestProgram&&!water_.mobileOpticsLod_)
                    std::fprintf(stderr,"[nereid] optics LOD experiment unavailable; using full optics\n");
                // Exact lite sibling for open-water packets (NereidMobileLite.h), same LOD defines.
                const char* liteMode=std::getenv("AIVERSE_NEREID_MOBILE_LITE");
                water_.mobileLiteRequested_=nereidMobileLiteRequested(parseNereidMobileLiteMode(liteMode?liteMode:""),true,false);
                if(water_.mobileLiteRequested_&&water_.mobileBlendPipe_.valid()){
                    const std::string fs=std::string("#define AIVERSE_MOBILE_SINGLE_COMPARE 1\n#define AIVERSE_NEREID_MOBILE_LITE 1\n")+
                        (water_.mobileWaveLod_?"#define AIVERSE_NEREID_WAVE_LOD 1\n":"")+
                        (water_.mobileOpticsLod_?"#define AIVERSE_NEREID_OPTICS_LOD 1\n":"")+ls.glslFragment;
                    auto desc=ls;
                    desc.glslFragment=fs.c_str();
                    desc.requireLinkedProgram=!lazyMobile;
                    desc.label="NEREID mobile lite";
                    water_.mobileLiteShader_=dev.createShader(desc);
                    if(water_.mobileLiteShader_.valid()){
                        auto litePipe=mp;litePipe.shader=water_.mobileLiteShader_;
                        water_.mobileLitePipe_=dev.createPipeline(litePipe);
                    }
                    if(!water_.mobileLitePipe_.valid()&&water_.mobileLiteShader_.valid()){dev.destroyShader(water_.mobileLiteShader_);water_.mobileLiteShader_={};}
                    std::fprintf(stderr,water_.mobileLitePipe_.valid()?(lazyMobile?"[nereid] mobile lite program queued (wave LOD %d, optics LOD %d)\n":"[nereid] mobile lite program ready (wave LOD %d, optics LOD %d)\n"):
                                 "[nereid] mobile lite program unavailable; using the mobile program\n",int(water_.mobileWaveLod_),int(water_.mobileOpticsLod_));
                }
                water_.nereidMobilePending_=lazyMobile&&water_.mobileBlendPipe_.valid();
                water_.nereidLitePending_=lazyMobile&&water_.mobileLitePipe_.valid();
                const char* atlasMode=std::getenv("AIVERSE_NEREID_RIPPLE_ATLAS");
                water_.rippleAtlasRequested_=atlasMode&&std::strcmp(atlasMode,"1")==0;
#ifndef __EMSCRIPTEN__
                if(water_.rippleAtlasRequested_&&water_.mobileBlendPipe_.valid()&&dev.supports(gfx::PixelFormat::RGBA32F)&&dev.maxFragmentTextureSlots()>=8){
                    const char* selectionMode=std::getenv("AIVERSE_NEREID_RIPPLE_GPU_SELECTION");
                    water_.rippleSchedulerMode_=parseRippleSchedulerMode(selectionMode?selectionMode:"");
                    water_.rippleSchedulerAccepted_=rippleSchedulerAccepted(dev.info().name);
                    const char* feedbackMode=std::getenv("AIVERSE_NEREID_RIPPLE_FEEDBACK");
                    water_.rippleFeedbackEnabled_=feedbackMode&&std::strcmp(feedbackMode,"1")==0;
                    water_.rippleSelectionRequested_=rippleSchedulerRequestsProgram(water_.rippleSchedulerMode_,water_.rippleSchedulerAccepted_);
                    if(water_.rippleSelectionRequested_)water_.rippleSelectionKernel_=createNereidRippleSelection(dev);
                    water_.rippleSelectionShader_=water_.rippleSelectionKernel_.valid();
                    const char* cullMode=std::getenv("AIVERSE_NEREID_RIPPLE_GPU_CULL");
                    water_.rippleGpuCullRequested_=cullMode&&std::strcmp(cullMode,"1")==0;
                    if(water_.rippleGpuCullRequested_&&!water_.rippleSelectionShader_)water_.rippleGpuCullKernel_=createNereidRippleCull(dev);
                    water_.rippleGpuCullShader_=water_.rippleGpuCullKernel_.valid();
                    const std::string vs=std::string("#define AIVERSE_NEREID_RIPPLE_ATLAS 1\n")+ls.glslVertex;
                    const std::string fs=std::string("#define AIVERSE_NEREID_RIPPLE_ATLAS 1\n#define AIVERSE_MOBILE_SINGLE_COMPARE 1\n")+
                        (water_.rippleGpuCullShader_?"#define AIVERSE_NEREID_RIPPLE_GPU_CULL 1\n":"")+
                        (water_.rippleSelectionShader_?"#define AIVERSE_NEREID_RIPPLE_GPU_SELECTION 1\n":"")+
                        (water_.mobileWaveLod_?"#define AIVERSE_NEREID_WAVE_LOD 1\n":"")+
                        (water_.mobileOpticsLod_?"#define AIVERSE_NEREID_OPTICS_LOD 1\n":"")+ls.glslFragment;
                    auto desc=ls;desc.glslVertex=vs.c_str();desc.glslFragment=fs.c_str();
                    desc.textureSlots=water_.rippleSelectionShader_?10:(water_.rippleGpuCullShader_?9:8);desc.requireLinkedProgram=true;desc.label="NEREID ripple atlas";
                    water_.rippleAtlasShader_=dev.createShader(desc);
                    if(water_.rippleAtlasShader_.valid()){
                        auto atlasPipe=mp;atlasPipe.shader=water_.rippleAtlasShader_;
                        water_.rippleAtlasPipe_=dev.createPipeline(atlasPipe);
                    }
                    if(!water_.rippleAtlasPipe_.valid()&&water_.rippleAtlasShader_.valid()){
                        dev.destroyShader(water_.rippleAtlasShader_);water_.rippleAtlasShader_={};
                    }
                }
#endif
            }

            gfx::PipelineDesc sp;
            sp.shader = shadowShader_;
            sp.attrs[0] = {0, gfx::VertexFormat::Float3, 0};
            sp.attrCount = 1; sp.stride = sizeof(MeshVertex);
            sp.indexType = gfx::IndexType::UInt32;
            sp.depthOnly = true;
            sp.cull = gfx::CullMode::Back;   // models are closed meshes; back faces would self-shadow less but cost more
            sp.depthBiasConstant = 2.0f; sp.depthBiasSlope = 2.5f;
            shadowPipe_ = dev.createPipeline(sp);

            gfx::PipelineDesc lp;
            lp.shader = colorShader_;
            lp.attrs[0] = {0, gfx::VertexFormat::Float3, 0};
            lp.attrs[1] = {1, gfx::VertexFormat::UByte4N, 12};
            lp.attrCount = 2; lp.stride = sizeof(ColorVertex);
            lp.indexType = gfx::IndexType::None;
            lp.primitive = gfx::Primitive::Lines;
            lp.cull = gfx::CullMode::None;
            lp.blend = gfx::BlendMode::Alpha;
            lp.depthWrite = false;
            linePipe_ = dev.createPipeline(lp);
            lp.primitive = gfx::Primitive::Triangles;
            // Flat overlay triangles usually lie ON a surface (debug views of
            // clusters, decals of tools): pull them slightly towards the camera
            // so they do not z-fight with that surface.
            lp.depthBiasConstant = -2.0f; lp.depthBiasSlope = -2.0f;
            triPipe_ = dev.createPipeline(lp);

            gfx::BufferDesc vb; vb.usage = gfx::Usage::Dynamic; vb.size = 64 * 1024;
            lineVB_ = dev.createBuffer(vb);
            triVB_ = dev.createBuffer(vb);
            setShadowQuality(sunShadow_.quality_);
            initModels();
            if (!lights.init(dev)) return false;
            if (!sceneCapture_.init(*this)) return false;
            selectionOutline_.init(*this);  // optional editor effect: failure must not break the game renderer
            skyDome_.init(*this);           // optional lighting.skyDome: without it the flat clear colour stays
            return litPipe_.valid() && litBlendPipe_.valid() &&
                   shadowPipe_.valid() && linePipe_.valid() && triPipe_.valid() &&
                   lineVB_.valid() && triVB_.valid() && white_.valid() &&
                   black_.valid() && flatNormal_.valid() &&
                   (sunShadow_.quality_ == ShadowQuality::Off || sunShadow_.shadowMap_.valid());
        }();
    } catch (...) {
        // If idle/cleanup is impossible, shutdown throws and preserves the
        // live owner state instead of freeing potentially in-flight handles.
        shutdown();
        throw;
    }
    if(!initialized)shutdown();
    if(initialized)rayTracing_.applyEnvironment(*this);
    return initialized;
}

void Renderer3D::retireRenderTargets(gfx::TextureHandle color,
                                     gfx::TextureHandle depth) {
    if(!color.valid() && !depth.valid())return;
    if(targetRetirement_) {
        targetRetirement_->retire(color,depth);
        return;
    }
    // The shared target owner exists throughout normal Renderer3D use.
    // The fallback is for exceptional setup/teardown only. Never destroy
    // GPU-visible resources without a real idle proof, even with no lease.
    if(!dev_) {
        ++unleasedTargetOrphans_;
        return;
    }
    try {
        if(!dev_->waitForResourceIdle()) {
            ++unleasedTargetIdleFailures_;
            ++unleasedTargetOrphans_;
            return;
        }
        if(color.valid())dev_->destroyTexture(color);
        if(depth.valid())dev_->destroyTexture(depth);
    }catch(...) {
        ++unleasedTargetOrphans_;
    }
}

void Renderer3D::setShadowQuality(ShadowQuality q) {
    if(!dev_) {sunShadow_.quality_=q;return;}
    checkGpuDevice(*dev_);
    int size=q==ShadowQuality::High?sunShadow_.highShadowSize_:
             q==ShadowQuality::Medium?1536:1024;
    if(q==ShadowQuality::Off)size=0;
    static const int sizeOverride=[]{const char* e=std::getenv("AIVERSE_SHADOW_SIZE");return e?std::atoi(e):0;}();
    if(size>0 && sizeOverride>=256)size=std::min(sizeOverride,4096);   // testing
    if(size==sunShadow_.shadowSize_ && sunShadow_.shadowMap_.valid()) {
        sunShadow_.quality_=q;return;
    }
    gfx::TextureDesc td;
    td.width=td.height=std::max(size,16);
    td.format=gfx::PixelFormat::Depth;
    td.renderTarget=true;
    td.compare=false;
    td.filter=gfx::Filter::Nearest;
    auto replacement=dev_->createTexture(td);
    if(!replacement.valid())return; // preserve previous valid shadow target
    retireRenderTargets(sunShadow_.shadowMap_);
    sunShadow_.shadowMap_=replacement;
    sunShadow_.shadowSize_=size;
    sunShadow_.quality_=q;
}

bool Renderer3D::requestSunShadowDepthReadback(
    gfx::Device::DepthReadFn callback) const {
    return dev_ && sunShadow_.quality_ != ShadowQuality::Off &&
           sunShadow_.shadowMap_.valid() && sunShadow_.shadowSize_ > 0 &&
           dev_->readDepthTextureAsync(sunShadow_.shadowMap_, std::move(callback));
}

bool Renderer3D::requestFarSunShadowDepthReadback(
    gfx::Device::DepthReadFn callback) const {
    return dev_&&dev_->gpuHealthy()&&submissions_.modelSubmissionMainEncoded_&&
        sunShadow_.farShadowActive_&&sunShadow_.farRenderThisFrame_&&sunShadow_.farSampleValid_&&
        sunShadow_.quality_!=ShadowQuality::Off&&sunShadow_.quality_!=ShadowQuality::Low&&
        sunShadow_.farShadowMap_.valid()&&sunShadow_.farShadowSize_>0&&
        dev_->readDepthTextureAsync(sunShadow_.farShadowMap_,std::move(callback));
}

bool Renderer3D::requestPlanarReflectionColorReadback(
    gfx::Device::ColorReadFn callback) const {
    return dev_ && water_.reflectionPlaneValid_ &&
           lights.requestPlanarReflectionColorReadback(std::move(callback));
}

void Renderer3D::shutdown() {
    strataProbe_.strataMetalIcbRequests_.clear();
    macro_.macroInspectedTiers_.clear();macro_.macroInspectedModel_=nullptr;
    if (!dev_) return;
    checkGpuDevice(*dev_);
    rayTracing_.releaseReflections(*this);   // RT material tables (deferred buffer destruction)
    rayTracing_.rtScene_.reset();   // ray tracing scene: retire BLAS/TLAS before the device idle barrier
    rayTracing_.releaseDeform(*this);   // RT pose buffers (deferred destruction)
    aoGeometry_.release(*this);
    // Live renderer shaders and buffers also require a completed GPU frame.
    if(!dev_->waitForResourceIdle())
        throw std::runtime_error("Renderer3D shutdown: GPU idle barrier failed");
    if(virtualShadows_.localVsmFeedback_){virtualShadows_.localVsmFeedback_->releaseAfterIdle();virtualShadows_.localVsmFeedback_.reset();}
    virtualShadows_.localVsmRegistry_.reset();
    if(virtualShadows_.localVsmCasterPages_){virtualShadows_.localVsmCasterPages_->releaseAfterIdle();virtualShadows_.localVsmCasterPages_.reset();}
    if(virtualShadows_.sunVsmReceiverFeedback_) {
        virtualShadows_.sunVsmReceiverFeedback_->releaseAfterIdle();
        virtualShadows_.sunVsmReceiverFeedback_.reset();
    }
    virtualShadows_.localVsmFeedbackEpoch_=0;virtualShadows_.localVsmFeedbackPrepared_=false;virtualShadows_.localVsmGroundPrepared_=false;virtualShadows_.localVsmFaceBudget_=16;
    virtualShadows_.localVsmCasterRequested_=virtualShadows_.localVsmOnly_=false;virtualShadows_.localVsmLumaSources_.reset();virtualShadows_.localVsmLumaGeometryRevision_=0;
    virtualShadows_.localVsmSurfaceRequested_=false;virtualShadows_.localVsmSurfaceStats_={};
    if(virtualShadows_.localVsmCasterPages_)virtualShadows_.localVsmCasterPages_->begin();
    virtualShadows_.sunVsmFeedbackEpoch_=0;virtualShadows_.sunVsmFeedbackPrepared_=false;virtualShadows_.sunVsmSourceBounds_={};virtualShadows_.sunVsmAudience_={};virtualShadows_.sunVsmAudienceChanged_=false;
    virtualShadows_.sunVsmSecondaryDemand_.reset();
    virtualShadows_.sunVsmSecondaryFeedback_.reset();virtualShadows_.sunVsmSecondaryFeedbackBounds_={};
    virtualShadows_.sunVsmSecondaryFeedbackAudience_={};virtualShadows_.sunVsmSecondaryFeedbackEpoch_=0;virtualShadows_.sunVsmSecondaryFeedbackPrepared_=false;
    virtualShadows_.sunVsmBorrowRequested_=false;virtualShadows_.sunVsmBorrowed_.reset();virtualShadows_.sunVsmBorrowOwner_=virtualShadows_.sunVsmBorrowEpoch_=0;
    virtualShadows_.sunVsmBorrowChecked_=virtualShadows_.sunVsmBorrowMatched_=false;
    if(virtualShadows_.sunVsmCasterPages_){virtualShadows_.sunVsmCasterPages_->releaseAfterIdle();virtualShadows_.sunVsmCasterPages_.reset();}
    for(auto& pipe:virtualShadows_.sunVsmRigidModelPipes_){if(pipe.valid())dev_->destroyPipeline(pipe);pipe={};}
    if(virtualShadows_.sunVsmTerrainPipe_.valid())dev_->destroyPipeline(virtualShadows_.sunVsmTerrainPipe_);
    if(virtualShadows_.sunVsmTerrainShader_.valid())dev_->destroyShader(virtualShadows_.sunVsmTerrainShader_);
    virtualShadows_.sunVsmTerrainPipe_={};virtualShadows_.sunVsmTerrainShader_={};virtualShadows_.sunVsmTerrainAttempted_=false;
    virtualShadows_.sunVsmCasterRequested_=virtualShadows_.sunVsmCasterCollecting_=virtualShadows_.sunVsmCasterPipesAttempted_=false;virtualShadows_.sunVsmCasterEpoch_=virtualShadows_.sunVsmAlphaEpoch_=0;virtualShadows_.sunVsmSplitRequested_=false;virtualShadows_.sunVsmPageJobs_=kSunVsmMaxPageJobs;
    for(auto pipe:virtualShadows_.sunVsmLitPipe_)if(pipe.valid())dev_->destroyPipeline(pipe);
    if(virtualShadows_.localVsmSurfacePipe_.valid())dev_->destroyPipeline(virtualShadows_.localVsmSurfacePipe_);
    if(virtualShadows_.localVsmSurfaceShader_.valid())dev_->destroyShader(virtualShadows_.localVsmSurfaceShader_);
    virtualShadows_.localVsmSurfacePipe_={};virtualShadows_.localVsmSurfaceShader_={};virtualShadows_.localVsmSurfaceAttempted_=false;
    for(auto shader:virtualShadows_.sunVsmLitShader_)if(shader.valid())dev_->destroyShader(shader);
    virtualShadows_.sunVsmLitPipe_={};virtualShadows_.sunVsmLitShader_={};virtualShadows_.sunVsmLitAttempted_={};
    virtualShadows_.sunVsmColourRequested_=virtualShadows_.sunVsmColourPass_=false;virtualShadows_.sunVsmLightingStats_={};
    virtualShadows_.sunVsmFixedTerrainBase_=false;
    if(!macro_.macroTileScratch_.shutdown(*dev_))
        throw std::runtime_error("Renderer3D shutdown: MACRO tile scratch completion failed");
    macro_.macroReplayViewScheduler_.clear();
    // Successful full-device idle is required when shader cache generations
    // are still pending. Failed completion cannot silently discard them.
    if(programRetirement_ && !programRetirement_->drain())
        throw std::runtime_error(
            "Renderer3D shutdown: pending GPU shader/pipeline completion");
    gpuDraws_.gpuHiZ_.releaseAfterIdle(*dev_);
    gpuDraws_.gpuHiZEarly_={};gpuDraws_.gpuHiZReplay_.clear();gpuDraws_.gpuHiZRetests_=0;
    gpuDraws_.gpuModelCommands_.release(*dev_);
    persistent_.persistentCull_.release(*dev_);
    if (sunShadow_.shadowCompareView_.valid()) dev_->destroyTextureView(sunShadow_.shadowCompareView_);
    if (sunShadow_.shadowCompareSampler_.valid()) dev_->destroySampler(sunShadow_.shadowCompareSampler_);
    sunShadow_.shadowCompareView_ = {}; sunShadow_.shadowCompareSampler_ = {}; sunShadow_.shadowCompareViewFor_ = 0;
    if (persistent_.persistentUpload_) {
        persistent_.persistentUpload_->release();
        persistent_.persistentUpload_.reset();
    }
    persistent_.persistentIds_.clear();
    persistent_.persistentScene_ = {};
    staticModels_.staticModelCaches_.clear();
    staticModels_.staticRenderPackets_.clear();
    staticModels_.staticModelEligibility_.clear();
    staticModels_.staticMaterialOwners_.clear();
    staticModels_.staticMaterialOwnerBytes_ = 0;
    staticModels_.staticMaterialOwnerSerial_ = 0;
    staticModels_.staticMaterialOwnerEpoch_ = 0;
    staticModels_.staticRenderPacketBytes_ = 0;
    staticModels_.staticModelCacheEpoch_ = 0;
    staticModels_.staticRenderPacketEpoch_ = 0;
    staticModels_.staticEligibilityEpoch_ = 0;
    cpuBatches_.cpuMdiAdaptive_ = {};
    cpuBatches_.cpuMdiPages_.clear();
    cpuBatches_.cpuMdiPageEpoch_ = 0;
    cpuBatches_.cpuMdiPageStats_ = {};
    cpuBatches_.staticCrossPreflight_.release();
    for (auto& [id, history] : motion_.objectMotionViews_) {
        if (history.target.valid()) dev_->destroyTexture(history.target);
        if (history.depth.valid()) dev_->destroyTexture(history.depth);
        if (history.reactive.valid()) dev_->destroyTexture(history.reactive);
    }
    motion_.objectMotionViews_.clear();
    // Renderer shutdown must occur at the existing host's confirmed
    // GPU-idle teardown point. Quarantined textures are not discarded.
    drainObjectMotionAfterGpuIdle();
    motion_.motionLastSubmittedFence_ = 0;
    if (motion_.objectMotionPipeline_.valid()) dev_->destroyPipeline(motion_.objectMotionPipeline_);
    if (motion_.objectMotionShader_.valid()) dev_->destroyShader(motion_.objectMotionShader_);
    if (motion_.objectMotionInstancedPipeline_.valid()) dev_->destroyPipeline(motion_.objectMotionInstancedPipeline_);
    if (motion_.objectMotionInstancedShader_.valid()) dev_->destroyShader(motion_.objectMotionInstancedShader_);
    if (motion_.objectMotionDeformedPipeline_.valid()) dev_->destroyPipeline(motion_.objectMotionDeformedPipeline_);
    if (motion_.objectMotionDeformedShader_.valid()) dev_->destroyShader(motion_.objectMotionDeformedShader_);
    if (motion_.objectMotionBakedPipeline_.valid()) dev_->destroyPipeline(motion_.objectMotionBakedPipeline_);
    if (motion_.objectMotionBakedShader_.valid()) dev_->destroyShader(motion_.objectMotionBakedShader_);
    if (motion_.objectMotionMaskedPipeline_.valid()) dev_->destroyPipeline(motion_.objectMotionMaskedPipeline_);
    if (motion_.objectMotionMaskedShader_.valid()) dev_->destroyShader(motion_.objectMotionMaskedShader_);
    if (motion_.objectMotionReactivePipeline_.valid()) dev_->destroyPipeline(motion_.objectMotionReactivePipeline_);
    if (motion_.objectMotionReactiveMeshPipeline_.valid()) dev_->destroyPipeline(motion_.objectMotionReactiveMeshPipeline_);
    if (motion_.objectMotionReactiveCutoutPipeline_.valid()) dev_->destroyPipeline(motion_.objectMotionReactiveCutoutPipeline_);
    if (motion_.objectMotionReactiveCutoutShader_.valid()) dev_->destroyShader(motion_.objectMotionReactiveCutoutShader_);
    if (motion_.objectMotionReactiveShader_.valid()) dev_->destroyShader(motion_.objectMotionReactiveShader_);
    motion_.objectMotionPipeline_ = {}; motion_.objectMotionShader_ = {};
    motion_.objectMotionInstancedPipeline_ = {}; motion_.objectMotionInstancedShader_ = {};
    motion_.objectMotionDeformedPipeline_ = {}; motion_.objectMotionDeformedShader_ = {};
    motion_.objectMotionBakedPipeline_ = {}; motion_.objectMotionBakedShader_ = {};
    motion_.objectMotionMaskedPipeline_ = {}; motion_.objectMotionMaskedShader_ = {};
    motion_.objectMotionReactivePipeline_ = {}; motion_.objectMotionReactiveShader_ = {};
    motion_.objectMotionReactiveCutoutPipeline_ = {}; motion_.objectMotionReactiveCutoutShader_ = {};
    motion_.objectMotionReactiveMeshPipeline_ = {};
    if (motion_.objectMotionReactiveSkinPipeline_.valid()) dev_->destroyPipeline(motion_.objectMotionReactiveSkinPipeline_);
    if (motion_.objectMotionReactiveSkinShader_.valid()) dev_->destroyShader(motion_.objectMotionReactiveSkinShader_);
    if (motion_.objectMotionReactiveBakedPipeline_.valid()) dev_->destroyPipeline(motion_.objectMotionReactiveBakedPipeline_);
    if (motion_.objectMotionReactiveBakedShader_.valid()) dev_->destroyShader(motion_.objectMotionReactiveBakedShader_);
    motion_.objectMotionReactiveSkinPipeline_ = {}; motion_.objectMotionReactiveSkinShader_ = {};
    motion_.objectMotionReactiveBakedPipeline_ = {}; motion_.objectMotionReactiveBakedShader_ = {};
    // Release per-view custom leases after the confirmed idle barrier.
    // Leave unrelated model submission teardown to its existing owner.
    customDraws_.custom_.clear();customDraws_.sunVsmRoadOverlayCount_=customDraws_.sunVsmGroundOverlayCount_=customDraws_.sunVsmGameplayOverlayCount_=0;customDraws_.customOpaque_.clear();customDraws_.customShadow_.clear();feedback_.customFeedback_.clear();
    customDraws_.customMaterialReceiver_.clear();customDraws_.customSurfaceReceiver_.clear();
    customDraws_.customSpotShadow_.clear();customDraws_.customPlanarMirror_.clear();customDraws_.customAuxiliaryStats_={};
    customDraws_.staticSurfaceFrame_.clear();customDraws_.staticSurfacePost_=nullptr;
    customDraws_.checkedReceiverFrame_.clear();customDraws_.checkedReceiverPost_=nullptr;cancelCheckedModelMacroReceivers();
    motion_.motionReactiveDraws_.clear();
    customDraws_.displayDraws_.clear();
    macro_.macroOpaqueTilePass_={};
    shutdownModels();
    lights.shutdown();
    lights.setTargetRetirement(nullptr);
    sceneCapture_.shutdown(*this);
    mirrors_.shutdown(*this);
    probes_.shutdown(*this);
    retireRenderTargets(sunShadow_.shadowMap_);
    sunShadow_.shadowMap_={};
    retireRenderTargets(sunShadow_.farShadowMap_);
    sunShadow_.farShadowMap_={}; sunShadow_.farShadowSize_=0; sunShadow_.farShadowActive_=sunShadow_.farRenderThisFrame_=sunShadow_.farSampleValid_=false;
    if(lineVB_.valid())dev_->destroyBuffer(lineVB_);
    if(triVB_.valid())dev_->destroyBuffer(triVB_);
    lineVB_=triVB_={};
    retireRenderTargets(selectionOutline_.sceneSelectionMask_);
    selectionOutline_.sceneSelectionMask_={};
    retireRenderTargets(surfaces_.surfaceGBuffer_);
    surfaces_.surfaceGBuffer_={}; surfaces_.surfaceGBufferW_=surfaces_.surfaceGBufferH_=0; surfaces_.surfaceGBufferStatus_={};
    for (auto& t : surfaces_.specularGBuffer_) { retireRenderTargets(t); t = {}; }
    retireRenderTargets(surfaces_.indirectDiffuseGBuffer_,surfaces_.indirectDiffuseOutput_);retireRenderTargets(surfaces_.aoReplaySurface_);surfaces_.aoReplaySurface_={};surfaces_.resetAoReplay();
    surfaces_.indirectDiffuseGBuffer_=surfaces_.indirectDiffuseOutput_={};surfaces_.indirectDiffuseGBufferPass_=surfaces_.indirectDiffuseGBufferBroken_=false;
    retireRenderTargets(surfaces_.aoMotionIdentity_);surfaces_.aoMotionIdentity_={};surfaces_.aoMotionRasterPass_=surfaces_.aoMotionRasterBroken_=false;
    surfaces_.aoMotionViews_.clear();surfaces_.aoMotionRows_.clear();surfaces_.aoMotionPreviousPoses_.clear();surfaces_.aoMotionNextSurfaceId_=1;
    surfaces_.aoMotionDeformedRasterPass_=surfaces_.aoMotionIdentityFloat32_=false;
    if (selectionOutline_.sceneSelectionTriangle_.valid()) dev_->destroyBuffer(selectionOutline_.sceneSelectionTriangle_);
    selectionOutline_.sceneSelectionTriangle_={};
    if (skyDome_.skyDomeTriangle_.valid()) dev_->destroyBuffer(skyDome_.skyDomeTriangle_);
    if (skyDome_.skyDomePipe_.valid()) dev_->destroyPipeline(skyDome_.skyDomePipe_);
    if (skyDome_.skyDomeShader_.valid()) dev_->destroyShader(skyDome_.skyDomeShader_);
    skyDome_.skyDomeTriangle_={}; skyDome_.skyDomePipe_={}; skyDome_.skyDomeShader_={};
    if (selectionOutline_.sceneSelectionPrimitiveMaskPipe_.valid())
        dev_->destroyPipeline(selectionOutline_.sceneSelectionPrimitiveMaskPipe_);
    selectionOutline_.sceneSelectionPrimitiveMaskPipe_={};
    for (auto p : {selectionOutline_.sceneSelectionEdgePipe8_, selectionOutline_.sceneSelectionEdgePipeHdr_})
        if (p.valid()) dev_->destroyPipeline(p);
    selectionOutline_.sceneSelectionEdgePipe8_=selectionOutline_.sceneSelectionEdgePipeHdr_={};
    if (selectionOutline_.sceneSelectionEdgeShader_.valid())
        dev_->destroyShader(selectionOutline_.sceneSelectionEdgeShader_);
    selectionOutline_.sceneSelectionEdgeShader_={};
    for(auto p:macro_.macroTileMeshPipes_)if(p.valid())dev_->destroyPipeline(p);
    for(auto s:macro_.macroTileMeshShaders_)if(s.valid())dev_->destroyShader(s);
    macro_.macroTileMeshPipes_={};macro_.macroTileMeshShaders_={};macro_.macroTileMeshAttempted_=false;
    water_.destroyAtlasPoolAfterIdle(*this);
    for (auto p : {litPipe_, litBlendPipe_, water_.mobileBlendPipe_, water_.mobileLitePipe_, water_.rippleAtlasPipe_, water_.nereidDualReflectionPipe_, shadowPipe_, linePipe_, triPipe_})
        if(p.valid())dev_->destroyPipeline(p);
    for (auto s : {litShader_, water_.mobileBlendShader_, water_.mobileLiteShader_, water_.rippleAtlasShader_, water_.nereidDualReflectionShader_, shadowShader_, colorShader_})
        if(s.valid())dev_->destroyShader(s);
    water_.mobileLitePipe_={};water_.mobileLiteShader_={};water_.mobileLiteRequested_=water_.packLiteRipples_=false;
    litPipe_=litBlendPipe_=water_.mobileBlendPipe_=shadowPipe_=linePipe_=triPipe_={};
    litShader_=water_.mobileBlendShader_=shadowShader_=colorShader_={};
    water_.rippleAtlasShader_={};water_.rippleAtlasPipe_={};water_.rippleAtlasRequested_=false;water_.rippleAtlasStats_={};
    water_.nereidDualReflectionShader_={};water_.nereidDualReflectionPipe_={};water_.nereidDualReflectionAttempted_=water_.nereidDualReflectionPipelineReady_=false;
    water_.nereidTaggedReflectionSeen_=water_.nereidDualReflectionWarm_=false;
    water_.mobileWaveLod_=water_.mobileOpticsLod_=false;
    water_.nereidMobilePending_=water_.nereidLitePending_=false;
    water_.waveLodDecision_={};water_.opticsLodDecision_={};sceneCapture_.captureDecision_={};sceneCapture_.captureTransferStats_={};
    sunShadow_.shadowSize_=0;
    if(targetRetirement_ && !targetRetirement_->drain())
        throw std::runtime_error(
            "Renderer3D shutdown: pending GPU render target completion");
    targetRetirement_.reset();
    programRetirement_.reset();
    strataDiagnosticViewFrame_=0;
    dev_ = nullptr;
}

Renderer3D::ResidentMemoryStats Renderer3D::residentMemoryStats() const {
    ResidentMemoryStats out;
    if (!dev_) return out;
    std::set<uint32_t> seenTextures, seenBuffers;
    auto bytesOfTexture=[](const gfx::TextureInfo& info) -> uint64_t {
        if (info.width<=0 || info.height<=0) return 0;
        uint64_t bpp=0;
        switch (info.format) {
        case gfx::PixelFormat::RGBA16F: bpp=8; break;
        case gfx::PixelFormat::RGBA32F: bpp=16; break;
        case gfx::PixelFormat::R8: bpp=1; break;
        case gfx::PixelFormat::RGBA8:
        case gfx::PixelFormat::RGBA8_sRGB:
        case gfx::PixelFormat::Depth: bpp=4; break;
        default: break; // block-compressed formats need exact mip metadata
        }
        return uint64_t(info.width)*uint64_t(info.height)*bpp;
    };
    auto addTexture=[&](gfx::TextureHandle h,uint64_t* category) {
        if (!h.valid() || !seenTextures.insert(h.id).second) return;
        ++out.liveTextures;
        gfx::TextureInfo info{};
        if (!dev_->textureInfo(h,info) || info.width<=0 || info.height<=0) {
            ++out.unknownTextures; return;
        }
        const uint64_t bytes=bytesOfTexture(info);
        if (!bytes) { ++out.unknownTextures;return; }
        out.liveTextureKnownBytes+=bytes;
        if (category) *category+=bytes;
    };
    auto addBuffer=[&](gfx::BufferHandle h) {
        if (!h.valid() || !seenBuffers.insert(h.id).second) return;
        ++out.liveBuffers;
        gfx::BufferInfo info{};
        if (!dev_->bufferInfo(h,info) || !info.logicalBytes) {
            ++out.unknownBuffers;return;
        }
        out.liveBufferKnownBytes+=uint64_t(info.logicalBytes);
        if (info.versions>1) ++out.multiVersionBuffers;
    };
    // Renderer-owned scene/render targets (NOT shared by Prisma).
    addTexture(sunShadow_.shadowMap_,nullptr);
    addTexture(selectionOutline_.sceneSelectionMask_,nullptr);
    addTexture(surfaces_.surfaceGBuffer_,nullptr);   // only while a surface G-buffer is requested
    for (const auto& t : surfaces_.specularGBuffer_) addTexture(t,nullptr);   // RT reflections only
    addTexture(surfaces_.indirectDiffuseGBuffer_,nullptr);
    addTexture(surfaces_.indirectDiffuseOutput_,nullptr);addTexture(surfaces_.aoReplaySurface_,nullptr);
    addTexture(surfaces_.aoMotionIdentity_,nullptr);
    addTexture(sceneCapture_.dummyDepth_,nullptr);
    addTexture(sceneCapture_.dummyHeight_,nullptr);
    addTexture(white_,nullptr);
    addTexture(black_,nullptr);
    addTexture(flatNormal_,nullptr);
    for (const auto& size : sceneCapture_.sceneTargets_) {
        addTexture(size.color,&out.sceneCaptureKnownBytes);
        addTexture(size.depth,&out.sceneCaptureKnownBytes);
    }
    // Aliases of sceneTargets_ are intentionally NOT counted again:
    // sceneColor_ and sceneDepth_ reference handles in that cache.
    // Motion targets and reactive masks are private to one view.
    for (const auto& [viewId, view] : motion_.objectMotionViews_) {
        (void)viewId;
        addTexture(view.target,&out.objectMotionKnownBytes);
        addTexture(view.depth,&out.objectMotionKnownBytes);
        addTexture(view.reactive,&out.objectMotionKnownBytes);
    }
    addBuffer(lineVB_);
    addBuffer(triVB_);
    addBuffer(selectionOutline_.sceneSelectionTriangle_);
    addBuffer(skyDome_.skyDomeTriangle_);
    addBuffer(sceneCapture_.blitVB_);
    addBuffer(cpuBatches_.indirectCommands_);
    macro_.macroTileScratch_.enumerate([&](gfx::TextureHandle h){addTexture(h,nullptr);},
                                [&](gfx::BufferHandle h){addBuffer(h);});
    out.pendingMotionKnownBytes=motionRetirementStats().knownPendingBytes;
    // Add each mutually exclusive owner exactly once. These owners allocate
    // RHI handles directly; they never include external Model/Material
    // textures/buffers and do not borrow Renderer3D's core handles.
    const auto addOwner=[&](const GpuOwnedMemoryStats& owned,
                            uint64_t& category) {
        category=owned.knownBytes();
        out.liveTextureKnownBytes=GpuOwnedMemoryCounter::saturatingAdd(
            out.liveTextureKnownBytes,owned.textureKnownBytes);
        out.liveBufferKnownBytes=GpuOwnedMemoryCounter::saturatingAdd(
            out.liveBufferKnownBytes,owned.bufferKnownBytes);
        out.liveTextures+=owned.textures;
        out.liveBuffers+=owned.buffers;
        out.unknownTextures+=owned.unknownTextures;
        out.unknownBuffers+=owned.unknownBuffers;
        out.multiVersionBuffers+=owned.multiVersionBuffers;
    };
    addOwner(lights.ownedGpuMemoryStats(),out.lightSystemKnownBytes);
    if (persistent_.persistentUpload_)
        addOwner(persistent_.persistentUpload_->ownedGpuMemoryStats(),
                 out.persistentUploadKnownBytes);
    addOwner(persistent_.persistentCull_.ownedGpuMemoryStats(*dev_),
             out.persistentCullKnownBytes);
    uint64_t hiZBytes=0;
    addOwner(gpuDraws_.gpuHiZ_.memory(*dev_),hiZBytes);
    addOwner(gpuDraws_.gpuModelCommands_.ownedGpuMemoryStats(*dev_),
             out.gpuAuthoredKnownBytes);
    out.gpuAuthoredKnownBytes=GpuOwnedMemoryCounter::saturatingAdd(out.gpuAuthoredKnownBytes,hiZBytes);
    // Exclusions: external asset Model meshes/textures, geometry upload
    // pools not directly owned by this renderer, transient Metal/GL
    // driver allocations, pipelines/shaders, and PRISMA-owned targets.
    // RHI metadata omits mip/physical alignment: this is a LOWER BOUND.
    return out;
}

float3 Renderer3D::lodDebugColor(float level) { return lodDebugPaletteColor(level); }

// Distinct, stable high-contrast colour for each draw call. Instanced draws
// intentionally consume one ID, not one ID per instance.
float4 Renderer3D::drawCallDebugColor(uint32_t drawId) {
    const float h = std::fmod(float(drawId) * 0.61803398875f, 1.0f) * 6.0f;
    const float x = 0.76f * (1.0f - std::fabs(std::fmod(h, 2.0f) - 1.0f));
    float r = 0, g = 0, b = 0;
    if (h < 1) { r = .76f; g = x; }
    else if (h < 2) { r = x; g = .76f; }
    else if (h < 3) { g = .76f; b = x; }
    else if (h < 4) { g = x; b = .76f; }
    else if (h < 5) { r = x; b = .76f; }
    else { r = .76f; b = x; }
    return {r + .17f, g + .17f, b + .17f, 1.0f};
}

void Renderer3D::cpuSection(const char* name) {
    const auto now = std::chrono::steady_clock::now();
    if (sectionName_) renderSections_.push_back({sectionName_, std::chrono::duration<double, std::milli>(now - sectionStart_).count()});
    sectionName_ = name; sectionStart_ = now;
}
void Renderer3D::section(const char* name) {
    cpuSection(name);
    if (dev_) dev_->setGpuPassLabel(name);
}
void Renderer3D::closeSections() {
    section(nullptr);
    if (dev_) dev_->setGpuPassLabel("frame");
    double total = 0; for (const auto& s : renderSections_) total += s.ms;
    static const double slow = [] { const char* e = std::getenv("AIVERSE_RENDER_SLOW_MS"); const double v = e ? std::atof(e) : 100.0; return v > 0 ? v : 100.0; }();
    if (total < slow) return;
    std::string line;
    char buf[96];
    for (const auto& s : renderSections_) if (s.ms >= 1.0) { std::snprintf(buf, sizeof buf, "%s%s %.1f", line.empty() ? "" : " | ", s.name, s.ms); line += buf; }
#ifdef __EMSCRIPTEN__
    // Emscripten maps stderr to console.error. Frame timings are profiler output.
    std::FILE* timingStream = stdout;
#else
    std::FILE* timingStream = stderr;
#endif
    std::fprintf(timingStream, "[render] slow frame: %.1f ms CPU in render/resolve: %s\n", total, line.c_str());
}

} // namespace aiverse::render
