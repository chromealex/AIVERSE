#pragma once
// Shared CPU/physical RHI test input; not a runtime chart owner.
#include "engine/render/MacroSurfaceRayReintersection.h"
#include <array>
namespace aiverse::tests::macro_pair_fixture {
using namespace render;
using namespace render::macro;
inline Json constantGraph(Json graph){
    auto& h=graph.member("nodes").at(1);
    h.set("op",Json::string("constant"));h.set("inputs",Json::array());
    // Avoid a root exactly on the solver's interval division.
    h.set("properties",Json::parse(R"({"value":0.685617})"));
    return graph;
}
inline std::array<SurfaceRayPairQuery,9> constantQueries(const SurfaceRayProgram& p){
    SurfaceRayQuery a,b;
    a.chart={.25f,.30f,0.f,.01f};b=a;
    const float h=(2.f*p.field({a.chart.x,a.chart.y},{},0.f).value-1.f)*p.metric().bound;
    b.toward={.2f,0.f,std::sqrt(.96f),0.f};
    b.chart.x-=b.toward.x*h/(b.toward.z*p.metric().tileU);
    std::array<SurfaceRayPairQuery,9> q{};
    q[0]={a,b};q[1]={a,a};
    q[2]=q[0];q[2].previous.chart.x+=1.f; // periodic copy is not the same physical point
    q[3]=q[0];q[3].previous.chart.z=p.minFeature()*2.f; // unresolved footprint
    q[4]=q[0];q[4].previous.chart.w=h*.25f; // prior ray clipped
    q[5]=q[0];q[5].previous.toward={0,0,2,0}; // invalid direction
    q[6]=q[0];q[6].previous.toward={.8f,0,.6f,0}; // presentation transition
    q[7]={a,a};q[7].current.chart.x=q[7].previous.chart.x=4000.f; // precision rejection
    q[8]=q[0];q[8].current.chart.w=h*.25f;
    return q;
}
inline constexpr std::array<SurfaceRayPairStatus,9> constantStatuses{{
    SurfaceRayPairStatus::Match,SurfaceRayPairStatus::Match,SurfaceRayPairStatus::DifferentPoint,
    SurfaceRayPairStatus::Unresolved,SurfaceRayPairStatus::PreviousUncertified,SurfaceRayPairStatus::Invalid,
    SurfaceRayPairStatus::Unresolved,SurfaceRayPairStatus::DifferentPoint,SurfaceRayPairStatus::CurrentUncertified}};
inline bool movingGrainPair(const SurfaceRayProgram& p,SurfaceRayPairQuery& out){
    // Find a genuine bracketed root away from a contact classification
    // boundary. The GPU must subsequently solve BOTH rays independently.
    for(unsigned y=0;y<9;++y)for(unsigned x=0;x<9;++x){
        SurfaceRayQuery a;
        a.chart={.04f+.0025f*float(x),.04f+.0025f*float(y),p.minFeature()*.25f,.01f};
        const auto hit=p.trace(a);
        if(!certifiedSurfaceRayPairRoot(p,hit))continue;
        for(float tilt:{.002f,.0005f,.0001f}){
            auto b=a;b.chart.z=p.minFeature()*.5f;
            b.toward={tilt,0,std::sqrt(1.f-tilt*tilt),0};
            b.chart.x-=tilt*hit.hit.x/(b.toward.z*p.metric().tileU);
            const SurfaceRayPairQuery q{a,b};
            const auto result=reintersectSurfaceRayPair(p,q);
            if(result.status()==SurfaceRayPairStatus::Match&&
               result.match.y+result.match.z<result.match.w*.8f){out=q;return true;}
        }
    }
    return false;
}
} // namespace aiverse::tests::macro_pair_fixture
