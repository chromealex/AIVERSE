#pragma once
// Complete bounded patch data in one compact UBO; no GPU texture/cache.
#include "MacroSurfaceRayTriangleResolve.h"
#include "MacroSurfaceRayTriangleLargeBudget.h"

namespace aiverse::render::macro {
static_assert(maxSurfaceRayTriangleLargeFaces==maxSurfaceRayTrianglePatchFaces);
struct alignas(16) SurfaceRayTriangleLargeFacet {
    float4 origin{},u{},v{},n{},metric{},corners0{},corners1{};
    std::array<float4,3> normals{};
};
static_assert(sizeof(SurfaceRayTriangleLargeFacet)==10u*16u&&alignof(SurfaceRayTriangleLargeFacet)==16);
struct alignas(16) SurfaceRayTriangleLargeExtra {
    float4 count{};
    std::array<SurfaceRayTriangleLargeFacet,maxSurfaceRayTriangleLargeFaces> faces{};
};
static_assert(sizeof(SurfaceRayTriangleLargeExtra)==161u*16u&&alignof(SurfaceRayTriangleLargeExtra)==16);
using SurfaceRayTriangleLargeMappings=std::array<ReceiverMotionMapping,maxSurfaceRayTriangleLargeMappingRows>;

inline bool packSurfaceRayTriangleLargePatch(const SurfaceRayTriangleResolvePlan& plan,
        SurfaceRayTriangleLargeExtra& out)noexcept{
    out={};
    if(!plan.base.program||!plan.patch||!validSurfaceRayTrianglePatch(*plan.patch)||
       plan.patch->faces.size()<3||plan.patch->faces.size()>maxSurfaceRayTriangleLargeFaces)return false;
    out.count.x=float(plan.patch->faces.size());
    for(size_t i=0;i<plan.patch->faces.size();++i){
        const auto& face=plan.patch->faces[i];const auto& c=face.chart;auto& d=out.faces[i];
        d.origin={c.origin.x,c.origin.y,c.origin.z,1.f};
        d.u={c.u.x,c.u.y,c.u.z,c.originUv.x};d.v={c.v.x,c.v.y,c.v.z,c.originUv.y};
        d.n={c.n.x,c.n.y,c.n.z,0.f};d.metric={c.tileMetres.x,c.tileMetres.y,0.f,0.f};
        d.corners0={c.corners[0].x,c.corners[0].y,c.corners[1].x,c.corners[1].y};
        d.corners1={c.corners[2].x,c.corners[2].y,0.f,0.f};
        surfaceRayTriangleResolveNormals(d.normals,face);
    }
    return true;
}
inline void appendSurfaceRayTriangleLargeFields(std::vector<std::string>& names){
    names.emplace_back("triLargeCount");
    for(uint32_t i=0;i<maxSurfaceRayTriangleLargeFaces;++i){
        const auto prefix="triLarge"+std::to_string(i)+"_";
        for(const auto* field:{"Origin","U","V","N","Metric","Corners0","Corners1","N0","N1","N2"})
            names.emplace_back(prefix+field);
    }
}
} // namespace aiverse::render::macro
