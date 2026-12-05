#pragma once
#include <aiverselib/BehaviorGroup.h>

namespace aiverse::lib {

// Governance is separate from spatial Parent, group advice and task leases.
// Office IDs are authored; occupant IDs are packed generation-safe Entities
// at the ECS boundary. A filled flag makes packed ID zero unambiguous.
inline constexpr std::size_t aiOfficeLimit=64,aiDelegationLimit=64;
struct AiOffice {
    std::uint32_t id{},parent{};
    std::uint64_t permissions{},delegable{},occupant{};
    bool filled{};
};
struct AiOfficeDelegation {
    std::uint32_t from{},to{};
    std::uint64_t permissions{},expiresAt{};
};
struct AiOrganization {
    std::uint64_t revision{},lastTick{};
    std::vector<AiOffice> offices; // ascending office ID
    std::vector<AiOfficeDelegation> delegations; // ascending (from,to)
};
inline auto aiOfficeAt(const AiOrganization& o,std::uint32_t id){
    return std::lower_bound(o.offices.begin(),o.offices.end(),id,
        [](const auto& a,auto key){return a.id<key;});
}
inline const AiOffice* findAiOffice(const AiOrganization& o,std::uint32_t id){
    const auto it=aiOfficeAt(o,id);
    return it!=o.offices.end()&&it->id==id?&*it:nullptr;
}
inline auto aiDelegationKey(const AiOfficeDelegation& d){return std::pair{d.from,d.to};}
inline bool validAiOrganization(const AiOrganization& o){
    if(o.offices.empty()||o.offices.size()>aiOfficeLimit||o.delegations.size()>aiDelegationLimit||
        (!o.revision&&(o.lastTick||!o.delegations.empty())))return false;
    std::uint32_t previous=0,roots=0;
    for(const auto& office:o.offices){
        if(office.id<=previous||(office.delegable&~office.permissions)||
            (!office.filled&&office.occupant))return false;
        previous=office.id;
        // Topological ID order is required: no cycles, one root.
        if(!office.parent)++roots;
        else if(office.parent>=office.id)return false;
    }
    if(roots!=1)return false;
    for(std::size_t i=0;i<o.offices.size();++i){
        const auto& a=o.offices[i];
        if(a.parent){
            const auto* p=findAiOffice(o,a.parent);
            if(!p||(a.permissions&~p->permissions))return false;
        }
        if(a.filled)for(std::size_t k=0;k<i;++k)
            if(o.offices[k].filled&&o.offices[k].occupant==a.occupant)return false;
    }
    for(std::size_t i=0;i<o.delegations.size();++i){
        const auto& d=o.delegations[i];
        const auto* from=findAiOffice(o,d.from);
        const auto* to=findAiOffice(o,d.to);
        if(!from||!to||!from->filled||!to->filled||to->parent!=from->id||
            !d.permissions||(d.permissions&~from->delegable)||
            (d.permissions&to->permissions)||!d.expiresAt||
            (i&&aiDelegationKey(o.delegations[i-1])>=aiDelegationKey(d)))return false;
    }
    return true;
}
inline bool aiOfficeChainFilled(const AiOrganization& o,const AiOffice& office){
    const AiOffice* p=&office;
    for(std::size_t depth=0;p&&depth<aiOfficeLimit;++depth){
        if(!p->filled)return false;
        if(!p->parent)return true;
        p=findAiOffice(o,p->parent);
    }
    return false;
}
inline std::uint64_t aiOfficeAuthority(const AiOrganization& o,std::uint32_t id,std::uint64_t now){
    if(!validAiOrganization(o)||now<o.lastTick)return 0;
    const auto* office=findAiOffice(o,id);
    if(!office||!aiOfficeChainFilled(o,*office))return 0;
    auto rights=office->permissions;
    for(const auto& d:o.delegations)
        if(d.to==id&&now<d.expiresAt)rights|=d.permissions;
    return rights;
}
// Any appointment change invalidates all temporary delegations conservatively.
// Existing task claims are untouched; their owner handles release/reassignment.
inline bool appointAiOffice(AiOrganization& o,std::uint64_t revision,std::uint32_t id,
    std::optional<std::uint64_t> occupant,std::uint64_t now){
    if(!validAiOrganization(o)||revision!=o.revision||o.revision==UINT64_MAX||now<o.lastTick)return false;
    const auto* office=findAiOffice(o,id);
    if(!office||(office->filled==occupant.has_value()&&(!occupant||office->occupant==*occupant)))return false;
    if(occupant)for(const auto& a:o.offices)
        if(a.id!=id&&a.filled&&a.occupant==*occupant)return false;
    auto& out=o.offices[static_cast<std::size_t>(office-o.offices.data())];
    out.filled=occupant.has_value();out.occupant=occupant.value_or(0);
    o.delegations.clear();o.lastTick=now;++o.revision;return true;
}
inline bool delegateAiOffice(AiOrganization& o,std::uint64_t revision,std::uint32_t from,
    std::uint32_t to,std::uint64_t permissions,std::uint64_t now,std::uint64_t ttl){
    if(!validAiOrganization(o)||revision!=o.revision||o.revision==UINT64_MAX||now<o.lastTick||
        !permissions||!ttl||ttl>UINT64_MAX-now)return false;
    const auto* a=findAiOffice(o,from);const auto* b=findAiOffice(o,to);
    if(!a||!b||b->parent!=from||!aiOfficeChainFilled(o,*b)||
        (permissions&~a->delegable)||(permissions&b->permissions))return false;
    // A delegate may not re-delegate a borrowed right: only authored
    // delegable bits can be granted, never the effective authority mask.
    auto it=std::lower_bound(o.delegations.begin(),o.delegations.end(),std::pair{from,to},
        [](const auto& d,const auto& key){return aiDelegationKey(d)<key;});
    if(it!=o.delegations.end()&&aiDelegationKey(*it)==std::pair{from,to})
        *it={from,to,permissions,now+ttl};
    else{
        if(o.delegations.size()==aiDelegationLimit)return false;
        o.delegations.insert(it,{from,to,permissions,now+ttl});
    }
    o.lastTick=now;++o.revision;return true;
}
inline bool revokeAiOfficeDelegation(AiOrganization& o,std::uint64_t revision,
    std::uint32_t from,std::uint32_t to,std::uint64_t now){
    if(!validAiOrganization(o)||revision!=o.revision||o.revision==UINT64_MAX||now<o.lastTick)return false;
    const auto it=std::lower_bound(o.delegations.begin(),o.delegations.end(),std::pair{from,to},
        [](const auto& d,const auto& key){return aiDelegationKey(d)<key;});
    if(it==o.delegations.end()||aiDelegationKey(*it)!=std::pair{from,to})return false;
    o.delegations.erase(it);o.lastTick=now;++o.revision;return true;
}
struct AiOfficeCandidate {std::uint64_t member{};std::int16_t suitability{};bool eligible{};};
struct AiOfficeProposal {
    AiGroupStatus status{AiGroupStatus::Invalid};
    std::uint32_t office{};
    std::uint64_t member{};
};
// Reuse group coordinator election and its stable ties/hysteresis. One office
// at a time; no replacement of the task matching or membership owner.
inline AiOfficeProposal proposeAiOffice(const AiOrganization& o,std::uint32_t id,
    std::span<const AiOfficeCandidate> candidates,std::uint16_t margin,std::uint32_t budget){
    if(!validAiOrganization(o)||!findAiOffice(o,id)||candidates.size()>aiGroupMemberLimit||
        margin>2000||!budget||budget>131072)return {};
    const auto work=1+o.offices.size()*(o.offices.size()+candidates.size()+1)+
        o.delegations.size()*4+candidates.size();
    if(work>budget)return {AiGroupStatus::BudgetExceeded,0,0};
    const auto* office=findAiOffice(o,id);
    std::array<AiGroupMember,aiGroupMemberLimit> members{};
    for(std::size_t i=0;i<candidates.size();++i){
        const auto& c=candidates[i];
        bool occupied=false;
        for(const auto& a:o.offices)if(a.id!=id&&a.filled&&a.occupant==c.member)occupied=true;
        members[i].id=c.member;members[i].leadership=c.suitability;
        members[i].leaderEligible=c.eligible&&!occupied;
    }
    const auto result=proposeAiGroup(std::span<const AiGroupMember>(members.data(),candidates.size()),{},
        office->filled?std::optional<std::uint64_t>(office->occupant):std::nullopt,margin,1);
    return {result.status,result.status==AiGroupStatus::Complete?id:0,
        result.status==AiGroupStatus::Complete?result.leader:0};
}
} // namespace aiverse::lib
