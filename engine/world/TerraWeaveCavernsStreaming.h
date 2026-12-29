#pragma once
// TerraWeave Caverns stage-7 pure streaming planner.
// No GPU residency or jobs: caller schedules immutable CPU mesh builds and
// commits completed results at a serialized graphics/physics owner barrier.
#include "engine/world/TerraWeaveCaverns.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <map>
#include <set>
#include <vector>
#include <stdexcept>
#include <limits>
namespace nemi::terraweave::caverns {
enum class StreamAction:uint8_t { Build, Retire };
struct StreamRequest {
    StreamAction action=StreamAction::Build;
    ChunkKey3 key{};
    uint64_t generation=0; // invalidates jobs when resident intent changes
    uint32_t lod=0;        // visual-only; never alters authoritative collision
};
struct StreamSettings {
    uint32_t radiusXZ=2;
    uint32_t radiusY=1;
    uint32_t maxResident=256;
    uint32_t maxBuildsPerPump=4;
    uint32_t maxRetiresPerPump=8;
};
struct KeyLess {
    bool operator()(ChunkKey3 a,ChunkKey3 b)const {
        if(a.x!=b.x)return a.x<b.x;
        if(a.y!=b.y)return a.y<b.y;
        return a.z<b.z;
    }
};
// A chunk that is there or comes. `state`: 1 it is ready, 2 it is made, 4 it goes. engine/fledge/cave_plan.fdg has the rules.
struct CaveChunkSlot {
    ChunkKey3 key{};
    uint64_t generation=0,sourceRevision=0;
    int32_t lod=0,state=0,held=0;
};
class CaveStreamPlanner {
public:
    explicit CaveStreamPlanner(StreamSettings settings={}):config_(settings) {
        if(config_.radiusXZ>16||config_.radiusY>8||config_.maxResident==0||
           config_.maxResident>65536||config_.maxBuildsPerPump==0||
           config_.maxBuildsPerPump>1024||config_.maxRetiresPerPump==0||
           config_.maxRetiresPerPump>1024)
            throw std::invalid_argument("Caverns streaming settings");
    }
    void setCenter(ChunkKey3 center){center_=center;}
    // Every runtime revision change invalidates all old completed jobs.
    void setSourceRevision(uint64_t revision);
    void setVisualLod(uint32_t lod);
    // A completed worker result is accepted only if it still belongs to the
    // EXACT generation/LOD/revision desired by the streaming planner.
    bool accept(StreamRequest request,uint64_t revision);
    // Chunks that go, then those to make, nearest first.
    std::vector<StreamRequest> pump();
    size_t tracked()const{return items_.size();}
    uint64_t revision()const{return sourceRevision_;}
private:
    StreamSettings config_{};
    ChunkKey3 center_{};
    uint64_t sourceRevision_=0,nextGeneration_=0;
    uint32_t lod_=0;
    std::vector<CaveChunkSlot> items_; // in the order of KeyLess
};
} // namespace nemi::terraweave::caverns
