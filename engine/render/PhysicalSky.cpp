#include "PhysicalSky.h"
#include "MobileGlslPolicy.h"
#include "engine/render/shaders/generated/physical_sky.h"
#include "Renderer3D.h"
#include "Shaders.h"

namespace nemi::render {
namespace {
struct Uniforms {
    mat4 invVP,lightVP;
    float4 px,world,sun,sunColor,air,layer,weather,budget,options;
    float4 celX,celY,celZ,moon,moonLight,night,night2,shaftGrid; // night sky (appended: older offsets stay valid)
    float4 globe,aero,albedo; // planet radii and scale heights, aerosol albedo, ground albedo (appended)
};
}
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
    auto s=sanitizePhysicalSky(input);
    const bool mobile=detail::nativeMobileSkyBackend(d.info().backend)||detail::mobileGlslBackend(d);
    const auto limit=detail::physicalSkyMobileLimit(mobile,s.godRays,quality);
    s.godRays=limit.godRays;const auto b=physicalSkyBudget(limit.quality);
    const auto sun=normalize(f.lighting.sunDir);
    // Bound coordinates during long sessions; wrap only after 65536 weather cells.
    auto drift=[&](float speed){return float(std::fmod((std::isfinite(seconds)?seconds:0.0)*speed,double(s.cloudScale)*65536.0));};
    const auto offset=[&](float v){return std::isfinite(v)?-std::fmod(v,s.cloudScale*65536.f):0.f;};
    const float dx=displacementMeters?offset(displacementMeters->x):drift(s.windX);
    const float dz=displacementMeters?offset(displacementMeters->y):drift(s.windZ);
    const float intensity=std::max(f.lighting.sunIntensity,0.f);
    // After a temporal resolve that already removed the projection jitter from the scene colour, rays
    // use the unjittered projection (stable horizon) and read the still-jittered depth at the matching
    // offset (PostFrame::resolvedJitter). Clip x/y gained jitter * w: subtract it again.
    mat4 viewProj=f.hasRelativeViewProj?f.relativeViewProj:f.viewProj;
    const auto cameraOrigin=f.hasRelativeViewProj?f.cameraPos:float3{};
    const float2 jitter=std::isfinite(f.resolvedJitter.x)&&std::isfinite(f.resolvedJitter.y)?f.resolvedJitter:float2{0,0};
    for(int i=0;i<4;++i){viewProj.at(0,i)-=jitter.x*viewProj.at(3,i);viewProj.at(1,i)-=jitter.y*viewProj.at(3,i);}
    Uniforms u{viewProj.inverse(),f.lightViewProj,
        {1.f/std::max(f.width,1),1.f/std::max(f.height,1),d.info().renderTargetFlipY?1.f:0.f,d.info().clipDepthZeroToOne?1.f:2.f},
        {s.metersPerUnit,s.seaLevel,jitter.x*.5f,jitter.y*.5f},
        {sun.x,sun.y,sun.z,s.anisotropy},
        {f.lighting.sunColor.x*intensity,f.lighting.sunColor.y*intensity,f.lighting.sunColor.z*intensity,0},
        {s.rayleigh,s.mie,s.sunRadiance,0},
        {s.cloudBase,s.cloudThickness,s.cloudScale,s.clouds?s.coverage:0.f},
        {dx,dz,s.extinction,s.haze},
        {float(b.atmosphereSteps),float(b.cloudSteps),float(b.lightSteps),float(b.raySteps)},
        {s.godRays?1.f:0.f,s.rayDistance,f.sunShadow.valid()?1.f:0.f,0},
        {},{},{},{},{},{},{},{},
        {s.planetRadius,s.planetRadius+s.atmosphereHeight,s.rayleighHeight,s.mieHeight},
        {s.mieTint[0],s.mieTint[1],s.mieTint[2],0},
        {s.groundAlbedo[0],s.groundAlbedo[1],s.groundAlbedo[2],0}};
    const auto sky=evaluatePhysicalSkyCelestial(s,sun);
    // Wrapped presentation clock for twinkling: float precision stays bounded in long sessions.
    const float clock=float(std::fmod(std::isfinite(seconds)?std::max(seconds,0.0):0.0,3600.0));
    u.celX={sky.axisX.x,sky.axisX.y,sky.axisX.z,cameraOrigin.x};u.celY={sky.axisY.x,sky.axisY.y,sky.axisY.z,cameraOrigin.y};
    u.celZ={sky.pole.x,sky.pole.y,sky.pole.z,cameraOrigin.z};
    u.moon={sky.moonDir.x,sky.moonDir.y,sky.moonDir.z,sky.moonRadius};
    // Night weight: 0 under a bright sun above the horizon, 1 at night. A dimmed sun that stays up
    // (hosts that reuse it as moonlight at night) also counts as night.
    const float sunLum=std::clamp((.2126f*f.lighting.sunColor.x+.7152f*f.lighting.sunColor.y+.0722f*f.lighting.sunColor.z)*intensity,0.f,1.f);
    const float t=std::clamp((sun.y+.1f)/.15f,0.f,1.f),nightness=1-t*t*(3-2*t)*sunLum;
    u.moonLight={sky.moonIllumination,s.moonBrightness,nightness,s.moon?1.f:0.f};
    u.night={s.starBrightness,s.starDensity,s.milkyWay,s.twinkle};
    u.night2={s.nightGlow,clock,s.stars?1.f:0.f,nightness};
    // Below the deck, parallel light rays share a unique cloud-base entry point.
    // Store their transmission in advected world XZ space, independent of the
    // eye, wind clock and view grid. Direct cloud lighting remains per sample.
    constexpr int gridSize=512;
    const float span=gridSize*(s.cloudScale/64.f);
    const float cameraY=f.cameraPos.y*s.metersPerUnit-s.seaLevel;
    if(s.godRays&&s.clouds&&s.coverage>0&&s.haze>0&&s.extinction>0&&sun.y>.02f&&
       cameraY<s.cloudBase&&s.cloudBase+s.cloudThickness-cameraY<50000.f*sun.y&&
       int64_t(f.width)*f.height>=1024*768&&!shaftUnavailable_&&d.supportsRenderTargetPasses()){
        const float toBase=(s.cloudBase-cameraY)/sun.y;
        const float2 centre={f.cameraPos.x*s.metersPerUnit+sun.x*toBase+dx,
                             f.cameraPos.z*s.metersPerUnit+sun.z*toBase+dz};
        const std::array<float,9> key={sun.x,sun.y,sun.z,s.cloudBase,s.cloudThickness,
                                      s.cloudScale,s.coverage,s.extinction,float(b.lightSteps)};
        if(!shaftLight_.valid()||!shaftDepth_.valid()){
            gfx::TextureDesc td;td.width=td.height=gridSize;td.renderTarget=true;
            td.format=gfx::PixelFormat::RGBA16F;td.label="sky shaft cloud transmittance";
            if(!shaftLight_.valid())shaftLight_=d.createTexture(td);
            td.format=gfx::PixelFormat::Depth;td.filter=gfx::Filter::Nearest;td.label="sky shaft pass depth";
            if(!shaftDepth_.valid())shaftDepth_=d.createTexture(td);
            shaftUnavailable_=!shaftLight_.valid()||!shaftDepth_.valid();
        }
        if(shaftLight_.valid()&&shaftDepth_.valid()){
            if(!shaftReady_||key!=shaftKey_||std::abs(centre.x-shaftCenter_.x)>span*.25f||
               std::abs(centre.y-shaftCenter_.y)>span*.25f){
                const float cell=span/gridSize;
                shaftCenter_={cell*std::round(centre.x/cell),cell*std::round(centre.y/cell)};
                u.shaftGrid={shaftCenter_.x,shaftCenter_.y,span,-1};
                gfx::PassDesc field;field.colorTarget=shaftLight_;field.depthTarget=shaftDepth_;
                field.clearColorEnabled=field.clearDepthEnabled=false;
                field.requireLinkedPrograms=true; // kept until the key changes: its draw must not be skipped
                d.beginPass(field);d.setViewport({0,0,gridSize,gridSize});d.setPipeline(pipe_);
                d.setUniforms(0,&u,sizeof u);d.setTexture(0,source);d.setTexture(1,depth);
                d.setTexture(2,depth);d.setTexture(3,source);d.setTexture(4,source);d.setVertexBuffer(triangle);d.draw(3);d.endPass();
                shaftKey_=key;shaftReady_=true;
            }
            u.shaftGrid={shaftCenter_.x,shaftCenter_.y,span,1};
        }
    }
    auto renderLayer=[&](gfx::TextureHandle color,gfx::TextureHandle z,int width,int height,gfx::TextureHandle cloud){
        gfx::PassDesc pass;pass.colorTarget=color;pass.depthTarget=z;
        pass.clearColorEnabled=pass.clearDepthEnabled=false;
        d.beginPass(pass);d.setViewport({0,0,width,height});d.setPipeline(pipe_);
        d.setUniforms(0,&u,sizeof u);d.setTexture(0,source);d.setTexture(1,depth);
        d.setTexture(2,f.sunShadow.valid()?f.sunShadow:depth);
        d.setTexture(3,u.shaftGrid.w>0?shaftLight_:source);d.setTexture(4,cloud);
        d.setVertexBuffer(triangle);d.draw(3);d.endPass();
    };
    // In a perspective matrix clip W is forward distance. Skip the extra cloud
    // pass for downward macro/ground views, orthographic views and low resolutions.
    const float3 forward={viewProj.at(3,0),viewProj.at(3,1),viewProj.at(3,2)};
    const bool seesDeck=length(forward)>.5f&&forward.y>-.06f*length(forward);
    // A moonlit deck incurs the cloud-light march even with the sun below
    // the horizon. Reuse its angular field at medium frame sizes as well.
    const int minimumCloudPixels=nightness>.99f && u.moonLight.w>0 && sky.moonDir.y>0 ? 640*480 : 1024*768;
    if(seesDeck&&cameraY<s.cloudBase&&s.clouds&&s.coverage>0&&s.extinction>0&&
       int64_t(f.width)*f.height>=minimumCloudPixels&&d.supportsRenderTargetPasses()){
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
            const float mode=(sun.y>.08f&&nightness<=.00001f)?2.f:1.f;
            u.options.w=-mode;renderLayer(cloudLight_,cloudDepth_,width,height,source);
            u.options.w=mode;
        }
    }
    renderLayer(target,scratchDepth,f.width,f.height,u.options.w>0?cloudLight_:source);
    return true;
}
}
