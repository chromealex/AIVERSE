#pragma once
// Sports positioning bot (sports-rules): one decision step per team per tick. Off the ball every player holds its
// formation slot (sportsSlotTarget for the attack / defend / neutral phase); without the ball the nearest player
// presses the holder and tackles in range, the next one marks the most dangerous opponent between it and the goal;
// a free ball is chased by the player with the earliest interception (sportsInterceptPoint). The holder shoots
// inside shootRange with an open lane, passes to the teammate with the best progress-minus-pressure score along an
// open lane, or dribbles toward goal away from pressure. Returns player-equivalent orders: a move target for the
// owner's movement and an optional mechanics::SportsAction for stepSports. RNG only through the passed Random.
#include "../mechanics/SportsFormation.h"
#include <algorithm>
#include <cstdint>
#include <map>
#include <optional>
#include <span>
#include <vector>
namespace nemi::lib::bots {
enum class SportsBotIntent:uint8_t{Formation,Press,Mark,Chase,Support,Dribble,Pass,Shoot,Restart};
struct SportsBotConfig{
    Real shootRange=Real::fromInt(12),laneWidth=Real::fromRatio(9,10),pressureRadius=Real::fromRatio(25,10),passMinGain=Real::fromInt(2);
    Real markDistance=Real::fromRatio(15,10),keeperRange=Real::fromInt(3),runSpeed=Real::fromInt(6),aimFraction=Real::fromRatio(6,10),pressureWeight=Real::fromInt(2);
    int64_t tackleMilli=300,passPowerMilli=650,shotPowerMilli=1000;
    uint32_t decisionTicks=6,reactionTicks=6;
};
struct SportsBotState{std::map<int64_t,int64_t> slots;int64_t holder=0;uint32_t holderSince=0,nextDecision=0,lastTick=0;mechanics::SportsTeamPhase phase=mechanics::SportsTeamPhase::Neutral;bool initialized=false;};
struct SportsBotOrder{int64_t player=0;Vec2 moveTo{};bool sprint=false;mechanics::SportsAction action{};SportsBotIntent intent=SportsBotIntent::Formation;};

// The decisions are in engine/fledge/sports_team.fdg.
namespace sportsBotDetail {
inline std::array<int64_t,5> whole(const SportsBotConfig& c){return {c.tackleMilli,c.passPowerMilli,c.shotPowerMilli,c.decisionTicks,c.reactionTicks};}
inline std::array<Real,9> real(const SportsBotConfig& c){return {c.shootRange,c.laneWidth,c.pressureRadius,c.passMinGain,c.markDistance,c.keeperRange,c.runSpeed,c.aimFraction,c.pressureWeight};}
inline std::array<int64_t,6> memory(const SportsBotState& s){return {s.holder,s.holderSince,s.nextDecision,s.lastTick,int64_t(s.phase),s.initialized};}
}
inline bool valid(const SportsBotConfig& c){return fledge::soundTeamSettings<Real>(sportsBotDetail::whole(c),sportsBotDetail::real(c));}
inline bool valid(const SportsBotState& s){fledge::LifeRoom room;auto& held=room.row();mechanics::sportsDetail::pairs(held,s.slots);return fledge::soundTeamMemory(held,sportsBotDetail::memory(s));}

// roster: this team's players with their preferred roles; players: every player on the field (as given to stepSports).
inline std::optional<std::vector<SportsBotOrder>> stepSportsBot(const SportsBotConfig& c,const mechanics::SportsRulesConfig& rules,const mechanics::SportsField& field,
    const mechanics::SportsFormation& formation,SportsBotState& s,uint32_t tick,Real dt,int64_t team,std::span<const mechanics::SportsSlotPlayer> roster,
    std::span<const mechanics::SportsPlayer> players,const mechanics::SportsState& match,Random& rng){
    namespace rows=mechanics::sportsDetail;if(roster.size()>mechanics::kSportsMaxPlayers||players.size()>mechanics::kSportsMaxPlayers)return {};
    fledge::LifeRoom room;rows::Places numbers;const auto laws=rows::rules(numbers,rules,field);const auto now=rows::now(room,numbers,match,players);
    fledge::GameTeam<Real> own{sportsBotDetail::whole(c),sportsBotDetail::real(c),formation.id,room.row(),numbers.row(),room.row(),sportsBotDetail::memory(s),room.row()};
    rows::slots(own.slots,own.places,formation);rows::mates(own.mates,roster);rows::pairs(own.held,s.slots);
    auto& what=room.row();auto& goes=numbers.row();what.resize(6*roster.size());goes.resize(4*roster.size());
    if(!fledge::planTeam<Real>(own,laws,now,team,tick,dt,rng,what,goes))return {};
    auto it=s.slots.begin();for(std::size_t i=0;i<own.held.size();i+=2){while(it!=s.slots.end()&&it->first<own.held[i])it=s.slots.erase(it);
        if(it!=s.slots.end()&&it->first==own.held[i]){it->second=own.held[i+1];++it;}else s.slots.emplace_hint(it,own.held[i],own.held[i+1]);}
    s.slots.erase(it,s.slots.end());
    const auto& m=own.memory;s.holder=m[0];s.holderSince=uint32_t(m[1]);s.nextDecision=uint32_t(m[2]);s.lastTick=uint32_t(m[3]);s.phase=mechanics::SportsTeamPhase(m[4]);s.initialized=m[5]!=0;
    std::optional<std::vector<SportsBotOrder>> out;auto& orders=out.emplace();orders.reserve(roster.size());
    for(std::size_t i=0;i<roster.size();++i){const auto* w=&what[6*i];const auto* n=&goes[4*i];const auto kind=mechanics::SportsActionKind(w[2]);
        orders.push_back({w[0],{n[0],n[1]},w[1]!=0,{kind==mechanics::SportsActionKind::None?0:w[0],kind,{n[2],n[3]},w[3],w[4]},SportsBotIntent(w[5])});
        if(kind==mechanics::SportsActionKind::None)orders.back().action={};}
    return out;
}
}
