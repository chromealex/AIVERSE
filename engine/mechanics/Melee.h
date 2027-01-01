#pragma once
#include "engine/mechanics/Namespace.h"
#include "engine/fledge/Combat.h"
#include "engine/fledge/InPlace.h"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <vector>
namespace nemi::lib::mechanics {
enum class AttackPhase {Idle,Windup,Active,Recovery};
struct AttackDef {int64_t id=0;uint32_t windup=6,active=4,recovery=12,cancelFrom=10,bufferTicks=8;std::vector<int64_t> combos{};};
using AttackSet=std::map<int64_t,AttackDef>;
struct MeleeState {int64_t attack=0,queued=0;uint32_t started=0,queuedAt=0,lastTick=0;bool initialized=false;std::vector<int64_t> hitTargets;bool operator==(const MeleeState&)const=default;};
namespace detail {
// The rows are used again by the next call of the thread.
inline const fledge::BlowRows& blowRows(const AttackSet& defs,fledge::BlowRows& r){
    r.resize(1+8*defs.size());r[0]=int64_t(defs.size());std::size_t at=1;
    for(const auto& [id,d]:defs){
        const auto from=int64_t(r.size());r.insert(r.end(),d.combos.begin(),d.combos.end());
        const std::array<int64_t,8> row{d.id==id?id:0,d.windup,d.active,d.recovery,d.cancelFrom,d.bufferTicks,from,int64_t(r.size())};
        std::copy(row.begin(),row.end(),r.begin()+std::ptrdiff_t(at));at+=row.size();
    }
    return r;
}
inline const fledge::BlowRows& blowRows(const AttackSet& defs){static thread_local fledge::BlowRows rows;return blowRows(defs,rows);}
}
inline bool valid(const AttackSet& defs){return fledge::soundBlows(detail::blowRows(defs));}
inline AttackPhase attackPhase(const AttackSet& defs,const MeleeState& s,uint32_t tick){
    auto it=defs.find(s.attack);if(it==defs.end()||tick<s.started)return AttackPhase::Idle;const auto& d=it->second;auto age=tick-s.started;
    if(age<d.windup)return AttackPhase::Windup;
    if(age<d.windup+d.active)return AttackPhase::Active;
    if(age<d.windup+d.active+d.recovery)return AttackPhase::Recovery;
    return AttackPhase::Idle;
}
// Authorization includes stamina/cooldown/ownership; this helper owns only custom animation/combo timing.
template<class Authorize>
bool stepMelee(const AttackSet& defs,MeleeState& state,uint32_t tick,int64_t requested,Authorize authorize){
    static thread_local fledge::BlowRows given,sound;const auto& blows=detail::blowRows(defs,given);
    int64_t who=0;bool known=blows==sound; // most often they are those of the call before
    auto run=[&](int32_t asked){
        return fledge::strike(blows,known,fledge::inPlace<int64_t,2>(state.attack),fledge::inPlace<uint32_t,3>(state.started),fledge::inPlace<uint8_t,1>(state.initialized),tick,requested,asked,who);
    };
    if(!known&&fledge::soundBlows(blows)){sound=blows;known=true;}
    if(!known)return false;
    auto done=run(0);
    if(done==fledge::kCombatAsks){const bool allowed=authorize(who);done=run(allowed?1:2);}
    if(done<0)return false;
    if(done>0)state.hitTargets.clear();
    return true;
}
inline bool recordMeleeHit(const AttackSet& defs,MeleeState& s,uint32_t tick,int64_t target){
    if(target<=0||attackPhase(defs,s,tick)!=AttackPhase::Active||s.hitTargets.size()>=4096)return false;
    const auto at=fledge::risingSlot(s.hitTargets,target);if(at<0)return false;
    s.hitTargets.insert(s.hitTargets.begin()+at,target);return true;
}
enum class MeleeContact {Hit,Blocked,Parried,Evaded};
inline MeleeContact resolveMeleeContact(bool invulnerable,bool parryWindow,bool blocking,bool insideGuard){
    if(invulnerable)return MeleeContact::Evaded;
    if(insideGuard&&parryWindow)return MeleeContact::Parried;
    if(insideGuard&&blocking)return MeleeContact::Blocked;
    return MeleeContact::Hit;
}
}
