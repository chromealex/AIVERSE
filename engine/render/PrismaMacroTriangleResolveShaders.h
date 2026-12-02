#pragma once
// Stage 20P2: native owner/route/schedule gates are the existing planar
// consumer. Upgrade only its pair predicate to complete two-face replay.
#include "PrismaMacroPlanarResolveShaders.h"
#include "MacroSurfaceRayTriangleResolve.h"

namespace aiverse::render::prisma {
inline const char* kMacroTriangleResolveHelpers=R"(
struct SrTriangleFace { SrPlanarChart chart; vec3 n0,n1,n2; };
PF_FN SrTriangleFace srTriangleFace(SrPlanarChart chart,vec3 n0,vec3 n1,vec3 n2){
    SrTriangleFace f;f.chart=chart;f.n0=n0;f.n1=n1;f.n2=n2;return f;
}
PF_FN bool srTriangleNormal(SrTriangleFace f,vec2 uv){
    vec2 a=f.chart.c0.xy,b=f.chart.c0.zw,d=f.chart.c1.xy;
    float area=srPlanarSide(a,b,d);
    if(!(srFinite(area)&&abs(area)>0.00000001))return false;
    float wa=srPlanarSide(b,d,uv)/area,wb=srPlanarSide(d,a,uv)/area,wc=1.0-wa-wb;
    if(!(wa>=0.0&&wb>=0.0&&wc>=0.0&&wa<=1.0&&wb<=1.0&&wc<=1.0))return false;
    vec3 n=f.n0*wa+f.n1*wb+f.n2*wc;float len=length(n);
    return len>0.000001&&srFinite(len)&&dot(f.chart.n.xyz,n/len)>=0.995;
}
// x = -1 uncertain/invalid (veto entire ray), 0 outside, 1 valid.
// y = incidence-conditioned metric reconstruction reserve.
#if defined(__METAL_VERSION__)
__attribute__((noinline))
#endif
PF_FN vec2 srTriangleCandidate(SrPlanarView v,SrTriangleFace f,vec4 middle,
        vec3 toward,vec2 uv,vec2 texel,float zeroToOne,float limit){
    SrPlanarChart c=f.chart;
    float cosine=dot(toward,c.n.xyz);
    if(!(abs(cosine)>0.00001))return vec2(-1.0,0.0);
    vec3 pos=middle.xyz-toward*(dot(middle.xyz-c.origin.xyz,c.n.xyz)/cosine);
    if(!(srFinite(pos.x)&&srFinite(pos.y)&&srFinite(pos.z)))return vec2(-1.0,0.0);
    vec3 offset=pos-c.origin.xyz;
    vec2 chartUv=vec2(c.u.w,c.v.w)+vec2(dot(offset,c.u.xyz),dot(offset,c.v.xyz))/c.metric;
    float reserve=(4.0*middle.w+0.000002*(length(middle.xyz)+length(pos)+length(c.origin.xyz)+
        (v.ray.w>0.5?0.0:length(v.ray.xyz))))/min(1.0,abs(cosine));
    if(!(srFinite(chartUv.x)&&srFinite(chartUv.y)&&srFinite(reserve)&&reserve>=0.0))return vec2(-1.0,0.0);
    float margin=reserve+0.0000001;
    if(!srPlanarInside(c,0,chartUv,-margin))return vec2(0.0,0.0);
    if(!(reserve<limit*0.25&&cosine>=0.8&&srPlanarInside(c,0,chartUv,margin)&&srTriangleNormal(f,chartUv)))
        return vec2(-1.0,0.0);
    vec4 projected=srPlanarProject(v,pos,zeroToOne);
    vec2 error=abs(projected.xy-uv)/texel;
    if(!(projected.w==1.0&&error.x<=0.002&&error.y<=0.002))return vec2(-1.0,0.0);
    return vec2(1.0,reserve);
}
// Both competitors are checked even if one is behind or back-facing.
// A ray on an expanded seam, or with more than one candidate, is invalid.
#if defined(__METAL_VERSION__)
__attribute__((noinline))
#endif
PF_FN vec2 srTriangleLocate(SrPlanarView v,SrTriangleFace a,SrTriangleFace b,float faces,
        vec2 pixel,vec2 texel,float zeroToOne,float limit){
    vec2 uv=(pixel+vec2(0.5))*texel;
    vec4 middle=macroReceiverPointUnproject(uv,0.5,zeroToOne,v.i0,v.i1,v.i2,v.i3);
    if(!(middle.w>=0.0))return vec2(-1.0,0.0);
    vec3 toward=v.ray.xyz;
    if(v.ray.w<0.5){
        vec3 d=v.ray.xyz-middle.xyz;float len=length(d);
        if(!(len>0.000001&&srFinite(len)))return vec2(-1.0,0.0);
        #if defined(__METAL_VERSION__)
        toward=d*metal::precise::divide(1.0,len);
#else
        toward=d*(1.0/len);
#endif
    }
    vec2 x=srTriangleCandidate(v,a,middle,toward,uv,texel,zeroToOne,limit);
    vec2 y=vec2(0.0);
    if(faces==2.0)y=srTriangleCandidate(v,b,middle,toward,uv,texel,zeroToOne,limit);
    if(x.x<0.0||y.x<0.0||x.x+y.x!=1.0)return vec2(-1.0,0.0);
    return x.x==1.0?vec2(0.0,x.y):vec2(1.0,y.y);
}
struct SrTriangleQuery { float face; SrPlanarQuery ray; };
#if defined(__METAL_VERSION__)
__attribute__((noinline))
#endif
PF_FN SrTriangleQuery srTriangleQuery(SrPlanarView v,SrTriangleFace a,SrTriangleFace b,float faces,
        vec2 pixel,vec2 texel,float zeroToOne,float limit){
    SrTriangleQuery r;r.face=-1.0;
    vec2 extent=floor(vec2(1.0)/texel+0.5);
    if(!(pixel.x>=1.0&&pixel.y>=1.0&&pixel.x+1.0<extent.x&&pixel.y+1.0<extent.y))return r;
    vec2 centre=srTriangleLocate(v,a,b,faces,pixel,texel,zeroToOne,limit);
    if(centre.x<0.0)return r;
    float maxReserve=centre.y;
    #if defined(__METAL_VERSION__)
#pragma clang loop unroll(disable)
#endif
    for(int tap=0;tap<9;++tap){
        int x=tap%3-1,y=tap/3-1;
        if(x==0&&y==0)continue;
        vec2 q=srTriangleLocate(v,a,b,faces,pixel+vec2(float(x),float(y)),texel,zeroToOne,limit);
        if(q.x!=centre.x)return r;
        maxReserve=max(maxReserve,q.y);
    }
    SrPlanarChart chart=a.chart;
    if(centre.x==1.0)chart=b.chart;
    SrPlanarQuery q=srPlanarQuery(v,chart,pixel,texel,zeroToOne,limit);
    if(!q.valid)return r;
    q.reserve=max(q.reserve,centre.y);q.chart.z+=2.0*maxReserve;
    if(!srPairValid(q.chart,q.toward)||!srPairResolved(q.chart,q.toward))return r;
    r.face=centre.x;r.ray=q;return r;
}
PF_FN bool srTriangleRootDepth(SrPlanarView v,SrPlanarChart c,SrPlanarQuery q,SurfaceRayShaderResult hit,
        float actual,vec2 pixel,vec2 texel,float zeroToOne){
    if(!srPairRoot(hit))return false;
    vec2 hitUv=q.chart.xy+q.toward.xy*hit.hit.x/srMetric();
    if(!(srFinite(hitUv.x)&&srFinite(hitUv.y)&&srPlanarInside(c,0,hitUv,q.reserve+hit.normal.w+0.0000001)))return false;
    return srPlanarRootDepth(v,q,hit,actual,pixel,texel,zeroToOne);
}
PF_FN bool srTriangleReintersection(SrPlanarView a,SrPlanarView b,SrTriangleFace f0,SrTriangleFace f1,float faces,
        vec2 currentPixel,vec2 priorPixel,vec2 texel,float zeroToOne,float currentDepth,float priorDepth,float limit){
    if(!((faces==1.0||faces==2.0)&&limit>0.0&&srFinite(limit)))return false;
    SrTriangleQuery q=srTriangleQuery(a,f0,f1,faces,currentPixel,texel,zeroToOne,limit);
    if(q.face<0.0)return false;
    SrTriangleQuery p=srTriangleQuery(b,f0,f1,faces,priorPixel,texel,zeroToOne,limit);
    if(p.face!=q.face)return false;
    SrPlanarChart chart=f0.chart;
    if(q.face==1.0)chart=f1.chart;
    SurfaceRayPairShaderResult pair=srReintersect(q.ray.chart,q.ray.toward,p.ray.chart,p.ray.toward);
    if(!(pair.match.x==5.0&&pair.match.y+pair.match.z+q.ray.reserve+p.ray.reserve<=min(pair.match.w,limit)))return false;
    return srTriangleRootDepth(a,chart,q.ray,pair.current,currentDepth,currentPixel,texel,zeroToOne)&&
        srTriangleRootDepth(b,chart,p.ray,pair.previous,priorDepth,priorPixel,texel,zeroToOne);
}
)";
inline std::string macroTriangleReceiverResolveBody(){
    auto body=macroPlanarReceiverResolveBody();
    if(body.empty())return {};
    const std::string old="keep=srPlanarReintersection(ca,cb,chart,cp,base,px.xy,p0.x,depth,oldReceiver.x,pointLimit)?1.0:0.0;";
    const std::string replacement=R"(SrTriangleFace f0=srTriangleFace(chart,triFirstN0.xyz,triFirstN1.xyz,triFirstN2.xyz);
                            SrPlanarChart c1=srPlanarChart(triOrigin,triU,triV,triN,triMetric,triCorners0,triCorners1,vec4(0.0));
                            SrTriangleFace f1=srTriangleFace(c1,triSecondN0.xyz,triSecondN1.xyz,triSecondN2.xyz);
                            keep=srTriangleReintersection(ca,cb,f0,f1,triFirstN0.w,cp,base,px.xy,p0.x,depth,oldReceiver.x,pointLimit)?1.0:0.0;)";
    if(!replaceMacroReceiverAnchor(body,old,replacement))return {};
    return body;
}
} // namespace aiverse::render::prisma
