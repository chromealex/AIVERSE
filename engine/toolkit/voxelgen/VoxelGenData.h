#pragma once
// voxel-gen JSON: {"voxelGen":{"seed":7,"seaLevel":62,"baseHeight":64,"heightAmplitude":24,"heightScale":128,
//   "octaves":5,"bedrockY":-64,"stone":"stone","water":"water","bedrock":"bedrock",
//   "caves":{"scale":24,"minY":-60,"maxY":120,"threshold":40000},"biomeScale":512,"tree":{"minHeight":4,"maxHeight":6},
//   "biomes":[{"name":"plains","upTo":600,"surface":"grass","filler":"dirt","shore":"sand","fillerDepth":3,
//              "trees":2,"log":"log","leaves":"leaves","plants":20,"plant":"tallgrass","heightOffset":0}, ...],
//   "ores":[{"block":"coal_ore","replaces":"stone","minY":0,"maxY":128,"veins":10,"size":10}]}}
// Block names resolve through the registry. Errors: JsonError("voxelGen.biomes[1].surface: unknown block 'x'").
#include "engine/toolkit/voxelgen/VoxelGen.h"
#include "engine/data/fledge/RuleRows.h"
namespace nemi::lib::systems {
inline VoxelGenConfig readVoxelGen(const Json& root,const BlockRegistry& r){
    fledge::RuleRows in(root,fledge::RuleFile::VoxelWorld);VoxelGenConfig c;
    auto block=[&](BlockId& to,const std::string& at,const char* key){
        if(in.skip()){to=kAir;return;}
        const auto name=in.text();const auto id=r.find(name);if(!id)throw JsonError(at+"."+key+": unknown block '"+name+"'");to=*id;};
    const std::string at="voxelGen";
    c.seed=in.next();in(c.seaLevel,c.baseHeight,c.heightAmplitude,c.heightScale,c.octaves,c.bedrockY);block(c.stone,at,"stone");block(c.water,at,"water");block(c.bedrock,at,"bedrock");
    if(const auto kind=in.next()){in(c.caves);if(kind==2)in(c.caveScale,c.caveMinY,c.caveMaxY,c.caveThreshold);}
    in(c.biomeScale);if(in.next())in(c.treeMinHeight,c.treeMaxHeight);
    in.list(c.biomes,[&](VoxelBiome& b){
        const auto p=at+".biomes["+std::to_string(&b-c.biomes.data())+"]";
        in(b.name,b.upTo);block(b.surface,p,"surface");block(b.filler,p,"filler");block(b.shore,p,"shore");in(b.fillerDepth,b.treesPerChunk);
        block(b.log,p,"log");block(b.leaves,p,"leaves");in(b.plantsPerChunk);block(b.plant,p,"plant");in(b.heightOffset);
    });
    in.list(c.ores,[&](VoxelOre& o){
        const auto p=at+".ores["+std::to_string(&o-c.ores.data())+"]";
        block(o.block,p,"block");if(in.given())block(o.replaces,p,"replaces");else{in.next();o.replaces=c.stone;}in(o.minY,o.maxY,o.veinsPerChunk,o.veinSize);
    });
    if(auto e=validateGen(c,r))throw JsonError(*e);
    return c;
}
}
