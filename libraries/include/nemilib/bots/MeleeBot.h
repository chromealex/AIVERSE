#pragma once
// Melee/action bot policy (action-bots): spacing band with approach/retreat/strafe, attack timing aware of
// attack phases, hit-confirmed combo cancels and punish windows, dodge/guard answers timed against the
// opponent's telegraphed windup, and lock-on use. The output is MeleeInput: exactly what a player controller
// feeds to stepMelee/stepDodge/stepGuard/stepLockOn and to the locomotion owner. The bot never changes
// combat, body or health state; the owner authorizes and applies the inputs like a player's.
#include "ActionBotCommon.h"
#include "engine/mechanics/CombatActions.h"
namespace nemi::lib::bots {
struct MeleeBotConfig {
    Real minRange=Real::fromRatio(6,5),maxRange=Real::fromRatio(11,5); // spacing band between body centres (metres)
    Real attackRange=2_fx;        // open a string when the target is this close
    int64_t opener=1;              // AttackSet id requested to start a string; follow-ups come from AttackDef::combos
    uint32_t strafeTicks=30;       // strafe side flips every strafeTicks inside the band (0 = hold instead)
    int64_t dodgeMilli=500;        // preference 0..1000 for a dodge over a guard when both can answer a telegraph
    int64_t openMilli=350;         // per-tick chance 0..1000 to commit to an available opening (punish windows always commit)
    bool useDodge=true,useGuard=true,useLockOn=true,useCombos=true;
    bool respectGuard=true;        // do not open into a raised guard unless the target is visibly vulnerable
    BotDifficulty difficulty{};
};
enum class MeleeMove:uint8_t {Hold,Approach,Retreat,Strafe};
// Answer chosen for the opponent's current swing. Ignore = misread (acts as if nothing happened);
// Retreat = read, but neither dodge nor guard is available (backs off).
enum class MeleeDefense:uint8_t {None,Dodge,Guard,Ignore,Retreat};
// Persisted bot memory (mechanics::save record kind 56). threatAttack/threatStarted identify the swing that was read.
struct MeleeBotState {
    int64_t target=0,threatAttack=0;uint32_t noticedAt=0,threatStarted=0,lastDecision=0,lastTick=0;
    MeleeMove move=MeleeMove::Hold;MeleeDefense defense=MeleeDefense::None;bool threatRead=false,decided=false,initialized=false;
};
// Read-only copy of the bot's own authoritative state, supplied by the owner each tick before stepping it.
struct MeleeBotSelf {int64_t id=0,team=0;mechanics::CombatPose pose{};mechanics::MeleeState melee{};mechanics::CombatActorState combat{};};
// Player-equivalent inputs: move -> locomotion wish (world X/Z, |move| <= 1), face -> desired yaw (turns),
// attack -> stepMelee request (0 none), dodge + dodgeDirection -> stepDodge request, guard -> stepGuard held,
// lock -> stepLockOn command.
struct MeleeInput {Vec2 move{};Real face{};int64_t attack=0;bool dodge=false;Vec2 dodgeDirection{};bool guard=false;mechanics::LockCommand lock{};};

namespace duelDetail {
using Blade=std::array<int64_t,fledge::kBladeWords>;using BladeNumbers=std::array<Real,fledge::kBladeNumbers>;
inline void put(Blade& w,BladeNumbers& r,const MeleeBotConfig& c){
    w[0]=c.opener;w[1]=c.strafeTicks;w[2]=c.dodgeMilli;w[3]=c.openMilli;w[4]=(c.useDodge?1:0)|(c.useGuard?2:0)|(c.useLockOn?4:0)|(c.useCombos?8:0)|(c.respectGuard?16:0);
    w[5]=c.difficulty.reactionTicks;w[6]=c.difficulty.decisionTicks;w[7]=c.difficulty.misreadMilli;r[0]=c.minRange;r[1]=c.maxRange;r[2]=c.attackRange;r[3]=c.difficulty.aimError;
}
inline std::array<int64_t,11> memory(const MeleeBotState& s){return {s.target,s.threatAttack,s.noticedAt,s.threatStarted,s.lastDecision,s.lastTick,int64_t(s.move),int64_t(s.defense),s.threatRead,s.decided,s.initialized};}
}
inline bool valid(const MeleeBotConfig& c){duelDetail::Blade w{};duelDetail::BladeNumbers r{};duelDetail::put(w,r,c);return fledge::soundBlade<Real>(w,r);}
inline bool valid(const MeleeBotState& s){return fledge::soundBladeMemory(duelDetail::memory(s));}

// Once per bot per tick, before the owner applies inputs. nullopt: invalid config/definitions/self/targets,
// a threat that starts in the future, or a repeated/backwards tick (state untouched). RNG is consumed only for
// telegraph misreads, dodge-vs-guard choices and taking openings, each with chances strictly between 0 and 1000.
inline std::optional<MeleeInput> stepMeleeBot(const MeleeBotConfig& c,const mechanics::AttackSet& attacks,const mechanics::DodgeConfig& dodge,const mechanics::GuardConfig& guard,
    MeleeBotState& state,uint32_t tick,const MeleeBotSelf& self,std::span<const PerceivedTarget> seen,Random& rng){
    static thread_local fledge::BlowRows given,sound;const auto& blows=mechanics::detail::blowRows(attacks,given);
    bool known=blows==sound;if(!known&&fledge::soundBlows(blows)){sound=blows;known=true;} // most often they are those of the call before
    duelDetail::Blade w;duelDetail::BladeNumbers r;duelDetail::put(w,r,c);
    w[8]=dodge.duration;w[9]=dodge.invulnFrom;w[10]=dodge.invulnTo;w[11]=dodge.cooldown;w[12]=guard.parryTicks;w[13]=guard.rearmTicks;r[4]=guard.halfArc;
    const auto& me=self.combat;w[14]=self.id;w[15]=self.team;w[16]=self.melee.attack;w[17]=self.melee.queued;w[18]=self.melee.started;w[19]=me.lock.target;w[20]=me.poise.stunUntil;
    w[21]=me.dodge.started;w[22]=me.dodge.readyAt;w[23]=me.dodge.dodged;const auto kept=duelDetail::memory(state);std::copy(kept.begin(),kept.end(),w.begin()+fledge::kBladeMemory);
    r[5]=self.pose.position.x;r[6]=self.pose.position.y;r[7]=self.pose.position.z;r[8]=self.pose.yaw;
    const auto does=fledge::stepBlade<Real>(w,r,blows,known,self.melee.hitTargets,duelDetail::words(seen),tick,rng);if(does<0)return std::nullopt;
    state={w[24],w[25],uint32_t(w[26]),uint32_t(w[27]),uint32_t(w[28]),uint32_t(w[29]),MeleeMove(w[30]),MeleeDefense(w[31]),w[32]!=0,w[33]!=0,w[34]!=0};
    MeleeInput out;out.move={r[9],r[10]};out.face=r[11];out.attack=w[35];out.dodge=(does&1)!=0;out.dodgeDirection={r[12],r[13]};out.guard=(does&2)!=0;out.lock.toggle=(does&4)!=0;return out;
}
}
