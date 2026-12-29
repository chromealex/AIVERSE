#pragma once
#include "engine/mechanics/Namespace.h"
// JSON definitions for stealth-senses: {"disguises":[{"id":1,"factions":[2],"zones":[10],"blownBy":[1],
//   "scaleMilli":200,"trespassScaleMilli":1000}],"hidingSpots":[{"id":5,"position":[0,0,4000],"capacity":1}]}.
// Positions are milli-metres; lists are positive IDs (sorted on load, duplicates rejected). Errors are
// JsonError("senses.<path>: ...").
#include "engine/mechanics/Senses.h"
#include "engine/data/fledge/RuleRows.h"
namespace nemi::lib::mechanics {
inline SenseDefinitions readSenseDefinitions(const Json& j){
    fledge::RuleRows in(j,fledge::RuleFile::Senses);SenseDefinitions out;
    in.each([&]{DisguiseDef d;in(d.id,d.factions,d.zones,d.blownBy,d.scaleMilli,d.trespassScaleMilli);out.disguises.emplace(d.id,std::move(d));});
    in.each([&]{HidingSpot h;in(h.id);in.milli(h.position);in(h.capacity);out.spots.emplace(h.id,h);});
    if(!valid(out))throw JsonError("senses: invalid definitions");
    return out;
}
}
