#pragma once
// Stage 20P2: opt-in native paired resolve for a COMPLETE one/two-face
// indexed patch. Reuse the planar owner/matrix/schedule prefix. Do not
// truncate a larger patch: all competing faces must be represented.
#include "MacroSurfaceRayTriangleReplay.h"
#include "MacroSurfaceRayPlanarResolve.h"

namespace aiverse::render::macro {
inline constexpr uint32_t maxSurfaceRayTriangleResolveFaces=2;
struct alignas(16) SurfaceRayTriangleResolveExtra {
    std::array<float4,3> firstNormals{}; // firstNormals[0].w = total faces
    float4 origin{},u{},v{},n{},metric{},corners0{},corners1{};
    std::array<float4,3> secondNormals{};
};
static_assert(sizeof(SurfaceRayTriangleResolveExtra)==13u*16u&&alignof(SurfaceRayTriangleResolveExtra)==16);
struct SurfaceRayTriangleResolvePlan {
    SurfaceRayPlanarResolvePlan base{};
    SurfaceRayTriangleResolveExtra extra{};
    const SurfaceRayTrianglePatch* patch=nullptr; // borrowed synchronously from receiver proof
};
inline void surfaceRayTriangleResolveNormals(std::array<float4,3>& dst,
        const SurfaceRayTriangleFacet& face)noexcept{
    for(uint32_t i=0;i<3;++i)dst[i]={face.normals[i].x,face.normals[i].y,face.normals[i].z,0.f};
}
inline bool makeSurfaceRayTriangleResolvePlan(std::span<const TemporalReceiverSource> current,
        std::span<const TemporalReceiverSource> previous,const ReceiverMotionMappings& mappings,
        uint32_t w,uint32_t h,SurfaceRayTriangleResolvePlan& out,
        uint32_t faceLimit=maxSurfaceRayTriangleResolveFaces)noexcept{
    out={};const auto schedule=makeSurfaceRayPlanarSchedule(w,h,maxSurfaceRayPlanarResolveSites);
    if(!faceLimit||faceLimit>maxSurfaceRayTriangleVirtualPatchFaces||!schedule.stride||
       !validCompactReceiverTable(current)||!validCompactReceiverTable(previous))return false;
    for(size_t rowIndex=0;rowIndex+1<mappings.size();++rowIndex){
        const auto& row=mappings[rowIndex];const auto& aux=mappings[rowIndex+1];
        if(!(row.owners[0]>=1.f&&row.owners[0]<=float(maxTemporalReceiverSources)&&
             row.owners[1]==0.f&&row.owners[2]<=-1.f&&row.owners[2]>=-float(maxTemporalReceiverSources)&&
             row.owners[3]<0.f&&std::floor(row.owners[0])==row.owners[0]&&
             std::floor(row.owners[2])==row.owners[2]))continue;
        const auto* c=temporalReceiverByOwner(current,uint32_t(row.owners[0]));
        const auto* p=temporalReceiverByOwner(previous,uint32_t(-row.owners[2]));
        if(!c||!p||!sameSurfaceRayTriangleSource(*p,*c)||c->graphHistory.width!=w||c->graphHistory.height!=h)continue;
        SurfaceRayTriangleReplayView a,b;
        if(!makeSurfaceRayTriangleReplayView(*c,a)||!makeSurfaceRayTriangleReplayView(*p,b)||
           a.patch->faces.size()>faceLimit)continue;
        mat4 mapped,inverse,priorClip;float tolerance=0.f;
        if(!surfaceRayHistoryPointProjection(p->graphHistory,c->graphHistory,p->world,c->world,
             mapped,inverse,tolerance,&priorClip)||row.owners[3]!=-tolerance)continue;
        bool same=true;
        for(float owner:aux.owners)same&=owner==0.f;
        for(uint32_t i=0;i<16;++i)same&=row.previousProjection[i]==priorClip.m[i]&&aux.previousProjection[i]==inverse.m[i];
        if(!same)continue;
        const auto& first=a.patch->faces[0];const auto& chart=first.chart;
        auto& u=out.base.uniforms;
        u.gate={row.owners[0],-row.owners[2],float(schedule.stride),float(w)};
        u.origin={chart.origin.x,chart.origin.y,chart.origin.z,1.f};
        u.u={chart.u.x,chart.u.y,chart.u.z,chart.originUv.x};
        u.v={chart.v.x,chart.v.y,chart.v.z,chart.originUv.y};
        u.n={chart.n.x,chart.n.y,chart.n.z,0.f};
        u.metric={chart.tileMetres.x,chart.tileMetres.y,c->graphHistory.nativeJitterGrid?4.f:3.f,float(h)};
        u.corners[0]={chart.corners[0].x,chart.corners[0].y,chart.corners[1].x,chart.corners[1].y};
        u.corners[1]={chart.corners[2].x,chart.corners[2].y,0.f,0.f};
        surfaceRayTriangleResolveNormals(out.extra.firstNormals,first);
        out.extra.firstNormals[0].w=float(a.patch->faces.size());
        if(a.patch->faces.size()==2){
            const auto& face=a.patch->faces[1];const auto& d=face.chart;auto& e=out.extra;
            e.origin={d.origin.x,d.origin.y,d.origin.z,1.f};
            e.u={d.u.x,d.u.y,d.u.z,d.originUv.x};e.v={d.v.x,d.v.y,d.v.z,d.originUv.y};
            e.n={d.n.x,d.n.y,d.n.z,0.f};e.metric={d.tileMetres.x,d.tileMetres.y,0.f,0.f};
            e.corners0={d.corners[0].x,d.corners[0].y,d.corners[1].x,d.corners[1].y};
            e.corners1={d.corners[2].x,d.corners[2].y,0.f,0.f};
            surfaceRayTriangleResolveNormals(e.secondNormals,face);
        }
        u.currentRay={a.raster.ray.x,a.raster.ray.y,a.raster.ray.z,a.raster.orthographic?1.f:0.f};
        u.previousRay={b.raster.ray.x,b.raster.ray.y,b.raster.ray.z,b.raster.orthographic?1.f:0.f};
        surfaceRayPlanarResolveMatrix(u.currentProjection,a.raster.projection);
        surfaceRayPlanarResolveMatrix(u.currentInverse,a.raster.inverse);
        surfaceRayPlanarResolveMatrix(u.previousProjection,b.raster.projection);
        surfaceRayPlanarResolveMatrix(u.previousInverse,b.raster.inverse);
        out.base.program=a.raster.program;out.base.sites=schedule.sites;out.patch=a.patch;
        for(const auto& face:a.patch->faces){
            auto v=a.raster;v.chart=&face.chart;
            out.base.estimatedPixels=std::min(w*h,out.base.estimatedPixels+surfaceRayPlanarProjectedPixels(v));
        }
        return true;
    }
    return false;
}
inline void appendSurfaceRayTriangleResolveFields(std::vector<std::string>& names){
    for(const auto* name:{"triFirstN0","triFirstN1","triFirstN2","triOrigin","triU","triV","triN","triMetric",
            "triCorners0","triCorners1","triSecondN0","triSecondN1","triSecondN2"})names.emplace_back(name);
}
} // namespace aiverse::render::macro
