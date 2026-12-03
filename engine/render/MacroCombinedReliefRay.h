// Bounded reference for continuous fields that are NOT one bilinear
// chart (e.g. detile weights and terrain material height contrast).
// The caller certifies a field amplitude and a spatial Lipschitz bound.
// No GPU resources or new geometry owner.
#pragma once
#include <algorithm>
#include <cmath>

namespace aiverse::render::macro {
struct CombinedReliefRay {
    double amplitude=0; // |H| <= amplitude, metres
    double slope=0;     // |H(p)-H(q)| <= slope * |p-q|
    double rise=0;      // vertical separation per unit ray distance
    double travelRate=0;// XZ travel per unit ray distance
    double maxRay=0;    // maximum positive ray distance
};
struct CombinedReliefInterval {double limit=0;};
enum class CombinedReliefStatus {Unsupported,Incomplete,Miss,Hit};
struct CombinedReliefIntersection {double distance=0,upper=0;};

// Exactly the shader admission policy: the whole F(t)=H(p+t*d)-rise*t
// interval must be strictly decreasing, with a numerical safety margin.
// Not an arbitrary height marcher, and not a proof from a few samples.
inline bool prepareCombinedReliefRay(const CombinedReliefRay& ray,CombinedReliefInterval& out) {
    if(!std::isfinite(ray.amplitude)||!std::isfinite(ray.slope)||
       !std::isfinite(ray.rise)||!std::isfinite(ray.travelRate)||!std::isfinite(ray.maxRay)||
       !(ray.amplitude>0)||ray.slope<0||ray.travelRate<0||!(ray.maxRay>0)||
       !(ray.rise>1.1*ray.slope*ray.travelRate)||!(ray.rise>0))return false;
    const double limit=std::min(ray.amplitude*1.0001/ray.rise,ray.maxRay*.99999);
    if(!(limit>0)||!std::isfinite(limit))return false;
    out={limit};return true;
}

// The callback is the SAME combined field along the ray, in metres.
// It must satisfy the certified bounds above. Positive relief only;
// negative or zero field preserves the ordinary raster surface.
// On failure or miss leave out unchanged. The accepted farther bracket
// endpoint cannot move the raster surface ahead of the actual root.
template<class Sample>
CombinedReliefStatus intersectCombinedRelief(const CombinedReliefRay& ray,
        Sample&& sample,CombinedReliefIntersection& out) {
    CombinedReliefInterval interval;
    if(!prepareCombinedReliefRay(ray,interval))return CombinedReliefStatus::Unsupported;
    const auto residual=[&](double t){return sample(t)-ray.rise*t;};
    const double f0=residual(0);
    if(!std::isfinite(f0))return CombinedReliefStatus::Incomplete;
    if(f0<=0)return CombinedReliefStatus::Miss;
    double lo=0,hi=interval.limit;
    const double fhi=residual(hi);
    if(!std::isfinite(fhi)||fhi>0)return CombinedReliefStatus::Incomplete;
    for(int i=0;i<18;++i){
        const double mid=(lo+hi)*.5;
        if(mid<=lo||mid>=hi)break;
        const double f=residual(mid);
        if(!std::isfinite(f))return CombinedReliefStatus::Incomplete;
        if(f>0)lo=mid;else hi=mid;
    }
    if(hi-lo>interval.limit*.00001)return CombinedReliefStatus::Incomplete;
    if(!(lo>0))return CombinedReliefStatus::Miss;
    out={lo,hi};return CombinedReliefStatus::Hit;
}
} // namespace aiverse::render::macro
