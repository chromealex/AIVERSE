#pragma once
#include "engine/mechanics/Namespace.h"
#include "engine/fledge/Objectives.h"
#include <array>
#include <cstdint>
#include <map>
#include <optional>
#include <span>
#include <utility>
#include <vector>
namespace nemi::lib::mechanics {
enum class MatchPhase:uint8_t {Warmup,Live,Overtime,Intermission,Finished};
struct MatchConfig {uint32_t warmupTicks=60,roundTicks=3600,overtimeTicks=600,intermissionTicks=120,roundsToWin=1,maxRounds=5;int64_t scoreToWin=10;};
struct TeamScore {int64_t score=0;uint32_t wins=0;uint64_t lastEvent=0;};
struct MatchState {std::map<int64_t,TeamScore> teams;MatchPhase phase=MatchPhase::Warmup;uint32_t phaseStart=0,lastTick=0,round=1;int64_t winner=0;bool initialized=false;};

// Rules and states as match_rounds.fdg takes them.
namespace matchDetail {
using Rules=std::array<int64_t,7>;
inline Rules rules(const MatchConfig& c){return {c.warmupTicks,c.roundTicks,c.overtimeTicks,c.intermissionTicks,c.roundsToWin,c.maxRounds,c.scoreToWin};}
inline std::vector<int64_t> teams(const MatchState& s){
    std::vector<int64_t> out;out.reserve(4*s.teams.size());
    for(const auto& [team,v]:s.teams)out.insert(out.end(),{team,v.score,int64_t(v.wins),int64_t(v.lastEvent)});
    return out;
}
inline void back(std::span<const int64_t> words,MatchState& s){
    auto at=words.begin();for(auto& [team,v]:s.teams){v={at[1],uint32_t(at[2]),uint64_t(at[3])};at+=4;}
}
}

inline bool valid(const MatchConfig& c){return fledge::soundMatchRules(matchDetail::rules(c));}
inline std::optional<MatchState> makeMatch(std::span<const int64_t> teams){
    if(teams.size()<2||teams.size()>200)return {};
    MatchState s;
    for(auto team:teams)if(team<=0||!s.teams.emplace(team,TeamScore{}).second)return {};
    return s;
}
inline bool awardScore(MatchState& s,int64_t team,uint64_t event,int64_t points){
    auto it=s.teams.find(team);if(it==s.teams.end())return false;
    std::array<int64_t,4> row{team,it->second.score,int64_t(it->second.wins),int64_t(it->second.lastEvent)};
    if(!fledge::awardPoints(int64_t(s.phase),row,team,event,points))return false;
    it->second.score=row[1];it->second.lastEvent=uint64_t(row[3]);return true;
}
inline std::pair<int64_t,int64_t> leadingTeam(const MatchState& s,bool wins=false){
    const auto lead=fledge::matchLead(matchDetail::teams(s),wins);return {lead.team,lead.most};
}
inline bool stepMatch(const MatchConfig& c,MatchState& s,uint32_t tick){
    std::array<int64_t,6> state{int64_t(s.phase),s.phaseStart,s.lastTick,s.round,s.winner,s.initialized};auto teams=matchDetail::teams(s);
    if(!fledge::stepRounds(matchDetail::rules(c),state,teams,tick))return false;
    s.phase=MatchPhase(state[0]);s.phaseStart=uint32_t(state[1]);s.lastTick=uint32_t(state[2]);s.round=uint32_t(state[3]);s.winner=state[4];s.initialized=state[5]!=0;
    matchDetail::back(teams,s);return true;
}
struct CaptureState {int64_t owner=0,candidate=0;uint32_t progress=0,lastTick=0;bool initialized=false;};
inline std::optional<bool> stepCapture(CaptureState& s,const std::map<int64_t,uint32_t>& occupants,uint32_t requiredTicks,uint32_t tick){
    std::vector<int64_t> there;there.reserve(2*occupants.size());for(auto [team,count]:occupants){there.push_back(team);there.push_back(count);}
    std::array<int64_t,5> state{s.owner,s.candidate,s.progress,s.lastTick,s.initialized};
    const auto taken=fledge::stepCaptureZone(state,there,requiredTicks,tick);if(taken<0)return {};
    s={state[0],state[1],uint32_t(state[2]),uint32_t(state[3]),state[4]!=0};return taken>0;
}
}
