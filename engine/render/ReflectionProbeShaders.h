// Shader side of the local reflection probes (ReflectionProbes.h).
//  * Model shaders (ModelShaders.h, GLSL + MSL kept in sync): with NEMI_REFLECTION_PROBES the
//    frame block U1 carries the active probes after trace3 (reflection_probe::packUniforms layout)
//    and the probe atlas is one extra sampler at the first texture slot the permutation leaves free
//    (REFLECTION_PROBE_ATLAS / REFLECTION_PROBE_SLOT, chosen by Renderer3D::modelReflectionProbeSlot).
//    reflectionProbeSpecular() returns the box-projected, roughness-banded probe radiance and the
//    probe coverage at a pixel; coverage 0 leaves the old environment path untouched.
//  * The prefilter of the probes is shaders/probe_filter.fdg.
#pragma once
#include "engine/gfx/MetalShaderSource.h"
#include "Shaders.h"
#include <string>

namespace nemi::render::reflection_probe {

// U1 of the model shaders: NEMI_GLSL_FRAME / NEMI_MSL_FRAME plus the probe constants.
// tests/render/reflection_probes.cpp checks that the members before u_reflectionProbe are the same.
#define NEMI_GLSL_MODEL_FRAME \
    "#if defined(NEMI_REFLECTION_PROBES)\n" \
    "layout(std140) uniform U1 { mat4 u_viewProj; mat4 u_lightViewProj; mat4 u_invViewProj; vec4 u_sunDir; vec4 u_sunColor;\n" \
    "  vec4 u_skyColor; vec4 u_groundColor; vec4 u_fog; vec4 u_camPos; vec4 u_shadow; vec4 u_quality;\n" \
    "  vec4 u_trace0; vec4 u_trace1; vec4 u_trace2; vec4 u_trace3; mat4 u_sunFarViewProj; vec4 u_sunFar; vec4 u_reflectionProbe[25]; };\n" \
    "#else\n" \
    NEMI_GLSL_FRAME \
    "#endif\n"
#define NEMI_MSL_MODEL_FRAME NEMI_MSL_SOURCE( \
    "#if defined(NEMI_REFLECTION_PROBES)\n" \
    "struct U1 { float4x4 viewProj; float4x4 lightViewProj; float4x4 invViewProj; float4 sunDir; float4 sunColor;\n" \
    "  float4 skyColor; float4 groundColor; float4 fog; float4 camPos; float4 shadow; float4 quality;\n" \
    "  float4 trace0; float4 trace1; float4 trace2; float4 trace3; float4x4 sunFarViewProj; float4 sunFar; float4 reflectionProbe[25]; };\n" \
    "#else\n" \
    NEMI_MSL_FRAME \
    "#endif\n")

// Model fragment functions. [0] = (count, atlas columns, 1/width, 1/height); probe k:
// [1+3k] boxMin + intensity, [2+3k] boxMax + blend distance, [3+3k] capture position + tile.
#define NEMI_GLSL_REFLECTION_PROBES \
    "#if defined(NEMI_REFLECTION_PROBES)\n" \
    "vec3 reflectionProbeBand(vec3 d,float band,float tile){\n" \
    "    float u=fract(atan(d.z,d.x)/6.28318530718+0.5);\n" \
    "    float v=acos(clamp(d.y,-1.0,1.0))/3.14159265359;\n" \
    "    float cols=u_reflectionProbe[0].y;\n" \
    "    float ty=floor((tile+0.5)/cols),tx=tile-ty*cols;\n" \
    "    vec2 px=vec2(tx*130.0+1.0+u*128.0,ty*264.0+band*66.0+1.0+v*64.0);\n" \
    "    return textureLod(REFLECTION_PROBE_ATLAS,px*u_reflectionProbe[0].zw,0.0).rgb;\n" \
    "}\n" \
    "float reflectionProbeWeight(vec3 p,vec3 mn,vec3 mx,float blend){\n" \
    "    float d=length(max(max(mn-p,p-mx),vec3(0.0)));\n" \
    "    if(d<=0.0)return 1.0;\n" \
    "    return blend<=0.0?0.0:clamp(1.0-d/blend,0.0,1.0);\n" \
    "}\n" \
    "vec3 reflectionProbeDirection(vec3 p,vec3 R,vec3 mn,vec3 mx,vec3 c,float rough){\n" \
    "    vec3 r=vec3(abs(R.x)<1e-6?(R.x<0.0?-1e-6:1e-6):R.x,abs(R.y)<1e-6?(R.y<0.0?-1e-6:1e-6):R.y,abs(R.z)<1e-6?(R.z<0.0?-1e-6:1e-6):R.z);\n" \
    "    vec3 tf=max((mx-p)/r,(mn-p)/r);\n" \
    "    float t=max(min(min(tf.x,tf.y),tf.z),0.0);\n" \
    "    vec3 d=p+R*t-c;float len=length(d);\n" \
    "    d=len>1e-5?d/len:R;\n" \
    "    float a=clamp(rough,0.0,1.0);vec3 m=d+(R-d)*(a*a);float ml=length(m);\n" \
    "    return ml>1e-6?m/ml:R;\n" \
    "}\n" \
    "vec3 reflectionProbeSpecular(vec3 p,vec3 R,float rough,out float total){\n" \
    "    vec3 sum=vec3(0.0);total=0.0;\n" \
    "    int count=int(u_reflectionProbe[0].x+0.5);\n" \
    "    float band=clamp(rough,0.0,1.0)*3.0,lo=floor(band),hi=min(lo+1.0,3.0),f=band-lo;\n" \
    "    for(int i=0;i<8;++i){\n" \
    "        if(i>=count||total>=1.0)break;\n" \
    "        vec4 a=u_reflectionProbe[1+i*3],b=u_reflectionProbe[2+i*3],c=u_reflectionProbe[3+i*3];\n" \
    "        float w=reflectionProbeWeight(p,a.xyz,b.xyz,b.w)*(1.0-total);\n" \
    "        if(w<=0.0)continue;\n" \
    "        vec3 d=reflectionProbeDirection(p,R,a.xyz,b.xyz,c.xyz,rough);\n" \
    "        sum+=mix(reflectionProbeBand(d,lo,c.w),reflectionProbeBand(d,hi,c.w),f)*(a.w*w);\n" \
    "        total+=w;\n" \
    "    }\n" \
    "    return total>0.0?sum/total:vec3(0.0);\n" \
    "}\n" \
    "#endif\n"

