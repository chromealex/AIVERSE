#pragma once
// voxel-world save record (kind 120) in NativeState arrays. Saved: bounds, editSeq, the list of resident chunks
// and every edited chunk (resident or parked) as canonical chunk bytes. Not saved: light, meshes, dirty sets
// and pending edits (derived or transient). After loadVoxelWorld the world is empty with everything parked:
// the host must make the same chunks resident again (unpark edited ones, regenerate the rest) before the next
// tick; then hash() equals the saved world's hash.
#include "engine/toolkit/voxel/VoxelWorld.h"
#include "engine/sim/NativeState.h"
#include <optional>
namespace nemi::lib::systems {
inline constexpr std::int64_t kVoxelWorldRecord=120;
inline bool storeVoxelWorld(game::NativeState& state,const std::string& key,const VoxelWorld& w){
    if(key.empty())return false;
    auto saved=w.parkedChunks();for(auto c:w.edited)if(auto* chunk=w.chunk(c))saved[c]=encodeChunk(*chunk);
    std::vector<std::int32_t> here,places,ends;std::vector<std::uint8_t> all;
    for(const auto& [c,chunk]:w.chunks())here.insert(here.end(),{c.x,c.y,c.z});
    for(const auto& [c,bytes]:saved){places.insert(places.end(),{c.x,c.y,c.z});all.insert(all.end(),bytes.begin(),bytes.end());ends.push_back(static_cast<std::int32_t>(all.size()));}
    state.arrays[key]=fledge::packVoxelWorld({w.bounds().minChunkY,w.bounds().maxChunkY,w.bounds().horizontalChunks,static_cast<std::int64_t>(w.editSeq)},here,places,ends,all);return true;
}
struct VoxelWorldSave{VoxelWorld world;std::vector<ChunkPos> resident;};
inline std::optional<VoxelWorldSave> loadVoxelWorld(const game::NativeState& state,const std::string& key,const BlockRegistry& r,std::size_t maxChunks=1<<20){
    auto it=state.arrays.find(key);if(it==state.arrays.end())return {};const auto& d=it->second;
    const auto found=fledge::unpackVoxelWorld(d,r.defs.size(),maxChunks);if(!found)return {};
    VoxelBounds b;b.minChunkY=static_cast<std::int32_t>(d[2]);b.maxChunkY=static_cast<std::int32_t>(d[3]);b.horizontalChunks=static_cast<std::int32_t>(d[4]);
    VoxelWorldSave out{VoxelWorld(b),{}};out.world.editSeq=static_cast<std::uint64_t>(d[5]);
    const auto* n=found->data()+1;const auto* end=found->data()+found->size();
    for(auto k=found->front();k>0;--k,n+=3)out.resident.push_back({n[0],n[1],n[2]});
    std::map<ChunkPos,std::vector<std::uint8_t>> parked;
    for(;n!=end;n+=5){auto [at,fresh]=parked.try_emplace({n[0],n[1],n[2]});if(!fresh)return {};fledge::voxelBytes(d,n[3],n[4],at->second);}
    out.world.restoreParked(std::move(parked));return out;
}
}
