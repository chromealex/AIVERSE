#pragma once
// Stage 20P3: complete 3..16-face replay. Reconstruct each of the nine
// raster rays once and reuse the winning face's base for its footprint.
#include "PrismaMacroTriangleResolveShaders.h"
#include "MacroSurfaceRayTriangleLargeResolve.h"

namespace aiverse::render::prisma {
inline const char* kMacroTriangleLargeResolveHelpers=R"(
struct SrTriangleLargeFound {
    int face; SrPlanarBase base; float reserve;
};
PF_FN SrTriangleLargeFound srTriangleLargeEmpty(){
    SrTriangleLargeFound r;r.face=-1;r.reserve=0.0;
    r.base.position=vec3(0.0);r.base.toward=vec3(0.0);r.base.uv=vec2(0.0);
    r.base.maxRay=0.0;r.base.reserve=0.0;r.base.valid=false;return r;
}
// All competitors are checked with the same conservative uncertainty
// gates as the CPU reference. Never skip a parallel/uncertain plane.
#if defined(__METAL_VERSION__)
#define SR_TRI_LARGE_FACES thread const SrTriangleFace* faces
#else
#define SR_TRI_LARGE_FACES SrTriangleFace faces[16]
#endif
PF_FN SrTriangleLargeFound srTriangleLargeLocate(SrPlanarView v,SR_TRI_LARGE_FACES,int count,
        vec2 pixel,vec2 texel,float zeroToOne,float limit){
    SrTriangleLargeFound r=srTriangleLargeEmpty();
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
    for(int i=0;i<16;++i){
        if(i>=count)break;
        SrTriangleFace f=faces[i];SrPlanarChart c=f.chart;
        float cosine=dot(toward,c.n.xyz);
        if(!(abs(cosine)>0.00001))return srTriangleLargeEmpty();
        vec3 pos=middle.xyz-toward*(dot(middle.xyz-c.origin.xyz,c.n.xyz)/cosine);
        if(!(srFinite(pos.x)&&srFinite(pos.y)&&srFinite(pos.z)))return srTriangleLargeEmpty();
        vec3 offset=pos-c.origin.xyz;
        vec2 chartUv=vec2(c.u.w,c.v.w)+vec2(dot(offset,c.u.xyz),dot(offset,c.v.xyz))/c.metric;
        float rawReserve=4.0*middle.w+0.000002*(length(middle.xyz)+length(pos)+length(c.origin.xyz)+
            (v.ray.w>0.5?0.0:length(v.ray.xyz)));
        float reserve=rawReserve/min(1.0,abs(cosine));
        if(!(srFinite(chartUv.x)&&srFinite(chartUv.y)&&srFinite(reserve)&&reserve>=0.0))return srTriangleLargeEmpty();
        float margin=reserve+0.0000001;
        if(!srPlanarInside(c,0,chartUv,-margin))continue;
        if(r.face>=0||!(reserve<limit*0.25&&cosine>=0.8&&srPlanarInside(c,0,chartUv,margin)&&
            srTriangleNormal(f,chartUv)))return srTriangleLargeEmpty();
        vec4 projected=srPlanarProject(v,pos,zeroToOne);
        vec2 error=abs(projected.xy-uv)/texel;
        float maxRay=v.ray.w>0.5?1000000.0:length(v.ray.xyz-pos);
        if(!(projected.w==1.0&&error.x<=0.002&&error.y<=0.002&&maxRay>0.0&&srFinite(maxRay)))
            return srTriangleLargeEmpty();
        r.face=i;r.reserve=reserve;r.base.position=pos;r.base.toward=toward;
        r.base.uv=chartUv;r.base.maxRay=maxRay;r.base.reserve=rawReserve;r.base.valid=true;
    }
    return r;
}
PF_FN SrTriangleQuery srTriangleLargeQuery(SrPlanarView v,SR_TRI_LARGE_FACES,int count,
        vec2 pixel,vec2 texel,float zeroToOne,float limit){
    SrTriangleQuery r;r.face=-1.0;
    vec2 extent=floor(vec2(1.0)/texel+0.5);
    if(!(pixel.x>=1.0&&pixel.y>=1.0&&pixel.x+1.0<extent.x&&pixel.y+1.0<extent.y))return r;
    SrTriangleLargeFound centre=srTriangleLargeLocate(v,faces,count,pixel,texel,zeroToOne,limit);
    if(centre.face<0||!centre.base.valid)return r;
    SrPlanarBase taps[9];taps[4]=centre.base;float maxReserve=centre.reserve;
    for(int y=0;y<3;++y)for(int x=0;x<3;++x){
        int i=y*3+x;if(i==4)continue;
        SrTriangleLargeFound t=srTriangleLargeLocate(v,faces,count,pixel+vec2(float(x-1),float(y-1)),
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
    SrPlanarChart c=faces[centre.face].chart;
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
PF_FN bool srTriangleLargeReintersection(SrPlanarView a,SrPlanarView b,SR_TRI_LARGE_FACES,float faceCount,
        vec2 currentPixel,vec2 priorPixel,vec2 texel,float zeroToOne,float currentDepth,float priorDepth,float limit){
    if(!(faceCount>=3.0&&faceCount<=16.0&&floor(faceCount)==faceCount&&limit>0.0&&srFinite(limit)))return false;
    int count=int(faceCount);
    SrTriangleQuery q=srTriangleLargeQuery(a,faces,count,currentPixel,texel,zeroToOne,limit);
    if(q.face<0.0)return false;
    SrTriangleQuery p=srTriangleLargeQuery(b,faces,count,priorPixel,texel,zeroToOne,limit);
    if(p.face!=q.face)return false;
    SrPlanarChart chart=faces[int(q.face)].chart;
    SurfaceRayPairShaderResult pair=srReintersect(q.ray.chart,q.ray.toward,p.ray.chart,p.ray.toward);
    if(!(pair.match.x==5.0&&pair.match.y+pair.match.z+q.ray.reserve+p.ray.reserve<=min(pair.match.w,limit)))return false;
    return srTriangleRootDepth(a,chart,q.ray,pair.current,currentDepth,currentPixel,texel,zeroToOne)&&
        srTriangleRootDepth(b,chart,p.ray,pair.previous,priorDepth,priorPixel,texel,zeroToOne);
}
#undef SR_TRI_LARGE_FACES
)";
inline std::string macroTriangleLargeReceiverResolveBody(){
    auto body=macroPlanarReceiverResolveBody(false,uint32_t(macro::maxSurfaceRayTriangleLargeMappingRows));
    if(body.empty())return {};
    const std::string old="keep=srPlanarReintersection(ca,cb,chart,cp,base,px.xy,p0.x,depth,oldReceiver.x,pointLimit)?1.0:0.0;";
    std::string replacement="SrTriangleFace triFaces[16];\n";
    for(uint32_t i=0;i<macro::maxSurfaceRayTriangleLargeFaces;++i){
        const auto p="triLarge"+std::to_string(i)+"_";
        replacement+="triFaces["+std::to_string(i)+"]=srTriangleFace(srPlanarChart("+p+"Origin,"+p+"U,"+p+"V,"+
            p+"N,"+p+"Metric,"+p+"Corners0,"+p+"Corners1,vec4(0.0)),"+p+"N0.xyz,"+p+"N1.xyz,"+p+"N2.xyz);\n";
    }
    replacement+="keep=srTriangleLargeReintersection(ca,cb,triFaces,triLargeCount.x,cp,base,px.xy,p0.x,depth,oldReceiver.x,pointLimit)?1.0:0.0;";
    if(!replaceMacroReceiverAnchor(body,old,replacement))return {};
    return body;
}
} // namespace aiverse::render::prisma
