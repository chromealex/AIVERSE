#pragma once
// The same for a ray that may meet the ground in more than one place: the nearest one to the eye, if it is found in 128 steps for sure.
#include "MacroCombinedReliefRay.h"

namespace nemi::render::macro {
inline constexpr int kBoundedReliefNodes=128;
inline constexpr int kBoundedReliefStack=24;
struct BoundedReliefSearchParams {
    double limit=0,lipschitz=0,error=0,tolerance=0;
};
// `error`: how wrong a height can be.
bool prepareBoundedReliefSearch(const CombinedReliefRay& ray,double error,BoundedReliefSearchParams& out) noexcept;

namespace detail {
CombinedReliefStatus searchRelief(const BoundedReliefSearchParams& p,ReliefHeightAt at,void* self,CombinedReliefIntersection& out) noexcept;
CombinedReliefStatus boundedRelief(const CombinedReliefRay& ray,double error,ReliefHeightAt at,void* self,CombinedReliefIntersection& out) noexcept;
}
// `evaluate` gives the height of the ground above the ray.
template<class Evaluate>
CombinedReliefStatus searchBoundedRelief(const BoundedReliefSearchParams& p,Evaluate&& evaluate,CombinedReliefIntersection& out) {
    using Height=detail::HeightOf<Evaluate>;
    return detail::searchRelief(p,&Height::at,Height::self(evaluate),out);
}
// The quick way for a ray that goes up fast enough, else the search.
template<class Sample>
CombinedReliefStatus intersectBoundedCombinedRelief(const CombinedReliefRay& ray,Sample&& sample,CombinedReliefIntersection& out,double error=0) {
    using Height=detail::HeightOf<Sample>;
    return detail::boundedRelief(ray,error,&Height::at,Height::self(sample),out);
}
} // namespace nemi::render::macro
