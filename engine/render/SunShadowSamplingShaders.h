// One virtual-shadow comparison/filter body for GLSL and MSL. Explicit
// opt-in source injection for native lit-mesh and model variants; ordinary
// shader source, sampler ABI and GLES/WebGL permutations remain unchanged.
// Host must supply current-frame verified atlas/table and the appended U1
// tail (after the existing 25 reflection-probe rows). No implicit activation.
#pragma once
#include "SunShadowSampling.h"
#include "SunShadowSelectionShaders.h"
#include <string>
#include <string_view>

namespace nemi::render::sun_vsm_sampling_shader {
inline constexpr char glslStruct[]=R"(
struct SunVsmSampleU {
    vec4 right,up,towardsSun,depthRange,source,layoutInfo;
    vec4 windows[8];
};
)";
inline constexpr char metalStruct[]=R"(
struct SunVsmSampleU {
    float4 right,up,towardsSun,depthRange,source,layoutInfo;
    float4 windows[8];
};
)";
inline constexpr char body[]=R"(
VSM_FN int vsmPageSlot(VSM_U,ivec2 page,int level,VSM_TEXTURES){
    vec4 win=u.windows[level];
    vec2 localPage=vec2(page)-win.xy;
    if(VSM_WINDOW_MISS(localPage))return -1;
    ivec2 wrapped=(page%128+128)%128;
    ivec4 entry=ivec4(floor(VSM_TABLE(wrapped,level)*255.0+.5));
    int slot=entry.x+256*entry.y;
    if(entry.w<128||entry.z!=0||slot<0||slot>=int(u.layoutInfo.z))return -1;
    return slot;
}
VSM_FN float vsmStoredDepth(VSM_U,ivec2 local,int slot,VSM_TEXTURES){
    int columns=int(u.layoutInfo.x),rows=int(u.layoutInfo.y);
    if(columns<1||rows<1)return -1.0;
    int topRow=slot/columns;
    ivec2 physical=ivec2((slot%columns)*128+local.x,
        u.layoutInfo.w>.5?topRow*128+127-local.y:(rows-1-topRow)*128+local.y);
    float z=VSM_ATLAS(physical);
    return z>=0.0&&z<=1.0?z:-1.0;
}
VSM_FN vec2 vsmReceiverGradient(VSM_U,vec3 normal){
    float range=u.depthRange.y-u.depthRange.x;
    float nz=dot(normal,u.towardsSun.xyz);
    if(abs(nz)<1.e-7||range<=0.0)return vec2(0.0);
    vec2 gradient=vec2(dot(normal,u.right.xyz),dot(normal,u.up.xyz))/nz/range;
    // Same physical receiver-plane bound as shadowAtSurfaceNear:
    // no more than 2m of depth per metre in the light plane.
    float slopeLimit=2.0/range;
    float slope=length(gradient);
    if(!VSM_FINITE(vec2(slope,range)))return vec2(0.0);
    if(slope>slopeLimit)gradient*=slopeLimit/slope;
    return gradient;
}
VSM_FN float vsmFilterLevel(VSM_U,vec2 q,float d,vec2 gradient,int level,VSM_FILTER_TEXTURES){
    // A mismatched frame packet must never sample only half a split shadow.
#if defined(VSM_SPLIT_LAYER)
    if(u.source.w!=1.0)return -1.0;
#else
    if(u.source.w!=0.0)return -1.0;
#endif
    vec4 win=u.windows[level];
    if(VSM_OUTSIDE(floor(VSM_DIV(q,win.z))-win.xy)||!(d>=0.0&&d<=1.0))return -1.0;
    vec2 center=VSM_DIV(q,win.w)-.5;
    // Keep absolute texel arithmetic within the float half-texel precision
    // envelope before converting to signed integer coordinates. Distant
    // levels outside this envelope retry coarser or use the cascade.
    if(!VSM_FINITE(center)||abs(center.x)>4194300.0||abs(center.y)>4194300.0)return -1.0;
    ivec2 base=ivec2(floor(center));
    float result=0.0,weight=0.0;
    // A 4x4 footprint spans at most 2x2 pages. Cache translations only
    // inside this filter attempt, never across levels, pixels or frames.
    // Floor signed absolute coordinates once; offsets from origin are >=0.
    ivec2 first=base-ivec2(1);
    ivec2 origin=ivec2(floor(vec2(first)/128.0));
    ivec2 firstLocal=first-origin*128;
    ivec4 slots=ivec4(-2);
#if defined(VSM_SPLIT_LAYER)
    ivec4 dynamicSlots=ivec4(-2);
#endif
    // Keep tap order, weights and per-texel depth checks unchanged.
    // Zero-weight taps do not require a page. No mixing fallback per tap.
    // GLSL division is not correctly rounded (NVIDIA Vulkan), so such a tap can get a tiny positive weight.
    for(int y=-1;y<=2;++y)for(int x=-1;x<=2;++x){
        ivec2 texel=base+ivec2(x,y);
        vec2 delta=vec2(texel)-center;
        vec2 w=max(vec2(0.0),2.0-abs(delta));
        float a=w.x*w.y;
        if(a<=1.e-4)continue;
        ivec2 local=firstLocal+ivec2(x+1,y+1);
        ivec2 offset=local/128;
        int key=offset.x+2*offset.y;
        int slot=slots[key];
        if(slot==-2){
            slot=vsmPageSlot(u,origin+offset,level,atlas,table);
            if(slot<0)return -1.0;
            slots[key]=slot;
        }
        float z=vsmStoredDepth(u,local-offset*128,slot,atlas,table);
        if(z<0.0)return -1.0;
#if defined(VSM_SPLIT_LAYER)
        int ds=dynamicSlots[key];
        if(ds==-2){
            ds=vsmPageSlot(u,origin+offset,level,dynamicAtlas,dynamicTable);
            if(ds<0)return -1.0;
            dynamicSlots[key]=ds;
        }
        float dz=vsmStoredDepth(u,local-offset*128,ds,dynamicAtlas,dynamicTable);
        if(dz<0.0)return -1.0;
        z=min(z,dz); // union before comparison and PCF, never after
#endif
        float compare=d+dot(gradient,delta*win.w);
        result+=step(compare,z)*a;weight+=a;
    }
    return weight>0.0?result/weight:-1.0;
}
VSM_FN float sunVsmVisibility(VSM_U,vec3 world,vec3 normal,float distanceToEye,
                             float footprint,VSM_FILTER_TEXTURES){
    if(u.depthRange.w<.5||!VSM_FINITE(vec4(world,footprint))||
       !VSM_FINITE(vec4(normal,distanceToEye)))return -1.0;
    float nlen=length(normal);
    float range=u.depthRange.y-u.depthRange.x;
    if(!(nlen>1.e-7&&range>0.0))return -1.0;
    normal/=nlen;
    vec3 q=vsmLight(world,u.right.xyz,u.up.xyz,u.towardsSun.xyz);
    if(q.z<u.depthRange.x||q.z>u.depthRange.y)return -1.0;
    int selected=vsmChooseLevel(q.xy,distanceToEye,footprint,u.windows);
    if(selected<0)return -1.0;
    vec2 gradient=vsmReceiverGradient(u,normal);
    float k=1.0-clamp(dot(normal,u.towardsSun.xyz),0.0,1.0);
    // Bound attempts to desired level plus two coarser complete filters.
    for(int retry=0;retry<3;++retry){
        int l=selected+retry;
        if(l>=8)break;
        float texel=u.windows[l].w;
        vec3 p=vsmLight(world+normal*(texel*u.depthRange.z*(.35+k)),
                        u.right.xyz,u.up.xyz,u.towardsSun.xyz);
        float d=(u.depthRange.y-p.z)/range-.25*texel/range;
        float visibility=vsmFilterLevel(u,p.xy,d,gradient,l,VSM_FILTER_ARGS);
        if(visibility>=0.0)return visibility;
    }
    return -1.0;
}
// Exactly the same equal-depth neighbour footprint used by feedback. Use
// the current receiver clip position rather than derivatives across a
// silhouette or another virtual page. No derivative in miss branches.
VSM_FN float sunVsmFootprint(VSM_U,vec3 world,VSM_MAT vp,VSM_MAT inv){
    if(any(VSM_SMALL_SOURCE(u.source.xy)))return -1.0;
    vec4 c=vp*vec4(world,1.0);
    if(!vsmWorldValid(c))return -1.0;
    vec3 ndc=c.xyz/c.w;
    vec2 uv=ndc.xy*.5+.5;
    float depth=u.source.z>.5?ndc.z:ndc.z*.5+.5;
    if(!(depth>=0.0&&depth<1.0))return -1.0;
    vec4 h=vsmWorld(inv,uv,depth,u.source.z);
    vec4 hx=vsmWorld(inv,uv+vec2(1.0/u.source.x,0.0),depth,u.source.z);
    vec4 hy=vsmWorld(inv,uv+vec2(0.0,1.0/u.source.y),depth,u.source.z);
    if(!vsmWorldValid(h)||!vsmWorldValid(hx)||!vsmWorldValid(hy))return -1.0;
    vec2 q=vsmLight(h.xyz/h.w,u.right.xyz,u.up.xyz,u.towardsSun.xyz).xy;
    vec2 qx=vsmLight(hx.xyz/hx.w,u.right.xyz,u.up.xyz,u.towardsSun.xyz).xy;
    vec2 qy=vsmLight(hy.xyz/hy.w,u.right.xyz,u.up.xyz,u.towardsSun.xyz).xy;
    return max(length(qx-q),length(qy-q));
}
)";
inline bool once(std::string& s,std::string_view from,std::string_view to){
    const auto pos=s.find(from);
    if(pos==std::string::npos||s.find(from,pos+from.size())!=std::string::npos)return false;
    s.replace(pos,from.size(),to);return true;
}
inline std::string glslHelpers(bool dualCap=false){
    std::string s=R"(
#define VSM_FN
#define VSM_MAT mat4
#define VSM_WINDOWS vec4 windows[8]
#define VSM_FINITE(v) (!any(isnan(v))&&!any(isinf(v)))
#define VSM_OUTSIDE(v) (any(lessThan(v,vec2(1.0)))||any(greaterThanEqual(v,vec2(127.0))))
#define VSM_WINDOW_MISS(v) (any(lessThan(v,vec2(0.0)))||any(greaterThanEqual(v,vec2(128.0))))
#define VSM_SMALL_SOURCE(v) lessThan(v,vec2(1.0))
#define VSM_U SunVsmSampleU u
#define VSM_TEXTURES highp sampler2D atlas,highp sampler2DArray table
#define VSM_TABLE(p,l) texelFetch(table,ivec3(p,l),0)
#define VSM_ATLAS(p) texelFetch(atlas,p,0).r
#define VSM_DIV(a,b) ((a)/(b))
)";
    s+=dualCap?R"(
