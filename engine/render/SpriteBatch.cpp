#include "SpriteBatch.h"
#include "shaders/generated/sprite_draw.h"
#include "shaders/generated/sprite_reactive.h"
#include "Renderer3D.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <stdexcept>

namespace nemi::render {
using namespace fledge::detail;

namespace {
// The order of the quads is found in sprite_rows.fdg, which reads them as they lie in memory.
static_assert(sizeof(SpriteVertex) == sizeof(SpriteCorner) && offsetof(SpriteVertex, color) == offsetof(SpriteCorner, color) &&
              offsetof(SpriteVertex, rpos) == offsetof(SpriteCorner, x) && sizeof(gfx::TextureHandle) == 4);
fl_arr_SpriteCorner corners(std::vector<SpriteVertex>& list) { return {reinterpret_cast<SpriteCorner*>(list.data()), int64_t(list.size())}; }
template <class Q> fl_arr_SpriteQuad rows(std::vector<Q>& list) {
    static_assert(sizeof(Q) == sizeof(SpriteQuad) && offsetof(Q, flags) == offsetof(SpriteQuad, flags) && offsetof(Q, v) == offsetof(SpriteQuad, a));
    return {reinterpret_cast<SpriteQuad*>(list.data()), int64_t(list.size())};
}
fl_arr_u32 row(std::array<uint32_t, 17>& own) { return {own.data(), 17}; }
constexpr size_t kIndices = 14, kCorners = 15, kCasterCorners = 16, kCasterPipe = 11;
SpriteLight lightOf(const SpriteLighting* l) {
    if (!l) return {};
    return {{l->ref.x, l->ref.y, l->ref.z}, l->receiveShadows, bool(l->bind)};
}
// What the lit shaders sample is bound by the renderer.
bool bindLight(void* light, int32_t what) {
    const auto& l = *static_cast<const SpriteLighting*>(light);
    if (what == 0) l.bind();
    else if (l.bindReflection) l.bindReflection(3);
    return true;
}
} // namespace

bool SpriteBatch::init(gfx::Device& dev) {
    if (dev_) throw std::logic_error("SpriteBatch init: already initialized");
    dev_ = &dev;
    auto rollback = [&] {
        // A failed init may have created GPU objects. Release only after
        // the backend confirms previous users of this device are idle.
        if (!dev.waitForResourceIdle())
            throw std::runtime_error("SpriteBatch init rollback: GPU idle barrier failed");
        shutdown();
    };
    bool initialized = false;
    try {
        initialized = [&]() -> bool {
    using namespace sprite_draw;
    const std::array<fl_str, 12> texts{given(plain::kVertex), given(plain::kFragment), given(plain::kMetal), given(lit::kVertex), given(lit::kFragment), given(lit::kMetal),
                                       given(caster::kVertex), given(caster::kFragment), given(caster::kMetal), given(water::kVertex), given(water::kFragment), given(water::kMetal)};
    gfx::DeviceDoor door(dev);
    const ThreadMemory memory;
    return nemi_fdg_sprites_make(door.door(), row(own_), items(std::span(texts)));
        }();
    } catch (...) {
        rollback();
        throw;
    }
    if (!initialized) rollback();
    return initialized;
}

class SpriteBatch::PreparedFrame final {
    friend class SpriteBatch;
    SpriteBatch* owner=nullptr;
    gfx::BufferHandle vertex,casters;
    std::function<void()> restore;
    bool committed=false;
public:
    ~PreparedFrame() noexcept {
        if(committed || !owner)return;
        for(auto pair:{std::pair{owner->own_[kCorners],vertex.id},std::pair{owner->own_[kCasterCorners],casters.id}})
            if(pair.first && pair.first!=pair.second)
                try {owner->dev_->destroyBuffer({pair.first});}catch(...) {}
        owner->own_[kCorners]=vertex.id;owner->own_[kCasterCorners]=casters.id;
        restore();owner->preparingFrame_=owner->privateFrameBuffers_=false;
    }
};
std::shared_ptr<SpriteBatch::PreparedFrame> SpriteBatch::beginFramePreparation() {
    if(preparingFrame_)throw std::logic_error("nested sprite frame preparation");
    auto frame=std::make_shared<PreparedFrame>();
    frame->restore=[this,waterReactive=waterReactive_, casters=casters_, casterVerts=casterVerts_, casterRuns=casterRuns_, quads=quads_, order=order_, verts=verts_, drawCalls=drawCalls_, drawUploadValid=drawUploadValid_, casterUploadValid=casterUploadValid_]() mutable noexcept {
        using std::swap;
        swap(waterReactive_,waterReactive);
        swap(casters_,casters);
        swap(casterVerts_,casterVerts);
        swap(casterRuns_,casterRuns);
        swap(quads_,quads);
        swap(order_,order);
        swap(verts_,verts);
        swap(drawCalls_,drawCalls);
        swap(drawUploadValid_,drawUploadValid);
        swap(casterUploadValid_,casterUploadValid);
    };
    frame->owner=this;frame->vertex={own_[kCorners]};frame->casters={own_[kCasterCorners]};
    preparingFrame_=true;privateFrameBuffers_=false;
    return frame;
}
void SpriteBatch::prepareFrameUploads(gfx::Device& dev) {
    if(!preparingFrame_ || dev_!=&dev)
        throw std::logic_error("sprite uploads require a private frame owner");
    if(privateFrameBuffers_)throw std::logic_error("sprite frame prepared twice");
    privateFrameBuffers_=true;
    auto allocate=[&](size_t count,const char* label) {
        constexpr size_t stride=4*sizeof(SpriteVertex);
        if(count>std::numeric_limits<size_t>::max()/stride)
            throw std::length_error("sprite frame payload overflow");
        gfx::BufferDesc desc;desc.usage=gfx::Usage::Dynamic;
        desc.snapshotUpdates=true;desc.size=std::max<size_t>(1,count*stride);desc.label=label;
        const auto buffer=dev.createBuffer(desc);
        if(!buffer.valid())throw std::runtime_error("sprite candidate allocation failed");
        return buffer;
    };
    if(!quads_.empty())own_[kCorners]=allocate(quads_.size(),"sprite frame candidate").id;
    if(!casters_.empty())own_[kCasterCorners]=allocate(casters_.size(),"sprite caster frame candidate").id;
    drawUploadValid_=casterUploadValid_=false;
    prepareDrawUpload(dev);prepareCasterUpload(dev);
}
void SpriteBatch::commitFramePreparation(const std::shared_ptr<PreparedFrame>& frame) noexcept {
    if(!frame || frame->owner!=this || frame->committed)return;
    if(own_[kCorners]!=frame->vertex.id)frameRetirement_.retireBuffer(*dev_,frame->vertex);
    if(own_[kCasterCorners]!=frame->casters.id)frameRetirement_.retireBuffer(*dev_,frame->casters);
    frame->committed=true;preparingFrame_=privateFrameBuffers_=false;
}

bool SpriteBatch::shutdownAfterGpuIdle() {
    if (!dev_) return true;
    if (!dev_->waitForResourceIdle()) return false;
    shutdown();
    return true;
}

void SpriteBatch::shutdown() {
    drawUploadValid_ = casterUploadValid_ = false;
    if (!dev_) return;
    if(!frameRetirement_.completeForShutdown(*dev_))
        throw std::runtime_error("SpriteBatch frame retirement requires GPU idle");
    {
        gfx::DeviceDoor door(*dev_);
        const ThreadMemory memory;
        nemi_fdg_sprites_drop(door.door(), row(own_));
    }
    waterReactive_.clear();
    dev_ = nullptr;
}

void SpriteBatch::appendQuad(std::vector<SpriteVertex>& out, const TextureRef& t, const float3 (&c)[4], float4 uv, uint32_t color) {
    const float2 st[4] = {{t.u(uv.x), t.v(uv.y)}, {t.u(uv.z), t.v(uv.y)}, {t.u(uv.z), t.v(uv.w)}, {t.u(uv.x), t.v(uv.w)}};
    for (int i = 0; i < 4; ++i) out.push_back({c[i], st[i], color, 0, {c[i].x, c[i].y, c[i].z, 0}});
}

bool spriteShape(const TextureRef& t, float4 uv, SpriteShape& o) {
    o.tex = t.tex;
    if (!t.sprite) {
        o.count = 4;
        o.ab[0] = {0, 0}; o.ab[1] = {1, 0}; o.ab[2] = {1, 1}; o.ab[3] = {0, 1};
        const float du = t.u(uv.z) - t.u(uv.x), dv = t.v(uv.w) - t.v(uv.y);
        const float m[6] = {du, 0, t.u(uv.x), 0, dv, t.v(uv.y)};
        std::copy_n(m, 6, o.m);
        return true;
    }
    if (t.width <= 0 || t.height <= 0 || uv.z == uv.x || uv.w == uv.y) return false;
    static_assert(kMaxSpriteShape == 40 && sizeof(SpriteCut) == 7 * sizeof(float));
    const SpriteSheet sheet{t.width, t.height, t.sprite->cols, t.sprite->rows};
    const vec4 rect{uv.x, uv.y, uv.z, uv.w};
    const int at = nemi_fdg_sprite_frame(sheet, rect);
    const AtlasFrame& f = t.sprite->frames.at(size_t(at));
    const atlas::Region& r = f.region;
    o.tex = f.tex;
    const ThreadMemory memory;
    const SpriteCut cut = nemi_fdg_sprite_shape(sheet, at, {.x = r.x, .y = r.y, .w = r.w, .h = r.h, .left = r.offsetX, .top = r.offsetY,
        .page_w = f.pageW, .page_h = f.pageH, .turned = r.rotated}, items(std::span(r.mesh)), rect, items(std::span(o.ab)));
    if (!cut.count) return false;
    o.count = cut.count;
    const float m[6] = {cut.a, cut.b, cut.c, cut.d, cut.e, cut.f};
    std::copy_n(m, 6, o.m);
    return true;
}

void SpriteBatch::polygon(gfx::TextureHandle tex, const SpriteVertex* v, int n, int layer, float sortKey, uint32_t flags) {
    if (!tex.valid() || n < 3) return;
    for (int i = 1; i + 1 < n; i += 2) {   // quad (0, i, i+1, i+2) = triangles (0, i, i+1) + (0, i+1, i+2)
        const SpriteVertex q[4] = {v[0], v[i], v[i + 1], i + 2 < n ? v[i + 2] : v[i + 1]};
        quadEx(tex, q, layer, sortKey, flags);
    }
}

void SpriteBatch::casterPolygon(gfx::TextureHandle tex, const float3* c, const float2* uv, int n) {
    if (!tex.valid() || n < 3) return;
    for (int i = 1; i + 1 < n; i += 2) {
        const int k = i + 2 < n ? i + 2 : i + 1;
        const float3 q[4] = {c[0], c[i], c[i + 1], c[k]};
        const float2 st[4] = {uv[0], uv[i], uv[i + 1], uv[k]};
        caster(tex, q, st);
    }
}

void SpriteBatch::quad(const TextureRef& t, const float3 (&c)[4], float4 uv, uint32_t color, uint32_t team, int layer, float sortKey) {
    if (!t.valid()) return;
    drawUploadValid_ = false;
    if (t.sprite) {
        SpriteShape sh;
        if (!spriteShape(t, uv, sh)) return;
        SpriteVertex v[kMaxSpriteShape];
        for (int i = 0; i < sh.count; ++i) {
            const float3 p = bilinear(c, sh.ab[i]);
            v[i] = {p, sh.uv(sh.ab[i]), color, team, {p.x, p.y, p.z, 0}};
        }
        polygon(sh.tex, v, sh.count, layer, sortKey, 0);
        return;
    }
    Quad q;
    q.tex = t.tex; q.layer = layer; q.key = sortKey; q.seq = uint32_t(quads_.size()); q.flags = 0;
    const float2 st[4] = {{t.u(uv.x), t.v(uv.y)}, {t.u(uv.z), t.v(uv.y)}, {t.u(uv.z), t.v(uv.w)}, {t.u(uv.x), t.v(uv.w)}};
    for (int i = 0; i < 4; ++i) q.v[i] = {c[i], st[i], color, team, {c[i].x, c[i].y, c[i].z, 0}};
    quads_.push_back(q);
}

void SpriteBatch::quadEx(gfx::TextureHandle tex, const SpriteVertex (&v)[4], int layer, float sortKey, uint32_t flags) {
    if (!tex.valid()) return;
    drawUploadValid_ = false;
    Quad q;
    q.tex = tex; q.layer = layer; q.key = sortKey; q.seq = uint32_t(quads_.size()); q.flags = flags;
    for (int i = 0; i < 4; ++i) q.v[i] = v[i];
    quads_.push_back(q);
}

void SpriteBatch::caster(gfx::TextureHandle tex, const float3 (&c)[4], const float2 (&uv)[4]) {
    if (!tex.valid()) return;
    casterUploadValid_ = false;
    Caster k;
    k.tex = tex;
    for (int i = 0; i < 4; ++i) k.v[i] = {c[i], uv[i], 0, 0, {}};
    casters_.push_back(k);
}

void SpriteBatch::prepareCasterUpload(gfx::Device& dev) {
    if(casters_.empty() || !own_[kCasterPipe])return;
    // group by texture (no painter order in a depth pass)
    if (!casterUploadValid_) {
        casterVerts_.resize(casters_.size() * 4);
        const ThreadMemory memory;
        gfx::DeviceDoor door(dev);
        const fl_arr_u32 runs = nemi_fdg_sprites_upload_casters(door.door(), row(own_), {reinterpret_cast<::SpriteCaster*>(casters_.data()), int64_t(casters_.size())},
                                                                corners(casterVerts_), casterVerts_.data());
        casterRuns_.assign(runs.ptr, runs.ptr + runs.len);
        casterUploadValid_ = true;
    }
}
void SpriteBatch::prepareDrawUpload(gfx::Device& dev) {
    if(quads_.empty())return;
    if (!drawUploadValid_) {
        order_.resize(quads_.size());
        verts_.resize(quads_.size() * 4);
        const ThreadMemory memory;
        gfx::DeviceDoor door(dev);
        nemi_fdg_sprites_upload(door.door(), row(own_), rows(quads_), items(std::span(order_)), corners(verts_), verts_.data());
        drawUploadValid_ = true;
    }
}

void SpriteBatch::flushCasters(gfx::Device& dev, const mat4& lightViewProj) {
    if (casters_.empty() || !own_[kCasterPipe]) return;
    prepareCasterUpload(dev);
    gfx::DeviceDoor door(dev);
    const ThreadMemory memory;
    drawCalls_ += uint32_t(nemi_fdg_sprites_draw_casters(door.door(), row(own_), items(std::span(casterRuns_)), value(lightViewProj)));
}

void SpriteBatch::flush(gfx::Device& dev, const mat4& viewProj, const SpriteLighting* lighting) {
    drawCalls_ = 0;
    if (quads_.empty()) return;
    prepareDrawUpload(dev);
    gfx::DeviceDoor door(dev);
    const ThreadMemory memory;
    drawCalls_ = uint32_t(nemi_fdg_sprites_flush(door.door(), row(own_), rows(quads_), items(std::span(order_)), value(viewProj), lightOf(lighting),
                                                 {bindLight, const_cast<SpriteLighting*>(lighting)}));
}

SpriteMesh SpriteBatch::buildMesh(gfx::Device& dev, const std::vector<SpriteVertex>& verts) {
    SpriteMesh m;
    if (verts.empty()) return m;
    gfx::BufferDesc vb; vb.size = verts.size() * sizeof(SpriteVertex); vb.data = verts.data(); vb.label = "sprite mesh";
    m.vb = dev.createBuffer(vb);
    m.quads = uint32_t(verts.size() / 4);
    return m;
}

void SpriteBatch::destroyMesh(gfx::Device& dev, SpriteMesh& m) {
    if (m.vb.valid()) dev.destroyBuffer(m.vb);
    m = {};
}

void SpriteBatch::drawMesh(gfx::Device& dev, const SpriteMesh& m, gfx::TextureHandle tex, const mat4& viewProj, const SpriteLighting* lighting, bool decal) {
    if (!m.vb.valid() || !tex.valid()) return;
    gfx::DeviceDoor door(dev);
    const ThreadMemory memory;
    drawCalls_ += uint32_t(nemi_fdg_sprites_draw_mesh(door.door(), row(own_), int32_t(m.vb.id), m.quads, int32_t(tex.id), value(viewProj), lightOf(lighting), decal,
                                                      {bindLight, const_cast<SpriteLighting*>(lighting)}));
}

void SpriteBatch::drawWater(gfx::Device& dev, const SpriteMesh& m, gfx::TextureHandle tex, const mat4& viewProj, const SpriteLighting& lighting) {
    if (!m.vb.valid() || !tex.valid() || m.quads == 0) return;
    // Capture exact source mesh/alpha texture; this is just draw metadata.
    // The optional reactive render reuses the same uploaded buffers later.
    waterReactive_.push_back({m,tex,viewProj});
    gfx::DeviceDoor door(dev);
    const ThreadMemory memory;
    drawCalls_ += uint32_t(nemi_fdg_sprites_draw_water(door.door(), row(own_), int32_t(m.vb.id), m.quads, int32_t(tex.id), value(viewProj), lightOf(&lighting),
                                                       {bindLight, const_cast<SpriteLighting*>(&lighting)}));
}

void SpriteBatch::registerWaterReactive(Renderer3D& renderer) {
    // Each view callback owns only borrowed handles, captured by value.
    // Owner must keep SpriteBatch, mesh buffers and textures alive through
    // this frame's synchronous Renderer3D::resolvePrisma.
    auto draws = std::move(waterReactive_);
    waterReactive_.clear();
    for (const auto& d : draws) {
        renderer.addMotionReactiveDraw([this,d](gfx::Device& device,
                                    gfx::TextureHandle depth,int w,int h) {
            renderWaterReactive(device,depth,w,h,
                                d.mesh,d.texture,d.viewProj);
        });
    }
}

uint32_t SpriteBatch::renderWaterReactive(
    gfx::Device& dev, gfx::TextureHandle sceneDepth,
    int w, int h, const SpriteMesh& m,
    gfx::TextureHandle tex, const mat4& viewProj) {
    if (&dev != dev_ || !sceneDepth.valid() || !m.vb.valid() || !own_[kIndices] || !tex.valid() || !m.quads || w <= 0 || h <= 0) return 0;
    const std::array<fl_str, 3> texts{given(sprite_reactive::kVertex), given(sprite_reactive::kFragment), given(sprite_reactive::kMetal)};
    gfx::DeviceDoor door(dev);
    const ThreadMemory memory;
    return uint32_t(nemi_fdg_sprites_draw_ripples(door.door(), row(own_), items(std::span(texts)), int32_t(m.vb.id), m.quads, int32_t(tex.id), int32_t(sceneDepth.id), w, h,
                                                  value(viewProj)));
}

} // namespace nemi::render
