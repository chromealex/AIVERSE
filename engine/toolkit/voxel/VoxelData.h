#pragma once
// voxel-world JSON: {"blocks":[{"name":"stone","breakTicks":30,"drop":"cobblestone","texture":1}, ...]}
// Air is id 0 and implicit. Ids follow list order (1, 2, ...); keep the order stable for saves.
// Keys: name, solid (true), replaceable (false), shape cube|cross|fluid|none, layer opaque|cutout|translucent|none,
// opacity 0..15 (15; 0 for non-opaque layers), emission 0..15, breakTicks, unbreakable, drop (name), dropsSelf,
// dropCount, texture (all faces) | textures [6] | {"side","top","bottom"}, fluid 1..15, fluidSpread 0..7,
// fluidTicks, infiniteSource, falls, growInto (name), growChance 0..4096 (per 4096 random ticks),
// color "#rrggbb" | {"side","top","bottom"} (untextured view colour per face), alpha 0..255 (view opacity).
// Errors: JsonError("blocks[2].opacity: 0..15").
#include "engine/toolkit/voxel/VoxelTypes.h"
#include "engine/data/fledge/RuleRows.h"
namespace nemi::lib::systems {
inline BlockRegistry readBlockRegistry(const Json& root){
    fledge::RuleRows in(root,fledge::RuleFile::Blocks);BlockRegistry out;
    in.each([&]{
        BlockDef d;in(d.name,d.shape,d.layer,d.solid,d.replaceable,d.opacity,d.emission,d.breakTicks,d.unbreakable,d.dropsSelf,d.dropCount);
        if(in.next())in(d.fluid,d.fluidSpread,d.fluidTicks,d.infiniteSource,d.solid);
        in(d.falls,d.growChance);for(auto& t:d.textures)in(t);for(auto& c:d.colors)in(c);in(d.alpha);
        d.id=static_cast<BlockId>(out.defs.size());out.defs.push_back(std::move(d));
    });
    in.each([&]{auto& d=out.defs[size_t(in.next())];in(d.drop);});
    in.each([&]{auto& d=out.defs[size_t(in.next())];in(d.growInto);});
    if(auto e=validateRegistry(out))throw JsonError(*e);
    return out;
}
}
