#include "engine/view/VisibilityField.h"
#include "engine/view/VisibilityVolume.h"
#include "engine/view/FogStyle.h"
#include "engine/fledge/Call.h"
#include "engine/render/shaders/generated/fog_sheet.h"
#include <algorithm>
#include <cstddef>
#include <cstring>
#include <exception>
#include <string>
#include <stdexcept>

namespace nemi::view {

using namespace render;
using namespace fledge::detail;

namespace {
// The uniform block of engine/render/shaders/fog_sheet.fdg.
struct Uniforms { float viewProj[16]; float color[4]; float p0[4]; float grid[4]; float p1[4]; FogStyleGpu style; float p2[4]; };


static_assert(sizeof(Uniforms) == (16 + 48) * 4);
static_assert(offsetof(VisibilityLook, preset) == sizeof(FogLook) && offsetof(VisibilityLook, volume) == offsetof(FogLook, volume));

fl_arr_FogLook row(const VisibilityLook& look) {
    return {reinterpret_cast<FogLook*>(const_cast<int*>(&look.show)), 1};
}

fl_arr_u8 cells(std::span<const uint8_t> list) { return {const_cast<uint8_t*>(list.data()), int64_t(list.size())}; }

// The sheet over the map: fog_field.fdg says where it needs the height of the ground.
void sheetMesh(int w, int h, const std::function<float(float, float)>& height, float lift, std::vector<float>& v, std::vector<uint32_t>& idx) {
    const ThreadMemory memory;
    const std::vector<float> xs = copiedAs<float>(nemi_fdg_fog_places(w, h, 0)), zs = copiedAs<float>(nemi_fdg_fog_places(w, h, 1));
    std::vector<float> ground;
    ground.reserve(xs.size() * zs.size());
    for (const float z : zs)
        for (const float x : xs) ground.push_back(height(x, z));
    const size_t points = size_t(nemi_fdg_fog_size(w, h));
    v.resize(points * 3);
    idx.resize(points * 6);
    nemi_fdg_fog_points(w, h, fledge::detail::view(std::span<const float>(ground)), lift, fledge::detail::view(std::span<const float>(v)));
    idx.resize(size_t(nemi_fdg_fog_corners(w, h, fledge::detail::view(std::span<const uint32_t>(idx)))));
}
} // namespace

uint64_t fogHeightsSign(const std::vector<float>& corners) {
    const SmallMemory memory;
    return nemi_fdg_fog_sign({reinterpret_cast<int32_t*>(const_cast<float*>(corners.data())), int64_t(corners.size())});
}

std::vector<uint8_t> fogHeightsImage(const std::vector<float>& corners, float (&range)[2]) {
    std::vector<uint8_t> to(corners.size());
    const SmallMemory memory;
    nemi_fdg_fog_heights(fledge::detail::view(std::span<const float>(corners)), cells(to), {range, 2});
    return to;
}

FogStyleGpu packFogStyle(const VisibilityLook& L, double time, bool lowTier) {
    FogStyleGpu g{};
    const SmallMemory memory;
    nemi_fdg_fog_pack(row(L), time, lowTier, {g.cover, sizeof g / 4});
    return g;
}

bool applyFogPreset(VisibilityLook& L, const std::string& name) {
    const SmallMemory memory;
    const bool known = nemi_fdg_fog_preset(row(L), given(name));
    L.preset = known && !name.empty() ? name : "classic";
    return known;
}

VisibilityLook parseVisibilityLook(const Json& baseConfig, const Json& overrides) {
    VisibilityLook L;
    JsonRows both;
    both.rows.reserve(64);
    both.texts.reserve(512);
    both.list(2);
    both.add(baseConfig);
    both.add(overrides);
    const ThreadMemory memory;
    L.preset = text(nemi_fdg_fog_look(row(L), cells({reinterpret_cast<const uint8_t*>(both.texts.data()), both.texts.size()}),
                                      items(std::span(both.rows))));
    return L;
}

bool VisibilityField::init(gfx::Device& dev) {
    if (dev_ && dev_ != &dev)
        throw std::logic_error("VisibilityField init: GPU device mismatch");
    if (ready()) return true;

    // These resources have never been published to a renderer. A failed
    // allocation can be destroyed immediately without waiting for old draws:
    // no in-flight frame can reference either temporary handle.
    gfx::ShaderHandle shader{};
    gfx::PipelineHandle pipe{};
    try {
        gfx::ShaderDesc sd;
        sd.glslVertex = fog_sheet::kVertex; sd.glslFragment = fog_sheet::kFragment; sd.msl = fog_sheet::kMetal;
        sd.textureSlots = 1; sd.uniformSlots = 1; sd.label = "fog of war";
        shader = dev.createShader(sd);
        if (!shader.valid()) return false;

        gfx::PipelineDesc pd;
        pd.shader = shader;
        pd.attrs[0] = {0, gfx::VertexFormat::Float3, 0};
        pd.attrCount = 1; pd.stride = 12;
        pd.indexType = gfx::IndexType::UInt32;
        pd.cull = gfx::CullMode::None;
        pd.blend = gfx::BlendMode::Alpha;
        pd.depthTest = true;
        pd.depthWrite = false;
        pd.label = "fog of war";
        pipe = dev.createPipeline(pd);
        if (!pipe.valid()) {
            // Clear the local owner before destruction; if a backend throws
            // on cleanup, the exception handler must not destroy twice.
            const auto failedShader=shader;
            shader={};
            dev.destroyShader(failedShader);
            return false;
        }
    } catch (...) {
        if (pipe.valid()) dev.destroyPipeline(pipe);
        if (shader.valid()) dev.destroyShader(shader);
        throw;
    }
    shader_ = shader;
    pipe_ = pipe;
    dev_ = &dev;
    return true;
}

bool VisibilityField::shutdownAfterGpuIdle() {
    if (!dev_) return true;
    if (!dev_->waitForResourceIdle()) return false;
    shutdown();
    return true;
}

void VisibilityField::shutdown() {
    if (!dev_) return;
    if(!retired_.completeForShutdown(*dev_))
        throw std::runtime_error("VisibilityField: GPU retirement idle proof failed");
    for (auto* b : {&vb_, &ib_}) if (b->valid()) { dev_->destroyBuffer(*b); *b = {}; }
    if (tex_.valid()) { dev_->destroyTexture(tex_); tex_ = {}; }
    if (pipe_.valid()) dev_->destroyPipeline(pipe_);
    if (shader_.valid()) dev_->destroyShader(shader_);
    pipe_ = {}; shader_ = {};
    dev_ = nullptr;
    w_ = h_ = 0;
    ++revision_;
}

void VisibilityField::build(gfx::Device& dev, int w, int h, const std::function<float(float, float)>& height) {
    if (!dev_ || w <= 0 || h <= 0) return;
    if (dev_ != &dev)
        throw std::logic_error("VisibilityField build: GPU device mismatch");
    std::vector<float> v;
    std::vector<uint32_t> idx;
    sheetMesh(w, h, height, look_.height, v, idx);
    // All CPU preparation happens before modifying the current published
    // view. The GPU handles below are private staging objects until commit.
    const bool resize=(w!=w_ || h!=h_ || !tex_.valid());
    std::vector<uint8_t> nextTarget,nextCur,nextField;
    if (resize) {
        nextTarget.assign(size_t(w)*size_t(h),0);
        nextCur=nextTarget;
        nextField=nextTarget;
    }
    gfx::BufferHandle nextVb{},nextIb{};
    gfx::TextureHandle nextTex{};
    try {
        gfx::BufferDesc vb; vb.size=v.size()*sizeof(float); vb.data=v.data(); vb.label="fog sheet";
        nextVb=dev.createBuffer(vb);
        if(!nextVb.valid())
            throw std::runtime_error("VisibilityField build: vertex buffer allocation failed");
        gfx::BufferDesc ib; ib.type=gfx::BufferType::Index;
        ib.size=idx.size()*sizeof(uint32_t); ib.data=idx.data(); ib.label="fog sheet idx";
        nextIb=dev.createBuffer(ib);
        if(!nextIb.valid())
            throw std::runtime_error("VisibilityField build: index buffer allocation failed");
        if (resize) {
            gfx::TextureDesc td;
            td.width=w; td.height=h; td.format=gfx::PixelFormat::R8;
            td.filter=gfx::Filter::Linear; td.data=nextField.data(); td.label="fog of war";
            nextTex=dev.createTexture(td);
            if(!nextTex.valid())
                throw std::runtime_error("VisibilityField build: field texture allocation failed");
        }
        // New staging handles were never submitted. Earlier camera passes
        // may still reference the *old* mesh and texture. A failed barrier
        // must preserve them, without publishing the replacement.
        if ((vb_.valid() || ib_.valid() || (resize && tex_.valid())) &&
            !dev.waitForResourceIdle())
            throw std::runtime_error("VisibilityField build: GPU idle barrier failed");
    } catch (...) {
        if(nextTex.valid())dev.destroyTexture(nextTex);
        if(nextIb.valid())dev.destroyBuffer(nextIb);
        if(nextVb.valid())dev.destroyBuffer(nextVb);
        throw;
    }
    if(vb_.valid())dev.destroyBuffer(vb_);
    if(ib_.valid())dev.destroyBuffer(ib_);
    vb_=nextVb;
    ib_=nextIb;
    indexCount_=uint32_t(idx.size());
    if(resize) {
        if(tex_.valid())dev.destroyTexture(tex_);
        tex_=nextTex;
        w_=w; h_=h;
        target_.swap(nextTarget);
        cur_.swap(nextCur);
        field_.swap(nextField);
        lastTime_=-1;
        dirty_=true;
        fading_=false;
    }
    ++revision_;
}


std::unique_ptr<VisibilityField::PreparedSheet> VisibilityField::prepareSheet(
        gfx::Device& dev,int w,int h,
        const std::function<float(float,float)>& height) {
    if(!dev_ || w<=0 || h<=0)return {};
    if(dev_!=&dev)
        throw std::logic_error("VisibilityField sheet staging: wrong device");
    auto next=std::make_unique<PreparedSheet>();
    next->owner_=this;
    next->dev_=&dev;
    next->revision_=revision_;
    next->width_=w;
    next->height_=h;
    next->resize_=(w!=w_ || h!=h_ || !tex_.valid());
    if(next->resize_) {
        next->target_.assign(size_t(w)*size_t(h),0);
        next->cur_=next->target_;
        next->field_=next->target_;
    }
    std::vector<float> vertices;
    std::vector<uint32_t> indices;
    sheetMesh(w,h,height,look_.height,vertices,indices);
    gfx::BufferDesc vb;
    vb.size=vertices.size()*sizeof(float);
    vb.data=vertices.data();
    vb.label="fog sheet staged";
    next->vb_=dev.createBuffer(vb);
    if(!next->vb_.valid())
        throw std::runtime_error("VisibilityField sheet: staged vertex buffer failed");
    gfx::BufferDesc ib;
    ib.type=gfx::BufferType::Index;
    ib.size=indices.size()*sizeof(uint32_t);
    ib.data=indices.data();
    ib.label="fog sheet indices staged";
    next->ib_=dev.createBuffer(ib);
    if(!next->ib_.valid())
        throw std::runtime_error("VisibilityField sheet: staged index buffer failed");
    next->indexCount_=uint32_t(indices.size());
    return next;
}

std::unique_ptr<VisibilityField::PreparedUpdate> VisibilityField::prepareUpdate(
        std::span<const uint8_t> vision,int w,int h,double time,
        const PreparedSheet* stagedSheet) {
    if(stagedSheet && (stagedSheet->owner_!=this ||
       stagedSheet->dev_!=dev_ || stagedSheet->revision_!=revision_ ||
       stagedSheet->width_!=w || stagedSheet->height_!=h))
        throw std::logic_error("VisibilityField: stale prepared sheet");
    const bool resize=stagedSheet && stagedSheet->resize_;
    const auto& sourceTarget=resize?stagedSheet->target_:target_;
    const auto& sourceCur=resize?stagedSheet->cur_:cur_;
    const auto& sourceField=resize?stagedSheet->field_:field_;
    const double sourceLast=resize?-1.0:lastTime_;
    const bool sourceDirty=resize?true:dirty_;
    const bool sourceFading=resize?false:fading_;
    if(!dev_ || w!=(stagedSheet?stagedSheet->width_:w_) ||
       h!=(stagedSheet?stagedSheet->height_:h_) ||
       vision.size()!=sourceTarget.size())
        return {};
    auto next=std::make_unique<PreparedUpdate>();
    next->owner_=this;
    next->dev_=dev_;
    next->revision_=revision_;
    next->lastTime_=time;
    // The common unchanged frame only advances its clock. Avoid copying
    // and reallocating the full CPU visibility field in that case.
    const SmallMemory memory;
    if(!sourceDirty && !sourceFading && nemi_fdg_fog_same(cells(vision),cells(sourceTarget))) {
        next->unchangedOnly_=true;
        return next;
    }
    next->target_=sourceTarget;
    next->cur_=sourceCur;
    next->field_=sourceField;
    next->lastTime_=time;
    next->dirty_=sourceDirty;
    next->fading_=sourceFading;
    const float dt=sourceLast<0 ? 1e6f :
        float(std::max(0.0,time-sourceLast));
    const int state=nemi_fdg_fog_step(cells(vision),cells(next->target_),cells(next->cur_),dt,look_.fade,
        (sourceDirty?1:0)|(sourceFading?2:0));
    const bool changed=(state&1)!=0;
    next->fading_=(state&2)!=0;
    next->changed_=changed;
    if(changed) {
        next->field_=next->cur_;
        if(look_.style==VisibilityLook::Smooth ||
           look_.style==VisibilityLook::Pattern) {
            if(blur_)blur_(next->field_,look_.softness);
            else nemi_fdg_fog_blur(cells(next->field_),w,h,look_.softness);
        }
        // Copy-on-write GPU texture generation. Never mutate a texture
        // referenced by an already queued primary or RT camera.
        gfx::TextureDesc td;
        td.width=w;td.height=h;
        td.format=gfx::PixelFormat::R8;
        td.filter=gfx::Filter::Linear;
        td.data=nullptr;
        td.label="fog of war staged";
        next->tex_=dev_->createTexture(td);
        if(!next->tex_.valid())
            throw std::runtime_error("VisibilityField: staged texture allocation failed");
        // An injected/real upload exception destroys only this private texture.
        dev_->updateTexture(next->tex_,0,0,w,h,next->field_.data(),w);
    }
    return next;
}

bool VisibilityField::commitPreparedUpdate(
        std::unique_ptr<PreparedUpdate> next) {
    if(!next || next->owner_!=this || next->dev_!=dev_ ||
       next->revision_!=revision_)
        throw std::logic_error("VisibilityField: stale prepared update");
    if(next->unchangedOnly_) {
        lastTime_=next->lastTime_;
        ++revision_;
        return false;
    }
    const bool changed=next->changed_;
    if(changed) {
        retired_.retireTexture(*dev_,tex_);
        tex_=std::exchange(next->tex_,gfx::TextureHandle{});
    }
    target_.swap(next->target_);
    cur_.swap(next->cur_);
    field_.swap(next->field_);
    lastTime_=next->lastTime_;
    dirty_=false;
    fading_=next->fading_;
    ++revision_;
    return changed;
}

bool VisibilityField::commitPreparedSheet(
        std::unique_ptr<PreparedSheet> sheet) noexcept {
    if(!sheet)return false;
    // This path is ONLY for unchanged map dimensions. It must never
    // publish an RHI mesh with a texture of another size, nor mutate
    // the user's explored visibility field or fade clock.
    if(!dev_ || sheet->owner_!=this || sheet->dev_!=dev_ ||
       sheet->revision_!=revision_ || sheet->resize_ ||
       sheet->width_!=w_ || sheet->height_!=h_ || !tex_.valid())
        std::terminate();
    retired_.retireBuffer(*dev_,vb_);
    retired_.retireBuffer(*dev_,ib_);
    vb_=std::exchange(sheet->vb_,gfx::BufferHandle{});
    ib_=std::exchange(sheet->ib_,gfx::BufferHandle{});
    indexCount_=sheet->indexCount_;
    ++revision_;
    return true;
}

bool VisibilityField::commitPreparedFrame(
        std::unique_ptr<PreparedSheet> sheet,
        std::unique_ptr<PreparedUpdate> field) noexcept {
    if(!sheet) {
        if(!field)return false;
        try {return commitPreparedUpdate(std::move(field));}
        catch(...) {std::terminate();}
    }
    // All assertions happen before publishing any resource. No other thread
    // may mutate the owner between prepareAll and publish on the render thread.
    if(!dev_ || sheet->owner_!=this || sheet->dev_!=dev_ ||
       sheet->revision_!=revision_ || !field ||
       field->owner_!=this || field->dev_!=dev_ ||
       field->revision_!=revision_ ||
       (sheet->resize_ && (!field->changed_ || field->unchangedOnly_)))
        std::terminate();
    retired_.retireBuffer(*dev_,vb_);
    retired_.retireBuffer(*dev_,ib_);
    vb_=std::exchange(sheet->vb_,gfx::BufferHandle{});
    ib_=std::exchange(sheet->ib_,gfx::BufferHandle{});
    indexCount_=sheet->indexCount_;
    if(sheet->resize_) {
        // Commit the fresh map-sized CPU baseline without invalidating the
        // prepared field's source revision. The field publishes immediately
        // afterwards, including its matching resized R8 texture.
        w_=sheet->width_;
        h_=sheet->height_;
        target_.swap(sheet->target_);
        cur_.swap(sheet->cur_);
        field_.swap(sheet->field_);
        lastTime_=-1;
        dirty_=true;
        fading_=false;
    }
    try {return commitPreparedUpdate(std::move(field));}
    catch(...) {std::terminate();}
}

bool VisibilityField::update(std::span<const uint8_t> vision,int w,int h,double time) {
    auto candidate=prepareUpdate(vision,w,h,time);
    return candidate?commitPreparedUpdate(std::move(candidate)):false;
}

void VisibilityField::drawCandidate(PreparedSheet* sheet,PreparedUpdate* field,
        Renderer3D& r,double time,bool low,bool outsideOnly) {
    if((sheet && (sheet->owner_!=this || sheet->revision_!=revision_)) ||
       (field && (field->owner_!=this || field->revision_!=revision_)))
        throw std::logic_error("VisibilityField: stale candidate draw");
    const bool texture=field && field->tex_.valid();
    const auto exchange=[&]() noexcept {
        using std::swap;
        if(sheet){swap(vb_,sheet->vb_);swap(ib_,sheet->ib_);swap(indexCount_,sheet->indexCount_);
            swap(w_,sheet->width_);swap(h_,sheet->height_);}
        if(texture)swap(tex_,field->tex_);
    };
    exchange();try {draw(r,time,low,outsideOnly);}catch(...) {exchange();throw;}exchange();
}

void VisibilityField::draw(Renderer3D& r, double time, bool lowTier, bool outsideOnly) {
    if (!dev_ || !pipe_.valid() || !vb_.valid() || !tex_.valid() || !look_.show) return;
    Uniforms u{};
    std::memcpy(u.viewProj, r.viewProj().m, sizeof u.viewProj);
    const SmallMemory memory;
    nemi_fdg_fog_sheet(row(look_), time, lowTier, outsideOnly, w_, h_, {u.color, (sizeof u - sizeof u.viewProj) / 4});
    gfx::PipelineHandle pipe = pipe_;
    gfx::BufferHandle vb = vb_, ib = ib_;
    gfx::TextureHandle tex = tex_;
    const uint32_t count = indexCount_;
    r.drawCustom([pipe, vb, ib, tex, count, u](gfx::Device& dev) {
        dev.setPipeline(pipe);
        dev.setUniforms(0, &u, sizeof u);
        dev.setTexture(0, tex);
        dev.setVertexBuffer(vb);
        dev.setIndexBuffer(ib);
        dev.drawIndexed(count, 0, 0);
    });
}

} // namespace nemi::game