#define NEMI_MSL_REFLECTION_PROBES NEMI_MSL_SOURCE( \
    "#if defined(NEMI_REFLECTION_PROBES) && !defined(NEMI_ICB_PBR)\n" \
    "static float3 reflectionProbeBand(constant U1& f,texture2d<float> atlas,float3 d,float band,float tile){\n" \
    "    constexpr sampler smp(coord::normalized,address::clamp_to_edge,filter::linear);\n" \
    "    float u=fract(atan2(d.z,d.x)/6.28318530718f+0.5f);\n" \
    "    float v=acos(clamp(d.y,-1.0f,1.0f))/3.14159265359f;\n" \
    "    float cols=f.reflectionProbe[0].y;\n" \
    "    float ty=floor((tile+0.5f)/cols),tx=tile-ty*cols;\n" \
    "    float2 px=float2(tx*130.0f+1.0f+u*128.0f,ty*264.0f+band*66.0f+1.0f+v*64.0f);\n" \
    "    return atlas.sample(smp,px*f.reflectionProbe[0].zw,level(0.0f)).rgb;\n" \
    "}\n" \
    "static float reflectionProbeWeight(float3 p,float3 mn,float3 mx,float blend){\n" \
    "    float d=length(max(max(mn-p,p-mx),float3(0.0f)));\n" \
    "    if(d<=0.0f)return 1.0f;\n" \
    "    return blend<=0.0f?0.0f:clamp(1.0f-d/blend,0.0f,1.0f);\n" \
    "}\n" \
    "static float3 reflectionProbeDirection(float3 p,float3 R,float3 mn,float3 mx,float3 c,float rough){\n" \
    "    float3 r=float3(abs(R.x)<1e-6f?(R.x<0.0f?-1e-6f:1e-6f):R.x,abs(R.y)<1e-6f?(R.y<0.0f?-1e-6f:1e-6f):R.y,abs(R.z)<1e-6f?(R.z<0.0f?-1e-6f:1e-6f):R.z);\n" \
    "    float3 tf=max((mx-p)/r,(mn-p)/r);\n" \
    "    float t=max(min(min(tf.x,tf.y),tf.z),0.0f);\n" \
    "    float3 d=p+R*t-c;float len=length(d);\n" \
    "    d=len>1e-5f?d/len:R;\n" \
    "    float a=clamp(rough,0.0f,1.0f);float3 m=d+(R-d)*(a*a);float ml=length(m);\n" \
    "    return ml>1e-6f?m/ml:R;\n" \
    "}\n" \
    "static float3 reflectionProbeSpecular(constant U1& f,texture2d<float> atlas,float3 p,float3 R,float rough,thread float& total){\n" \
    "    float3 sum=float3(0.0f);total=0.0f;\n" \
    "    int count=int(f.reflectionProbe[0].x+0.5f);\n" \
    "    float band=clamp(rough,0.0f,1.0f)*3.0f,lo=floor(band),hi=min(lo+1.0f,3.0f),fr=band-lo;\n" \
    "    for(int i=0;i<8;++i){\n" \
    "        if(i>=count||total>=1.0f)break;\n" \
    "        float4 a=f.reflectionProbe[1+i*3],b=f.reflectionProbe[2+i*3],c=f.reflectionProbe[3+i*3];\n" \
    "        float w=reflectionProbeWeight(p,a.xyz,b.xyz,b.w)*(1.0f-total);\n" \
    "        if(w<=0.0f)continue;\n" \
    "        float3 d=reflectionProbeDirection(p,R,a.xyz,b.xyz,c.xyz,rough);\n" \
    "        sum+=mix(reflectionProbeBand(f,atlas,d,lo,c.w),reflectionProbeBand(f,atlas,d,hi,c.w),fr)*(a.w*w);\n" \
    "        total+=w;\n" \
    "    }\n" \
    "    return total>0.0f?sum/total:float3(0.0f);\n" \
    "}\n" \
    "#endif\n")

// GLSL sampler declaration of the atlas at `slot`, prepended to the model fragment source: the RHI
// (GL binding by name, Vulkan source translator) needs the literal name "tex<slot>".
inline std::string glslAtlasDeclaration(int slot) {
    const std::string name = "tex" + std::to_string(slot);
    return "uniform highp sampler2D " + name + ";\n#define REFLECTION_PROBE_ATLAS " + name + "\n";
}
inline std::string defines(int slot) {
    return "#define NEMI_REFLECTION_PROBES 1\n#define REFLECTION_PROBE_SLOT " + std::to_string(slot) + "\n";
}

} // namespace nemi::render::reflection_probe
