#pragma once
#include "VirtualShadowSurfaceLights.h"
#include "VirtualShadowLocalSamplingShaders.h"
#include <string>
#include <string_view>

namespace aiverse::render::local_vsm_surface_shader {
inline bool replace(std::string& s,std::string_view a,std::string_view b){
    auto i=s.find(a);
    if(i==std::string::npos||s.find(a,i+a.size())!=std::string::npos)return false;
    s.replace(i,a.size(),b);return true;
}
inline constexpr char body[]=R"(
LSS_FN float localSurfaceSpotFallback(LSS_U,vec3 world){
    vec4 h=LSS_SPOTVP*vec4(world,1.0);
    if(!(h.w>0.0))return 1.0;
    vec3 q=h.xyz/h.w;
    vec2 uv=q.xy*.5+.5;
    float d=q.z*LSS_SPOTINFO.x+LSS_SPOTINFO.y-.0015;
    if(LSS_SPOTINFO.z>.5)uv.y=1.0-uv.y;
    if(LSS_OUTSIDE(uv)||!(d>=0.0&&d<=1.0))return 1.0;
    float t=LSS_SPOTINFO.w*1.5;
    return .25*(LSS_COMPARE(uv+vec2(-t,-t),d)+LSS_COMPARE(uv+vec2(t,-t),d)+
                LSS_COMPARE(uv+vec2(-t,t),d)+LSS_COMPARE(uv+vec2(t,t),d));
}
LSS_FN vec3 localSurfaceDirect(vec3 world,vec3 n,vec3 V,float specK,LSS_U LSS_MAP_ARGS){
    vec3 sum=vec3(0.0);
    for(int i=0;i<8;++i){
        if(i>=int(LSS_INFO.x))break;
        LSS_LIGHT src=LSS_LIGHT_AT(i);
        vec3 delta=src.positionRadius.xyz-world;
        float d2=dot(delta,delta),r=src.positionRadius.w;
        if(!(d2>1e-8&&d2<r*r))continue;
        vec3 L=delta*LSS_RSQRT(d2);
        float ndl=max(dot(n,L),0.0);
        if(ndl<=0.0)continue;
        float a=1.0-d2/(r*r);a*=a;
        if(src.directionOuter.w>-1.5){
            float cone=smoothstep(src.directionOuter.w,src.energyInner.w,dot(-L,src.directionOuter.xyz));
            a*=cone*cone;
        }
        if(a<=0.0)continue;
        float visibility=1.0;
        if(src.control.y<.5){
            float mapped=-1.0;
            if(src.map.position.w>0.0)mapped=localVsmVisibility(src.map,world+n*.02,0.0,atlas,table);
            if(mapped>=0.0)visibility=mapped;
            else if(src.control.x>.5)visibility=LSS_FALLBACK(world+n*.02);
        }
        vec3 H=L+V;
        float h2=dot(H,H);
        float spec=h2>1e-8?pow(max(dot(n,H*LSS_RSQRT(h2)),0.0),40.0)*max(specK,0.0):0.0;
        sum+=src.energyInner.rgb*(a*visibility*(ndl+spec));
    }
    return max(sum,vec3(0.0));
}
)";
inline constexpr char undefines[]=R"(
#undef LSS_FN
#undef LSS_U
#undef LSS_MAP_ARGS
#undef LSS_SPOTVP
#undef LSS_SPOTINFO
#undef LSS_INFO
#undef LSS_LIGHT
#undef LSS_LIGHT_AT
#undef LSS_RSQRT
#undef LSS_OUTSIDE
#undef LSS_COMPARE
#undef LSS_FALLBACK
)";
inline std::string glslHelpers(){
    return std::string(local_vsm_sampling_shader::glslStruct)+local_vsm_sampling_shader::glslHelpers()+R"(
struct LocalSurfaceLight {
    vec4 positionRadius,energyInner,directionOuter,control;
    LocalVsmSampleU map;
};
layout(std140) uniform U3 {
    mat4 localSpotVP;
    vec4 localSpotInfo,localInfo;
    LocalSurfaceLight localLights[8];
};
uniform highp sampler2D tex25;
uniform highp sampler2DArray tex26;
uniform highp sampler2DShadow tex27;
#define LSS_FN
#define LSS_U sampler2DShadow spot
#define LSS_MAP_ARGS ,sampler2D atlas,sampler2DArray table
#define LSS_SPOTVP localSpotVP
#define LSS_SPOTINFO localSpotInfo
#define LSS_INFO localInfo
#define LSS_LIGHT LocalSurfaceLight
#define LSS_LIGHT_AT(i) localLights[i]
#define LSS_RSQRT(x) inversesqrt(x)
#define LSS_OUTSIDE(v) (any(lessThan(v,vec2(0.0)))||any(greaterThan(v,vec2(1.0))))
#define LSS_COMPARE(uv,d) texture(spot,vec3(uv,d))
#define LSS_FALLBACK(w) localSurfaceSpotFallback(spot,w)
)"+body+undefines;
}
inline std::string metalHelpers(){
    return std::string(local_vsm_sampling_shader::metalStruct)+local_vsm_sampling_shader::metalHelpers()+R"(
struct LocalSurfaceLight {
    float4 positionRadius,energyInner,directionOuter,control;
    LocalVsmSampleU map;
};
struct LocalSurfaceU {
    float4x4 spotVP;
    float4 spotInfo,info;
    LocalSurfaceLight lights[8];
};
#define vec2 float2
#define vec3 float3
#define vec4 float4
#define LSS_FN inline
#define LSS_U constant LocalSurfaceU& u,depth2d<float> spot,sampler spotSampler
#define LSS_MAP_ARGS ,depth2d<float> atlas,texture2d_array<float,access::read> table
#define LSS_SPOTVP u.spotVP
#define LSS_SPOTINFO u.spotInfo
#define LSS_INFO u.info
#define LSS_LIGHT constant LocalSurfaceLight&
#define LSS_LIGHT_AT(i) u.lights[i]
#define LSS_RSQRT(x) rsqrt(x)
#define LSS_OUTSIDE(v) (any((v)<float2(0.0))||any((v)>float2(1.0)))
#define LSS_COMPARE(uv,d) spot.sample_compare(spotSampler,uv,d)
#define LSS_FALLBACK(w) localSurfaceSpotFallback(u,spot,spotSampler,w)
)"+body+undefines+R"(
#undef vec2
#undef vec3
#undef vec4
)";
}
inline bool injectMesh(std::string& fs,std::string& msl){
    auto g=fs,m=msl;
    const std::string anchor="float ambientVisibility;vec3 local=dynamicLightAmbient(v_wpos,n,V,u_params.y,ambientVisibility);";
    const std::string native="float ambientVisibility;float3 local=dynamicLightAmbient(l,tex1,s1,in.wpos,n,V,u.params.y,ambientVisibility);";
    if(!replace(g,"void main() {",glslHelpers()+"\nvoid main() {")||
       !replace(g,anchor,"float ambientVisibility=interiorSky(v_wpos,n);vec3 local=localSurfaceDirect(v_wpos,n,V,u_params.y,tex27,tex25,tex26);")||
       !replace(m,"fragment float4 fs_main(VOut in [[stage_in]],",metalHelpers()+"\nfragment float4 fs_main(VOut in [[stage_in]],")||
       !replace(m,"depth2d<float> tex24 [[texture(24)]]) {",
          "depth2d<float> tex24 [[texture(24)]], constant LocalSurfaceU& localU [[buffer(4)]], depth2d<float> tex25 [[texture(25)]], texture2d_array<float,access::read> tex26 [[texture(26)]], depth2d<float> tex27 [[texture(27)]], sampler s27 [[sampler(27)]]) {")||
       !replace(m,native,"float ambientVisibility=interiorSky(l,in.wpos,n);float3 local=localSurfaceDirect(in.wpos,n,V,u.params.y,localU,tex27,s27,tex25,tex26);"))return false;
    fs.swap(g);msl.swap(m);return true;
}
} // namespace aiverse::render::local_vsm_surface_shader
