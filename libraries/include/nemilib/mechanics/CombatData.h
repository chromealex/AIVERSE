#pragma once
#include "engine/mechanics/Namespace.h"
// JSON hitbox definitions: {"attacks":[{"attack":1,"hitboxes":[{"id":1,"from":2,"to":4,"shape":"capsule",
//   "a":[0,1000,500],"b":[0,1000,1500],"radiusMilli":300}]}]}. Coordinates are attacker-local milli-metres
// (+Z forward, +X right, +Y up); "half" (box half extents) and "yawMilli" (turns) are optional; frames are attack ages.
#include "engine/mechanics/CombatActions.h"
#include "engine/data/fledge/RuleRows.h"
namespace nemi::lib::mechanics {
inline HitboxSet readHitboxes(const Json& j,const AttackSet& defs){
    if(!valid(defs))throw JsonError("hitboxes: attack definitions are invalid");
    std::vector<int64_t> known;for(const auto& [id,d]:defs)known.insert(known.end(),{id,d.windup,d.active});
    fledge::RuleRows in(j,fledge::RuleFile::Hitboxes,{},known);HitboxSet out;
    in.each([&]{
        in.list(out[in.next()],[&](HitboxDef& h){
            auto& s=h.shape;in(h.id,h.from,h.to,s.kind);in.milli(s.a);s.b=s.a;in.milli(s.b,s.half,s.radius,s.yaw);
        });
    });
    if(!valid(defs,out))throw JsonError("hitboxes: invalid hitbox set");
    return out;
}
}
