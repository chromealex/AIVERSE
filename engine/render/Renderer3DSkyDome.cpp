// Gradient sky dome (Lighting::skyDome, game.json lighting.skyDome): a full-screen triangle drawn first in the main
// pass, behind all geometry, instead of the flat clear colour. Rendering only: no simulation state.
// It is a presentation shader (a per-pixel colour gradient), not a computational algorithm: no GPU-twin row.
#include "Renderer3D.h"
#include "shaders/generated/sky_dome.h"
#include <algorithm>
#include <cmath>
#include <cstring>

namespace nemi::render {

bool SkyDomePass::init(Renderer3D& r) {
    if (!r.dev_) return false;
    gfx::ShaderDesc shader;
    shader.glslVertex = sky_dome::kVertex;
    shader.glslFragment = sky_dome::kFragment;
    shader.msl = sky_dome::kMetal;
    shader.uniformSlots = 1;
    shader.label = "sky dome";
    skyDomeShader_ = r.dev_->createShader(shader);
    if (!skyDomeShader_.valid()) return false;
    gfx::PipelineDesc pd;
    pd.shader = skyDomeShader_;
    pd.attrs[0] = {0, gfx::VertexFormat::Float2, 0};
    pd.attrCount = 1;
    pd.stride = 2 * sizeof(float);
    pd.indexType = gfx::IndexType::None;
    pd.cull = gfx::CullMode::None;
    pd.depthTest = false;
    pd.depthWrite = false;
    pd.label = "sky dome";
    skyDomePipe_ = r.dev_->createPipeline(pd);
    const float triangle[6] = {-1, -1, 3, -1, -1, 3};
    gfx::BufferDesc bd;
    bd.data = triangle;
    bd.size = sizeof triangle;
    bd.label = "sky dome full-screen triangle";
    skyDomeTriangle_ = r.dev_->createBuffer(bd);
    return skyDomePipe_.valid() && skyDomeTriangle_.valid();
}

void SkyDomePass::draw(Renderer3D& r, int width, int height) {
    if (!r.dev_ || !skyDomePipe_.valid() || !skyDomeTriangle_.valid() || width <= 0 || height <= 0) return;
    struct U { float inv[16]; float cam[4], sun[4], horizon[4], zenith[4], glow[4]; } u{};
    std::memcpy(u.inv, r.invViewProj_.m, sizeof u.inv);
    u.cam[0] = r.camPos_.x; u.cam[1] = r.camPos_.y; u.cam[2] = r.camPos_.z;
    u.cam[3] = 0.5f;   // an interior clip depth on both depth conventions: only the ray direction is used
    const float3 sun = normalize(r.lighting.sunDir);
    u.sun[0] = sun.x; u.sun[1] = sun.y; u.sun[2] = sun.z; u.sun[3] = r.lighting.tonemap ? 1.0f : 0.0f;
    u.horizon[0] = r.lighting.fogColor.x; u.horizon[1] = r.lighting.fogColor.y; u.horizon[2] = r.lighting.fogColor.z;
    u.horizon[3] = std::clamp(r.lighting.zenithHeight, 0.02f, 1.0f);
    u.zenith[0] = r.lighting.zenithColor.x; u.zenith[1] = r.lighting.zenithColor.y; u.zenith[2] = r.lighting.zenithColor.z;
    u.zenith[3] = r.lighting.sunDisc ? 1.0f : 0.0f;
    u.glow[0] = r.lighting.sunGlowColor.x; u.glow[1] = r.lighting.sunGlowColor.y; u.glow[2] = r.lighting.sunGlowColor.z;
    u.glow[3] = std::isfinite(r.lighting.sunGlow) ? std::max(r.lighting.sunGlow, 0.0f) : 0.0f;
    r.dev_->setPipeline(skyDomePipe_);
    r.dev_->setVertexBuffer(skyDomeTriangle_);
    r.dev_->setUniforms(0, &u, sizeof u);
    r.dev_->draw(3);
    ++r.drawCalls_;
}

void SkyDomePass::shutdown(Renderer3D& r) {
    if (skyDomeTriangle_.valid()) r.dev_->destroyBuffer(skyDomeTriangle_);
    if (skyDomePipe_.valid()) r.dev_->destroyPipeline(skyDomePipe_);
    if (skyDomeShader_.valid()) r.dev_->destroyShader(skyDomeShader_);
    skyDomeTriangle_={}; skyDomePipe_={}; skyDomeShader_={};
}

} // namespace nemi::render
