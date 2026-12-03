// Bounded nearest positive relief intersection for nonmonotone fields.
// The caller certifies |H| <= amplitude and |dH/dt| <= slope*travelRate.
// A positive witness and a bounded rightmost root envelope are required;
// never publish a partially visited candidate or average independent hits.
#pragma once
#include "MacroCombinedReliefRay.h"
#include <array>
#include <limits>

namespace aiverse::render::macro {
inline constexpr int kBoundedReliefNodes=128;
inline constexpr int kBoundedReliefStack=24;
struct BoundedReliefSearchParams {
    double limit=0,lipschitz=0,error=0,tolerance=0;
};
inline bool prepareBoundedReliefSearch(const CombinedReliefRay& ray,double error,
        BoundedReliefSearchParams& out) {
    if(!std::isfinite(ray.amplitude)||!std::isfinite(ray.slope)||
       !std::isfinite(ray.rise)||!std::isfinite(ray.travelRate)||
       !std::isfinite(ray.maxRay)||!std::isfinite(error)||
       !(ray.amplitude>0&&ray.rise>0&&ray.maxRay>0)||ray.slope<0||
       ray.travelRate<0||error<0)return false;
    const double limit=(ray.amplitude+4*error)*1.0001/ray.rise;
    const double L=(ray.slope*ray.travelRate+ray.rise)*1.0001;
    const double tolerance=std::max(limit*.0001,8*error/ray.rise);
    // A clipped search cannot exclude a second closer positive root.
    if(!(limit>0&&limit<ray.maxRay*.99999&&L>0&&tolerance>0&&
         tolerance<=limit*.01)||!std::isfinite(limit)||!std::isfinite(L)||
         !std::isfinite(tolerance))return false;
    out={limit,L,error,tolerance};return true;
}

struct BoundedReliefInterval {double a=0,b=0,fa=0,fb=0;};
inline double boundedReliefUpper(const BoundedReliefInterval& i,double L,double error) {
    // Two endpoint Lipschitz cones. The maximum term also makes the
    // envelope conservative if endpoint roundoff perturbs their slopes.
    return std::max({i.fa,i.fb,.5*(i.fa+i.fb+L*(i.b-i.a))})+error;
}

// Right-first binary subdivision. A small unresolved interval is NOT
// discarded: remember its upper edge and require a positive witness
// within the error envelope of every possible closer root.
// Error is an assumed absolute bound on each evaluated residual.
template<class Evaluate>
CombinedReliefStatus searchBoundedRelief(const BoundedReliefSearchParams& p,
        Evaluate&& evaluate,CombinedReliefIntersection& out) {
    if(!std::isfinite(p.limit)||!std::isfinite(p.lipschitz)||
       !std::isfinite(p.error)||!std::isfinite(p.tolerance)||
       !(p.limit>0&&p.lipschitz>0&&p.tolerance>0&&p.tolerance<=p.limit*.01)||
       p.error<0)return CombinedReliefStatus::Unsupported;
    BoundedReliefInterval current{0,p.limit,evaluate(0),evaluate(p.limit)};
    if(!std::isfinite(current.fa)||!std::isfinite(current.fb)||current.fb>=-p.error)
        return CombinedReliefStatus::Incomplete;
    std::array<BoundedReliefInterval,kBoundedReliefStack> stack{};
    int count=0;double possibleUpper=-1;
    for(int node=0;node<kBoundedReliefNodes;++node){
        if(possibleUpper>=0&&possibleUpper-current.b>p.tolerance)
            return CombinedReliefStatus::Incomplete;
        const double upper=boundedReliefUpper(current,p.lipschitz,p.error);
        if(!std::isfinite(upper))return CombinedReliefStatus::Incomplete;
        if(upper>=0){
            const double mid=current.a+(current.b-current.a)*.5;
            if(current.b-current.a<=p.tolerance*.25||mid<=current.a||mid>=current.b){
                if(possibleUpper<0)possibleUpper=current.b;
                const double witness=current.fb>p.error?current.b:
                    current.fa>p.error?current.a:-1.;
                if(witness>0&&possibleUpper>witness&&possibleUpper-witness<=p.tolerance){
                    out={witness,possibleUpper};return CombinedReliefStatus::Hit;
                }
            }else{
                if(count>=kBoundedReliefStack)return CombinedReliefStatus::Incomplete;
                const double f=evaluate(mid);
                if(!std::isfinite(f))return CombinedReliefStatus::Incomplete;
                stack[count++]={current.a,mid,current.fa,f};
                current={mid,current.b,f,current.fb};
                continue;
            }
        }
        if(!count)return possibleUpper<0?CombinedReliefStatus::Miss:CombinedReliefStatus::Incomplete;
        current=stack[--count];
    }
    return CombinedReliefStatus::Incomplete;
}

// Retain the established cheap monotone path. The opt-in general path
// uses the complete amplitude envelope, never a clipped nonmonotone ray.
template<class Sample>
CombinedReliefStatus intersectBoundedCombinedRelief(const CombinedReliefRay& ray,
        Sample&& sample,CombinedReliefIntersection& out,double error=0) {
    CombinedReliefInterval monotone;
    if(prepareCombinedReliefRay(ray,monotone))
        return intersectCombinedRelief(ray,sample,out);
    BoundedReliefSearchParams p;
    if(!prepareBoundedReliefSearch(ray,error,p))return CombinedReliefStatus::Unsupported;
    return searchBoundedRelief(p,[&](double t){return sample(t)-ray.rise*t;},out);
}
} // namespace aiverse::render::macro
