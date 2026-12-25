#include "Renderer3D.h"
#include "Renderer3DDrawUniforms.h"
#include "Renderer3DFrameUniforms.h"
#include "SunShadowReceiverFeedback.h"
#include "VirtualShadowLocalFeedback.h"
#include "SunShadowCasterPages.h"
#include "VirtualShadowLocalCasterPages.h"
#include "VirtualShadowLightRegistry.h"
#include "VirtualShadowSurfaceShaders.h"
#include "LumaWeaveShadowGpuPacket.h"
#include "SunShadowTerrainShaders.h"
#include "SunShadowSamplingShaders.h"
#include "ModelVisibility.h"
#include "Shaders.h"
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

namespace aiverse::render {

using renderer3d_detail::DrawUniforms;
using renderer3d_detail::FrameUniforms;
using renderer3d_detail::SunVsmExtendedFrameUniforms;

namespace {
void put3(float* d, float3 v, float w) { d[0] = v.x; d[1] = v.y; d[2] = v.z; d[3] = w; }
} // namespace

void SunShadowMapPass::fit(Renderer3D& r, const Camera& cam, float aspect) {
    // Fit an orthographic light frustum around the part of the ground the camera sees.
    float3 pts[8];
    int n = 0;
    const float w = 1000.0f, h = w / aspect;
    const float sx[4] = {0, w, 0, w}, sy[4] = {0, 0, h, h};
    for (int i = 0; i < 4; ++i) {
        float3 g;
        if (!cam.screenToGround(sx[i], sy[i], w, h, g) || length(g - cam.target) > cam.distance * 3.0f) {
            float3 o, d;
            cam.screenRay(sx[i], sy[i], w, h, o, d);
            float3 flatD = normalize(float3{d.x, 0, d.z});
            g = cam.target + flatD * (cam.distance * 1.6f);
        }
        pts[n++] = g;
        pts[n++] = g + float3{0, 5.0f, 0}; // tall objects
    }
    if (hasShadowBounds_) {
        n=0;
        for(int z=0;z<2;++z)for(int y=0;y<2;++y)for(int x=0;x<2;++x)
            pts[n++]={x?shadowBoundsMax_.x:shadowBoundsMin_.x,y?shadowBoundsMax_.y:shadowBoundsMin_.y,z?shadowBoundsMax_.z:shadowBoundsMin_.z};
    }
    const float3 center=hasShadowBounds_?(shadowBoundsMin_+shadowBoundsMax_)*.5f:cam.target;
    float3 L = normalize(r.lighting.sunDir);
    float3 up = std::fabs(L.y) > 0.99f ? float3{0, 0, 1} : float3{0, 1, 0};
    mat4 view = mat4::lookAt(center + L * 60.0f, center, up);
    float minX = 1e9f, maxX = -1e9f, minY = 1e9f, maxY = -1e9f, minZ = 1e9f, maxZ = -1e9f;
    for (int i = 0; i < n; ++i) {
        float3 p = view.transformPoint(pts[i]);
        minX = std::min(minX, p.x); maxX = std::max(maxX, p.x);
        minY = std::min(minY, p.y); maxY = std::max(maxY, p.y);
        minZ = std::min(minZ, p.z); maxZ = std::max(maxZ, p.z);
    }
    // texel snapping keeps shadow edges stable while the camera pans
    float size = std::max(maxX - minX, maxY - minY) + shadowLateralPadding_;
    float texel = size / float(std::max(shadowSize_, 16));
    shadowTexelWorld_ = texel;
    shadowExtent_ = size;
    float cx = std::floor((minX + maxX) * 0.5f / texel) * texel, cy = std::floor((minY + maxY) * 0.5f / texel) * texel;
    mat4 proj = mat4::ortho(cx - size * 0.5f, cx + size * 0.5f, cy - size * 0.5f, cy + size * 0.5f,
                            -maxZ - shadowNearPadding_, -minZ + shadowFarPadding_, r.dev_->info().clipDepthZeroToOne);
    lightViewProj_ = proj * view;
}

bool SunShadowMapPass::setCascade(Renderer3D& r, float farRadius, int size) {
    if (!std::isfinite(farRadius) || farRadius <= 0.0f) {
        farShadowRadius_ = 0.0f; farShadowActive_ = farRenderThisFrame_ = farSampleValid_ = false;
        if (r.dev_ && farShadowMap_.valid()) r.retireRenderTargets(farShadowMap_);
        farShadowMap_ = {};
        farShadowSize_ = 0;
        return true;
    }
    if (!r.dev_ || r.dev_->maxFragmentTextureSlots() <= Renderer3D::kSunFarShadowSlot) return false;
    const auto backend = r.dev_->info().backend;
    if (backend != gfx::Backend::Metal && backend != gfx::Backend::Vulkan) return false;
    size = std::clamp(size, 512, 8192);
    if (!farShadowMap_.valid() || farShadowSize_ != size) {
        gfx::TextureDesc td;
        td.width = td.height = size;
        td.format = gfx::PixelFormat::Depth;
        td.renderTarget = true;
        td.compare = false;
        td.filter = gfx::Filter::Nearest;
        td.label = "sun shadow far cascade";
        auto replacement = r.dev_->createTexture(td);
        if (!replacement.valid()) return false;
        r.retireRenderTargets(farShadowMap_);
        farShadowMap_ = replacement;
        farShadowSize_ = size;
        farSampleValid_ = false;
    }
    if (std::min(farRadius, 20000.0f) != farShadowRadius_) farSampleValid_ = false;
    farShadowRadius_ = std::min(farRadius, 20000.0f);
    return true;
}

// The far cascade covers a square of 2 * radius around a point half a radius ahead of the eye
// (flattened view direction), so the map spends its texels where the camera looks.
void SunShadowMapPass::fitFar(Renderer3D& r, const Camera& cam) {
    farShadowActive_ = farRenderThisFrame_ = false;
    if (quality_ == ShadowQuality::Off || quality_ == ShadowQuality::Low) {
        // Keep the allocation across governor transitions but refresh before sampling again.
        farSampleValid_ = false;
        return;
    }
    if (farShadowRadius_ <= 0.0f || !farShadowMap_.valid() || farShadowSize_ <= 0 || !r.dev_ ||
        cam.ortho) return;   // independent of setShadowBounds (the near map)
    const float R = farShadowRadius_;
    const float3 eye = cam.eye();
    float3 fwd = cam.target - eye;
    fwd.y = 0.0f;
    const float fl = length(fwd);
    fwd = fl > 1e-4f ? fwd * (1.0f / fl) : float3{0, 0, 1};
    const float3 center = eye + fwd * (R * 0.5f);
    const float halfH = std::max(R * 0.35f, 150.0f);
    const float3 L = normalize(r.lighting.sunDir);
    const float3 up = std::fabs(L.y) > 0.99f ? float3{0, 0, 1} : float3{0, 1, 0};
    const mat4 view = mat4::lookAt(center + L * 60.0f, center, up);
    float minX = 1e30f, maxX = -1e30f, minY = 1e30f, maxY = -1e30f, minZ = 1e30f, maxZ = -1e30f;
    for (int i = 0; i < 8; ++i) {
        const float3 c = center + float3{(i & 1) ? R : -R, (i & 2) ? halfH : -halfH, (i & 4) ? R : -R};
        const float3 p = view.transformPoint(c);
        minX = std::min(minX, p.x); maxX = std::max(maxX, p.x);
        minY = std::min(minY, p.y); maxY = std::max(maxY, p.y);
        minZ = std::min(minZ, p.z); maxZ = std::max(maxZ, p.z);
    }
    const float size = std::max(maxX - minX, maxY - minY) + 2.0f;
    const float texel = size / float(farShadowSize_);
    const float cx = std::floor((minX + maxX) * 0.5f / texel) * texel, cy = std::floor((minY + maxY) * 0.5f / texel) * texel;
    const float zn = -maxZ - 600.0f, zf = -minZ + 10.0f;   // casters up to 600 m towards the sun
    const mat4 proj = mat4::ortho(cx - size * 0.5f, cx + size * 0.5f, cy - size * 0.5f, cy + size * 0.5f,
                                  zn, zf, r.dev_->info().clipDepthZeroToOne);
    farLightViewProj_ = proj * view;
    farShadowTexelWorld_ = texel;
    farShadowDepthRange_ = std::max(zf - zn, 1.0f);
    farShadowActive_ = true;
    farRenderThisFrame_ = !farSampleValid_ || dot(L, farSampleSunDir_) < 0.99999f ||
                          ++farFramesSince_ >= farRefreshFrames_;
}

const SunShadowReceiverFeedback* Renderer3D::sunVsmStreamingFeedback()const {
    // Advisory previous completed feedback, before any new residency
    // mutation. Do not initialize, capture or consume GPU feedback here.
    if(virtualShadows_.localVsmOnly_||!virtualShadows_.sunVsmCasterCollecting_||!virtualShadows_.sunVsmCasterRequested_||!virtualShadows_.sunVsmPageJobs_||
       !dev_||!geometryMainView_||auxiliaryModelPass_||!virtualShadows_.sunVsmReceiverFeedback_||
       !virtualShadows_.sunVsmSourceBounds_.set||sunShadow_.quality_!=ShadowQuality::High)return nullptr;
    const auto& feedback=*virtualShadows_.sunVsmReceiverFeedback_;
    const auto& p=feedback.projection();
    const auto& stats=feedback.stats();
    if(!feedback.ready()||!p.valid()||p.worldEpoch!=virtualShadows_.sunVsmCasterEpoch_||
       p.audience!=virtualShadows_.sunVsmAudience_||virtualShadows_.sunVsmAudienceChanged_||
       stats.expired||!stats.validFrame||feedback.requests().empty()||
       !sunVsmFeedbackFresh(stats.consumedFence,dev_->gpuSubmissionFence()))return nullptr;
    // The light basis and depth interval must still describe this view.
    SunVsmProjectionTracker current;
    if(!current.update(lighting.sunDir,{virtualShadows_.sunVsmSourceBounds_.lo,virtualShadows_.sunVsmSourceBounds_.hi},
                       virtualShadows_.sunVsmCasterEpoch_,virtualShadows_.sunVsmAudience_))return nullptr;
    const auto& q=current.projection();
    if(!sunVsmSamePoint(p.towardsSun,q.towardsSun)||!sunVsmSamePoint(p.right,q.right)||
       !sunVsmSamePoint(p.up,q.up)||p.minLightZ!=q.minLightZ||p.maxLightZ!=q.maxLightZ||
       !sunVsmSameFeedbackFrame(feedback.frame(),p.frameAt(cam_.target)))return nullptr;
    return &feedback;
}

bool Renderer3D::queueSunVsmRoadOverlay(CustomDraw fn){
    if(!fn||!virtualShadows_.sunVsmCasterCollecting_||!virtualShadows_.sunVsmCasterPages_||
       customDraws_.sunVsmRoadOverlayCount_||submissions_.modelSubmissionMainEncoded_||
       virtualShadows_.sunVsmCasterPages_->roster().stats().refusal!=SunVsmCasterRefusal::None)return false;
    customDraws_.custom_.push_back(std::move(fn));++customDraws_.sunVsmRoadOverlayCount_;return true;
}
bool Renderer3D::queueSunVsmGroundOverlay(CustomDraw fn){
    if(!fn||!virtualShadows_.sunVsmCasterCollecting_||!virtualShadows_.sunVsmCasterPages_||
       customDraws_.sunVsmGroundOverlayCount_||submissions_.modelSubmissionMainEncoded_||
       virtualShadows_.sunVsmCasterPages_->roster().stats().refusal!=SunVsmCasterRefusal::None)return false;
    customDraws_.custom_.push_back(std::move(fn));++customDraws_.sunVsmGroundOverlayCount_;return true;
}
void Renderer3D::queueSunVsmGameplayOverlay(CustomDraw fn){
    if(!fn)return;
    if(virtualShadows_.sunVsmCasterCollecting_&&!submissions_.modelSubmissionMainEncoded_)++customDraws_.sunVsmGameplayOverlayCount_;
    customDraws_.custom_.push_back(std::move(fn));
}
bool Renderer3D::hasUnqualifiedSunVsmOpaque()const{
    return !customDraws_.customOpaque_.empty()&&(customDraws_.customOpaque_.size()!=1||
        !customDraws_.customOpaque_.front().sunVsmTerrain||!customDraws_.customOpaque_.front().ordinary||
        customDraws_.customOpaque_.front().selected||customDraws_.customOpaque_.front().bind);
}
bool Renderer3D::queueSunVsmTerrainOpaque(CustomDraw fn){
    if(!fn||!virtualShadows_.sunVsmCasterCollecting_||!virtualShadows_.sunVsmCasterPages_||
       !customDraws_.customOpaque_.empty()||submissions_.modelSubmissionMainEncoded_)return false;
    const auto& roster=virtualShadows_.sunVsmCasterPages_->roster();
    if(roster.stats().refusal!=SunVsmCasterRefusal::None||
       std::none_of(roster.draws().begin(),roster.draws().end(),[](const auto& d){
           return d.layout==SunVsmCasterLayout::Terrain;
       }))return false;
    customDraws_.customOpaque_.push_back({std::move(fn),{},{},true});return true;
}

void SunShadowMapPass::renderFar(Renderer3D& r) {
    if (!farShadowActive_ || !farRenderThisFrame_ || !farShadowMap_.valid() ||
        quality_ == ShadowQuality::Off || quality_ == ShadowQuality::Low) return;
    const mat4 savedLVP = lightViewProj_;
    const bool savedAux = r.auxiliaryModelPass_;
    lightViewProj_ = farLightViewProj_;
    r.geometryShadowSize_ = farShadowSize_;
    r.farShadowPass_ = true;
    gfx::PassDesc sp;
    sp.depthTarget = farShadowMap_;
    sp.clearColorEnabled = false;
    sp.clearDepthEnabled = true;
    r.dev_->beginPass(sp);
    r.dev_->setViewport({0, 0, farShadowSize_, farShadowSize_});
    r.dev_->setPipeline(r.shadowPipe_);
    r.uploadFrameUniforms(true);
    for (auto& it : r.items_) {
        if (it.flags & (kDrawNoCastShadow | kDrawUnlit) || it.color.w < 0.99f) continue;
        DrawUniforms u{};
        std::memcpy(u.model, it.model.m, sizeof u.model);
        r.dev_->setUniforms(0, &u, sizeof u);
        r.dev_->setVertexBuffer(it.mesh->vb);
        r.dev_->setIndexBuffer(it.mesh->ib);
        r.dev_->drawIndexed(it.mesh->indexCount);
        ++r.drawCalls_;
    }
    r.auxiliaryModelPass_ = true;   // per-item re-cull against the far frustum, no Strata sun packets
    r.renderModels(0);
    r.auxiliaryModelPass_ = savedAux;
    r.dev_->endPass();
    r.farShadowPass_ = false;
    lightViewProj_ = savedLVP;
    r.geometryShadowSize_ = shadowSize_;
    farSampleViewProj_ = farLightViewProj_;
    farSampleTexel_ = farShadowTexelWorld_;
    farSampleDepthRange_ = farShadowDepthRange_;
    farSampleSunDir_ = normalize(r.lighting.sunDir);
    farSampleValid_ = true;
    farFramesSince_ = 0;
}

bool Renderer3D::addSunVsmGroundMesh(const SunVsmCasterDraw& record){
    if(!virtualShadows_.sunVsmCasterCollecting_||!virtualShadows_.sunVsmCasterPages_)return false;
    gfx::BufferInfo vb{},ib{};
    if(!dev_||!geometryMainView_||auxiliaryModelPass_||!record.valid()||
       record.layout!=SunVsmCasterLayout::Mesh||record.staticCaster||
       !record.sourceGeneration||record.firstIndex||record.baseVertex||
       !dev_->bufferInfo(record.vertex,vb)||!dev_->bufferInfo(record.index,ib)||
       vb.logicalBytes<sizeof(MeshVertex)||
       uint64_t(record.indexCount)*sizeof(uint32_t)>ib.logicalBytes){
        rejectSunVsmCasterSource();return false;
    }
    return virtualShadows_.sunVsmCasterPages_->roster().add(record);
}
void Renderer3D::drawSunVsmGroundRock(const Mesh& mesh){
    // Retain original conventional caster flags, colour and camera tap.
    // Only the VSM roster skips this duplicate of the all-chunk record.
    drawMeshSnapshot(mesh,mat4{},{1,1,1,1},0,.12f);
    items_.back().sunVsmExplicitGroundCaster=true;
}

static float shadowTapOverride() {
    static const float tapsOverride = [] { const char* e = std::getenv("AIVERSE_SHADOW_TAPS"); return e ? float(std::atof(e)) : 0.0f; }();
    return tapsOverride;
}

bool SunShadowMapPass::mobileSingleCompare(const Renderer3D& r) const {
    return r.dev_ && Renderer3D::mobileGlslBackend(*r.dev_) &&
        mobileShadowFilter_ && quality_ == ShadowQuality::Low &&
        !(shadowTapOverride() > 0.f) && !r.lights.hasStaticLightGrid();
}

void Renderer3D::uploadFrameUniforms(bool forShadow,CustomSunFrame* snapshot) {
    FrameUniforms f{};
    std::memcpy(f.viewProj, viewProj_.m, sizeof f.viewProj);
    std::memcpy(f.lightViewProj, sunShadow_.lightViewProj_.m, sizeof f.lightViewProj);
    std::memcpy(f.invViewProj, invViewProj_.m, sizeof f.invViewProj);
    put3(f.sunDir, normalize(lighting.sunDir), lighting.sunIntensity);
    // trace tier: terrain shadows march the height field; SSR when the scene targets are bound this frame
    if (traceActive() && !forShadow) {
        const HeightField& h = sceneCapture_.heightField_;
        f.trace0[0] = h.originX; f.trace0[1] = h.originZ;
        f.trace0[2] = 1.0f / std::max(h.extentX, 1e-3f); f.trace0[3] = 1.0f / std::max(h.extentZ, 1e-3f);
        f.trace1[0] = h.heightMin; f.trace1[1] = h.heightRange;
        f.trace1[2] = std::max(lighting.terrainShadowDistance, 2.0f);
        f.trace1[3] = std::max(lighting.terrainShadowSoftness, 0.005f);
    }
    // .25 = captured opaque depth/colour for NEREID optics only;
    // 1/2 additionally permit the existing water/model SSR ray march.
    put3(f.trace2, camFwd_, sceneCapture_.ssrThisFrame_ && !forShadow ?
         (traceActive() ? (modelReflections() ? 2.0f : 1.0f) : 0.25f) : 0.0f);
    f.trace3[0] = sceneCapture_.ssrFrameDistance_;     // SSR march distance (world)
    f.trace3[1] = sceneCapture_.ssrFrameThickness_;    // thickness: a ray passing further behind a surface is a miss (thin objects)
    // equal screen steps (+6 bisections); the fraction carries the per-frame SSR ray-offset seed (1/64 units)
    // when a temporal colour resolve averages it, else 0 (static pattern: no shimmer without history)
    f.trace3[2] = float(sceneCapture_.ssrFrameSteps_) +
        (post_ && post_->temporalColorResolve() ? float(sceneCapture_.ssrFrameSeed_++ % 64u) / 64.0f : 0.0f);
    f.trace3[3] = 0.08f;    // terrain shadow ray bias above the receiver (avoids self-shadowing on slopes)
    put3(f.sunColor, lighting.sunColor, 1);
    put3(f.skyColor, lighting.skyColor, lighting.tonemap ? 1.0f : 0.0f);   // w: tonemap switch of the lit shaders
    put3(f.groundColor, lighting.groundColor, lighting.srgbModels ? 2.0f : 1.0f);   // w: model output encoding (2 = sRGB)
    put3(f.fog, lighting.fogColor, lighting.fogDensity);
    put3(f.camPos, camPos_, graphTime_);
    const bool zeroToOne = dev_->info().clipDepthZeroToOne;
    f.shadow[0] = dev_->info().renderTargetFlipY ? 1.0f : 0.0f;
    f.shadow[1] = zeroToOne ? 1.0f : 0.5f;
    f.shadow[2] = zeroToOne ? 0.0f : 0.5f;
    f.shadow[3] = 1.0f / float(std::max(sunShadow_.shadowSize_, 16));
    // More PCF samples preserve fine shadow silhouettes in wide penumbrae.
    // Low stays at four taps; medium/high retain the nine-sample blocker search.
    f.quality[0] = sunShadow_.quality_ == ShadowQuality::High ? 24.0f : sunShadow_.quality_ == ShadowQuality::Medium ? 12.0f : 4.0f;
    bool filterCapped = false;
    {
        // Maximum search/filter radius; PCSS can narrow contacts to half a texel.
        float radiusWorld = std::max(lighting.shadowSoftness, sunShadow_.shadowTexelWorld_ * 1.5f);
        if (sunShadow_.shadowMaxFilterTexels_ > 0.0f && radiusWorld > sunShadow_.shadowTexelWorld_ * sunShadow_.shadowMaxFilterTexels_) {
            radiusWorld = sunShadow_.shadowTexelWorld_ * sunShadow_.shadowMaxFilterTexels_;
            filterCapped = true;
        }
        // Low (4 fixed taps): a wide radius would show 4 offset copies, keep it around two texels
        if (sunShadow_.quality_ == ShadowQuality::Low) radiusWorld = std::min(radiusWorld, sunShadow_.shadowTexelWorld_ * 2.0f);
        f.quality[2] = radiusWorld / std::max(sunShadow_.shadowExtent_, .01f);
        // Keep receiver displacement tied to resolution, not penumbra width: thin folds must not detach.
        f.quality[3] = sunShadow_.shadowTexelWorld_ * sunShadow_.shadowNormalBiasTexels_;
    }
    // Fractional tap count encodes temporal PCSS sampling without changing U1 layout.
    // This flag is active only for the HDR ScreenLighting TAA path; static PCF stays stable elsewhere.
    if (!forShadow && sunShadow_.quality_ >= ShadowQuality::Medium && post_ && post_->temporalShadowResolve())
        f.quality[0] += 0.5f;
    else if (sunShadow_.mobileShadowFilter_ && sunShadow_.quality_ >= ShadowQuality::Medium)
        f.quality[0] = (sunShadow_.quality_ == ShadowQuality::High ? 12.0f : 8.0f) + 0.75f;   // Shaders.h: fixed disk
    else if (sunShadow_.mobileShadowFilter_ && sunShadow_.quality_ == ShadowQuality::Low)
        f.quality[0] = 1.0f;   // one bilinear compare: Adreno 610 at 720p 65 -> 50 ms a frame against 4 taps
    const float tapsOverride = shadowTapOverride();
    if (tapsOverride > 0) f.quality[0] = tapsOverride;   // testing: 1 = one bilinear compare, 4 = fixed 4 taps, 8.75 = fixed 8-tap disk
    // A capped few-texel radius is covered by 12 taps (rotated under TAA): 24 cost ~4.5 ms at a soil close-up.
    else if (filterCapped && f.quality[0] > 12.0f) f.quality[0] = 12.0f + (f.quality[0] - std::floor(f.quality[0]));
    f.quality[1] = sunShadow_.quality_ == ShadowQuality::Off || forShadow ? 0.0f : lighting.shadowContactHardening ? 2.0f : 1.0f;
    // A capped radius of a few texels leaves PCSS nothing to vary: skip its 9-tap blocker search
    // (36 raw depth fetches on a magnified receiver) and filter the fixed disk.
    if (filterCapped && f.quality[1] > 1.5f) f.quality[1] = 1.0f;
    // Active reflection probes (count 0 while the probes themselves are captured: one bounce, no feedback).
    if (!forShadow && !probes_.probeBakePass_) std::memcpy(f.reflectionProbe, probes_.probeUniforms_.data(), sizeof f.reflectionProbe);
    {   // far sun cascade: x on, y depth bias, z filter radius (far uv), w normal offset (world)
        std::memcpy(f.sunFarViewProj, sunShadow_.farSampleViewProj_.m, sizeof f.sunFarViewProj);
        const bool far = sunShadow_.farShadowActive_ && sunShadow_.farSampleValid_ && !forShadow && !probes_.probeBakePass_ &&
                         sunShadow_.quality_ != ShadowQuality::Off && sunShadow_.quality_ != ShadowQuality::Low && f.quality[1] > 0.0f;
        const float texel = sunShadow_.farSampleTexel_, extent = texel * float(std::max(sunShadow_.farShadowSize_, 1));
        f.sunFar[0] = far ? 1.0f : 0.0f;
        f.sunFar[1] = 1.5f * texel / sunShadow_.farSampleDepthRange_;
        f.sunFar[2] = std::clamp(lighting.shadowSoftness, texel * 1.5f, texel * 3.0f) / std::max(extent, 1.0f);
        f.sunFar[3] = texel * 1.5f;
    }
    static const bool noSample = [] { const char* e = std::getenv("AIVERSE_SHADOW_SAMPLE"); return e && *e == '0'; }();
    if (noSample) f.quality[1] = 0.0f;   // testing: the shadow pass runs, the lit shaders do not read it
    bool extended=false;
    if(!forShadow&&!snapshot&&virtualShadows_.sunVsmColourResourcesCurrent(*this)){
        SunVsmExtendedFrameUniforms packet{};
        packet.base=f;
        const auto borrowed=virtualShadows_.currentBorrowedSunVsm(*this);
        const auto binding=borrowed?borrowed->binding:virtualShadows_.sunVsmCasterPages_->bindingForFrame(dev_->gpuSubmissionFence());
        const auto& projection=borrowed?borrowed->projection:virtualShadows_.sunVsmReceiverFeedback_->projection();
        if(sunVsmPackSampling(binding,projection,binding.frameFence,
                              sceneW_,sceneH_,zeroToOne,sunShadow_.shadowNormalBiasTexels_,packet.vsm)){
            if(noSample)packet.vsm.depthRange.w=0;
            dev_->setUniforms(1,&packet,sizeof packet);extended=true;
        }else closeSunVsmColour();
    }
    if(!extended)dev_->setUniforms(1, &f, sizeof f);
    if(snapshot) {
        static_assert(sizeof f<=4096);
        std::memcpy(snapshot->bytes.data(),&f,sizeof f);
        snapshot->size=sizeof f;snapshot->fence=dev_->gpuSubmissionFence();
        snapshot->shadow=sunShadow_.shadowMap_;snapshot->hardwareCompare=sunShadow_.hwShadowCompare_;
    }
}

bool Renderer3D::rebindCustomSunFrame(const CustomSunFrame& snapshot) {
    if(!dev_||!macro_.macroTileActiveViewEpoch_||!snapshot.fence||
       snapshot.fence!=dev_->gpuSubmissionFence()||snapshot.size!=sizeof(FrameUniforms)||
       snapshot.shadow!=sunShadow_.shadowMap_||snapshot.hardwareCompare!=sunShadow_.hwShadowCompare_||
       !dev_->gpuHealthy())return false;
    dev_->setUniforms(1,snapshot.bytes.data(),snapshot.size);
    bindShadowMap(0);
    return dev_->gpuHealthy();
}

void SunShadowMapPass::bind(Renderer3D& r, int slot) {
    // Far cascade slot: always bound on devices that have it (the near map stands in while the
    // cascade is off; the shaders read it only when U1.sunFar.x is set).
    if (shadowMap_.valid() && r.dev_->maxFragmentTextureSlots() > Renderer3D::kSunFarShadowSlot)
        r.dev_->setTexture(Renderer3D::kSunFarShadowSlot, farShadowMap_.valid() ? farShadowMap_ : shadowMap_);
    if (!hwShadowCompare_ || !shadowMap_.valid()) { r.dev_->setTexture(slot, shadowMap_); return; }
    if (!shadowCompareSampler_.valid()) {
        gfx::SamplerDesc sd;
        sd.minFilter = sd.magFilter = gfx::Filter::Linear;   // hardware 2x2 PCF
        sd.mipFilter = gfx::SamplerMipFilter::None;
        sd.compare = true;
        sd.comparison = gfx::CompareFunction::LessEqual;      // lit when the receiver depth <= the stored depth
        shadowCompareSampler_ = r.dev_->createSampler(sd);
    }
    if (shadowCompareViewFor_ != shadowMap_.id) {
        if (shadowCompareView_.valid()) r.dev_->destroyTextureView(shadowCompareView_);
        gfx::TextureViewDesc vd;
        vd.aspect = gfx::TextureAspect::Depth;
        shadowCompareView_ = r.dev_->createTextureView(shadowMap_, vd);
        shadowCompareViewFor_ = shadowMap_.id;
    }
    if (!shadowCompareView_.valid() || !shadowCompareSampler_.valid() ||
        !r.dev_->bindTextureView(slot, shadowCompareView_, shadowCompareSampler_))
        r.dev_->setTexture(slot, shadowMap_);   // no compare view: shadows read wrong for this frame, never crash
}

void Renderer3D::bindLitFrame() {
    uploadFrameUniforms(false);
    bindShadowMap(0);
    lights.bind();
}

void SceneCapturePass::bindTraceTextures(Renderer3D& r) {
    r.bindTrace(3);
    bindTextures(r, 4, 5);
}


// Sun shadow map: the ordinary opaque meshes, model casters and custom shadow callbacks in one depth pass.
// render() calls it first among the shadow passes (section shadow.sun).
void SunShadowMapPass::render(Renderer3D& r) {
    if (quality_ != ShadowQuality::Off && shadowMap_.valid()) {
        gfx::PassDesc sp;
        sp.depthTarget = shadowMap_;
        sp.clearColorEnabled = false;
        sp.clearDepthEnabled = true;
        r.dev_->beginPass(sp);
        r.dev_->setViewport({0, 0, shadowSize_, shadowSize_});
        r.dev_->setPipeline(r.shadowPipe_);
        r.uploadFrameUniforms(true);
        for (auto& it : r.items_) {
            if (it.flags & (kDrawNoCastShadow | kDrawUnlit) || it.color.w < 0.99f) continue;
            DrawUniforms u{};
            std::memcpy(u.model, it.model.m, sizeof u.model);
            r.dev_->setUniforms(0, &u, sizeof u);
            r.dev_->setVertexBuffer(it.mesh->vb);
            r.dev_->setIndexBuffer(it.mesh->ib);
            r.dev_->drawIndexed(it.mesh->indexCount);
            ++r.drawCalls_;
        }
        r.renderModels(0);
        for (auto& fn : r.customDraws_.customShadow()) fn(*r.dev_);
        r.dev_->endPass();
    }
}

bool SunShadowMapPass::setPrecision(float lateralMetres, float nearMetres, float farMetres, float biasTexels, float maxFilterTexels) {
    if(!std::isfinite(lateralMetres)||!std::isfinite(nearMetres)||!std::isfinite(farMetres)||
       !std::isfinite(biasTexels)||!std::isfinite(maxFilterTexels)||lateralMetres<.01f||lateralMetres>100.f||
       nearMetres<.01f||nearMetres>100.f||farMetres<.01f||farMetres>100.f||
       biasTexels<.1f||biasTexels>4.f||(maxFilterTexels!=0.f&&(maxFilterTexels<1.5f||maxFilterTexels>64.f)))return false;
    shadowLateralPadding_=lateralMetres;shadowNearPadding_=nearMetres;
    shadowFarPadding_=farMetres;shadowNormalBiasTexels_=biasTexels;shadowMaxFilterTexels_=maxFilterTexels;return true;
}

bool SunShadowMapPass::setFit(Renderer3D& r, const SunShadowFit& fit) {
    if (!SunShadowFit::validBox(fit.lo,fit.hi) ||
        !fit.validDepth() ||
        !setPrecision(fit.padding,std::min(fit.sunward,100.f),fit.behind,
                            fit.normalBias,fit.filterTexels)) return false;
    shadowNearPadding_=fit.sunward;
    r.setShadowBounds(fit.lo,fit.hi);
    return true;
}

bool Renderer3D::sunCasterVisible(const mat4& world, float3 mn, float3 mx) const {
    return modelBoxVisible(sunShadow_.lightViewProj_ * world, mn, mx) ||
           (sunShadow_.farRenderThisFrame_ && modelBoxVisible(sunShadow_.farLightViewProj_ * world, mn, mx));
}

void SunShadowMapPass::shutdown(Renderer3D& r) {
    if (shadowCompareView_.valid()) r.dev_->destroyTextureView(shadowCompareView_);
    if (shadowCompareSampler_.valid()) r.dev_->destroySampler(shadowCompareSampler_);
    shadowCompareView_ = {}; shadowCompareSampler_ = {}; shadowCompareViewFor_ = 0;
    r.retireRenderTargets(shadowMap_);
    shadowMap_={};
    r.retireRenderTargets(farShadowMap_);
    farShadowMap_={}; farShadowSize_=0; farShadowActive_=farRenderThisFrame_=farSampleValid_=false;
    shadowSize_=0;
}

} // namespace aiverse::render
