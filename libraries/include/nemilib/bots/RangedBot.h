#pragma once
// Shooter bot policy (action-bots): engagement band, aim with bounded turn rate and seeded aim error, lead via
// mechanics::solveIntercept for projectile weapons, burst control from the recoil state, reload/overheat decisions
// from the weapon feed state (mechanics/WeaponMods.h) and cover preference among owner-supplied candidates.
// The output is RangedInput: view angles, a locomotion wish and the FeedInput a player's trigger/reload keys
// produce. The owner applies them through stepFeed/stepRecoil and its own fire/command path.
#include "ActionBotCommon.h"
#include "../mechanics/Ballistics.h"
#include "../mechanics/WeaponMods.h"
namespace nemi::lib::bots {
struct RangedBotConfig {
    Real minRange=5_fx,preferredRange=15_fx,maxRange=40_fx; // retreat below min, strafe up to preferred, approach beyond; no fire past max
    Real projectileSpeed{},gravity{};          // projectile weapons lead with solveIntercept; speed 0 = hitscan (aim at the body)
    mechanics::AimConfig aim{};
    Real turnPerTick=Real::fromRatio(1,64);   // max view change per tick and axis (turns)
    Real fireTolerance=Real::fromRatio(1,200);// fire only when the view is this close to the (erroneous) solution
    Real recoilTolerance=Real::fromRatio(1,50);// hold fire while |recoil| exceeds this: bursts let recoil recover
    int64_t recoilCompensationMilli=500;        // share of the current recoil the bot pulls against
    int64_t reloadIdleMilli=500;                // with no target, top up when loaded < capacity * this / 1000
    int64_t heatStopMilli=900,heatResumeMilli=400; // stop at heat >= capacity*stop/1000, resume at <= capacity*resume/1000
    int64_t retreatHealthMilli=300;             // below this health fraction prefer cover while a target is seen
    int64_t coverDistanceWeight=100;            // cover score points lost per metre of travel
    uint32_t strafeTicks=40;                    // strafe side flips every strafeTicks (0 = hold)
    BotDifficulty difficulty{};
};
// protectionMilli: how well this spot hides the bot from its current threats (0..1000), computed by the owner
// from its LOS/cover data; reachable: the owner's navigation can reach it. Unreachable or 0-protection spots are skipped.
struct CoverCandidate {int64_t id=0;Vec3 position{};int64_t protectionMilli=1000;bool reachable=true;};
struct RangedBotSelf {int64_t id=0,team=0;Vec3 position{},eye{};Real yaw{},pitch{};mechanics::RecoilState recoil{};mechanics::FeedState feed{};uint32_t reserve=0;int64_t healthMilli=1000;};
enum class RangedDecision:uint8_t {Idle,Engage,Reload,Cool,Cover};
// Persisted bot memory (mechanics::save record kind 57).
struct RangedBotState {
    int64_t target=0,cover=0;uint32_t noticedAt=0,lastDecision=0,lastTick=0;Real errorYaw{},errorPitch{};
    RangedDecision decision=RangedDecision::Idle;bool cooling=false,decided=false,initialized=false;
};
// Player-equivalent inputs: move -> locomotion wish (world X/Z), yaw/pitch -> view angles (recoil is added by the
// weapon owner), feed -> stepFeed input (fire is the held trigger level), cover -> chosen candidate id (diagnostic/nav goal).
struct RangedInput {Vec2 move{};Real yaw{},pitch{};mechanics::FeedInput feed{};int64_t cover=0;RangedDecision decision=RangedDecision::Idle;};

static_assert(sizeof(CoverCandidate)==48&&offsetof(CoverCandidate,position)==8&&offsetof(CoverCandidate,protectionMilli)==32&&offsetof(CoverCandidate,reachable)==40);
static_assert(offsetof(RangedBotSelf,recoil)==offsetof(RangedBotSelf,position)+8*sizeof(Real)&&sizeof(mechanics::RecoilState)==2*sizeof(Real));
namespace duelDetail {
using Gun=std::array<int64_t,fledge::kGunWords>;using GunNumbers=std::array<Real,fledge::kGunNumbers>;
inline std::span<const int64_t> words(std::span<const CoverCandidate> cover){return {reinterpret_cast<const int64_t*>(cover.data()),6*cover.size()};}
inline void put(Gun& w,GunNumbers& r,const RangedBotConfig& c){
    w[0]=c.reloadIdleMilli;w[1]=c.recoilCompensationMilli;w[2]=c.heatStopMilli;w[3]=c.heatResumeMilli;w[4]=c.retreatHealthMilli;w[5]=c.coverDistanceWeight;w[6]=c.strafeTicks;
    w[7]=c.difficulty.reactionTicks;w[8]=c.difficulty.decisionTicks;w[9]=c.difficulty.misreadMilli;w[10]=c.aim.maxIterations;w[11]=c.aim.preferHigh;
    r[0]=c.minRange;r[1]=c.preferredRange;r[2]=c.maxRange;r[3]=c.projectileSpeed;r[4]=c.gravity;r[5]=c.aim.tolerance;r[6]=c.turnPerTick;r[7]=c.fireTolerance;r[8]=c.recoilTolerance;r[9]=c.difficulty.aimError;
}
inline std::array<int64_t,9> memory(const RangedBotState& s){return {s.target,s.cover,s.noticedAt,s.lastDecision,s.lastTick,int64_t(s.decision),s.cooling,s.decided,s.initialized};}
}
inline bool valid(const RangedBotConfig& c){duelDetail::Gun w{};duelDetail::GunNumbers r{};duelDetail::put(w,r,c);return fledge::soundGun<Real>(w,r);}
inline bool valid(const RangedBotState& s){return fledge::soundGunMemory<Real>(duelDetail::memory(s),std::array<Real,2>{s.errorYaw,s.errorPitch});}
inline bool valid(const RangedBotSelf& s){return fledge::soundShooter<Real>(s.id,s.team,s.healthMilli,fledge::inPlace<const Real,10>(s.position));}
inline bool validCover(std::span<const CoverCandidate> cover){return fledge::soundCovers<Real>(duelDetail::words(cover));}
// Highest protection minus travel cost wins; ties by smaller id. 0 when no usable candidate.
inline int64_t chooseCover(const RangedBotConfig& c,Vec3 from,std::span<const CoverCandidate> cover){
    const auto at=fledge::bestCover<Real>(c.coverDistanceWeight,fledge::inPlace<const Real,3>(from),duelDetail::words(cover));return at<0?0:cover[std::size_t(at)/6].id;
}

// Once per bot per tick. nullopt: invalid config/feed/self/targets/cover or repeated/backwards tick (state
// untouched). Consumes exactly two RNG draws per decision when aimError > 0 (none otherwise).
inline std::optional<RangedInput> stepRangedBot(const RangedBotConfig& c,const mechanics::FeedConfig& feed,RangedBotState& state,uint32_t tick,
    const RangedBotSelf& self,std::span<const PerceivedTarget> seen,std::span<const CoverCandidate> cover,Random& rng){
    duelDetail::Gun w;duelDetail::GunNumbers r;duelDetail::put(w,r,c);w[12]=self.id;w[13]=self.team;w[14]=self.healthMilli;w[15]=self.reserve;
    const auto kept=duelDetail::memory(state);std::copy(kept.begin(),kept.end(),w.begin()+fledge::kGunMemory);const auto me=fledge::inPlace<const Real,10>(self.position);std::copy(me.begin(),me.end(),r.begin()+10);
    r[20]=state.errorYaw;r[21]=state.errorPitch;
    const auto does=fledge::stepGun<Real>(w,r,mechanics::feedDetail::words(feed),mechanics::feedDetail::words(self.feed),duelDetail::words(seen),duelDetail::words(cover),tick,rng);if(does<0)return std::nullopt;
    state={w[16],w[17],uint32_t(w[18]),uint32_t(w[19]),uint32_t(w[20]),r[20],r[21],RangedDecision(w[21]),w[22]!=0,w[23]!=0,w[24]!=0};
    RangedInput out;out.move={r[22],r[23]};out.yaw=r[24];out.pitch=r[25];out.feed.fire=(does&1)!=0;out.feed.reload=(does&2)!=0;out.cover=state.cover;out.decision=state.decision;return out;
}
}
