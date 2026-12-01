// CPU reference of the exact selected-triangle residual equation.
// Reuses the bounded combined-field root oracle, not another mesh solver.
#pragma once
#include "MacroBoundedReliefSearch.h"

namespace aiverse::render::macro {
struct ResidualReliefRay {
    double sourceBound=0,sourceSlope=0; // full signed height metres and metres/metre
    double strength=0,fade=0;
    double applied=0,appliedRate=0; // actual interpolated displacement D(0), dD/dt
    double baseRise=0,travelRate=0,maxRay=0;
    double precision=0,clearance=0;
};

// Shared residual field envelope. The caller chooses strict monotone or
// bounded nonmonotone traversal; both subtract the SAME applied plane.
inline bool prepareResidualReliefField(const ResidualReliefRay& p,CombinedReliefRay& out) {
    for(double x:{p.sourceBound,p.sourceSlope,p.strength,p.fade,p.applied,p.appliedRate,
                  p.baseRise,p.travelRate,p.maxRay,p.precision,p.clearance})
        if(!std::isfinite(x))return false;
    if(!(p.sourceBound>0&&p.sourceSlope>=0&&p.strength>0&&p.strength<=1&&
         p.fade>0&&p.fade<=1&&p.precision>=0&&p.clearance>0&&p.travelRate>=0&&p.maxRay>0))
        return false;
    const double amplitude=p.sourceBound*p.strength;
    if(std::abs(p.applied)>amplitude+4*p.precision)return false;
    const double rise=p.baseRise+p.fade*p.appliedRate;
    double maxRay=p.maxRay;
    if(p.travelRate>0)maxRay=std::min(maxRay,p.clearance*.999/p.travelRate);
    const CombinedReliefRay ray{(amplitude+std::abs(p.applied)+4*p.precision)*p.fade,
        p.sourceSlope*p.strength*p.fade,rise,p.travelRate,maxRay};
    if(!(rise>0&&maxRay>0)||!std::isfinite(ray.amplitude)||!std::isfinite(ray.slope)||
       !std::isfinite(rise)||!std::isfinite(maxRay))return false;
    out=ray;return true;
}

inline bool prepareResidualReliefRay(const ResidualReliefRay& p,CombinedReliefRay& out) {
    CombinedReliefRay ray;
    CombinedReliefInterval interval;
    if(!prepareResidualReliefField(p,ray)||!prepareCombinedReliefRay(ray,interval))return false;
    out=ray;return true;
}

template<class Sample>
CombinedReliefStatus intersectResidualRelief(const ResidualReliefRay& ray,Sample&& fullHeight,
        CombinedReliefIntersection& out) {
    CombinedReliefRay combined;
    if(!prepareResidualReliefRay(ray,combined))return CombinedReliefStatus::Unsupported;
    return intersectCombinedRelief(combined,[&](double t){
        return ray.fade*(ray.strength*fullHeight(t)-ray.applied);
    },out);
}

template<class Sample>
CombinedReliefStatus intersectBoundedResidualRelief(const ResidualReliefRay& ray,Sample&& fullHeight,
        CombinedReliefIntersection& out,double error=0) {
    CombinedReliefRay combined;
    if(!prepareResidualReliefField(ray,combined))return CombinedReliefStatus::Unsupported;
    return intersectBoundedCombinedRelief(combined,[&](double t){
        return ray.fade*(ray.strength*fullHeight(t)-ray.applied);
    },out,error);
}
} // namespace aiverse::render::macro
