#pragma once
#include "engine/mechanics/Namespace.h"
// JSON definitions for sports-rules (example: examples/libraries/mechanics/vehicles-sports/sports.json).
// Top level: "field" (milli-metres, boundary lines|walls|faceoff, faceoffSpotsMilli) and "formations" (id, slots
// with role keeper|defender|midfielder|forward, baseMilli/attackMilli/defendMilli as [x,y] milli fractions of the
// half field in the attacking frame, ballPullMilli). Scalar rules come from the generated `sports` settings
// section (SportsConfigured.h). Errors: JsonError("sports.<path>: ...").
#include "Sports.h"
#include <map>
#include "engine/data/fledge/RuleRows.h"
namespace nemi::lib::mechanics {
struct SportsDefinitions{SportsField field;std::map<int64_t,SportsFormation> formations;};
inline SportsDefinitions readSportsDefinitions(const Json& root){
    fledge::RuleRows in(root,fledge::RuleFile::Sports);SportsDefinitions out;
    if(in.next()){
        auto& f=out.field;in.milli(f.halfLength,f.halfWidth,f.goalHalfWidth,f.penaltyDepth,f.penaltyHalfWidth,f.penaltySpot,f.goalKickDepth);
        in(f.boundary);in.list(f.faceoffSpots,[&](Vec2& p){in.milli(p);});
        if(!valid(f))throw JsonError("sports.field: invalid field");
    }
    in.each([&]{
        SportsFormation f;in(f.id);in.list(f.slots,[&](SportsSlot& s){in(s.id,s.role);in.milli(s.base,s.attack,s.defend,s.ballPull);});out.formations[f.id]=std::move(f);
    });
    return out;
}
}
