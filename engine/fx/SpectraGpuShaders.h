// SpectraFX billboards that the vertex shader makes of one 40-byte record for each particle.
// The records come from engine/compute/shaders/emitter.fdg.
#pragma once
#include "engine/gfx/MetalShaderSource.h"
namespace nemi::spectra::shaders {

// Metal indexed-instanced billboard expansion. Buffer 0 is the compact
// compute-written record stream, not a vertex descriptor attribute stream.
// NEMI_MSL_SOURCE (engine/gfx/MetalShaderSource.h): "" in web / size-optimised non-Apple builds
inline constexpr const char* kProceduralBillboardMetal=NEMI_MSL_SOURCE(R"MSL(
#include <metal_stdlib>
using namespace metal;
struct Record { float x,y,z,u,v; uint rgba; float g0,g1,g2,g3; };
struct U0 { float4x4 viewProj; float4 fog,camPos,params,right,up; float4 sourceKeys[16],sourceTints[16]; };
struct VOut { float4 pos [[position]]; float2 uv; half4 col; };
vertex VOut vs_main(uint vertexIndex [[vertex_id]],uint instance [[instance_id]],
                    device const Record* records [[buffer(0)]],
                    constant U0& u [[buffer(1)]]) {
    const Record p=records[instance];
    const float2 corners[4]={float2(-1,-1),float2(1,-1),float2(1,1),float2(-1,1)};
    const float2 uv[4]={float2(0,1),float2(1,1),float2(1,0),float2(0,0)};
    const uint j=vertexIndex&3u;
    const float3 at=float3(p.x,p.y,p.z)+p.u*(u.right.xyz*corners[j].x+u.up.xyz*corners[j].y);
    float4 c=float4(float(p.rgba&255u),float((p.rgba>>8)&255u),
                    float((p.rgba>>16)&255u),float((p.rgba>>24)&255u))/255.0f;
    const float4 key=float4(p.g0,p.g1,p.g2,p.g3);
    if(u.params.w<0.0f)c*=u.sourceTints[0];
    else for(uint i=0u;i<min(uint(u.params.w),16u);++i)
        if(all(key==u.sourceKeys[i])){c*=u.sourceTints[i];break;}
    VOut o;o.pos=u.viewProj*float4(at,1.0f);o.uv=uv[j];
    const float f=1.0f-exp(-length(at-u.camPos.xyz)*u.fog.w);
    c.rgb=mix(c.rgb,mix(u.fog.rgb*mix(1.0f,c.a,u.params.y),float3(1.0f),u.params.z),f*(1.0f-u.params.x));
    c.a*=1.0f-f*u.params.x;o.col=half4(c);return o;
}
fragment half4 fs_main(VOut in [[stage_in]],constant U0& u [[buffer(1)]],
                      texture2d<half> tex0 [[texture(0)]],sampler s0 [[sampler(0)]]) {
    float4 c=float4(tex0.sample(s0,in.uv)*in.col);
#if NEMI_HDR
    if(u.params.y>0.5f)c.rgb=rtsSrgbDecode(c.rgb/max(c.a,0.0001f))*c.a;
    else c=rtsDisplay(c);
#endif
    return half4(c);
}
)MSL");

inline constexpr const char* kProceduralBillboardGLSLVertex = R"GLSL(layout(std140) uniform U0 {mat4 u_viewProj;vec4 u_fog;vec4 u_camPos;vec4 u_params;vec4 u_right;vec4 u_up;vec4 u_sourceKeys[16];vec4 u_sourceTints[16];};
layout(location=0) in vec3 a_pos;
layout(location=1) in vec2 a_size;
layout(location=2) in vec4 a_col;
layout(location=3) in highp vec4 a_sourceKey;
out mediump vec2 v_uv;
out lowp vec4 v_col;
void main(){
 const vec2 corners[4]=vec2[4](vec2(-1,-1),vec2(1,-1),vec2(1,1),vec2(-1,1));
 const vec2 uv[4]=vec2[4](vec2(0,1),vec2(1,1),vec2(1,0),vec2(0,0));
 int j=gl_VertexID&3;
 vec3 at=a_pos+a_size.x*(u_right.xyz*corners[j].x+u_up.xyz*corners[j].y);
 gl_Position=u_viewProj*vec4(at,1.0);v_uv=uv[j];
 float f=1.0-exp(-length(at-u_camPos.xyz)*u_fog.w);
 vec4 c=a_col;
 if(u_params.w<0.0)c*=u_sourceTints[0];
 else for(int i=0;i<min(int(u_params.w),16);++i)if(all(equal(a_sourceKey,u_sourceKeys[i]))){c*=u_sourceTints[i];break;}
 c.rgb=mix(c.rgb,mix(u_fog.rgb*mix(1.0,c.a,u_params.y),vec3(1.0),u_params.z),f*(1.0-u_params.x));
 c.a*=1.0-f*u_params.x;v_col=c;
}
)GLSL";
inline constexpr const char* kProceduralBillboardGLSLFragment = R"GLSL(precision mediump float;
uniform lowp sampler2D tex0;
in mediump vec2 v_uv;
in lowp vec4 v_col;
out lowp vec4 o_color;
layout(std140) uniform U0 {mat4 u_viewProj;vec4 u_fog;vec4 u_camPos;vec4 u_params;vec4 u_right;vec4 u_up;vec4 u_sourceKeys[16];vec4 u_sourceTints[16];};
void main(){
 vec4 c=texture(tex0,v_uv)*v_col;
#if NEMI_HDR
 if(u_params.y>0.5)c.rgb=rtsSrgbDecode(c.rgb/max(c.a,0.0001))*c.a;
 else c=rtsDisplay(c);
#endif
 o_color=c;
}
)GLSL";
} // namespace nemi::spectra::shaders
