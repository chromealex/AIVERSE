#pragma once
// Shared pieces of the action bot adapters (action-bots): difficulty knobs, the owner-supplied perception
// record, target selection and deterministic aim error. Bots never write simulation state: every policy
// returns the same input struct a player controller produces, and the authoritative owner validates and
// applies it through its ordinary command path. Fixed math, integer ticks, RNG only through the passed-in
// engine Random (sim.rng() or an RNG the owner saves with the simulation). The rules are in engine/fledge/duels.fdg.
#include "engine/mechanics/Melee.h"
#include "engine/mechanics/fledge/Duels.h"
#include "engine/core/FixedMath.h"
#include "engine/core/Random.h"
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>
namespace nemi::lib::bots {
inline constexpr Real kBotCoordLimit=Real::fromInt(100000);
inline constexpr Real kBotSizeLimit=Real::fromInt(1000);
inline constexpr std::size_t kBotMaxTargets=1024;

// ---- Difficulty: perception delay, re-plan cadence, aim error and telegraph misreads. Difficulty never
// changes damage, health, cooldowns or fire rate; it only changes which inputs the bot produces and when.
struct BotDifficulty {
    uint32_t reactionTicks=8;                 // ticks from first perceiving a target/telegraph to acting on it
    uint32_t decisionTicks=4;                 // movement/cover/aim-error re-plan interval (>=1)
    Real aimError=Real::fromRatio(1,200);   // max |yaw| and |pitch| aim error in turns, re-sampled each decision
    int64_t misreadMilli=0;                   // chance 0..1000 to ignore an opponent's telegraphed attack
};
inline bool valid(const BotDifficulty& d){return fledge::soundSkill(d.reactionTicks,d.decisionTicks,d.misreadMilli,d.aimError);}
// 0 easy, 1 normal, 2 hard. Projects may author their own values instead (actionBots settings section).
inline std::optional<BotDifficulty> difficultyPreset(int level){
    switch(level){
    case 0:return BotDifficulty{20,8,Real::fromRatio(1,40),600};
    case 1:return BotDifficulty{5,4,Real::fromRatio(1,200),150};
    case 2:return BotDifficulty{2,2,Real::fromRatio(1,2000),0};
    default:return std::nullopt;
    }
}

// ---- Perception. The owner fills these from visibility-authorized senses (LOS/FOV/hearing), never from
// omniscient state: an invisible target must be omitted or marked visible=false.
// A telegraphed melee attack as an observer sees it (animation phase); attack 0 = not attacking.
struct MeleeThreat {int64_t attack=0;uint32_t started=0,windup=0,active=0;Real reach{};bool unblockable=false;};
struct PerceivedTarget {
    int64_t id=0,team=0;            // stable positive id; team 0 = unaffiliated (always hostile)
    Vec3 position{},velocity{};     // metres, metres/second (velocity drives shooter lead)
    Real yaw{};                    // facing in turns (0 faces +Z)
    bool visible=true;              // false: remembered but not currently seen (never shot at, never locked)
    bool guarding=false;            // guard visibly raised
    bool vulnerable=false;          // visibly recovering/staggered: a punish window
    int64_t healthMilli=1000;       // visible health fraction 0..1000 (owner-defined estimate)
    MeleeThreat threat{};
};
inline bool botBounded(Vec3 p,Real m){return p.x>= -m&&p.x<=m&&p.y>= -m&&p.y<=m&&p.z>= -m&&p.z<=m;}
// The rules read these structs as they lie, in words of 64 bits.
static_assert(sizeof(Real)==8&&sizeof(PerceivedTarget)==128&&offsetof(PerceivedTarget,position)==16&&offsetof(PerceivedTarget,velocity)==40&&offsetof(PerceivedTarget,yaw)==64&&offsetof(PerceivedTarget,visible)==72
    &&offsetof(PerceivedTarget,guarding)==73&&offsetof(PerceivedTarget,vulnerable)==74&&offsetof(PerceivedTarget,healthMilli)==80&&offsetof(PerceivedTarget,threat)==88);
static_assert(sizeof(MeleeThreat)==40&&offsetof(MeleeThreat,started)==8&&offsetof(MeleeThreat,windup)==12&&offsetof(MeleeThreat,active)==16&&offsetof(MeleeThreat,reach)==24&&offsetof(MeleeThreat,unblockable)==32);
namespace duelDetail {
inline std::span<const int64_t> words(std::span<const PerceivedTarget> seen){return {reinterpret_cast<const int64_t*>(seen.data()),16*seen.size()};}
}
inline bool valid(const MeleeThreat& t){return fledge::soundSeenBlow<Real>(fledge::inPlace<const int64_t,5>(t));}
inline bool valid(const PerceivedTarget& t){return fledge::soundOneSeen<Real>(duelDetail::words({&t,1}));}
inline bool validTargets(std::span<const PerceivedTarget> targets){return fledge::soundSeen<Real>(duelDetail::words(targets));}
// The threat a perceived attacker shows this tick: only windup/active phases are telegraphed.
inline MeleeThreat meleeThreat(const mechanics::AttackSet& defs,const mechanics::MeleeState& s,uint32_t tick,Real reach,bool unblockable=false){
    auto phase=mechanics::attackPhase(defs,s,tick);
    if(phase!=mechanics::AttackPhase::Windup&&phase!=mechanics::AttackPhase::Active)return {};
    const auto& d=defs.at(s.attack);return {s.attack,s.started,d.windup,d.active,reach,unblockable};
}

// ---- Geometry helpers (yaw convention of mechanics/CombatActions.h: yaw 0 faces +Z, +X is right).
inline Real wrapBotTurns(Real t){int64_t r=q16(t)%kQ16One;if(r>kQ16One/2)r-=kQ16One;else if(r<= -kQ16One/2)r+=kQ16One;return fromQ16(r);}
inline Vec2 planarUnit(Vec2 v){auto l=v.length();if(l <= Real{})return {};return {v.x/l,v.y/l};}
inline Vec2 rightOf(Vec2 forward){return {forward.y,-forward.x};}
inline Real yawToward(Vec3 from,Vec3 to,Real fallback){auto d=to-from;if(d.x == Real{}&&d.z == Real{})return fallback;return fxAtan2Turns(d.x,d.z);}
inline Real pitchToward(Vec3 from,Vec3 to){auto d=to-from;return fxAtan2Turns(d.y,Vec2{d.x,d.z}.length());}
inline Vec2 yawForward(Real yaw){return {fxSinTurns(yaw),fxCosTurns(yaw)};}
// Hostile visible target: keep `prefer` while it is visible and hostile, else the nearest (distance, id).
// The bot itself (selfId) and same nonzero team members are skipped.
inline const PerceivedTarget* pickTarget(Vec3 from,int64_t selfId,int64_t team,std::span<const PerceivedTarget> seen,int64_t prefer){
    const auto at=fledge::duelTarget<Real>(fledge::inPlace<const Real,3>(from),selfId,team,duelDetail::words(seen),prefer);
    return at<0?nullptr:&seen[std::size_t(at)/16];
}
}