#define VSM_SPLIT_LAYER 1
#define VSM_FILTER_TEXTURES VSM_TEXTURES,highp sampler2D dynamicAtlas,highp sampler2DArray dynamicTable
#define VSM_FILTER_ARGS atlas,table,dynamicAtlas,dynamicTable
)":R"(
#define VSM_FILTER_TEXTURES VSM_TEXTURES
#define VSM_FILTER_ARGS atlas,table
)";
    s+=sun_vsm_selection_shader::source;s+=body;
    s+=R"(
#undef VSM_FN
#undef VSM_MAT
#undef VSM_WINDOWS
#undef VSM_FINITE
#undef VSM_OUTSIDE
#undef VSM_WINDOW_MISS
#undef VSM_SMALL_SOURCE
#undef VSM_U
#undef VSM_TEXTURES
#undef VSM_FILTER_TEXTURES
#undef VSM_FILTER_ARGS
#undef VSM_SPLIT_LAYER
#undef VSM_TABLE
#undef VSM_ATLAS
#undef VSM_DIV
)";
    return s;
}
inline std::string metalHelpers(bool dualCap=false){
    std::string s=R"(
#define vec2 float2
#define vec3 float3
#define vec4 float4
#define ivec2 int2
#define ivec4 int4
#define VSM_FN inline
#define VSM_MAT float4x4
#define VSM_WINDOWS constant float4* windows
#define VSM_FINITE(v) all(isfinite(v))
#define VSM_OUTSIDE(v) (any((v)<float2(1.0))||any((v)>=float2(127.0)))
#define VSM_WINDOW_MISS(v) (any((v)<float2(0.0))||any((v)>=float2(128.0)))
#define VSM_SMALL_SOURCE(v) ((v)<float2(1.0))
#define VSM_U constant SunVsmSampleU& u
#define VSM_TEXTURES depth2d<float> atlas,texture2d_array<float,access::read> table
#define VSM_TABLE(p,l) table.read(uint2(p),uint(l),0)
#define VSM_ATLAS(p) atlas.sample(sunVsmNearest,(float2(p)+.5)/(u.layoutInfo.xy*128.0),metal::level(0))
constexpr sampler sunVsmNearest(coord::normalized,address::clamp_to_edge,filter::nearest);
// MSL '/' is not correctly rounded; texel centres must match GLSL exactly,
// or a zero-weight PCF tap across a page edge demands a missing page.
#define VSM_DIV(a,b) metal::precise::divide(a,b)
)";
    s+=dualCap?R"(
#define VSM_SPLIT_LAYER 1
#define VSM_FILTER_TEXTURES VSM_TEXTURES,depth2d<float> dynamicAtlas,texture2d_array<float,access::read> dynamicTable
#define VSM_FILTER_ARGS atlas,table,dynamicAtlas,dynamicTable
)":R"(
#define VSM_FILTER_TEXTURES VSM_TEXTURES
#define VSM_FILTER_ARGS atlas,table
)";
    s+=sun_vsm_selection_shader::source;s+=body;
    s+=R"(
#undef VSM_FN
#undef VSM_MAT
#undef VSM_WINDOWS
#undef VSM_FINITE
#undef VSM_OUTSIDE
#undef VSM_WINDOW_MISS
#undef VSM_SMALL_SOURCE
#undef VSM_U
#undef VSM_TEXTURES
#undef VSM_FILTER_TEXTURES
#undef VSM_FILTER_ARGS
#undef VSM_SPLIT_LAYER
#undef VSM_TABLE
#undef VSM_ATLAS
#undef VSM_DIV
#undef vec2
#undef vec3
#undef vec4
#undef ivec2
#undef ivec4
)";
    return s;
}

} // namespace nemi::render::sun_vsm_sampling_shader
