#include "Lights.h"
#include "../gfx/GpuTier.h"
#include "shaders/generated/lamp_draw.h"
#include "VirtualShadowLightMapShader.h"
#include "VirtualShadowSurfaceLights.h"
#include "VirtualShadowLegacyGroundDemand.h"
#include "VirtualShadowLocalCasterPages.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <array>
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
// Places in own_, see lamp_draw.fdg.
constexpr size_t kGroundCorners = 2, kGlowCorners = 5, kDarkCorners = 8, kBeamCorners = 11, kPagesPipe = 13, kBlack = 14, kMap = 15, kMapDepth = 16,
                 kCone = 17, kMirror = 18, kMirrorDepth = 19, kSecond = 20, kSecondDepth = 21, kGrid = 22;
fl_arr_u32 row(std::array<uint32_t, 27>& own) { return {own.data(), int64_t(own.size())}; }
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
    for (const size_t i : {kMap, kMapDepth, kBlack, kCone, kMirror, kMirrorDepth, kSecond, kSecondDepth, kGrid}) counter.texture({own_[i]});
    for (const size_t i : {kGroundCorners, kGlowCorners, kBeamCorners, kDarkCorners}) counter.buffer({own_[i]});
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
            using namespace lamp_draw;
            // The map of the spot compares while it is read (createTexture with `compare`); Metal reads and compares it itself.
            const std::string fragment = std::string("#define NEMI_HW_SHADOW 1\n") + ground::kFragment;
            const std::array<fl_str, 12> texts{given(ground::kVertex), given(fragment), given(ground::kMetal), given(glow::kVertex), given(glow::kFragment), given(glow::kMetal),
                                               given(contact::kVertex), given(contact::kFragment), given(contact::kMetal), given(beam::kVertex), given(beam::kFragment), given(beam::kMetal)};
            {
                gfx::DeviceDoor door(dev);
                const ThreadMemory memory;
                if (!nemi_fdg_lamps_make(door.door(), row(own_), items(std::span(texts)))) return false;
            }
            setQuality(quality_);
            return nemi_fdg_lamps_whole(row(own_), quality_ != LightQuality::Off);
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

bool LightSystem::updateStaticLightGrid(const StaticLightGrid& next,const std::vector<uint32_t>& changedTexels) {
    if(changedTexels.empty())return true;
    if(!dev_||!grid().valid()||next.texels.empty()||next.size.w!=2048||next.texels.size()%2048||
       next.size.x!=gridSize_.x||next.size.y!=gridSize_.y||next.size.z!=gridSize_.z||next.size.w!=gridSize_.w||
       next.origin.x!=gridOrigin_.x||next.origin.y!=gridOrigin_.y||next.origin.z!=gridOrigin_.z||next.origin.w!=gridOrigin_.w)
        return setStaticLightGrid(next);
    int answer;
    {
        gfx::DeviceDoor door(*dev_);
        const ThreadMemory memory;
        answer=nemi_fdg_lamps_change(door.door(),row(own_),{const_cast<uint32_t*>(changedTexels.data()),int64_t(changedTexels.size())},
                                     const_cast<float4*>(next.texels.data()),int(next.texels.size()/2048));
    }
    return answer==2?setStaticLightGrid(next):answer==1;   // 2: the device does not take rows
}

