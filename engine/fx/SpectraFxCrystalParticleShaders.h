#pragma once
#include <string>
#include "../render/MacroCrystalShaders.h"

// Separate opt-in program; ordinary billboard shader/ABI is untouched.
// One shared indexed quad per particle instance; the resolved fragment
// analytically intersects the same normalized crystal solid as MACRO.
namespace aiverse::fx::gpu_render_shaders {
inline constexpr const char* kCrystalParticleVS=R"GLSL(
precision highp float;
precision highp int;
layout(location=0) in vec2 a_corner;
layout(std140) uniform U0 {
    mat4 u_viewProj;
    mat4 u_invVP;
    vec4 u_colorSize;
    vec4 u_meta;
    vec4 u_axisX;
    vec4 u_axisY;
    vec4 u_axisZ;
};

uniform highp sampler2D tex0;
uniform highp sampler2D tex1;
out highp vec2 v_ndc;
out highp vec2 v_uv;
flat out highp vec4 v_particle;
flat out highp float v_depth;

struct CrystalProxy {vec4 position;vec2 ndc;vec2 uv;float depth;};
bool crystalFinite4(vec4 v){return !any(isnan(v))&&!any(isinf(v));}
bool crystalFinite1(float v){return !isnan(v)&&!isinf(v);}
CrystalProxy crystalProxy(vec2 corner,vec4 particle,mat4 vp,vec4 colorSize,vec4 meta,vec4 axisX,vec4 axisY,vec4 axisZ){
    CrystalProxy o;
    o.position=vec4(2.0,2.0,0.5,1.0);o.ndc=vec2(0.0);o.uv=vec2(0.0);o.depth=-1.0;
    if(!(particle.w>0.0)||!crystalFinite4(particle))return o;
    vec2 lo=vec2(1e20),hi=vec2(-1e20);
    // Project the whole oriented bounding box. A center-plane quad can
    // under-cover a nearby crystal. Reject eye-plane crossings rather
    // than issuing an unbounded full-screen proxy for each particle.
    for(int i=0;i<8;++i){
        vec3 s=vec3((i&1)!=0?1.0:-1.0,(i&2)!=0?1.0:-1.0,(i&4)!=0?1.0:-1.0);
        vec3 offset=axisX.xyz*s.x+axisY.xyz*s.y+axisZ.xyz*(s.z*axisZ.w*0.5);
        vec4 c=vp*vec4(particle.xyz+offset*colorSize.w,1.0);
        if(!crystalFinite4(c)||!(c.w>1e-6))return o;
        vec2 p=c.xy/c.w;
        lo=min(lo,p);hi=max(hi,p);
    }
    vec2 halfExtent=(hi-lo)*0.5;
    if(!(halfExtent.x>1e-8&&halfExtent.y>1e-8))return o;
    vec2 a=max(lo,vec2(-1.0)),b=min(hi,vec2(1.0));
    if(!(a.x<b.x&&a.y<b.y))return o;
    vec4 center=vp*vec4(particle.xyz,1.0);
    if(!crystalFinite4(center)||!(center.w>1e-6))return o;
    float depth=center.z/center.w;
    o.depth=meta.w>0.5?depth:depth*0.5+0.5;
    o.ndc=mix(a,b,corner*0.5+0.5);
    o.uv=(o.ndc-(hi+lo)*0.5)/halfExtent;
    // Actual resolved depth is emitted by the fragment, never proxy z.
    o.position=vec4(o.ndc,0.5,1.0);
    return o;
}

void main(){
    int instance=gl_InstanceID,width=int(u_meta.x);
    int slot=u_meta.y>0.5?int(texelFetch(tex1,ivec2(instance%width,instance/width),0).x+0.5):instance;
    vec4 p=texelFetch(tex0,ivec2(slot%width,slot/width),0);
    CrystalProxy o=crystalProxy(a_corner,p,u_viewProj,u_colorSize,u_meta,u_axisX,u_axisY,u_axisZ);
    gl_Position=o.position;v_ndc=o.ndc;v_uv=o.uv;v_particle=p;v_depth=o.depth;
}
)GLSL";
inline const std::string kCrystalParticleFS=std::string(R"GLSL(
precision highp float;
precision highp int;
layout(std140) uniform U0 {
    mat4 u_viewProj;
    mat4 u_invVP;
    vec4 u_colorSize;
    vec4 u_meta;
    vec4 u_axisX;
    vec4 u_axisY;
    vec4 u_axisZ;
};

in highp vec2 v_ndc;
in highp vec2 v_uv;
flat in highp vec4 v_particle;
flat in highp float v_depth;
out highp vec4 o_color;
bool crystalFinite4(vec4 v){return !any(isnan(v))&&!any(isinf(v));}
bool crystalFinite1(float v){return !isnan(v)&&!isinf(v);}

)GLSL")+render::macro::kCrystalGlsl+R"GLSL(

struct CrystalSample {float alpha;float depth;};
CrystalSample crystalSample(vec2 ndc,vec2 uv,vec4 particle,float coarseDepth,mat4 vp,mat4 invVP,vec4 colorSize,vec4 meta,vec4 axisX,vec4 axisY,vec4 axisZ){
    CrystalSample o;o.alpha=0.0;o.depth=0.0;
    // Derivatives before any divergent per-fragment ray/miss decisions.
    float footprint=max(length(dFdx(uv)),length(dFdy(uv)));
    float radiusPixels=1.0/max(footprint,1e-8);
    float detail=smoothstep(5.0,24.0,radiusPixels);
    if(!(particle.w>0.0))return o;
    bool centerValid=coarseDepth>=0.0&&coarseDepth<=1.0;
    float coarse=centerValid?clamp(1.0-dot(uv,uv),0.0,1.0)*(meta.z<8.5?0.85:0.40):0.0;
    o.alpha=coarse*(1.0-detail);o.depth=clamp(coarseDepth,0.0,1.0);
    // At unresolved footprints the 1/19-piece intersection is skipped.
    if(!(detail>0.0))return o;
    float zn=meta.w>0.5?0.0:-1.0;
    vec4 h0=invVP*vec4(ndc,zn,1.0);
    vec4 h1=invVP*vec4(ndc,(zn+1.0)*0.5,1.0);
    if(!crystalFinite4(h0)||!crystalFinite4(h1)||abs(h0.w)<1e-10||abs(h1.w)<1e-10)return o;
    vec3 nearPoint=h0.xyz/h0.w;
    vec3 direction=h1.xyz/h1.w-nearPoint;
    float len=length(direction);
    if(!(len>1e-8)||!crystalFinite1(len))return o;
    direction/=len;
    float radius=colorSize.w;
    // Start just before the circumscribed solid, or at the near plane.
    // t is measured in units of authored radius; no large ray interval.
    vec3 relative=nearPoint-particle.xyz;
    float start=max(0.0,-dot(relative,direction)-2.0*radius);
    vec3 qWorld=(relative+direction*start)/radius;
    vec3 q=vec3(dot(qWorld,axisX.xyz),dot(qWorld,axisY.xyz),dot(qWorld,axisZ.xyz)/axisZ.w+0.5);
    vec3 d=vec3(dot(direction,axisX.xyz),dot(direction,axisY.xyz),dot(direction,axisZ.xyz)/axisZ.w);
    MacroCrystalInterval hit;
    if(!macroCrystalShapeHit(uint(meta.z),q,d,0.0,4.0,axisX.w,axisY.w,false,hit))return o;
    vec4 c=vp*vec4(nearPoint+direction*(start+hit.lo*radius),1.0);
    if(!crystalFinite4(c)||!(c.w>1e-6))return o;
    float depth=c.z/c.w;
    if(meta.w<0.5)depth=depth*0.5+0.5;
    if(!(depth>=0.0&&depth<=1.0))return o;
    o.alpha=mix(coarse,1.0,detail);
    o.depth=centerValid?mix(coarseDepth,depth,detail):depth;
    return o;
}

void main(){
    CrystalSample s=crystalSample(v_ndc,v_uv,v_particle,v_depth,u_viewProj,u_invVP,u_colorSize,u_meta,u_axisX,u_axisY,u_axisZ);
    if(!(s.alpha>0.0))discard;
    gl_FragDepth=s.depth;
    o_color=vec4(u_colorSize.rgb,v_particle.w*s.alpha);
}
)GLSL";
inline const std::string kCrystalParticleMetal=std::string(R"MSL(
#include <metal_stdlib>
using namespace metal;
struct U0 {
    float4x4 viewProj,invVP;
    float4 colorSize,meta,axisX,axisY,axisZ;
};
struct VIn {float2 corner [[attribute(0)]];};
struct VOut {
    float4 position [[position]];
    float2 ndc,uv;
    float4 particle [[flat]];
    float depth [[flat]];
};

struct CrystalProxy {float4 position;float2 ndc;float2 uv;float depth;};
bool crystalFinite4(float4 v){return all(isfinite(v));}
bool crystalFinite1(float v){return isfinite(v);}
CrystalProxy crystalProxy(float2 corner,float4 particle,float4x4 vp,float4 colorSize,float4 meta,float4 axisX,float4 axisY,float4 axisZ){
    CrystalProxy o;
    o.position=float4(2.0f,2.0f,0.5f,1.0f);o.ndc=float2(0.0f);o.uv=float2(0.0f);o.depth=-1.0f;
    if(!(particle.w>0.0f)||!crystalFinite4(particle))return o;
    float2 lo=float2(1e20f),hi=float2(-1e20f);
    // Project the whole oriented bounding box. A center-plane quad can
    // under-cover a nearby crystal. Reject eye-plane crossings rather
    // than issuing an unbounded full-screen proxy for each particle.
    for(int i=0;i<8;++i){
        float3 s=float3((i&1)!=0?1.0f:-1.0f,(i&2)!=0?1.0f:-1.0f,(i&4)!=0?1.0f:-1.0f);
        float3 offset=axisX.xyz*s.x+axisY.xyz*s.y+axisZ.xyz*(s.z*axisZ.w*0.5f);
        float4 c=vp*float4(particle.xyz+offset*colorSize.w,1.0f);
        if(!crystalFinite4(c)||!(c.w>1e-6f))return o;
        float2 p=c.xy/c.w;
        lo=min(lo,p);hi=max(hi,p);
    }
    float2 halfExtent=(hi-lo)*0.5f;
    if(!(halfExtent.x>1e-8f&&halfExtent.y>1e-8f))return o;
    float2 a=max(lo,float2(-1.0f)),b=min(hi,float2(1.0f));
    if(!(a.x<b.x&&a.y<b.y))return o;
    float4 center=vp*float4(particle.xyz,1.0f);
    if(!crystalFinite4(center)||!(center.w>1e-6f))return o;
    float depth=center.z/center.w;
    o.depth=meta.w>0.5f?depth:depth*0.5f+0.5f;
    o.ndc=mix(a,b,corner*0.5f+0.5f);
    o.uv=(o.ndc-(hi+lo)*0.5f)/halfExtent;
    // Actual resolved depth is emitted by the fragment, never proxy z.
    o.position=float4(o.ndc,0.5f,1.0f);
    return o;
}

vertex VOut vs_main(VIn in [[stage_in]],uint instance [[instance_id]],
                    constant U0& u [[buffer(1)]],
                    texture2d<float> tex0 [[texture(0)]],texture2d<float> tex1 [[texture(1)]]){
    uint width=uint(u.meta.x);
    uint slot=u.meta.y>0.5f?uint(tex1.read(uint2(instance%width,instance/width)).x+0.5f):instance;
    float4 p=tex0.read(uint2(slot%width,slot/width));
    CrystalProxy v=crystalProxy(in.corner,p,u.viewProj,u.colorSize,u.meta,u.axisX,u.axisY,u.axisZ);
    VOut o;o.position=v.position;o.ndc=v.ndc;o.uv=v.uv;o.particle=p;o.depth=v.depth;return o;
}
)MSL")+render::macro::kCrystalMsl+R"MSL(

struct CrystalSample {float alpha;float depth;};
CrystalSample crystalSample(float2 ndc,float2 uv,float4 particle,float coarseDepth,float4x4 vp,float4x4 invVP,float4 colorSize,float4 meta,float4 axisX,float4 axisY,float4 axisZ){
    CrystalSample o;o.alpha=0.0f;o.depth=0.0f;
    // Derivatives before any divergent per-fragment ray/miss decisions.
    float footprint=max(length(dfdx(uv)),length(dfdy(uv)));
    float radiusPixels=1.0f/max(footprint,1e-8f);
    float detail=smoothstep(5.0f,24.0f,radiusPixels);
    if(!(particle.w>0.0f))return o;
    bool centerValid=coarseDepth>=0.0f&&coarseDepth<=1.0f;
    float coarse=centerValid?clamp(1.0f-dot(uv,uv),0.0f,1.0f)*(meta.z<8.5f?0.85f:0.40f):0.0f;
    o.alpha=coarse*(1.0f-detail);o.depth=clamp(coarseDepth,0.0f,1.0f);
    // At unresolved footprints the 1/19-piece intersection is skipped.
    if(!(detail>0.0f))return o;
    float zn=meta.w>0.5f?0.0f:-1.0f;
    float4 h0=invVP*float4(ndc,zn,1.0f);
    float4 h1=invVP*float4(ndc,(zn+1.0f)*0.5f,1.0f);
    if(!crystalFinite4(h0)||!crystalFinite4(h1)||abs(h0.w)<1e-10f||abs(h1.w)<1e-10f)return o;
    float3 nearPoint=h0.xyz/h0.w;
    float3 direction=h1.xyz/h1.w-nearPoint;
    float len=length(direction);
    if(!(len>1e-8f)||!crystalFinite1(len))return o;
    direction/=len;
    float radius=colorSize.w;
    // Start just before the circumscribed solid, or at the near plane.
    // t is measured in units of authored radius; no large ray interval.
    float3 relative=nearPoint-particle.xyz;
    float start=max(0.0f,-dot(relative,direction)-2.0f*radius);
    float3 qWorld=(relative+direction*start)/radius;
    float3 q=float3(dot(qWorld,axisX.xyz),dot(qWorld,axisY.xyz),dot(qWorld,axisZ.xyz)/axisZ.w+0.5f);
    float3 d=float3(dot(direction,axisX.xyz),dot(direction,axisY.xyz),dot(direction,axisZ.xyz)/axisZ.w);
    MacroCrystalInterval hit;
    if(!macroCrystalShapeHit(uint(meta.z),q,d,0.0f,4.0f,axisX.w,axisY.w,false,hit))return o;
    float4 c=vp*float4(nearPoint+direction*(start+hit.lo*radius),1.0f);
    if(!crystalFinite4(c)||!(c.w>1e-6f))return o;
    float depth=c.z/c.w;
    if(meta.w<0.5f)depth=depth*0.5f+0.5f;
    if(!(depth>=0.0f&&depth<=1.0f))return o;
    o.alpha=mix(coarse,1.0f,detail);
    o.depth=centerValid?mix(coarseDepth,depth,detail):depth;
    return o;
}

struct CrystalOut {float4 color [[color(0)]];float depth [[depth(any)]];};
fragment CrystalOut fs_main(VOut in [[stage_in]],constant U0& u [[buffer(1)]]){
    CrystalSample s=crystalSample(in.ndc,in.uv,in.particle,in.depth,u.viewProj,u.invVP,u.colorSize,u.meta,u.axisX,u.axisY,u.axisZ);
    if(!(s.alpha>0.0f))discard_fragment();
    CrystalOut o;o.color=float4(u.colorSize.rgb,in.particle.w*s.alpha);o.depth=s.depth;return o;
}
)MSL";
} // namespace aiverse::fx::gpu_render_shaders
