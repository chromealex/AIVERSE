#pragma once
// Bounded, owner-thread lease allocator for Caverns SpatialWorld collider IDs.
// Tracks ONLY Caverns reservations; callers must reserve a dedicated global
// ID namespace disjoint from existing terrain, actors and external systems.
#include "engine/world/TerraWeaveCavernsStreaming.h"
#include <cstdint>
#include <algorithm>
#include <vector>
#include <stdexcept>
#include <optional>
#include <limits>
namespace nemi::terraweave::caverns {
struct ColliderLease {
    uint32_t first=0,count=0;uint64_t token=0;
    constexpr bool operator==(const ColliderLease&)const=default;
};
class CaveColliderLeasePool {
public:
    CaveColliderLeasePool(uint32_t first,uint32_t count):first_(first),count_(count) {
        if(first==0||count==0||uint64_t(first)+count>uint64_t(UINT32_MAX)+1)
            throw std::invalid_argument("Caverns collider pool extent");
    }
    // A pool never silently overlaps a previously reserved live lease.
    std::optional<ColliderLease> reserve(uint32_t count);
    bool release(ColliderLease lease) {
        const auto it=find(lease);
        if(it==live_.end())return false;
        live_.erase(it);return true;
    }
    bool holds(ColliderLease lease)const{return find(lease)!=live_.end();}
    size_t allocations()const{return live_.size();}
private:
    std::vector<ColliderLease>::const_iterator find(const ColliderLease& lease)const{return std::find(live_.begin(),live_.end(),lease);}
    uint32_t first_=0,count_=0;
    uint64_t nextToken_=0;
    std::vector<ColliderLease> live_; // by their first number
};
} // namespace nemi::terraweave::caverns
