// Local reflection probes (ReflectionProbes.h): capture and per-frame binding.
// Bake (render(), before the sun shadow pass, only while probes are pending): for each probe a sun
// shadow map fitted to its box, six 90-degree faces from its position (opaque + translucent meshes
// and rigid models, the same lit shaders as the main view, probes themselves off = one bounce),
// then a fragment-shader GGX prefilter writes its 130x264 tile of the shared RGBA16F atlas in the
// layout of the global environment atlas (EnvironmentIbl.h bands 0..3). Every frame the probes
// whose boxes are visible are packed into the U1 tail of the model shaders (<= 8, smallest first).
// Custom renderers (terrain, sprites, particles) and the sky pass are not captured: a face is
// cleared to the horizon colour where no geometry is.
#include "Renderer3D.h"
#include "CameraCaptureViews.h"
#include "ModelVisibility.h"
#include "ReflectionProbeShaders.h"
#include "shaders/generated/probe_filter.h"
#include <chrono>
#include <cstring>

namespace nemi::render {

namespace {
struct DrawUniformsP { float model[16]; float color[4]; float params[4]; float waterRipples[64]; float waterWakeShapes[64]; float waterWind[4]; float waterHydraulics[4]; float waterRapidColor[4]; float waterFlowRect[4]; };   // = DrawUniforms (Renderer3D.cpp)
}

void ReflectionProbePass::set(Renderer3D& r, std::vector<ReflectionProbe> probes) {
    probeStats_ = {};
    std::vector<ReflectionProbe> accepted;
    for (auto& p : probes) {
        const std::string issue = reflection_probe::validate(p);
        if (!issue.empty()) { probeStats_.error = "reflection probe '" + p.id + "': " + issue; continue; }
        if (accepted.size() >= size_t(reflection_probe::kMaxProbes)) {
            probeStats_.error = "more than " + std::to_string(reflection_probe::kMaxProbes) + " reflection probes";
            break;
        }
        accepted.push_back(std::move(p));
    }
    reflectionProbes_ = std::move(accepted);
    const size_t n = reflectionProbes_.size();
    probeBaked_.assign(n, 0);
    probeDirty_.assign(n, 1);
    probeTiles_.resize(n);
    for (size_t i = 0; i < n; ++i) probeTiles_[i] = int(i);
    probeActive_.clear();
    probeUniforms_.fill(0.f);
    probeBakeDelay_ = 2;   // let the scene, light maps and streamed models settle first
    probeStats_.probes = int(n);
    probeStats_.pending = int(n);
    if (probeAtlas_.valid()) {   // size follows the probe count
        int w = 0;
        gfx::TextureInfo info{};
        if (r.dev_ && r.dev_->textureInfo(probeAtlas_, info)) w = info.width;
        if (n == 0 || w != reflection_probe::atlasWidth(int(n))) { r.retireRenderTargets(probeAtlas_); probeAtlas_ = {}; }
    }
}

void ReflectionProbePass::rebake(int delayFrames) {
    // Old tiles stay bound until each probe is replaced (no flash during a spread-out rebake).
    std::fill(probeDirty_.begin(), probeDirty_.end(), uint8_t(1));
    probeBakeDelay_ = std::max(delayFrames, 0);
    probeStats_.pending = int(probeDirty_.size());
}

bool ReflectionProbePass::captureKeeps(float3 lo, float3 hi) const {
    return probeCaptureKeep_ && lo.x <= probeCaptureMax_.x && hi.x >= probeCaptureMin_.x && lo.y <= probeCaptureMax_.y &&
           hi.y >= probeCaptureMin_.y && lo.z <= probeCaptureMax_.z && hi.z >= probeCaptureMin_.z;
}

int ReflectionProbePass::modelSlot(const Renderer3D& r, int usedSlots, bool giPhase, bool shadow, bool materialCapture) const {
    if (!giPhase || shadow || materialCapture || r.matQuality_ == MaterialQuality::Low || !r.dev_ || !r.reflectionProbesBound()) return -1;
    return usedSlots >= 0 && usedSlots < r.dev_->maxFragmentTextureSlots() ? usedSlots : -1;
}

bool ReflectionProbePass::initPasses(Renderer3D& r) {
    if (probeFilterPipe_.valid()) return true;
    if (probeInitTried_ || !r.dev_) return false;
    probeInitTried_ = true;
    if (!r.dev_->supports(gfx::PixelFormat::RGBA16F)) { probeStats_.error = "reflection probes need RGBA16F render targets"; return false; }
    const float v[] = {-1, -1, 3, -1, -1, 3};
    gfx::BufferDesc bd; bd.data = v; bd.size = sizeof v; bd.label = "reflection probe filter triangle";
    probeFilterVB_ = r.dev_->createBuffer(bd);
    gfx::ShaderDesc sd;
    sd.glslVertex = probe_filter::kVertex;
    sd.glslFragment = probe_filter::kFragment;
    sd.msl = probe_filter::kMetal;
    sd.textureSlots = 6; sd.uniformSlots = 1;
    sd.label = "reflection probe GGX prefilter";
    probeFilterShader_ = r.dev_->createShader(sd);
    if (!probeFilterShader_.valid()) { probeStats_.error = "reflection probe prefilter shader: " + r.dev_->lastError(); return false; }
    gfx::PipelineDesc pd;
    pd.shader = probeFilterShader_;
    pd.attrs[0] = {0, gfx::VertexFormat::Float2, 0}; pd.attrCount = 1; pd.stride = 8;
    pd.indexType = gfx::IndexType::None; pd.cull = gfx::CullMode::None;
    pd.depthTest = pd.depthWrite = false;
    pd.label = "reflection probe GGX prefilter";
    probeFilterPipe_ = r.dev_->createPipeline(pd);
    if (!probeFilterPipe_.valid()) { probeStats_.error = "reflection probe prefilter pipeline: " + r.dev_->lastError(); return false; }
    return probeFilterVB_.valid();
}

void ReflectionProbePass::shutdown(Renderer3D& r) {
    if (!r.dev_) return;
    for (auto& f : probeFaces_) if (f.valid()) { r.retireRenderTargets(f); f = {}; }
    if (probeFaceDepth_.valid()) r.retireRenderTargets({}, probeFaceDepth_);
    if (probeAtlas_.valid()) r.retireRenderTargets(probeAtlas_);
    probeFaceDepth_ = probeAtlas_ = {};
    probeFaceSize_ = 0;
    if (probeFilterPipe_.valid()) r.dev_->destroyPipeline(probeFilterPipe_);
    if (probeFilterShader_.valid()) r.dev_->destroyShader(probeFilterShader_);
    if (probeFilterVB_.valid()) r.dev_->destroyBuffer(probeFilterVB_);
    probeFilterPipe_ = {}; probeFilterShader_ = {}; probeFilterVB_ = {};
    probeInitTried_ = false;
    std::fill(probeBaked_.begin(), probeBaked_.end(), uint8_t(0));
    std::fill(probeDirty_.begin(), probeDirty_.end(), uint8_t(1));
    probeStats_.baked = 0;
}

void ReflectionProbePass::bakePending(Renderer3D& r, PostProcess* post) {
    probeStats_.bakedThisFrame = 0;
    if (probeBakeDelay_ > 0) { --probeBakeDelay_; probeCaptureKeep_ = false; return; }
    if (!probeCaptureKeep_ || !reflectionProbesEnabled_ || reflectionProbes_.empty() || !r.dev_) { probeCaptureKeep_ = false; return; }
    if (!initPasses(r)) { probeCaptureKeep_ = false; return; }
    const auto t0 = std::chrono::steady_clock::now();
    const int n = int(reflectionProbes_.size());
    // Atlas: one 130 x 264 tile per probe, cleared once (unbaked tiles are never sampled).
    if (!probeAtlas_.valid()) {
        gfx::TextureDesc td;
        td.width = reflection_probe::atlasWidth(n); td.height = reflection_probe::atlasHeight(n);
        td.format = gfx::PixelFormat::RGBA16F; td.filter = gfx::Filter::Linear; td.renderTarget = true;
        td.label = "reflection probe atlas";
        probeAtlas_ = r.dev_->createTexture(td);
        if (!probeAtlas_.valid()) { probeStats_.error = "reflection probe atlas allocation failed"; probeCaptureKeep_ = false; return; }
        gfx::PassDesc clear;
        clear.colorTarget = probeAtlas_; clear.clearDepthEnabled = false;
        clear.clearColor[0] = clear.clearColor[1] = clear.clearColor[2] = 0.f; clear.clearColor[3] = 1.f;
        r.dev_->beginPass(clear); r.dev_->endPass();
        std::fill(probeBaked_.begin(), probeBaked_.end(), uint8_t(0));
        probeStats_.atlasWidth = td.width; probeStats_.atlasHeight = td.height;
    }
    // The frame's colour space decides the face format (model pipelines match the main pass).
    r.post_ = post && post->active() ? post : nullptr;
    const bool linear = r.post_ && r.post_->linearScene();
    r.hdrFrame_ = linear;
    r.lights.setLinearScene(linear);
    int size = 16;
    for (const auto& p : reflectionProbes_) size = std::max(size, p.resolution);
    if (size != probeFaceSize_ || linear != probeFaceLinear_ || !probeFaceDepth_.valid()) {
        for (auto& f : probeFaces_) if (f.valid()) { r.retireRenderTargets(f); f = {}; }
        if (probeFaceDepth_.valid()) { r.retireRenderTargets({}, probeFaceDepth_); probeFaceDepth_ = {}; }
        gfx::TextureDesc td;
        td.width = td.height = size; td.renderTarget = true; td.filter = gfx::Filter::Linear;
        td.format = linear ? gfx::PixelFormat::RGBA16F : gfx::PixelFormat::RGBA8;
        td.label = "reflection probe face";
        bool ok = true;
        for (auto& f : probeFaces_) { f = r.dev_->createTexture(td); ok = ok && f.valid(); }
        gfx::TextureDesc dd = td; dd.format = gfx::PixelFormat::Depth; dd.filter = gfx::Filter::Nearest; dd.label = "reflection probe face depth";
        probeFaceDepth_ = ok ? r.dev_->createTexture(dd) : gfx::TextureHandle{};
        if (!ok || !probeFaceDepth_.valid()) {
            probeStats_.error = "reflection probe face allocation failed";
            probeCaptureKeep_ = false;
            return;
        }
        probeFaceSize_ = size; probeFaceLinear_ = linear;
    }

    // Everything the main view set up for this frame is restored after the bake.
    const mat4 savedVP = r.viewProj_, savedInv = r.invViewProj_, savedLight = r.sunShadow_.lightViewProj();
    const float3 savedCam = r.camPos_, savedFwd = r.camFwd_;
    const float savedTexel = r.sunShadow_.shadowTexelWorld(), savedExtent = r.sunShadow_.shadowExtent();
    const auto savedBounds = r.shadowBoundsState();
    const bool savedSsr = r.sceneCapture_.ssrThisFrame(), savedAux = r.auxiliaryModelPass_, savedMain = r.geometryMainView_;
    const bool savedMirror = r.planarMirrorPass_, savedDebug = r.drawCallDebug_, savedProfiling = r.profiling_;
    const int savedW = r.sceneW_, savedH = r.sceneH_;
    probeBakePass_ = true;
    r.sceneCapture_.setSsrThisFrame(false); r.auxiliaryModelPass_ = true; r.geometryMainView_ = false;
    r.planarMirrorPass_ = true;   // no small-part / submerged culls of the water reflection
    r.drawCallDebug_ = false; r.profiling_ = false;
    int budget = probeBakeBudget_ > 0 ? probeBakeBudget_ : n;
    for (int i = 0; i < n && budget > 0; ++i) {
        if (!probeDirty_[size_t(i)] || !reflectionProbes_[size_t(i)].enabled) continue;
        bakeOne(r, size_t(i));
        probeDirty_[size_t(i)] = 0;
        probeBaked_[size_t(i)] = r.dev_->gpuHealthy() ? 1 : 0;
        ++probeStats_.bakedThisFrame; ++probeStats_.bakes; --budget;
    }
    probeBakePass_ = false;
    r.viewProj_ = savedVP; r.invViewProj_ = savedInv; r.sunShadow_.setLightViewProj(savedLight);
    r.camPos_ = savedCam; r.camFwd_ = savedFwd;
    r.sunShadow_.setShadowTexelWorld(savedTexel); r.sunShadow_.setShadowExtent(savedExtent);
    r.restoreShadowBounds(savedBounds);
    r.sceneCapture_.setSsrThisFrame(savedSsr); r.auxiliaryModelPass_ = savedAux; r.geometryMainView_ = savedMain;
    r.planarMirrorPass_ = savedMirror; r.drawCallDebug_ = savedDebug; r.profiling_ = savedProfiling;
    r.sceneW_ = savedW; r.sceneH_ = savedH;
    r.currentPipe_ = {};
    probeCaptureKeep_ = false;
    probeStats_.baked = int(std::count(probeBaked_.begin(), probeBaked_.end(), uint8_t(1)));
    probeStats_.pending = int(std::count(probeDirty_.begin(), probeDirty_.end(), uint8_t(1)));
    probeStats_.lastBakeMs = std::chrono::duration<float, std::milli>(std::chrono::steady_clock::now() - t0).count();
}

void ReflectionProbePass::bakeOne(Renderer3D& r, size_t index) {
    const ReflectionProbe& probe = reflectionProbes_[index];
    const bool zeroToOne = r.dev_->info().clipDepthZeroToOne;
    const int size = probeFaceSize_;
    auto drawItem = [&](const Renderer3D::DrawItem& it) {
        DrawUniformsP u{};
        std::memcpy(u.model, it.model.m, sizeof u.model);
        u.color[0] = it.color.x; u.color[1] = it.color.y; u.color[2] = it.color.z; u.color[3] = it.color.w;
        u.params[0] = (it.flags & kDrawUnlit) ? 1.f : 0.f;
        u.params[1] = it.specular;
        u.params[2] = (it.flags & kDrawNoReceiveShadow) ? 0.f : 1.f;
        u.params[3] = it.emissive;
        r.dev_->setUniforms(0, &u, sizeof u);
        r.dev_->setVertexBuffer(it.mesh->vb);
        r.dev_->setIndexBuffer(it.mesh->ib);
        r.dev_->drawIndexed(it.mesh->indexCount);
        ++r.drawCalls_;
    };

    // Sun shadow fitted to the probe box (the main view's map may not cover this room).
    if (r.sunShadow_.quality() != ShadowQuality::Off && r.sunShadow_.shadowMap().valid()) {
        r.setShadowBounds(probe.boxMin - float3{1, 1, 1}, probe.boxMax + float3{1, 1, 1});
        r.sunShadow_.fit(r, r.cam_, 1.f);
        gfx::PassDesc sp;
        sp.depthTarget = r.sunShadow_.shadowMap();
        sp.clearColorEnabled = false;
        sp.clearDepthEnabled = true;
        sp.requireLinkedPrograms = true; // baked once: a draw skipped for a building program would stay missing
        r.dev_->beginPass(sp);
        r.dev_->setViewport({0, 0, r.sunShadow_.shadowSize(), r.sunShadow_.shadowSize()});
        r.dev_->setPipeline(r.shadowPipe_);
        r.uploadFrameUniforms(true);
        for (const auto& it : r.items_) {
            if (it.flags & (kDrawNoCastShadow | kDrawUnlit) || it.color.w < 0.99f) continue;
            DrawUniformsP u{};
            std::memcpy(u.model, it.model.m, sizeof u.model);
            r.dev_->setUniforms(0, &u, sizeof u);
            r.dev_->setVertexBuffer(it.mesh->vb);
            r.dev_->setIndexBuffer(it.mesh->ib);
            r.dev_->drawIndexed(it.mesh->indexCount);
            ++r.drawCalls_;
        }
        r.currentPipe_ = {};
        r.renderModels(0);
        r.dev_->endPass();
    }

    // Six faces, +X,-X,+Y,-Y,+Z,-Z (CameraPanorama order), world-aligned.
    Camera base;
    base.setPose(probe.position, quat{});
    const float3 e = probe.boxMax - probe.boxMin;
    base.zNear = 0.05f;
    base.zFar = std::max(200.f, 4.f * length(e));
    const auto views = makeCubemapCameraViews(base, {1, 2, 3, 4, 5, 6}, size, probeFaceLinear_, 0.f);
    float3 clear = (r.lighting.fogColor + r.lighting.skyColor) * 0.5f;
    if (probeFaceLinear_) {
        auto decode = [](float c) { c = std::max(c, 0.0f); return c <= 0.04045f ? c / 12.92f : std::pow((c + 0.055f) / 1.055f, 2.4f); };
        clear = {decode(clear.x), decode(clear.y), decode(clear.z)};
    }
    r.sceneW_ = r.sceneH_ = size;
    for (int f = 0; f < 6; ++f) {
        const Camera& c = views[size_t(f)].camera;
        r.viewProj_ = c.proj(1.f, zeroToOne) * c.view();
        r.invViewProj_ = r.viewProj_.inverse();
        r.camPos_ = probe.position;
        r.camFwd_ = c.rotation.rotate({0, 0, -1});
        gfx::PassDesc pass;
        pass.colorTarget = probeFaces_[size_t(f)];
        pass.depthTarget = probeFaceDepth_;
        pass.clearColor[0] = clear.x; pass.clearColor[1] = clear.y; pass.clearColor[2] = clear.z; pass.clearColor[3] = 1;
        pass.requireLinkedPrograms = true; // baked once (see the shadow pass above)
        r.dev_->beginPass(pass);
        r.dev_->setViewport({0, 0, size, size});
        r.dev_->setScissor({});
        r.dev_->setPipeline(r.litPipe_);
        r.uploadFrameUniforms(false);
        r.bindShadowMap(0);
        r.lights.bind(2, 1, 2);
        r.sceneCapture_.bindTraceTextures(r);
        r.dev_->setTexture(6, r.white_);
        for (const auto& it : r.items_) if (it.color.w >= 0.99f && !(it.flags & kDrawWaterSurface)) drawItem(it);
        r.currentPipe_ = {};
        r.renderModels(1);
        bool blendedItems = false;
        for (const auto& it : r.items_) {
            if (it.color.w >= 0.99f || (it.flags & kDrawWaterSurface)) continue;
            if (!blendedItems) {
                r.dev_->setPipeline(r.litBlendPipe_); r.uploadFrameUniforms(false); r.bindShadowMap(0);
                r.lights.bind(2, 1, 2); r.sceneCapture_.bindTraceTextures(r); r.dev_->setTexture(6, r.white_); blendedItems = true;
            }
            drawItem(it);
        }
        r.currentPipe_ = {};
        r.renderModels(2);
        r.dev_->endPass();
    }

    // GGX prefilter of the six faces into this probe's atlas tile (full atlas height: x offset only).
    gfx::PassDesc filter;
    filter.colorTarget = probeAtlas_;
    filter.clearColorEnabled = false;
    filter.clearDepthEnabled = false;
    filter.requireLinkedPrograms = true;
    r.dev_->beginPass(filter);
    r.dev_->setViewport({probeTiles_[index] * reflection_probe::kTileWidth, 0, reflection_probe::kTileWidth, reflection_probe::kTileHeight});
    r.dev_->setScissor({});
    r.dev_->setPipeline(probeFilterPipe_);
    const float params[4] = {r.dev_->info().renderTargetFlipY ? 1.f : 0.f, probeFaceLinear_ ? 1.f : 0.f, 0.f, 0.f};
    r.dev_->setUniforms(0, params, sizeof params);
    for (int i = 0; i < 6; ++i) r.dev_->setTexture(i, probeFaces_[size_t(i)]);
    r.dev_->setVertexBuffer(probeFilterVB_);
    r.dev_->draw(3);
    r.dev_->endPass();
    r.currentPipe_ = {};
}

void ReflectionProbePass::updateActive(Renderer3D& r) {
    probeActive_.clear();
    probeUniforms_.fill(0.f);
    probeStats_.active = 0;
    if (!r.reflectionProbesBound()) return;
    probeActive_ = reflection_probe::selectActive(reflectionProbes_, probeBaked_, r.camPos_,
        [&](const ReflectionProbe& p) { return modelBoxVisible(r.viewProj_, p.boxMin, p.boxMax); });
    reflection_probe::packUniforms(reflectionProbes_, probeActive_, probeTiles_, int(reflectionProbes_.size()), probeUniforms_.data());
    probeStats_.active = int(probeActive_.size());
}

void ReflectionProbePass::beginScene(const Renderer3D& r) {
    // A probe bake this frame needs the models around the probes, not only those the camera sees.
    probeCaptureKeep_ = false;
    if (reflectionProbesEnabled_ && probeBakeDelay_ <= 0 && r.dev_) {
        for (size_t i = 0; i < reflectionProbes_.size(); ++i) {
            if (i >= probeDirty_.size() || !probeDirty_[i] || !reflectionProbes_[i].enabled) continue;
            const ReflectionProbe& p = reflectionProbes_[i];
            const float3 e = p.boxMax - p.boxMin;
            const float m = std::max(std::max(e.x, e.y), e.z);
            const float3 lo = p.boxMin - float3{m, m, m}, hi = p.boxMax + float3{m, m, m};
            probeCaptureMin_ = probeCaptureKeep_ ? min3(probeCaptureMin_, lo) : lo;
            probeCaptureMax_ = probeCaptureKeep_ ? max3(probeCaptureMax_, hi) : hi;
            probeCaptureKeep_ = true;
        }
    }
}

} // namespace nemi::render
