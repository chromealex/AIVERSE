// CPU visibility adapter for continuous and grain-on-substrate MACRO.
// Borrow the same immutable import-time tile and physical chart; no
// tessellation, per-ray allocation, readback or additional scene owner.
// An authored CPU tile is NOT proof of uploaded native height bytes.
#pragma once
#include "MacroComposite.h"
#include "MacroRayGrainVisibility.h"
#include <memory>

namespace aiverse::render::macro {
enum class RayReliefMode : uint8_t { Continuous, Composite };
struct RayReliefSource {
    MaterialProfile material;
    std::shared_ptr<const NormalHeightTile> tile;
    RayReliefMode mode=RayReliefMode::Continuous;
};
constexpr uint32_t kRayReliefMaxCells=64;

// Validate the entire bounded asset once, not every ray or triangle.
// Share immutable import-time data; the publisher must not mutate it.
inline bool validRayReliefSource(const RayReliefSource& source) noexcept {
    const auto& p=source.material;
    if(!source.tile||!heightReliefProfileEnabled(p)||p.fineRelief!=FineReliefProfile{}||
       (source.mode==RayReliefMode::Composite&&p.grain.layoutVersion!=1)||
       (source.mode!=RayReliefMode::Continuous&&source.mode!=RayReliefMode::Composite)||
       (source.mode==RayReliefMode::Composite&&!analyticSurfaceEnabled(p)))return false;
    const auto& tile=*source.tile;
    if(tile.explicitHeight!=(p.mode==MaterialMode::NormalHeight)||
       tile.width<2||tile.height<2||tile.width>maxNormalTileSide||tile.height>maxNormalTileSide)
        return false;
    const size_t count=size_t(tile.width)*tile.height;
    if(tile.heights.size()!=count||tile.normals.size()!=count)return false;
    for(size_t i=0;i<count;++i){
        const auto n=tile.normals[i];
        if(!std::isfinite(tile.heights[i])||std::abs(tile.heights[i])>p.maxDisplacementMetres||
           !rayGrainFinite(n)||n.z<=0.f||std::abs(dot(n,n)-1.f)>.01f)return false;
    }
    return true;
}

inline float rayReliefPadding(const RayReliefSource& source)noexcept {
    // Both continuous and composite cap total positive height at H.
    // The admitted front-facing ray has N dot toward >= .6. Bound
    // distance by 2H, not the sum of substrate and grain amplitudes.
    return 2.f*source.material.maxDisplacementMetres;
}

inline bool rayReliefAxes(const GiGpuBvhTri& t,const std::array<float2,3>& uv,
        const RayReliefSource& source,RayGrainAxes& axes)noexcept{
    if(!source.tile)return false;
    const auto& p=source.material;
    const auto& tile=*source.tile;
    std::array<float2,3> metric{};
    for(size_t i=0;i<3;++i){
        if(!std::isfinite(uv[i].x)||!std::isfinite(uv[i].y)||
           std::abs(double(uv[i].x)*tile.width)>=1048576.0||
           std::abs(double(uv[i].y)*tile.height)>=1048576.0)return false;
        metric[i]={uv[i].x*p.tileMetresU,uv[i].y*p.tileMetresV};
        if(source.mode==RayReliefMode::Composite&&
           (std::abs(double(metric[i].x)/p.grain.cellMetres)>=1048576.0||
            std::abs(double(metric[i].y)/p.grain.cellMetres)>=1048576.0))return false;
    }
    const float3 a{t.a.x,t.a.y,t.a.z},b{t.b.x,t.b.y,t.b.z},c{t.c.x,t.c.y,t.c.z};
    return prepareRayGrainAxes(b-a,c-a,metric,axes);
}
inline bool rayReliefChartValid(const GiGpuBvhTri& t,const std::array<float2,3>& uv,
        const RayReliefSource& source)noexcept{
    RayGrainAxes axes;return rayReliefAxes(t,uv,source,axes);
}

// UV is the actual post-transform, unwrapped normalized chart (unlike
// the standalone grain sidecar, whose UV is in metres). The original
// triangle remains the footprint. Unsupported angles, unresolved detail,
// incomplete traversal or invalid queries retain the ordinary base,
// matching the underlying bounded raster reference policy.
inline float rayReliefDistance(const GiGpuBvhTri& t,const std::array<float2,3>& uv,
        const RayReliefSource& source,float3 direction,float u,float v,
        float baseHit,float limit,float2 cone) {
    RayGrainAxes axes;
    if(!rayReliefAxes(t,uv,source,axes))return baseHit;
    const auto toward=-direction;
    const float3 dir{dot(toward,axes.u),dot(toward,axes.v),dot(toward,axes.n)};
    if(dir.z<.6f||baseHit<=.001f)return baseHit;
    const double w=1.0-double(u)-double(v);
    ReliefRay ray;
    ray.u=double(uv[0].x)*w+double(uv[1].x)*u+double(uv[2].x)*v;
    ray.v=double(uv[0].y)*w+double(uv[1].y)*u+double(uv[2].y)*v;
    ray.toward=dir;
    const double ratio=std::clamp(double(baseHit)/std::max(double(limit),1e-6),0.0,1.0);
    const double radius=double(cone.x)+(double(cone.y)-cone.x)*ratio;
    ray.footprintMetres=2.0*radius/dir.z;
    // Use the existing shader-compatible chart precision floor for both
    // routes (the unconstrained continuous oracle remains unchanged).
    const auto& p=source.material;
    ray.footprintMetres=std::max(ray.footprintMetres,
        std::max(std::abs(ray.u*p.tileMetresU),std::abs(ray.v*p.tileMetresV))*0.0000002384185791015625);
    ray.maxRayMetres=double(baseHit)-.001;
    ray.maxCells=kRayReliefMaxCells;
    double positive=0;
    if(source.mode==RayReliefMode::Composite){
        const auto hit=intersectCompositeRelief(p,*source.tile,ray);
        // Composite helper retains the complete substrate if its bounded
        // grain candidate window is incomplete. Never use a partial grain.
        positive=hit.rayMetres;
    }else{
        ReliefRayHit hit;
        if(intersectContinuousRelief(p,*source.tile,ray,hit)==ReliefRayStatus::Hit)
            positive=hit.rayMetres;
    }
    if(!std::isfinite(positive)||positive<=0||positive>rayReliefPadding(source))return baseHit;
    const float next=float(double(baseHit)-positive);
    return next>.001f&&next<=baseHit?next:baseHit;
}
} // namespace aiverse::render::macro
