#pragma once
#include "engine/mechanics/Namespace.h"
// sports-rules: deterministic ball-sport rules for football, hockey, handball-like and arcade games.
// Ball possession (pickup radius, possession lock, tackles contested with the passed RNG), passes and shots
// (target leading, power, seeded accuracy error), interception at the closest approach along the ball path,
// goals, out of bounds and generic restarts (kickoff, throw-in, corner, goal kick, free kick, penalty, face-off),
// periods with a running / stopped / added-stoppage clock and golden-goal overtime, fouls from contact rules.
// Field frame: Vec2{x along the length, y across}; goals at x = +-halfLength; team index 0 attacks +x in the
// first period (ends swap each period when swapEnds). Player bodies are the owner's (movement, collisions); it
// reports SportsPlayer snapshots every tick and SportsActions from players or bots (same struct).
// Fixed math, integer ticks, RNG only through the passed engine Random (sim.rng() or a saved RNG).
#include "engine/core/Fixed.h"
#include "engine/core/Random.h"
#include "engine/mechanics/fledge/Games.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <map>
#include <optional>
#include <span>
#include <vector>
namespace nemi::lib::mechanics {
inline constexpr Real kSportsCoordLimit=Real::fromInt(10000),kSportsMaxSpeed=Real::fromInt(200);
inline constexpr std::size_t kSportsMaxPlayers=64,kSportsMaxActions=256,kSportsMaxSpots=32;
inline constexpr uint32_t kSportsMaxTicks=100000000;

enum class SportsBoundary:uint8_t{Lines,Walls,FaceOff};    // out-of-bounds restarts / rebounds / face-off at a spot
enum class SportsClockMode:uint8_t{Running,Stopped,Added};  // dead ball: clock runs, stops, or adds stoppage time
enum class SportsRestart:uint8_t{None,Kickoff,ThrowIn,Corner,GoalKick,FreeKick,Penalty,FaceOff};
enum class SportsPhase:uint8_t{Live,Dead,Finished};
enum class SportsActionKind:uint8_t{None,Pass,Shoot,Tackle};
enum class SportsEventKind:uint8_t{
    None,Possession,Interception,Pass,Shot,TackleWon,TackleLost,Foul,Goal,OutOfBounds,RestartAwarded,RestartTaken,
    PeriodStarted,PeriodEnded,OvertimeStarted,MatchEnded,ActionIgnored
};
// team: team concerned; player: player concerned; value: restart kind, score, period, reason; extra: other player.
struct SportsEvent{SportsEventKind kind=SportsEventKind::None;int64_t team=0,player=0,value=0,extra=0;bool operator==(const SportsEvent&)const=default;};

struct SportsField{
    Real halfLength=Real::fromInt(20),halfWidth=Real::fromInt(12),goalHalfWidth=Real::fromInt(3);
    Real penaltyDepth=Real::fromInt(6),penaltyHalfWidth=Real::fromInt(7),penaltySpot=Real::fromInt(5),goalKickDepth=Real::fromInt(3);
    SportsBoundary boundary=SportsBoundary::Lines;std::vector<Vec2> faceoffSpots;   // FaceOff boundary: nearest spot (else centre)
};
struct SportsRulesConfig{
    uint32_t periods=2,periodTicks=2700,overtimeTicks=0,restartDelayTicks=45,maxStoppageTicks=600;
    SportsClockMode clock=SportsClockMode::Running;bool swapEnds=true,goldenGoal=true;   // goldenGoal + overtimeTicks 0: overtime until a goal
    Real pickupRadius=Real::fromRatio(7,10),controlSpeed=Real::fromInt(14),dribbleOffset=Real::fromRatio(6,10),friction=Real::fromInt(5),restitution=Real::fromRatio(7,10);
    Real tackleRange=Real::fromRatio(14,10);int64_t tackleBaseMilli=450,interceptMilli=650,behindFoulMilli=500,failFoulMilli=120,faceoffBiasMilli=500;
    uint32_t tackleCooldownTicks=40,possessionLockTicks=20,kickLockTicks=12;
    Real passSpeedMin=Real::fromInt(7),passSpeedMax=Real::fromInt(18),shotSpeedMin=Real::fromInt(12),shotSpeedMax=Real::fromInt(26);
    Real passError=Real::fromRatio(3,100),shotError=Real::fromRatio(4,100);   // max angle error in turns at accuracy 0
};
// Skills are milli 0..1000: tackle (winning tackles), control (keeping the ball, interceptions), accuracy (kicks).
struct SportsPlayer{int64_t id=0,team=0;Vec2 position{},velocity{};int64_t tackleMilli=500,controlMilli=500,accuracyMilli=500;bool active=true;};
// Pass: target point, or receiver (> 0) whose motion is led; Shoot: target point (usually inside the goal mouth).
struct SportsAction{int64_t player=0;SportsActionKind kind=SportsActionKind::None;Vec2 target{};int64_t receiver=0,powerMilli=1000;};
struct SportsBall{Vec2 position{},velocity{};int64_t owner=0,lastTouch=0,lastTeam=0,kicker=0;uint32_t kickedAt=0,ownedSince=0;};
struct SportsState{
    std::array<int64_t,2> teams{1,2};std::array<int64_t,2> score{};SportsBall ball;
    SportsPhase phase=SportsPhase::Dead;SportsRestart restart=SportsRestart::Kickoff;int64_t restartTeam=1;Vec2 restartSpot{};uint32_t restartAt=0;
    uint32_t period=1,elapsed=0,stoppage=0,lastTick=0;bool overtime=false,initialized=false;int64_t winner=0;   // winner -1 = draw
    std::map<int64_t,uint32_t> stunned;   // player -> tick until which it cannot act / take the ball
};
struct SportsReport{std::vector<SportsEvent> events;};

// The rules are in engine/fledge/sports.fdg; these are the rows it reads.
namespace sportsDetail {
inline std::array<int64_t,16> whole(const SportsRulesConfig& c){return {c.periods,c.periodTicks,c.overtimeTicks,c.restartDelayTicks,c.maxStoppageTicks,int64_t(c.clock),c.swapEnds,c.goldenGoal,
    c.tackleBaseMilli,c.interceptMilli,c.behindFoulMilli,c.failFoulMilli,c.faceoffBiasMilli,c.tackleCooldownTicks,c.possessionLockTicks,c.kickLockTicks};}
inline std::array<Real,12> real(const SportsRulesConfig& c){return {c.pickupRadius,c.controlSpeed,c.dribbleOffset,c.friction,c.restitution,c.tackleRange,c.passSpeedMin,c.passSpeedMax,c.shotSpeedMin,c.shotSpeedMax,c.passError,c.shotError};}
inline std::array<Real,7> real(const SportsField& f){return {f.halfLength,f.halfWidth,f.goalHalfWidth,f.penaltyDepth,f.penaltyHalfWidth,f.penaltySpot,f.goalKickDepth};}
inline std::array<int64_t,21> whole(const SportsState& s){const auto& b=s.ball;return {s.teams[0],s.teams[1],s.score[0],s.score[1],b.owner,b.lastTouch,b.lastTeam,b.kicker,b.kickedAt,b.ownedSince,
    int64_t(s.phase),int64_t(s.restart),s.restartTeam,s.restartAt,s.period,s.elapsed,s.stoppage,s.lastTick,s.overtime,s.initialized,s.winner};}
inline std::array<Real,6> real(const SportsState& s){return {s.ball.position.x,s.ball.position.y,s.ball.velocity.x,s.ball.velocity.y,s.restartSpot.x,s.restartSpot.y};}
using Places=fledge::LifePlaces<Real>;
inline fledge::GameRules<Real> rules(Places& places,const SportsRulesConfig& c,const SportsField& f){
    fledge::GameRules<Real> out{whole(c),real(c),real(f),int32_t(f.boundary),places.row()};for(auto p:f.faceoffSpots)fledge::rowAdd(out.spots,p.x,p.y);return out;
}
inline fledge::GameNow<Real> now(fledge::LifeRoom& room,Places& places,const SportsState& s,std::span<const SportsPlayer> players={}){
    fledge::GameNow<Real> out{whole(s),real(s),room.row(),{int32_t(s.stunned.size())},room.row(),places.row()};
    auto* w=fledge::rowEnd(out.stunned,2*(s.stunned.size()+players.size()));for(const auto& [id,until]:s.stunned)fledge::rowWrite(w,id,until);
    w=fledge::rowEnd(out.players,6*players.size());auto* n=fledge::rowEnd(out.bodies,4*players.size());
    for(const auto& p:players){fledge::rowWrite(w,p.id,p.team,p.tackleMilli,p.controlMilli,p.accuracyMilli,p.active);fledge::rowWrite(n,p.position.x,p.position.y,p.velocity.x,p.velocity.y);}
    return out;
}
inline void keep(SportsState& s,const fledge::GameNow<Real>& now){
    const auto& w=now.whole;const auto& n=now.real;auto& b=s.ball;s.score={w[2],w[3]};
    b={{n[0],n[1]},{n[2],n[3]},w[4],w[5],w[6],w[7],uint32_t(w[8]),uint32_t(w[9])};
    s.phase=SportsPhase(w[10]);s.restart=SportsRestart(w[11]);s.restartTeam=w[12];s.restartAt=uint32_t(w[13]);s.restartSpot={n[4],n[5]};
    s.period=uint32_t(w[14]);s.elapsed=uint32_t(w[15]);s.stoppage=uint32_t(w[16]);s.lastTick=uint32_t(w[17]);s.overtime=w[18]!=0;s.initialized=w[19]!=0;s.winner=w[20];
    auto it=s.stunned.begin();const auto* x=now.stunned.data();
    for(int i=0;i<now.many[0];++i,x+=2){while(it!=s.stunned.end()&&it->first<x[0])it=s.stunned.erase(it);
        if(it!=s.stunned.end()&&it->first==x[0]){it->second=uint32_t(x[1]);++it;}else s.stunned.emplace_hint(it,x[0],uint32_t(x[1]));}
    s.stunned.erase(it,s.stunned.end());
}
}

inline bool valid(const SportsField& f){sportsDetail::Places places;auto& spots=places.row();for(auto p:f.faceoffSpots)fledge::rowAdd(spots,p.x,p.y);return fledge::soundGameField<Real>(sportsDetail::real(f),int32_t(f.boundary),spots);}
inline bool valid(const SportsRulesConfig& c){return fledge::soundGameRules<Real>(sportsDetail::whole(c),sportsDetail::real(c));}
inline bool valid(const SportsState& s){fledge::LifeRoom room;sportsDetail::Places places;return fledge::soundGame(sportsDetail::now(room,places,s));}
inline std::optional<SportsState> makeSportsMatch(int64_t teamA,int64_t teamB){
    SportsState s;s.teams={teamA,teamB};s.restartTeam=teamA;if(!valid(s))return {};return s;
}
// +1 when `team` attacks the +x goal in the current period, -1 otherwise (0 for an unknown team).
inline int sportsAttackDirection(const SportsRulesConfig& c,const SportsState& s,int64_t team){return fledge::gameAttacks(sportsDetail::whole(c),sportsDetail::whole(s),team);}
inline int64_t sportsScore(const SportsState& s,int64_t team){return team==s.teams[0]?s.score[0]:team==s.teams[1]?s.score[1]:0;}
// Ticks left in the current period (stoppage included for the Added clock); 0 in unlimited golden-goal overtime.
inline uint32_t sportsTicksLeft(const SportsRulesConfig& c,const SportsState& s){return uint32_t(fledge::gameTicksLeft(sportsDetail::whole(c),sportsDetail::whole(s)));}
// Ball position after `ticks` free-rolling ticks (same friction integration as stepSports, no walls).
inline Vec2 sportsBallAfter(const SportsRulesConfig& c,Vec2 position,Vec2 velocity,uint32_t ticks,Real dt){
    std::array<Real,4> ball{position.x,position.y,velocity.x,velocity.y};fledge::ballRolled<Real>(ball,c.friction,dt,ticks);return {ball[0],ball[1]};
}
// Earliest tick (<= horizon) at which a player running at `speed` reaches the free ball's predicted position
// within the pickup radius; found=false when it cannot (point = last predicted position).
struct SportsIntercept{Vec2 point{};uint32_t ticks=0;bool found=false;};
inline SportsIntercept sportsInterceptPoint(const SportsRulesConfig& c,const SportsBall& ball,Vec2 player,Real speed,Real dt,uint32_t horizon=120){
    std::array<Real,4> at{ball.position.x,ball.position.y,ball.velocity.x,ball.velocity.y};
    const auto when=fledge::ballMeets<Real>(at,c.friction,c.pickupRadius,player.x,player.y,speed,dt,horizon);return {{at[0],at[1]},when<0?horizon:uint32_t(when),when>=0};
}

// One authoritative step per strictly increasing tick. players: every player on the field (unique positive ids,
// team = one of the two match teams); actions: at most one per player (others ignored with ActionIgnored).
// Order: restart taking, actions by player id (tackles, passes, shots), ball motion (dribble or free roll),
// pickups / interceptions along the ball path, goals and boundaries, clock and period transitions.
// Invalid input or a repeated/backwards tick returns nullopt with the state and the RNG untouched.
inline std::optional<SportsReport> stepSports(const SportsRulesConfig& c,const SportsField& f,SportsState& s,uint32_t tick,Real dt,
    std::span<const SportsPlayer> players,std::span<const SportsAction> actions,Random& rng){
    if(players.size()>kSportsMaxPlayers||actions.size()>kSportsMaxActions)return {};
    fledge::LifeRoom room;sportsDetail::Places places;const auto rules=sportsDetail::rules(places,c,f);auto now=sportsDetail::now(room,places,s,players);
    auto &orders=room.row(),&events=room.row();auto& targets=places.row();
    {auto* w=fledge::rowEnd(orders,4*actions.size());auto* n=fledge::rowEnd(targets,2*actions.size());for(const auto& a:actions){fledge::rowWrite(w,a.player,int64_t(a.kind),a.receiver,a.powerMilli);fledge::rowWrite(n,a.target.x,a.target.y);}}
    if(!fledge::stepGame<Real>(rules,now,tick,dt,orders,targets,rng,events))return {};
    sportsDetail::keep(s,now);std::optional<SportsReport> report;auto& out=report.emplace().events;out.reserve(events.size()/5);
    for(std::size_t i=0;i<events.size();i+=5)out.push_back({SportsEventKind(events[i]),events[i+1],events[i+2],events[i+3],events[i+4]});
    return report;
}
}
