#pragma once
// voxel-light: sky and block light (0..15 each) in VoxelChunk::light, by breadth-first flood fill.
// Sky light enters at full strength from the top of the world (or from the top of the highest resident chunk of a
// column when the chunk above is not resident: stream whole columns), falls straight down through opacity-0 blocks
// without loss and spreads sideways losing max(1, opacity) per block. Block light starts at emission and loses the
// same. Updates are incremental (removal pass + refill), bounded by the 15-block reach of light.
// Light is derived state: deterministic (fixed neighbour order, FIFO queues), never hashed or saved; recompute it
// after loading. Changing light marks the meshes that sample it dirty (VoxelWorld::renderDirty).
#include "engine/toolkit/voxel/VoxelWorld.h"
#include <algorithm>
#include <cstddef>
namespace nemi::lib::systems {
struct VoxelLightStats{std::size_t visited=0;};
namespace voxel_light_detail{
struct Lamps{
    VoxelWorld& w;std::vector<std::uint8_t> opacity,emission;
    Lamps(VoxelWorld& world,const BlockRegistry& r):w(world){opacity.reserve(r.defs.size());emission.reserve(r.defs.size());for(const auto& d:r.defs){opacity.push_back(d.opacity);emission.push_back(d.emission);}}
    static void* find(void* self,std::int32_t x,std::int32_t y,std::int32_t z){return static_cast<Lamps*>(self)->w.chunk(ChunkPos{x,y,z});}
    static bool tell(void* self,std::int32_t x,std::int32_t y,std::int32_t z){auto& w=static_cast<Lamps*>(self)->w;const ChunkPos c{x,y,z};if(!w.loaded(c))return false;w.renderDirty.insert(c);return true;}
    fledge::VoxelLighting how(){return {opacity,emission,w.bounds().maxChunkY,this,find,tell};}
};
static_assert(offsetof(VoxelChunk,blocks)==0&&offsetof(VoxelChunk,light)==12288); // voxel_light.fdg reads a chunk where it lies
}
// Computes light for a newly resident chunk (and spills into resident neighbours). Call for every chunk in
// VoxelWorld::lightDirty after inserting it; the call removes it from that set.
inline VoxelLightStats lightChunk(VoxelWorld& w,const BlockRegistry& r,ChunkPos c){
    if(!w.loaded(c))return {};
    w.lightDirty.erase(c);voxel_light_detail::Lamps lamps(w,r);return {fledge::lightVoxelPiece(lamps.how(),c.x,c.y,c.z)};}
// Updates light after VoxelWorld::set changed `p` from `oldBlock` (call once per changed block).
inline VoxelLightStats relightBlock(VoxelWorld& w,const BlockRegistry& r,BlockPos p,BlockId oldBlock){
    (void)oldBlock;if(!w.block(p))return {};
    voxel_light_detail::Lamps lamps(w,r);return {fledge::lightVoxelChange(lamps.how(),p.x,p.y,p.z)};}
// Lights every chunk waiting in VoxelWorld::lightDirty (in map order); bounded by maxChunks per call.
inline std::size_t lightPending(VoxelWorld& w,const BlockRegistry& r,std::size_t maxChunks=64){
    std::size_t n=0;while(!w.lightDirty.empty()&&n<maxChunks){lightChunk(w,r,*w.lightDirty.begin());++n;}return n;}
// Light level used by spawning and plants: max(sky - skyDarkening, block).
inline std::uint8_t voxelLightLevel(const VoxelWorld& w,BlockPos p,std::uint8_t skyDarkening=0){
    auto l=w.light(p);int sky=skyLight(l)-skyDarkening;int b=blockLight(l);return static_cast<std::uint8_t>(std::max({0,sky,b}));}
}
