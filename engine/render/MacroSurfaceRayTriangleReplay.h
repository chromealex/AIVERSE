#pragma once
// Stage 20P1: reference-only reconstruction on a complete bounded
// piecewise-planar indexed primitive, including interpolated normals.
// No permission to consume production temporal colour history.
#include "MacroSurfaceRayPlanarReplay.h"

namespace aiverse::render::macro {
struct SurfaceRayTriangleReplayView {
    const SurfaceRayTrianglePatch* patch=nullptr;
    SurfaceRayPlanarReplayView raster{};
};
struct SurfaceRayTriangleRasterQuery {
    uint32_t face=0;
    SurfaceRayPlanarRasterQuery ray{};
};
inline bool validSurfaceRayTriangleSource(const TemporalReceiverSource& s)noexcept{
    const auto& p=s.graphHistory;
    if(s.key.strataCluster!=p.strataPairedOnly||
       (p.strataPairedOnly&&s.key.modelNamespace!=uint64_t(reinterpret_cast<uintptr_t>(p.trianglePatch.get()))))return false;
    if(!(s.graphCurrentOnly&&!s.historyEligible&&!s.key.frameLocal&&s.mode==3&&s.key.entity&&
         s.key.modelNamespace&&s.owner&&validSurfaceRayHistoryProof(p)&&!p.planarChart&&p.trianglePatch&&p.planarProgram&&
         !p.planarProgram.owner_before(p.generation)&&!p.generation.owner_before(p.planarProgram)&&
         p.trianglePatch->mesh==s.key.mesh&&p.trianglePatch->primitive==s.key.primitive&&
         p.trianglePatch->firstIndex==s.key.firstIndex&&p.trianglePatch->indexCount==s.key.indexCount&&
         p.indexCount==s.key.indexCount&&p.featureMetres==p.planarProgram->minFeature()&&
         rigidTemporalTransform(s.world)&&validSurfaceRayTrianglePatch(*p.trianglePatch)))return false;
    const auto& metric=p.planarProgram->metric();
    for(const auto& face:p.trianglePatch->faces)
        if(!(std::abs(face.chart.tileMetres.x-metric.tileU)<=metric.tileU*1e-5f&&
             std::abs(face.chart.tileMetres.y-metric.tileV)<=metric.tileV*1e-5f))return false;
    return true;
}
inline bool sameSurfaceRayTriangleSource(const TemporalReceiverSource& previous,
        const TemporalReceiverSource& current)noexcept{
    const auto& a=previous.graphHistory;const auto& b=current.graphHistory;
    return validSurfaceRayTriangleSource(previous)&&validSurfaceRayTriangleSource(current)&&
        previous.key==current.key&&previous.revision==current.revision&&sameSurfaceRayHistoryGeneration(a,b)&&
        a.trianglePatch==b.trianglePatch&&!a.trianglePatch.owner_before(b.trianglePatch)&&
        !b.trianglePatch.owner_before(a.trianglePatch)&&a.planarProgram==b.planarProgram&&
        a.width==b.width&&a.height==b.height&&a.zeroToOne==b.zeroToOne&&a.orthographic==b.orthographic&&
        a.nativeJitterGrid==b.nativeJitterGrid;
}
inline bool makeSurfaceRayTriangleReplayView(const TemporalReceiverSource& source,
        SurfaceRayTriangleReplayView& out)noexcept{
    out={};
    if(!validSurfaceRayTriangleSource(source)||!makeSurfaceRayReplayProjection(source,nullptr,out.raster))return false;
    out.patch=source.graphHistory.trianglePatch.get();return true;
}
inline bool surfaceRayTriangleNormal(const SurfaceRayTriangleFacet& face,float2 uv,float3& normal)noexcept{
    normal={};
    const auto& c=face.chart;
    const auto a=c.corners[0],b=c.corners[1],d=c.corners[2];
    const float area=surfaceRayPlanarSide(a,b,d);
    if(!(std::isfinite(area)&&std::abs(area)>1e-8f))return false;
    const float wa=surfaceRayPlanarSide(b,d,uv)/area,wb=surfaceRayPlanarSide(d,a,uv)/area;
    const float wc=1.f-wa-wb;
    if(!(wa>=0.f&&wb>=0.f&&wc>=0.f&&wa<=1.f&&wb<=1.f&&wc<=1.f))return false;
    const auto n=face.normals[0]*wa+face.normals[1]*wb+face.normals[2]*wc;
    const float len=length(n);
    if(!(len>1e-6f&&std::isfinite(len)))return false;
    normal=n*(1.f/len);
    return dot(c.n,normal)>=.995f; // actual native graph normal-alignment gate
}
// Locate one and only one face for the actual ray. A competing face in
// the expanded uncertainty band vetoes the sample even if behind it or
// back-facing. Do not select by nearest displaced depth or guess at a seam.
inline bool surfaceRayTriangleLocate(const SurfaceRayTriangleReplayView& view,uint32_t x,uint32_t y,
        uint32_t& faceIndex,float* uncertainty=nullptr)noexcept{
    faceIndex=0;if(uncertainty)*uncertainty=0.f;
    const auto& v=view.raster;
    if(!view.patch||!validSurfaceRayTrianglePatch(*view.patch)||!v.program||x>=v.width||y>=v.height)return false;
    const auto uv=surfaceRayPlanarRasterUv(x,y,v.width,v.height);
    float3 middle;float precision=0.f;
    if(!surfaceRayPointUnproject(v.inverse,uv,.5f,v.zeroToOne,middle,&precision))return false;
    auto toward=v.ray;
    if(!v.orthographic){
        const auto d=v.ray-middle;const float len=length(d);
        if(!(len>1e-6f&&std::isfinite(len)))return false;
        toward=d*(1.f/len);
    }
    bool found=false;
    const float limit=std::min(surfaceRayPairMaxMetres,v.program->minFeature()*surfaceRayPairFeatureFraction);
    for(uint32_t i=0;i<view.patch->faces.size();++i){
        const auto& face=view.patch->faces[i];const auto& c=face.chart;
        const float cosine=dot(toward,c.n);
        // Parallel or ill-conditioned competitor: no ownership proof.
        if(!(std::abs(cosine)>1e-5f))return false;
        const auto base=middle-toward*(dot(middle-c.origin,c.n)/cosine);
        if(!surfaceRayPlanarFinite(base))return false;
        const auto offset=base-c.origin;
        const float2 tex{c.originUv.x+dot(offset,c.u)/c.tileMetres.x,
                         c.originUv.y+dot(offset,c.v)/c.tileMetres.y};
        const float reserve=(4.f*precision+2e-6f*(length(middle)+length(base)+length(c.origin)+
            (v.orthographic?0.f:length(v.ray))))/std::min(1.f,std::abs(cosine));
        if(!surfaceRayPlanarFinite(tex)||!std::isfinite(reserve)||reserve<0.f)return false;
        const float margin=reserve+1e-7f;
        if(!surfaceRayPlanarInsideTriangle(c,0,tex,-margin))continue;
        float3 normal;float2 projected{};float depth=1.f;
        if(found||!(reserve<limit*.25f&&cosine>=surfaceRayBlendEndCosine)||
           !surfaceRayPlanarInsideTriangle(c,0,tex,margin)||!surfaceRayTriangleNormal(face,tex,normal)||
           !surfaceRayPlanarProject(v,base,projected,depth)||
           std::abs(projected.x-uv.x)*v.width>.002f||std::abs(projected.y-uv.y)*v.height>.002f)return false;
        found=true;faceIndex=i;
        if(uncertainty)*uncertainty=reserve;
    }
    return found;
}
inline bool surfaceRayTriangleRasterQuery(const SurfaceRayTriangleReplayView& view,uint32_t x,uint32_t y,
        SurfaceRayTriangleRasterQuery& out)noexcept{
    out={};
    if(!view.patch||!x||!y||x>=view.raster.width||y>=view.raster.height||
       x+1u>=view.raster.width||y+1u>=view.raster.height)return false;
    uint32_t centre=0;float centreReserve=0.f,maxReserve=0.f;
    if(!surfaceRayTriangleLocate(view,x,y,centre,&centreReserve))return false;
    for(int j=-1;j<=1;++j)for(int i=-1;i<=1;++i){
        uint32_t face=0;float reserve=0.f;
        if(!surfaceRayTriangleLocate(view,uint32_t(int(x)+i),uint32_t(int(y)+j),face,&reserve)||face!=centre)return false;
        maxReserve=std::max(maxReserve,reserve);
    }
    auto local=view.raster;local.chart=&view.patch->faces[centre].chart;
    SurfaceRayPlanarRasterQuery query;
    if(!surfaceRayPlanarRasterQuery(local,x,y,query))return false;
    // Carry the incidence-conditioned ownership reserve into both the
    // graph footprint and the final two-root metric uncertainty.
    query.reserve=std::max(query.reserve,centreReserve);
    query.query.chart.z+=2.f*maxReserve;
    if(!validSurfaceRayPairInput(*local.program,query.query)||!surfaceRayPairFullyResolved(*local.program,query.query))return false;
    out={centre,query};return true;
}
inline bool surfaceRayTriangleRootDepth(const SurfaceRayTriangleReplayView& view,
        const SurfaceRayTriangleRasterQuery& query,const SurfaceRayResult& hit,uint32_t x,uint32_t y,
        float& depth)noexcept{
    depth=1.f;
    const auto& v=view.raster;
    if(!view.patch||query.face>=view.patch->faces.size()||!v.program||x>=v.width||y>=v.height||
       !certifiedSurfaceRayPairRoot(*v.program,hit))return false;
    // The local graph uses the actual camera ray but can shift material UV
    // beyond its base triangle. Reject those roots near/crossing an edge
    // rather than accidentally treating adjacent facets as one chart.
    const auto& chart=view.patch->faces[query.face].chart;
    const auto& metric=v.program->metric();
    const float2 hitUv{query.ray.query.chart.x+query.ray.query.toward.x*hit.hit.x/metric.tileU,
                       query.ray.query.chart.y+query.ray.query.toward.y*hit.hit.x/metric.tileV};
    if(!surfaceRayPlanarFinite(hitUv)||!surfaceRayPlanarInsideTriangle(chart,0,hitUv,
        query.ray.reserve+hit.normal.w+1e-7f))return false;
    float2 uv{};const auto expected=surfaceRayPlanarRasterUv(x,y,v.width,v.height);
    return surfaceRayPlanarProject(v,query.ray.base+query.ray.toward*hit.hit.x,uv,depth)&&
        std::abs(uv.x-expected.x)*v.width<=.002f&&std::abs(uv.y-expected.y)*v.height<=.002f;
}
inline bool surfaceRayTriangleVisibleSample(const TemporalReceiverSource& s,const SurfaceRayPlanarRasterSample& p)noexcept{
    const auto& proof=s.graphHistory;
    return validSurfaceRayTriangleSource(s)&&p.x<proof.width&&p.y<proof.height&&
        p.metadata.w==(proof.nativeJitterGrid?4.f:3.f)&&
        decodeTemporalReceiver(p.metadata,p.nativeDepth,std::span<const TemporalReceiverSource>(&s,1))==&s;
}
inline bool surfaceRayTrianglePreviousCandidate(const TemporalReceiverSource& current,const TemporalReceiverSource& previous,
        const SurfaceRayPlanarRasterSample& a,SurfaceRayPointCandidate& out)noexcept{
    out={};
    if(!sameSurfaceRayTriangleSource(previous,current)||!surfaceRayTriangleVisibleSample(current,a))return false;
    mat4 mapped,priorInverse,currentInverse;float tolerance=0.f;
    const auto& p=current.graphHistory;
    if(!surfaceRayHistoryPointProjection(previous.graphHistory,p,previous.world,current.world,mapped,priorInverse,tolerance)||
       !surfaceRayPointInverse(p.projection,currentInverse))return false;
    return surfaceRayHistoryPointCandidate(currentInverse,mapped,
        surfaceRayPlanarRasterUv(a.x,a.y,p.width,p.height),a.nativeDepth,p.zeroToOne,p.width,p.height,out);
}
inline bool verifySurfaceRayTriangleReintersection(const TemporalReceiverSource& current,const TemporalReceiverSource& previous,
        const SurfaceRayPlanarRasterSample& a,const SurfaceRayPlanarRasterSample& b,
        SurfaceRayPairResult& out,uint32_t* faceIndex=nullptr)noexcept{
    out={};if(faceIndex)*faceIndex=0;
    SurfaceRayPointCandidate candidate;
    if(!surfaceRayTrianglePreviousCandidate(current,previous,a,candidate)||candidate.x!=b.x||candidate.y!=b.y||
       !surfaceRayTriangleVisibleSample(previous,b))return false;
    SurfaceRayTriangleReplayView ca,cb;
    SurfaceRayTriangleRasterQuery qa,qb;
    if(!makeSurfaceRayTriangleReplayView(current,ca)||!makeSurfaceRayTriangleReplayView(previous,cb)||
       !surfaceRayTriangleRasterQuery(ca,a.x,a.y,qa)||!surfaceRayTriangleRasterQuery(cb,b.x,b.y,qb)||
       qa.face!=qb.face)return false; // no cross-edge or cross-chart history
    auto result=reintersectSurfaceRayPair(*ca.raster.program,{qa.ray.query,qb.ray.query});
    if(result.status()!=SurfaceRayPairStatus::Match)return false;
    result.match.z+=qa.ray.reserve+qb.ray.reserve;
    if(!(result.match.y+result.match.z<=result.match.w))return false;
    float da=1.f,db=1.f;
    if(!surfaceRayTriangleRootDepth(ca,qa,result.current,a.x,a.y,da)||
       !surfaceRayTriangleRootDepth(cb,qb,result.previous,b.x,b.y,db)||
       !temporalReceiverDepthMatch(da,a.nativeDepth)||!temporalReceiverDepthMatch(db,b.nativeDepth))return false;
    out=result;if(faceIndex)*faceIndex=qa.face;return true;
}
} // namespace aiverse::render::macro
