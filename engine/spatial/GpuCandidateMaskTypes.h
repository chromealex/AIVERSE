#pragma once
#include "GpuQueryTypes.h"
#include <span>
#include <vector>

namespace aiverse::spatial {

// Mask word zero is a fail-open flag; the remaining words are indexed by
// original source ordinal. The list is trusted only if the producer's
// topology, bounds, query and revision/lifetime contract is certified.
// Bad counters, out-of-range or duplicate ordinals retain every instance.
inline std::vector<uint32_t> candidateMaskCpu(uint32_t count,
    std::span<const uint32_t> indices,const GpuQueryCounters& counters){
    if(count>kMaxGpuQueryEntries)return {};
    std::vector<uint32_t> mask(size_t(count)+1);
    if(counters.reserved0||counters.produced>count||
       counters.produced>indices.size()||counters.invalidBounds>counters.produced){
        mask[0]=1;return mask;
    }
    for(uint32_t i=0;i<counters.produced;++i){
        const auto id=indices[i];
        if(id>=count||mask[id+1])mask[0]=1;
        else mask[id+1]=1;
    }
    return mask;
}
inline bool candidateMaskRetains(std::span<const uint32_t> mask,uint32_t ordinal){
    return mask.empty()||mask[0]!=0||size_t(ordinal)>=mask.size()-1||mask[size_t(ordinal)+1]!=0;
}
} // namespace aiverse::spatial
