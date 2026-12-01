#pragma once
// Integer boundary policy for authoritative native contact producers.
// A native manifold supplies impulse, not contact area. The host authors
// a finite footprint-area budget for each load source. Allocate it once
// across unique loaded snow bins; never multiply the force by point count.
#include "PhysisSnowContactKernel.h"
#include <cstddef>
#include <span>
#include <vector>

namespace aiverse::physis {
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
    if(bins.empty()||bins.size()>snowNativeMaxBins||
       requestedCm2<bins.size()||requestedCm2>snowMaxAreaCm2)return false;
    uint64_t force=0,capacity=0;
    for(const auto& b:bins){
        if(!b.normalLoadMilliN||b.normalLoadMilliN>snowContactMaxForceMilliN-force||
           !b.binAreaCm2||b.binAreaCm2>snowMaxAreaCm2)return false;
        force+=b.normalLoadMilliN;
        capacity+=b.binAreaCm2;
    }
    const auto target=std::min(requestedCm2,capacity);
    const auto remaining=target-bins.size();
    uint64_t prefix=0,assigned=0,covered=0;
    for(auto& b:bins){
        prefix+=b.normalLoadMilliN;
        const auto cumulative=snowVolumeProportion(remaining,prefix,force);
        b.coveredAreaCm2=std::min(b.binAreaCm2,1+cumulative-assigned);
        assigned=cumulative;covered+=b.coveredAreaCm2;
    }
    for(auto& b:bins){
        const auto extra=std::min(target-covered,b.binAreaCm2-b.coveredAreaCm2);
        b.coveredAreaCm2+=extra;covered+=extra;
    }
    actualCm2=covered;return covered==target;
}

// Quantized impulse in micro N*s -> average normal force in milli N
// over one entire fixed step. Use a single checked conversion; the caller
// must NOT multiply by the solver substep count again.
inline bool nativeSnowLoadFromImpulse(uint64_t impulseMicroNs,uint32_t tickRate,
                                      uint64_t& milliN)noexcept{
    if(!tickRate||tickRate>1000||
       impulseMicroNs>(snowContactMaxForceMilliN*1000)/tickRate)return false;
    milliN=(impulseMicroNs*tickRate+500)/1000;
    return milliN<=snowContactMaxForceMilliN;
}
} // namespace aiverse::physis
