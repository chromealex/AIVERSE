#pragma once
// Rays of light that meet a triangle with grains: engine/fledge/grain_rays.fdg. The triangle stays what the ray meets, the grains only make the ray shorter.
#include "MacroAnalytic.h"
#include "GiGpuBvh.h"

namespace nemi::render::macro {
struct RayGrainProfile {
    GrainProfile grain{};
    float density=0.f;
};
bool validRayGrain(const RayGrainProfile& g)noexcept;
inline RayGrainProfile rayGrainProfile(const MaterialProfile& p)noexcept{
    RayGrainProfile g{p.grain,p.density};
    g.grain.maxHeight=p.maxDisplacementMetres<p.grain.maxHeight?p.maxDisplacementMetres:p.grain.maxHeight;
    return g;
}
// Rays that go flatter than 0.6 do not look at grains, so they are no further than this before the triangle.
inline float rayGrainPadding(const RayGrainProfile& g)noexcept{return 2.f*g.grain.maxHeight;}
struct RayGrainAxes {float3 u,v,n;};
inline bool rayGrainFinite(float3 v)noexcept{return std::isfinite(v.x)&&std::isfinite(v.y)&&std::isfinite(v.z);}
// Where the metres of a triangle go in the world, from two edges and the metres of its corners. False if it is stretched or mirrored against them.
bool prepareRayGrainAxes(float3 e1,float3 e2,const std::array<float2,3>& metricUv,RayGrainAxes& out)noexcept;
bool rayGrainChartValid(const GiGpuBvhTri& t,const std::array<float2,3>& metricUv,const RayGrainProfile& g)noexcept;
// `cone`: how wide the ray is at its start and at `limit`.
float rayGrainDistance(const GiGpuBvhTri& t,const std::array<float2,3>& metricUv,const RayGrainProfile& g,float3 direction,float u,float v,
        float baseHit,float limit,float2 cone)noexcept;
} // namespace nemi::render::macro
