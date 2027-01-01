#pragma once
// Where a ray to the eye meets the heights of a repeating picture on a surface: engine/fledge/relief_rays.fdg, and macro_height.fdg for the shaders.
#include "MacroNormal.h"
#include "MacroMaterialBlock.h"
#include "MacroAppearanceShared.h"
#include "MacroReliefVisibility.h"

namespace nemi::render::macro {

struct ReliefRay {
    double u=0,v=0; // canonical post-transform UV, unwrapped
    float3 toward{0,0,1}; // unit ray from base toward eye in metric (U,V,N)
    double footprintMetres=0;
    double maxRayMetres=1e6;
    uint32_t maxCells=64;
};
enum class ReliefRayStatus : uint8_t { Invalid, Miss, Hit, BudgetLimited };
struct ReliefRayHit {
    double rayMetres=0,u=0,v=0; // positive ray displacement; periodic hit UV
    float3 geometricNormal{0,0,1}; // derivative of the same faded height field
    float visibility=0;
    uint32_t visitedCells=0;
};

namespace relief_ray_detail {
double wrap(double x) noexcept;
// The greatest root of a*x*x+b*x+c from 0 to 1 whose place on the ray, start+x*dt, is between 0 and maxRay.
bool lastRoot(double a,double b,double c,double start,double dt,double maxRay,double& root) noexcept;
}

// The place on the heights that is the nearest to the eye. The ray goes through each texel on its way, so that no ridge is missed. Invalid and BudgetLimited
// leave `out` as it was. The hit is not that of a silhouette: the triangle stays where it is.
ReliefRayStatus intersectContinuousRelief(const MaterialProfile& p,const NormalHeightTile& tile,const ReliefRay& ray,ReliefRayHit& out,double grainCell=0.) noexcept;

} // namespace nemi::render::macro
