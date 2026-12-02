#pragma once
// Stage 20O: two actual graph roots on a common calibrated planar chart.
// This is a material-local test, not a renderer visibility certificate.
// The caller must establish immutable chart/primitive identity and actual
// current/prior raster rays before this result can authorize history.
#include "MacroSurfaceRayProgram.h"

namespace aiverse::render::macro {
enum class SurfaceRayPairStatus:uint32_t {
    Invalid=0, Unresolved=1, CurrentUncertified=2, PreviousUncertified=3,
    DifferentPoint=4, Match=5
};
struct alignas(16) SurfaceRayPairQuery {
    SurfaceRayQuery current{},previous{};
};
struct alignas(16) SurfaceRayPairResult {
    SurfaceRayResult current{},previous{};
    float4 match{}; // status, metric separation, uncertainty reserve, tolerance
    SurfaceRayPairStatus status()const noexcept{return SurfaceRayPairStatus(uint32_t(match.x));}
};
static_assert(sizeof(SurfaceRayPairQuery)==64&&sizeof(SurfaceRayPairResult)==80);
static_assert(alignof(SurfaceRayPairQuery)==16&&alignof(SurfaceRayPairResult)==16);
inline constexpr uint32_t maxSurfaceRayPairBatch=128;
inline constexpr float surfaceRayPairMaxMetres=.00005f;
inline constexpr float surfaceRayPairFeatureFraction=1.f/64.f;

inline bool validSurfaceRayPairInput(const SurfaceRayProgram& p,const SurfaceRayQuery& ray)noexcept{
    const auto q=ray.chart,d=ray.toward;
    const auto finite=[](float v){return std::isfinite(v);};
    const float norm2=d.x*d.x+d.y*d.y+d.z*d.z;
    return finite(q.x)&&finite(q.y)&&finite(q.z)&&finite(q.w)&&q.z>=0.f&&q.w>0.f&&
        finite(norm2)&&std::abs(norm2-1.f)<=1e-3f&&d.w==0.f&&
        std::abs(q.x)*p.periodU()<65536.f&&std::abs(q.y)*p.periodV()<65536.f;
}
inline bool surfaceRayPairFullyResolved(const SurfaceRayProgram& p,const SurfaceRayQuery& ray)noexcept{
    const auto q=ray.chart,d=ray.toward;
    if(d.z<surfaceRayBlendEndCosine)return false;
    const auto& m=p.metric();
    const float hi=std::min(m.bound/d.z,q.w);
    const float fp=std::max(q.z,std::max(std::abs(q.x)*m.tileU+std::abs(d.x)*hi,
        std::abs(q.y)*m.tileV+std::abs(d.y)*hi)*0.0000002384185791015625f);
    // minFeature <= .3 * each morphology's full feature width. At
    // this footprint all contributing morphology fades equal one.
    // Equal presentation weight alone would not prove equal fields.
    return std::isfinite(fp)&&p.minFeature()>0.f&&fp<=p.minFeature()&&
        p.presentationBlendWeight(fp,d.z)==1.f;
}
inline bool certifiedSurfaceRayPairRoot(const SurfaceRayProgram& p,const SurfaceRayResult& r)noexcept{
    const float tol=std::max(1e-12f,p.metric().bound*.0005f);
    return r.status()==SurfaceRayStatus::Hit&&std::isfinite(r.hit.x)&&r.hit.x>0.f&&
        r.hit.z>=1.f&&r.hit.z<=float(maxSurfaceRayIntervals)&&
        r.hit.w>=0.f&&r.hit.w<=p.metric().bound*.001f&&
        r.normal.w>0.f&&r.normal.w<=tol&&
        std::isfinite(r.normal.x)&&std::isfinite(r.normal.y)&&std::isfinite(r.normal.z);
}
inline SurfaceRayPairResult reintersectSurfaceRayPair(const SurfaceRayProgram& p,const SurfaceRayPairQuery& pair)noexcept{
    SurfaceRayPairResult out;
    const auto finish=[&](SurfaceRayPairStatus s){out.match.x=float(s);return out;};
    if(!validSurfaceRayPairInput(p,pair.current)||!validSurfaceRayPairInput(p,pair.previous))
        return finish(SurfaceRayPairStatus::Invalid);
    if(!surfaceRayPairFullyResolved(p,pair.current)||!surfaceRayPairFullyResolved(p,pair.previous))
        return finish(SurfaceRayPairStatus::Unresolved);
    out.current=p.trace(pair.current);
    if(!certifiedSurfaceRayPairRoot(p,out.current))return finish(SurfaceRayPairStatus::CurrentUncertified);
    out.previous=p.trace(pair.previous);
    if(!certifiedSurfaceRayPairRoot(p,out.previous))return finish(SurfaceRayPairStatus::PreviousUncertified);
    const auto a=pair.current.chart,b=pair.previous.chart;
    const auto da=pair.current.toward,db=pair.previous.toward;
    const float ta=out.current.hit.x,tb=out.previous.hit.x;
    const auto& m=p.metric();
    // NEVER wrap the hit positions: adjacent periodic copies are different
    // physical material points. Work in metres and account for cancellation.
    const float3 delta{(b.x-a.x)*m.tileU+db.x*tb-da.x*ta,
        (b.y-a.y)*m.tileV+db.y*tb-da.y*ta,db.z*tb-da.z*ta};
    const float coordinateMagnitude=std::max((std::abs(a.x)+std::abs(b.x))*m.tileU,
        (std::abs(a.y)+std::abs(b.y))*m.tileV);
    const float reserve=out.current.normal.w+out.previous.normal.w+
        0.000002f*(coordinateMagnitude+ta+tb);
    const float separation=length(delta);
    const float limit=std::min(surfaceRayPairMaxMetres,p.minFeature()*surfaceRayPairFeatureFraction);
    out.match.y=separation;out.match.z=reserve;out.match.w=limit;
    const float alignment=out.current.normal.x*out.previous.normal.x+
        out.current.normal.y*out.previous.normal.y+out.current.normal.z*out.previous.normal.z;
    if(!(std::isfinite(separation)&&std::isfinite(reserve)&&limit>0.f&&
         separation+reserve<=limit&&alignment>=.99f))
        return finish(SurfaceRayPairStatus::DifferentPoint);
    return finish(SurfaceRayPairStatus::Match);
}
} // namespace aiverse::render::macro
