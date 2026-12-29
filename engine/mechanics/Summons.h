#pragma once
#include "engine/mechanics/Namespace.h"
// Summons (match-progression package): summon circle objectives (stand inside to fill progress; leaving
// resets it; single use or cooldown; restore a dead acquired ally or recruit a new one), player summon charges
// with recharge, and the lifecycle of summoned allies (owner, deck slot, unit, lifetime, death, restore,
// owner removal). The policy emits SummonRequests; the owner spawns the unit and confirms with the new entity id
// (cancel keeps the point unused). View helper summonPointView gives the circle state for HUD/visuals.
// Fixed math, integer ticks, ascending point/player/ally ids, ticks strictly increase.
#include "engine/core/Fixed.h"
#include "engine/fledge/InPlace.h"
#include "engine/fledge/Perks.h"
#include <array>
#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <vector>
namespace nemi::lib::mechanics {
inline constexpr std::size_t kSummonMaxPoints=4096,kSummonMaxAllies=65536,kSummonMaxPlayers=64;
inline constexpr Real kSummonCoordLimit=Real::fromInt(100000);
inline constexpr uint32_t kSummonMaxTicks=10000000;

enum class SummonAction:uint8_t {Restore,Recruit,RestoreOrRecruit};
struct SummonPointDef {int64_t id=0,team=0;Vec3 position{};Real radius=3_fx;uint32_t progressTicks=0,cooldownTicks=0;bool singleUse=true;SummonAction action=SummonAction::Restore;}; // 0 ticks = config default, team 0 = anyone
struct SummonConfig {
    uint32_t progressTicks=180,cooldownTicks=0,maxAllies=15,charges=0,chargeRecharge=0; // charges 0 = points need no charge
    bool resetOnExit=true;
};
// Rules and points as summons.fdg takes them.
namespace summonDetail {
inline std::array<int64_t,6> rules(const SummonConfig& c){return {c.progressTicks,c.cooldownTicks,c.maxAllies,c.charges,c.chargeRecharge,c.resetOnExit};}
inline std::array<int64_t,6> point(const SummonPointDef& p){return {p.id,p.team,p.progressTicks,p.cooldownTicks,p.singleUse,int64_t(p.action)};}
}
inline std::string summonConfigError(const SummonConfig& c){return fledge::summonRulesWrong(summonDetail::rules(c));}
inline std::string summonPointError(const SummonPointDef& p){return fledge::summonPointWrong<Real>(summonDetail::point(p),fledge::inPlace<const Real,4>(p.position));}
struct AllyRecord {int64_t entity=0,owner=0,unit=0;int32_t slot=-1;uint32_t spawnedAt=0,expiresAt=0;bool alive=true,acquired=true;}; // expiresAt 0 = permanent
struct SummonPointState {int64_t occupant=0;uint32_t progress=0,readyAt=0;bool used=false,pending=false;};
struct PlayerSummons {uint32_t charges=0,nextChargeAt=0;};
struct SummonState {std::map<int64_t,SummonPointState> points;std::map<int64_t,AllyRecord> allies;std::map<int64_t,PlayerSummons> players;uint32_t lastTick=0;bool initialized=false;};
// Per tick: players near points (owner gate canSummon: match progressing, hero alive, no modal choice, ...).
struct SummonPresence {int64_t player=0,team=0;Vec3 position{};bool canSummon=true;};
struct SummonInput {std::vector<SummonPresence> players;std::vector<int64_t> died,removed;}; // ally entity ids
// Restore: respawn `restore` (a dead acquired ally: same slot/unit); Recruit: the owner picks the deck slot.
struct SummonRequest {int64_t point=0,player=0,restore=0,unit=0;int32_t slot=-1;bool recruit=false;};
enum class SummonEventKind:uint8_t {Entered,Left,ProgressReset,Requested,Confirmed,Cancelled,PointUsed,PointReady,AllyDied,AllyExpired,AllyRemoved,ChargeGained,ChargeUsed};
struct SummonEvent {SummonEventKind kind=SummonEventKind::Entered;int64_t point=0,player=0,ally=0,value=0;};
struct SummonReport {std::vector<SummonEvent> events;std::vector<SummonRequest> requests;std::vector<int64_t> despawn;};
enum class SummonView:uint8_t {Ready,Progress,Used,Cooldown,SquadFull,Blocked,Pending};

namespace summonDetail {
inline void add(std::vector<int64_t>& out,int64_t id,const AllyRecord& a){out.insert(out.end(),{id,a.entity,a.owner,a.unit,int64_t(a.slot),int64_t(a.spawnedAt),int64_t(a.expiresAt),int64_t(a.alive),int64_t(a.acquired)});}
inline const std::vector<int64_t>& words(fledge::PerkRoom& room,const SummonState& s){
    auto& out=room.row();
    out.insert(out.end(),{int64_t(s.points.size()),int64_t(s.allies.size()),int64_t(s.players.size())});
    for(const auto& [id,p]:s.points)out.insert(out.end(),{id,p.occupant,int64_t(p.progress),int64_t(p.readyAt),int64_t(p.used),int64_t(p.pending)});
    for(const auto& [id,a]:s.allies)add(out,id,a);
    for(const auto& [id,p]:s.players)out.insert(out.end(),{id,int64_t(p.charges),int64_t(p.nextChargeAt)});
    return out;
}
// Of the state only one point (0: none) and what is the player's.
inline const std::vector<int64_t>& words(fledge::PerkRoom& room,const SummonState& s,int64_t point,int64_t player){
    auto& out=room.row();out.resize(3);
    if(const auto it=s.points.find(point);it!=s.points.end()){const auto& p=it->second;out[0]=1;out.insert(out.end(),{point,p.occupant,int64_t(p.progress),int64_t(p.readyAt),int64_t(p.used),int64_t(p.pending)});}
    for(const auto& [id,a]:s.allies)if(a.owner==player){++out[1];add(out,id,a);}
    if(const auto it=s.players.find(player);it!=s.players.end()){out[2]=1;out.insert(out.end(),{player,int64_t(it->second.charges),int64_t(it->second.nextChargeAt)});}
    return out;
}
// The state of a player, a point or an ally that is still there keeps its place in memory. Returns the words after the state.
template<class T,class Read> const int64_t* back(std::map<int64_t,T>& map,const int64_t* w,int64_t many,std::ptrdiff_t size,Read read){
    auto it=map.begin();
    for(;many>0;--many,w+=size){
        while(it!=map.end()&&it->first<w[0])it=map.erase(it);
        if(it==map.end()||it->first!=w[0])it=map.emplace_hint(it,w[0],T{});
        read(it->second,w);++it;
    }
    map.erase(it,map.end());return w;
}
inline const int64_t* back(const int64_t* from,SummonState& s){
    const auto* w=back(s.points,from+3,from[0],6,[](SummonPointState& p,const int64_t* v){p={v[1],uint32_t(v[2]),uint32_t(v[3]),v[4]!=0,v[5]!=0};});
    w=back(s.allies,w,from[1],9,[](AllyRecord& a,const int64_t* v){a={v[1],v[2],v[3],int32_t(v[4]),uint32_t(v[5]),uint32_t(v[6]),v[7]!=0,v[8]!=0};});
    return back(s.players,w,from[2],3,[](PlayerSummons& p,const int64_t* v){p={uint32_t(v[1]),uint32_t(v[2])};});
}
inline SummonRequest request(const int64_t* w){return {w[0],w[1],w[2],w[3],int32_t(w[4]),w[5]!=0};}
}
inline uint32_t aliveAllies(const SummonState& s,int64_t player){uint32_t n=0;for(const auto& [id,a]:s.allies)if(a.owner==player&&a.alive)++n;return n;}
// What a point can do for this player now (nullopt request kind = nothing).
inline std::optional<SummonRequest> summonFor(const SummonConfig& c,const SummonPointDef& p,const SummonState& s,int64_t player){
    fledge::PerkRoom room;const auto call=fledge::summonCall(summonDetail::rules(c),p.id,int64_t(p.action),player,summonDetail::words(room,s,0,player));if(call.empty())return std::nullopt;
    return summonDetail::request(call.data());
}
inline SummonView summonPointView(const SummonConfig& c,const SummonPointDef& p,const SummonState& s,int64_t player,uint32_t tick,int64_t* progressMilli=nullptr){
    fledge::PerkRoom room;const auto seen=fledge::summonSeen(summonDetail::rules(c),summonDetail::point(p),summonDetail::words(room,s,p.id,player),player,tick);
    if(progressMilli)*progressMilli=seen/16;
    return SummonView(seen%16);
}
inline bool valid(const SummonState& s){fledge::PerkRoom room;return fledge::soundSummons(summonDetail::words(room,s));}
// Initialize charges for a player (call once at match start).
inline bool addSummoner(const SummonConfig& c,SummonState& s,int64_t player,uint32_t tick){
    if(player<=0||s.players.contains(player)||s.players.size()>=kSummonMaxPlayers)return false;
    (void)tick;s.players[player]={c.charges,0};return true;
}
// Spend a charge for a non-point summon ability; false when none is available.
inline bool useSummonCharge(SummonState& s,int64_t player){auto it=s.players.find(player);if(it==s.players.end()||!it->second.charges)return false;--it->second.charges;return true;}
inline std::optional<SummonReport> stepSummons(const SummonConfig& c,const std::vector<SummonPointDef>& defs,SummonState& state,uint32_t tick,const SummonInput& in){
    if((state.initialized&&tick<=state.lastTick)||defs.size()>kSummonMaxPoints||in.players.size()>kSummonMaxPlayers)return std::nullopt;
    fledge::PerkRoom room;auto &points=room.row(),&players=room.row();static thread_local std::vector<Real> places,spots;places.clear();spots.clear();
    for(const auto& p:defs){const auto w=summonDetail::point(p);points.insert(points.end(),w.begin(),w.end());places.insert(places.end(),{p.position.x,p.position.y,p.position.z,p.radius});}
    for(const auto& p:in.players){players.insert(players.end(),{p.player,p.team,int64_t(p.canSummon)});spots.insert(spots.end(),{p.position.x,p.position.y,p.position.z});}
    const auto told=fledge::stepCalls<Real>(summonDetail::rules(c),{points,players,places,spots},summonDetail::words(room,state),in.died,in.removed,tick);if(told.empty())return std::nullopt;
    SummonReport r;const auto* w=told.data()+2;
    for(auto n=told[0];n>0;--n,w+=6)r.requests.push_back(summonDetail::request(w));
    r.despawn.assign(w,w+told[1]);w=summonDetail::back(w+told[1],state);state.lastTick=tick;state.initialized=true;
    const auto* end=told.data()+told.size();r.events.reserve(std::size_t(end-w)/5);
    for(;w<end;w+=5)r.events.push_back({SummonEventKind(w[0]),w[1],w[2],w[3],w[4]});
    return r;
}
// The owner spawned the unit of a request: register the ally (restores replace the dead record), consume or
// cool down the point. lifetime 0 = permanent; acquired allies can be restored after death.
inline bool confirmSummon(const SummonConfig& c,const std::vector<SummonPointDef>& defs,SummonState& s,const SummonRequest& q,int64_t entity,int64_t unit,int32_t slot,uint32_t tick,uint32_t lifetime=0,bool acquired=true){
    std::vector<int64_t> def;for(const auto& d:defs)if(d.id==q.point){const auto w=summonDetail::point(d);def.assign(w.begin(),w.end());}
    const std::array<int64_t,6> call{q.point,q.player,q.restore,q.unit,q.slot,q.recruit},ally{entity,unit,slot,tick,lifetime,acquired};
    fledge::PerkRoom room;const auto told=fledge::confirmCall(summonDetail::rules(c),def,summonDetail::words(room,s),call,ally);if(told.empty())return false;
    summonDetail::back(told.data(),s);return true;
}
// The owner could not spawn (no free spot, match ended): the point becomes available again, charge refunded.
inline bool cancelSummon(const SummonConfig& c,SummonState& s,const SummonRequest& q){
    fledge::PerkRoom room;const auto told=fledge::cancelCall(summonDetail::rules(c),summonDetail::words(room,s),q.point,q.player);if(told.empty())return false;
    summonDetail::back(told.data(),s);return true;
}
// Register an ally spawned outside points (recruit from a level-up, scripted reinforcements).
inline bool registerAlly(SummonState& s,const AllyRecord& a){
    fledge::PerkRoom room;auto& ally=room.row();summonDetail::add(ally,a.entity,a);const auto told=fledge::registerCalled(summonDetail::words(room,s),ally);if(told.empty())return false;
    summonDetail::back(told.data(),s);return true;
}
// A player left or was defeated: forget its allies and return the live ones for the owner to despawn.
inline std::vector<int64_t> removeSummoner(SummonState& s,int64_t player){
    fledge::PerkRoom room;const auto told=fledge::forgetCaller(summonDetail::words(room,s),player);const auto end=1+told[0];
    summonDetail::back(told.data()+end,s);return {told.begin()+1,told.begin()+std::ptrdiff_t(end)};
}
}
