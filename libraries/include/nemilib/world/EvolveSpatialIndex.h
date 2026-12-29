#pragma once
#include "EvolveArea.h"
#include "engine/spatial/BoxIndex.h"
namespace nemi::evolve {
// Immutable derived index; rebuild at authoritative tick barrier.
// Convert half-open integer ECS extents to inclusive library bounds.
class SpatialIndex {
    std::vector<Extent> zones_;
    spatial::BoxIndex index_;
public:
    explicit SpatialIndex(const World& world):SpatialIndex(extents(world)){}
    // Accept a precomputed authoritative extents snapshot (already sorted).
    explicit SpatialIndex(std::vector<Extent> zones):zones_(std::move(zones)){
        std::vector<spatial::BoxIndex::Item> entries;
        entries.reserve(zones_.size());
        for(size_t i=0;i<zones_.size();++i){
            const auto& z=zones_[i];
            entries.push_back({i,{{z.minXcm,z.minZcm,0},{z.maxXcm-1,z.maxZcm-1,0}}});
        }
        index_=spatial::BoxIndex(entries);
    }
    // In the order of the zones.
    template<class Fn> void query(I x,I z,Fn&& fn)const{
        index_.eachAt({x,z,0},[&](uint64_t i){fn(zones_[size_t(i)]);});
    }
};
}
