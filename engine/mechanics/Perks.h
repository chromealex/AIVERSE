#pragma once
#include "engine/mechanics/Namespace.h"
// In-match progression (match-progression package): perk/modifier definitions, an ordered stat modifier
// pipeline (incoming/outgoing damage, move speed, fire interval, ... with Set/Add/Multiply stages and
// clamps), hero/player experience with a level curve, seeded level-up offers of N alternatives (recruit a
// deck slot, slot perk, player perk; explicit picks, rerolls, revisions), stacking limits, prerequisites,
// exclusions and upgrade chains, plus a bot choice helper. Pure policy: the owner applies effects to its
// units (stat values are read back through evaluateStat), spawns recruits and dispatches event hooks
// (e.g. to Lua functions). Integer math, owner-saved PCG32 stream, deterministic order (ascending ids).
#include "engine/mechanics/BattleDeck.h"
#include "engine/core/progression/Progression.h"
#include "engine/toolkit/Curves.h"
#include "engine/core/Random.h"
#include "engine/fledge/InPlace.h"
#include <functional>
#include <optional>
#include <span>
#include <utility>
namespace nemi::lib::mechanics {
inline constexpr int64_t kPerkMilli=1000,kPerkMaxValue=1000000000000,kPerkMaxMul=1000000,kPerkMaxWeight=1000000,kPerkMaxXp=1000000000000;
inline constexpr std::size_t kPerkMaxDefs=4096,kPerkMaxEffects=32,kPerkMaxPlayers=64,kPerkMaxOccurrences=4096,kPerkMaxLevels=1000,kPerkMaxChoices=8,kPerkMaxPool=65536;

// Well-known stat ids; games may define more (any positive id) in the `stats` table.
namespace perk_stat {
inline constexpr int64_t IncomingDamage=1,OutgoingDamage=2,MoveSpeed=3,FireInterval=4,FireCount=5,AttackRange=6,MaxHealth=7,
    SplashRadius=8,PickupRadius=9,PickupXp=10,CritChance=11,CritDamage=12,SummonCharges=13,SummonCooldown=14,HealthRegen=15;
}
// Pipeline: each effect has a stage (default Set=0, Add=1, Multiply=2). Effects run by (stage, slot-scoped
// before player-scoped, occurrence id, effect index); Multiply is milli (1000 = x1) and truncates per step, as
// sequentially applied packages do. The result is clamped to the stat's [minimum, maximum].
enum class ModOp:uint8_t {Add,Multiply,Set};
enum class PerkScope:uint8_t {Player,Slot};
struct StatDef {int64_t id=0;std::string name;int64_t minimum=-kPerkMaxValue,maximum=kPerkMaxValue;};
struct ModEffect {int64_t stat=0;ModOp op=ModOp::Add;int64_t value=0;int32_t stage=-1;int64_t bearer=0;}; // bearer 0 = any
inline int32_t effectStage(const ModEffect& e){return e.stage>=0?e.stage:e.op==ModOp::Set?0:e.op==ModOp::Add?1:2;}
// A perk = one modifier package. maxSelections 0 = unlimited (per player, or per slot for slot scope).
// upgrades: selecting this perk replaces one occurrence of that perk (tier chains). hook: owner script name.
struct PerkDef {
    int64_t id=0;std::string key{},hook{};PerkScope scope=PerkScope::Player;int64_t bearer=0;std::vector<ModEffect> effects{};
    uint32_t maxSelections=1,minLevel=0;int64_t weight=100,upgrades=0;std::vector<int64_t> needs{},excludes{},units{},tags{}; // needs: JSON "requires"
    bool offerable=true;int32_t aiPriority=4,aiPriorityLowHealth=-1;
};
enum class OfferVariant:uint8_t {Recruit,SlotPerk,PlayerPerk,AnyPerk};
struct VariantDef {OfferVariant type=OfferVariant::AnyPerk;int64_t perk=0;}; // perk: explicit pick (reserved first)
struct PerkDefinitions {
    std::map<int64_t,StatDef> stats;std::map<int64_t,PerkDef> perks;std::map<int64_t,DeckUnitDef> units;DeckRules deck;
    std::vector<int64_t> xpToNext;std::vector<systems::CurvePoint> xpCurve; // table by current level, else linear curve
    std::vector<VariantDef> defaultVariants;std::map<uint32_t,std::vector<VariantDef>> levels; // key = level being chosen (1 = first)
    std::map<int64_t,int64_t> killXp;uint32_t preferNewRecruitAtLevel=0;int64_t recruitWeight=100;int32_t recruitAiPriority=2;
};
struct PerkConfig {
    uint32_t choices=3,rerolls=0,maxLevel=0,maxRecruitsPerSlot=0,maxSquad=15; // 0 = unlimited (maxLevel: table/curve end)
    bool rerollAvoidsRepeat=true;int64_t xpGrowth=0;                          // xp added per level past the table, 0 = cap
};
inline std::string perkConfigError(const PerkConfig& c){return fledge::perkConfigWrong(c.choices,c.rerolls,c.maxLevel,c.maxRecruitsPerSlot,c.maxSquad,c.xpGrowth);}
// The definitions as the book of perks.fdg.
namespace perkDetail {
using deckDetail::Book;
// The entry of a perk in `rows`, and its effects.
inline void entry(Book& b,int64_t id,const PerkDef& p,std::vector<int64_t>& effects){
    b.rows.insert(b.rows.end(),{id,p.id,int64_t(p.scope),p.bearer,int64_t(p.maxSelections),int64_t(p.minLevel),p.weight,p.upgrades,int64_t(p.offerable),p.aiPriority,p.aiPriorityLowHealth,int64_t(effects.size()/5),int64_t(p.effects.size())});
    for(const auto& e:p.effects)effects.insert(effects.end(),{e.stat,int64_t(e.op),e.value,int64_t(e.stage),e.bearer});
    for(const auto* list:{&p.needs,&p.excludes,&p.units,&p.tags})b.list(*list,b.rows);
}
inline const std::vector<int64_t>& book(fledge::PerkRoom& room,const PerkDefinitions& d,const PerkConfig& c={}){
    Book b(room);auto &rows=b.rows,&effects=room.row(),&variants=room.row();
    for(const auto& [id,s]:d.stats)rows.insert(rows.end(),{id,s.id,s.minimum,s.maximum});
    b.section(deckDetail::Stats,rows,4);rows.clear();
    for(const auto& [id,p]:d.perks)entry(b,id,p,effects);
    b.section(deckDetail::Perks,rows,21);b.section(deckDetail::Effects,effects,5);b.units(d.units);b.section(deckDetail::Choices,deckDetail::choices(d.deck),2);
    rows.clear();
    auto level=[&](int64_t at,const std::vector<VariantDef>& list){
        rows.insert(rows.end(),{at,int64_t(variants.size()/2),int64_t(list.size())});for(const auto& v:list){variants.push_back(int64_t(v.type));variants.push_back(v.perk);}
    };
    level(0,d.defaultVariants);for(const auto& [at,list]:d.levels)level(at,list);
    b.section(deckDetail::Variants,variants,2);b.section(deckDetail::Levels,rows,3);rows.clear();
    for(auto [kind,xp]:d.killXp){rows.push_back(kind);rows.push_back(xp);}
    b.section(deckDetail::Kills,rows,2);
    b.section(deckDetail::Rules,std::array<int64_t,13>{int64_t(d.deck.maxSlots),int64_t(d.deck.maxSameUnit),d.deck.budget,int64_t(d.deck.heroSlot0),int64_t(d.preferNewRecruitAtLevel),d.recruitWeight,int64_t(d.recruitAiPriority),
        int64_t(c.choices),int64_t(c.rerolls),int64_t(c.maxLevel),int64_t(c.maxRecruitsPerSlot),int64_t(c.maxSquad),int64_t(c.rerollAvoidsRepeat)},13);
    return b.words;
}
// The same with one perk alone, for questions about it; without units and rules.
inline const std::vector<int64_t>& book(fledge::PerkRoom& room,const PerkDefinitions& d,int64_t perk){
    Book b(room);auto& effects=room.row();if(const auto it=d.perks.find(perk);it!=d.perks.end())entry(b,perk,it->second,effects);
    b.section(deckDetail::Perks,b.rows,21);b.section(deckDetail::Effects,effects,5);return b.words;
}
inline fledge::PerkSteps steps(const PerkDefinitions& d,const PerkConfig& c){
    static_assert(sizeof(systems::CurvePoint)==2*sizeof(int64_t));
    return {d.xpToNext,{reinterpret_cast<const int64_t*>(d.xpCurve.data()),2*d.xpCurve.size()},c.maxLevel,c.xpGrowth};
}
}
inline std::string perkDefinitionsError(const PerkDefinitions& d){fledge::PerkRoom room;return fledge::perksWrong(perkDetail::book(room,d),perkDetail::steps(d,{}));}
inline bool valid(const PerkDefinitions& d){return perkDefinitionsError(d).empty();}

// ---- Dynamic state (PerksPersistence.h, record kind 104).
struct ModOccurrence {uint64_t id=0;int64_t perk=0;PerkScope scope=PerkScope::Player;int32_t slot=-1;uint32_t tick=0;bool initial=false;};
struct OfferItem {OfferVariant type=OfferVariant::Recruit;int64_t perk=0;int32_t slot=-1;
    bool operator==(const OfferItem&) const=default;};
struct Offer {bool open=false;uint32_t revision=0,level=0,rerollsLeft=0;std::vector<OfferItem> items;};
struct PlayerProgress {
    BattleDeck deck;int64_t xp=0,xpRemainderMilli=0;uint32_t level=0;Offer offer;
    std::vector<ModOccurrence> mods;uint64_t nextOccurrence=1;std::map<int32_t,uint32_t> recruits; // acquired units per slot
};
struct PerkState {std::map<int64_t,PlayerProgress> players;uint64_t rngState=0,rngInc=0;bool seeded=false;};

enum class PerkEventKind:uint8_t {PlayerAdded,InitialPerk,XpGained,LevelReady,OfferOpened,OfferRerolled,OfferEmpty,PerkSelected,PerkReplaced,Recruit,PerksCleared};
// value: xp gained / levels available / revision; extra: level reached / replaced occurrence; hook from the perk.
struct PerkEvent {PerkEventKind kind=PerkEventKind::PlayerAdded;int64_t player=0,perk=0;int32_t slot=-1;int64_t value=0,extra=0;std::string hook{};};
// Optional deterministic hooks (C++ or a Lua bridge). weight: final weight for a candidate, <= 0 removes it.
struct PerkHooks {std::function<int64_t(int64_t player,const OfferItem& item,int64_t weight)> weight;};

inline void seedPerks(PerkState& s,uint64_t seed){Random r(seed,0x5045524bull);s.rngState=r.state();s.rngInc=r.inc();s.seeded=true;}
inline PlayerProgress* progressOf(PerkState& s,int64_t player){auto it=s.players.find(player);return it==s.players.end()?nullptr:&it->second;}
inline const PlayerProgress* progressOf(const PerkState& s,int64_t player){auto it=s.players.find(player);return it==s.players.end()?nullptr:&it->second;}

// What a player has as perks.fdg takes it, and what comes back.
namespace perkDetail {
inline std::array<int64_t,12> head(const PlayerProgress& p){
    const auto& o=p.offer;
    return {p.deck.player,p.deck.techLevel,int64_t(p.deck.choiceCount),int64_t(p.deck.enforceUnlocks),p.xp,p.xpRemainderMilli,int64_t(p.level),int64_t(o.open),int64_t(o.revision),int64_t(o.level),int64_t(o.rerollsLeft),int64_t(p.nextOccurrence)};
}
inline fledge::PerkHand hand(fledge::PerkRoom& room,const PlayerProgress& p){
    auto h=deckDetail::hand(room,p.deck);const auto& o=p.offer;const auto first=head(p);h.player.assign(first.begin(),first.end());
    h.gains.resize(6*p.mods.size());auto* w=h.gains.data();
    for(const auto& m:p.mods){w[0]=int64_t(m.id);w[1]=m.perk;w[2]=int64_t(m.scope);w[3]=m.slot;w[4]=m.tick;w[5]=m.initial;w+=6;}
    for(auto [slot,n]:p.recruits){h.units.push_back(slot);h.units.push_back(n);}
    for(const auto& i:o.items)h.offer.insert(h.offer.end(),{int64_t(i.type),i.perk,int64_t(i.slot)});
    return h;
}
inline void back(std::span<const int64_t> w,PlayerProgress& p){
    p.xp=w[4];p.xpRemainderMilli=w[5];p.level=uint32_t(w[6]);p.offer.open=w[7]!=0;p.offer.revision=uint32_t(w[8]);p.offer.level=uint32_t(w[9]);p.offer.rerollsLeft=uint32_t(w[10]);p.nextOccurrence=uint64_t(w[11]);
}
inline std::string hookOf(const PerkDefinitions& d,int64_t perk){auto it=d.perks.find(perk);return it==d.perks.end()?std::string{}:it->second.hook;}
inline std::vector<PerkEvent> events(const PerkDefinitions& d,int64_t player,std::span<const int64_t> told){
    std::vector<PerkEvent> out;out.reserve(told.size()/5);
    for(std::size_t i=0;i+4<told.size();i+=5)out.push_back({PerkEventKind(told[i]),player,told[i+1],int32_t(told[i+2]),told[i+3],told[i+4],told[i+1]?hookOf(d,told[i+1]):std::string{}});
    return out;
}
// The new offer and the events of a step that Fledge made, and what they mean for the player.
inline std::optional<std::vector<PerkEvent>> apply(const PerkDefinitions& d,int64_t player,const std::vector<int64_t>& told,const fledge::PerkHand& h,uint32_t tick,PlayerProgress& p){
    if(told.empty())return std::nullopt;
    back(h.player,p);const auto end=std::size_t(1+3*told[0]);p.offer.items.clear();
    for(std::size_t i=1;i<end;i+=3)p.offer.items.push_back({OfferVariant(told[i]),told[i+1],int32_t(told[i+2])});
    auto ev=events(d,player,std::span(told).subspan(end));
    for(const auto& e:ev){
        if(e.kind==PerkEventKind::Recruit)p.recruits[e.slot]=uint32_t(e.value);
        else if(e.kind==PerkEventKind::PerkReplaced)std::erase_if(p.mods,[&](const ModOccurrence& o){return o.id==uint64_t(e.extra);});
        else if(e.kind==PerkEventKind::PerkSelected)p.mods.push_back({uint64_t(e.value),e.perk,d.perks.at(e.perk).scope,e.slot,tick,false});
    }
    return ev;
}
struct Weigher {const PerkHooks& hooks;int64_t player;};
inline int64_t weigh(void* owner,int64_t kind,int64_t perk,int64_t slot,int64_t weight){
    const auto& w=*static_cast<const Weigher*>(owner);return w.hooks.weight?w.hooks.weight(w.player,{OfferVariant(kind),perk,int32_t(slot)},weight):weight;
}
}

// ---- Level curve.
inline std::optional<int64_t> xpToNext(const PerkDefinitions& d,const PerkConfig& c,uint32_t level){
    const auto need=fledge::perkPointsToNext(perkDetail::steps(d,c),level);if(need<0)return std::nullopt;
    return need;
}
inline uint32_t availableLevels(const PerkDefinitions& d,const PerkConfig& c,const PlayerProgress& p){return uint32_t(fledge::perkLevelsReady(perkDetail::steps(d,c),p.xp,p.level));}
// Progress to the next level in milli (HUD ring), 1000 when a level is ready, 0 at the cap.
inline int64_t levelProgressMilli(const PerkDefinitions& d,const PerkConfig& c,const PlayerProgress& p){return fledge::perkProgress(perkDetail::steps(d,c),p.xp,p.level);}
inline int64_t killXp(const PerkDefinitions& d,int64_t kind){auto it=d.killXp.find(kind);return it==d.killXp.end()?0:it->second;}

// ---- Stat pipeline.
struct StatStep {int64_t perk=0;uint64_t occurrence=0;ModOp op=ModOp::Add;int64_t value=0,after=0;};
inline bool appliesTo(const ModOccurrence& o,int32_t slot){return o.scope==PerkScope::Player||o.slot==slot;}
// Effective value of `stat` for a bearer of a slot (slot -1 = player-level query, only player-scoped perks).
inline int64_t evaluateStat(const PerkDefinitions& d,const PlayerProgress& p,int64_t stat,int64_t base,int32_t slot=-1,int64_t bearer=0,std::vector<StatStep>* explain=nullptr){
    // Seven words for each effect on this stat, and whose they are.
    static thread_local std::vector<int64_t> rows;static thread_local std::vector<int32_t> order;static thread_local std::vector<const ModOccurrence*> from;
    rows.clear();from.clear();
    for(const auto& o:p.mods){
        auto def=d.perks.find(o.perk);if(def==d.perks.end())continue;
        for(const auto& e:def->second.effects){
            if(e.stat!=stat)continue;
            rows.insert(rows.end(),{int64_t(e.stage),int64_t(e.op),e.value,e.bearer?e.bearer:def->second.bearer,int64_t(o.scope==PerkScope::Slot),int64_t(o.slot),0});from.push_back(&o);
        }
    }
    order.resize(from.size());auto s=d.stats.find(stat);const bool held=s!=d.stats.end();
    const auto value=fledge::perkValue(rows,base,slot,bearer,held?s->second.minimum:1,held?s->second.maximum:0,order);
    if(explain)for(auto i:order){
        if(i<0)break;
        const auto* e=&rows[7*std::size_t(i)];explain->push_back({from[std::size_t(i)]->perk,from[std::size_t(i)]->id,ModOp(e[1]),e[2],e[6]});
    }
    return value;
}
// Damage/heal scaling by a milli multiplier with saturation (incoming/outgoing damage pipelines).
inline uint32_t scaleAmount(uint32_t amount,int64_t multiplierMilli){return uint32_t(fledge::perkScaled(amount,multiplierMilli));}
// Max health change: growth keeps the health fraction (floor), shrink only clamps; dead units unchanged.
inline int64_t rescaleHealth(int64_t health,int64_t oldMax,int64_t newMax){return fledge::perkHealth(health,oldMax,newMax);}

// ---- Selection rules.
inline uint32_t perkCount(const PlayerProgress& p,int64_t perk,PerkScope scope,int32_t slot){
    uint32_t n=0;for(const auto& o:p.mods)if(o.perk==perk&&o.scope==scope&&(scope==PerkScope::Player||o.slot==slot))++n;return n;
}

inline bool hasPerkFor(const PlayerProgress& p,int64_t perk,int32_t slot){
    for(const auto& o:p.mods)if(o.perk==perk&&(o.scope==PerkScope::Player||o.slot==slot))return true;
    return false;
}
inline const DeckSlot* deckSlot(const PlayerProgress& p,int32_t slot){
    if(slot<0||std::size_t(slot)>=p.deck.slots.size())return nullptr;
    return &p.deck.slots[std::size_t(slot)];
}
inline uint32_t recruitsOf(const PlayerProgress& p,int32_t slot){auto it=p.recruits.find(slot);return it==p.recruits.end()?0:it->second;}
inline uint32_t squadSize(const PlayerProgress& p){uint32_t n=0;for(auto [slot,c]:p.recruits)if(slot>0)n+=c;return n;}
inline bool slotActive(const PlayerProgress& p,int32_t slot){return deckSlot(p,slot)&&recruitsOf(p,slot)>0;}
inline bool canRecruit(const PerkDefinitions& d,const PerkConfig& c,const PlayerProgress& p,int32_t slot){fledge::PerkRoom room;return fledge::canRecruitUnit(perkDetail::book(room,d,c),perkDetail::hand(room,p),slot);}
// Can the player take `perk` for `slot` (-1 for player scope) as the next level's choice?
inline bool canSelect(const PerkDefinitions& d,const PlayerProgress& p,int64_t perk,int32_t slot){fledge::PerkRoom room;return fledge::canSelectPerk(perkDetail::book(room,d,perk),perkDetail::hand(room,p),perk,slot);}
inline bool itemValid(const PerkDefinitions& d,const PerkConfig& c,const PlayerProgress& p,const OfferItem& i){
    fledge::PerkRoom room;return fledge::soundPerkItem(i.type==OfferVariant::Recruit?perkDetail::book(room,d,c):perkDetail::book(room,d,i.perk),perkDetail::hand(room,p),int64_t(i.type),i.perk,i.slot);
}

inline bool valid(const PlayerProgress& p){fledge::PerkRoom room;return fledge::soundPerkPlayer(perkDetail::hand(room,p));}
inline bool valid(const PerkState& s){

    if(s.players.size()>kPerkMaxPlayers)return false;
    for(const auto& [id,p]:s.players)if(id<=0||id!=p.deck.player||!valid(p))return false;
    return true;
}

// Register a player from its validated battle deck (match start payload) and grant initial perks once:
// unit perks + slot perks, slot-scoped per slot, player-scoped deduplicated. The hero slot 0 is active.
inline std::optional<std::vector<PerkEvent>> addPlayer(const PerkDefinitions& d,PerkState& s,const BattleDeck& deck,uint32_t tick=0){
    if(s.players.contains(deck.player)||s.players.size()>=kPerkMaxPlayers||!s.seeded)return std::nullopt;
    if(!battleDeckError(d.units,d.deck,deck,[&](int64_t id){return d.perks.contains(id);}).empty())return std::nullopt;
    fledge::PerkRoom room;const auto told=fledge::firstPerks(perkDetail::book(room,d),deckDetail::hand(room,deck));if(told.empty())return std::nullopt;
    PlayerProgress p;p.deck=deck;if(d.deck.heroSlot0)p.recruits[0]=1;
    auto ev=perkDetail::events(d,deck.player,told);
    for(const auto& e:ev)if(e.kind==PerkEventKind::InitialPerk)p.mods.push_back({p.nextOccurrence++,e.perk,d.perks.at(e.perk).scope,e.slot,tick,true});
    s.players.emplace(deck.player,std::move(p));return ev;
}
// Grant xp (kills, pickups, objectives). With pickupBonus the player's PickupXp stat (milli, base 1000)
// scales the amount and the fractional remainder is kept for the next grant.
inline std::optional<std::vector<PerkEvent>> grantXp(const PerkDefinitions& d,const PerkConfig& c,PerkState& s,int64_t player,int64_t amount,bool pickupBonus=false){
    auto* p=progressOf(s,player);if(!p||amount<0||amount>kPerkMaxXp)return std::nullopt;
    auto h=perkDetail::head(*p);
    const auto told=fledge::getPerkPoints(perkDetail::steps(d,c),h,amount,pickupBonus?std::max<int64_t>(0,evaluateStat(d,*p,perk_stat::PickupXp,kPerkMilli)):-1);
    perkDetail::back(h,*p);return perkDetail::events(d,player,told);
}
// Open the level-up offer when a level is available and none is open. Empty offers close immediately
// without spending xp (OfferEmpty).
inline std::optional<std::vector<PerkEvent>> openOffer(const PerkDefinitions& d,const PerkConfig& c,PerkState& s,int64_t player,const PerkHooks& hooks={}){
    auto* p=progressOf(s,player);if(!p||p->offer.open||!availableLevels(d,c,*p))return std::nullopt;
    fledge::PerkRoom room;auto h=perkDetail::hand(room,*p);perkDetail::Weigher w{hooks,player};
    return perkDetail::apply(d,player,fledge::openPerkOffer(perkDetail::book(room,d,c),perkDetail::steps(d,c),h,{fledge::inPlace<int64_t,2>(s.rngState),&w,perkDetail::weigh}),h,0,*p);
}
// Reroll the open offer (spends one reroll). Explicit picks stay; random positions avoid the previous items
// when an alternative exists. The revision changes, so stale UI clicks are rejected.
inline std::optional<std::vector<PerkEvent>> rerollOffer(const PerkDefinitions& d,const PerkConfig& c,PerkState& s,int64_t player,uint32_t revision,const PerkHooks& hooks={}){
    auto* p=progressOf(s,player);if(!p||!p->offer.open||p->offer.revision!=revision||!p->offer.rerollsLeft)return std::nullopt;
    fledge::PerkRoom room;auto h=perkDetail::hand(room,*p);perkDetail::Weigher w{hooks,player};
    return perkDetail::apply(d,player,fledge::rerollPerkOffer(perkDetail::book(room,d,c),h,{fledge::inPlace<int64_t,2>(s.rngState),&w,perkDetail::weigh},revision),h,0,*p);
}
// Accept item `index` of offer `revision`: re-validates, spends the level's xp, applies the perk (upgrade
// replaces its predecessor) or reports a Recruit for the owner to spawn, then opens the next offer if more
// levels are banked. nullopt (state untouched) for stale/invalid choices.
inline std::optional<std::vector<PerkEvent>> selectOffer(const PerkDefinitions& d,const PerkConfig& c,PerkState& s,int64_t player,uint32_t revision,std::size_t index,uint32_t tick,const PerkHooks& hooks={}){
    auto* p=progressOf(s,player);if(!p||!p->offer.open||p->offer.revision!=revision||index>=p->offer.items.size())return std::nullopt;
    fledge::PerkRoom room;auto h=perkDetail::hand(room,*p);perkDetail::Weigher w{hooks,player};
    // The one perk is enough unless the points are enough for another offer.
    const auto& i=p->offer.items[index];const auto& book=i.type!=OfferVariant::Recruit&&availableLevels(d,c,*p)<2?perkDetail::book(room,d,i.perk):perkDetail::book(room,d,c);
    return perkDetail::apply(d,player,fledge::selectPerkItem(book,perkDetail::steps(d,c),h,{fledge::inPlace<int64_t,2>(s.rngState),&w,perkDetail::weigh},revision,int64_t(index),tick),h,tick,*p);
}
// Owner-side cancel (e.g. the hero left the station): the offer closes, xp and level stay.
inline bool closeOffer(PerkState& s,int64_t player){auto* p=progressOf(s,player);if(!p||!p->offer.open)return false;p->offer.open=false;p->offer.items.clear();++p->offer.revision;return true;}
// Grant a perk directly (console/debug/scripted rewards) under the normal selection rules, without xp.
inline std::optional<PerkEvent> grantPerk(const PerkDefinitions& d,PerkState& s,int64_t player,int64_t perk,int32_t slot,uint32_t tick){
    auto* p=progressOf(s,player);if(!p)return std::nullopt;
    fledge::PerkRoom room;auto h=perkDetail::hand(room,*p);const auto told=fledge::grantPerkTo(perkDetail::book(room,d,perk),h,perk,slot);if(told.empty())return std::nullopt;
    std::erase_if(p->mods,[&](const ModOccurrence& o){return told[0]&&o.id==uint64_t(told[0]);});const auto& def=d.perks.at(perk);
    p->nextOccurrence=uint64_t(h.player[11]);p->mods.push_back({uint64_t(told[1]),perk,def.scope,slot,tick,false});
    return PerkEvent{PerkEventKind::PerkSelected,player,perk,slot,told[1],int64_t(p->level),def.hook};
}
// Remove selected perks: slot -2 = all, -1 = player scope only, >= 0 = that slot. keepInitial keeps the
// match-start grants. Occurrence ids stay monotonic.
inline uint32_t clearPerks(PerkState& s,int64_t player,int32_t slot=-2,bool keepInitial=true){
    auto* p=progressOf(s,player);if(!p)return 0;auto before=p->mods.size();
    std::erase_if(p->mods,[&](const ModOccurrence& o){return fledge::perkCleared(o.initial,o.slot,slot,keepInitial);});
    return uint32_t(before-p->mods.size());
}

// Bot helper: index of the best item (lowest priority; perks may raise defensive picks when low on health).
inline std::optional<std::size_t> botOfferChoice(const PerkDefinitions& d,const PerkConfig& c,const PlayerProgress& p,bool lowHealth){
    fledge::PerkRoom room;const auto best=fledge::botPerkChoice(perkDetail::book(room,d,c),perkDetail::hand(room,p),lowHealth);if(best<0)return std::nullopt;
    return std::size_t(best);
}
}
