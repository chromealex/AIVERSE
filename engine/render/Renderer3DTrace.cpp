// Traced lighting ("trace" tier, Shaders.h NEMI_*_TRACE / NEMI_*_SSR). No ray-tracing API: the GLES 3.0
// floor has none, so the rays are marched in the fragment shaders against data every backend has.
//
//   * Terrain shadows: every lit shader marches the sun ray over a 16-bit height map of the whole
//     map (built by the terrain renderer, Renderer3D::setHeightField). Cliffs and mountains cast long,
//     soft shadows at dawn and dusk even far outside the shadow map, which only fits the visible ground.
//   * Screen-space reflections on water: with water in the scene the opaque part of the main pass is
//     drawn into colour + depth textures, blitted (restoring depth) into the real main pass, and the
//     water's lit shader marches the reflected view ray against that depth. A hit replaces the planar
//     reflection at the pixel (banks, cliffs, terrain - everything the mirrored pass skips).
//
// Cost: ~20 height-map samples per lit pixel + one fullscreen blit + up to 20 depth samples per water
// pixel. High shadows only (desktop, recent phones); the quality governor turns it off with them.
#include "Renderer3D.h"
#include "shaders/generated/scene_copy.h"
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <string>

namespace nemi::render {

namespace {
struct BlitUniforms { float params[4]; };
} // namespace

bool Renderer3D::defaultTraceFor(const gfx::Device& dev, bool mobile) {
    if (const char* e = std::getenv("NEMI_TRACE")) { std::string v = e; return v != "off" && v != "0"; }
    return defaultQualityFor(dev, mobile) == ShadowQuality::High;
}

bool Renderer3D::traceActive() const {
    if (!sceneCapture_.traceWanted_ || sunShadow_.quality_ != ShadowQuality::High || !dev_) return false;
    if (const char* e = std::getenv("NEMI_TRACE")) { std::string v = e; if (v == "off" || v == "0") return false; }
    return true;
}

bool SceneCapturePass::init(Renderer3D& r) {
    gfx::ShaderDesc bs; bs.glslVertex = scene_copy::kVertex; bs.glslFragment = scene_copy::kFragment; bs.msl = scene_copy::kMetal;
    bs.uniformSlots = 1; bs.textureSlots = 2; bs.label = "scene blit";
    blitShader_ = r.dev_->createShader(bs);
    if (!blitShader_.valid()) return false;
    gfx::PipelineDesc p;
    p.shader = blitShader_;
    p.attrs[0] = {0, gfx::VertexFormat::Float2, 0};
    p.attrCount = 1; p.stride = 8;
    p.indexType = gfx::IndexType::None;
    p.cull = gfx::CullMode::None;
    p.depthTest = true; p.depthWrite = true;    // GL writes depth only with the test on: the main pass clears to 1, LEQUAL always passes
    p.label = "scene blit";
    blitPipe_ = r.dev_->createPipeline(p);
    if (!blitPipe_.valid()) return false;
    const float tri[6] = {-1, -1, 3, -1, -1, 3};
    gfx::BufferDesc vb; vb.size = sizeof tri; vb.data = tri; vb.label = "scene blit";
    blitVB_ = r.dev_->createBuffer(vb);
    if (!blitVB_.valid()) return false;
    // placeholders for the scene slots when nothing was captured (depth 1 = nothing hit) and for the
    // height field (range 0 in the uniforms keeps the march off anyway)
    gfx::TextureDesc dd; dd.width = dd.height = 4; dd.format = gfx::PixelFormat::Depth; dd.renderTarget = true;
    dd.filter = gfx::Filter::Nearest; dd.label = "trace dummy depth";
    dummyDepth_ = r.dev_->createTexture(dd);
    if (!dummyDepth_.valid()) return false;
    const uint32_t px[16] = {};
    gfx::TextureDesc hd; hd.width = hd.height = 4; hd.data = px; hd.filter = gfx::Filter::Nearest; hd.label = "trace dummy height";
    dummyHeight_ = r.dev_->createTexture(hd);
    // (the dummy depth is never sampled: the shaders test trace2.w first; its contents may stay undefined)
    // Renderer3D::init handles any failure by waiting for genuine GPU idle
    // then calling shutdownTrace, including all resources created above.
    return dummyHeight_.valid();
}

void SceneCapturePass::shutdown(Renderer3D& r) {
    if (!r.dev_) return;
    for(auto& t:sceneTargets_)
        r.retireRenderTargets(t.color,t.depth);
    sceneTargets_.clear();
    for (auto t : {dummyDepth_, dummyHeight_}) if (t.valid()) r.dev_->destroyTexture(t);
    sceneColor_ = sceneDepth_ = dummyDepth_ = dummyHeight_ = {};
    if (blitPipe_.valid()) r.dev_->destroyPipeline(blitPipe_);
    if (blitShader_.valid()) r.dev_->destroyShader(blitShader_);
    if (blitVB_.valid()) r.dev_->destroyBuffer(blitVB_);
    blitPipe_ = {}; blitShader_ = {}; blitVB_ = {};
}

void Renderer3D::bindTrace(int slot) {
    const bool on = traceActive() && sceneCapture_.heightField_.tex.valid() && sceneCapture_.heightField_.heightRange > 0;
    dev_->setTexture(slot, on ? sceneCapture_.heightField_.tex : sceneCapture_.dummyHeight_);
}

void SceneCapturePass::bindTextures(Renderer3D& r, int colorSlot, int depthSlot) {
    const bool on = ssrThisFrame_ && sceneColor_.valid() && sceneDepth_.valid();
    r.dev_->setTexture(colorSlot, on ? sceneColor_ : r.black_);
    r.dev_->setTexture(depthSlot, on ? sceneDepth_ : dummyDepth_);
}

bool SceneCapturePass::begin(Renderer3D& r, int w, int h) {
    if (!blitPipe_.valid() || w <= 0 || h <= 0) return false;
    ++traceFrame_;
    auto reportCache=[&](){
        captureTransferStats_.cacheLiveEntries=uint32_t(sceneTargets_.size());
        captureTransferStats_.cacheEstimatedBytes=sceneCaptureCacheBytes(sceneTargets_);
        captureTransferStats_.cacheBudgetBytes=sceneCaptureCacheBudget_;
        captureTransferStats_.cacheOverBudget=captureTransferStats_.cacheEstimatedBytes>sceneCaptureCacheBudget_;
    };
    SceneTarget* t = nullptr;
    for (auto& s : sceneTargets_) if (s.w == w && s.h == h && s.hdr == r.hdrFrame_) { t = &s; break; }
    captureTransferStats_.cacheHit=t!=nullptr;
    if (!t) {
        // Acquire before eviction: a failed allocation must not discard
        // previously valid sizes. Never reduce resolution to meet the budget.
        gfx::TextureDesc cd; cd.width = w; cd.height = h; cd.renderTarget = true; cd.filter = gfx::Filter::Linear; cd.label = "scene colour";
        gfx::TextureDesc dd; dd.width = w; dd.height = h; dd.format = gfx::PixelFormat::Depth; dd.renderTarget = true;
        dd.filter = gfx::Filter::Nearest; dd.label = "scene depth";
        cd.format = r.hdrFrame_ ? gfx::PixelFormat::RGBA16F : gfx::PixelFormat::RGBA8;
        SceneTarget n; n.hdr = r.hdrFrame_; n.w = w; n.h = h; n.color = r.dev_->createTexture(cd); n.depth = r.dev_->createTexture(dd);
        if(!n.color.valid() || !n.depth.valid()) {
            r.retireRenderTargets(n.color,n.depth);
            captureTransferStats_.cacheAllocationFailed=true;reportCache();
            return false; // keep previous resident captures
        }
        sceneTargets_.push_back(n);
        t = &sceneTargets_.back();
        captureTransferStats_.cacheAllocated=true;
    }
    t->lastUse = traceFrame_;
    sceneColor_ = t->color; sceneDepth_ = t->depth;
    // Keep handles, not the vector pointer: erasing an earlier LRU entry
    // invalidates pointers. Retire only non-current targets via GPU fences.
    for(;;){
        const auto victim=chooseSceneCaptureEviction(sceneTargets_,traceFrame_,sceneCaptureCacheBudget_);
        if(victim==kNoSceneCaptureEviction)break;
        const auto old=sceneTargets_[victim];
        r.retireRenderTargets(old.color,old.depth);
        sceneTargets_.erase(sceneTargets_.begin()+long(victim));
        ++captureTransferStats_.cacheEvicted;
    }
    reportCache();
    gfx::PassDesc p;
    p.colorTarget = sceneColor_;
    p.depthTarget = sceneDepth_;
    std::memcpy(p.clearColor, r.postOut_.clearColor, sizeof p.clearColor);
    if (r.hdrFrame_) for (int i = 0; i < 3; ++i) {
        const float c = std::max(p.clearColor[i], 0.0f);
        p.clearColor[i] = c <= 0.04045f ? c / 12.92f : std::pow((c + 0.055f) / 1.055f, 2.4f);
    }
    p.clearColorEnabled = true; p.clearDepthEnabled = true;
    r.dev_->beginPass(p);
    return true;
}

void SceneCapturePass::end(Renderer3D& r, const gfx::PassDesc& mainPass, int w, int h,bool nativeTransfer) {
    r.dev_->endPass();
    ssrThisFrame_ = true;
    captureTransferStats_.width=w;captureTransferStats_.height=h;
    gfx::PassDesc mp = mainPass;
    if(nativeTransfer){
        captureTransferStats_.attempted=true;
        if(r.dev_->copyColorDepth(sceneColor_,sceneDepth_,mainPass.colorTarget,mainPass.depthTarget)){
            captureTransferStats_.nativeCopied=true;
            mp.clearColorEnabled=false;mp.clearDepthEnabled=false;
            r.dev_->beginPass(mp);
            r.dev_->setViewport({0,0,w,h});
            return;
        }
        // A failed native transfer may have partially modified the target.
        // The ordinary fullscreen path overwrites all color and clears depth.
    }
    captureTransferStats_.shaderRestored=true;
    mp.clearColorEnabled = false;   // the blit covers the whole target (colour and depth)
    mp.clearDepthEnabled = true;
    r.dev_->beginPass(mp);
    r.dev_->setViewport({0, 0, w, h});
    r.dev_->setPipeline(blitPipe_);
    BlitUniforms u{};
    u.params[0] = r.dev_->info().renderTargetFlipY ? 1.0f : 0.0f;
    // Exact fetch is legal only for matching unscaled single-sample
    // offscreen attachments at a zero-origin viewport, with no Y flip.
    gfx::TextureInfo sourceColor{},sourceDepth{},targetColor{},targetDepth{};
    const auto exactExtent=[&](const gfx::TextureInfo& info){
        return info.width==w&&info.height==h&&info.sampleCount==1;
    };
    if(r.dev_->info().backend==gfx::Backend::GLES3&&u.params[0]==0.f&&
       r.dev_->textureInfo(sceneColor_,sourceColor)&&r.dev_->textureInfo(sceneDepth_,sourceDepth)&&
       r.dev_->textureInfo(mainPass.colorTarget,targetColor)&&r.dev_->textureInfo(mainPass.depthTarget,targetDepth)&&
       exactExtent(sourceColor)&&exactExtent(sourceDepth)&&exactExtent(targetColor)&&exactExtent(targetDepth)&&
       sourceColor.format==targetColor.format&&sourceDepth.format==targetDepth.format)
        u.params[1]=1.f;
    r.dev_->setUniforms(0, &u, sizeof u);
    r.dev_->setTexture(0, sceneColor_);
    r.dev_->setTexture(1, sceneDepth_);
    r.dev_->setVertexBuffer(blitVB_);
    r.dev_->draw(3);
    ++r.drawCalls_;
}

void SceneCapturePass::setScreenReflections(float maxDistance, float thickness, int steps) {
    if (std::isfinite(maxDistance) && maxDistance > 0.f) ssrDistance_ = std::min(maxDistance, 1000.f);
    if (std::isfinite(thickness) && thickness > 0.f) ssrThickness_ = std::min(thickness, 20.f);
    if (steps > 0) ssrSteps_ = std::clamp(steps, 4, 64);
}

} // namespace nemi::render
