#pragma once
// Stage 20O2: bounded per-view admission of a graph-specialized temporal
// receiver. Reuse an existing point row for nearest native texel lookup;
// the selected row must pass the independent paired-root GPU consumer.
#include "MacroSurfaceRayPlanarReplay.h"
#include "MacroSurfaceRayPlanarSchedule.h"
#include <string>
#include <vector>

namespace aiverse::render::macro {
static_assert(maxSurfaceRayPlanarSchedulePixels==maxTemporalReceiverPixels);
inline constexpr size_t maxSurfaceRayPlanarResolvePrograms=4;
inline constexpr size_t maxSurfaceRayPlanarResolveSourceBytes=512u*1024u;

struct alignas(16) SurfaceRayPlanarResolveUniforms {
    float4 gate{}; // current owner, prior owner, site stride, native width
    float4 origin{},u{},v{},n{},metric{}; // origin.w=triangle count, u/v.w=origin UV; n.w=phaseCode; metric.z=route, w=native height
    std::array<float4,3> corners{}; // two unwrapped UVs per vec4
    float4 currentRay{},previousRay{}; // local eye or direction, w=ortho
    std::array<float4,4> currentProjection{},currentInverse{},previousProjection{},previousInverse{};
};
static_assert(sizeof(SurfaceRayPlanarResolveUniforms)==27u*16u&&alignof(SurfaceRayPlanarResolveUniforms)==16);

struct SurfaceRayPlanarResolvePlan {
    SurfaceRayPlanarResolveUniforms uniforms{};
    const SurfaceRayProgram* program=nullptr; // borrowed synchronously from receiver proof
    uint32_t sites=0,estimatedPixels=0; // projected base-chart AABB, not measured visibility
};
inline uint32_t surfaceRayPlanarResolveStride(uint32_t w,uint32_t h)noexcept{
    return makeSurfaceRayPlanarSchedule(w,h,maxSurfaceRayPlanarResolveSites).stride;
}
inline bool surfaceRayPlanarResolveSite(uint32_t x,uint32_t y,uint32_t w,uint32_t h,uint32_t stride)noexcept{
    return stride&&stride==surfaceRayPlanarResolveStride(w,h)&&
        surfaceRayPlanarScheduledSite(x,y,w,h,stride,0);
}
inline void surfaceRayPlanarResolveMatrix(std::array<float4,4>& out,const mat4& matrix)noexcept{
    for(uint32_t col=0;col<4;++col)
        out[col]={matrix.at(0,col),matrix.at(1,col),matrix.at(2,col),matrix.at(3,col)};
}
// Bounded ranking proxy: clip the projected base-chart AABB to the native
// viewport. Unprojectable corners conservatively get full-view priority.
// This is neither displaced coverage nor an occlusion query; never grants
// history permission or affects either native root/depth predicate.
inline uint32_t surfaceRayPlanarProjectedPixels(const SurfaceRayPlanarReplayView& v)noexcept{
    if(!v.chart||!v.width||!v.height||uint64_t(v.width)*v.height>maxTemporalReceiverPixels)return 0;
    const auto& c=*v.chart;
    if(c.indexCount!=3&&c.indexCount!=6)return 0;
    float2 lo{1.f,1.f},hi{0.f,0.f};
    for(uint32_t i=0;i<c.indexCount;++i){
        const auto uv=c.corners[i];
        const auto pos=c.origin+c.u*((uv.x-c.originUv.x)*c.tileMetres.x)+
            c.v*((uv.y-c.originUv.y)*c.tileMetres.y);
        float2 screen{};float depth=1.f;
        if(!surfaceRayPlanarProject(v,pos,screen,depth))return v.width*v.height;
        lo.x=std::min(lo.x,screen.x);lo.y=std::min(lo.y,screen.y);
        hi.x=std::max(hi.x,screen.x);hi.y=std::max(hi.y,screen.y);
    }
    const auto pixels=[](float a,float b,uint32_t extent){
        return uint32_t(std::max(0.f,std::ceil(std::clamp(b,0.f,1.f)*extent)-
            std::floor(std::clamp(a,0.f,1.f)*extent)));
    };
    return pixels(lo.x,hi.x,v.width)*pixels(lo.y,hi.y,v.height);
}
// Legacy callers select the first certified row. Multi-source callers rank
// by projected coverage and exclude the already selected owner. Exact
// grid and ordinary rows retain their existing priority and ABI.
inline bool makeSurfaceRayPlanarResolvePlan(std::span<const TemporalReceiverSource> current,
        std::span<const TemporalReceiverSource> previous,const ReceiverMotionMappings& mappings,
        uint32_t w,uint32_t h,SurfaceRayPlanarResolvePlan& out,
        uint32_t skipOwner=0,bool preferCoverage=false)noexcept{
    out={};const uint32_t stride=surfaceRayPlanarResolveStride(w,h);
    if(!stride||!validCompactReceiverTable(current)||!validCompactReceiverTable(previous))return false;
    for(size_t rowIndex=0;rowIndex+1<mappings.size();++rowIndex){
        const auto& row=mappings[rowIndex];
        const auto& aux=mappings[rowIndex+1];
        if(!(row.owners[0]>=1.f&&row.owners[0]<=float(maxTemporalReceiverSources)&&
             row.owners[1]==0.f&&row.owners[2]<=-1.f&&row.owners[2]>=-float(maxTemporalReceiverSources)&&
             row.owners[3]<0.f&&std::floor(row.owners[0])==row.owners[0]&&
             std::floor(row.owners[2])==row.owners[2]))continue;
        if(skipOwner&&row.owners[0]==float(skipOwner))continue;
        const auto* c=temporalReceiverByOwner(current,uint32_t(row.owners[0]));
        const auto* p=temporalReceiverByOwner(previous,uint32_t(-row.owners[2]));
        if(!c||!p||!sameSurfaceRayPlanarSource(*p,*c)||c->graphHistory.width!=w||c->graphHistory.height!=h)continue;
        SurfaceRayPlanarReplayView a,b;
        if(!makeSurfaceRayPlanarReplayView(*c,a)||!makeSurfaceRayPlanarReplayView(*p,b))continue;
        // The row is an existing certified nearest-point mapping; reject
        // accidental mismatched matrices, including a stale mapping row.
        mat4 mapped,inverse,priorClip;float tolerance=0.f;
        if(!surfaceRayHistoryPointProjection(p->graphHistory,c->graphHistory,p->world,c->world,
             mapped,inverse,tolerance,&priorClip)||row.owners[3]!=-tolerance)continue;
        bool same=true;
        for(float owner:aux.owners)same&=owner==0.f;
        for(uint32_t i=0;i<16;++i)same&=row.previousProjection[i]==priorClip.m[i]&&
            aux.previousProjection[i]==inverse.m[i];
        if(!same)continue;
        const auto& chart=*a.chart;
        if(chart.indexCount!=3&&chart.indexCount!=6)continue;
        SurfaceRayPlanarResolvePlan candidate;
        auto& u=candidate.uniforms;
        u.gate={row.owners[0],-row.owners[2],float(stride),float(w)};
        u.origin={chart.origin.x,chart.origin.y,chart.origin.z,float(chart.indexCount/3u)};
        u.u={chart.u.x,chart.u.y,chart.u.z,chart.originUv.x};
        u.v={chart.v.x,chart.v.y,chart.v.z,chart.originUv.y};
        u.n={chart.n.x,chart.n.y,chart.n.z,0.f};
        u.metric={chart.tileMetres.x,chart.tileMetres.y,c->graphHistory.nativeJitterGrid?4.f:3.f,float(h)};
        for(uint32_t i=0;i<3;++i)u.corners[i]={chart.corners[2u*i].x,chart.corners[2u*i].y,
            chart.corners[2u*i+1u].x,chart.corners[2u*i+1u].y};
        u.currentRay={a.ray.x,a.ray.y,a.ray.z,a.orthographic?1.f:0.f};
        u.previousRay={b.ray.x,b.ray.y,b.ray.z,b.orthographic?1.f:0.f};
        surfaceRayPlanarResolveMatrix(u.currentProjection,a.projection);
        surfaceRayPlanarResolveMatrix(u.currentInverse,a.inverse);
        surfaceRayPlanarResolveMatrix(u.previousProjection,b.projection);
        surfaceRayPlanarResolveMatrix(u.previousInverse,b.inverse);
        candidate.program=a.program;candidate.sites=uint32_t((uint64_t(w)*h+stride-1u)/stride);
        candidate.estimatedPixels=surfaceRayPlanarProjectedPixels(a);
        if(!preferCoverage){out=candidate;return true;}
        if(!out.program||candidate.estimatedPixels>out.estimatedPixels||
           (candidate.estimatedPixels==out.estimatedPixels&&u.gate.x<out.uniforms.gate.x))out=candidate;
    }
    return out.program!=nullptr;
}
// Rebudget only an already certified pair; no change to mapping admission.
inline bool applySurfaceRayPlanarResolveSchedule(SurfaceRayPlanarResolvePlan& plan,
        uint32_t w,uint32_t h,uint32_t cap,uint64_t ordinal,bool rotating)noexcept{
    if(!plan.program||plan.uniforms.gate.w!=float(w)||plan.uniforms.metric.w!=float(h))return false;
    const auto schedule=makeSurfaceRayPlanarSchedule(w,h,cap,ordinal,rotating);
    if(!schedule.stride||!schedule.sites)return false;
    plan.uniforms.gate.z=float(schedule.stride);
    plan.uniforms.n.w=float(schedule.phaseCode);
    plan.sites=schedule.sites;return true;
}
// A failed optional specialization must not silently fall back to the
// approximate route for the selected source. Leave other rows untouched.
inline bool disableSurfaceRayPlanarResolveRow(const SurfaceRayPlanarResolvePlan& plan,
        ReceiverMotionMappings& mappings)noexcept{
    if(!plan.program)return false;
    for(size_t i=0;i+1<mappings.size();++i){
        auto& row=mappings[i];
        if(row.owners[0]==plan.uniforms.gate.x&&row.owners[1]==0.f&&
           row.owners[2]==-plan.uniforms.gate.y&&row.owners[3]<0.f){
            row={};mappings[i+1]={};return true;
        }
    }
    return false;
}
// Multi-source mode fails closed for point rows without a selected
// certified plan. Exact-grid and ordinary rows are NOT removed.
inline uint32_t restrictSurfaceRayPlanarPointRows(ReceiverMotionMappings& mappings,
        const SurfaceRayPlanarResolvePlan& a,const SurfaceRayPlanarResolvePlan& b)noexcept{
    uint32_t removed=0;
    for(size_t i=0;i+1<mappings.size();++i){
        auto& row=mappings[i];
        if(!(row.owners[0]>=1.f&&row.owners[1]==0.f&&row.owners[2]<=-1.f&&row.owners[3]<0.f))continue;
        const auto selected=[&](const SurfaceRayPlanarResolvePlan& p){
            return p.program&&row.owners[0]==p.uniforms.gate.x&&row.owners[2]==-p.uniforms.gate.y;
        };
        if(!selected(a)&&!selected(b)){row={};mappings[i+1]={};++removed;}
        ++i;
    }
    return removed;
}
// Portable point mappings are provisional until the exact triangle
// specialization has selected that current/prior owner pair. This guard
// applies even when the triangle runtime flag was disabled after storage.
inline uint32_t restrictSurfaceRayStrataPointRows(ReceiverMotionMappings& mappings,
        std::span<const TemporalReceiverSource> sources,const SurfaceRayPlanarResolvePlan& selected)noexcept{
    uint32_t removed=0;
    for(size_t i=0;i+1<mappings.size();++i){
        auto& row=mappings[i];
        if(!(row.owners[0]>=1.f&&row.owners[0]<=float(maxTemporalReceiverSources)&&
             row.owners[1]==0.f&&row.owners[2]<=-1.f&&row.owners[3]<0.f))continue;
        const auto* s=temporalReceiverByOwner(sources,uint32_t(row.owners[0]));
        if(s&&s->graphHistory.strataPairedOnly&&
           !(selected.program&&row.owners[0]==selected.uniforms.gate.x&&row.owners[2]==-selected.uniforms.gate.y)){
            row={};mappings[i+1]={};++removed;
        }
        ++i;
    }
    return removed;
}
inline void appendSurfaceRayPlanarResolveFields(std::vector<std::string>& names,bool second=false){
    const std::string base=second?"pair2":"pair";
    for(const auto* name:{"Gate","Origin","U","V","N","Metric","Corners0","Corners1",
            "Corners2","CurrentRay","PreviousRay"})names.emplace_back(base+name);
    for(const auto* suffix:{"CurrentP","CurrentI","PreviousP","PreviousI"})
        for(uint32_t i=0;i<4;++i)names.emplace_back(base+suffix+std::to_string(i));
}
} // namespace aiverse::render::macro
