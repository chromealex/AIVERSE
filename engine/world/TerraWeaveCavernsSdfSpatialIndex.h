#pragma once
// Stage39: immutable, bounded spatial acceleration for authored CaveVolumeSnapshot.
// The index changes WHERE we look, never HOW the integer SDF is evaluated.
// engine/fledge/cave_index.fdg: a thing is in the layer whose cells are not smaller than it, so in 8 cells at most, whatever its size.
// No global caches, GPU, ECS, mutable reader state, or game-specific dependencies.
#include "engine/world/TerraWeaveCavernsVolumeSnapshot.h"
#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace nemi::terraweave::caverns {
struct CaveSdfIndexConfig {
    int32_t cellCm=4096; // the smallest cells
};
struct CaveSdfIndexStats {
    size_t stamps=0,entrances=0,buckets=0,postings=0;
};
struct CaveSdfPointCandidates {size_t stamps=0,entrances=0;};
class CaveSnapshotSpatialIndex {
public:
    explicit CaveSnapshotSpatialIndex(
        std::shared_ptr<const CaveVolumeSnapshot> source,
        CaveSdfIndexConfig config={})
        :source_(std::move(source)),config_(config) {
        if(!source_||!source_->sourceRevision||!source_->generatorVersion||
           source_->stamps.size()>16384||source_->entrances.size()>4096||
           config_.cellCm<100||config_.cellCm>1000000)
            throw std::invalid_argument("Caverns spatial SDF index settings");
        validate(source_->settings);
        // Snapshot supplied by the authoritative owner is canonical/immutable.
        // The index records its revision and never dereferences mutable data.
        for(const auto& e:source_->entrances) {
            validatePoint({e.xCm,e.caveYcm,e.zCm});
            validatePoint({e.xCm,e.surfaceYcm,e.zCm});
            if(e.radiusCm<=0||e.radiusCm>1000000||
               e.surfaceYcm<e.caveYcm)
                throw std::invalid_argument("Caverns indexed entrance bounds");
        }
        for(const auto& stamp:source_->stamps) {
            validatePoint(stamp.center);
            if(stamp.radiusCm<1||stamp.radiusCm>1000000||
               (stamp.mode!=CaveStampMode::Carve &&
                stamp.mode!=CaveStampMode::Fill))
                throw std::invalid_argument("Caverns indexed stamp bounds");
        }
        build();
    }
    const CaveVolumeSnapshot& snapshot()const noexcept{return *source_;}
    std::shared_ptr<const CaveVolumeSnapshot> frozenSnapshot()const noexcept {
        return source_;
    }
    uint64_t revision()const noexcept{return source_->sourceRevision;}
    const CaveSdfIndexStats& stats()const noexcept{return stats_;}

    // Read-only workload instrumentation, useful for editor brush telemetry.
    // Counts influence candidates which can affect this exact query point;
    // it does not change SDF, allocate memory, or store mutable counters.
    CaveSdfPointCandidates candidates(PointCm p)const;

    // Produces exactly caveSnapshotFieldCm(snapshot(),p) for every legal
    // point, including negative coordinates, touching sphere boundaries,
    // interleaved Carve/Fill IDs and entrance radial tails.
    int64_t field(PointCm p)const;
    std::span<const int32_t> index()const noexcept{return index_;}
private:
    void build();
    std::shared_ptr<const CaveVolumeSnapshot> source_;
    CaveSdfIndexConfig config_;
    CaveSdfIndexStats stats_{};
    std::vector<int32_t> index_;
};
inline CaveMesh generateCaveIndexedSnapshotMesh(
    const CaveSnapshotSpatialIndex& index,ChunkKey3 key,
    uint32_t resolution,int32_t spacingCm,int32_t previewCapCm=0){
    return generateCaveSnapshotMesh(index.snapshot(),key,resolution,spacingCm,previewCapCm);
}
} // namespace nemi::terraweave::caverns
