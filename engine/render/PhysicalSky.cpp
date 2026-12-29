// The sky of a planet as passes over the picture. Its numbers: engine/fledge/air_sky.fdg.
#include "PhysicalSky.h"
#include "engine/render/fledge/SeenFrames.h"
#include "MobileGlslPolicy.h"
#include "engine/render/shaders/generated/physical_sky.h"
#include "Renderer3D.h"

namespace nemi::render {
using namespace fledge::detail;
using detail::flat;
namespace { constexpr size_t kRows=28; }
void PhysicalSky::shutdown(gfx::Device& d) {
    if(pipe_.valid())d.destroyPipeline(pipe_);
    if(shader_.valid())d.destroyShader(shader_);
    if(shaftLight_.valid())d.destroyTexture(shaftLight_);
    if(shaftDepth_.valid())d.destroyTexture(shaftDepth_);
    if(cloudLight_.valid())d.destroyTexture(cloudLight_);
    if(cloudDepth_.valid())d.destroyTexture(cloudDepth_);
    cloudLight_={};cloudDepth_={};cloudWidth_=cloudHeight_=0;
    shaftLight_={};shaftDepth_={};shaftReady_=false;shaftUnavailable_=false;
    pipe_={};shader_={};failed_=false;error_.clear();
}
bool PhysicalSky::draw(gfx::Device& d,const PostFrame& f,const PhysicalSkySettings& input,
                       int quality,double seconds,gfx::TextureHandle source,
                       gfx::TextureHandle depth,gfx::TextureHandle target,
                       gfx::TextureHandle scratchDepth,gfx::BufferHandle triangle,const float2* displacementMeters) {
    if(!input.enabled||quality<=0||failed_||!source.valid()||!depth.valid()||
       !target.valid()||!scratchDepth.valid()||source==target||depth==scratchDepth)return false;
    if(!pipe_.valid()) {
        gfx::ShaderDesc desc;desc.glslVertex=physical_sky::kVertex;desc.glslFragment=physical_sky::kFragment;desc.msl=physical_sky::kMetal;
        desc.uniformSlots=1;desc.textureSlots=5;desc.label="physical sky and volumetric clouds";
        shader_=d.createShader(desc);
        if(shader_.valid()) {
            gfx::PipelineDesc p;p.shader=shader_;p.attrs[0]={0,gfx::VertexFormat::Float2,0};
            p.attrCount=1;p.stride=8;p.indexType=gfx::IndexType::None;p.cull=gfx::CullMode::None;
            p.depthTest=p.depthWrite=false;p.colorFormat=gfx::PixelFormat::RGBA16F;
            p.label="physical sky HDR";pipe_=d.createPipeline(p);
        }
        if(!pipe_.valid()){failed_=true;error_=d.lastError();return false;}
    }
    const bool mobile=detail::nativeMobileSkyBackend(d.info().backend)||detail::mobileGlslBackend(d);
    const auto limit=detail::physicalSkyMobileLimit(mobile,input.godRays,quality);
    AirFrame at{};
    at.near_view=flat(f.hasRelativeViewProj?f.relativeViewProj:f.viewProj);at.seconds=seconds;at.jitter={f.resolvedJitter.x,f.resolvedJitter.y};
    at.quality=limit.quality;at.is_near=f.hasRelativeViewProj;at.rays=limit.godRays;
    if(displacementMeters){at.has_drifted=true;at.drifted={displacementMeters->x,displacementMeters->y};}
    std::array<vec4,kRows> u;
    const AirPlan plan=nemi_fdg_air_sky_rows(std::bit_cast<AirSettings>(input),detail::seenFrame(d,f),at,items(std::span(u)));
    vec4& options=u[16];vec4& shaftGrid=u[24];
    constexpr int gridSize=512;
    if(plan.shafts&&!shaftUnavailable_&&d.supportsRenderTargetPasses()){
        const std::array<float,9> key={u[10].x,u[10].y,u[10].z,u[13].x,u[13].y,u[13].z,u[13].w,u[14].z,float(plan.steps)};
        if(!shaftLight_.valid()||!shaftDepth_.valid()){
            gfx::TextureDesc td;td.width=td.height=gridSize;td.renderTarget=true;
            td.format=gfx::PixelFormat::RGBA16F;td.label="sky shaft cloud transmittance";
            if(!shaftLight_.valid())shaftLight_=d.createTexture(td);
            td.format=gfx::PixelFormat::Depth;td.filter=gfx::Filter::Nearest;td.label="sky shaft pass depth";
            if(!shaftDepth_.valid())shaftDepth_=d.createTexture(td);
            shaftUnavailable_=!shaftLight_.valid()||!shaftDepth_.valid();
        }
        if(shaftLight_.valid()&&shaftDepth_.valid()){
            if(!shaftReady_||key!=shaftKey_||std::abs(plan.middle.x-shaftCenter_.x)>plan.span*.25f||
               std::abs(plan.middle.y-shaftCenter_.y)>plan.span*.25f){
                shaftCenter_=std::bit_cast<float2>(nemi_fdg_air_sky_on_grid(plan.middle,plan.span));
                shaftGrid={shaftCenter_.x,shaftCenter_.y,plan.span,-1};
                gfx::PassDesc field;field.colorTarget=shaftLight_;field.depthTarget=shaftDepth_;
                field.clearColorEnabled=field.clearDepthEnabled=false;
                field.requireLinkedPrograms=true; // kept until the key changes: its draw must not be skipped
                d.beginPass(field);d.setViewport({0,0,gridSize,gridSize});d.setPipeline(pipe_);
                d.setUniforms(0,u.data(),sizeof u);d.setTexture(0,source);d.setTexture(1,depth);
                d.setTexture(2,depth);d.setTexture(3,source);d.setTexture(4,source);d.setVertexBuffer(triangle);d.draw(3);d.endPass();
                shaftKey_=key;shaftReady_=true;
            }
            shaftGrid={shaftCenter_.x,shaftCenter_.y,plan.span,1};
        }
    }
    auto renderLayer=[&](gfx::TextureHandle color,gfx::TextureHandle z,int width,int height,gfx::TextureHandle cloud){
        gfx::PassDesc pass;pass.colorTarget=color;pass.depthTarget=z;
        pass.clearColorEnabled=pass.clearDepthEnabled=false;
        d.beginPass(pass);d.setViewport({0,0,width,height});d.setPipeline(pipe_);
        d.setUniforms(0,u.data(),sizeof u);d.setTexture(0,source);d.setTexture(1,depth);
        d.setTexture(2,f.sunShadow.valid()?f.sunShadow:depth);
        d.setTexture(3,shaftGrid.w>0?shaftLight_:source);d.setTexture(4,cloud);
        d.setVertexBuffer(triangle);d.draw(3);d.endPass();
    };
    if(plan.deck&&d.supportsRenderTargetPasses()){
        const int width=(f.width+1)/2,height=(f.height+1)/2;
        if(width!=cloudWidth_||height!=cloudHeight_){
            if(cloudLight_.valid())d.destroyTexture(cloudLight_);
            if(cloudDepth_.valid())d.destroyTexture(cloudDepth_);
            gfx::TextureDesc td;td.width=width;td.height=height;td.renderTarget=true;
            td.format=gfx::PixelFormat::RGBA16F;td.label="sky cloud radiance and transmission";
            cloudLight_=d.createTexture(td);
            td.format=gfx::PixelFormat::Depth;td.filter=gfx::Filter::Nearest;td.label="sky cloud pass depth";
            cloudDepth_=d.createTexture(td);cloudWidth_=width;cloudHeight_=height;
        }
        if(cloudLight_.valid()&&cloudDepth_.valid()){
            // Narrow sources (stars and the moon) remain per native pixel even
            // when the daylit angular field can integrate smooth atmospheric light.
            const float mode=plan.smooth?2.f:1.f;
            options.w=-mode;renderLayer(cloudLight_,cloudDepth_,width,height,source);
            options.w=mode;
        }
    }
    renderLayer(target,scratchDepth,f.width,f.height,options.w>0?cloudLight_:source);
    return true;
}
}
