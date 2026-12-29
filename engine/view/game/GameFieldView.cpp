#include "GameFieldView.h"
#include "GameView.h"
#include "engine/nav/MapGrid.h"
#include "engine/render/shaders/generated/value_field.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>

namespace nemi::game {

using namespace render;

namespace {
// U0: viewProj; p0 (world w, world h, y offset, time); p1 (animate, speed, per player, cells); c[4] ramp colours
// (rgb, alpha); stops (ramp positions 0..1); p2 (soft edge, brightness, additive, unused).
struct Uniforms { float viewProj[16]; float p0[4], p1[4], c[4][4], stops[4], p2[4]; };

} // namespace

bool GameFieldView::init(gfx::Device& dev) {
    dev_ = &dev;
    gfx::ShaderDesc sd;
    sd.glslVertex = value_field::kVertex; sd.glslFragment = value_field::kFragment; sd.msl = value_field::kMetal;
    sd.textureSlots = 1; sd.uniformSlots = 1; sd.label = "grid field";
    shader_ = dev.createShader(sd);
    if (!shader_.valid()) return false;
    gfx::PipelineDesc pd;
    pd.shader = shader_;
    pd.attrs[0] = {0, gfx::VertexFormat::Float3, 0};
    pd.attrCount = 1; pd.stride = 12;
    pd.indexType = gfx::IndexType::UInt32;
    pd.cull = gfx::CullMode::None;
    pd.depthTest = true;
    pd.depthWrite = false;
    pd.blend = gfx::BlendMode::Alpha;
    pd.label = "grid field";
    alpha_ = dev.createPipeline(pd);
    pd.blend = gfx::BlendMode::Premultiplied;   // shader premultiplies; one + (1 - a) dst keeps a dark base
    pd.label = "grid field add";
    add_ = dev.createPipeline(pd);
    return alpha_.valid();
}

void GameFieldView::shutdown() {
    if (!dev_) return;
    for (auto* b : {&vb_, &ib_}) if (b->valid()) { dev_->destroyBuffer(*b); *b = {}; }
    for (auto& t : tex_) if (t.tex.valid()) dev_->destroyTexture(t.tex);
    tex_.clear();
    for (auto* p : {&alpha_, &add_}) if (p->valid()) { dev_->destroyPipeline(*p); *p = {}; }
    if (shader_.valid()) { dev_->destroyShader(shader_); shader_ = {}; }
    dev_ = nullptr;
    meshW_ = meshH_ = 0;
}

void GameFieldView::setFields(const std::vector<GridFieldDef>& defs) {
    looks_.clear();
    fixed_.clear();
    for (auto& d : defs) { looks_.push_back(parseLook(d)); fixed_.push_back(d.fixed); }
    if (dev_) for (auto& t : tex_) if (t.tex.valid()) dev_->destroyTexture(t.tex);
    tex_.assign(defs.size(), {});
}

void GameFieldView::buildMesh(const MapGrid& g, const GameView& view) {
    for (auto* b : {&vb_, &ib_}) if (b->valid()) { dev_->destroyBuffer(*b); *b = {}; }
    std::vector<float> v;
    std::vector<uint32_t> idx;
    sheet(g, view, v, idx);
    gfx::BufferDesc vb; vb.size = v.size() * sizeof(float); vb.data = v.data(); vb.label = "field sheet";
    vb_ = dev_->createBuffer(vb);
    gfx::BufferDesc ib; ib.type = gfx::BufferType::Index; ib.size = idx.size() * sizeof(uint32_t); ib.data = idx.data(); ib.label = "field sheet idx";
    ib_ = dev_->createBuffer(ib);
    indexCount_ = uint32_t(idx.size());
    meshW_ = g.w; meshH_ = g.h;
    meshDirty_ = false;
}

void GameFieldView::upload(Tex& t, const FieldSceneLayer& L, const Look& look, const std::vector<uint8_t>* vision, const MapGrid& g, bool low, uint8_t viewer) {
    const int s = low ? 2 : 1;
    const int tw = (L.w + s - 1) / s, th = (L.h + s - 1) / s;
    if (!t.tex.valid() || t.w != tw || t.h != th) {
        if (t.tex.valid()) dev_->destroyTexture(t.tex);
        t.px.assign(size_t(tw) * size_t(th) * 4, 0);
        gfx::TextureDesc td;
        td.width = tw; td.height = th; td.format = gfx::PixelFormat::RGBA8; td.filter = look.cells ? gfx::Filter::Nearest : gfx::Filter::Linear;
        td.data = t.px.data(); td.label = "grid field";
        t.tex = dev_->createTexture(td);
        t.w = tw; t.h = th;
    }
    picture(L, look, vision, g, s, t.px);
    (void)viewer;
    dev_->updateTexture(t.tex, 0, 0, tw, th, t.px.data(), tw * 4);
}

void GameFieldView::draw(Renderer3D& r, const std::vector<FieldSceneLayer>& layers, const std::vector<uint8_t>* vision, const MapGrid& grid,
                        const GameView& view, double time, bool lowTier, uint8_t viewer) {
    if (!dev_ || !alpha_.valid() || layers.empty()) return;
    if (const char* q = std::getenv("NEMI_FIELDS")) lowTier = std::string(q) == "low";
    if (meshDirty_ || meshW_ != grid.w || meshH_ != grid.h) buildMesh(grid, view);
    for (const FieldSceneLayer& L : layers) {
        if (L.field < 0 || size_t(L.field) >= looks_.size() || !L.v) continue;
        const Look& look = looks_[size_t(L.field)];
        if (!look.show) continue;
        Tex& t = tex_[size_t(L.field)];
        unitScale_ = size_t(L.field) < fixed_.size() && fixed_[size_t(L.field)] ? 1.0 / 65536.0 : 1.0;   // raw -> field units
        // re-upload when the values changed (or, with fog masking, a few times per second for the vision)
        const bool fogTick = vision && look.fog > 0 && time - t.lastFog > 0.25;
        if (t.version != L.version || t.low != lowTier || fogTick || !t.tex.valid()) {
            upload(t, L, look, vision, grid, lowTier, viewer);
            t.version = L.version; t.low = lowTier; t.lastFog = time;
        }
        Uniforms u{};
        std::memcpy(u.viewProj, r.viewProj().m, sizeof u.viewProj);
        u.p0[0] = float(L.w * L.res); u.p0[1] = float(L.h * L.res); u.p0[2] = look.height; u.p0[3] = float(std::fmod(time, 3600.0));
        u.p1[0] = lowTier ? 0.0f : float(look.animate); u.p1[1] = look.speed; u.p1[2] = L.layers > 1 ? 1.0f : 0.0f; u.p1[3] = look.cells ? 1.0f : 0.0f;
        for (int i = 0; i < 4; ++i) {
            const Look::Stop& stop = look.stops[i];
            u.stops[i] = stop.at;
            u.c[i][0] = stop.r; u.c[i][1] = stop.g; u.c[i][2] = stop.b; u.c[i][3] = stop.a;
        }
        u.p2[0] = 0.08f; u.p2[1] = 1.0f; u.p2[2] = look.additive ? 1.0f : 0.0f;
        gfx::PipelineHandle pipe = look.additive && add_.valid() ? add_ : alpha_;
        gfx::BufferHandle vb = vb_, ib = ib_;
        gfx::TextureHandle tex = t.tex;
        const uint32_t count = indexCount_;
        r.drawCustom([pipe, vb, ib, tex, count, u](gfx::Device& dev) {
            dev.setPipeline(pipe);
            dev.setUniforms(0, &u, sizeof u);
            dev.setTexture(0, tex);
            dev.setVertexBuffer(vb);
            dev.setIndexBuffer(ib);
            dev.drawIndexed(count, 0, 0);
        });
        // particles on hot visible cells: a bounded, rotating sample every `particleEvery` seconds
        if (lowTier || look.particle.empty() || look.particleMax <= 0 || time < t.nextFx) continue;
        t.nextFx = time + look.particleEvery;
        const uint32_t seed = t.fxSeed * 1664525u + 1013904223u;
        const std::vector<int32_t> hot = sparks(L, look, vision, grid, int(seed % 977u));
        if (hot.empty()) continue;
        t.fxSeed = seed;
        for (const int32_t c : hot) {
            const float x = (float(c % L.w) + 0.5f) * float(L.res), z = (float(c / L.w) + 0.5f) * float(L.res);
            effects_.push_back({look.particle, {x, view.heightAt(grid, x, z), z}});
        }
        if (effects_.size() > 512) effects_.erase(effects_.begin(), effects_.begin() + ptrdiff_t(effects_.size() - 512));
    }
}

} // namespace nemi::game
