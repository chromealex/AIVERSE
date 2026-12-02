// Direct visibility reference for the existing standalone MACRO3 ellipsoids.
// The base triangle is still the projected coverage domain. This is NOT a
// new mesh, general displaced solid, or camera-depth/receiver parity proof.
#pragma once
#include "MacroAnalytic.h"
#include "GiGpuBvh.h"

namespace aiverse::render::macro {
struct RayGrainProfile {
    GrainProfile grain{};
    float density=0.f;
};
inline MaterialProfile rayGrainMaterial(const RayGrainProfile& g)noexcept{
    MaterialProfile p;p.mode=MaterialMode::Granular;p.maxDetail=3;
    p.grain=g.grain;p.density=g.density;p.maxDisplacementMetres=g.grain.maxHeight;
    return p;
}
inline bool validRayGrain(const RayGrainProfile& g)noexcept{
    return g.grain.layoutVersion==1&&analyticSurfaceEnabled(rayGrainMaterial(g));
}
inline RayGrainProfile rayGrainProfile(const MaterialProfile& p)noexcept{
    RayGrainProfile g{p.grain,p.density};
    g.grain.maxHeight=std::min(p.grain.maxHeight,p.maxDisplacementMetres);
    return g;
}
inline float rayGrainPadding(const RayGrainProfile& g)noexcept{
    // At the admitted N dot toward >= .6, the positive ray interval is
    // <= H/.6. Two heights safely cover that interval and float rounding.
    return 2.f*g.grain.maxHeight;
}
struct RayGrainAxes {float3 u,v,n;};
inline bool rayGrainFinite(float3 v)noexcept{
    return std::isfinite(v.x)&&std::isfinite(v.y)&&std::isfinite(v.z);
}
inline bool prepareRayGrainAxes(float3 e1,float3 e2,
        const std::array<float2,3>& metricUv,RayGrainAxes& out)noexcept{
    const float2 a{metricUv[1].x-metricUv[0].x,metricUv[1].y-metricUv[0].y};
    const float2 b{metricUv[2].x-metricUv[0].x,metricUv[2].y-metricUv[0].y};
    const float jac=a.x*b.y-a.y*b.x;
    const float denom=std::max(std::sqrt(a.x*a.x+a.y*a.y)*std::sqrt(b.x*b.x+b.y*b.y),1e-30f);
    if(!std::isfinite(jac)||!std::isfinite(denom)||std::abs(jac)<denom*1e-4f)return false;
    auto u=(e1*b.y-e2*a.y)*(1.f/jac),v=(e2*a.x-e1*b.x)*(1.f/jac);
    if(!rayGrainFinite(u)||!rayGrainFinite(v)||std::abs(dot(u,u)-1.f)>.02f||
       std::abs(dot(v,v)-1.f)>.02f||std::abs(dot(u,v))>.02f)return false;
    u=normalize(u);v=normalize(v-u*dot(u,v));
    const auto face=cross(e1,e2);const float n2=dot(face,face);
    if(!std::isfinite(n2)||n2<=1e-20f)return false;
    const auto n=face*(1.f/std::sqrt(n2));
    if(std::abs(dot(normalize(cross(u,v)),n))<.995f)return false;
    out={u,v,n};return true;
}
inline bool rayGrainChartValid(const GiGpuBvhTri& t,const std::array<float2,3>& metricUv,
        const RayGrainProfile& g)noexcept{
    if(!validRayGrain(g))return false;
    for(const auto uv:metricUv){
        const float u=uv.x/g.grain.cellMetres,v=uv.y/g.grain.cellMetres;
        if(!std::isfinite(u)||!std::isfinite(v)||std::abs(u)>=1048576.f||std::abs(v)>=1048576.f)return false;
    }
    const float3 a{t.a.x,t.a.y,t.a.z},b{t.b.x,t.b.y,t.b.z},c{t.c.x,t.c.y,t.c.z};
    RayGrainAxes axes;return prepareRayGrainAxes(b-a,c-a,metricUv,axes);
}
inline float rayGrainDistance(const GiGpuBvhTri& t,const std::array<float2,3>& metricUv,
        const RayGrainProfile& g,float3 direction,float u,float v,float baseHit,float limit,
        float2 cone)noexcept{
    const float3 a{t.a.x,t.a.y,t.a.z},b{t.b.x,t.b.y,t.b.z},c{t.c.x,t.c.y,t.c.z};
    RayGrainAxes axes;
    if(!prepareRayGrainAxes(b-a,c-a,metricUv,axes))return baseHit;
    const auto toward=-direction;
    const float3 dir{dot(toward,axes.u),dot(toward,axes.v),dot(toward,axes.n)};
    if(dir.z<.6f)return baseHit;
    const float w=1.f-u-v,cell=g.grain.cellMetres;
    const float2 metric{metricUv[0].x*w+metricUv[1].x*u+metricUv[2].x*v,
                        metricUv[0].y*w+metricUv[1].y*u+metricUv[2].y*v};
    const float ratio=std::clamp(baseHit/std::max(limit,1e-6f),0.f,1.f);
    const float radius=cone.x+(cone.y-cone.x)*ratio;
    const float fp=(2.f*radius/dir.z)/cell;
    const auto hit=intersectAnalyticGrains(rayGrainMaterial(g),
        {{metric.x/cell,metric.y/cell},dir,fp,(baseHit-.001f)/cell});
    if(!hit.hit)return baseHit;
    const float next=baseHit-hit.rayCells*cell;
    return next>.001f&&next<=baseHit?next:baseHit;
}
} // namespace aiverse::render::macro
