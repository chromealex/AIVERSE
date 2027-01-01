#pragma once
#include "engine/mechanics/Namespace.h"
// hero-match: rules of team hero matches: draft, shop, recall, courier, kill credit, respawn.
// - Draft: a data sequence of (team, Pick|Ban) turns with a time limit per turn; a timeout picks or bans the lowest
//   available hero; no duplicates; the result is the picks of each team.
// - Shop: items with cost and recipe components; buying consumes owned components first, needs the hero inside a shop
//   zone (or a courier), sells back at a ratio; inventory slots limit.
// - Recall: channel for N ticks, cancelled by damage or movement; completion returns the hero to base.
// - Courier: carries bought items to a hero after a delivery delay (owner moves the courier body; the policy times it).
// - Kill credit: last hit gold/xp, denies of own units below a health share, assists for damage dealt within a window,
//   kill streak bounty, respawn timer from level.
// Integer math, ascending ids, strictly increasing ticks; record kinds 218 (DraftState) and 219 (HeroMatchState).
#include "engine/mechanics/PolicyCommon.h"
#include "engine/mechanics/fledge/Society.h"
namespace nemi::lib::mechanics {
// ---- Draft.
struct DraftTurn {int32_t team=0;bool ban=false;};
struct DraftRules {std::vector<DraftTurn> turns;uint32_t turnTicks=900;std::set<int64_t> pool;};
struct DraftState {std::size_t turn=0;uint32_t turnStart=0;std::map<int32_t,std::vector<int64_t>> picks;std::vector<int64_t> bans;uint32_t lastTick=0;bool done=false,initialized=false;};
struct DraftAction {int32_t team=0;int64_t hero=0;};
namespace detail_draft {inline void turns(fledge::LifeRow& row,const DraftRules& r){auto* w=fledge::rowEnd(row,2*r.turns.size());for(const auto& t:r.turns)fledge::rowWrite(w,t.team,t.ban);}}
inline bool valid(const DraftRules& r){fledge::LifeRoom room;auto &turns=room.row(),&pool=room.row();detail_draft::turns(turns,r);pool.assign(r.pool.begin(),r.pool.end());return fledge::soundDraft(turns,r.turnTicks,pool);}
// The rules of the draft and of the match are in engine/fledge/hero_match.fdg.
inline std::optional<std::vector<DraftAction>> stepDraft(const DraftRules& r,DraftState& state,uint32_t tick,std::span<const DraftAction> actions){
    if(!policyTickOk(state.initialized,state.lastTick,tick))return std::nullopt;
    fledge::LifeRoom room;auto &turns=room.row(),&pool=room.row(),&gone=room.row(),&choices=room.row(),&taken=room.row();detail_draft::turns(turns,r);pool.assign(r.pool.begin(),r.pool.end());
    gone.assign(state.bans.begin(),state.bans.end());for(const auto& [team,list]:state.picks){(void)team;gone.insert(gone.end(),list.begin(),list.end());}
    {auto* w=fledge::rowEnd(choices,2*actions.size());for(const auto& a:actions)fledge::rowWrite(w,a.team,a.hero);}
    std::array<int64_t,3> now{int64_t(state.turn),state.initialized?state.turnStart:tick,state.done};
    if(!fledge::stepDraftRows(turns,r.turnTicks,pool,now,gone,tick,choices,taken))return std::nullopt;
    std::vector<DraftAction> applied;applied.reserve(taken.size()/3);
    for(std::size_t i=0;i<taken.size();i+=3){const auto team=int32_t(taken[i]);applied.push_back({team,taken[i+1]});if(taken[i+2])state.bans.push_back(taken[i+1]);else state.picks[team].push_back(taken[i+1]);}
    state.turn=std::size_t(now[0]);state.turnStart=uint32_t(now[1]);state.done=now[2]!=0;state.lastTick=tick;state.initialized=true;return applied;
}
inline void io(Archive& a,DraftState& s){uint64_t t=s.turn;a(t,s.turnStart,s.picks,s.bans,s.lastTick,s.done,s.initialized);s.turn=std::size_t(t);}
inline uint16_t stateKind(const DraftState&){return 218;}
inline bool valid(const DraftState& s){return s.turn<100000;}

// ---- Match economy and credit.
struct ShopItem {int64_t id=0,cost=0;std::vector<int64_t> components;bool sideShop=false;};
struct HeroMatchConfig {std::map<int64_t,ShopItem> items;int32_t slots=6;int64_t sellPercent=50,lastHitGold=40,denyGold=0,lastHitXp=40,denyXp=20,killGold=200,assistGold=100,
    streakBounty=50,denyHealthMilli=500;uint32_t assistWindow=600,recallTicks=480,courierTicks=300,respawnBase=200,respawnPerLevel=120;};
struct HeroRecord {int32_t team=0,level=1;int64_t gold=600,xp=0,kills=0,deaths=0,assists=0,lastHits=0,denies=0,streak=0;std::vector<int64_t> items;uint32_t recallStart=0,respawnAt=0;bool recalling=false,dead=false;};
struct Delivery {int64_t hero=0,item=0;uint32_t arrives=0;};
struct HeroMatchState {std::map<int64_t,HeroRecord> heroes;std::map<int64_t,std::vector<std::pair<int64_t,uint32_t>>> damageLog;   // victim -> (attacker, tick)
    std::vector<Delivery> deliveries;uint32_t lastTick=0;bool initialized=false;};
enum class HeroCommandKind:uint8_t {Buy,Sell,Recall,CancelRecall,Damage,UnitKilled,HeroKilled,Moved};
struct HeroCommand {HeroCommandKind kind{};int64_t hero=0,target=0,item=0;int32_t targetTeam=0;int64_t targetHealthMilli=1000;bool inShop=false,useCourier=false;};
enum class HeroEventKind:uint8_t {Bought,Sold,BuyRefused,RecallStarted,RecallDone,RecallCancelled,Delivered,LastHit,Denied,Kill,Assist,Died,Respawned};
struct HeroEvent {HeroEventKind kind{};int64_t hero=0,other=0,value=0;};
namespace detail_heroes {
inline fledge::HeroShop shop(fledge::LifeRoom& room,const HeroMatchConfig& c){
    fledge::HeroShop out(room);out.laws={c.slots,c.sellPercent,c.lastHitGold,c.denyGold,c.lastHitXp,c.denyXp,c.killGold,c.assistGold,c.streakBounty,c.denyHealthMilli,c.assistWindow,c.recallTicks,c.courierTicks,c.respawnBase,c.respawnPerLevel};
    auto* w=fledge::rowEnd(out.items,5*c.items.size());
    for(const auto& [id,i]:c.items){const auto from=int64_t(out.parts.size());out.parts.insert(out.parts.end(),i.components.begin(),i.components.end());fledge::rowWrite(w,id,i.cost,from,int64_t(out.parts.size()),id!=i.id);}
    return out;
}
}
inline bool valid(const HeroMatchConfig& c){fledge::LifeRoom room;return fledge::soundHeroShop(detail_heroes::shop(room,c));}
inline std::optional<std::vector<HeroEvent>> stepHeroMatch(const HeroMatchConfig& c,HeroMatchState& state,uint32_t tick,std::span<const HeroCommand> commands){
    if(!policyTickOk(state.initialized,state.lastTick,tick)||commands.size()>kPolicyMaxCommands)return std::nullopt;
    fledge::LifeRoom room;const auto shop=detail_heroes::shop(room,c);auto &heroes=room.row(),&things=room.row(),&blows=room.row(),&parcels=room.row(),&orders=room.row();
    auto* w=fledge::rowEnd(heroes,17*state.heroes.size());
    for(const auto& [id,h]:state.heroes){const auto from=int64_t(things.size());things.insert(things.end(),h.items.begin(),h.items.end());
        fledge::rowWrite(w,id,h.team,h.level,h.gold,h.xp,h.kills,h.deaths,h.assists,h.lastHits,h.denies,h.streak,h.recallStart,h.respawnAt,h.recalling,h.dead,from,int64_t(things.size()));}
    for(const auto& [whom,log]:state.damageLog){w=fledge::rowEnd(blows,3*log.size());for(const auto& [who,when]:log)fledge::rowWrite(w,whom,who,when);}
    w=fledge::rowEnd(parcels,3*state.deliveries.size());for(const auto& d:state.deliveries)fledge::rowWrite(w,d.hero,d.item,d.arrives);
    w=fledge::rowEnd(orders,7*commands.size());for(const auto& x:commands)fledge::rowWrite(w,int64_t(x.kind),x.hero,x.target,x.item,x.targetTeam,x.targetHealthMilli,int64_t(x.inShop)+2*int64_t(x.useCourier));
    fledge::SocietyRow out;std::array<int32_t,4> sizes{};if(!fledge::stepHeroRows(shop,heroes,things,blows,parcels,tick,orders,out,sizes))return std::nullopt;
    const auto has=out.part(std::size_t(sizes[0])),hits=out.part(std::size_t(sizes[1])),sent=out.part(std::size_t(sizes[2])),told=out.rest();
    const int64_t* h=heroes.data();
    for(auto& [id,x]:state.heroes){(void)id;x.level=int32_t(h[2]);x.gold=h[3];x.xp=h[4];x.kills=h[5];x.deaths=h[6];x.assists=h[7];x.lastHits=h[8];x.denies=h[9];x.streak=h[10];x.recallStart=uint32_t(h[11]);x.respawnAt=uint32_t(h[12]);x.recalling=h[13]!=0;x.dead=h[14]!=0;
        x.items.assign(has.begin()+h[15],has.begin()+h[16]);h+=17;}
    // Old blows stand by whom, new ones behind them.
    for(auto& [whom,log]:state.damageLog){(void)whom;log.clear();}
    auto last=state.damageLog.end();
    for(std::size_t i=0;i<hits.size();i+=3)if(hits[i+1]){if(last==state.damageLog.end()||last->first!=hits[i])last=state.damageLog.try_emplace(hits[i]).first;last->second.push_back({hits[i+1],uint32_t(hits[i+2])});}
    std::erase_if(state.damageLog,[](const auto& e){return e.second.empty();});
    state.deliveries.clear();for(std::size_t i=0;i<sent.size();i+=3)if(sent[i])state.deliveries.push_back({sent[i],sent[i+1],uint32_t(sent[i+2])});
    std::vector<HeroEvent> events;events.reserve(told.size()/4);for(std::size_t i=0;i<told.size();i+=4)events.push_back({HeroEventKind(told[i]),told[i+1],told[i+2],told[i+3]});
    state.lastTick=tick;state.initialized=true;return events;
}
inline void io(Archive& a,HeroRecord& h){a(h.team,h.level,h.gold,h.xp,h.kills,h.deaths,h.assists,h.lastHits,h.denies,h.streak,h.items,h.recallStart,h.respawnAt,h.recalling,h.dead);}
inline void io(Archive& a,Delivery& d){a(d.hero,d.item,d.arrives);}
inline void io(Archive& a,HeroMatchState& s){a(s.heroes,s.damageLog,s.deliveries,s.lastTick,s.initialized);}
inline uint16_t stateKind(const HeroMatchState&){return 219;}
inline bool valid(const HeroMatchState& s){if(!policyPositiveKeys(s.heroes))return false;for(auto& d:s.deliveries)if(!s.heroes.contains(d.hero))return false;return true;}
}
