#pragma once
// voxel-gen: deterministic chunk generator for infinite block worlds. Integer value noise (16.16) with fractal
// octaves for the height field, biome temperature, 3D caves; ores as random-walk veins; trees and plants on the
// surface. Every chunk is generated on its own from (seed, chunk position): features that cross chunk borders
// (trees, ore veins) are produced by every chunk that overlaps them from the same per-origin random stream, so
// any generation order gives identical chunks on every platform. Only engine Random (PCG32) and integers.
#include "engine/toolkit/voxel/VoxelTypes.h"
namespace nemi::lib::systems {
// Value noise in [0, 65536) at integer coordinates with a cell size of `scale` blocks.
inline std::int64_t voxelNoise3(std::uint64_t seed,std::int64_t x,std::int64_t y,std::int64_t z,std::int64_t scale,std::uint64_t salt){
    return fledge::voxelNoise(static_cast<std::int64_t>(seed),x,y,z,scale,static_cast<std::int64_t>(salt));}
inline std::int64_t voxelNoise2(std::uint64_t seed,std::int64_t x,std::int64_t z,std::int64_t scale,std::uint64_t salt){return voxelNoise3(seed,x,0,z,scale,salt);}
struct VoxelOre{BlockId block=kAir,replaces=kAir;std::int32_t minY=0,maxY=64;std::uint32_t veinsPerChunk=8,veinSize=8;};
struct VoxelBiome{std::string name;std::uint32_t upTo=1000;BlockId surface=kAir,filler=kAir,shore=kAir;std::uint32_t fillerDepth=3;
    std::uint32_t treesPerChunk=0;BlockId log=kAir,leaves=kAir;std::uint32_t plantsPerChunk=0;BlockId plant=kAir;std::int32_t heightOffset=0;};
struct VoxelGenConfig{
    std::uint64_t seed=1;std::int32_t seaLevel=62,baseHeight=64,heightAmplitude=24,heightScale=128,bedrockY=-64;std::uint32_t octaves=5;
    BlockId stone=kAir,water=kAir,bedrock=kAir;
    bool caves=true;std::int32_t caveScale=24,caveMinY=-60,caveMaxY=120;std::uint32_t caveThreshold=40000; // of 65536
    std::int32_t biomeScale=512;std::vector<VoxelBiome> biomes;std::vector<VoxelOre> ores;
    std::uint32_t treeMinHeight=4,treeMaxHeight=6;
};
// The settings as voxel_maker.fdg reads them.
inline fledge::VoxelPlan voxelPlan(const VoxelGenConfig& c){
    fledge::VoxelPlan p;
    p.settings={static_cast<std::int64_t>(c.seed),c.seaLevel,c.baseHeight,c.heightAmplitude,c.heightScale,c.bedrockY,c.octaves,c.stone,c.water,c.bedrock,c.caves,c.caveScale,c.caveMinY,c.caveMaxY,c.caveThreshold,c.biomeScale,c.treeMinHeight,c.treeMaxHeight};
    for(const auto& b:c.biomes)p.lands.insert(p.lands.end(),{b.upTo,b.surface,b.filler,b.shore,b.fillerDepth,b.treesPerChunk,b.log,b.leaves,b.plantsPerChunk,b.plant,b.heightOffset});
    for(const auto& o:c.ores)p.ores.insert(p.ores.end(),{o.block,o.replaces,o.minY,o.maxY,o.veinsPerChunk,o.veinSize});
    return p;
}
inline std::optional<std::string> validateGen(const VoxelGenConfig& c,const BlockRegistry& r){
    auto wrong=fledge::voxelPlanWrong(voxelPlan(c),r.defs.size());if(wrong.empty())return {};return wrong;}
class VoxelGenerator{
public:
    VoxelGenerator(VoxelGenConfig config):c_(std::move(config)),plan_(voxelPlan(c_)){}
    const VoxelGenConfig& config()const{return c_;}
    const VoxelBiome& biomeAt(std::int64_t x,std::int64_t z)const{return c_.biomes[fledge::voxelLand(plan_,x,z)];}
    // Surface height (the top solid block) of a column.
    std::int32_t heightAt(std::int64_t x,std::int64_t z)const{return fledge::voxelHeight(plan_,x,z);}
    bool caveAt(std::int64_t x,std::int64_t y,std::int64_t z,std::int32_t surface)const{return fledge::voxelCave(plan_,x,y,z,surface);}
    VoxelChunk generate(ChunkPos cp)const{VoxelChunk out;fledge::makeVoxels(plan_,{cp.x,cp.y,cp.z},out.blocks);out.nonAir=countNonAir(out);return out;}
private:
    VoxelGenConfig c_;
    fledge::VoxelPlan plan_;
};
}
