#pragma once
#include "GpuQueryTypes.h"
#include <span>
#include <vector>

namespace nemi::spatial {

// Mask word zero is a fail-open flag; the remaining words are indexed by
// original source ordinal. The list is trusted only if the producer's
// topology, bounds, query and revision/lifetime contract is certified.
// Bad counters, out-of-range or duplicate ordinals retain every instance.
std::vector<uint32_t> candidateMaskCpu(uint32_t count,
    std::span<const uint32_t> indices,const GpuQueryCounters& counters);

inline bool candidateMaskRetains(std::span<const uint32_t> mask,uint32_t ordinal){
    return mask.empty()||mask[0]!=0||size_t(ordinal)>=mask.size()-1||mask[size_t(ordinal)+1]!=0;
}
} // namespace nemi::spatial
