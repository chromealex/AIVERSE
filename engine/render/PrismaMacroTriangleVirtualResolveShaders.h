#pragma once
// Stage 20P4b: bounded stackless virtual-page traversal.
#include "PrismaMacroTriangleResolveShaders.h"
#include "MacroSurfaceRayVirtualPage.h"

namespace aiverse::render::prisma {
inline const char* kMacroTriangleVirtualResolveHelpers=R"(
struct SrVirtualFound {
    int face; SrPlanarBase base; float reserve;
};
PF_FN SrVirtualFound srVirtualEmpty(){
    SrVirtualFound r;r.face=-1;r.reserve=0.0;
    r.base.position=vec3(0.0);r.base.toward=vec3(0.0);r.base.uv=vec2(0.0);
    r.base.maxRay=0.0;r.base.reserve=0.0;r.base.valid=false;return r;
}
// Exact integer fetches from an immutable uploaded page.
#if defined(__METAL_VERSION__)
#define SR_VIRTUAL_PAGE texture2d<float> page
PF_FN vec4 srVirtualFetch(SR_VIRTUAL_PAGE,int i){return page.read(uint2(i%64,i/64),0);}
#else
#define SR_VIRTUAL_PAGE sampler2D page
PF_FN vec4 srVirtualFetch(SR_VIRTUAL_PAGE,int i){return texelFetch(page,ivec2(i%64,i/64),0);}
#endif
PF_FN SrTriangleFace srVirtualFace(SR_VIRTUAL_PAGE,int face){
    int i=2+face*10;
    SrPlanarChart c=srPlanarChart(srVirtualFetch(page,i),srVirtualFetch(page,i+1),srVirtualFetch(page,i+2),
        srVirtualFetch(page,i+3),srVirtualFetch(page,i+4),srVirtualFetch(page,i+5),srVirtualFetch(page,i+6),vec4(0.0));
    return srTriangleFace(c,srVirtualFetch(page,i+7).xyz,srVirtualFetch(page,i+8).xyz,srVirtualFetch(page,i+9).xyz);
}
// All face planes must have a positive incidence lower bound. Bound
// every plane intersection's magnitude and the existing per-face
// incidence-conditioned reserve. Reject wide/cancelled domains instead
// of pruning from an unverified margin. Engineering precision guard.
PF_FN float srVirtualSlack(vec4 header,vec4 cone,SrPlanarView v,vec4 middle,vec3 toward){
    float len=length(toward),incidence=dot(toward,cone.xyz)-len*cone.w-0.00001;
    float m=length(middle.xyz),eye=v.ray.w>0.5?0.0:length(v.ray.xyz),o=header.z;
    if(!(len>=0.999&&len<=1.001&&incidence>=0.5&&m<=1.0&&eye<=1.0&&o>=0.0&&o<=1.001&&
         header.w>=0.0&&srFinite(header.w)&&cone.w>=0.0))return -1.0;
    float posBound=m+2.01*(m+o)+0.000001;
    float reserve=(4.0*middle.w+0.000002*(m+posBound+o+eye))/incidence;
    float slack=0.000016*(0.001+m+posBound+o+eye+header.w);
    if(!(reserve>=0.0&&slack>=0.0&&reserve+slack+0.0000001<0.00005))return -1.0;
    return slack;
}
PF_FN bool srVirtualLineMiss(vec3 lo,vec3 hi,vec3 middle,vec3 toward,float slack){
    vec3 centre=(lo+hi)*0.5-middle,halfBox=(hi-lo)*0.5;
    vec3 d=abs(toward),s=abs(cross(centre,toward));
    vec3 r=vec3(halfBox.y*d.z+halfBox.z*d.y,halfBox.z*d.x+halfBox.x*d.z,halfBox.x*d.y+halfBox.y*d.x);
    return s.x>r.x+slack||s.y>r.y+slack||s.z>r.z+slack;
}
#if defined(__METAL_VERSION__)
__attribute__((noinline))
#endif
PF_FN SrVirtualFound srVirtualLocate(SrPlanarView v,SR_VIRTUAL_PAGE,vec4 header,vec4 cone,
        vec2 pixel,vec2 texel,float zeroToOne,float limit){
    SrVirtualFound r=srVirtualEmpty();
    vec2 uv=(pixel+vec2(0.5))*texel;
    vec4 middle=macroReceiverPointUnproject(uv,0.5,zeroToOne,v.i0,v.i1,v.i2,v.i3);
    if(!(middle.w>=0.0))return r;
    vec3 toward=v.ray.xyz;
    if(v.ray.w<0.5){
        vec3 d=v.ray.xyz-middle.xyz;float len=length(d);
        if(!(len>0.000001&&srFinite(len)))return r;
        #if defined(__METAL_VERSION__)
        toward=d*metal::precise::divide(1.0,len);
#else
        toward=d*(1.0/len);
#endif
    }
    float slack=srVirtualSlack(header,cone,v,middle,toward);
    if(!(slack>=0.0))return r;
    int faces=int(header.x),nodes=int(header.y),node=0,leafVisits=0;
#if defined(__METAL_VERSION__)
#pragma clang loop unroll(disable)
#endif
    for(int visit=0;visit<64;++visit){
        if(node==nodes)break;
        int nodeTexel=2+10*faces+2*node;
        vec4 a=srVirtualFetch(page,nodeTexel),b=srVirtualFetch(page,nodeTexel+1);
        if(!(a.w>float(node)&&a.w<=float(nodes)&&floor(a.w)==a.w&&b.w>=0.0&&b.w<=float(faces)&&
            floor(b.w)==b.w&&a.x<=b.x&&a.y<=b.y&&a.z<=b.z&&srFinite(a.x)&&srFinite(a.y)&&srFinite(a.z)&&
            srFinite(b.x)&&srFinite(b.y)&&srFinite(b.z)))return srVirtualEmpty();
        int skip=int(a.w);
        if(srVirtualLineMiss(a.xyz,b.xyz,middle.xyz,toward,slack)){node=skip;continue;}
        if(b.w==0.0){if(skip<=node+2)return srVirtualEmpty();++node;continue;}
        if(skip!=node+1||++leafVisits>16)return srVirtualEmpty();
        int i=int(b.w)-1;node=skip;
        SrTriangleFace f=srVirtualFace(page,i);SrPlanarChart c=f.chart;
        float cosine=dot(toward,c.n.xyz);
        if(!(abs(cosine)>0.00001))return srVirtualEmpty();
        vec3 pos=middle.xyz-toward*(dot(middle.xyz-c.origin.xyz,c.n.xyz)/cosine);
        if(!(srFinite(pos.x)&&srFinite(pos.y)&&srFinite(pos.z)))return srVirtualEmpty();
        vec3 offset=pos-c.origin.xyz;
        vec2 chartUv=vec2(c.u.w,c.v.w)+vec2(dot(offset,c.u.xyz),dot(offset,c.v.xyz))/c.metric;
        float rawReserve=4.0*middle.w+0.000002*(length(middle.xyz)+length(pos)+length(c.origin.xyz)+
            (v.ray.w>0.5?0.0:length(v.ray.xyz)));
        float reserve=rawReserve/min(1.0,abs(cosine));
        if(!(srFinite(chartUv.x)&&srFinite(chartUv.y)&&srFinite(reserve)&&reserve>=0.0&&reserve+slack+0.0000001<0.00005))return srVirtualEmpty();
        float margin=reserve+0.0000001;
        if(!srPlanarInside(c,0,chartUv,-margin))continue;
        if(r.face>=0||!(reserve<limit*0.25&&cosine>=0.8&&srPlanarInside(c,0,chartUv,margin)&&
            srTriangleNormal(f,chartUv)))return srVirtualEmpty();
        vec4 projected=srPlanarProject(v,pos,zeroToOne);
        vec2 error=abs(projected.xy-uv)/texel;
        float maxRay=v.ray.w>0.5?1000000.0:length(v.ray.xyz-pos);
        if(!(projected.w==1.0&&error.x<=0.002&&error.y<=0.002&&maxRay>0.0&&srFinite(maxRay)))
            return srVirtualEmpty();
        r.face=i;r.reserve=reserve;r.base.position=pos;r.base.toward=toward;
        r.base.uv=chartUv;r.base.maxRay=maxRay;r.base.reserve=rawReserve;r.base.valid=true;
    }
    // Never use a partial traversal, even if a candidate was found.
    if(node!=nodes)return srVirtualEmpty();
    return r;
}
#if defined(__METAL_VERSION__)
__attribute__((noinline))
#endif
PF_FN SrTriangleQuery srVirtualQuery(SrPlanarView v,SR_VIRTUAL_PAGE,vec4 header,vec4 cone,
        vec2 pixel,vec2 texel,float zeroToOne,float limit){
    SrTriangleQuery r;r.face=-1.0;
    vec2 extent=floor(vec2(1.0)/texel+0.5);
    if(!(pixel.x>=1.0&&pixel.y>=1.0&&pixel.x+1.0<extent.x&&pixel.y+1.0<extent.y))return r;
    SrVirtualFound centre=srVirtualLocate(v,page,header,cone,pixel,texel,zeroToOne,limit);
    if(centre.face<0||!centre.base.valid)return r;
    SrPlanarBase taps[9];taps[4]=centre.base;float maxReserve=centre.reserve;
#if defined(__METAL_VERSION__)
#pragma clang loop unroll(disable)
#endif
    for(int i=0;i<9;++i){
        if(i==4)continue;
        int x=i%3,y=i/3;
        SrVirtualFound t=srVirtualLocate(v,page,header,cone,pixel+vec2(float(x-1),float(y-1)),
            texel,zeroToOne,limit);
        if(t.face!=centre.face||!t.base.valid)return r;
        taps[i]=t.base;maxReserve=max(maxReserve,t.reserve);
    }
    float footprint=0.0;
    for(int y=0;y<3;++y)for(int x=0;x<3;++x){
        int i=y*3+x;
        if(x<2)footprint=max(footprint,length(taps[i].position-taps[i+1].position)+taps[i].reserve+taps[i+1].reserve);
        if(y<2)footprint=max(footprint,length(taps[i].position-taps[i+3].position)+taps[i].reserve+taps[i+3].reserve);
    }
    SrTriangleFace face=srVirtualFace(page,centre.face);SrPlanarChart c=face.chart;
    SrPlanarQuery q;
    q.chart=vec4(centre.base.uv,footprint,centre.base.maxRay);
    q.toward=vec4(dot(centre.base.toward,c.u.xyz),dot(centre.base.toward,c.v.xyz),
        dot(centre.base.toward,c.n.xyz),0.0);
    if(!srPairValid(q.chart,q.toward)||!srPairResolved(q.chart,q.toward))return r;
    q.chart.z+=2.0*maxReserve;q.reserve=max(centre.base.reserve,centre.reserve);
    if(!srPairValid(q.chart,q.toward)||!srPairResolved(q.chart,q.toward))return r;
    q.base=centre.base.position;q.worldToward=centre.base.toward;q.valid=true;
    r.face=float(centre.face);r.ray=q;return r;
}
#if defined(__METAL_VERSION__)
__attribute__((noinline))
#endif
PF_FN bool srVirtualReintersection(SrPlanarView a,SrPlanarView b,SR_VIRTUAL_PAGE,vec4 info,
        vec2 currentPixel,vec2 priorPixel,vec2 texel,float zeroToOne,float currentDepth,float priorDepth,float limit){
    if(!(info.x>=3.0&&info.x<=128.0&&floor(info.x)==info.x&&info.y==2.0*info.x-1.0&&
         info.z==64.0&&info.w>=1.0&&info.w<=28.0&&floor(info.w)==info.w&&
         2.0+10.0*info.x+2.0*info.y<=info.z*info.w&&limit>0.0&&srFinite(limit)))return false;
    vec4 header=srVirtualFetch(page,0),cone=srVirtualFetch(page,1);
    if(header.x!=info.x||header.y!=info.y)return false;
    SrTriangleQuery q=srVirtualQuery(a,page,header,cone,currentPixel,texel,zeroToOne,limit);
    if(q.face<0.0)return false;
    SrTriangleQuery p=srVirtualQuery(b,page,header,cone,priorPixel,texel,zeroToOne,limit);
    if(p.face!=q.face)return false;
    SrTriangleFace face=srVirtualFace(page,int(q.face));SrPlanarChart chart=face.chart;
    SurfaceRayPairShaderResult pair=srReintersect(q.ray.chart,q.ray.toward,p.ray.chart,p.ray.toward);
    if(!(pair.match.x==5.0&&pair.match.y+pair.match.z+q.ray.reserve+p.ray.reserve<=min(pair.match.w,limit)))return false;
    return srTriangleRootDepth(a,chart,q.ray,pair.current,currentDepth,currentPixel,texel,zeroToOne)&&
        srTriangleRootDepth(b,chart,p.ray,pair.previous,priorDepth,priorPixel,texel,zeroToOne);
}
#undef SR_VIRTUAL_PAGE
)";
inline std::string macroTriangleVirtualReceiverResolveBody(){
    auto body=macroPlanarReceiverResolveBody();
    if(body.empty())return {};
    const std::string old="keep=srPlanarReintersection(ca,cb,chart,cp,base,px.xy,p0.x,depth,oldReceiver.x,pointLimit)?1.0:0.0;";
    if(!replaceMacroReceiverAnchor(body,old,
        "keep=srVirtualReintersection(ca,cb,tex7,triVirtualInfo,cp,base,px.xy,p0.x,depth,oldReceiver.x,pointLimit)?1.0:0.0;"))return {};
    return body;
}
} // namespace aiverse::render::prisma
