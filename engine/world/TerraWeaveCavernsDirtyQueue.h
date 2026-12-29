#pragma once
// Caverns Stage21: bounded, revision-aware dirty chunk notification queue.
// Immutable input coordinates only; caller owns worker scheduling and all
// GeometryScene/STRATA/physics publication barriers.
#include "engine/world/TerraWeaveCavernsRaycast.h"
#include "engine/world/TerraWeaveCavernsStreaming.h"
#include <algorithm>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <vector>

namespace nemi::terraweave::caverns {
struct CaveDirtyChunk {
    ChunkKey3 key{};
    uint64_t sourceRevision=0;
    uint64_t serial=0;
};
class CaveDirtyQueue {
public:
    explicit CaveDirtyQueue(size_t limit=4096):limit_(limit){
        if(!limit||limit>65536)throw std::invalid_argument("Caverns dirty queue cap");
    }
    // Every stamp update is applied across its bounding 3D region and a
    // gradient halo, using signed world-coordinate floor division.
    void enqueue(CaveDirtyBounds bounds,uint32_t resolution,int32_t spacingCm,
                 uint64_t sourceRevision);
    std::vector<CaveDirtyChunk> pending(size_t maxCount=64)const {
        if(!maxCount||maxCount>limit_)throw std::invalid_argument("Caverns dirty poll cap");
        return {dirty_.begin(),dirty_.begin()+std::ptrdiff_t(std::min(maxCount,dirty_.size()))};
    }
    // ACK only after the exact snapshot was successfully accepted for
    // regeneration. Stale completions may never clear newer dirty edits.
    bool acknowledge(CaveDirtyChunk item);
    size_t size()const{return dirty_.size();}
    void clear(){dirty_.clear();}
private:
    size_t limit_;
    uint64_t serial_=0;
    std::vector<CaveDirtyChunk> dirty_; // in the order of KeyLess
};
} // namespace nemi::terraweave::caverns
