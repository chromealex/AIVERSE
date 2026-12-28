#pragma once
#include "engine/mechanics/Namespace.h"
// Objective modes for match-rules as composable per-tick policies: capture/hold zones (contest rules,
// progress decay, neutralize-first), king of the hill (+ rotation), payload (push/contest/reverse,
// checkpoint locks and time bonuses), elimination with lives and respawn waves, extraction (hold timer,
// carried items), bomb/defuse (single carrier, plant/defuse timers, interruption), ordered route gates
// (race checkpoints and laps), an objective clock with contested overtime, and spectator transitions.
// Every stepper is deterministic (integer ticks, Fixed metres), rejects repeated/backwards ticks and
// invalid input with std::nullopt without touching state, and returns ObjectiveEvents. Events are
// outcomes for the existing match owner (Match.h awardScore via awardObjectiveEvents); presence,
// deaths, gate crossings and pickups are reported by the authoritative owner, never trusted input.
// Persistence: mechanics::save/load (Persistence.h) find io/valid/stateKind here; record kinds 40..47.
#include "Match.h"
#include "engine/core/Archive.h"
#include "engine/core/Fixed.h"
#include "engine/core/Hash.h"
#include "engine/fledge/InPlace.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <map>
#include <optional>
#include <span>
#include <string>
#include <utility>
#include <vector>
namespace nemi::lib::mechanics {

enum class ObjectiveEventKind:uint8_t{
    ZoneCaptured,ZoneNeutralized,ZoneContested,ZoneHoldTick,
    PayloadCheckpoint,PayloadDelivered,
    PlayerDied,PlayerOutOfLives,PlayerRespawned,TeamEliminated,LastTeamStanding,
    Extracted,
    BombPickedUp,BombDropped,BombPlanted,BombPlantInterrupted,BombDefused,BombDefuseInterrupted,BombExploded,
    GatePassed,LapCompleted,RouteFinished,
    OvertimeStarted,OvertimeEnded,TimeExpired,
    SpectatorChanged
};
inline constexpr uint8_t kObjectiveEventKinds=uint8_t(ObjectiveEventKind::SpectatorChanged)+1;
// team 0 = informational (nobody, e.g. a draw); subject = zone/player/gate/racer/site depending on kind.
struct ObjectiveEvent{ObjectiveEventKind kind{};int64_t team=0,subject=0,value=0;bool operator==(const ObjectiveEvent&)const=default;};
using ObjectiveEvents=std::vector<ObjectiveEvent>;
using Occupants=std::map<int64_t,uint32_t>; // team -> bodies present (validated by the owner)

namespace objectiveDetail {
inline constexpr uint32_t kMaxTicks=10000000;
inline constexpr std::size_t kMaxPlayers=4096;
// Rules, states and events as objectives.fdg takes them and tells them.
using fledge::Goal;
template<class... T> std::array<int64_t,sizeof...(T)> words(T... v){return {int64_t(v)...};}
inline std::vector<int64_t> pairs(const std::map<int64_t,uint32_t>& map){
    std::vector<int64_t> out;out.reserve(2*map.size());for(auto [id,v]:map){out.push_back(id);out.push_back(v);}return out;
}
inline void add(std::span<const int64_t> told,ObjectiveEvents& out){
    out.reserve(out.size()+told.size()/4);for(std::size_t i=0;i+3<told.size();i+=4)out.push_back({ObjectiveEventKind(told[i]),told[i+1],told[i+2],told[i+3]});
}
inline std::optional<ObjectiveEvents> events(const fledge::Told& told){
    if(fledge::unsound(told))return {};
    ObjectiveEvents out;add(told,out);return out;
}
inline void insertSorted(std::vector<int64_t>& sorted,int64_t v){sorted.insert(std::lower_bound(sorted.begin(),sorted.end(),v),v);}
}

// ---- Capture / hold zones and king of the hill ----------------------------------------------------
// Freeze: any second team present freezes progress. Majority: the team with strictly more bodies
// advances by (lead - second) (capped by maxCapturers); a tie freezes.
enum class ContestRule:uint8_t{Freeze,Majority};
struct ZoneConfig{
    uint32_t captureTicks=300,decayPerTick=1,maxCapturers=1;ContestRule contest=ContestRule::Freeze;
    bool neutralizeFirst=false;       // an owned zone becomes neutral at the threshold before it can be taken
    uint32_t holdScoreInterval=0;     // 0: no hold events; otherwise ZoneHoldTick every N held ticks
    bool holdRequiresPresence=true;   // KotH: the owner must control the zone; false: ownership alone scores
};
struct ZoneState{int64_t owner=0,capturer=0;uint32_t progress=0,holdTicks=0,lastTick=0;bool contested=false,initialized=false;};
namespace objectiveDetail {
inline auto row(const ZoneConfig& c){return words(c.captureTicks,c.decayPerTick,c.maxCapturers,c.contest,c.neutralizeFirst,c.holdScoreInterval,c.holdRequiresPresence);}
inline auto row(const ZoneState& s){return words(s.owner,s.capturer,s.progress,s.holdTicks,s.lastTick,s.contested,s.initialized);}
}
inline bool valid(const ZoneConfig& c){using namespace objectiveDetail;return fledge::soundGoal(Goal::ZoneRules,row(c));}
inline bool valid(const ZoneState& s){using namespace objectiveDetail;return fledge::soundGoal(Goal::Zone,row(s));}
inline ZoneConfig kingOfTheHill(uint32_t captureTicks,uint32_t scoreInterval){ZoneConfig c;c.captureTicks=captureTicks;c.holdScoreInterval=scoreInterval;c.holdRequiresPresence=true;return c;}
inline std::optional<ObjectiveEvents> stepZone(const ZoneConfig& c,ZoneState& s,int64_t zone,const Occupants& occupants,uint32_t tick){
    using namespace objectiveDetail;
    auto w=row(s);const auto told=fledge::stepGoalZone(row(c),w,zone,pairs(occupants),tick);
    if(!fledge::unsound(told))s={w[0],w[1],uint32_t(w[2]),uint32_t(w[3]),uint32_t(w[4]),w[5]!=0,w[6]!=0};
    return events(told);
}
// Rotating hills: index of the active zone, (tick - start) / rotateTicks modulo count. rotateTicks 0 = fixed.
struct HillRotation{uint32_t rotateTicks=0,count=1;};
inline std::optional<uint32_t> activeHill(const HillRotation& r,uint32_t start,uint32_t tick){
    const auto hill=fledge::hillNow(r.rotateTicks,r.count,start,tick);if(hill<0)return {};
    return uint32_t(hill);
}

// ---- Payload ---------------------------------------------------------------------------------------
// Track: polyline (Fixed metres) with checkpoint distances strictly inside (0, length).
struct PayloadTrack{std::vector<Vec3> points;std::vector<Real> segments,checkpoints;Real length;};
namespace objectiveDetail {
inline std::span<const Real> numbers(const std::vector<Vec3>& points){return {reinterpret_cast<const Real*>(points.data()),3*points.size()};}
inline fledge::CartTrack<Real> track(const PayloadTrack& t){return {numbers(t.points),t.segments,t.checkpoints,t.length};}
}
inline std::optional<PayloadTrack> makePayloadTrack(std::vector<Vec3> points,std::vector<Real> checkpoints){
    auto ways=fledge::cartWays<Real>(objectiveDetail::numbers(points),checkpoints);if(ways.empty())return {};
    PayloadTrack t;t.length=ways.back();ways.pop_back();t.segments=std::move(ways);t.points=std::move(points);t.checkpoints=std::move(checkpoints);return t;
}
inline bool valid(const PayloadTrack& t){return fledge::soundTrack(objectiveDetail::track(t));}
inline std::optional<Vec3> payloadPoint(const PayloadTrack& t,Real distance){
    Vec3 out;if(!fledge::onTrack(objectiveDetail::track(t),distance,fledge::inPlace<Real,3>(out)))return {};
    return out;
}
struct PayloadConfig{
    Real pushSpeed=Real::fromRatio(1,20),extraPusher=Real::fromRatio(1,4),reverseSpeed=Real::fromRatio(1,40); // metres per tick; extra = speed share per additional pusher
    uint32_t maxPushers=3,reverseDelayTicks=300,checkpointBonusTicks=1800;
    bool contestBlocks=true,checkpointLock=true; // defenders on the cart stop it; reversing never passes a reached checkpoint
};
struct PayloadState{int64_t team=0;Real progress;uint32_t reached=0,lastPush=0,lastTick=0;bool contested=false,delivered=false,initialized=false;};
namespace objectiveDetail {
inline auto numbers(const PayloadConfig& c){return fledge::inPlace<const Real,3>(c.pushSpeed);}
inline auto row(const PayloadConfig& c){return words(c.maxPushers,c.reverseDelayTicks,c.checkpointBonusTicks,c.contestBlocks,c.checkpointLock);}
inline auto row(const PayloadState& s){return words(s.team,s.reached,s.lastPush,s.lastTick,s.contested,s.delivered,s.initialized);}
}
inline bool valid(const PayloadConfig& c){using namespace objectiveDetail;return fledge::soundCartRules<Real>(numbers(c),row(c));}
inline bool valid(const PayloadState& s){return fledge::soundCart(s.progress,objectiveDetail::row(s));}
inline PayloadState makePayload(int64_t attackers){PayloadState s;s.team=attackers;return s;}
// attackers/defenders: bodies within the cart radius as validated by the owner.
inline std::optional<ObjectiveEvents> stepPayload(const PayloadConfig& c,const PayloadTrack& t,PayloadState& s,uint32_t attackers,uint32_t defenders,uint32_t tick){
    using namespace objectiveDetail;
    auto w=row(s);auto at=s.progress;const auto told=fledge::stepCart<Real>(numbers(c),row(c),track(t),at,w,attackers,defenders,tick);
    if(!fledge::unsound(told))s={w[0],at,uint32_t(w[1]),uint32_t(w[2]),uint32_t(w[3]),w[4]!=0,w[5]!=0,w[6]!=0};
    return events(told);
}

// ---- Elimination with lives and respawn waves ------------------------------------------------------
struct EliminationConfig{
    uint32_t lives=0;             // lives per player including the first; 0 = unlimited respawns
    uint32_t respawnDelayTicks=300,respawnWaveTicks=0; // wave 0: individual timers; otherwise the next wave >= death + delay
    bool wipeEliminates=false;    // a team with every member dead at once is out even with lives left
};
struct CombatantState{int64_t team=0;uint32_t lives=0,diedAt=0,respawnAt=0;bool alive=true,out=false;};
struct EliminationState{std::map<int64_t,CombatantState> players;std::vector<int64_t> eliminated;uint32_t start=0,lastTick=0;int64_t lastStanding=0;bool initialized=false;};
namespace objectiveDetail {
inline auto row(const EliminationConfig& c){return words(c.lives,c.respawnDelayTicks,c.respawnWaveTicks,c.wipeEliminates);}
inline auto row(const EliminationState& s){return words(s.start,s.lastTick,s.lastStanding,s.initialized);}
inline std::vector<int64_t> players(const EliminationState& s){
    std::vector<int64_t> out(7*s.players.size());auto* w=out.data();
    for(const auto& [id,p]:s.players){w[0]=id;w[1]=p.team;w[2]=p.lives;w[3]=p.diedAt;w[4]=p.respawnAt;w[5]=p.alive;w[6]=p.out;w+=7;}
    return out;
}
}
inline bool valid(const EliminationConfig& c){using namespace objectiveDetail;return fledge::soundGoal(Goal::LifeRules,row(c));}
inline bool valid(const EliminationState& s){using namespace objectiveDetail;return fledge::soundLives(row(s),players(s),s.eliminated);}
// roster: (player, team) pairs with unique positive IDs and at least two teams.
inline std::optional<EliminationState> makeElimination(const EliminationConfig& c,std::span<const std::pair<int64_t,int64_t>> roster){
    if(!valid(c)||roster.size()>objectiveDetail::kMaxPlayers)return {};
    EliminationState s;
    for(auto [id,team]:roster)if(id<=0||team<=0||!s.players.emplace(id,CombatantState{team,c.lives,0,0,true,false}).second)return {};
    if(!valid(s))return {};
    return s;
}
inline std::optional<ObjectiveEvents> stepElimination(const EliminationConfig& c,EliminationState& s,uint32_t tick,std::span<const int64_t> deaths){
    using namespace objectiveDetail;
    auto state=row(s);auto rows=players(s);auto out=events(fledge::stepLives(row(c),state,rows,s.eliminated,deaths,tick));if(!out)return out;
    s.start=uint32_t(state[0]);s.lastTick=uint32_t(state[1]);s.lastStanding=state[2];s.initialized=state[3]!=0;
    const auto* w=rows.data();for(auto& [id,p]:s.players){p={w[1],uint32_t(w[2]),uint32_t(w[3]),uint32_t(w[4]),w[5]!=0,w[6]!=0};w+=7;}
    for(const auto& e:*out)if(e.kind==ObjectiveEventKind::TeamEliminated)insertSorted(s.eliminated,e.team);
    return out;
}

// ---- Extraction ------------------------------------------------------------------------------------
struct ExtractionConfig{uint32_t holdTicks=300,requiredItems=0,opensAtTicks=0;bool contestBlocks=true,resetOnLeave=true;};
struct Extractor{int64_t player=0,team=0;uint32_t items=0;};
struct ExtractionState{std::map<int64_t,uint32_t> progress;std::vector<int64_t> extracted;uint32_t start=0,lastTick=0;bool initialized=false;};
namespace objectiveDetail {
inline auto row(const ExtractionConfig& c){return words(c.holdTicks,c.requiredItems,c.opensAtTicks,c.contestBlocks,c.resetOnLeave);}
inline auto row(const ExtractionState& s){return words(s.start,s.lastTick,s.initialized);}
}
inline bool valid(const ExtractionConfig& c){using namespace objectiveDetail;return fledge::soundGoal(Goal::ExitRules,row(c));}
inline bool valid(const ExtractionState& s){using namespace objectiveDetail;return fledge::soundExit(row(s),pairs(s.progress),s.extracted);}
// inside: every living body in the zone (extractors and hostiles), with the items each carries.
inline std::optional<ObjectiveEvents> stepExtraction(const ExtractionConfig& c,ExtractionState& s,uint32_t tick,std::span<const Extractor> inside){
    using namespace objectiveDetail;
    auto state=row(s);std::vector<int64_t> bodies;bodies.reserve(3*inside.size());for(const auto& b:inside)bodies.insert(bodies.end(),{b.player,b.team,int64_t(b.items)});
    const auto told=fledge::stepExit(row(c),state,pairs(s.progress),s.extracted,bodies,tick);if(told.empty()||fledge::unsound(told))return {};
    s.start=uint32_t(state[0]);s.lastTick=uint32_t(state[1]);s.initialized=state[2]!=0;s.progress.clear();
    const auto end=std::size_t(1+2*told[0]);for(std::size_t i=1;i<end;i+=2)s.progress.emplace(told[i],uint32_t(told[i+1]));
    ObjectiveEvents out;add(std::span(told).subspan(end),out);for(const auto& e:out)insertSorted(s.extracted,e.subject);
    return out;
}

// ---- Bomb / defuse ---------------------------------------------------------------------------------
enum class BombPhase:uint8_t{Carried,Dropped,Planted,Exploded,Defused};
struct BombConfig{uint32_t plantTicks=180,defuseTicks=600,kitDefuseTicks=300,fuseTicks=2400;bool plantResets=true,defuseResets=true;};
struct BombActor{int64_t player=0,team=0;bool kit=false;};
// plantSite: site the carrier is holding plant on (0 = none), validated by the owner; defusers: bodies
// holding defuse at the planted bomb; pickups: bodies touching the dropped bomb; carrierDown: carrier died.
struct BombInput{int64_t plantSite=0;std::span<const BombActor> defusers,pickups;bool carrierDown=false;};
struct BombState{int64_t attackers=0,defenders=0,carrier=0,site=0,defuser=0;BombPhase phase=BombPhase::Dropped;uint32_t plantProgress=0,defuseProgress=0,plantedAt=0,lastTick=0;bool initialized=false;};
namespace objectiveDetail {
inline auto row(const BombConfig& c){return words(c.plantTicks,c.defuseTicks,c.kitDefuseTicks,c.fuseTicks,c.plantResets,c.defuseResets);}
inline auto row(const BombState& s){return words(s.attackers,s.defenders,s.carrier,s.site,s.defuser,s.phase,s.plantProgress,s.defuseProgress,s.plantedAt,s.lastTick,s.initialized);}
inline std::vector<int64_t> rows(std::span<const BombActor> actors){
    std::vector<int64_t> out;out.reserve(3*actors.size());for(const auto& a:actors)out.insert(out.end(),{a.player,a.team,int64_t(a.kit)});return out;
}
}
inline bool valid(const BombConfig& c){using namespace objectiveDetail;return fledge::soundGoal(Goal::BombRules,row(c));}
inline bool valid(const BombState& s){using namespace objectiveDetail;return fledge::soundGoal(Goal::Bomb,row(s));}
inline std::optional<BombState> makeBomb(int64_t attackers,int64_t defenders,int64_t carrier){
    BombState s;s.attackers=attackers;s.defenders=defenders;s.carrier=carrier;s.phase=carrier>0?BombPhase::Carried:BombPhase::Dropped;if(carrier<0||!valid(s))return {};return s;
}
inline bool bombPending(const BombState& s){return s.phase==BombPhase::Planted;}
inline std::optional<ObjectiveEvents> stepBomb(const BombConfig& c,BombState& s,uint32_t tick,const BombInput& in){
    using namespace objectiveDetail;
    auto w=row(s);const auto told=fledge::stepBombs(row(c),w,tick,in.plantSite,in.carrierDown,rows(in.defusers),rows(in.pickups));
    if(!fledge::unsound(told))s={w[0],w[1],w[2],w[3],w[4],BombPhase(w[5]),uint32_t(w[6]),uint32_t(w[7]),uint32_t(w[8]),uint32_t(w[9]),w[10]!=0};
    return events(told);
}

// ---- Ordered route gates (race checkpoints, laps) --------------------------------------------------
struct RouteGate{int64_t id=0;Vec3 center,normal;Real radius;};
// True when the segment from -> to crosses the gate plane in the normal direction inside its radius.
inline bool crossesGate(const RouteGate& g,Vec3 from,Vec3 to){
    using fledge::inPlace;return fledge::passesGate<Real>(inPlace<const Real,7>(g.center),inPlace<const Real,3>(from),inPlace<const Real,3>(to));
}
struct RouteConfig{uint32_t gates=1,laps=1;};
struct RacerProgress{int64_t team=0;uint32_t lap=0,nextGate=0,lastGateTick=0,place=0;bool finished=false;};
struct RouteState{std::map<int64_t,RacerProgress> racers;uint32_t finishers=0,lastTick=0;bool initialized=false;};
struct GateCrossing{int64_t racer=0;uint32_t gate=0;}; // gate index 0..gates-1, as detected by the owner
namespace objectiveDetail {
inline auto row(const RouteState& s){return words(s.finishers,s.lastTick,s.initialized);}
inline std::vector<int64_t> racers(const RouteState& s){
    std::vector<int64_t> out(7*s.racers.size());auto* w=out.data();
    for(const auto& [id,r]:s.racers){w[0]=id;w[1]=r.team;w[2]=r.lap;w[3]=r.nextGate;w[4]=r.lastGateTick;w[5]=r.place;w[6]=r.finished;w+=7;}
    return out;
}
inline void back(std::span<const int64_t> state,std::span<const int64_t> rows,RouteState& s){
    s.finishers=uint32_t(state[0]);s.lastTick=uint32_t(state[1]);s.initialized=state[2]!=0;
    const auto* w=rows.data();for(auto& [id,r]:s.racers){r={w[1],uint32_t(w[2]),uint32_t(w[3]),uint32_t(w[4]),uint32_t(w[5]),w[6]!=0};w+=7;}
}
}
inline bool valid(const RouteConfig& c){return c.gates>=1&&c.gates<=1024&&c.laps>=1&&c.laps<=1000;}
inline bool valid(const RouteState& s){return fledge::soundRoute(objectiveDetail::row(s),objectiveDetail::racers(s));}
inline std::optional<RouteState> makeRoute(std::span<const std::pair<int64_t,int64_t>> racers){
    RouteState s;if(racers.size()>objectiveDetail::kMaxPlayers)return {};for(auto [id,team]:racers)if(id<=0||team<=0||!s.racers.emplace(id,RacerProgress{team,0,0,0,0,false}).second)return {};if(!valid(s))return {};return s;
}
// Crossings are applied per racer in the given order; a wrong (out-of-order) gate is ignored.
inline std::optional<ObjectiveEvents> stepRoute(const RouteConfig& c,RouteState& s,uint32_t tick,std::span<const GateCrossing> crossings){
    using namespace objectiveDetail;
    auto state=row(s);auto rows=racers(s);std::vector<int64_t> passed;passed.reserve(2*crossings.size());for(const auto& x:crossings){passed.push_back(x.racer);passed.push_back(x.gate);}
    const auto told=fledge::stepGates(c.gates,c.laps,state,rows,passed,tick);if(!fledge::unsound(told))back(state,rows,s);
    return events(told);
}
// Standings: finishers by place, then by lap, gate (descending), earlier last gate, racer ID.
inline std::vector<int64_t> routeStandings(const RouteState& s){return fledge::gateStandings(objectiveDetail::racers(s));}

// ---- Objective clock and contested overtime ---------------------------------------------------------
// At the deadline a contested objective (owner-defined: zone.contested, attackers on the cart, bomb
// planted, ...) starts overtime; overtime ends graceTicks after the last contested tick or after
// maxOvertimeTicks (0 = no cap). extendClock adds checkpoint bonuses and leaves overtime.
struct ObjectiveClockConfig{uint32_t limitTicks=3600,graceTicks=120,maxOvertimeTicks=1800,maxDeadlineTicks=objectiveDetail::kMaxTicks*10;bool overtime=true;};
struct ObjectiveClockState{uint32_t start=0,deadline=0,lastTick=0,overtimeStart=0,lastContested=0;bool overtime=false,expired=false,initialized=false;};
namespace objectiveDetail {
inline auto row(const ObjectiveClockConfig& c){return words(c.limitTicks,c.graceTicks,c.maxOvertimeTicks,c.maxDeadlineTicks,c.overtime);}
inline auto row(const ObjectiveClockState& s){return words(s.start,s.deadline,s.lastTick,s.overtimeStart,s.lastContested,s.overtime,s.expired,s.initialized);}
inline ObjectiveClockState clock(const std::array<int64_t,8>& w){return {uint32_t(w[0]),uint32_t(w[1]),uint32_t(w[2]),uint32_t(w[3]),uint32_t(w[4]),w[5]!=0,w[6]!=0,w[7]!=0};}
}
inline bool valid(const ObjectiveClockConfig& c){using namespace objectiveDetail;return fledge::soundGoal(Goal::ClockRules,row(c));}
inline bool valid(const ObjectiveClockState& s){using namespace objectiveDetail;return fledge::soundGoal(Goal::Clock,row(s));}
inline std::optional<ObjectiveClockState> startClock(const ObjectiveClockConfig& c,uint32_t tick){
    std::array<int64_t,8> w{};if(!fledge::startGoalClock(objectiveDetail::row(c),w,tick))return {};
    return objectiveDetail::clock(w);
}
inline bool extendClock(const ObjectiveClockConfig& c,ObjectiveClockState& s,uint32_t ticks){
    auto w=objectiveDetail::row(s);if(!fledge::extendGoalClock(objectiveDetail::row(c),w,ticks))return false;
    s=objectiveDetail::clock(w);return true;
}
inline uint32_t clockRemaining(const ObjectiveClockState& s,uint32_t tick){return s.expired||tick>=s.deadline?0:s.deadline-tick;}
inline std::optional<ObjectiveEvents> stepClock(const ObjectiveClockConfig& c,ObjectiveClockState& s,uint32_t tick,bool contested){
    using namespace objectiveDetail;
    auto w=row(s);const auto told=fledge::stepGoalClock(row(c),w,tick,contested);if(!fledge::unsound(told))s=clock(w);
    return events(told);
}

// ---- Spectator transitions ---------------------------------------------------------------------------
// After death: kill cam on the killer for killCamTicks (while alive), then follow. Follow keeps the
// current target while eligible; otherwise picks the first eligible after it in the order
// (teammates by ascending ID, then enemies by ascending ID when allowed), wrapping; none -> Free.
// cycle +1/-1 moves along that order (wraps); it also ends the kill cam.
enum class SpectatorMode:uint8_t{Alive,KillCam,Follow,Free};
struct SpectatorConfig{uint32_t killCamTicks=180;bool followKiller=true,allowEnemies=false;};
struct SpectatorCandidate{int64_t id=0,team=0;bool alive=false;};
struct SpectatorState{int64_t viewer=0,team=0,target=0,killer=0;SpectatorMode mode=SpectatorMode::Alive;uint32_t diedAt=0,lastTick=0;bool initialized=false;};
namespace objectiveDetail {
inline auto row(const SpectatorConfig& c){return words(c.killCamTicks,c.followKiller,c.allowEnemies);}
inline auto row(const SpectatorState& s){return words(s.viewer,s.team,s.target,s.killer,s.mode,s.diedAt,s.lastTick,s.initialized);}
inline SpectatorState spectator(const std::array<int64_t,8>& w){return {w[0],w[1],w[2],w[3],SpectatorMode(w[4]),uint32_t(w[5]),uint32_t(w[6]),w[7]!=0};}
}
inline bool valid(const SpectatorConfig& c){return c.killCamTicks<=objectiveDetail::kMaxTicks;}
inline bool valid(const SpectatorState& s){using namespace objectiveDetail;return fledge::soundGoal(Goal::Watcher,row(s));}
inline std::optional<SpectatorState> makeSpectator(int64_t viewer,int64_t team){SpectatorState s;s.viewer=viewer;s.team=team;if(!valid(s))return {};return s;}
inline bool spectatorDied(const SpectatorConfig& c,SpectatorState& s,int64_t killer,uint32_t tick){
    auto w=objectiveDetail::row(s);if(!fledge::watcherDied(objectiveDetail::row(c),w,killer,tick))return false;
    s=objectiveDetail::spectator(w);return true;
}
inline bool spectatorRespawned(SpectatorState& s){if(!valid(s)||s.mode==SpectatorMode::Alive)return false;s.mode=SpectatorMode::Alive;s.target=0;s.killer=0;return true;}
inline std::optional<ObjectiveEvents> stepSpectator(const SpectatorConfig& c,SpectatorState& s,uint32_t tick,std::span<const SpectatorCandidate> candidates,int cycle=0){
    using namespace objectiveDetail;
    auto w=row(s);std::vector<int64_t> others;others.reserve(3*candidates.size());for(const auto& x:candidates)others.insert(others.end(),{x.id,x.team,int64_t(x.alive)});
    const auto told=fledge::stepWatcher(row(c),w,tick,others,cycle);if(!fledge::unsound(told))s=spectator(w);
    return events(told);
}

// ---- Scores for the existing match owner ---------------------------------------------------------
// Points per event kind; events with team 0 or unlisted kinds are skipped. All awards commit or none:
// nextEvent is the owner's strictly increasing awardScore event counter.
using ObjectiveScoring=std::map<ObjectiveEventKind,int64_t>;
inline std::optional<uint32_t> awardObjectiveEvents(MatchState& m,const ObjectiveScoring& scoring,std::span<const ObjectiveEvent> events,uint64_t& nextEvent){
    auto teams=matchDetail::teams(m);std::vector<int64_t> kinds,told;kinds.reserve(2*scoring.size());told.reserve(4*events.size());
    for(auto [kind,points]:scoring){kinds.push_back(int64_t(kind));kinds.push_back(points);}
    for(const auto& e:events)told.insert(told.end(),{int64_t(e.kind),e.team,e.subject,e.value});
    const auto awarded=fledge::awardPoints(int64_t(m.phase),teams,kinds,told,nextEvent);if(awarded<0)return {};
    matchDetail::back(teams,m);nextEvent+=uint64_t(awarded);return uint32_t(awarded);
}
// Makes `team` the sole leader with at least scoreToWin, so the next stepMatch ends the round for it.
inline bool awardObjectiveWin(const MatchConfig& c,MatchState& m,int64_t team,uint64_t& nextEvent){
    if(nextEvent==UINT64_MAX)return false;
    const auto points=fledge::pointsToWin(matchDetail::rules(c),matchDetail::teams(m),team);
    if(points<0||!awardScore(m,team,nextEvent+1,points))return false;
    ++nextEvent;return true;
}

// ---- Persistence and hashing (record kinds 40..47) -----------------------------------------------------
inline void io(Archive& a,ZoneState& s){a(s.owner,s.capturer,s.progress,s.holdTicks,s.lastTick,s.contested,s.initialized);}
inline void io(Archive& a,PayloadState& s){a(s.team,s.progress,s.reached,s.lastPush,s.lastTick,s.contested,s.delivered,s.initialized);}
inline void io(Archive& a,CombatantState& s){a(s.team,s.lives,s.diedAt,s.respawnAt,s.alive,s.out);}
inline void io(Archive& a,EliminationState& s){a(s.players,s.eliminated,s.start,s.lastTick,s.lastStanding,s.initialized);}
inline void io(Archive& a,ExtractionState& s){a(s.progress,s.extracted,s.start,s.lastTick,s.initialized);}
inline void io(Archive& a,BombState& s){a(s.attackers,s.defenders,s.carrier,s.site,s.defuser,s.phase,s.plantProgress,s.defuseProgress,s.plantedAt,s.lastTick,s.initialized);}
inline void io(Archive& a,RacerProgress& s){a(s.team,s.lap,s.nextGate,s.lastGateTick,s.place,s.finished);}
inline void io(Archive& a,RouteState& s){a(s.racers,s.finishers,s.lastTick,s.initialized);}
inline void io(Archive& a,ObjectiveClockState& s){a(s.start,s.deadline,s.lastTick,s.overtimeStart,s.lastContested,s.overtime,s.expired,s.initialized);}
inline void io(Archive& a,SpectatorState& s){a(s.viewer,s.team,s.target,s.killer,s.mode,s.diedAt,s.lastTick,s.initialized);}
inline void io(Archive& a,ObjectiveEvent& e){a(e.kind,e.team,e.subject,e.value);}
// Match objective records use kinds 40..47 (weapons 16..18, locomotion 20, combat 32..36).
inline uint16_t stateKind(const ZoneState&){return 40;}
inline uint16_t stateKind(const PayloadState&){return 41;}
inline uint16_t stateKind(const EliminationState&){return 42;}
inline uint16_t stateKind(const ExtractionState&){return 43;}
inline uint16_t stateKind(const BombState&){return 44;}
inline uint16_t stateKind(const RouteState&){return 45;}
inline uint16_t stateKind(const ObjectiveClockState&){return 46;}
inline uint16_t stateKind(const SpectatorState&){return 47;}
// Folds kind + canonical Archive bytes of a state (or of an event list) into the owner's checksum.
template<class State> requires requires(Archive& a,State& s){stateKind(s);io(a,s);}
void hashObjective(Hasher& h,const State& s){std::string bytes;Archive a(&bytes);auto copy=s;uint16_t kind=stateKind(copy);a(kind,copy);h.str(bytes);}
inline void hashObjective(Hasher& h,const ObjectiveEvents& events){std::string bytes;Archive a(&bytes);auto copy=events;a(copy);h.str(bytes);}
template<class T> uint64_t objectiveHash(const T& value){Hasher h;hashObjective(h,value);return h.value();}
}
