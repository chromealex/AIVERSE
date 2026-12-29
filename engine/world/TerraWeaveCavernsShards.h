#pragma once
// Stage 12: deterministic independently reloadable GeometryScene shards.
// Pure planning only. Each shard owns a bounded group of cave mesh sources.
// The host stages a replacement shard and retires its old GeometryScene with
// real GPU completion proof; other shards are never rebuilt for that edit.
#include "engine/world/TerraWeaveCavernsStreaming.h"
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <stdexcept>
#include <vector>
namespace nemi::terraweave::caverns {
struct CaveShardKey {
    int64_t x=0,y=0,z=0;
    constexpr bool operator==(const CaveShardKey&)const=default;
};
struct CaveShardLess {
    bool operator()(CaveShardKey a,CaveShardKey b)const {
        if(a.x!=b.x)return a.x<b.x;
        if(a.y!=b.y)return a.y<b.y;
        return a.z<b.z;
    }
};
struct CaveShardConfig {
    uint32_t chunksPerAxis=2; // 2^3 cells, upper bound 4^3
    uint32_t maxPending=128;
};
inline void validateCaveShardConfig(CaveShardConfig c){
    if(!c.chunksPerAxis||c.chunksPerAxis>4||!c.maxPending||c.maxPending>4096)
        throw std::invalid_argument("Caverns shard settings");
}
inline CaveShardKey caveShardFor(ChunkKey3 k,CaveShardConfig c){
    validateCaveShardConfig(c);
    const int64_t span=c.chunksPerAxis;
    return {floorDiv(k.x,span),floorDiv(k.y,span),floorDiv(k.z,span)};
}
struct CaveShardBuild {
    CaveShardKey shard{};
    uint64_t generation=0;
    std::vector<ChunkKey3> keys;
    // An empty keys list means retire the old GeometryScene shard.
};
class CaveShardRegistry {
public:
    explicit CaveShardRegistry(CaveShardConfig config={}):config_(config){
        validateCaveShardConfig(config_);
    }
    // Mutations are owner-thread operations. A replacement for one chunk
    // invalidates only that shard, never adjacent shard scene assets.
    void upsert(ChunkKey3 key,uint64_t sourceRevision);
    void erase(ChunkKey3 key);
    // At most maxCount rebuild operations per pump; issue newest generation
    // only once until an ACK, so a busy caller cannot duplicate GPU uploads.
    std::vector<CaveShardBuild> pump(uint32_t maxCount=4);
    // Call only after the new GeometryScene has been staged AND published;
    // a failed stage must be retried by fail(), never acknowledged as ready.
    bool acknowledge(const CaveShardBuild& req){return answer(req,true);}
    bool fail(const CaveShardBuild& req){return answer(req,false);}
    size_t shardCount()const{return groups_.size();}
    size_t dirtyShards()const;
private:
    struct Group{
        CaveShardKey key{};
        uint64_t generation=0,publishedGeneration=0;
        int32_t state=0; // 1: it is old, 2: it is made
    };
    friend struct CaveShardCalls;
    bool answer(const CaveShardBuild& req,bool done);
    std::vector<ChunkKey3> chunksOf(CaveShardKey shard)const;
    void invalidate(CaveShardKey shard);
    CaveShardConfig config_{};
    uint64_t next_=0;
    std::map<ChunkKey3,uint64_t,KeyLess> chunks_;
    std::vector<Group> groups_; // in the order of CaveShardLess
};
} // namespace nemi::terraweave::caverns
