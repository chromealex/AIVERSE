#include "Renderer3D.h"
#include "SunShadowReceiverFeedback.h"
#include "VirtualShadowLocalFeedback.h"
#include "SunShadowCasterPages.h"
#include "VirtualShadowLocalCasterPages.h"
#include "LodDebugPalette.h"
#include "MobileGlslPolicy.h"
#include "RtScene.h"
#include "../gfx/GpuTier.h"
#include "engine/render/shaders/generated/lit.h"
#include "shaders/generated/scene_flat.h"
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

namespace nemi::render {

bool Renderer3D::mobileGlslBackend(const gfx::Device& dev) {
    return detail::mobileGlslBackend(dev);
}

// Virtual shadow maps (sun and local): Metal, Vulkan and WebGPU's desktop tier (W6f).
bool Renderer3D::vsmBackend(const gfx::Device& dev) {
    const gfx::Backend b = dev.info().backend;
    return b == gfx::Backend::Metal || b == gfx::Backend::Vulkan || (b == gfx::Backend::WebGPU && !mobileGlslBackend(dev));
}

ShadowQuality Renderer3D::defaultQualityFor(const gfx::Device& dev, bool mobile) {
    if (const char* q = std::getenv("NEMI_SHADOWS")) { // testing override: off|low|medium|high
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
            gfx::ShaderDesc ls; ls.glslVertex = lit::whole::kVertex; ls.glslFragment = lit::whole::kFragment; ls.msl = lit::whole::kMetal;
            // Explicit read-only water inspection; no scene/material mutation.
            const char* diagnostic=std::getenv("NEMI_NEREID_DIAGNOSTIC");
            const int diagnosticMode=diagnostic && std::string(diagnostic)=="depth"?1:
                diagnostic && std::string(diagnostic)=="coefficients"?2:
                diagnostic && std::string(diagnostic)=="basecolor"?3:
                diagnostic && std::string(diagnostic)=="transmission"?4:
                diagnostic && std::string(diagnostic)=="coverage"?5:
                diagnostic && std::string(diagnostic)=="flow"?6:0;
            std::string diagnosticGlsl,diagnosticMsl;
            if(diagnosticMode){
                static constexpr const char* kShown[]={"DEPTH","COEFFICIENTS","BASECOLOR","TRANSMISSION","COVERAGE","FLOW"};
                const auto prefix=std::string("#define NEMI_NEREID_SHOW_")+kShown[diagnosticMode-1]+" 1\n";
                diagnosticGlsl=prefix+ls.glslFragment;diagnosticMsl=prefix+ls.msl;
                ls.glslFragment=diagnosticGlsl.c_str();ls.msl=diagnosticMsl.c_str();
            }
            ls.uniformSlots = 3; ls.textureSlots = 7; ls.label = "lit"; // 6: immutable NEREID local flow
            litShader_ = dev.createShader(ls);
            gfx::ShaderDesc ss; ss.glslVertex = scene_flat::shade::kVertex; ss.glslFragment = scene_flat::shade::kFragment; ss.msl = scene_flat::shade::kMetal;
            ss.uniformSlots = 2; ss.label = "shadow";
            shadowShader_ = dev.createShader(ss);
            gfx::ShaderDesc cs; cs.glslVertex = scene_flat::lines::kVertex; cs.glslFragment = scene_flat::lines::kFragment; cs.msl = scene_flat::lines::kMetal;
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
            const char* captureMode=std::getenv("NEMI_NEREID_CAPTURE_OPT");
            sceneCapture_.captureDecision_=chooseNereidCaptureForDevice(
                parseNereidWaveLodMode(captureMode?captureMode:""),
                mobileGlslBackend(dev),diagnosticMode!=0,dev.info().name);
            water_.initPrograms(dev, ls, mp, diagnosticMode);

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
    static const int sizeOverride=[]{const char* e=std::getenv("NEMI_SHADOW_SIZE");return e?std::atoi(e):0;}();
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
    virtualShadows_.shutdown(*this);
    if(!macro_.macroTileScratch_.shutdown(*dev_))
        throw std::runtime_error("Renderer3D shutdown: MACRO tile scratch completion failed");
    macro_.macroReplayViewScheduler_.clear();
    // Successful full-device idle is required when shader cache generations
    // are still pending. Failed completion cannot silently discard them.
    if(programRetirement_ && !programRetirement_->drain())
        throw std::runtime_error(
            "Renderer3D shutdown: pending GPU shader/pipeline completion");
    gpuDraws_.shutdown(*dev_);
    persistent_.shutdown(*dev_);
    staticModels_.clear();
    cpuBatches_.clear();
    motion_.shutdown(*this);
    // Release per-view custom leases after the confirmed idle barrier.
    // Leave unrelated model submission teardown to its existing owner.
    feedback_.clearCustom();
    customDraws_.clearScene();cancelCheckedModelMacroReceivers();
    motion_.motionReactiveDraws_.clear();
    macro_.macroOpaqueTilePass_={};
    shutdownModels();
    lights.shutdown();
    lights.setTargetRetirement(nullptr);
    sceneCapture_.shutdown(*this);
    mirrors_.shutdown(*this);
    probes_.shutdown(*this);
    sunShadow_.shutdown(*this);
    if(lineVB_.valid())dev_->destroyBuffer(lineVB_);
    if(triVB_.valid())dev_->destroyBuffer(triVB_);
    lineVB_=triVB_={};
    surfaces_.shutdown(*this);
    skyDome_.shutdown(*this);
    selectionOutline_.shutdown(*this);
    macro_.shutdownTilePrograms(*dev_);
    water_.shutdown(*this);
    for (auto p : {litPipe_, litBlendPipe_, shadowPipe_, linePipe_, triPipe_})
        if(p.valid())dev_->destroyPipeline(p);
    for (auto s : {litShader_, shadowShader_, colorShader_})
        if(s.valid())dev_->destroyShader(s);
    litPipe_=litBlendPipe_=shadowPipe_=linePipe_=triPipe_={};
    litShader_=shadowShader_=colorShader_={};
    sceneCapture_.captureDecision_={};sceneCapture_.captureTransferStats_={};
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
    static const double slow = [] { const char* e = std::getenv("NEMI_RENDER_SLOW_MS"); const double v = e ? std::atof(e) : 100.0; return v > 0 ? v : 100.0; }();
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

} // namespace nemi::render
