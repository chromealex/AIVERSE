#include "PrismaScreenLighting.h"
#include "shaders/generated/prisma_light.h"
#include <algorithm>
#include <cmath>

namespace nemi::render {
namespace {
struct Uniforms { mat4 invVP, prevVP; float4 eye, prevEye, px, params, jitter; mat4 lightVP; float4 sun, sunColor, volume, ambient; };
}
bool PrismaScreenLighting::init(gfx::Device& d, Prisma& post) {
    dev_=&d;post_=&post;
    const float tri[]={-1,-1,3,-1,-1,3};gfx::BufferDesc vb;vb.data=tri;vb.size=sizeof tri;vb.label="screen lighting";
    triangle_=d.createBuffer(vb);
    struct Program { const char *vertex,*fragment,*metal; int textures; };
#define NEMI_PRISMA_LIGHT(name,textures) {prisma_light::name::kVertex,prisma_light::name::kFragment,prisma_light::name::kMetal,textures}
    const Program programs[]={NEMI_PRISMA_LIGHT(bounce,2),NEMI_PRISMA_LIGHT(temporal,3),NEMI_PRISMA_LIGHT(history_copy,1),NEMI_PRISMA_LIGHT(scatter,4),NEMI_PRISMA_LIGHT(picture_copy,1)};
#undef NEMI_PRISMA_LIGHT
    for(int i=0;i<5;++i) {
        gfx::ShaderDesc desc;desc.uniformSlots=1;desc.textureSlots=programs[i].textures;desc.label="screen lighting";
        desc.glslVertex=programs[i].vertex;desc.glslFragment=programs[i].fragment;desc.msl=programs[i].metal;
        shaders_[i]=d.createShader(desc);
        if(!shaders_[i].valid()){error_=d.lastError();return false;}
        gfx::PipelineDesc p;p.shader=shaders_[i];p.attrs[0]={0,gfx::VertexFormat::Float2,0};p.attrCount=1;p.stride=8;
        p.indexType=gfx::IndexType::None;p.cull=gfx::CullMode::None;p.depthTest=p.depthWrite=false;p.label="screen lighting";
        pipes_[i]=d.createPipeline(p);
        if(!pipes_[i].valid()){error_=d.lastError();return false;}
    }
    return triangle_.valid();
}
void PrismaScreenLighting::queueTarget(gfx::TextureHandle& target) {
    if (!target.valid()) return;
    // Retire using the backend's actual submission token, never a CPU
    // frame number. If the backend has no token, quarantine until idle.
    const uint64_t fence = dev_ ? dev_->gpuSubmissionFence() : 0;
    if (fence) retiredTargets_.retire(target, fence);
    else unfencedTargets_.push_back(target);
    target = {};
}
void PrismaScreenLighting::releaseTargets() {
    for (auto* t : {&bounce_,&scatter_,&history_[0],&history_[1],&depth_})
        queueTarget(*t);
    // Only clear this adapter's resources/state. The underlying Prisma
    // scene/history belongs to Prisma and is never retired here.
    w_=h_=0;current_=0;reset();
}
size_t PrismaScreenLighting::collectGpuRetirements() {
    if (!dev_) return 0;
    const uint64_t completed = dev_->gpuCompletedFence();
    if (!completed) return 0;
    return retiredTargets_.collect(completed,
        [this](gfx::TextureHandle t) { dev_->destroyTexture(t); });
}
size_t PrismaScreenLighting::drainRetiredAfterGpuIdle() {
    if (!dev_) return 0;
    // The host MUST have synchronized GPU idle before using this method.
    size_t count = retiredTargets_.drainAfterGpuIdle(
        [this](gfx::TextureHandle t) { dev_->destroyTexture(t); });
    for (const auto t : unfencedTargets_)
        if (t.valid()) { dev_->destroyTexture(t); ++count; }
    unfencedTargets_.clear();
    return count;
}
PrismaScreenLighting::RetirementStats PrismaScreenLighting::retirementStats() const {
    RetirementStats stats;
    stats.fencedTextures=retiredTargets_.pendingCount();
    stats.unfencedTextures=unfencedTargets_.size();
    stats.completedFence=dev_?dev_->gpuCompletedFence():0;
    return stats;
}
void PrismaScreenLighting::shutdown() {
    if(!dev_)return;
    // Caller-owned GPU idle point required for shaders/triangle as well.
    releaseTargets();
    drainRetiredAfterGpuIdle();
    for(auto p:pipes_)if(p.valid())dev_->destroyPipeline(p);
    for(auto s:shaders_)if(s.valid())dev_->destroyShader(s);
    if(triangle_.valid())dev_->destroyBuffer(triangle_);
    dev_=nullptr;post_=nullptr;
}
Camera PrismaScreenLighting::jittered(Camera c,int w,int h) {
    // Never apply two independent temporal jitters: canonical Prisma
    // Temporal Resolve exclusively owns reconstruction when enabled.
    if (post_ && post_->canonicalTemporalRequested()) {
        reset();
        jitter_={};previousJitter_={}; // no legacy reprojection offsets in lighting-only passes
        return post_->jitteredCamera(c,w,h);
    }
    // The legacy history only stabilises frame-varying lighting noise (PCSS rotation, volume
    // noise). It never jitters the scene camera: its neighbourhood-clamped resolve cannot
    // reconstruct sub-pixel geometry, so a Halton offset showed as whole-frame shimmer on
    // textures, edges, foliage and the horizon. Sub-pixel jitter belongs to canonical
    // Prisma Temporal Resolve only (Prisma::jitteredCamera).
    (void)w;(void)h;
    jitter_={c.jitter.x*.5f,c.jitter.y*.5f};
    return c;
}
gfx::PassDesc PrismaScreenLighting::scenePass(const gfx::PassDesc& out,int w,int h) {
    // Opportunistically collect backend-confirmed completions even when
    // lighting is disabled; this does not wait for the graphics queue.
    collectGpuRetirements();
    scene_=post_->scenePass(out,w,h);
    volumeRan_=false;
    // Canonical Prisma owns the only temporal history and camera jitter.
    // Lighting-only passes can still run before its HDR/temporal resolve.
    const bool highHdr=enabled_&&post_->linearScene()&&post_->quality()==PostFxQuality::High;
    const bool canonical=highHdr&&post_->canonicalTemporalRequested();
    const bool wasLegacy=legacyTemporal_;
    // Integer MACRO raster samples are already independent current-frame
    // visibility. Do not mix the legacy history into their exact box resolve.
    legacyTemporal_=highHdr&&!canonical&&!post_->macroRasterSamplingActive();
    if(wasLegacy!=legacyTemporal_)reset();
    const bool needBounce=highHdr&&diffuseBounce_;
    const bool needScatter=highHdr&&volume_.enabled&&volume_.density>0;
    running_=legacyTemporal_||needBounce||needScatter;
    if(!running_||w<=0||h<=0){
        running_=false;legacyTemporal_=false;
        // Runtime disable is a lifecycle transition: retire cached
        // auxiliary allocations, but never immediately destroy in-flight
        // render targets. A later re-enable allocates only what it needs.
        if(w_||h_||bounce_.valid()||scatter_.valid()||
           history_[0].valid()||history_[1].valid()||depth_.valid())
            releaseTargets();
        reset();return scene_;
    }
    if(w_!=w||h_!=h){releaseTargets();w_=w;h_=h;}
    // Lazy allocation: the canonical path never creates this wrapper's
    // duplicate TAA histories or legacy depth attachment. Existing handles
    // remain cached when switching modes to avoid destroying in-flight GPU
    // resources merely because a setting changed.
    gfx::TextureDesc t;t.width=w;t.height=h;t.renderTarget=true;
    t.filter=gfx::Filter::Linear;t.format=gfx::PixelFormat::RGBA16F;t.label="screen lighting HDR";
    if(needBounce&&!bounce_.valid())bounce_=dev_->createTexture(t);
    if(needScatter&&!scatter_.valid())scatter_=dev_->createTexture(t);
    if(legacyTemporal_){
        if(!history_[0].valid())history_[0]=dev_->createTexture(t);
        if(!history_[1].valid())history_[1]=dev_->createTexture(t);
        t.format=gfx::PixelFormat::Depth;t.filter=gfx::Filter::Nearest;
        if(!depth_.valid())depth_=dev_->createTexture(t);
    }
    if((needBounce&&!bounce_.valid())||(needScatter&&!scatter_.valid())||
        (legacyTemporal_&&(!history_[0].valid()||!history_[1].valid()||!depth_.valid()))){
        error_="screen lighting allocation failed";
        running_=false;legacyTemporal_=false;reset();
    }else error_.clear();
    return scene_;
}
void PrismaScreenLighting::resolve(gfx::Device& d,const gfx::PassDesc& out,const PostFrame& f) {
    if(running_) {
        if(legacyTemporal_&&length(f.cameraPos-previousEye_)>2.0f)valid_=false;
        Uniforms u{f.viewProj.inverse(),previous_,{f.cameraPos.x,f.cameraPos.y,f.cameraPos.z,0},
            {previousEye_.x,previousEye_.y,previousEye_.z,0},
            {1.0f/float(w_),1.0f/float(h_),d.info().renderTargetFlipY?1.0f:0.0f,d.info().clipDepthZeroToOne?1.0f:2.0f},
            {legacyTemporal_&&valid_?1.0f:0.0f,0,0,0},
            {legacyTemporal_?jitter_.x:0.0f,legacyTemporal_?jitter_.y:0.0f,
             legacyTemporal_?previousJitter_.x:0.0f,legacyTemporal_?previousJitter_.y:0.0f},
            f.lightViewProj,{},{},{},{}};
        const auto& L=f.lighting;const float3 toSun=normalize(L.sunDir);
        u.sun={toSun.x,toSun.y,toSun.z,std::clamp(volume_.anisotropy,-.95f,.95f)};
        u.sunColor={L.sunColor.x*L.sunIntensity*volume_.tint.x,L.sunColor.y*L.sunIntensity*volume_.tint.y,L.sunColor.z*L.sunIntensity*volume_.tint.z,std::max(volume_.density,0.0f)};
        // Without THIS wrapper's history keep volume sampling deterministic.
        // Canonical temporal preflight can reject jitter on a given frame;
        // animated noise must not require its history to hide flicker.
        const float noisePhase=legacyTemporal_?float(frame_++%64)*.618034f:0.0f;
        u.volume={std::max(volume_.maxDistance,.1f),float(volume_.steps),noisePhase,volume_.ambientStart};
        u.ambient={std::max(volume_.ambient.x,0.0f),std::max(volume_.ambient.y,0.0f),std::max(volume_.ambient.z,0.0f),std::max(volume_.ambientDensity,0.0f)};
        volumeRan_=volume_.enabled&&volume_.density>0&&f.sunShadow.valid()&&L.sunIntensity>0;
        auto draw=[&](int program,gfx::TextureHandle target,gfx::TextureHandle source){
            gfx::PassDesc p;p.colorTarget=target;
            // The scene depth is only sampled, never modified. The old
            // resolver retains its historical private depth attachment.
            if(legacyTemporal_)p.depthTarget=depth_;
            p.clearColorEnabled=false;p.clearDepthEnabled=false;
            d.beginPass(p);d.setViewport({0,0,w_,h_});d.setPipeline(pipes_[program]);d.setUniforms(0,&u,sizeof u);
            d.setTexture(0,source);d.setTexture(1,scene_.depthTarget);
            // Bind a valid non-target sampler in lighting-only mode even
            // though only the legacy temporal shader reads HISTORY().
            d.setTexture(2,legacyTemporal_?history_[1-current_]:source);
            if(program==3)d.setTexture(3,f.sunShadow);
            d.setVertexBuffer(triangle_);d.draw(3);d.endPass();
        };
        gfx::TextureHandle source=scene_.colorTarget;
        bool contributed=false;
        d.setGpuPassLabel("post.screenBounce");
        if(diffuseBounce_){draw(0,bounce_,source);source=bounce_;contributed=true;}
        d.setGpuPassLabel("post.volumetric");
        if(volumeRan_){draw(3,scatter_,source);source=scatter_;contributed=true;}
        d.setGpuPassLabel("post.screenTemporal");
        if(legacyTemporal_){
            draw(1,history_[current_],source);
            // The temporal history stores receiver distance in alpha:
            // legacy copy deliberately writes opaque alpha to scene.
            draw(2,scene_.colorTarget,history_[current_]);
            previous_=f.viewProj;previousEye_=f.cameraPos;previousJitter_=jitter_;
            valid_=true;current_=1-current_;
        }else if(contributed){
            // Linear HDR lighting -> scene -> canonical Prisma resolve.
            // Unlike legacy TAA, this copy preserves scene alpha.
            draw(4,scene_.colorTarget,source);
        }
        if(legacyTemporal_){
            // The scene colour is now in stable, unjittered coordinates. Prisma passes that add new pixels
            // after this point (physical sky) must not use the jittered projection, or the horizon and
            // sky silhouettes shift by the Halton offset every frame.
            PostFrame resolved=f;resolved.resolvedJitter={jitter_.x*2.0f,jitter_.y*2.0f};
            post_->resolve(d,out,resolved);return;
        }
    }
    post_->resolve(d,out,f);
}
}
