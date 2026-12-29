#pragma once
// What a tree on the graphics device needs after a change: engine/fledge/morton_routes.fdg.
#include <cstdint>

namespace nemi::spatial {

enum class MortonSnapshotRoute : uint8_t { Refused, Rebuild, FullRefit, DirtyRefit, Reuse };

// The owner advances storage on allocation reuse or any external write to
// retained acceleration storage. Topology changes on ordinal identity,
// coordinate frame or metadata replacement. Geometry tracks source bounds.
struct MortonSnapshotStamp {
    uint64_t scene=0,storage=0,topology=0,geometry=0,previousGeometry=0;
    uint32_t count=0;
    bool valid()const {
        return scene&&storage&&topology&&geometry&&count&&previousGeometry<geometry;
    }
};
struct MortonSnapshotUpdate {
    MortonSnapshotStamp stamp{};
    uint32_t dirtyCount=0;
    bool completeDirty=false,forceRebuild=false;
};

// Pure routing: cacheReady means exact retained handles and domain match.
// A complete dirty list is relative to previousGeometry, not any older
// revision. Revision gaps use a full refit; rollback rebuilds.
MortonSnapshotRoute chooseMortonSnapshotRoute(bool cacheReady,const MortonSnapshotStamp& old,const MortonSnapshotUpdate& next);

// Single outstanding submission, including partial failure. Never wait
// implicitly or permit an unknown completion value to retire a lease.
inline bool mortonSnapshotFenceReady(uint64_t lastFence,uint64_t completed){
    return !lastFence||(completed!=0&&completed>=lastFence);
}

} // namespace nemi::spatial
