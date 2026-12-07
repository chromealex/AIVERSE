#pragma once
#include "StrataGpuCulling.h"
#include <algorithm>
#include <memory>

namespace aiverse::render::strata {

enum class SpatialParityStatus : uint8_t {
    None, Pending, Matched, Mismatch, Refused, Expired
};

// A completed observation for one exact submission, NOT a transferable
// production certificate or proof of raster/material/caster equivalence.
struct SpatialParityReport {
    SpatialParityStatus status=SpatialParityStatus::None;
    uint64_t frame=0,fence=0,scene=0,sourceEpoch=0,sourceRevision=0;
    spatial::MortonSnapshotRoute route=spatial::MortonSnapshotRoute::Refused;
    uint32_t legacyRanges=0,spatialRanges=0,legacyExamined=0,spatialExamined=0;
    std::string sourceKey;
    GpuPassConfig pass{};
    uint32_t instanceCount=0;
};

inline bool equalSpatialSelection(const GpuSelectionReadback& a,
                                  const GpuSelectionReadback& b) {
    auto valid=[](const GpuSelectionReadback& r){
        return r.valid()&&!r.counters.invalid&&!r.counters.overflow&&
            r.ranges.size()<=2048&&r.counters.produced==r.ranges.size();
    };
    if(!valid(a)||!valid(b)||a.ranges.size()!=b.ranges.size())return false;
    using Key=std::array<uint32_t,7>;
    auto keys=[](const GpuSelectionReadback& r){
        std::vector<Key> out;out.reserve(r.ranges.size());
        for(const auto& v:r.ranges)
            out.push_back({v.instanceToken,v.gpuFirstIndex,v.indexCount,v.materialGroup,
                v.nodeIndex,v.primitiveIndex,v.localFirstIndex});
        std::sort(out.begin(),out.end());
        return out;
    };
    for(const auto& v:a.ranges)if(v.reserved||!v.indexCount)return false;
    for(const auto& v:b.ranges)if(v.reserved||!v.indexCount)return false;
    const auto left=keys(a),right=keys(b);
    // Duplicate selected records are not a valid matching frontier.
    return left==right&&std::adjacent_find(left.begin(),left.end())==left.end();
}

// Callbacks retain only bounded readback storage, never the scene or
// adapter address. Consume on the RHI owner thread after fence completion.
struct SpatialParityReadbacks {
    GpuSelectionReadback legacy,filtered;
    bool legacyReady=false,filteredReady=false;
};

} // namespace aiverse::render::strata
