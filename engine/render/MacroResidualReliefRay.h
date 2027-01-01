#pragma once
// The same over triangles that already have a part of the heights: engine/fledge/relief_rays.fdg.
#include "MacroBoundedReliefSearch.h"

namespace nemi::render::macro {
struct ResidualReliefRay {
    double sourceBound=0,sourceSlope=0; // full signed height metres and metres/metre
    double strength=0,fade=0;
    double applied=0,appliedRate=0; // actual interpolated displacement D(0), dD/dt
    double baseRise=0,travelRate=0,maxRay=0;
    double precision=0,clearance=0;
};

// The ray over what the triangles do not have yet; the second one only if it goes up faster than that can.
bool prepareResidualReliefField(const ResidualReliefRay& p,CombinedReliefRay& out) noexcept;
bool prepareResidualReliefRay(const ResidualReliefRay& p,CombinedReliefRay& out) noexcept;

template<class Sample>
CombinedReliefStatus intersectResidualRelief(const ResidualReliefRay& ray,Sample&& fullHeight,CombinedReliefIntersection& out) {
    CombinedReliefRay combined;
    if(!prepareResidualReliefRay(ray,combined))return CombinedReliefStatus::Unsupported;
    return intersectCombinedRelief(combined,[&](double t){return ray.fade*(ray.strength*fullHeight(t)-ray.applied);},out);
}
template<class Sample>
CombinedReliefStatus intersectBoundedResidualRelief(const ResidualReliefRay& ray,Sample&& fullHeight,CombinedReliefIntersection& out,double error=0) {
    CombinedReliefRay combined;
    if(!prepareResidualReliefField(ray,combined))return CombinedReliefStatus::Unsupported;
    return intersectBoundedCombinedRelief(combined,[&](double t){return ray.fade*(ray.strength*fullHeight(t)-ray.applied);},out,error);
}
} // namespace nemi::render::macro
