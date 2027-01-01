#pragma once
// Tracks in snow, much finer than its cells: for the picture and for what stands on it, never back into PHYSIS. In Fledge:
// engine/fledge/snow_ground.fdg, SnowGround.cpp.
#include "TerraWeaveSnowLattice.h"
#include <cstdint>
#include <vector>

namespace nemi::terraweave {
struct SnowTrackValue {
    int64_t x=0,z=0; // global lattice
    int32_t depthCm=0,unused=0;
    bool operator==(const SnowTrackValue&)const=default;
};
// Puts values in the order in which the functions below want them: by x, then z. False if a place is there twice.
bool orderSnowTracks(std::vector<SnowTrackValue>& values);
struct SnowTrackLattice {
    uint32_t subdivisions=0; // zero disables fine relief
    std::vector<SnowTrackValue> depressions,meanCorrections; // ordered
    bool operator==(const SnowTrackLattice&)const=default;
    // The coarse mean already has the compaction in it, so the mean of the tracks is added before their own shape is taken off.
    int32_t offsetCm(int32_t base,int64_t xCm,int64_t zCm,int32_t cellMetres)const noexcept;
};
// Adds where the ground changes. False asks for full invalidation.
bool appendSnowTrackDirty(const SnowTrackLattice& old,const SnowTrackLattice& next,int32_t cellMetres,std::vector<RectCm>& out);
} // namespace nemi::terraweave
