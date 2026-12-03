#pragma once
// Stage 20O1: reference consumer of the renderer's uploaded planar chart
// certificate and actual native receiver samples. No production readback,
// shader permutation or change to temporal colour accumulation here.
#include "MacroSurfaceRayPlanarModel.h"
#include "MacroSurfaceRayReintersection.h"
#include "MacroTemporalReceivers.h"

namespace aiverse::render::macro {
struct SurfaceRayPlanarRasterSample {
    uint32_t x=0,y=0; // native raster index, BEFORE backend Y flip
    float4 metadata{}; // actual replay metadata (prior may be unpacked)
    float nativeDepth=1.f;
};
struct SurfaceRayPlanarReplayView {
    // Borrowed only for the synchronous reference query.
    const SurfaceRayPlanarChart* chart=nullptr;
    const SurfaceRayProgram* program=nullptr;
    mat4 projection{},inverse{}; // mesh-space -> actual raster clip
    float3 ray{}; // local perspective eye or ortho toward
    uint32_t width=0,height=0;
    bool orthographic=false,zeroToOne=true;
};
struct SurfaceRayPlanarBaseSample {
    float3 position{},toward{};
    float2 uv{};
    float maxRay=0.f,reserve=0.f;
};
struct SurfaceRayPlanarRasterQuery {
    SurfaceRayQuery query{};
    float3 base{},toward{};
    float reserve=0.f;
};
inline bool validSurfaceRayPlanarSource(const TemporalReceiverSource& s)noexcept{
    const auto& p=s.graphHistory;
    return s.graphCurrentOnly&&!s.historyEligible&&!s.key.frameLocal&&s.mode==3&&
        s.key.entity&&s.key.modelNamespace&&s.owner&&validSurfaceRayHistoryProof(p)&&
        p.planarChart&&p.planarProgram&&
        !p.planarProgram.owner_before(p.generation)&&!p.generation.owner_before(p.planarProgram)&&
        p.planarChart->mesh==s.key.mesh&&p.planarChart->primitive==s.key.primitive&&
        p.planarChart->firstIndex==s.key.firstIndex&&p.planarChart->indexCount==s.key.indexCount&&
        p.indexCount==s.key.indexCount&&p.featureMetres==p.planarProgram->minFeature()&&
        rigidTemporalTransform(s.world);
}
inline bool sameSurfaceRayPlanarSource(const TemporalReceiverSource& previous,
        const TemporalReceiverSource& current)noexcept{
    const auto& a=previous.graphHistory;const auto& b=current.graphHistory;
    return validSurfaceRayPlanarSource(previous)&&validSurfaceRayPlanarSource(current)&&
        previous.key==current.key&&previous.revision==current.revision&&
        sameSurfaceRayHistoryGeneration(a,b)&&a.planarChart==b.planarChart&&
        !a.planarChart.owner_before(b.planarChart)&&!b.planarChart.owner_before(a.planarChart)&&
        a.planarProgram==b.planarProgram&&a.width==b.width&&a.height==b.height&&
        a.zeroToOne==b.zeroToOne&&a.orthographic==b.orthographic&&
        a.nativeJitterGrid==b.nativeJitterGrid;
}
// Shared projection reconstruction for a validated chart or triangle patch.
inline bool makeSurfaceRayReplayProjection(const TemporalReceiverSource& source,
        const SurfaceRayPlanarChart* chart,SurfaceRayPlanarReplayView& out)noexcept{
    out={};
    const auto& p=source.graphHistory;
    mat4 worldInverse;
    if(!surfaceRayPointInverse(source.world,worldInverse))return false;
    SurfaceRayPlanarReplayView v;
    v.chart=chart;v.program=p.planarProgram.get();
    v.projection=p.projection*source.world;
    if(!surfaceRayPointInverse(v.projection,v.inverse))return false;
    v.ray=p.orthographic?worldInverse.transformDir(p.ray):worldInverse.transformPoint(p.ray);
    if(!surfaceRayPlanarFinite(v.ray))return false;
    if(p.orthographic){
        const float l=length(v.ray);if(!(l>.9999f&&l<1.0001f))return false;
        v.ray=v.ray*(1.f/l);
    }
    v.width=p.width;v.height=p.height;v.orthographic=p.orthographic;v.zeroToOne=p.zeroToOne;

    out=v;return true;
}
inline bool makeSurfaceRayPlanarReplayView(const TemporalReceiverSource& source,
        SurfaceRayPlanarReplayView& out)noexcept{
    out={};return validSurfaceRayPlanarSource(source)&&
        makeSurfaceRayReplayProjection(source,source.graphHistory.planarChart.get(),out);
}
inline float2 surfaceRayPlanarRasterUv(uint32_t x,uint32_t y,uint32_t w,uint32_t h)noexcept{
    return {(float(x)+.5f)*(1.f/float(w)),(float(y)+.5f)*(1.f/float(h))};
}
inline bool surfaceRayPlanarProject(const SurfaceRayPlanarReplayView& v,float3 p,
        float2& uv,float& depth)noexcept{
    const auto clip=v.projection*float4{p.x,p.y,p.z,1.f};
    if(!(clip.w>1e-6f)||!std::isfinite(clip.w)||!std::isfinite(clip.x)||
       !std::isfinite(clip.y)||!std::isfinite(clip.z))return false;
    uv={clip.x/clip.w*.5f+.5f,clip.y/clip.w*.5f+.5f};
    depth=v.zeroToOne?clip.z/clip.w:clip.z/clip.w*.5f+.5f;
    return surfaceRayPlanarFinite(uv)&&depth>=0.f&&depth<1.f;
}
inline bool surfaceRayPlanarRasterBase(const SurfaceRayPlanarReplayView& view,uint32_t x,uint32_t y,
        SurfaceRayPlanarBaseSample& out)noexcept{
    out={};if(!view.chart||!view.program||x>=view.width||y>=view.height)return false;
    const auto uv=surfaceRayPlanarRasterUv(x,y,view.width,view.height);
    const auto& chart=*view.chart;
    float3 middle;float precision=0.f;
    if(!surfaceRayPointUnproject(view.inverse,uv,.5f,view.zeroToOne,middle,&precision))return false;
    auto toward=view.ray;
    if(!view.orthographic){
        const auto d=view.ray-middle;const float dist=length(d);
        if(!(dist>1e-6f&&std::isfinite(dist)))return false;
        toward=d*(1.f/dist);
    }
    const float cosine=dot(toward,chart.n);
    if(!(cosine>=surfaceRayBlendEndCosine))return false;
    const auto base=middle-toward*(dot(middle-chart.origin,chart.n)/cosine);
    if(!surfaceRayPlanarFinite(base))return false;
    const auto offset=base-chart.origin;
    const float2 chartUv{chart.originUv.x+dot(offset,chart.u)/chart.tileMetres.x,
                         chart.originUv.y+dot(offset,chart.v)/chart.tileMetres.y};
    if(!surfaceRayPlanarFinite(chartUv))return false;
    const float maxRay=view.orthographic?1e6f:length(view.ray-base);
    // Inverse-projection cancellation and line/plane intersection reserve.
    // Engineering guard: not a rigorous condition-number error proof.
    const float reserve=4.f*precision+2e-6f*(length(middle)+length(base)+length(chart.origin)+
        (view.orthographic?0.f:length(view.ray)));
    const float limit=std::min(surfaceRayPairMaxMetres,view.program->minFeature()*surfaceRayPairFeatureFraction);
    if(!(maxRay>0.f&&std::isfinite(maxRay)&&reserve>=0.f&&reserve<limit*.25f))return false;
    float2 checkUv{};float baseDepth=1.f;
    if(!surfaceRayPlanarProject(view,base,checkUv,baseDepth)||
       std::abs(checkUv.x-uv.x)*view.width>.002f||
       std::abs(checkUv.y-uv.y)*view.height>.002f)return false;
    out={base,toward,chartUv,maxRay,reserve};return true;
}
inline bool surfaceRayPlanarInsideTriangle(const SurfaceRayPlanarChart& chart,uint32_t triangle,
        float2 uv,float margin)noexcept{
    if(triangle>=chart.indexCount/3u)return false;
    const auto metres=[&](float2 p){return float2{(p.x-chart.originUv.x)*chart.tileMetres.x,
        (p.y-chart.originUv.y)*chart.tileMetres.y};};
    const auto p=metres(uv);
    std::array<float2,3> c{};
    for(uint32_t i=0;i<3;++i)c[i]=metres(chart.corners[triangle*3u+i]);
    const float side=surfaceRayPlanarSide(c[0],c[1],c[2]);
    if(!std::isfinite(side)||side==0.f)return false;
    const float sign=side>0.f?1.f:-1.f;
    for(uint32_t i=0;i<3;++i){
        const auto a=c[i],b=c[(i+1u)%3u];
        const float dx=b.x-a.x,dy=b.y-a.y,len=std::sqrt(dx*dx+dy*dy);
        if(!(len>0.f&&sign*surfaceRayPlanarSide(a,b,p)>margin*len))return false;
    }
    return true;
}
inline bool surfaceRayPlanarRasterQuery(const SurfaceRayPlanarReplayView& view,uint32_t x,uint32_t y,
        SurfaceRayPlanarRasterQuery& out)noexcept{
    out={};
    if(!view.chart||!view.program||!x||!y||x+1u>=view.width||y+1u>=view.height)return false;
    std::array<SurfaceRayPlanarBaseSample,9> taps{};
    for(int j=-1;j<=1;++j)for(int i=-1;i<=1;++i){
        auto& t=taps[size_t(j+1)*3u+size_t(i+1)];
        if(!surfaceRayPlanarRasterBase(view,uint32_t(int(x)+i),uint32_t(int(y)+j),t))return false;
    }
    // Require an interior 3x3 neighbourhood of ONE actual selected
    // triangle. No inferred interpolation across a primitive edge or
    // clipped quad. Bound either choice of 2x2 derivative helper lanes.
    bool interior=false;
    for(uint32_t tri=0;tri<view.chart->indexCount/3u;++tri){
        bool inside=true;
        for(const auto& t:taps)inside&=surfaceRayPlanarInsideTriangle(*view.chart,tri,t.uv,t.reserve+1e-7f);
        if(inside){interior=true;break;}
    }
    if(!interior)return false;
    float footprint=0.f;
    const auto add=[&](size_t a,size_t b){
        footprint=std::max(footprint,length(taps[a].position-taps[b].position)+taps[a].reserve+taps[b].reserve);
    };
    for(size_t j=0;j<3;++j)for(size_t i=0;i<3;++i){
        if(i<2)add(j*3u+i,j*3u+i+1);
        if(j<2)add(j*3u+i,(j+1)*3u+i);
    }
    const auto& c=taps[4];const auto& chart=*view.chart;
    SurfaceRayQuery query;
    query.chart={c.uv.x,c.uv.y,footprint,c.maxRay};
    query.toward={dot(c.toward,chart.u),dot(c.toward,chart.v),dot(c.toward,chart.n),0.f};
    if(!validSurfaceRayPairInput(*view.program,query)||!surfaceRayPairFullyResolved(*view.program,query))return false;
    out={query,c.position,c.toward,c.reserve};return true;
}
inline bool surfaceRayPlanarRootDepth(const SurfaceRayPlanarReplayView& view,
        const SurfaceRayPlanarRasterQuery& q,const SurfaceRayResult& hit,float& depth)noexcept{
    if(!view.program||!certifiedSurfaceRayPairRoot(*view.program,hit))return false;
    float2 uv{};
    return surfaceRayPlanarProject(view,q.base+q.toward*hit.hit.x,uv,depth);
}
inline bool surfaceRayPlanarVisibleSample(const TemporalReceiverSource& s,
        const SurfaceRayPlanarRasterSample& p)noexcept{
    const auto& proof=s.graphHistory;
    return validSurfaceRayPlanarSource(s)&&p.x<proof.width&&p.y<proof.height&&
        p.metadata.w==(proof.nativeJitterGrid?4.f:3.f)&&
        decodeTemporalReceiver(p.metadata,p.nativeDepth,std::span<const TemporalReceiverSource>(&s,1))==&s;
}
inline bool surfaceRayPlanarPreviousCandidate(const TemporalReceiverSource& current,
        const TemporalReceiverSource& previous,const SurfaceRayPlanarRasterSample& sample,
        SurfaceRayPointCandidate& out)noexcept{
    out={};if(!sameSurfaceRayPlanarSource(previous,current)||!surfaceRayPlanarVisibleSample(current,sample))return false;
    mat4 mapped,priorInverse,currentInverse;float tolerance=0.f;
    const auto& p=current.graphHistory;
    if(!surfaceRayHistoryPointProjection(previous.graphHistory,p,previous.world,current.world,mapped,priorInverse,tolerance)||
       !surfaceRayPointInverse(p.projection,currentInverse))return false;
    return surfaceRayHistoryPointCandidate(currentInverse,mapped,
        surfaceRayPlanarRasterUv(sample.x,sample.y,p.width,p.height),sample.nativeDepth,p.zeroToOne,p.width,p.height,out);
}
inline bool verifySurfaceRayPlanarReintersection(const TemporalReceiverSource& current,
        const TemporalReceiverSource& previous,const SurfaceRayPlanarRasterSample& a,
        const SurfaceRayPlanarRasterSample& b,SurfaceRayPairResult& out)noexcept{
    out={};
    SurfaceRayPointCandidate candidate;
    if(!surfaceRayPlanarPreviousCandidate(current,previous,a,candidate)||
       candidate.x!=b.x||candidate.y!=b.y||!surfaceRayPlanarVisibleSample(previous,b))return false;
    SurfaceRayPlanarReplayView ca,cb;
    SurfaceRayPlanarRasterQuery qa,qb;
    if(!makeSurfaceRayPlanarReplayView(current,ca)||!makeSurfaceRayPlanarReplayView(previous,cb)||
       !surfaceRayPlanarRasterQuery(ca,a.x,a.y,qa)||!surfaceRayPlanarRasterQuery(cb,b.x,b.y,qb))return false;
    auto result=reintersectSurfaceRayPair(*ca.program,{qa.query,qb.query});
    if(result.status()!=SurfaceRayPairStatus::Match)return false;
    result.match.z+=qa.reserve+qb.reserve;
    if(!(result.match.y+result.match.z<=result.match.w))return false;
    float da=1.f,db=1.f;
    // Unlike the approximate point route, validate prior D32 against the
    // independently re-traced previous ray, not projected current depth.
    if(!surfaceRayPlanarRootDepth(ca,qa,result.current,da)||
       !surfaceRayPlanarRootDepth(cb,qb,result.previous,db)||
       !temporalReceiverDepthMatch(da,a.nativeDepth)||!temporalReceiverDepthMatch(db,b.nativeDepth))return false;
    out=result;return true;
}
} // namespace aiverse::render::macro
