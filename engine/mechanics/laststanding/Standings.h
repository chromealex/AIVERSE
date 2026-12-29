#pragma once
#include "engine/mechanics/Namespace.h"
// Last-team-standing results: competitors in teams (solo = one-player teams), knockdowns, revives,
// eliminations, kill credit, damage totals, team placements and the winner, with kill-feed events.
// A team is out when it has no competitor left standing: its knocked members are then finished at once
// (credited to whoever knocked them, when finishKnocked). Placement = 1 + teams still in after the team
// is out; teams that go out on the same tick share the better placement. When at most one team remains
// the match is finished (a winner, or a draw when the last teams go out together).
// The owner decides what a "down" is (health reached zero, zone, fall, bleed-out) and reports it; the
// standings never read health. Calls in one tick may come in any number; the tick must not go backwards.
#include "engine/mechanics/laststanding/Common.h"
#include <map>
namespace nemi::lib::mechanics {
enum class LastStandingLife:uint8_t{Standing,Knocked,Out};
struct LastStandingCompetitor{int64_t team=0;LastStandingLife life=LastStandingLife::Standing;uint32_t kills=0,knocks=0,revives=0,outTick=0;int64_t damage=0,knockedBy=0,knockedWeapon=0;bool operator==(const LastStandingCompetitor&)const=default;};
struct LastStandingTeamStanding{uint32_t placement=0,outTick=0;bool operator==(const LastStandingTeamStanding&)const=default;};
struct LastStandingStandingsConfig{bool knockdowns=true,finishKnocked=true,friendlyCredit=false;};
struct LastStandingStandings{
    std::map<int64_t,LastStandingCompetitor> players;std::map<int64_t,LastStandingTeamStanding> teams;
    int64_t winner=0;bool started=false,finished=false;uint32_t lastTick=0;
    bool operator==(const LastStandingStandings&)const=default;
};
enum class KillFeedKind:uint8_t{Knocked,Eliminated,Revived,TeamOut,Winner,Draw};
// subject: victim / reviver target / team; actor: attacker or reviver (0 = environment); value: weapon id or placement.
struct KillFeedEvent{KillFeedKind kind{};int64_t subject=0,actor=0,value=0;uint32_t tick=0;bool operator==(const KillFeedEvent&)const=default;};
using KillFeedEvents=std::vector<KillFeedEvent>;
bool valid(const LastStandingStandings& s);
inline bool addLastStandingCompetitor(LastStandingStandings& s,int64_t player,int64_t team){
    if(s.started||player<=0||team<=0||s.players.contains(player)||s.players.size()>=kLastStandingMaxCompetitors)return false;
    s.players[player]=LastStandingCompetitor{team};s.teams.try_emplace(team);return true;
}
// Locks the roster: no joins afterwards. A match with fewer than two teams finishes at once.
std::optional<KillFeedEvents> startLastStandingStandings(LastStandingStandings& state,uint32_t tick);
inline uint32_t lastStandingTeamsIn(const LastStandingStandings& s){uint32_t n=0;for(const auto& [team,t]:s.teams)if(!t.placement)++n;return n;}
inline bool lastStandingTeamStanding(const LastStandingStandings& s,int64_t team){for(const auto& [id,c]:s.players)if(c.team==team&&c.life==LastStandingLife::Standing)return true;return false;}
// The victim went down (health 0). With knockdowns and a standing teammate it is Knocked, otherwise Out.
std::optional<KillFeedEvents> reportDown(const LastStandingStandingsConfig& c,LastStandingStandings& state,int64_t victim,int64_t attacker,int64_t weapon,uint32_t tick);
// Out regardless of state (bleed-out, zone, disconnect, fall into the void). actor 0 = environment.
std::optional<KillFeedEvents> reportOut(const LastStandingStandingsConfig& c,LastStandingStandings& state,int64_t victim,int64_t actor,int64_t weapon,uint32_t tick);
// Several competitors out on the same tick, settled together (the final circle, one explosion): when the
// last teams all go out here the match is a draw instead of depending on report order.
std::optional<KillFeedEvents> reportOutTogether(const LastStandingStandingsConfig& c,LastStandingStandings& state,const std::vector<std::pair<int64_t,int64_t>>& victims,uint32_t tick);
std::optional<KillFeedEvents> reportRevive(LastStandingStandings& state,int64_t victim,int64_t reviver,uint32_t tick);
bool reportDamage(LastStandingStandings& s,int64_t attacker,int64_t victim,int64_t amount,uint32_t tick);
// Final table: teams by placement (ties keep team id order), for result screens and meta rewards.
std::vector<std::pair<int64_t,uint32_t>> lastStandingRanking(const LastStandingStandings& s);
}