bool LightSystem::setStaticLightGrid(const StaticLightGrid& next) {
    if(!dev_ || !dev_->supports(gfx::PixelFormat::RGBA32F))return false;
    if(!next.texels.empty()&&(next.size.w!=2048||next.texels.size()%2048||next.texels.size()>4194304))return false;
    if(next.texels.empty()) {
        retireTarget(grid());
        own_[kGrid]=0;gridOrigin_={};gridSize_={};
        return true;
    }
    if(!staticGridShaders_) {
        std::fprintf(stderr,"Static lights: refused, shaders are built with NEMI_NO_LIGHT_GRID\n");
        return false;
    }
    const int rows=int(next.texels.size()/2048);
    {
        gfx::DeviceDoor door(*dev_);
        const ThreadMemory memory;
        if(!renew(nemi_fdg_lamps_grid(door.door(),row(own_),const_cast<float4*>(next.texels.data()),rows)))return false; // old atlas remains usable
    }
    gridOrigin_=next.origin;gridSize_=next.size;
    std::fprintf(stderr,"Static lights: max %d per cell, %d x %d atlas\n",
                 next.maxCellLights,2048,rows);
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

bool LightSystem::renew(LampOld old) {
    retireTarget({uint32_t(old.color)}, {uint32_t(old.depth)});
    return old.done;
}
void LightSystem::takeAway(int at) { renew(nemi_fdg_lamps_take(row(own_), at)); }

void LightSystem::setQuality(LightQuality q) {
    quality_ = q;
    if (!dev_) return;
    // the light-map shader always declares the shadow sampler: keep a valid (tiny) depth texture
    const int cone = q == LightQuality::High ? 512 : 16;
    // The map is low frequency (lights are soft blobs), so a small target is enough; linear
    // filtering hides the texels.
    const int size = q == LightQuality::Off ? 0 : q == LightQuality::Low ? 128 : 256;
    gfx::DeviceDoor door(*dev_);
    const ThreadMemory memory;
    // What cannot be made leaves the old textures where they are.
    if ((cone != spotShadowSize_ || !own_[kCone]) && renew(nemi_fdg_lamps_cone(door.door(), row(own_), cone))) spotShadowSize_ = cone;
    if (size == mapSize_ && (size == 0 || (own_[kMap] && own_[kMapDepth]))) return;
    if (size == 0) takeAway(kMap);
    else if (!renew(nemi_fdg_lamps_replace(door.door(), row(own_), kMap, size, size, false, given("lightmap"), given("lightmap depth")))) return;
    mapSize_ = size;
    mapReady_ = false;
}

void LightSystem::shutdown() {
    if (!dev_) return;
    // Renderer3D has already established a real device-idle barrier.
    // This must also work when init failed halfway through allocation.
    // Do not rely on mapSize_ matching the actual pair during rollback.
    takeAway(kMap);
    mapSize_=0;
    retireTarget(grid());
    own_[kGrid]=0;
    retireTarget(spotShadow());
    own_[kCone]=0;
    releaseNereidSecondaryReflection();
    takeAway(kMirror);
    localVsmMapAttempted_=false;clearLocalVsmLightMap();
    {
        gfx::DeviceDoor door(*dev_);
        const ThreadMemory memory;
        nemi_fdg_lamps_drop(door.door(),row(own_));
    }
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
    if (quality_ != LightQuality::High || !dev_ || !spotShadow().valid() || spotShadowSize_ < 64) return false;
    shadowLight_ = nemi_fdg_lamp_frame_shadowed(lamps(lights_), flat(focus_), shadowKey_);
    if (shadowLight_ < 0) { shadowKey_ = 0; return false; }
    shadowKey_ = lights_[size_t(shadowLight_)].key;
    const ::mat4 view = nemi_fdg_lamp_frame_cone_view(lamps(lights_).ptr[shadowLight_], dev_->info().clipDepthZeroToOne);
    std::memcpy(spotVP_.m, &view, sizeof spotVP_.m);
    return true;
}

gfx::PassDesc LightSystem::spotShadowPass() const {
    gfx::PassDesc p;
    p.depthTarget = spotShadow();
    p.clearColorEnabled = false;
    p.clearDepthEnabled = true;
    return p;
}

bool LightSystem::requestSpotShadowDepthReadback(gfx::Device::DepthReadFn callback) const {
    return dev_&&dev_->gpuHealthy()&&quality_==LightQuality::High&&
        shadowLight_>=0&&size_t(shadowLight_)<lights_.size()&&
        spotShadow().valid()&&spotShadowSize_>=64&&
        dev_->readDepthTextureAsync(spotShadow(),std::move(callback));
}

bool LightSystem::ensureLocalVsmMapPipeline(){
    if(localVsmMapAttempted_)return own_[kPagesPipe]!=0;
    localVsmMapAttempted_=true;
    const std::string fragment=std::string("#define NEMI_HW_SHADOW 1\n")+lamp_draw::ground_pages::kFragment;
    const std::array<fl_str,3> texts{given(lamp_draw::ground_pages::kVertex),given(fragment),given(lamp_draw::ground_pages::kMetal)};
    gfx::DeviceDoor door(*dev_);
    const ThreadMemory memory;
    return nemi_fdg_lamps_pages(door.door(),row(own_),items(std::span(texts)));
}
bool LightSystem::localVsmGroundRequests(const LocalShadowProjectionSet& set,
        std::vector<LocalShadowRequest>& out)const{
    out.clear();
    return dev_&&quality_==LightQuality::High&&!staticPointLightsActive()&&own_[kMap]!=0&&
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
        spotShadow(),out);
}
bool LightSystem::acceptLocalVsmLightMap(const LocalVsmCasterPages& owner){
    clearLocalVsmLightMap();
    if(!dev_||!dev_->gpuHealthy()||quality_!=LightQuality::High||staticPointLightsActive()||
       !spotShadow().valid()||dev_->maxFragmentTextureSlots()<3||dev_->maxUniformBytes()<sizeof(LocalVsmLightMapUniforms)||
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
    if (quality_ == LightQuality::Off || !own_[kMap] || !own_[1]) { mapReady_ = false; return; }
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
    GroundSheet about{};
    std::memcpy(&about.view, spotVP_.m, sizeof about.view);
    about.size = mapSize_;
    about.cone_size = spotShadowSize_;
    fl_arr_f32 pages{};
    if (localVsmMap_) {
        using Entry = LocalVsmLegacyLightMapState::Entry;
        static_assert(sizeof(Entry) == 112 * 4 && offsetof(Entry, uniforms) == 8 * 4 && sizeof(LocalVsmLightMapUniforms) == 124 * 4);
        about.atlas = int(localVsmMap_->binding.atlas.id);
        about.table = int(localVsmMap_->binding.table.id);
        pages = {reinterpret_cast<float*>(localVsmMap_->entries.data()), int64_t(localVsmMap_->entries.size() * 112)};
    }
    int paged;
    {
        gfx::DeviceDoor door(*dev_);
        const ThreadMemory memory;
        paged = nemi_fdg_lamps_map(door.door(), row(own_), about, verts_.data(), int(squares), items(std::span(drawn_)), pages);
    }
    if (paged < 0) {   // the card cannot: these lamps are as all others
        clearLocalVsmLightMap();
        pickPixelLights();
        stats_.perPixel = int(u_.info[0]);
    } else stats_.localVsmMapDraws = stats_.localVsmMapLights = paged;
}

void LightSystem::setClouds(float coverage, float strength, float scale, float offsetX, float offsetZ) {
    nemi_fdg_lamp_frame_clouds(rows(u_), coverage, strength, scale, offsetX, offsetZ);
}

bool LightSystem::beginReflection(int viewW, int viewH, float3 clear,int divisor) {
    reflReady_=false;
    if (!reflectionsWanted() || viewW <= 0 || viewH <= 0) return false;
    divisor=std::clamp(divisor,2,4);
    const int w = std::max(viewW / divisor, 16), h = std::max(viewH / divisor, 16);
    gfx::DeviceDoor door(*dev_);
    const ThreadMemory memory;
    if(w!=reflW_ || h!=reflH_ || !own_[kMirror] ||
       !own_[kMirrorDepth] || reflectionLinear_!=linearScene_) {
        if(!renew(nemi_fdg_lamps_replace(door.door(),row(own_),kMirror,w,h,linearScene_,given("water reflection"),given("water reflection depth"))))return false;
        reflW_=w;reflH_=h;reflectionLinear_=linearScene_;
    }
    viewW_ = float(viewW); viewH_ = float(viewH);
    nemi_fdg_lamps_begin_mirror(door.door(), row(own_), w, h, linearScene_ ? nemi_fdg_lamp_frame_as_light(flat(clear)) : flat(clear));
    return true;
}

void LightSystem::swapReflectionTargets(){
    using std::swap;
    nemi_fdg_lamps_swap_mirrors(row(own_));
    swap(reflW_,secondaryReflW_);swap(reflH_,secondaryReflH_);
    swap(reflectionLinear_,secondaryLinear_);
}
void LightSystem::releaseNereidSecondaryReflection(){
    takeAway(kSecond);
    secondaryReflW_=secondaryReflH_=0;secondaryReady_=false;secondaryMix_=0.f;
    stats_.nereidDualReflection=false;stats_.nereidReflectionPairBytes=0;
    stats_.nereidSecondaryW=stats_.nereidSecondaryH=0;
}
void LightSystem::orientNereidReflectionPair(int w,int h,int primary,int secondary){
    if(primary<2||primary>4||secondary<2||secondary>4||primary==secondary||w<=0||h<=0)return;
    // At fade midpoint exchange existing allocations rather than reallocating.
    if(own_[kSecond]&&own_[kSecondDepth]&&secondaryLinear_==linearScene_&&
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
       !own_[kSecond]||!own_[kSecondDepth])return false;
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
    if(dev_)dev_->setTexture(slot,nereidDualReflectionReady()?gfx::TextureHandle{own_[kSecond]}:black());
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
    return dev_ && reflReady_ && mirror().valid() &&
           !reflectionLinear_ && reflW_ > 0 && reflH_ > 0 &&
           dev_->readColorTextureAsync(mirror(), std::move(callback));
}

gfx::TextureHandle LightSystem::prepareUniforms() {
    const bool useMap = mapReady_ && mapHasLights_ && quality_ != LightQuality::Off;
    const bool baked=staticPointLightsActive();
    const vec4 zero{};
    // the reflection is sampled by gl_FragCoord of the main view (its size, not the half-res target)
    nemi_fdg_lamp_frame_block(rows(u_), {.grid_from = baked ? vec4{gridOrigin_.x, gridOrigin_.y, gridOrigin_.z, gridOrigin_.w} : zero,
        .grid_size = baked ? vec4{gridSize_.x, gridSize_.y, gridSize_.z, gridSize_.w} : zero, .area = {mapX_, mapZ_, mapExtent_}, .night = nightGlow_,
        .view_w = viewW_, .view_h = viewH_, .tint = flat(unlitTint_), .points = flat(pointScale_), .sun = flat(sunScale_), .sky = flat(skyScale_),
        .quality = int(quality_), .indirect = int(indirectQuality_), .calm = nereidReflectionSuppression_,
        .mix = nereidDualReflectionReady() ? secondaryMix_ : 0.f, .mapped = useMap, .flipped = dev_->info().renderTargetFlipY, .mirrored = reflReady_});
    return baked ? grid() : useMap ? gfx::TextureHandle{own_[kMap]} : black();
}

void LightSystem::bind(int uniformSlot, int textureSlot, int reflectionSlot, bool mapReflections) {
    if (!dev_) return;
    const gfx::TextureHandle texture = prepareUniforms();
    if (!mapReflections) u_.env[0] = 0.0f;
    gfx::DeviceDoor door(*dev_);
    const ThreadMemory memory;
    nemi_fdg_lamps_bind(door.door(), row(own_), {reinterpret_cast<float*>(&u_), int64_t(sizeof u_ / 4)}, uniformSlot, int(texture.id), textureSlot, reflectionSlot, reflReady_);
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
    if (!dev_) return;
    gfx::DeviceDoor door(*dev_);
    const ThreadMemory memory;
    const fl_arr_f32 view{const_cast<float*>(viewProj.m), 16};
    if (decals && !contacts_.empty()) {
        const fl_arr_GlowCorner out = room(glows_, contacts_.size());
        nemi_fdg_lamps_dark_spots(door.door(), row(own_), {reinterpret_cast<DarkSpot*>(contacts_.data()), int64_t(contacts_.size())}, view, out, glows_.data());
    }
    if (quality_ == LightQuality::Off || !own_[4]) return;
    const fl_arr_GlowCorner out = room(glows_, lights_.size() + haloOnly_.size());
    const LampGlows drawn = nemi_fdg_lamps_glows(door.door(), row(own_), lamps(lights_), lamps(haloOnly_), flat(camRight_), flat(camUp_), view, out, glows_.data());
    if (decals) { stats_.beams = drawn.beams; stats_.halos = drawn.glows; stats_.decals = int(contacts_.size()); }
}

} // namespace nemi::render
