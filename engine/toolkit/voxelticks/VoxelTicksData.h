#pragma once
// voxel-ticks JSON: {"voxelTicks":{"randomTicksPerChunk":3,"maxUpdatesPerStep":4096,"fallTicks":2,
//   "reactions":[{"fluid":"lava","touching":"water","source":"obsidian","flowing":"cobblestone"}]}}
// "fluid" / "touching" name fluid blocks (their fluid groups are used). Errors: JsonError("voxelTicks.reactions[0]...").
#include "engine/toolkit/voxelticks/VoxelTicks.h"
#include "engine/data/fledge/RuleRows.h"
namespace nemi::lib::systems {
inline VoxelTickRules readVoxelTicks(const Json& root,const BlockRegistry& r){
    fledge::RuleRows in(root,fledge::RuleFile::VoxelSteps);VoxelTickRules out;if(!in.next())return out;
    in(out.randomTicksPerChunk,out.maxUpdatesPerStep,out.fallTicks);
    in.list(out.reactions,[&](VoxelFluidReaction& x){
        const auto at="voxelTicks.reactions["+std::to_string(&x-out.reactions.data())+"]";
        auto fluid=[&](auto& to,const char* key){const auto n=in.text();const auto id=r.find(n);if(!id||!r[*id].fluid)throw JsonError(at+"."+key+": unknown fluid block '"+n+"'");to=r[*id].fluid;};
        auto block=[&](BlockId& to,const char* key){if(in.skip()){to=kAir;return;}const auto n=in.text();const auto id=r.find(n);if(!id)throw JsonError(at+"."+key+": unknown block '"+n+"'");to=*id;};
        fluid(x.fluid,"fluid");fluid(x.touching,"touching");block(x.fromSource,"source");block(x.fromFlowing,"flowing");
        if(x.fluid==x.touching)throw JsonError(at+": a fluid cannot react with itself");
    });
    return out;
}
}
