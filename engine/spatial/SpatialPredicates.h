#pragma once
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

} // namespace aiverse::spatial
