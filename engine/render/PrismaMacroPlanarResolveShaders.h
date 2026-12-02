#pragma once
// Stage 20O2: graph-specialized temporal fragment consumer. Keep the
// existing receiver validation and one nearest native history texel.
// Only the selected point row is upgraded to two actual graph traces.
#include "PrismaMacroReceiverShaders.h"
#include "MacroSurfaceRayGpu.h"
#include "MacroSurfaceRayPlanarResolve.h"
#include <string_view>

namespace aiverse::render::prisma {
inline const char* kMacroPlanarResolveHelpers=R"(
struct SrPlanarView {
    vec4 p0,p1,p2,p3,i0,i1,i2,i3,ray;
};
PF_FN SrPlanarView srPlanarView(vec4 p0,vec4 p1,vec4 p2,vec4 p3,
        vec4 i0,vec4 i1,vec4 i2,vec4 i3,vec4 ray){
    SrPlanarView v;v.p0=p0;v.p1=p1;v.p2=p2;v.p3=p3;
    v.i0=i0;v.i1=i1;v.i2=i2;v.i3=i3;v.ray=ray;return v;
}
struct SrPlanarChart {
    vec4 origin,u,v,n,c0,c1,c2;
    vec2 metric;
};
PF_FN SrPlanarChart srPlanarChart(vec4 origin,vec4 u,vec4 v,vec4 n,vec4 metric,
        vec4 c0,vec4 c1,vec4 c2){
    SrPlanarChart c;c.origin=origin;c.u=u;c.v=v;c.n=n;c.c0=c0;c.c1=c1;c.c2=c2;
    c.metric=metric.xy;return c;
}
struct SrPlanarBase {
    vec3 position,toward;
    vec2 uv;
    float maxRay,reserve;
    bool valid;
};
struct SrPlanarQuery {
    vec4 chart,toward;
    vec3 base,worldToward;
    float reserve;
    bool valid;
};
PF_FN vec4 srPlanarProject(SrPlanarView v,vec3 p,float zeroToOne){
    vec4 clip=v.p0*p.x+v.p1*p.y+v.p2*p.z+v.p3;
    if(!(clip.w>0.000001&&srFinite(clip.w)&&srFinite(clip.x)&&
         srFinite(clip.y)&&srFinite(clip.z)))return vec4(0.0,0.0,1.0,0.0);
    vec2 uv=clip.xy/clip.w*0.5+0.5;
    #if defined(__METAL_VERSION__)
    float z=metal::precise::divide(clip.z,clip.w);
#else
    float z=clip.z/clip.w;
#endif
    float depth=zeroToOne>0.5?z:z*0.5+0.5;
    if(!(srFinite(uv.x)&&srFinite(uv.y)&&depth>=0.0&&depth<1.0))
        return vec4(0.0,0.0,1.0,0.0);
    return vec4(uv,depth,1.0);
}
#if defined(__METAL_VERSION__)
__attribute__((noinline))
#endif
PF_FN SrPlanarBase srPlanarBase(SrPlanarView v,SrPlanarChart c,vec2 pixel,
        vec2 texel,float zeroToOne,float limit){
    SrPlanarBase r;r.position=vec3(0.0);r.toward=vec3(0.0);r.uv=vec2(0.0);
    r.maxRay=0.0;r.reserve=0.0;r.valid=false;
    vec2 uv=(pixel+vec2(0.5))*texel;
    vec4 middle=macroReceiverPointUnproject(uv,0.5,zeroToOne,v.i0,v.i1,v.i2,v.i3);
    if(!(middle.w>=0.0))return r;
    vec3 toward=v.ray.xyz;
    if(v.ray.w<0.5){
        vec3 d=v.ray.xyz-middle.xyz;float dist=length(d);
        if(!(dist>0.000001&&srFinite(dist)))return r;
        #if defined(__METAL_VERSION__)
        toward=d*metal::precise::divide(1.0,dist);
#else
        toward=d*(1.0/dist);
#endif
    }
    float cosine=dot(toward,c.n.xyz);
    if(!(cosine>=0.8))return r;
    vec3 pos=middle.xyz-toward*(dot(middle.xyz-c.origin.xyz,c.n.xyz)/cosine);
    if(!(srFinite(pos.x)&&srFinite(pos.y)&&srFinite(pos.z)))return r;
    vec3 offset=pos-c.origin.xyz;
    vec2 chartUv=vec2(c.u.w,c.v.w)+vec2(dot(offset,c.u.xyz),dot(offset,c.v.xyz))/c.metric;
    float maxRay=v.ray.w>0.5?1000000.0:length(v.ray.xyz-pos);
    float reserve=4.0*middle.w+0.000002*(length(middle.xyz)+length(pos)+length(c.origin.xyz)+
        (v.ray.w>0.5?0.0:length(v.ray.xyz)));
    if(!(srFinite(chartUv.x)&&srFinite(chartUv.y)&&maxRay>0.0&&srFinite(maxRay)&&
         reserve>=0.0&&reserve<limit*0.25))return r;
    vec4 check=srPlanarProject(v,pos,zeroToOne);
    vec2 error=abs(check.xy-uv)/texel;
    if(!(check.w==1.0&&error.x<=0.002&&error.y<=0.002))return r;
    r.position=pos;r.toward=toward;r.uv=chartUv;r.maxRay=maxRay;r.reserve=reserve;r.valid=true;
    return r;
}
PF_FN float srPlanarSide(vec2 a,vec2 b,vec2 p){
    vec2 d=b-a,q=p-a;return d.x*q.y-d.y*q.x;
}
PF_FN bool srPlanarInside(SrPlanarChart c,int tri,vec2 uv,float margin){
    if(tri>=int(c.origin.w))return false;
    vec2 a=tri==0?c.c0.xy:c.c1.zw;
    vec2 b=tri==0?c.c0.zw:c.c2.xy;
    vec2 d=tri==0?c.c1.xy:c.c2.zw;
    vec2 o=vec2(c.u.w,c.v.w);
    a=(a-o)*c.metric;b=(b-o)*c.metric;d=(d-o)*c.metric;
    vec2 p=(uv-o)*c.metric;
    float side=srPlanarSide(a,b,d);
    if(!(srFinite(side)&&side!=0.0))return false;
    float signSide=side>0.0?1.0:-1.0;
    float la=length(b-a),lb=length(d-b),lc=length(a-d);
    return la>0.0&&lb>0.0&&lc>0.0&&signSide*srPlanarSide(a,b,p)>margin*la&&
        signSide*srPlanarSide(b,d,p)>margin*lb&&signSide*srPlanarSide(d,a,p)>margin*lc;
}
#if defined(__METAL_VERSION__)
__attribute__((noinline))
#endif
PF_FN SrPlanarQuery srPlanarQuery(SrPlanarView v,SrPlanarChart c,vec2 pixel,
        vec2 texel,float zeroToOne,float limit){
    SrPlanarQuery r;r.chart=vec4(0.0);r.toward=vec4(0.0);r.base=vec3(0.0);
    r.worldToward=vec3(0.0);r.reserve=0.0;r.valid=false;
    vec2 extent=floor(vec2(1.0)/texel+0.5);
    if(!(pixel.x>=1.0&&pixel.y>=1.0&&pixel.x+1.0<extent.x&&pixel.y+1.0<extent.y))return r;
    // The same 3x3 interior/derivative guard as the CPU reference.
    vec4 taps[9];SrPlanarBase centre;bool first=true,second=c.origin.w==2.0;
    #if defined(__METAL_VERSION__)
#pragma clang loop unroll(disable)
#endif
    for(int i=0;i<9;++i){
        int x=i%3,y=i/3;
        SrPlanarBase t=srPlanarBase(v,c,pixel+vec2(float(x-1),float(y-1)),texel,zeroToOne,limit);
        if(!t.valid)return r;
        taps[i]=vec4(t.position,t.reserve);
        if(i==4)centre=t;
        first=first&&srPlanarInside(c,0,t.uv,t.reserve+0.0000001);
        second=second&&srPlanarInside(c,1,t.uv,t.reserve+0.0000001);
    }
    if(!first&&!second)return r;
    float footprint=0.0;
    #if defined(__METAL_VERSION__)
#pragma clang loop unroll(disable)
#endif
    for(int i=0;i<9;++i){
        int x=i%3,y=i/3;
        if(x<2)footprint=max(footprint,length(taps[i].xyz-taps[i+1].xyz)+taps[i].w+taps[i+1].w);
        if(y<2)footprint=max(footprint,length(taps[i].xyz-taps[i+3].xyz)+taps[i].w+taps[i+3].w);
    }
    r.chart=vec4(centre.uv,footprint,centre.maxRay);
    r.toward=vec4(dot(centre.toward,c.u.xyz),dot(centre.toward,c.v.xyz),dot(centre.toward,c.n.xyz),0.0);
    if(!srPairValid(r.chart,r.toward)||!srPairResolved(r.chart,r.toward))return r;
    r.base=centre.position;r.worldToward=centre.toward;r.reserve=centre.reserve;r.valid=true;
    return r;
}
PF_FN bool srPlanarRootDepth(SrPlanarView v,SrPlanarQuery q,SurfaceRayShaderResult hit,
        float actual,vec2 pixel,vec2 texel,float zeroToOne){
    if(!srPairRoot(hit))return false;
    vec4 d=srPlanarProject(v,q.base+q.worldToward*hit.hit.x,zeroToOne);
    vec2 error=abs(d.xy-(pixel+vec2(0.5))*texel)/texel;
    // Both independent roots consume a projection and a ray reconstruction.
    // Keep the native two-ULP validation margin for that arithmetic instead
    // of spending it a second time when authorizing colour accumulation.
    return d.w==1.0&&error.x<=0.002&&error.y<=0.002&&d.z==actual;
}
PF_FN bool srPlanarReintersection(SrPlanarView a,SrPlanarView b,SrPlanarChart c,
        vec2 currentPixel,vec2 priorPixel,vec2 texel,float zeroToOne,float currentDepth,float priorDepth,float limit){
    if(!(limit>0.0&&srFinite(limit)))return false;
    SrPlanarQuery q=srPlanarQuery(a,c,currentPixel,texel,zeroToOne,limit);
    if(!q.valid)return false;
    SrPlanarQuery p=srPlanarQuery(b,c,priorPixel,texel,zeroToOne,limit);
    if(!p.valid)return false;
    SurfaceRayPairShaderResult pair=srReintersect(q.chart,q.toward,p.chart,p.toward);
    if(!(pair.match.x==5.0&&pair.match.y+pair.match.z+q.reserve+p.reserve<=min(pair.match.w,limit)))return false;
    // Each depth is compared against ITS OWN independently re-traced root.
    return srPlanarRootDepth(a,q,pair.current,currentDepth,currentPixel,texel,zeroToOne)&&
        srPlanarRootDepth(b,p,pair.previous,priorDepth,priorPixel,texel,zeroToOne);
}
)";
// The generated graph source is engine-owned and uses the reserved sr /
// SrPlanar identifier families. Rename whole identifiers, not substrings.
// Both graphs share the graph-independent mg morphology helpers.
inline std::string macroPlanarSecondSymbols(std::string_view source,bool uniforms=false){
    std::string out;out.reserve(source.size()+source.size()/8u);
    const auto alpha=[](char c){return (c>='a'&&c<='z')||(c>='A'&&c<='Z')||c=='_';};
    const auto digit=[](char c){return c>='0'&&c<='9';};
    for(size_t i=0;i<source.size();){
        if(!alpha(source[i])){out.push_back(source[i++]);continue;}
        size_t end=i+1;
        while(end<source.size()&&(alpha(source[end])||digit(source[end])))++end;
        const auto token=source.substr(i,end-i);
        if(token.starts_with("sr")||token.starts_with("SrPlanar")||
           token=="SurfaceRayShaderResult"||token=="SurfaceRayPairShaderResult")out+="mp2_";
        if(uniforms&&token.starts_with("pair")){out+="pair2";out.append(token.substr(4));}
        else out.append(token);
        i=end;
    }
    return out;
}
inline std::string macroPlanarSecondGraph(const macro::SurfaceRayProgram& p){
    const std::string shared=texture_graph::macroMorphShader;
    const auto source=macro::surfaceRayPairShaderFunctions(p);
    if(shared.empty()||source.compare(0,shared.size(),shared)!=0)return {};
    return macroPlanarSecondSymbols(std::string_view(source).substr(shared.size()));
}
inline std::string macroPlanarReceiverResolveBody(bool dual=false,uint32_t rowCount=macro::maxTemporalReceiverSources){
    auto body=macroReceiverResolveBody(rowCount);
    if(body.empty())return {};
    const std::string begin="                    float keep=graphRayHistory?(graphPointHistory?";
    const std::string anchor="                    float wx=x==0?1.0-fraction.x:fraction.x;";
    const auto at=body.find(begin),end=body.find(anchor);
    if(at==std::string::npos||end==std::string::npos||end<=at||
       body.find(begin,at+begin.size())!=std::string::npos)return {};
    auto original=body.substr(at,end-at);
    const auto declaration=original.find("float keep=");
    if(declaration==std::string::npos)return {};
    original.replace(declaration,11,"keep=");
    // Do not accept the approximate near-point path for a selected paired
    // site or a skipped site of that receiver. Other source rows retain
    // their previous behavior. The native owner/route/D32 guard above is
    // still mandatory; this replaces only the selected point keep value.
    std::string insert=R"(
                    float keep=0.0;
                    if(graphPointHistory&&receiver.y==pairGate.x&&receiver.z==0.0&&
                       priorOwner.x==pairGate.y&&priorOwner.y==0.0){
                        keep=0.0;
                        // Route and native extent are certified by the selected pair.
                        // In route 4 do not recompute the index from shifted UVs.
                        vec2 cp=nativeGraphSample?nativeGraphPixel:floor(sampleS/inputPx.xy);
                        vec2 extent=floor(vec2(1.0)/inputPx.xy+0.5);
                        if(receiver.w==pairMetric.z&&(nativeGraphSample==(pairMetric.z==4.0))&&
                           extent.x==pairGate.w&&extent.y==pairMetric.w&&
                           cp.x>=0.0&&cp.y>=0.0&&cp.x<extent.x&&cp.y<extent.y&&
                           pairGate.z>=1.0&&px.x==inputPx.x&&px.y==inputPx.y){
                            uint width=uint(pairGate.w),stride=uint(pairGate.z);
                            uint linear=uint(cp.y)*width+uint(cp.x);
                            // The row shear is a permutation; each residue has
                            // exactly the CPU schedule's candidate inventory.
                            bool scheduled=linear%uint(pairGate.z)==0u;
                            if(pairN.w>0.0){
                                uint sx=(uint(cp.x)+uint(cp.y)*13u)%width;
                                uint slot=uint(cp.y)*width+sx;
                                scheduled=pairN.w<=pairGate.z&&slot%stride==uint(pairN.w)-1u;
                            }
                            if(scheduled){
                            SrPlanarView ca=srPlanarView(pairCurrentP0,pairCurrentP1,pairCurrentP2,pairCurrentP3,
                                pairCurrentI0,pairCurrentI1,pairCurrentI2,pairCurrentI3,pairCurrentRay);
                            SrPlanarView cb=srPlanarView(pairPreviousP0,pairPreviousP1,pairPreviousP2,pairPreviousP3,
                                pairPreviousI0,pairPreviousI1,pairPreviousI2,pairPreviousI3,pairPreviousRay);
                            SrPlanarChart chart=srPlanarChart(pairOrigin,pairU,pairV,pairN,pairMetric,pairCorners0,pairCorners1,pairCorners2);
                            keep=srPlanarReintersection(ca,cb,chart,cp,base,px.xy,p0.x,depth,oldReceiver.x,pointLimit)?1.0:0.0;
                            }
                        }
                    }else{
)";
    if(dual){
        const std::string firstIf="                    if(graphPointHistory";
        const std::string finish="                    }else{\n";
        const auto start=insert.find(firstIf),last=insert.rfind(finish);
        if(start==std::string::npos||last==std::string::npos||last<=start||last+finish.size()!=insert.size())return {};
        auto second=insert.substr(start,last-start)+"                    }\n";
        second.replace(0,firstIf.size(),"                    else if(graphPointHistory");
        insert.replace(last,finish.size(),"                    }\n");
        insert+=macroPlanarSecondSymbols(second,true)+"                    else{\n";
    }
    body.replace(at,end-at,insert+original+"                    }\n");
    return body;
}
} // namespace aiverse::render::prisma
