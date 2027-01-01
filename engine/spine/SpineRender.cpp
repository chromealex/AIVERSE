#include "SpineRender.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <stdexcept>
#include "../platform/Platform.h"
#include "../render/TextureCache.h"
#include "engine/compute/shaders/generated/flat_quads.h"

namespace nemi::spine {

namespace {

std::string dirOf(const std::string& p) {
    size_t s = p.find_last_of('/');
    return s == std::string::npos ? std::string() : p.substr(0, s + 1);
}

std::string withoutExt(const std::string& p) {
    size_t s = p.find_last_of('/'), d = p.find_last_of('.');
    if (d == std::string::npos || (s != std::string::npos && d < s)) return p;
    return p.substr(0, d);
}

} // namespace

bool SpineRenderer::init(gfx::Device& dev) {
    dev_ = &dev;
    gfx::ShaderDesc sd;
    sd.glslVertex = render::flat_quads::spine::kVertex;
    sd.glslFragment = render::flat_quads::spine::kFragment;
    sd.msl = render::flat_quads::spine::kMetal;
    sd.textureSlots = 1;
    sd.uniformSlots = 1;
    sd.label = "spine";
    shader_ = dev.createShader(sd);
    if (!shader_.valid()) return false;
    for (int depth = 0; depth < 2; depth++)
        for (int mul = 0; mul < 3; mul++) {
            gfx::PipelineDesc p;
            p.shader = shader_;
            p.attrs[0] = {0, gfx::VertexFormat::Float2, 0};
            p.attrs[1] = {1, gfx::VertexFormat::Float2, 8};
            p.attrs[2] = {2, gfx::VertexFormat::UByte4N, 16};
            p.attrCount = 3;
            p.stride = sizeof(DrawVertex);
            p.indexType = gfx::IndexType::UInt16;
            p.cull = gfx::CullMode::None;
            p.blend = mul == 1 ? gfx::BlendMode::Multiply : mul == 2 ? gfx::BlendMode::Screen : gfx::BlendMode::Premultiplied;
            p.depthTest = depth != 0;
            p.depthWrite = false;
            p.label = "spine";
            pipes_[depth][mul] = dev.createPipeline(p);
            if (!pipes_[depth][mul].valid()) return false;
        }
    return true;
}

void SpineRenderer::shutdown() {
    if (!dev_) return;
    for (auto& row : pipes_)
        for (auto& p : row) if (p.valid()) dev_->destroyPipeline(p);
    if (shader_.valid()) dev_->destroyShader(shader_);
    if (vb_.valid()) dev_->destroyBuffer(vb_);
    if (ib_.valid()) dev_->destroyBuffer(ib_);
    *this = SpineRenderer{};
}

void SpineRenderer::draw(gfx::Device& dev, const DrawList& list, const std::vector<gfx::TextureHandle>& textures,
                         const std::vector<AtlasPage>& pages, const float mvp[16], bool depthTest, float alpha) {
    drawCalls_ = 0;
    if (!shader_.valid() || list.batches.empty()) return;
    size_t vbBytes = list.vertices.size() * sizeof(DrawVertex), ibBytes = list.indices.size() * sizeof(uint16_t);
    if (!vb_.valid() || vbBytes > vbSize_) {
        if (vb_.valid()) dev.destroyBuffer(vb_);
        vbSize_ = std::max<size_t>(vbBytes * 2, 64 * 1024);
        gfx::BufferDesc d;
        d.usage = gfx::Usage::Dynamic;
        d.size = vbSize_;
        d.label = "spine vertices";
        d.snapshotUpdates = true;   // several skeletons per frame share the buffer
        vb_ = dev.createBuffer(d);
    }
    if (!ib_.valid() || ibBytes > ibSize_) {
        if (ib_.valid()) dev.destroyBuffer(ib_);
        ibSize_ = std::max<size_t>(ibBytes * 2, 32 * 1024);
        gfx::BufferDesc d;
        d.type = gfx::BufferType::Index;
        d.usage = gfx::Usage::Dynamic;
        d.size = ibSize_;
        d.label = "spine indices";
        d.snapshotUpdates = true;
        ib_ = dev.createBuffer(d);
    }
    dev.updateBuffer(vb_, list.vertices.data(), vbBytes);
    dev.updateBuffer(ib_, list.indices.data(), ibBytes);
    struct U { float mvp[16]; float params[4]; float tint[4]; } u;
    std::memcpy(u.mvp, mvp, sizeof(u.mvp));
    u.tint[0] = u.tint[1] = u.tint[2] = 1;
    u.tint[3] = alpha;
    int lastPipe = -1;
    for (size_t i = 0; i < list.batches.size(); i++) {
        const DrawBatch& b = list.batches[i];
        if (b.page < 0 || size_t(b.page) >= textures.size() || !textures[size_t(b.page)].valid() || b.indexCount == 0) continue;
        const int mul = b.blend == BlendMode::Multiply ? 1 : b.blend == BlendMode::Screen ? 2 : 0;
        if (mul != lastPipe) { dev.setPipeline(pipes_[depthTest ? 1 : 0][mul]); lastPipe = mul; }
        dev.setVertexBuffer(vb_, size_t(b.baseVertex) * sizeof(DrawVertex));
        dev.setIndexBuffer(ib_);
        dev.setTexture(0, textures[size_t(b.page)]);
        u.params[0] = size_t(b.page) < pages.size() && pages[size_t(b.page)].pma ? 1.f : 0.f;
        u.params[1] = b.blend == BlendMode::Additive ? 1.f : 0.f;
        u.params[2] = mul == 1 ? 1.f : 0.f;
        u.params[3] = 0;
        dev.setUniforms(0, &u, sizeof(u));
        dev.drawIndexed(b.indexCount, b.firstIndex, 0);
        drawCalls_++;
    }
}

SpineAsset loadSpineAsset(const std::string& skeleton, const std::string& atlasPath, float scale) {
    std::string json;
    if (!platform::readContentFile(skeleton, json)) throw std::runtime_error("spine: can't read '" + skeleton + "'");
    std::string atlasText, used = atlasPath;
    if (used.empty()) {
        std::string base = withoutExt(skeleton);
        for (const char* ext : {".atlas", ".atlas.txt"})
            if (platform::readContentFile(base + ext, atlasText)) { used = base + ext; break; }
        if (used.empty()) throw std::runtime_error("spine: no atlas next to '" + skeleton + "' (" + base + ".atlas)");
    } else if (!platform::readContentFile(used, atlasText)) {
        throw std::runtime_error("spine: can't read atlas '" + used + "'");
    }
    SpineAsset a;
    a.data = readSkeleton(json, atlasText, scale);
    a.data->name = skeleton;
    for (const AtlasPage& p : a.data->pages) a.pagePaths.push_back(dirOf(used) + p.name);
    return a;
}

SpinePlayback makePlayback(const SpineAsset& asset) {
    return {Skeleton(asset.data), AnimationState(asset.data), {}, asset.pagePaths, {}};
}

void drawSkeleton(gfx::Device& dev, SpineRenderer& r, render::TextureCache& textures, SpinePlayback& p,
                  const float mvp[16], bool depthTest, float alpha) {
    if (p.pages.size() != p.pagePaths.size()) {
        p.pages.clear();
        for (const std::string& path : p.pagePaths) p.pages.push_back(textures.resolve(path, false).tex);
    }
    r.draw(dev, p.list, p.pages, p.pose.data->pages, mvp, depthTest, alpha);
}

} // namespace nemi::spine
