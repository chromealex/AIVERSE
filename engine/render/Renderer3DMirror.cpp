// Planar mirrors (PlanarMirror.h): one extra scene pass per frame for the most visible mirror,
// seen from the camera reflected in the mirror plane, with the near plane moved onto the mirror
// (oblique clipping) so nothing behind it is drawn. The pass renders the opaque and translucent
// meshes and models and the light glows into a reduced-resolution target in the scene's colour
// space; drawPlanarMirrorSurface() then lays it over the mirror rectangle in the main pass.
// Generic for any orientation (walls, ceilings, floors); water keeps its own path
// (Renderer3DReflect.cpp). Only explicitly registered checked custom opaque mirror sources are mirrored.
#include "Renderer3D.h"
#include "PlanarMirrorShaders.h"
#include <chrono>
#include <cstring>

namespace aiverse::render {

namespace {
struct DrawUniformsM { float model[16]; float color[4]; float params[4]; float waterRipples[64]; float waterWakeShapes[64]; float waterWind[4]; float waterHydraulics[4]; float waterRapidColor[4]; float waterFlowRect[4]; };   // = DrawUniforms (Renderer3D.cpp)
struct MirrorSurfaceUniforms { float viewProj[16]; float tint[4]; float screen[4]; float cam[4]; float normal[4]; };
constexpr float kSurfaceOffset = 0.002f;   // the rectangle is drawn 2 mm in front of its plane (no z-fight with a backing panel)
} // namespace

bool Renderer3D::initPlanarMirrors() {
    if (mirrorPipe_.valid()) return true;
    if (mirrorInitTried_ || !dev_) return false;
    mirrorInitTried_ = true;
    gfx::ShaderDesc sd;
    sd.glslVertex = planar_mirror_shader::kVertex;
    sd.glslFragment = planar_mirror_shader::kFragment;
    sd.msl = planar_mirror_shader::kMetal;
    sd.textureSlots = 2;
    sd.uniformSlots = 1;
    sd.label = "planar mirror surface";
    mirrorShader_ = dev_->createShader(sd);
    if (!mirrorShader_.valid()) return false;
    gfx::PipelineDesc pd;
    pd.shader = mirrorShader_;
    pd.attrs[0] = {0, gfx::VertexFormat::Float3, 0};
    pd.attrs[1] = {1, gfx::VertexFormat::Float2, 3 * sizeof(float)};
    pd.attrCount = 2;
    pd.stride = 5 * sizeof(float);
    pd.blend = gfx::BlendMode::Alpha;   // masked (wet) mirrors blend; full mirrors write alpha 1
    pd.indexType = gfx::IndexType::None;
    pd.cull = gfx::CullMode::None;
    pd.label = "planar mirror surface";
    mirrorPipe_ = dev_->createPipeline(pd);
    gfx::BufferDesc vb;
    vb.usage = gfx::Usage::Dynamic;
    vb.size = 6 * 5 * sizeof(float);
    vb.label = "planar mirror quad";
    mirrorVB_ = dev_->createBuffer(vb);
    return mirrorPipe_.valid() && mirrorVB_.valid();
}

void Renderer3D::shutdownPlanarMirrors() {
    if (!dev_) return;
    retireRenderTargets(mirrorColor_, mirrorDepth_);
    mirrorColor_ = mirrorDepth_ = {};
    mirrorW_ = mirrorH_ = 0;
    retireRenderTargets(mirrorSky_, mirrorSkyDepth_);
    mirrorSky_ = mirrorSkyDepth_ = {};
    mirrorSkyW_ = mirrorSkyH_ = 0;
    mirrorReady_ = false;
    if (mirrorPipe_.valid()) dev_->destroyPipeline(mirrorPipe_);
    if (mirrorShader_.valid()) dev_->destroyShader(mirrorShader_);
    if (mirrorVB_.valid()) dev_->destroyBuffer(mirrorVB_);
    mirrorPipe_ = {}; mirrorShader_ = {}; mirrorVB_ = {};
    mirrorInitTried_ = false;
}

void Renderer3D::renderPlanarMirrors() {
    mirrorReady_ = false;
    mirrorStats_ = {};
    mirrorStats_.mirrors = int(planarMirrors_.size());
    if (planarMirrors_.empty() || !dev_ || !initPlanarMirrors()) return;
    const auto t0 = std::chrono::steady_clock::now();
    const bool zeroToOne = dev_->info().clipDepthZeroToOne;
    const int sw = sceneW_ > 0 ? sceneW_ : dev_->framebufferWidth(), sh = sceneH_ > 0 ? sceneH_ : dev_->framebufferHeight();
    if (sw <= 0 || sh <= 0) return;

    // Pick the mirror that covers most of the screen. Cheap rejections first.
    int best = -1;
    planar_mirror::Footprint bestPrint;
    for (size_t i = 0; i < planarMirrors_.size(); ++i) {
        const PlanarMirror& m = planarMirrors_[i];
        if (!m.enabled) continue;
        const float4 p = planar_mirror::plane(m);
        if (planar_mirror::signedDistance(p, camPos_) <= 1e-3f) continue;               // behind the mirror
        if (m.maxDistance > 0 && planar_mirror::distanceTo(m, camPos_) > m.maxDistance) continue;
        float3 q[4];
        planar_mirror::corners(m, q);
        const auto print = planar_mirror::footprint(viewProj_, q, zeroToOne);
        if (!print.visible || print.fraction() < m.minScreenFraction) continue;
        float3 lo = q[0], hi = q[0];
        for (int k = 1; k < 4; ++k) { lo = min3(lo, q[k]); hi = max3(hi, q[k]); }
        if (geometryOcclusion_.hidden(viewProj_, lo, hi)) continue;                       // optional CPU occluders
        ++mirrorStats_.candidates;
        if (best < 0 || print.fraction() > bestPrint.fraction()) { best = int(i); bestPrint = print; }
    }
    if (best < 0) return;
    const PlanarMirror& mirror = planarMirrors_[size_t(best)];
    const float4 plane = planar_mirror::plane(mirror);

    const int w = std::max(16, int(float(sw) * mirror.resolutionScale + 0.5f));
    const int h = std::max(16, int(float(sh) * mirror.resolutionScale + 0.5f));
    if (w != mirrorW_ || h != mirrorH_ || !mirrorColor_.valid() || !mirrorDepth_.valid() || mirrorLinear_ != hdrFrame_) {
        gfx::TextureDesc td;
        td.width = w; td.height = h; td.renderTarget = true;
        td.filter = gfx::Filter::Linear;
        td.label = "planar mirror";
        td.format = hdrFrame_ ? gfx::PixelFormat::RGBA16F : gfx::PixelFormat::RGBA8;
        auto color = dev_->createTexture(td);
        gfx::TextureDesc dd = td;
        dd.format = gfx::PixelFormat::Depth;
        dd.filter = gfx::Filter::Nearest;
        dd.label = "planar mirror depth";
        auto depth = color.valid() ? dev_->createTexture(dd) : gfx::TextureHandle{};
        if (!color.valid() || !depth.valid()) { retireRenderTargets(color, depth); return; }
        retireRenderTargets(mirrorColor_, mirrorDepth_);
        mirrorColor_ = color; mirrorDepth_ = depth;
        mirrorW_ = w; mirrorH_ = h; mirrorLinear_ = hdrFrame_;
    }

    const mat4 savedVP = viewProj_, savedInv = invViewProj_;
    const float3 savedCam = camPos_;
    const bool savedSsr = ssrThisFrame_;
    const mat4 reflect = planar_mirror::reflection(plane);
    // Clip-space x flip restores the winding the reflection reversed (back-face culling stays
    // valid); the surface shader flips u back. Near plane = mirror plane (oblique projection).
    viewProj_ = planar_mirror::obliqueNearPlane(mat4::scale({-1, 1, 1}) * savedVP * reflect, plane, zeroToOne);
    invViewProj_ = viewProj_.inverse();
    camPos_ = reflect.transformPoint(savedCam);
    ssrThisFrame_ = false;   // the scene capture of the main view means nothing from here
    prepareStrataAuxiliaryGpuPackets(GpuIndexedPass::PlanarReflection, viewProj_, sw, sh);

    gfx::PassDesc pass;
    pass.colorTarget = mirrorColor_;
    pass.depthTarget = mirrorDepth_;
    float3 clear = (lighting.fogColor + lighting.skyColor) * 0.5f;
    if (hdrFrame_) {
        auto decode = [](float c) { c = std::max(c, 0.0f); return c <= 0.04045f ? c / 12.92f : std::pow((c + 0.055f) / 1.055f, 2.4f); };
        clear = {decode(clear.x), decode(clear.y), decode(clear.z)};
    }
    pass.clearColor[0] = clear.x; pass.clearColor[1] = clear.y; pass.clearColor[2] = clear.z; pass.clearColor[3] = 1;
    dev_->beginPass(pass);
    dev_->setViewport({0, 0, w, h});
    // Only the part of the target under the mirror is ever sampled: scissor to its screen box
    // (x mirrored like the image, top-left pixel origin, 2 px margin for filtering).
    {
        const int x0 = std::max(0, int(std::floor((1.f - bestPrint.x1) * 0.5f * float(w))) - 2);
        const int x1 = std::min(w, int(std::ceil((1.f - bestPrint.x0) * 0.5f * float(w))) + 2);
        const int y0 = std::max(0, int(std::floor((1.f - bestPrint.y1) * 0.5f * float(h))) - 2);
        const int y1 = std::min(h, int(std::ceil((1.f - bestPrint.y0) * 0.5f * float(h))) + 2);
        if (x1 > x0 && y1 > y0) dev_->setScissor({x0, y0, x1 - x0, y1 - y0});
    }
    bool customComplete=true;
    const auto mirrorFormat=hdrFrame_?gfx::PixelFormat::RGBA16F:gfx::PixelFormat::RGBA8;
    for(auto& fn:customPlanarMirror_){
        ++customAuxiliaryStats_.mirrorAttempted;
        if(!fn(*dev_,mirrorFormat)||!dev_->gpuHealthy()){
            ++customAuxiliaryStats_.mirrorFailed;customComplete=false;
        }
    }
    // Custom draws precede regular opaque items. Restore the original
    // pipeline/frame bindings before ordinary mirror drawing.
    dev_->setPipeline(litPipe_);
    uploadFrameUniforms(false);
    bindShadowMap(0);
    lights.bind(2, 1, 2);
    bindTraceTextures();
    dev_->setTexture(6, white_);
    auto drawItem = [&](const DrawItem& it) {
        // Entirely behind the mirror: never visible in it.
        const float3 c = it.model.transformPoint((it.mesh->boundsMin + it.mesh->boundsMax) * 0.5f);
        const float3 e = (it.mesh->boundsMax - it.mesh->boundsMin) * 0.5f;
        const float3 n{plane.x, plane.y, plane.z};
        const float radius = std::abs(dot(n, float3{it.model.at(0, 0), it.model.at(1, 0), it.model.at(2, 0)})) * e.x +
                             std::abs(dot(n, float3{it.model.at(0, 1), it.model.at(1, 1), it.model.at(2, 1)})) * e.y +
                             std::abs(dot(n, float3{it.model.at(0, 2), it.model.at(1, 2), it.model.at(2, 2)})) * e.z;
        if (planar_mirror::signedDistance(plane, c) + radius <= 0.f) return;
        DrawUniformsM u{};
        std::memcpy(u.model, it.model.m, sizeof u.model);
        u.color[0] = it.color.x; u.color[1] = it.color.y; u.color[2] = it.color.z; u.color[3] = it.color.w;
        u.params[0] = (it.flags & kDrawUnlit) ? 1.f : 0.f;
        u.params[1] = it.specular;
        u.params[2] = (it.flags & kDrawNoReceiveShadow) ? 0.f : 1.f;
        u.params[3] = it.emissive;
        dev_->setUniforms(0, &u, sizeof u);
        dev_->setVertexBuffer(it.mesh->vb);
        dev_->setIndexBuffer(it.mesh->ib);
        dev_->drawIndexed(it.mesh->indexCount);
        ++drawCalls_;
    };
    for (const auto& it : items_) if (it.color.w >= 0.99f) drawItem(it);
    const bool savedAux = auxiliaryModelPass_, savedMain = geometryMainView_;
    auxiliaryModelPass_ = true; geometryMainView_ = false; planarMirrorPass_ = true;
    renderModels(1);
    bool blendedItems = false;
    for (const auto& it : items_) {
        if (it.color.w >= 0.99f || (it.flags & kDrawWaterSurface)) continue;
        if (!blendedItems) {
            dev_->setPipeline(litBlendPipe_); uploadFrameUniforms(false); bindShadowMap(0);
            lights.bind(2, 1, 2); bindTraceTextures(); dev_->setTexture(6, white_); blendedItems = true;
        }
        drawItem(it);
    }
    renderModels(2);   // glass and other translucent models are seen in the mirror too
    planarMirrorPass_ = false; auxiliaryModelPass_ = savedAux; geometryMainView_ = savedMain;
    lights.drawHalos(viewProj_, false);
    dev_->setScissor({});
    dev_->endPass();

    // Outdoors the reflection shows the post chain's sky (physical atmosphere and clouds), not the flat clear
    // colour: composited where the mirrored view saw nothing (roof puddles, wet streets, lakes of any game).
    mirrorSkyDrawn_ = false;
    if (post_ && hdrFrame_) {
        if (!mirrorSky_.valid() || !mirrorSkyDepth_.valid() || w != mirrorSkyW_ || h != mirrorSkyH_) {
            retireRenderTargets(mirrorSky_, mirrorSkyDepth_);
            gfx::TextureDesc td;
            td.width = w; td.height = h; td.renderTarget = true; td.filter = gfx::Filter::Linear;
            td.format = gfx::PixelFormat::RGBA16F; td.label = "planar mirror sky";
            mirrorSky_ = dev_->createTexture(td);
            gfx::TextureDesc dd = td; dd.format = gfx::PixelFormat::Depth; dd.filter = gfx::Filter::Nearest; dd.label = "planar mirror sky depth";
            mirrorSkyDepth_ = mirrorSky_.valid() ? dev_->createTexture(dd) : gfx::TextureHandle{};
            mirrorSkyW_ = w; mirrorSkyH_ = h;
        }
        if (mirrorSky_.valid() && mirrorSkyDepth_.valid()) {
            PostFrame view;
            view.viewProj = viewProj_; view.cameraPos = camPos_; view.lighting = lighting;
            view.width = w; view.height = h;
            view.depthNear = cam_.zNear; view.depthFar = cam_.zFar;
            mirrorSkyDrawn_ = post_->drawSkyInto(*dev_, view, mirrorColor_, mirrorDepth_, mirrorSky_, mirrorSkyDepth_);
        }
    }

    viewProj_ = savedVP; invViewProj_ = savedInv; camPos_ = savedCam; ssrThisFrame_ = savedSsr;
    if(!customComplete)return; // do not publish an incomplete mirror image
    mirrorReady_ = true;
    mirrorStats_.active = best;
    mirrorStats_.width = w; mirrorStats_.height = h;
    mirrorStats_.screenFraction = bestPrint.fraction();
    mirrorStats_.ms = std::chrono::duration<float, std::milli>(std::chrono::steady_clock::now() - t0).count();
}

void Renderer3D::drawPlanarMirrorSurface() {
    if (!mirrorReady_ || mirrorStats_.active < 0 || size_t(mirrorStats_.active) >= planarMirrors_.size() || !mirrorPipe_.valid()) return;
    const PlanarMirror& m = planarMirrors_[size_t(mirrorStats_.active)];
    float3 q[4];
    planar_mirror::corners(m, q);
    const float3 off = normalize(m.normal) * kSurfaceOffset;
    const float3 v[6] = {q[0] + off, q[1] + off, q[2] + off, q[0] + off, q[2] + off, q[3] + off};
    const float t[6][2] = {{0, 0}, {1, 0}, {1, 1}, {0, 0}, {1, 1}, {0, 1}};   // mask uv over the rectangle
    float data[30];
    for (int i = 0; i < 6; ++i) {
        data[i * 5] = v[i].x; data[i * 5 + 1] = v[i].y; data[i * 5 + 2] = v[i].z;
        data[i * 5 + 3] = t[i][0]; data[i * 5 + 4] = t[i][1];
    }
    dev_->updateBuffer(mirrorVB_, data, sizeof data);
    const int sw = sceneW_ > 0 ? sceneW_ : dev_->framebufferWidth(), sh = sceneH_ > 0 ? sceneH_ : dev_->framebufferHeight();
    MirrorSurfaceUniforms u{};
    std::memcpy(u.viewProj, viewProj_.m, sizeof u.viewProj);
    u.tint[0] = m.tint.x; u.tint[1] = m.tint.y; u.tint[2] = m.tint.z; u.tint[3] = 1;
    u.screen[0] = 1.f / float(std::max(sw, 1)); u.screen[1] = 1.f / float(std::max(sh, 1));
    const bool masked = m.maskTexture.valid();
    u.screen[2] = masked ? 1.f : 0.f;
    const float3 n = normalize(m.normal);
    u.cam[0] = camPos_.x; u.cam[1] = camPos_.y; u.cam[2] = camPos_.z;
    u.normal[0] = n.x; u.normal[1] = n.y; u.normal[2] = n.z;
    dev_->setPipeline(mirrorPipe_);
    dev_->setUniforms(0, &u, sizeof u);
    dev_->setTexture(0, mirrorSkyDrawn_ ? mirrorSky_ : mirrorColor_);
    dev_->setTexture(1, masked ? m.maskTexture : white_);
    dev_->setVertexBuffer(mirrorVB_);
    dev_->draw(6);
    ++drawCalls_;
    // Later passes expect the sun depth map at slot 0 (models) as after endSceneCapture.
    bindShadowMap(0);
}

} // namespace aiverse::render
