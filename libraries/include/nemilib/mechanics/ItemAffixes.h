#pragma once
#include "engine/mechanics/Namespace.h"
// item-affixes: item generation and modification as data.
// - Affix pools: prefix/suffix, exclusive groups, tiers, weights, item-level gates, slot masks, value ranges (integers).
// - rollItem: seeded generation of an item instance (rarity = number of prefixes/suffixes); the same seed and data always
//   give the same item. rerollValues / rerollAffix / addAffix / removeAffix are crafting operations with their own seeds.
// - Sockets of colours with gems; socketGem validates colour and count. itemStats sums affix and gem values per stat id
//   (feed them into attribute-modifiers as Add stages).
// - Elemental reactions: an aura per element on a target with expiry; applying an element that has a reaction with an
//   existing aura emits the reaction (damage multiplier, consumed auras) - Genshin-style, data-driven.
// - migrateItem: versioned item migration (renamed or removed affixes, value rescale) for content updates.
// The rules are in engine/fledge/items.fdg.
// Record kinds 205 (ItemInstance) and 206 (AuraState).
#include "engine/mechanics/PolicyCommon.h"
#include "engine/mechanics/fledge/Items.h"
namespace nemi::lib::mechanics {
struct AffixDef {int64_t id=0,group=0,stat=0;bool prefix=true;int32_t tier=1;uint32_t weight=100,minItemLevel=1,slotMask=~0u;int64_t minValue=1,maxValue=1;};
struct ItemBaseDef {int64_t id=0;uint32_t slotMask=1;int32_t maxPrefixes=3,maxSuffixes=3;std::vector<uint8_t> socketColors;   // allowed colours for each socket slot (0 = any)
    std::vector<std::pair<int64_t,int64_t>> implicitStats;};
struct GemDef {int64_t id=0,stat=0,value=0;uint8_t color=1;};
struct AffixData {std::map<int64_t,AffixDef> affixes;std::map<int64_t,ItemBaseDef> bases;std::map<int64_t,GemDef> gems;uint32_t version=1;};
struct RolledAffix {int64_t affix=0,value=0;auto operator<=>(const RolledAffix&)const=default;};
struct ItemInstance {int64_t id=0,base=0;uint32_t itemLevel=1,version=1;uint64_t seed=0;std::vector<RolledAffix> affixes;std::vector<int64_t> sockets;  // gem id per socket, 0 = empty
    auto operator<=>(const ItemInstance&)const=default;};

// Rows for the rules.
namespace affixDetail {
inline constexpr std::size_t kAffix=11;
inline void put(int64_t*& w,const AffixDef& a,bool other){fledge::rowWrite(w,a.id,a.group,a.stat,a.prefix,a.tier,a.weight,a.minItemLevel,a.slotMask,a.minValue,a.maxValue,other);}
struct Thing:fledge::ItemRows {
    fledge::SmallRows<192> room;
    // With all affixes that there are, or with those of `ids`; room for `more` affixes to come.
    Thing(const AffixData& d,const ItemInstance& it,const ItemBaseDef& b,std::size_t more){
        begin(d,it,b,more);affixes=room.row(kAffix*d.affixes.size());auto* w=affixes.data();for(const auto& [id,a]:d.affixes)put(w,a,false);
        for(std::size_t i=0;i<it.affixes.size();++i){(void)d.affixes.at(it.affixes[i].affix);std::size_t low=0,high=d.affixes.size();while(low<high){auto m=(low+high)/2;if(affixes[kAffix*m]<it.affixes[i].affix)low=m+1;else high=m;}of[i+3]=int32_t(low);}
    }
    Thing(const AffixData& d,const ItemInstance& it,const ItemBaseDef& b):Thing(d,it,b,std::span<const RolledAffix>(it.affixes)){}
    Thing(const AffixData& d,const ItemInstance& it,const ItemBaseDef& b,std::span<const RolledAffix> ids){
        begin(d,it,b,0);affixes=room.row(kAffix*ids.size());auto* w=affixes.data();std::size_t n=0;
        for(std::size_t i=0;i<ids.size();++i){auto a=d.affixes.find(ids[i].affix);const bool here=a!=d.affixes.end();if(here)put(w,a->second,false);if(i+3<of.size())of[i+3]=here?int32_t(n):-1;n+=here;}
        affixes=affixes.first(kAffix*n);
    }
    void give(ItemInstance& it) const{it.affixes.resize(std::size_t(of[0]));auto* r=rolled.data();for(auto& x:it.affixes){x={r[0],r[1]};r+=2;}}
private:
    void begin(const AffixData& d,const ItemInstance& it,const ItemBaseDef& b,std::size_t more){
        const auto n=it.affixes.size();rolled=room.row(2*(n+more));auto* w=rolled.data();for(const auto& x:it.affixes)fledge::rowWrite(w,x.affix,x.value);
        of={reinterpret_cast<int32_t*>(room.row((n+more+4)/2).data()),n+more+3};of[0]=int32_t(n);of[1]=b.maxPrefixes;of[2]=b.maxSuffixes;
        gems=room.row(3*it.sockets.size());w=gems.data();for(std::size_t i=0;i<it.sockets.size();++i){const auto g=it.sockets[i];auto gem=g?d.gems.find(g):d.gems.end();
            fledge::rowWrite(w,g,gem==d.gems.end()?-1:gem->second.color,i<b.socketColors.size()?b.socketColors[i]:-1);}
    }
};
inline const ItemBaseDef* baseOf(const AffixData& d,const ItemInstance& it){auto b=d.bases.find(it.base);return it.id<=0||b==d.bases.end()||it.version!=d.version?nullptr:&b->second;}
}
inline bool valid(const AffixData& d){
    fledge::LifeRoom room;auto &affixes=room.row(),&bases=room.row(),&gems=room.row();
    auto* w=fledge::rowEnd(affixes,affixDetail::kAffix*d.affixes.size());for(const auto& [id,a]:d.affixes)affixDetail::put(w,a,id!=a.id);
    w=fledge::rowEnd(bases,5*d.bases.size());for(const auto& [id,b]:d.bases)fledge::rowWrite(w,b.id,b.maxPrefixes,b.maxSuffixes,b.socketColors.size(),id!=b.id);
    w=fledge::rowEnd(gems,4*d.gems.size());for(const auto& [id,g]:d.gems)fledge::rowWrite(w,g.id,g.stat,g.color,id!=g.id);
    return fledge::soundItems(affixes,bases,gems,d.version);
}
inline bool valid(const AffixData& d,const ItemInstance& it){auto* b=affixDetail::baseOf(d,it);if(!b)return false;affixDetail::Thing thing(d,it,*b);return fledge::soundItem(thing);}
// Adds one random affix of the given kind; false when none is eligible or the kind is full.
inline bool addAffix(const AffixData& d,ItemInstance& it,bool prefix,uint64_t seed){
    auto b=d.bases.find(it.base);if(b==d.bases.end())return false;affixDetail::Thing thing(d,it,b->second,1);
    if(!fledge::addToItem(thing,it.itemLevel,b->second.slotMask,prefix,seed))return false;thing.give(it);return true;
}
inline std::optional<ItemInstance> rollItem(const AffixData& d,int64_t itemId,int64_t base,uint32_t itemLevel,int32_t prefixes,int32_t suffixes,uint64_t seed){
    auto b=d.bases.find(base);if(itemId<=0||b==d.bases.end()||itemLevel<1||prefixes<0||suffixes<0||!valid(d))return std::nullopt;
    ItemInstance it{itemId,base,itemLevel,d.version,seed,{},std::vector<int64_t>(b->second.socketColors.size(),0)};affixDetail::Thing thing(d,it,b->second,16);
    fledge::rollItemRows(thing,itemLevel,b->second.slotMask,prefixes,suffixes,seed);thing.give(it);return it;
}
inline bool rerollValues(const AffixData& d,ItemInstance& it,uint64_t seed){auto* b=affixDetail::baseOf(d,it);if(!b)return false;
    affixDetail::Thing thing(d,it,*b);if(!fledge::soundItem(thing))return false;fledge::rerollItem(thing,seed);thing.give(it);return true;}
inline bool removeAffix(const AffixData& d,ItemInstance& it,int64_t affix){return valid(d,it)&&std::erase_if(it.affixes,[&](auto& x){return x.affix==affix;})>0;}
// Replace one affix by a new random one of the same kind (prefix/suffix).
inline bool rerollAffix(const AffixData& d,ItemInstance& it,int64_t affix,uint64_t seed){
    auto a=d.affixes.find(affix);if(a==d.affixes.end())return false;auto copy=it;
    if(!removeAffix(d,copy,affix)||!addAffix(d,copy,a->second.prefix,seed))return false;it=std::move(copy);return true;}
inline bool socketGem(const AffixData& d,ItemInstance& it,std::size_t socket,int64_t gem){
    if(!valid(d,it)||socket>=it.sockets.size()||it.sockets[socket])return false;auto g=d.gems.find(gem);if(g==d.gems.end())return false;
    auto want=d.bases.at(it.base).socketColors[socket];if(want&&want!=g->second.color)return false;it.sockets[socket]=gem;return true;}
inline std::optional<int64_t> unsocketGem(ItemInstance& it,std::size_t socket){if(socket>=it.sockets.size()||!it.sockets[socket])return std::nullopt;auto g=it.sockets[socket];it.sockets[socket]=0;return g;}
inline std::map<int64_t,int64_t> itemStats(const AffixData& d,const ItemInstance& it){
    std::map<int64_t,int64_t> out;auto* b=affixDetail::baseOf(d,it);if(!b)return out;affixDetail::Thing thing(d,it,*b);if(!fledge::soundItem(thing))return out;
    auto always=thing.room.row(2*(b->implicitStats.size()+it.sockets.size()));auto* w=always.data();for(const auto& [stat,v]:b->implicitStats)fledge::rowWrite(w,stat,v);
    for(auto g:it.sockets)if(g){const auto& gem=d.gems.at(g);fledge::rowWrite(w,gem.stat,gem.value);}
    always=always.first(std::size_t(w-always.data()));auto sums=thing.room.row(always.size()+2*it.affixes.size());
    const auto n=std::size_t(fledge::itemSums(thing,always,sums));for(std::size_t i=0;i<n;++i)out.emplace_hint(out.end(),sums[2*i],sums[2*i+1]);return out;
}
// Content migration from `fromVersion` to the data's version.
struct ItemMigration {uint32_t fromVersion=1;std::map<int64_t,int64_t> renamed;std::set<int64_t> removed;std::map<int64_t,std::pair<int64_t,int64_t>> rescale;};  // affix -> (num, den)
inline std::optional<ItemInstance> migrateItem(const AffixData& d,ItemInstance it,const ItemMigration& m){
    if(it.version!=m.fromVersion)return std::nullopt;it.version=d.version;for(auto& g:it.sockets)if(g&&!d.gems.contains(g))g=0;
    // The rules sort and drop affixes that now violate group/count limits, keeping the lowest ids.
    auto* b=affixDetail::baseOf(d,it);if(!b)return std::nullopt;std::vector<RolledAffix> names;names.reserve(2*it.affixes.size());
    for(auto& x:it.affixes){names.push_back({x.affix,0});if(auto r=m.renamed.find(x.affix);r!=m.renamed.end())names.push_back({r->second,0});}
    std::sort(names.begin(),names.end());names.erase(std::unique(names.begin(),names.end()),names.end());affixDetail::Thing thing(d,it,*b,names);
    auto renamed=thing.room.row(2*m.renamed.size()),gone=thing.room.row(m.removed.size()),scaled=thing.room.row(3*m.rescale.size());auto* w=renamed.data();
    for(const auto& [from,to]:m.renamed)fledge::rowWrite(w,from,to);w=gone.data();for(auto id:m.removed)*w++=id;w=scaled.data();for(const auto& [id,by]:m.rescale)fledge::rowWrite(w,id,by.first,by.second);
    fledge::migrateItemRows(thing,renamed,gone,scaled);thing.give(it);if(!valid(d,it))return std::nullopt;return it;
}
inline void io(Archive& a,RolledAffix& x){a(x.affix,x.value);}
inline void io(Archive& a,ItemInstance& it){a(it.id,it.base,it.itemLevel,it.version,it.seed,it.affixes,it.sockets);}
inline uint16_t stateKind(const ItemInstance&){return 205;}
inline bool valid(const ItemInstance& it){return it.id>0&&it.base>0&&it.version>0&&it.affixes.size()<=16&&it.sockets.size()<=12&&std::is_sorted(it.affixes.begin(),it.affixes.end());}

// ---- Elemental auras and reactions.
struct ReactionDef {int64_t id=0,trigger=0,aura=0;int64_t multiplierMilli=1000;bool consumeAura=true;};   // trigger element hitting an existing aura
struct ElementDef {int64_t id=0;uint32_t auraTicks=600;bool leavesAura=true;};
struct ReactionData {std::map<int64_t,ElementDef> elements;std::vector<ReactionDef> reactions;};   // first matching reaction wins (data order)
struct AuraState {std::map<int64_t,std::map<int64_t,uint32_t>> auras;uint32_t lastTick=0;bool initialized=false;};  // target -> element -> expires
struct ElementHit {int64_t target=0,element=0;};
struct ReactionEvent {int64_t target=0,reaction=0,element=0,aura=0,multiplierMilli=1000;};
namespace affixDetail {
inline void put(const ReactionData& d,fledge::LifeRow& elements,fledge::LifeRow& reactions){
    auto* w=fledge::rowEnd(elements,4*d.elements.size());for(const auto& [id,e]:d.elements)fledge::rowWrite(w,e.id,e.auraTicks,e.leavesAura,id!=e.id);
    w=fledge::rowEnd(reactions,5*d.reactions.size());for(const auto& r:d.reactions)fledge::rowWrite(w,r.id,r.trigger,r.aura,r.multiplierMilli,r.consumeAura);
}
}
inline bool valid(const ReactionData& d){fledge::LifeRoom room;auto &elements=room.row(),&reactions=room.row();affixDetail::put(d,elements,reactions);return fledge::soundElements(elements,reactions);}
// Hits are applied in the given order (the owner sorts by its own deterministic damage order).
inline std::optional<std::vector<ReactionEvent>> applyElements(const ReactionData& d,AuraState& state,uint32_t tick,std::span<const ElementHit> hits){
    if(!policyTickOk(state.initialized,state.lastTick,tick)||hits.size()>kPolicyMaxCommands)return std::nullopt;
    fledge::LifeRoom room;auto &elements=room.row(),&reactions=room.row(),&auras=room.row(),&rows=room.row();affixDetail::put(d,elements,reactions);
    std::size_t many=0;for(const auto& [t,m]:state.auras)many+=m.size();auto* w=fledge::rowEnd(auras,3*many);for(const auto& [t,m]:state.auras)for(const auto& [e,until]:m)fledge::rowWrite(w,t,e,until);
    w=fledge::rowEnd(rows,2*hits.size());for(const auto& h:hits)fledge::rowWrite(w,h.target,h.element);
    fledge::SocietyRow told;std::array<int32_t,3> sizes{};if(!fledge::hitElements(elements,reactions,auras,tick,rows,told,sizes))return std::nullopt;
    // Over the maps that are there: only what is new or gone makes or frees a node.
    const auto now=told.part(std::size_t(sizes[0]));auto on=state.auras.begin();
    for(std::size_t i=0;i<now.size();){
        const auto target=now[i];while(on!=state.auras.end()&&on->first<target)on=state.auras.erase(on);
        if(on==state.auras.end()||on->first!=target)on=state.auras.emplace_hint(on,target,std::map<int64_t,uint32_t>{});
        auto& m=on->second;auto at=m.begin();
        for(;i<now.size()&&now[i]==target;i+=3){while(at!=m.end()&&at->first<now[i+1])at=m.erase(at);
            if(at!=m.end()&&at->first==now[i+1])(at++)->second=uint32_t(now[i+2]);else m.emplace_hint(at,now[i+1],uint32_t(now[i+2]));}
        m.erase(at,m.end());++on;
    }
    state.auras.erase(on,state.auras.end());state.initialized=true;state.lastTick=tick;
    std::optional<std::vector<ReactionEvent>> report;auto& out=report.emplace();const auto r=told.part(std::size_t(sizes[2]));out.reserve(r.size()/5);
    for(std::size_t i=0;i<r.size();i+=5)out.push_back({r[i],r[i+1],r[i+2],r[i+3],r[i+4]});return report;
}
inline void io(Archive& a,AuraState& s){a(s.auras,s.lastTick,s.initialized);}
inline uint16_t stateKind(const AuraState&){return 206;}
inline bool valid(const AuraState& s){return policyPositiveKeys(s.auras);}
}
