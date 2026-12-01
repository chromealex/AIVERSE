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
    uint32_t sites=0;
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
// Select at most ONE source from already admitted point-history rows.
// Exact grid and ordinary rows have their existing priority and ABI.
// No attempt to reconstruct a chart from stale pointers or GPU LODs.
inline bool makeSurfaceRayPlanarResolvePlan(std::span<const TemporalReceiverSource> current,
        std::span<const TemporalReceiverSource> previous,const ReceiverMotionMappings& mappings,
        uint32_t w,uint32_t h,SurfaceRayPlanarResolvePlan& out)noexcept{
    out={};const uint32_t stride=surfaceRayPlanarResolveStride(w,h);
    if(!stride||!validCompactReceiverTable(current)||!validCompactReceiverTable(previous))return false;
    for(size_t rowIndex=0;rowIndex+1<mappings.size();++rowIndex){
        const auto& row=mappings[rowIndex];
        const auto& aux=mappings[rowIndex+1];
        if(!(row.owners[0]>=1.f&&row.owners[0]<=float(maxTemporalReceiverSources)&&
             row.owners[1]==0.f&&row.owners[2]<=-1.f&&row.owners[2]>=-float(maxTemporalReceiverSources)&&
             row.owners[3]<0.f&&std::floor(row.owners[0])==row.owners[0]&&
             std::floor(row.owners[2])==row.owners[2]))continue;
        const auto* c=temporalReceiverByOwner(current,uint32_t(row.owners[0]));
        const auto* p=temporalReceiverByOwner(previous,uint32_t(-row.owners[2]));
        if(!c||!p||!sameSurfaceRayPlanarSource(*p,*c)||c->graphHistory.width!=w||c->graphHistory.height!=h)continue;
        SurfaceRayPlanarReplayView a,b;
        if(!makeSurfaceRayPlanarReplayView(*c,a)||!makeSurfaceRayPlanarReplayView(*p,b))continue;
        // The row is an existing certified nearest-point mapping; reject
        // accidental mismatched matrices, including a stale mapping row.
        mat4 mapped,inverse;float tolerance=0.f;
        if(!surfaceRayHistoryPointProjection(p->graphHistory,c->graphHistory,p->world,c->world,
             mapped,inverse,tolerance)||row.owners[3]!=-tolerance)continue;
        bool same=true;
        for(float owner:aux.owners)same&=owner==0.f;
        for(uint32_t i=0;i<16;++i)same&=row.previousProjection[i]==mapped.m[i]&&
            aux.previousProjection[i]==inverse.m[i];
        if(!same)continue;
        const auto& chart=*a.chart;
        auto& u=out.uniforms;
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
        out.program=a.program;out.sites=uint32_t((uint64_t(w)*h+stride-1u)/stride);
        return true;
    }
    return false;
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
inline void appendSurfaceRayPlanarResolveFields(std::vector<std::string>& names){
    for(const auto* name:{"pairGate","pairOrigin","pairU","pairV","pairN","pairMetric","pairCorners0","pairCorners1",
            "pairCorners2","pairCurrentRay","pairPreviousRay"})names.emplace_back(name);
    for(const auto* prefix:{"pairCurrentP","pairCurrentI","pairPreviousP","pairPreviousI"})
        for(uint32_t i=0;i<4;++i)names.emplace_back(std::string(prefix)+std::to_string(i));
}
} // namespace aiverse::render::macro
