#include "Lights.h"
#include "../gfx/GpuTier.h"
#include "shaders/generated/lamp_draw.h"
#include "VirtualShadowLightMapShader.h"
#include "VirtualShadowSurfaceLights.h"
#include "VirtualShadowLegacyGroundDemand.h"
#include "VirtualShadowLocalCasterPages.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <string>
#include <utility>
#include <stdexcept>

namespace nemi::render {
using namespace fledge::detail;
namespace {
// What the lamps of a frame need is calculated in lamp_frame.fdg, which reads PointLight as it lies in memory.
static_assert(sizeof(PointLight) == sizeof(PointLamp) && offsetof(PointLight, intensity) == offsetof(PointLamp, power) &&
              offsetof(PointLight, dir) == offsetof(PointLamp, way) && offsetof(PointLight, groundY) == offsetof(PointLamp, ground) &&
              offsetof(PointLight, key) == offsetof(PointLamp, key) && offsetof(PointLight, halfLength) == offsetof(PointLamp, half) &&
              offsetof(PointLight, virtualShadowLifetime) == offsetof(PointLamp, life) && offsetof(PointLight, shadowMode) == offsetof(PointLamp, shadow));
static_assert(int(ShadowVisibilityMode::Off) == 4 && int(LightQuality::Medium) == 2);
static_assert(sizeof(LightUniforms) == 83 * sizeof(vec4) && offsetof(LightUniforms, col) == 13 * sizeof(vec4) &&
              offsetof(LightUniforms, giPoint) == 23 * sizeof(vec4) && offsetof(LightUniforms, interiorInfo) == 34 * sizeof(vec4));
using Contact = LightSystem::PreparedFrame::Contact;
static_assert(sizeof(Contact) == sizeof(DarkSpot) && offsetof(Contact, softness) == offsetof(DarkSpot, soft) && offsetof(Contact, box) == offsetof(DarkSpot, box));

fl_arr_PointLamp lamps(const std::vector<PointLight>& list) {
    return {reinterpret_cast<PointLamp*>(const_cast<PointLight*>(list.data())), int64_t(list.size())};
}
fl_arr_vec4 rows(LightUniforms& u) { return {reinterpret_cast<vec4*>(&u), 83}; }
vec3 flat(float3 v) { return {v.x, v.y, v.z}; }
// Room for the corners of `count` lamps. It is not made smaller, so the corners after them are old ones.
template <class V> fl_arr_GlowCorner room(std::vector<V>& list, size_t count) {
    static_assert(sizeof(V) == sizeof(GlowCorner));
    if (list.size() < count * 6) list.resize(count * 6);
    return {reinterpret_cast<GlowCorner*>(list.data()), int64_t(list.size())};
}
} // namespace

struct LocalVsmLegacyLightMapState {
    LocalShadowRasterBank::Binding binding{};
    struct Entry {size_t ordinal=0;uint32_t key=0;uint64_t lifetime=0;LocalShadowSampleUniforms uniforms{};};
    std::vector<Entry> entries;
    const Entry* find(size_t ordinal,const PointLight& light)const{
        for(const auto& e:entries)if(e.ordinal==ordinal&&e.key==light.key&&e.lifetime==light.virtualShadowLifetime)return &e;
        return nullptr;
    }
};

LightQuality LightSystem::defaultQualityFor(const gfx::Device& dev, bool mobile) {
    if (const char* q = std::getenv("NEMI_LIGHTS")) { // testing override: off|low|medium|high
        std::string v = q;
        return v == "off" ? LightQuality::Off : v == "low" ? LightQuality::Low : v == "high" ? LightQuality::High : LightQuality::Medium;
    }
    const std::string& n = dev.info().name;
    if (n.find("llvmpipe") != std::string::npos || n.find("SwiftShader") != std::string::npos) return LightQuality::Low;
    if (mobile) {
        if (gfx::isWeakMobileGpu(n)) return LightQuality::Low;   // GpuTier.h
        return LightQuality::Medium;
    }
    return LightQuality::High;
}

GpuOwnedMemoryStats LightSystem::ownedGpuMemoryStats() const {
    if (!dev_) return {};
    GpuOwnedMemoryCounter counter(*dev_);
    counter.texture(map_);
    counter.texture(mapDepth_);
    counter.texture(black_);
    counter.texture(spotShadow_);
    counter.texture(reflColor_);
    counter.texture(reflDepth_);
    counter.texture(secondaryReflColor_);counter.texture(secondaryReflDepth_);
    counter.texture(staticGrid_);
    counter.buffer(vb_);
    counter.buffer(haloVB_);
    counter.buffer(beamVB_);
    counter.buffer(decalVB_);
    return counter.stats();
}

bool LightSystem::init(gfx::Device& dev) {
    if(dev_)throw std::logic_error("LightSystem init: already initialized");
    dev_ = &dev;
    // LightSystem can also be initialized by a standalone native host.
    // Roll back partial allocations only after proven device idle. When
    // Renderer3D owns it, both share the renderer's target retirement pool.
    auto rollback = [&]() {
        if(!dev.waitForResourceIdle())
            throw std::runtime_error("LightSystem init rollback: GPU idle barrier failed");
        shutdown();
    };
    bool initialized = false;
    try {
        initialized = [&]() -> bool {
            gfx::ShaderDesc sd;
            // The map of the spot compares while it is read (createTexture with `compare`); Metal reads and compares it itself.
            const std::string ground = std::string("#define NEMI_HW_SHADOW 1\n") + lamp_draw::ground::kFragment;
            sd.glslVertex = lamp_draw::ground::kVertex; sd.glslFragment = ground.c_str(); sd.msl = lamp_draw::ground::kMetal;
            sd.uniformSlots = 1; sd.textureSlots = 1; sd.label = "lightmap";   // U0 + tex0: spot shadow
            shader_ = dev.createShader(sd);
            if (!shader_.valid()) return false;
            gfx::PipelineDesc pd;
            pd.shader = shader_;
            pd.attrs[0] = {0, gfx::VertexFormat::Float2, 0};
            pd.attrs[1] = {1, gfx::VertexFormat::Float2, 8};
            pd.attrs[2] = {2, gfx::VertexFormat::Float4, 16};
            pd.attrs[3] = {3, gfx::VertexFormat::Float4, 32};
            pd.attrs[4] = {4, gfx::VertexFormat::Float4, 48};
            pd.attrs[5] = {5, gfx::VertexFormat::Float4, 64};
            pd.attrCount = 6; pd.stride = sizeof(MapVertex);
            pd.indexType = gfx::IndexType::None;
            pd.cull = gfx::CullMode::None;
            pd.blend = gfx::BlendMode::Additive;
            pd.depthTest = false; pd.depthWrite = false;
            pd.label = "lightmap";
            pipe_ = dev.createPipeline(pd);
            gfx::BufferDesc bd; bd.usage = gfx::Usage::Dynamic; bd.size = kMaxLights * 6 * sizeof(MapVertex) * 2; bd.label = "lightmap";
            vb_ = dev.createBuffer(bd);
            vbCap_ = bd.size;
            const uint8_t zero[4] = {0, 0, 0, 0};
            gfx::TextureDesc td; td.width = td.height = 1; td.data = zero; td.label = "nolight";
            black_ = dev.createTexture(td);

            gfx::ShaderDesc hs;
            hs.glslVertex = lamp_draw::glow::kVertex; hs.glslFragment = lamp_draw::glow::kFragment; hs.msl = lamp_draw::glow::kMetal;
            hs.uniformSlots = 1; hs.label = "halo";
            haloShader_ = dev.createShader(hs);
            if (!haloShader_.valid()) return false;
            gfx::PipelineDesc hp;
            hp.shader = haloShader_;
            hp.attrs[0] = {0, gfx::VertexFormat::Float3, 0};
            hp.attrs[1] = {1, gfx::VertexFormat::Float2, 12};
            hp.attrs[2] = {2, gfx::VertexFormat::Float4, 20};
            hp.attrCount = 3; hp.stride = sizeof(HaloVertex);
            hp.indexType = gfx::IndexType::None;
            hp.cull = gfx::CullMode::None;
            hp.blend = gfx::BlendMode::Additive;
            hp.depthTest = true; hp.depthWrite = false;
            hp.label = "halo";
            haloPipe_ = dev.createPipeline(hp);
            gfx::BufferDesc hb; hb.usage = gfx::Usage::Dynamic; hb.size = 2048 * 6 * sizeof(HaloVertex); hb.label = "halos";
            haloVB_ = dev.createBuffer(hb);
            smallCap_ = hb.size;
            gfx::ShaderDesc ds = hs;
            ds.glslVertex = lamp_draw::contact::kVertex; ds.glslFragment = lamp_draw::contact::kFragment; ds.msl = lamp_draw::contact::kMetal; ds.label = "contact shadow";
            decalShader_ = dev.createShader(ds);
            if (!decalShader_.valid()) return false;
            gfx::PipelineDesc dp = hp;
            dp.shader = decalShader_;
            dp.blend = gfx::BlendMode::Alpha;
            dp.label = "contact shadow";
            decalPipe_ = dev.createPipeline(dp);
            gfx::ShaderDesc bs = hs;
            bs.glslVertex = lamp_draw::beam::kVertex; bs.glslFragment = lamp_draw::beam::kFragment; bs.msl = lamp_draw::beam::kMetal; bs.label = "light shaft";
            beamShader_ = dev.createShader(bs);
            if (!beamShader_.valid()) return false;
            gfx::PipelineDesc bp = hp;
            bp.shader = beamShader_;
            bp.label = "light shaft";
            beamPipe_ = dev.createPipeline(bp);
            gfx::BufferDesc bb = hb; bb.label = "light shafts";
            beamVB_ = dev.createBuffer(bb);
            gfx::BufferDesc db = hb; db.label = "contact shadows";
            decalVB_ = dev.createBuffer(db);
            setQuality(quality_);
            return pipe_.valid() && vb_.valid() && black_.valid() &&
                   haloShader_.valid() && haloPipe_.valid() && haloVB_.valid() &&
                   decalShader_.valid() && decalPipe_.valid() && decalVB_.valid() &&
                   beamShader_.valid() && beamPipe_.valid() && beamVB_.valid() &&
                   spotShadow_.valid() &&
                   (quality_ == LightQuality::Off ||
                    (map_.valid() && mapDepth_.valid()));
        }();
    } catch (...) {
        rollback();
        throw;
    }
    if(!initialized)rollback();
    return initialized;
}

bool LightSystem::setStaticPointLights(const std::vector<PointLight>& lights,float cellSize,const std::vector<StaticPointShadow>* shadows,const StaticDiffuseField* diffuse) {
    if(!dev_ || !dev_->supports(gfx::PixelFormat::RGBA32F))return false;
    StaticLightGrid grid;grid.build(lights,cellSize,shadows,diffuse);
    return setStaticLightGrid(grid);
}

bool LightSystem::setStaticRadiance(float3 points,float3 sun,float3 sky) {
    for(const float3 v:{points,sun,sky})if(!nemi_fdg_lamp_frame_good_scale(flat(v)))return false;
    pointScale_=points;sunScale_=sun;skyScale_=sky;return true;
}

bool LightSystem::updateStaticLightGrid(const StaticLightGrid& grid,const std::vector<uint32_t>& changedTexels) {
    if(changedTexels.empty())return true;
    if(!dev_||!staticGrid_.valid()||grid.texels.empty()||grid.size.w!=2048||grid.texels.size()%2048||
       grid.size.x!=gridSize_.x||grid.size.y!=gridSize_.y||grid.size.z!=gridSize_.z||grid.size.w!=gridSize_.w||
       grid.origin.x!=gridOrigin_.x||grid.origin.y!=gridOrigin_.y||grid.origin.z!=gridOrigin_.z||grid.origin.w!=gridOrigin_.w)
        return setStaticLightGrid(grid);
    constexpr int width=2048;
    const ThreadMemory memory;
    fl_arr_int runs{};
    if(nemi_fdg_lamp_frame_rows({const_cast<uint32_t*>(changedTexels.data()),int64_t(changedTexels.size())},int(grid.texels.size()),width,&runs))return false;
    for(int64_t i=0;i+1<runs.len;i+=2){
        gfx::TextureUploadDesc u;u.x=0;u.y=runs.ptr[i];u.width=width;u.height=runs.ptr[i+1];
        u.rowPitchBytes=width*int(sizeof(float4));u.data=grid.texels.data()+size_t(u.y)*width;
        if(!dev_->updateTextureRegion(staticGrid_,u))return setStaticLightGrid(grid);
    }
    return true;
}

bool LightSystem::setStaticLightGrid(const StaticLightGrid& grid) {
    if(!dev_ || !dev_->supports(gfx::PixelFormat::RGBA32F))return false;
    if(!grid.texels.empty()&&(grid.size.w!=2048||grid.texels.size()%2048||grid.texels.size()>4194304))return false;
    if(grid.texels.empty()) {
        retireTarget(staticGrid_);
        staticGrid_={};gridOrigin_={};gridSize_={};
        return true;
    }
    if(!staticGridShaders_) {
        std::fprintf(stderr,"Static lights: refused, shaders are built with NEMI_NO_LIGHT_GRID\n");
        return false;
    }
    gfx::TextureDesc td;
    td.width=int(grid.size.w);
    td.height=int(grid.texels.size()/size_t(td.width));
    td.format=gfx::PixelFormat::RGBA32F;
    td.filter=gfx::Filter::Nearest;
    td.data=grid.texels.data();
    td.label="static point light grid";
    auto replacement=dev_->createTexture(td);
    if(!replacement.valid())return false; // old atlas remains usable
    retireTarget(staticGrid_);
    staticGrid_=replacement;gridOrigin_=grid.origin;gridSize_=grid.size;
    std::fprintf(stderr,"Static lights: max %d per cell, %d x %d atlas\n",
                 grid.maxCellLights,td.width,td.height);
    return true;
}

void LightSystem::retireTarget(gfx::TextureHandle color,
                               gfx::TextureHandle depth) noexcept {
    if(!color.valid() && !depth.valid())return;
    if(targetRetirement_) {
        targetRetirement_->retire(color,depth);
        return;
    }
    // A standalone LightSystem has no shared GPU epoch to enqueue into.
    // Never delete a potentially in-flight target unless the backend proves
    // all prior submissions idle. Hosts must call this at a frame boundary;
    // a failed/unsupported barrier deliberately retains the native texture.
    try {
        if(!dev_ || !dev_->waitForResourceIdle()) {
            ++standaloneRetirementIdleFailures_;
            ++standaloneTargetOrphans_;
            return;
        }
        if(color.valid())dev_->destroyTexture(color);
        if(depth.valid())dev_->destroyTexture(depth);
    }catch(...) {
        // Never propagate cleanup exceptions; the remaining handle is
        // orphaned until its Device epoch is destroyed.
        ++standaloneTargetOrphans_;
    }
}

void LightSystem::createMap(int size) {
    if(size==mapSize_ && (size==0 || (map_.valid() && mapDepth_.valid())))
        return;
    gfx::TextureHandle next{}, nextDepth{};
    if(size>0) {
        gfx::TextureDesc td;
        td.width=td.height=size;
        td.renderTarget=true;
        td.filter=gfx::Filter::Linear;
        td.label="lightmap";
        next=dev_->createTexture(td);
        // Metal pipelines always declare a depth attachment.
        gfx::TextureDesc dd=td;
        dd.format=gfx::PixelFormat::Depth;
        dd.filter=gfx::Filter::Nearest;
        dd.label="lightmap depth";
        if(next.valid())nextDepth=dev_->createTexture(dd);
        if(!next.valid() || !nextDepth.valid()) {
            retireTarget(next,nextDepth);
            return; // retain last-good lightmap on failed replacement
        }
    }
    retireTarget(map_,mapDepth_);
    map_=next;mapDepth_=nextDepth;
    mapSize_=size;
    mapReady_=false;
}

size_t LightSystem::stream(gfx::BufferHandle buf, size_t& cursor, size_t capacity, const void* data, size_t bytes) {
    // Wrapping is safe as long as one frame uploads less than the capacity: by the time the ring
    // comes back to an offset, that frame's copy is no longer in flight. A single upload larger
    // than the ring starts at 0 and grows the buffer (updateBuffer reallocates; rare, at startup).
    cursor = (cursor + 15) & ~size_t(15);
    if (cursor + bytes > capacity) cursor = 0;
    const size_t at = cursor;
    dev_->updateBuffer(buf, data, bytes, at);
    cursor += bytes;
    return at;
}

void LightSystem::createSpotShadow(int size) {
    if(size==spotShadowSize_ && spotShadow_.valid())return;
    gfx::TextureDesc td;
    td.width=td.height=size;
    td.format=gfx::PixelFormat::Depth;
    td.renderTarget=true;td.compare=true;
    td.filter=gfx::Filter::Linear;
    td.label="spot shadow";
    auto replacement=dev_->createTexture(td);
    if(!replacement.valid())return; // preserve last-good shadow target
    retireTarget(spotShadow_);
    spotShadow_=replacement;spotShadowSize_=size;
}

void LightSystem::setQuality(LightQuality q) {
    quality_ = q;
    if (!dev_) return;
    // the light-map shader always declares the shadow sampler: keep a valid (tiny) depth texture
    createSpotShadow(q == LightQuality::High ? 512 : 16);
    // The map is low frequency (lights are soft blobs), so a small target is enough; linear
    // filtering hides the texels.
    createMap(q == LightQuality::Off ? 0 : q == LightQuality::Low ? 128 : 256);
}

void LightSystem::shutdown() {
    if (!dev_) return;
    // Renderer3D has already established a real device-idle barrier.
    // This must also work when init failed halfway through allocation.
    // Do not rely on mapSize_ matching the actual pair during rollback.
    retireTarget(map_,mapDepth_);
    map_=mapDepth_={};
    mapSize_=0;
    retireTarget(staticGrid_);
    staticGrid_={};
    retireTarget(spotShadow_);
    spotShadow_={};
    releaseNereidSecondaryReflection();
    retireTarget(reflColor_,reflDepth_);
    reflColor_=reflDepth_={};
    if(black_.valid())dev_->destroyTexture(black_);
    if(vb_.valid())dev_->destroyBuffer(vb_);
    if(haloVB_.valid())dev_->destroyBuffer(haloVB_);
    if(decalVB_.valid())dev_->destroyBuffer(decalVB_);
    if(beamVB_.valid())dev_->destroyBuffer(beamVB_);
    if(decalPipe_.valid())dev_->destroyPipeline(decalPipe_);
    if(beamPipe_.valid())dev_->destroyPipeline(beamPipe_);
    if(localVsmMapPipe_.valid())dev_->destroyPipeline(localVsmMapPipe_);
    if(localVsmMapShader_.valid())dev_->destroyShader(localVsmMapShader_);
    localVsmMapPipe_={};localVsmMapShader_={};localVsmMapAttempted_=false;clearLocalVsmLightMap();
    if(pipe_.valid())dev_->destroyPipeline(pipe_);
    if(haloPipe_.valid())dev_->destroyPipeline(haloPipe_);
    if(decalShader_.valid())dev_->destroyShader(decalShader_);
    if(beamShader_.valid())dev_->destroyShader(beamShader_);
    if(shader_.valid())dev_->destroyShader(shader_);
    if(haloShader_.valid())dev_->destroyShader(haloShader_);
    black_={};
    vb_=haloVB_=decalVB_=beamVB_={};
    decalPipe_=beamPipe_=pipe_=haloPipe_={};
    decalShader_=beamShader_=shader_=haloShader_={};
    vbCap_=smallCap_=0;
    vbCursor_=haloCursor_=beamCursor_=decalCursor_=0;
    spotShadowSize_=reflW_=reflH_=0;
    reflReady_=mapReady_=mapHasLights_=false;
    rasterSurfaceMapFence_=0;rasterSurfaceMapGrid_=false;
    dev_ = nullptr;
}

void LightSystem::begin(const Camera& cam, float aspect) {
    clearLocalVsmLightMap();
    rasterSurfaceMapFence_=0;rasterSurfaceMapGrid_=false;
    contacts_.clear();
    lights_.clear();
    haloOnly_.clear();
    shadowLight_ = -1;
    reflReady_ = false;
    nereidReflectionSuppression_=0.f;secondaryMix_=0.f;secondaryReady_=false;
    stats_.reflection=false;stats_.reflW=stats_.reflH=0;
    stats_.nereidDualReflection=stats_.nereidReflectionPromoted=false;
    stats_.nereidSecondaryW=stats_.nereidSecondaryH=0;stats_.nereidReflectionPairBytes=0;
    focus_ = cam.target;
    {
        const mat4 v = cam.view();   // rows 0/1 of the view matrix: camera right / up in world space
        camRight_ = {v.at(0, 0), v.at(0, 1), v.at(0, 2)};
        camUp_ = {v.at(1, 0), v.at(1, 1), v.at(1, 2)};
    }
    // the ground the camera sees (same idea as the shadow frustum fit)
    const float w = 1000.0f, h = w / std::max(aspect, 0.1f);
    const mat4 screen = cam.proj(w / h, false) * cam.view();
    const LampArea a = nemi_fdg_lamp_frame_area(value(screen), flat(cam.target), cam.distance, mapSize_);
    originX_ = a.x; originZ_ = a.z; extent_ = a.extent;
}

LightSystem::PreparedFrame LightSystem::capturePrepared() const {
    PreparedFrame frame;
    frame.lights=lights_;
    frame.contacts=contacts_;
    frame.nightGlow=nightGlow_;
    frame.unlitTint=unlitTint_;
    for(int i=0;i<4;++i)frame.cloud[i]=u_.cloud[i];
    frame.cloudStrength=u_.sky[0];
    frame.waterReflections=reflectOn_;
    return frame;
}

void LightSystem::swapPrepared(PreparedFrame& frame) noexcept {
    clearLocalVsmLightMap();
    lights_.swap(frame.lights);contacts_.swap(frame.contacts);
    using std::swap;
    swap(nightGlow_,frame.nightGlow);swap(unlitTint_,frame.unlitTint);
    for(int i=0;i<4;++i)swap(u_.cloud[i],frame.cloud[i]);
    swap(u_.sky[0],frame.cloudStrength);
    swap(reflectOn_,frame.waterReflections);
}

void LightSystem::replayPrepared(const PreparedFrame& frame) {
    // Called after beginScene(): never replay through a stale light-map or
    // touch the camera's projection/focus/halo basis.
    nightGlow_=frame.nightGlow;
    unlitTint_=frame.unlitTint;
    for(int i=0;i<4;++i)u_.cloud[i]=frame.cloud[i];
    u_.sky[0]=frame.cloudStrength;
    reflectOn_=frame.waterReflections;
    for(const auto& light:frame.lights)add(light);
    for(const auto& c:frame.contacts)
        addContactShadow(c.center,c.halfX,c.halfZ,c.strength,c.box,c.softness);
}

void LightSystem::add(const PointLight& l) {
    if (quality_ == LightQuality::Off || lights_.size() >= kMaxLights || l.radius <= 0.01f || l.intensity <= 0.0f) return;
    lights_.push_back(l);
}

void LightSystem::addHalo(float3 pos, float size, float3 color, float alpha) {
    if (quality_ == LightQuality::Off || size <= 0 || alpha <= 0 || haloOnly_.size() >= 4096) return;
    if (!std::isfinite(pos.x) || !std::isfinite(pos.y) || !std::isfinite(pos.z) || !std::isfinite(size) || !std::isfinite(alpha)) return;
    PointLight l; l.pos = pos; l.color = color; l.halo = size; l.haloAlpha = alpha;
    haloOnly_.push_back(l);
}

bool LightSystem::prepareSpotShadow() {
    shadowLight_ = -1;
    if (quality_ != LightQuality::High || !dev_ || !spotShadow_.valid() || spotShadowSize_ < 64) return false;
    shadowLight_ = nemi_fdg_lamp_frame_shadowed(lamps(lights_), flat(focus_), shadowKey_);
    if (shadowLight_ < 0) { shadowKey_ = 0; return false; }
    shadowKey_ = lights_[size_t(shadowLight_)].key;
    const ::mat4 view = nemi_fdg_lamp_frame_cone_view(lamps(lights_).ptr[shadowLight_], dev_->info().clipDepthZeroToOne);
    std::memcpy(spotVP_.m, &view, sizeof spotVP_.m);
    return true;
}

gfx::PassDesc LightSystem::spotShadowPass() const {
    gfx::PassDesc p;
    p.depthTarget = spotShadow_;
    p.clearColorEnabled = false;
    p.clearDepthEnabled = true;
    return p;
}

bool LightSystem::requestSpotShadowDepthReadback(gfx::Device::DepthReadFn callback) const {
    return dev_&&dev_->gpuHealthy()&&quality_==LightQuality::High&&
        shadowLight_>=0&&size_t(shadowLight_)<lights_.size()&&
        spotShadow_.valid()&&spotShadowSize_>=64&&
        dev_->readDepthTextureAsync(spotShadow_,std::move(callback));
}

bool LightSystem::ensureLocalVsmMapPipeline(){
    if(localVsmMapAttempted_)return localVsmMapPipe_.valid();
    localVsmMapAttempted_=true;
    const std::string ground=std::string("#define NEMI_HW_SHADOW 1\n")+lamp_draw::ground_pages::kFragment;
    gfx::ShaderDesc sd;
    sd.glslVertex=lamp_draw::ground_pages::kVertex;sd.glslFragment=ground.c_str();sd.msl=lamp_draw::ground_pages::kMetal;
    sd.uniformSlots=1;sd.textureSlots=3;sd.requireLinkedProgram=true;sd.label="legacy local VSM ground light map";
    localVsmMapShader_=dev_->createShader(sd);
    if(!localVsmMapShader_.valid())return false;
    gfx::PipelineDesc pd;
    pd.shader=localVsmMapShader_;
    pd.attrs[0]={0,gfx::VertexFormat::Float2,0};pd.attrs[1]={1,gfx::VertexFormat::Float2,8};
    for(int i=2;i<6;++i)pd.attrs[i]={uint32_t(i),gfx::VertexFormat::Float4,uint32_t(16+(i-2)*16)};
    pd.attrCount=6;pd.stride=sizeof(MapVertex);pd.indexType=gfx::IndexType::None;
    pd.cull=gfx::CullMode::None;pd.blend=gfx::BlendMode::Additive;
    pd.depthTest=pd.depthWrite=false;pd.label="legacy local VSM ground light map";
    localVsmMapPipe_=dev_->createPipeline(pd);return localVsmMapPipe_.valid();
}
bool LightSystem::localVsmGroundRequests(const LocalShadowProjectionSet& set,
        std::vector<LocalShadowRequest>& out)const{
    out.clear();
    return dev_&&quality_==LightQuality::High&&!staticPointLightsActive()&&map_.valid()&&
        legacyLocalShadowGroundRequests(lights_,set,originX_,originZ_,extent_,mapSize_,out);
}
bool LightSystem::buildLocalVsmSurfacePacket(const LocalVsmCasterPages& owner,LocalVsmSurfacePacket& out)const{
    out={};
    if(!dev_||!dev_->gpuHealthy()||quality_!=LightQuality::High||staticPointLightsActive()||
       dev_->maxFragmentTextureSlots()<=kLocalVsmSurfaceSpotSlot||
       dev_->maxUniformBytes()<sizeof(LocalVsmSurfaceUniforms)||!owner.stats().complete||
       !owner.stats().sampleBindingReady)return false;
    const auto fence=dev_->gpuSubmissionFence();
    return packLocalVsmSurfaceLights(lights_,owner.bindingForFrame(fence),owner.projections(),fence,
        shadowLight_,spotVP_,spotShadowSize_,dev_->info().clipDepthZeroToOne,dev_->info().renderTargetFlipY,
        spotShadow_,out);
}
bool LightSystem::acceptLocalVsmLightMap(const LocalVsmCasterPages& owner){
    clearLocalVsmLightMap();
    if(!dev_||!dev_->gpuHealthy()||quality_!=LightQuality::High||staticPointLightsActive()||
       !spotShadow_.valid()||dev_->maxFragmentTextureSlots()<3||dev_->maxUniformBytes()<sizeof(LocalVsmLightMapUniforms)||
       (dev_->info().backend!=gfx::Backend::Metal&&dev_->info().backend!=gfx::Backend::Vulkan)||
       !owner.stats().complete||!owner.stats().sampleBindingReady)return false;
    const auto fence=dev_->gpuSubmissionFence();
    const auto binding=owner.bindingForFrame(fence);
    const auto& set=owner.projections();
    if(!binding.valid()||!set.valid())return false;
    try{
        auto state=std::make_shared<LocalVsmLegacyLightMapState>();state->binding=binding;
        for(size_t i=0;i<lights_.size();++i){
            const auto& l=lights_[i];
            if(!l.key||!l.virtualShadowLifetime||!shadowModeWantsMap(l.shadowMode)||
               l.sourceRadius!=0||l.halfLength!=0)continue;
            if(std::count_if(lights_.begin(),lights_.end(),[&](const PointLight& other){return other.key==l.key;})!=1)continue;
            LocalShadowSampleUniforms u;
            if(!localShadowPackSampling(binding,set,l.key,l.virtualShadowLifetime,fence,u,ShadowSourceOwner::Legacy))continue;
            bool same=true;
            for(size_t layer=0;layer<set.frame.maps.size();++layer){
                const auto& id=set.frame.maps[layer];
                if(!id.valid()||id.owner!=ShadowSourceOwner::Legacy||id.light!=l.key||id.lifetime!=l.virtualShadowLifetime)continue;
                LocalShadowProjection expected;
                const float nearPlane=std::clamp(l.radius*.001f,.001f,.05f);
                const bool ok=l.spot()?localShadowSpotProjection(id,l.pos,l.dir,l.cosOuter,nearPlane,l.radius,expected):
                    localShadowPointProjection(id,l.pos,nearPlane,l.radius,expected);
                same&=ok&&localShadowSameProjection(expected,set.projections[layer]);
            }
            if(same)state->entries.push_back({i,l.key,l.virtualShadowLifetime,u});
        }
        if(state->entries.empty()||!ensureLocalVsmMapPipeline())return false;
        localVsmMap_=std::move(state);return true;
    }catch(...){return false;}
}
void LightSystem::pickPixelLights() {
    routes_.clear();
    if (localVsmMap_)
        for (size_t i = 0; i < lights_.size(); ++i) {
            const auto* entry = localVsmMap_->find(i, lights_[i]);
            routes_.push_back(entry ? int32_t(entry - localVsmMap_->entries.data()) : -1);
        }
    const bool high = quality_ == LightQuality::High;
    nemi_fdg_lamp_frame_detail(high ? lamps(lights_) : fl_arr_PointLamp{}, flat(focus_), shadowLight_, items(std::span(routes_)),
                               {keptKeys_, kMaxPixelLights}, rows(u_));
}

void LightSystem::renderMap() {
    const auto t0 = std::chrono::steady_clock::now();
    stats_ = LightStats{};
    stats_.mapSize = mapSize_;
    struct Done { LightSystem& s; std::chrono::steady_clock::time_point t0;
        ~Done() { s.stats_.mapMs = std::chrono::duration<float, std::milli>(std::chrono::steady_clock::now() - t0).count(); } } done{*this, t0};
    rasterSurfaceMapFence_=dev_?dev_->gpuSubmissionFence():0;
    rasterSurfaceMapGrid_=staticPointLightsActive();
    if(rasterSurfaceMapGrid_){mapReady_=false;u_.info[0]=0;return;}
    if(localVsmMap_&&(!dev_||localVsmMap_->binding.frameFence!=dev_->gpuSubmissionFence()||
       quality_!=LightQuality::High))clearLocalVsmLightMap();
    pickPixelLights();
    stats_.lights = int(lights_.size());
    stats_.perPixel = int(u_.info[0]);
    if (quality_ == LightQuality::Off || !map_.valid() || !pipe_.valid()) { mapReady_ = false; return; }
    // Low: refresh every other frame; the old map stays valid because it is world-aligned.
    // Only when the map already covers this view's area: two views a frame (editor) differ.
    const bool sameArea = nemi_fdg_lamp_frame_same({mapX_, mapZ_, mapExtent_}, {originX_, originZ_, extent_}, mapSize_);
    if (quality_ == LightQuality::Low && (++mapFrame_ & 1u) && mapReady_ && sameArea) return;
    if (verts_.size() < lights_.size() * 6) verts_.resize(lights_.size() * 6);
    drawn_.resize(routes_.size());
    const size_t squares = size_t(nemi_fdg_lamp_frame_squares(lamps(lights_), {originX_, originZ_, extent_}, shadowLight_, items(std::span(routes_)),
        {reinterpret_cast<vec4*>(verts_.data()), int64_t(verts_.size() * 5)}, items(std::span(drawn_))));
    mapReady_ = true;
    mapX_ = originX_; mapZ_ = originZ_; mapExtent_ = extent_;
    mapHasLights_ = squares > 0;
    stats_.mapQuads = int(squares);
    stats_.mapDrawn = mapHasLights_;
    if (!mapHasLights_) return; // nothing in the map: no pass, the shaders skip the fetch
    gfx::PassDesc p;
    p.colorTarget = map_;
    p.depthTarget = mapDepth_;
    p.clearColor[0] = p.clearColor[1] = p.clearColor[2] = p.clearColor[3] = 0.0f;
    p.clearColorEnabled = true;
    p.clearDepthEnabled = true;
    dev_->beginPass(p);
    dev_->setViewport({0, 0, mapSize_, mapSize_});
    LocalVsmLightMapUniforms mu{};
    std::memcpy(mu.spotVP,spotVP_.m,sizeof mu.spotVP);
    const bool z01=dev_->info().clipDepthZeroToOne;
    mu.spotInfo[0]=z01?1.f:.5f;mu.spotInfo[1]=z01?0.f:.5f;
    mu.spotInfo[2]=dev_->info().renderTargetFlipY?1.f:0.f;
    mu.spotInfo[3]=1.f/float(std::max(spotShadowSize_,1));
    const auto base=stream(vb_,vbCursor_,vbCap_,verts_.data(),squares*6*sizeof(MapVertex));
    auto ordinary=[&](size_t first,size_t count){
        dev_->setPipeline(pipe_);
        dev_->setUniforms(0,&mu,80);dev_->setTexture(0,spotShadow_);
        dev_->setVertexBuffer(vb_,base+first*6*sizeof(MapVertex));
        dev_->draw(uint32_t(count*6));
    };
    if(!localVsmMap_||
       !dev_->setPipelineChecked(localVsmMapPipe_)){
        if(localVsmMap_){clearLocalVsmLightMap();pickPixelLights();stats_.perPixel=int(u_.info[0]);}
        ordinary(0,squares);
    }else{
        // One splat per source, in original order. Only selected shadow
        // maps add a draw; all other consecutive splats remain batched.
        size_t first=0;
        while(first<squares){
            if(drawn_[first]<0){
                size_t end=first+1;while(end<squares&&drawn_[end]<0)++end;
                ordinary(first,end-first);first=end;continue;
            }
            if(dev_->setPipelineChecked(localVsmMapPipe_)){
                mu.local=localVsmMap_->entries[size_t(drawn_[first])].uniforms;
                dev_->setUniforms(0,&mu,sizeof mu);
                dev_->setTexture(0,spotShadow_);
                dev_->setTexture(1,localVsmMap_->binding.atlas);
                dev_->setTexture(2,localVsmMap_->binding.table);
                dev_->setVertexBuffer(vb_,base+first*6*sizeof(MapVertex));
                dev_->draw(6);
                ++stats_.localVsmMapDraws;++stats_.localVsmMapLights;
            }else ordinary(first,1);
            ++first;
        }
    }
    dev_->endPass();
}

void LightSystem::setClouds(float coverage, float strength, float scale, float offsetX, float offsetZ) {
    nemi_fdg_lamp_frame_clouds(rows(u_), coverage, strength, scale, offsetX, offsetZ);
}

bool LightSystem::beginReflection(int viewW, int viewH, float3 clear,int divisor) {
    reflReady_=false;
    if (!reflectionsWanted() || viewW <= 0 || viewH <= 0) return false;
    divisor=std::clamp(divisor,2,4);
    const int w = std::max(viewW / divisor, 16), h = std::max(viewH / divisor, 16);
    if(w!=reflW_ || h!=reflH_ || !reflColor_.valid() ||
       !reflDepth_.valid() || reflectionLinear_!=linearScene_) {
        gfx::TextureDesc td;
        td.width=w;td.height=h;td.renderTarget=true;
        td.filter=gfx::Filter::Linear;
        td.label="water reflection";
        td.format=linearScene_?gfx::PixelFormat::RGBA16F:gfx::PixelFormat::RGBA8;
        auto replacement=dev_->createTexture(td);
        gfx::TextureDesc dd=td;
        dd.format=gfx::PixelFormat::Depth;
        dd.filter=gfx::Filter::Nearest;
        dd.label="water reflection depth";
        auto replacementDepth=replacement.valid()?dev_->createTexture(dd):gfx::TextureHandle{};
        if(!replacement.valid() || !replacementDepth.valid()) {
            retireTarget(replacement,replacementDepth);
            return false;
        }
        retireTarget(reflColor_,reflDepth_);
        reflColor_=replacement;reflDepth_=replacementDepth;
        reflW_=w;reflH_=h;reflectionLinear_=linearScene_;
    }
    if (!reflColor_.valid() || !reflDepth_.valid()) return false;
    viewW_ = float(viewW); viewH_ = float(viewH);
    gfx::PassDesc p;
    p.colorTarget = reflColor_;
    p.depthTarget = reflDepth_;
    if (linearScene_) {
        const vec3 c = nemi_fdg_lamp_frame_as_light(flat(clear));
        clear = {c.x, c.y, c.z};
    }
    p.clearColor[0] = clear.x; p.clearColor[1] = clear.y; p.clearColor[2] = clear.z; p.clearColor[3] = 1;
    dev_->beginPass(p);
    dev_->setViewport({0, 0, w, h});
    return true;
}

void LightSystem::swapReflectionTargets(){
    using std::swap;
    swap(reflColor_,secondaryReflColor_);swap(reflDepth_,secondaryReflDepth_);
    swap(reflW_,secondaryReflW_);swap(reflH_,secondaryReflH_);
    swap(reflectionLinear_,secondaryLinear_);
}
void LightSystem::releaseNereidSecondaryReflection(){
    retireTarget(secondaryReflColor_,secondaryReflDepth_);
    secondaryReflColor_=secondaryReflDepth_={};
    secondaryReflW_=secondaryReflH_=0;secondaryReady_=false;secondaryMix_=0.f;
    stats_.nereidDualReflection=false;stats_.nereidReflectionPairBytes=0;
    stats_.nereidSecondaryW=stats_.nereidSecondaryH=0;
}
void LightSystem::orientNereidReflectionPair(int w,int h,int primary,int secondary){
    if(primary<2||primary>4||secondary<2||secondary>4||primary==secondary||w<=0||h<=0)return;
    // At fade midpoint exchange existing allocations rather than reallocating.
    if(secondaryReflColor_.valid()&&secondaryReflDepth_.valid()&&secondaryLinear_==linearScene_&&
       secondaryReflW_==std::max(w/primary,16)&&secondaryReflH_==std::max(h/primary,16)&&
       reflW_==std::max(w/secondary,16)&&reflH_==std::max(h/secondary,16)&&reflectionLinear_==linearScene_)
        swapReflectionTargets();
}
bool LightSystem::beginNereidSecondaryReflection(int w,int h,float3 clear,int divisor){
    secondaryReady_=false;reflReady_=false;
    swapReflectionTargets();
    if(beginReflection(w,h,clear,divisor))return true;
    swapReflectionTargets();return false;
}
void LightSystem::endNereidSecondaryReflection(){
    dev_->endPass();
    secondaryReady_=dev_->gpuHealthy();
    swapReflectionTargets();
    reflReady_=false;
}
bool LightSystem::promoteNereidSecondaryReflection(){
    if(!dev_||!dev_->gpuHealthy()||!secondaryReady_||
       !secondaryReflColor_.valid()||!secondaryReflDepth_.valid())return false;
    // The alternate was rendered during THIS view. A primary allocation
    // failure must not discard that valid current-camera reflection.
    swapReflectionTargets();
    reflReady_=true;secondaryReady_=false;
    stats_.reflection=true;stats_.reflW=reflW_;stats_.reflH=reflH_;
    stats_.nereidReflectionPromoted=true;
    return true;
}
void LightSystem::activateNereidDualReflection(float weight,uint64_t bytes){
    if(!reflReady_||!secondaryReady_||!dev_->gpuHealthy())return;
    secondaryMix_=std::clamp(weight,0.f,1.f);
    nereidReflectionSuppression_=0.f;
    stats_.nereidDualReflection=true;stats_.nereidReflectionPairBytes=bytes;
    stats_.nereidSecondaryW=secondaryReflW_;stats_.nereidSecondaryH=secondaryReflH_;
}
void LightSystem::bindNereidSecondaryReflection(int slot){
    if(dev_)dev_->setTexture(slot,nereidDualReflectionReady()?secondaryReflColor_:black_);
}
void LightSystem::setNereidReflectionWeight(float weight){
    nereidReflectionSuppression_=std::isfinite(weight)?1.f-std::clamp(weight,0.f,1.f):0.f;
}
void LightSystem::endReflection() {
    dev_->endPass();
    reflReady_ = dev_->gpuHealthy();
    stats_.reflection = reflReady_; stats_.reflW = reflReady_?reflW_:0; stats_.reflH = reflReady_?reflH_:0;
}

bool LightSystem::requestPlanarReflectionColorReadback(
    gfx::Device::ColorReadFn callback) const {
    return dev_ && reflReady_ && reflColor_.valid() &&
           !reflectionLinear_ && reflW_ > 0 && reflH_ > 0 &&
           dev_->readColorTextureAsync(reflColor_, std::move(callback));
}

gfx::TextureHandle LightSystem::prepareUniforms() {
    const bool useMap = mapReady_ && mapHasLights_ && quality_ != LightQuality::Off;
    const bool grid=staticPointLightsActive();
    const vec4 zero{};
    // the reflection is sampled by gl_FragCoord of the main view (its size, not the half-res target)
    nemi_fdg_lamp_frame_block(rows(u_), {.grid_from = grid ? vec4{gridOrigin_.x, gridOrigin_.y, gridOrigin_.z, gridOrigin_.w} : zero,
        .grid_size = grid ? vec4{gridSize_.x, gridSize_.y, gridSize_.z, gridSize_.w} : zero, .area = {mapX_, mapZ_, mapExtent_}, .night = nightGlow_,
        .view_w = viewW_, .view_h = viewH_, .tint = flat(unlitTint_), .points = flat(pointScale_), .sun = flat(sunScale_), .sky = flat(skyScale_),
        .quality = int(quality_), .indirect = int(indirectQuality_), .calm = nereidReflectionSuppression_,
        .mix = nereidDualReflectionReady() ? secondaryMix_ : 0.f, .mapped = useMap, .flipped = dev_->info().renderTargetFlipY, .mirrored = reflReady_});
    return grid ? staticGrid_ : useMap ? map_ : black_;
}

void LightSystem::bind(int uniformSlot, int textureSlot, int reflectionSlot, bool mapReflections) {
    if (!dev_) return;
    const gfx::TextureHandle texture = prepareUniforms();
    if (!mapReflections) u_.env[0] = 0.0f;
    dev_->setUniforms(uniformSlot, &u_, sizeof u_);
    dev_->setTexture(textureSlot, texture);
    if (reflectionSlot >= 0) dev_->setTexture(reflectionSlot, reflReady_ ? reflColor_ : black_);
}

void LightSystem::refreshRasterSurfaceMapIfNeeded(){
    if(dev_&&rasterSurfaceMapFence_&&rasterSurfaceMapFence_==dev_->gpuSubmissionFence()&&
       rasterSurfaceMapGrid_&&!staticPointLightsActive())renderMap();
}
bool LightSystem::rasterSurfaceSnapshot(gfx::Device& d,LightUniforms& uniforms,gfx::TextureHandle& texture){
    texture={};
    if(dev_!=&d||!rasterSurfaceLightingAvailable()||!d.gpuHealthy()||
       !rasterSurfaceMapFence_||rasterSurfaceMapFence_!=d.gpuSubmissionFence()||
       (rasterSurfaceMapGrid_&&!staticPointLightsActive()))return false;
    texture=prepareUniforms();uniforms=u_;
    uniforms.sky[1]=0.f;uniforms.env[0]=0.f;
    return texture.valid();
}

bool LightSystem::rayTracingSnapshot(LightUniforms& uniforms, gfx::TextureHandle& texture) {
    if (!dev_) return false;
    texture = prepareUniforms();
    uniforms = u_;
    uniforms.sky[1] = 0.0f;
    uniforms.env[0] = 0.0f;   // the hit is shaded by rays: no light-map reflection estimate there either   // no planar water reflection lookup at a ray hit (screen-space texture)
    return texture.valid();
}

void LightSystem::addContactShadow(float3 c, float hx, float hz, float strength, bool box, float softness) {
    if (!contact_ || strength <= 0 || contacts_.size() >= kMaxLights) return;
    contacts_.push_back({c,hx,hz,strength,softness,box});
}

void LightSystem::drawHalos(const mat4& viewProj, bool decals) {
    const auto draw = [&](gfx::PipelineHandle pipe, gfx::BufferHandle buffer, size_t& cursor, size_t squares) {
        if (!squares || !pipe.valid()) return;
        dev_->setPipeline(pipe);
        dev_->setUniforms(0, viewProj.m, sizeof viewProj.m);
        dev_->setVertexBuffer(buffer, stream(buffer, cursor, smallCap_, glows_.data(), squares * 6 * sizeof(HaloVertex)));
        dev_->draw(uint32_t(squares * 6));
    };
    if (dev_ && decals && !contacts_.empty()) {
        nemi_fdg_lamp_frame_dark_spots({reinterpret_cast<DarkSpot*>(contacts_.data()), int64_t(contacts_.size())}, room(glows_, contacts_.size()));
        draw(decalPipe_, decalVB_, decalCursor_, contacts_.size());
    }
    if (!dev_ || quality_ == LightQuality::Off || !haloPipe_.valid()) return;
    const vec3 right = flat(camRight_), up = flat(camUp_);
    const size_t beams = size_t(nemi_fdg_lamp_frame_beams(lamps(lights_), right, up, room(glows_, lights_.size())));
    draw(beamPipe_, beamVB_, beamCursor_, beams);
    const fl_arr_GlowCorner out = room(glows_, lights_.size() + haloOnly_.size());
    const int halos = nemi_fdg_lamp_frame_glows(lamps(haloOnly_), right, up, out, nemi_fdg_lamp_frame_glows(lamps(lights_), right, up, out, 0));
    if (decals) { stats_.beams = int(beams); stats_.halos = halos; stats_.decals = int(contacts_.size()); }
    draw(haloPipe_, haloVB_, haloCursor_, size_t(halos));
}

} // namespace nemi::render
