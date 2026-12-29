#pragma once
// Where a ray meets heights that a function gives and of which only the greatest and the steepest are known: engine/fledge/relief_rays.fdg.
#include <cmath>
#include <type_traits>

namespace nemi::render::macro {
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

// The height of the ground below a place on the ray, in metres. It must not throw.
using ReliefHeightAt=double(*)(void* self,double t);
namespace detail {
template<class Sample> struct HeightOf {
    static double at(void* self,double t){return double((*static_cast<std::remove_reference_t<Sample>*>(self))(t));}
    static void* self(std::remove_reference_t<Sample>& s){return const_cast<void*>(static_cast<const void*>(&s));}
};
CombinedReliefStatus steadyRelief(const CombinedReliefRay& ray,ReliefHeightAt at,void* self,CombinedReliefIntersection& out) noexcept;
}
// False if the ray does not go up faster than the ground can: then it may meet the ground in more than one place.
bool prepareCombinedReliefRay(const CombinedReliefRay& ray,CombinedReliefInterval& out) noexcept;
// Ground at 0 or below it is not met. A miss or a failure leaves `out` as it was.
template<class Sample>
CombinedReliefStatus intersectCombinedRelief(const CombinedReliefRay& ray,Sample&& sample,CombinedReliefIntersection& out) {
    using Height=detail::HeightOf<Sample>;
    return detail::steadyRelief(ray,&Height::at,Height::self(sample),out);
}
} // namespace nemi::render::macro
