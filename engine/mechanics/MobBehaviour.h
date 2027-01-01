#pragma once
#include "engine/mechanics/Namespace.h"
// Mob behaviour states (boss-encounters): wander (random legs in a ring around an anchor with delays, a
// walkability callback such as a grid raycast), hunt (committed target > priority target such as the
// personal boss's hero > keep the current one within loseRange > nearest within aggroRange), flee at low HP,
// leash return home, and swarm pressure (crowd separation + look-ahead side-stepping,
// in fixed point). Output is a desired XZ direction (length <= 1) and a goal point: feed it to
// the owner's steering, flow field (unit move orders) or navmesh; this never moves bodies itself.
#include "engine/mechanics/Telegraphs.h"
#include "engine/core/Random.h"
#include "engine/fledge/Encounters.h"
#include "engine/fledge/InPlace.h"
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <type_traits>
namespace nemi::lib::mechanics {
inline constexpr std::size_t kMobMaxCandidates=4096,kMobMaxNeighbours=256;
enum class MobMode:uint8_t {Idle,Wander,Hunt,Flee,Return};
struct MobBehaviourConfig {
    Real aggroRange=12_fx,loseRange=16_fx,stopDistance=Real::fromRatio(3,2),switchMargin=1_fx;
    Real wanderMin=2_fx,wanderMax=6_fx,arriveRadius=Real::fromRatio(1,2),leashRadius{};   // leash 0: off
    uint32_t wanderDelay=20,wanderLegTicks=100,wanderAttempts=10;
    int64_t fleeBelowMilli=0,fleeRecoverMilli=0;Real fleeRange=8_fx;uint32_t fleeTicks=60;   // fleeBelowMilli 0: never flees
    bool wander=true;
    // Swarm: spacing = (r1 + r2) * spacingMilli; side-step look-ahead in metres; correction <= desired * correctionMilli.
    int64_t spacingMilli=1100,correctionMilli=750;Real lookAhead=1_fx;uint32_t maxNeighbours=8;
};
namespace mobDetail {
// The rules as mobs.fdg takes them.
struct Rules {
    std::array<int64_t,10> words;fledge::Room<Real,10> numbers;
    explicit Rules(const MobBehaviourConfig& c):words{c.wanderDelay,c.wanderLegTicks,c.wanderAttempts,c.fleeBelowMilli,c.fleeRecoverMilli,c.fleeTicks,c.wander,c.spacingMilli,c.correctionMilli,c.maxNeighbours}{
        const Real* from[]{&c.aggroRange,&c.loseRange,&c.stopDistance,&c.switchMargin,&c.wanderMin,&c.wanderMax,&c.arriveRadius,&c.leashRadius,&c.fleeRange,&c.lookAhead};
        for(std::size_t i=0;i<10;++i)numbers[i]=*from[i];
    }
    operator fledge::MobRules<Real>()const{return {words,std::span<const Real,10>(numbers.data(),10)};}
};
}
inline bool valid(const MobBehaviourConfig& c){return fledge::soundMobs<Real>(mobDetail::Rules(c));}
// committed: target of an attack in progress (kept while it lives); priority: a target this mob prefers (personal
// boss -> its participant's hero); movementLocked: attack pose / stun (direction zero, target kept).
struct MobSelf {int64_t id=0;Vec2 position{},home{},anchor{};Real radius=Real::fromRatio(1,2);int64_t hpMilli=1000,committed=0,priority=0;bool movementLocked=false;};
struct MobCandidate {int64_t id=0;Vec2 position{};bool hostile=true,targetable=true;};   // visibility-authorized only
struct MobNeighbour {int64_t id=0;Vec2 position{};Real radius=Real::fromRatio(1,2);};
struct MobState {MobMode mode=MobMode::Idle;int64_t target=0;Vec2 goal{},legFrom{};uint32_t until=0,lastTick=0;bool initialized=false;};
struct MobDecision {MobMode mode=MobMode::Idle;int64_t target=0;Vec2 desired{},goal{},correction{};bool approach=false,switched=false;};
// Fledge reads these in place.
static_assert(sizeof(MobCandidate)==32&&offsetof(MobCandidate,position)==8&&offsetof(MobCandidate,hostile)==24&&offsetof(MobCandidate,targetable)==25);
static_assert(sizeof(MobNeighbour)==32&&offsetof(MobNeighbour,position)==8&&offsetof(MobNeighbour,radius)==24);
static_assert(offsetof(MobSelf,home)-offsetof(MobSelf,position)==2*sizeof(Real)&&offsetof(MobSelf,anchor)-offsetof(MobSelf,position)==4*sizeof(Real)
    &&offsetof(MobSelf,radius)-offsetof(MobSelf,position)==6*sizeof(Real)&&offsetof(MobState,legFrom)-offsetof(MobState,goal)==2*sizeof(Real));
// Crowd correction for a desired direction : neighbours nearest first (ties by id),
// at most maxNeighbours; coincident pairs split by id without RNG. Returns the correction to add.
inline Vec2 swarmCorrection(const MobBehaviourConfig& c,const MobSelf& self,Vec2 desired,std::span<const MobNeighbour> neighbours){
    Vec2 out{};fledge::keepApart<Real>(mobDetail::Rules(c),self.id,fledge::inPlace<const Real,7>(self.position),desired.x,desired.y,fledge::memoryOf(neighbours),fledge::inPlace<Real,2>(out));
    return out;
}
// Once per mob per tick. walkable(from, to) is the owner's line test (grid raycast / navmesh); wander draws
// rng.unit() twice per attempt. Invalid input or a repeated/backwards tick returns nullopt, state unchanged.
template<class Walkable>
std::optional<MobDecision> stepMob(const MobBehaviourConfig& c,MobState& state,uint32_t tick,const MobSelf& self,std::span<const MobCandidate> candidates,
    std::span<const MobNeighbour> neighbours,Random& rng,Walkable walkable){
    std::array<int64_t,5> words{int64_t(state.mode),state.target,state.until,state.lastTick,state.initialized};
    const std::array<int64_t,5> own{self.id,self.hpMilli,self.committed,self.priority,self.movementLocked};
    std::array<int64_t,2> chance{std::bit_cast<int64_t>(rng.state()),std::bit_cast<int64_t>(rng.inc())};
    struct Way {const Vec2& from;Vec2 point;std::remove_reference_t<Walkable>& walkable;} way{self.position,{},walkable};
    fledge::Room<Real,4> ways;
    const auto told=fledge::stepMob<Real>(mobDetail::Rules(c),{words,fledge::inPlace<Real,4>(state.goal),own,fledge::inPlace<const Real,7>(self.position),fledge::memoryOf(candidates),fledge::memoryOf(neighbours),chance},
        tick,fledge::inPlace<Real,2>(way.point),&way,[](void* w){auto& on=*static_cast<Way*>(w);return bool(on.walkable(on.from,Vec2(on.point)));},std::span<Real,4>(ways.data(),4));
    if(!told)return std::nullopt;
    rng.restore(std::bit_cast<uint64_t>(chance[0]),rng.inc());
    state.mode=MobMode(words[0]);state.target=words[1];state.until=uint32_t(words[2]);state.lastTick=tick;state.initialized=true;
    std::optional<MobDecision> out(std::in_place);out->mode=state.mode;out->target=state.mode==MobMode::Hunt||state.mode==MobMode::Flee?state.target:0;
    out->desired={ways[0],ways[1]};out->goal=state.goal;out->correction={ways[2],ways[3]};out->approach=told&2;out->switched=told&4;
    return out;
}
}
