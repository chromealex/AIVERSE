#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>

namespace aiverse::spatial {

// Keep existing exact side-plane behavior distinct from the conservative
// presentation query margin. Both use the same support-point convention.
enum class PlaneBoundary { Exact, Conservative };

template<PlaneBoundary Boundary,std::size_t N>
inline bool planeRejectsAabb(const std::array<float,4>& plane,
                            const std::array<float,N>& lo,
                            const std::array<float,N>& hi) noexcept {
    static_assert(N>=3);
    const float qx=plane[0]>=0?hi[0]:lo[0];
    const float qy=plane[1]>=0?hi[1]:lo[1];
    const float qz=plane[2]>=0?hi[2]:lo[2];
    if constexpr(Boundary==PlaneBoundary::Exact) {
        // Preserve the legacy View expression, including boundary equality
        // and IEEE comparisons on nonfinite input. No new bounds validation.
        return plane[0]*qx+plane[1]*qy+plane[2]*qz+plane[3]<0.f;
    }else{
        const float x=plane[0]*qx,y=plane[1]*qy,z=plane[2]*qz;
        const float margin=(std::abs(x)+std::abs(y)+std::abs(z)+std::abs(plane[3]))*2e-6f+1e-6f;
        return ((x+y)+z)+plane[3]<-margin;
    }
}

inline bool planeRejectsSphere(const std::array<float,4>& plane,
                              const std::array<float,3>& center,
                              float radius,float normalLength) noexcept {
    return plane[0]*center[0]+plane[1]*center[1]+plane[2]*center[2]+plane[3]<
           -radius*normalLength;
}

// Ray/AABB contracts deliberately differ. Direct division preserves the
// runtime GI shader's near-parallel test; the reciprocal policy preserves the
// offline baker's signed-direction floor and far endpoint expansion.
// Neither contract changes caller validation, traversal or triangle tests.
template<class Point>
inline bool rayAabbDirect(const Point& lower,const Point& upper,
                          const Point& origin,const Point& direction,
                          float maxDist,float parallelEpsilon) noexcept {
    float lo=0,hi=maxDist;
    for(std::size_t k=0;k<3;++k){
        const float p=origin[k],d=direction[k],mn=lower[k],mx=upper[k];
        if(std::abs(d)<parallelEpsilon){
            if(p<mn||p>mx)return false;
            continue;
        }
        float t0=(mn-p)/d,t1=(mx-p)/d;
        if(t0>t1)std::swap(t0,t1);
        lo=std::max(lo,t0);
        hi=std::min(hi,t1);
        if(lo>hi)return false;
    }
    return true;
}

template<class Point>
inline std::array<float,3> rayAabbFlooredInverse(const Point& direction,float epsilon) noexcept {
    std::array<float,3> inv{};
    for(std::size_t k=0;k<3;++k)
        inv[k]=1.0f/(std::fabs(direction[k])>epsilon?direction[k]:epsilon);
    return inv;
}

template<class Bounds,class Point>
inline bool rayAabbReciprocal(const Bounds& lower,const Bounds& upper,
                              const Point& origin,const Point& inverse,
                              float maxDist,float farScale,float& nearDist) noexcept {
    float lo=0,hi=maxDist;
    for(std::size_t k=0;k<3;++k){
        float a=(lower[k]-origin[k])*inverse[k],b=(upper[k]-origin[k])*inverse[k];
        if(a>b)std::swap(a,b);
        lo=std::max(lo,a);hi=std::min(hi,b*farScale);
    }
    nearDist=lo;
    return lo<=hi;
}

} // namespace aiverse::spatial
