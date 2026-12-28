#pragma once
// Integer boundary policy for authoritative native contact producers.
// A native manifold supplies impulse, not contact area. The host authors
// a finite footprint-area budget for each load source. Allocate it once
// across unique loaded snow bins; never multiply the force by point count.
#include "PhysisSnowContactKernel.h"
#include <cstddef>
#include <span>
#include <vector>

namespace nemi::physis {
struct NativeSnowBinLoad {
    uint64_t normalLoadMilliN=0,binAreaCm2=0,coveredAreaCm2=0;
};
constexpr std::size_t snowNativeMaxBins=256;
// Input must already be in stable site order, with duplicate sites merged.
// Preserve all accepted force. Allocate at least 1 cm2 per loaded site,
// then distribute the remaining area by force, respecting bin capacities.
// Spare area after capacity clipping is assigned in stable site order.
// If the requested area cannot fit the bins, return the actual covered
// area and leave the remainder explicit; never claim an invented footprint.
inline bool allocateNativeSnowArea(std::span<NativeSnowBinLoad> bins,
                                  uint64_t requestedCm2,uint64_t& actualCm2){
    static_assert(sizeof(NativeSnowBinLoad)==3*sizeof(uint64_t));
    const auto covered=fledge::spreadFootprint({reinterpret_cast<uint64_t*>(bins.data()),bins.size()*3},requestedCm2);
    if(covered<0)return false;
    actualCm2=uint64_t(covered);return true;
}

// Quantized impulse in micro N*s -> average normal force in milli N
// over one entire fixed step. Use a single checked conversion; the caller
// must NOT multiply by the solver substep count again.
inline bool nativeSnowLoadFromImpulse(uint64_t impulseMicroNs,uint32_t tickRate,
                                      uint64_t& milliN)noexcept{
    const auto force=fledge::forceOfImpulse(impulseMicroNs,tickRate);
    if(force<0)return false;
    milliN=uint64_t(force);return true;
}
} // namespace nemi::physis
