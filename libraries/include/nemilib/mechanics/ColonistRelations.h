#pragma once
#include "engine/mechanics/Namespace.h"
// colonist-relations: social layer for settlement-production colonists.
// - Family links (parent, child, sibling, partner) with symmetric storage and validation.
// - Memories: data-defined events ("insulted me", "shared a meal", "used my bed") with value, duration and stack limit,
//   about another colonist (social) or about oneself (mood). Opinion of A about B = kind bonus + sum of social memories.
// - Friendship/rivalry form after the opinion stays above/below thresholds for N ticks and dissolve with hysteresis;
//   partnership by proposal, accepted when both opinions reach the threshold.
// - Item ownership (beds, chairs, tools): claims, and using an item owned by someone else creates a memory for the owner.
// - moodOf returns the sum of self memories plus relation-driven bonuses for the mood system of Colony.h.
// Integer math, ascending ids; record kind 210.
#include "engine/mechanics/PolicyCommon.h"
#include "engine/mechanics/fledge/Society.h"
namespace nemi::lib::mechanics {
enum RelationBits:uint32_t {RelParent=1,RelChild=2,RelSibling=4,RelPartner=8,RelFriend=16,RelRival=32};
struct MemoryDef {int64_t id=0,value=0;uint32_t durationTicks=6000,stackLimit=3;bool social=true;};
struct RelationConfig {int64_t familyBonus=20,partnerBonus=30,friendThreshold=40,rivalThreshold=-40,hysteresis=10,partnerThreshold=60,friendMood=5,rivalMood=-5,partnerMood=10,
    ownedItemUsedMemory=0;uint32_t formTicks=3000;};
struct Memory {int64_t def=0,about=0;uint32_t expires=0;};
struct Relation {uint32_t bits=0,aboveSince=0,belowSince=0;bool above=false,below=false;};
struct SocialState {std::map<int64_t,std::map<int64_t,Relation>> relations;std::map<int64_t,std::vector<Memory>> memories;std::map<int64_t,int64_t> owners;   // item -> colonist
    std::set<int64_t> colonists;uint32_t lastTick=0;bool initialized=false;};
enum class SocialCommandKind:uint8_t {AddColonist,RemoveColonist,Family,Remember,Propose,BreakUp,Claim,Release,UseItem};
struct SocialCommand {SocialCommandKind kind{};int64_t a=0,b=0,value=0;uint32_t bits=0;};   // Remember: a remembers memory `value` about b (b 0 = self)
enum class SocialEventKind:uint8_t {BecameFriends,BecameRivals,FriendshipEnded,RivalryEnded,Partnered,ProposalRejected,BrokeUp,Claimed,ItemUsedByOther};
struct SocialEvent {SocialEventKind kind{};int64_t a=0,b=0,value=0;};
using MemoryDefs=std::map<int64_t,MemoryDef>;

namespace detail_relations {
inline std::array<int64_t,11> laws(const RelationConfig& c){return {c.familyBonus,c.partnerBonus,c.friendThreshold,c.rivalThreshold,c.hysteresis,c.partnerThreshold,c.friendMood,c.rivalMood,c.partnerMood,c.ownedItemUsedMemory,c.formTicks};}
inline void kinds(fledge::LifeRow& row,const MemoryDefs& d){auto* w=fledge::rowEnd(row,5*d.size());for(const auto& [id,m]:d)fledge::rowWrite(w,id,m.value,m.durationTicks,m.stackLimit,id!=m.id);}
// Whom the memories of a colonist are about and what they are worth.
inline void felt(fledge::LifeRow& row,const MemoryDefs& d,const SocialState& s,int64_t a){if(const auto m=s.memories.find(a);m!=s.memories.end())for(const auto& x:m->second)fledge::rowAdd(row,x.about,d.at(x.def).value);}
}
inline bool valid(const MemoryDefs& d){fledge::LifeRoom room;auto& row=room.row();detail_relations::kinds(row,d);return fledge::soundMemoryKinds(row);}
// The rules are in engine/fledge/relations.fdg.
inline int64_t opinion(const RelationConfig& c,const MemoryDefs& d,const SocialState& s,int64_t a,int64_t b){
    fledge::LifeRoom room;auto& row=room.row();detail_relations::felt(row,d,s,a);uint32_t bits=0;
    if(const auto r=s.relations.find(a);r!=s.relations.end())if(const auto x=r->second.find(b);x!=r->second.end())bits=x->second.bits;
    return fledge::opinionOf(detail_relations::laws(c),bits,row,b);
}
inline int64_t moodOf(const RelationConfig& c,const MemoryDefs& d,const SocialState& s,int64_t a){
    fledge::LifeRoom room;auto &row=room.row(),&bits=room.row();detail_relations::felt(row,d,s,a);
    if(const auto r=s.relations.find(a);r!=s.relations.end())for(const auto& [b,x]:r->second){(void)b;bits.push_back(x.bits);}
    return fledge::moodFrom(detail_relations::laws(c),bits,row);
}
inline std::optional<std::vector<SocialEvent>> stepSocial(const RelationConfig& c,const MemoryDefs& defs,SocialState& state,uint32_t tick,std::span<const SocialCommand> commands){
    std::optional<std::vector<SocialEvent>> events;
    if(!policyTickOk(state.initialized,state.lastTick,tick)||commands.size()>kPolicyMaxCommands)return events;
    fledge::LifeRoom room;auto &known=room.row(),&orders=room.row();detail_relations::kinds(known,defs);fledge::RelationRows now(room);
    now.people.assign(state.colonists.begin(),state.colonists.end());
    for(const auto& [a,list]:state.relations){auto* w=fledge::rowEnd(now.relations,7*list.size());for(const auto& [b,x]:list)fledge::rowWrite(w,a,b,x.bits,x.aboveSince,x.belowSince,x.above,x.below);}
    for(const auto& [a,list]:state.memories){auto* w=fledge::rowEnd(now.memories,4*list.size());for(const auto& x:list)fledge::rowWrite(w,a,x.def,x.about,x.expires);}
    {auto* w=fledge::rowEnd(now.owners,2*state.owners.size());for(const auto& [thing,who]:state.owners)fledge::rowWrite(w,thing,who);}
    {auto* w=fledge::rowEnd(orders,5*commands.size());for(const auto& x:commands)fledge::rowWrite(w,int64_t(x.kind),x.a,x.b,x.value,x.bits);}
    fledge::SocietyRow out;std::array<int32_t,6> sizes{};
    if(!fledge::stepRelations(detail_relations::laws(c),known,now,tick,orders,out,sizes))return events;
    const auto people=out.part(sizes[0]),relations=out.part(sizes[1]),memories=out.part(sizes[2]),owners=out.part(sizes[3]),told=out.part(sizes[4]);
    if(!std::ranges::equal(people,now.people))state.colonists=std::set<int64_t>(people.begin(),people.end());
    if(!std::ranges::equal(relations,now.relations)){state.relations.clear();
        for(std::size_t i=0;i<relations.size();){const auto a=relations[i];auto& list=state.relations.emplace_hint(state.relations.end(),a,std::map<int64_t,Relation>{})->second;
            for(;i<relations.size()&&relations[i]==a;i+=7){const auto* r=&relations[i];list.emplace_hint(list.end(),r[1],Relation{uint32_t(r[2]),uint32_t(r[3]),uint32_t(r[4]),r[5]!=0,r[6]!=0});}}}
    if(!std::ranges::equal(memories,now.memories)){state.memories.clear();
        for(std::size_t i=0;i<memories.size();){const auto a=memories[i];auto& list=state.memories.emplace_hint(state.memories.end(),a,std::vector<Memory>{})->second;
            for(;i<memories.size()&&memories[i]==a;i+=4)list.push_back({memories[i+1],memories[i+2],uint32_t(memories[i+3])});}}
    if(!std::ranges::equal(owners,now.owners)){state.owners.clear();for(std::size_t i=0;i<owners.size();i+=2)state.owners.emplace_hint(state.owners.end(),owners[i],owners[i+1]);}
    state.lastTick=tick;state.initialized=true;auto& ev=events.emplace();ev.reserve(told.size()/4);
    for(std::size_t i=0;i<told.size();i+=4)ev.push_back({SocialEventKind(told[i]),told[i+1],told[i+2],told[i+3]});
    return events;
}
inline void io(Archive& a,Memory& m){a(m.def,m.about,m.expires);}
inline void io(Archive& a,Relation& r){a(r.bits,r.aboveSince,r.belowSince,r.above,r.below);}
inline void io(Archive& a,SocialState& s){std::vector<int64_t> c(s.colonists.begin(),s.colonists.end());a(s.relations,s.memories,s.owners,c,s.lastTick,s.initialized);s.colonists=std::set<int64_t>(c.begin(),c.end());}
inline uint16_t stateKind(const SocialState&){return 210;}
inline bool valid(const SocialState& s){if(!s.colonists.empty()&&*s.colonists.begin()<=0)return false;for(auto& [i,o]:s.owners)if(i<=0||!s.colonists.contains(o))return false;
    for(auto& [a,m]:s.relations){if(!s.colonists.contains(a))return false;for(auto& [b,r]:m)if(!s.colonists.contains(b)||a==b)return false;}return true;}
}
