#pragma once
// TerraWeave Caverns Stage18: immutable, versioned density snapshot.
// Authoritative gameplay should persist the inputs, never GPU mesh bytes.
// All coordinates are signed centimetres, positive field = empty cave.
#include "TerraWeaveCavernsEntrances.h"
#include <algorithm>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace nemi::terraweave::caverns {

enum class CaveStampMode : uint8_t { Carve=0, Fill=1 };
struct CaveSphereStamp {
    uint64_t id=0; // Stable authored identity, unique per snapshot.
    PointCm center{};
    int32_t radiusCm=100;
    CaveStampMode mode=CaveStampMode::Carve;
    constexpr bool operator==(const CaveSphereStamp&)const=default;
};
struct CaveVolumeSnapshot {
    uint64_t generatorVersion=1;
    uint64_t sourceRevision=1;
    Settings settings{};
    std::vector<Entrance> entrances; // Entire relevant influence region, not only current tile
    std::vector<CaveSphereStamp> stamps;
};
// Throws if something is outside of the world or has no size; `sorted`: also if the names do not go up; `below` above 0: names of stamps are
// from 1 to below it. Rules: engine/fledge/cave_plan.fdg.
void checkCaveShapes(const std::vector<Entrance>& entrances,const std::vector<CaveSphereStamp>& stamps,bool sorted,uint64_t below=0);
void sortCaveShapes(std::vector<Entrance>& entrances,std::vector<CaveSphereStamp>& stamps);
// Validation and canonical ordering happen once on the scene owner thread.
// The same snapshot must be used for EVERY adjacent chunk and worker.
inline void canonicalizeCaveSnapshot(CaveVolumeSnapshot& snapshot) {
    if(!snapshot.generatorVersion||!snapshot.sourceRevision)
        throw std::invalid_argument("Caverns snapshot revision");
    validate(snapshot.settings);
    if(snapshot.stamps.size()>16384||snapshot.entrances.size()>4096)
        throw std::length_error("Caverns snapshot element budget");
    sortCaveShapes(snapshot.entrances,snapshot.stamps);
    checkCaveShapes(snapshot.entrances,snapshot.stamps,true);
}
// One immutable field source, shared by all chunk generations.
// Fill always wins over carve where fields overlap (independent of order).
int64_t caveSnapshotFieldCm(const CaveVolumeSnapshot& snapshot,PointCm p);
// `previewCapCm` above 0 also cuts the caves with a box of that half size around 0 (TerraWeaveCavernsChartPreview.h).
CaveMesh generateCaveSnapshotMesh(const CaveVolumeSnapshot& snapshot,ChunkKey3 key,uint32_t resolution,
                                  int32_t spacingCm,int32_t previewCapCm=0);
} // namespace nemi::terraweave::caverns
