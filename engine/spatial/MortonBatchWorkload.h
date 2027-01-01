#pragma once
// Classes of work for a group of boxes, and their costs: engine/fledge/route_costs.fdg.
#include "GpuQueryTypes.h"
#include "MortonMeasuredRoute.h"
#include <span>

namespace nemi::spatial {

// Cost classification only. Never use these counts as a visibility mask
// or a parity certificate. Count exact candidates and screen-size bands
// for all bounds, including outside bounds (legacy may refine them).
struct MortonBatchWorkload {
    uint32_t count=0,candidates=0;
    std::array<uint32_t,5> footprint{}; // <=32, <=128, <=512, larger, near/uncertain
    bool valid()const;
    bool operator==(const MortonBatchWorkload&)const=default;
};

bool classifyMortonBatchWorkload(std::span<const GpuBounds> bounds,
    const GpuQueryParams& query,const float (&vp)[16],uint32_t width,uint32_t height,
    MortonBatchWorkload& out);

// Small fixed bank; full identity is checked by the render owner, not a
// hash of these classes. Lookup never evicts. Only trial insertion can
// replace the least recently used class. Each class keeps its own baseline,
// maintenance estimates, exploration phase and hysteresis.
class MortonBatchCostBank {
public:
    static constexpr size_t kCapacity=8;
    struct Entry {
        MortonMeasuredRoute policy;
        bool nextSpatial=false;
    };
    void reset(){*this={};}
    Entry* find(const MortonBatchWorkload& key);
    Entry* prepare(const MortonBatchWorkload& key,uint64_t frame,bool create);
    static MortonTimingKey timingKey(const MortonBatchWorkload& key){return {1,1,key.count};}
private:
    std::array<MortonBatchWorkload,kCapacity> classes_{};
    std::array<uint64_t,kCapacity> used_{};
    std::array<Entry,kCapacity> entries_{};
};

} // namespace nemi::spatial
