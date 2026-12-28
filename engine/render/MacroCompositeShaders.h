#pragma once
#include "engine/gfx/MetalShaderSource.h"
#include "WebShaderSource.h"
// Shared positive-ray union of the existing continuous height and grain kernels.
#include "MacroReliefShaders.h"

namespace nemi::render::macro {
NEMI_WEB_CONSTEXPR_SHADER_SOURCE(kCompositeGlsl,
    R"GLSL(
bool macroAnchorHeight(highp sampler2D heightTex,vec2 uv,ivec2 size,float bound,out float height) {
    float encoding=bound<0.0?0.0:1.0;bound=abs(bound);
    vec2 lattice=uv*vec2(size);
    if(!macroFinite2(lattice)||max(abs(lattice.x),abs(lattice.y))>=1048576.0)return false;
    if(encoding<0.5){
        // Admission requires a repeat-wrapped, linear authored UNORM8 image.
        height=(textureLod(heightTex,fract(uv),0.0).r*2.0-1.0)*bound;
        return !isnan(height)&&!isinf(height);
    }
    vec2 p=fract(uv)*vec2(size)-0.5,base=floor(p),f=p-base;
    ivec2 cell=ivec2(base);
    float h00=macroHeightTexel(heightTex,cell,size,bound,encoding);
    float h10=macroHeightTexel(heightTex,cell+ivec2(1,0),size,bound,encoding);
    float h01=macroHeightTexel(heightTex,cell+ivec2(0,1),size,bound,encoding);
    float h11=macroHeightTexel(heightTex,cell+ivec2(1,1),size,bound,encoding);
    height=clamp(mix(mix(h00,h10,f.x),mix(h01,h11,f.x),f.y),-bound,bound);
    return !isnan(height)&&!isinf(height);
}
MacroRayHit macroTraceComposite(vec3 position,vec3 normal,vec2 uv,
    vec3 dx,vec3 dy,vec2 ux,vec2 uy,vec3 eye,bool front,
    float baseDepth,mat4 viewProj,vec4 metric,uvec4 keys,vec4 grain,
    vec4 shape,vec4 view,vec3 sunDirection,float shadowStrength,highp sampler2D supportTex,vec2 normalOptions,float heightRange,highp sampler2D heightTex) {
    MacroRayHit substrate=macroTraceHeight(position,normal,uv,dx,dy,ux,uy,eye,front,
        baseDepth,viewProj,metric,vec4(shape.w<0.0?0.0:1.0,heightRange,0.0,abs(shape.w)),shape,view,grain.x,(keys.w&255u)==10u&&shape.w<0.0,keys.x,heightTex);
    if(!substrate.traceComplete)return substrate;
    return macroTraceGrains(position,normal,uv,dx,dy,ux,uy,eye,front,baseDepth,
        viewProj,metric,keys,grain,shape,view,sunDirection,shadowStrength,supportTex,normalOptions,heightTex,substrate,heightRange);
}
)GLSL");
// WebGL has no Metal backend; keep the source interface without its payload.
#if !NEMI_MSL_SOURCE_KEPT  // engine/gfx/MetalShaderSource.h: web and size-optimised non-Apple builds
inline constexpr const char* kCompositeMsl="";
#else
inline constexpr const char* kCompositeMsl=R"MSL(
bool macroAnchorHeight(texture2d<float> heightTex,float2 uv,int2 size,float bound,thread float& height) {
    float encoding=bound<0.0f?0.0f:1.0f;bound=abs(bound);
    float2 lattice=uv*float2(size);
    if(!macroFinite2(lattice)||max(abs(lattice.x),abs(lattice.y))>=1048576.0f)return false;
    if(encoding<0.5f){
        // Authored red is linear UNORM8. A single level-zero filtered sample
        // reconstructs its bilinear anchor. Packed signed RG needs byte decode.
        constexpr sampler anchorSampler(coord::normalized,address::repeat,filter::linear);
        height=(heightTex.sample(anchorSampler,fract(uv),level(0.0f)).r*2.0f-1.0f)*bound;
        return isfinite(height);
    }
    float2 p=fract(uv)*float2(size)-0.5f,base=floor(p),f=p-base;
    int2 cell=int2(base);
    float h00=macroHeightTexel(heightTex,cell,size,bound,encoding);
    float h10=macroHeightTexel(heightTex,cell+int2(1,0),size,bound,encoding);
    float h01=macroHeightTexel(heightTex,cell+int2(0,1),size,bound,encoding);
    float h11=macroHeightTexel(heightTex,cell+int2(1,1),size,bound,encoding);
    height=clamp(mix(mix(h00,h10,f.x),mix(h01,h11,f.x),f.y),-bound,bound);
    return isfinite(height);
}
MacroRayHit macroTraceComposite(float3 position,float3 normal,float2 uv,
    float3 dx,float3 dy,float2 ux,float2 uy,float3 eye,bool front,
    float baseDepth,float4x4 viewProj,float4 metric,uint4 keys,float4 grain,
    float4 shape,float4 view,float3 sunDirection,float shadowStrength,texture2d<float> supportTex,sampler supportSampler,float2 normalOptions,float heightRange,texture2d<float> heightTex) {
    MacroRayHit substrate=macroTraceHeight(position,normal,uv,dx,dy,ux,uy,eye,front,
        baseDepth,viewProj,metric,float4(shape.w<0.0f?0.0f:1.0f,heightRange,0.0f,abs(shape.w)),shape,view,grain.x,(keys.w&255u)==10u&&shape.w<0.0,keys.x,heightTex);
    if(!substrate.traceComplete)return substrate;
    return macroTraceGrains(position,normal,uv,dx,dy,ux,uy,eye,front,baseDepth,
        viewProj,metric,keys,grain,shape,view,sunDirection,shadowStrength,supportTex,supportSampler,normalOptions,heightTex,substrate,heightRange);
}
)MSL";
#endif

} // namespace nemi::render::macro
