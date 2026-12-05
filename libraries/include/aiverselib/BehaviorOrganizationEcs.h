#pragma once
#include <aiverselib/BehaviorOrganization.h>
#include <aiverselib/BehaviorGroupEcs.h>
#include <aiverselib/BehaviorEcs.h>

namespace aiverse::lib {
struct AiOrganizationComponent {
    AiOrganization organization;
    AiOfficeProposal proposal;
    std::uint64_t observedRevision{},organizationRevision{};
    std::uint32_t tick{};
    bool sampled{};
};
inline bool validAiOrganizationComponent(const AiOrganizationComponent& c){
    const auto& p=c.proposal;
    if(!validAiOrganization(c.organization)||c.organizationRevision>c.organization.revision||
        static_cast<unsigned>(p.status)>static_cast<unsigned>(AiGroupStatus::Complete))return false;
    if(!c.sampled&&(c.observedRevision||c.organizationRevision||c.tick||p.status!=AiGroupStatus::Invalid))return false;
    return p.status==AiGroupStatus::Complete?findAiOffice(c.organization,p.office)!=nullptr:(!p.office&&!p.member);
}
inline void io(Archive& a,AiOrganizationComponent& c){
    if(a.writing()&&!validAiOrganizationComponent(c)){a.fail();return;}
    auto& o=c.organization;
    a(o.revision,o.lastTick);
    std::uint32_t n=static_cast<std::uint32_t>(o.offices.size());a(n);
    if(!a.ok()||!n||n>aiOfficeLimit){a.fail();return;}
    if(!a.writing())o.offices.resize(n);
    for(auto& row:o.offices)a(row.id,row.parent,row.permissions,row.delegable,row.occupant,row.filled);
    n=static_cast<std::uint32_t>(o.delegations.size());a(n);
    if(!a.ok()||n>aiDelegationLimit){a.fail();return;}
    if(!a.writing())o.delegations.resize(n);
    for(auto& row:o.delegations)a(row.from,row.to,row.permissions,row.expiresAt);
    auto& p=c.proposal;
    a(p.status,p.office,p.member,c.observedRevision,c.organizationRevision,c.tick,c.sampled);
    if(!a.ok()||!validAiOrganizationComponent(c))a.fail();
}
inline void registerAiOrganizationComponent(Simulation& sim){
    sim.registerPersistentComponent<AiOrganizationComponent>("ai.organization.governance",1);
}
// Organization scope is the existing shared blackboard entity. Every member
// is checked against its canonical reference and current entity generation.
// A live chain is required; a vacant/departed superior invalidates authority.
inline bool liveAiOfficeChain(const World& world,Entity group,const AiOrganization& o,const AiOffice& office){
    const AiOffice* p=&office;
    for(std::size_t depth=0;p&&depth<aiOfficeLimit;++depth){
        if(!p->filled||!aiGroupMember(world,group,Entity::fromPacked(p->occupant)))return false;
        if(!p->parent)return true;
        p=findAiOffice(o,p->parent);
    }
    return false;
}
inline bool hasAiOrganizationAuthority(const World& world,Entity group,Entity actor,
    std::uint64_t permission,std::uint64_t now){
    const auto* c=world.tryGetConst<AiOrganizationComponent>(group);
    if(!permission||!c||!validAiOrganizationComponent(*c)||!aiGroupMember(world,group,actor))return false;
    const auto& o=c->organization;
    for(const auto& office:o.offices)if(office.filled&&office.occupant==actor.packed())
        return liveAiOfficeChain(world,group,o,office)&&
            (aiOfficeAuthority(o,office.id,now)&permission)==permission;
    return false;
}
// Explicit trusted governance owner changes appointments at its lifecycle
// barrier. No implicit hiring, ownership transfer or Task/Reservation edits.
template<class Authorize>
bool setAiOrganizationOffice(Simulation& sim,Entity group,std::uint64_t revision,std::uint32_t office,
    std::optional<Entity> member,Authorize authorize){
    auto& w=sim.world();const World& read=w;
    const auto* c=read.tryGetConst<AiOrganizationComponent>(group);
    if(!c||!read.alive(group)||!read.tryGetConst<AiBlackboardComponent>(group)||
        (member&&!aiGroupMember(read,group,*member))||
        !authorize(read,group,office,member,revision))return false;
    auto staged=c->organization;
    if(!appointAiOffice(staged,revision,office,member?std::optional<std::uint64_t>(member->packed()):std::nullopt,sim.tick()))return false;
    auto* out=w.tryGet<AiOrganizationComponent>(group);
    if(!out)return false;
    out->organization=std::move(staged);return true;
}
template<class Authorize>
bool setAiOrganizationDelegation(Simulation& sim,Entity group,Entity issuer,std::uint64_t revision,
    std::uint32_t from,std::uint32_t to,std::uint64_t rights,std::uint64_t ttl,Authorize authorize){
    auto& w=sim.world();const World& read=w;
    const auto* c=read.tryGetConst<AiOrganizationComponent>(group);
    if(!c||!validAiOrganizationComponent(*c))return false;
    const auto& o=c->organization;
    const auto* a=findAiOffice(o,from);const auto* b=findAiOffice(o,to);
    if(!a||!b||!a->filled||a->occupant!=issuer.packed()||!liveAiOfficeChain(read,group,o,*b)||
        !authorize(read,group,issuer,from,to,rights,ttl,revision))return false;
    auto staged=o;
    if(!delegateAiOffice(staged,revision,from,to,rights,sim.tick(),ttl))return false;
    auto* out=w.tryGet<AiOrganizationComponent>(group);
    if(!out)return false;
    out->organization=std::move(staged);return true;
}
template<class Authorize>
bool clearAiOrganizationDelegation(Simulation& sim,Entity group,std::uint64_t revision,
    std::uint32_t from,std::uint32_t to,Authorize authorize){
    auto& w=sim.world();const World& read=w;
    const auto* c=read.tryGetConst<AiOrganizationComponent>(group);
    if(!c||!authorize(read,group,from,to,revision))return false;
    auto staged=c->organization;
    if(!revokeAiOfficeDelegation(staged,revision,from,to,sim.tick()))return false;
    auto* out=w.tryGet<AiOrganizationComponent>(group);
    if(!out)return false;
    out->organization=std::move(staged);return true;
}
// Use after the canonical shared budget; the project samples suitable
// candidates from authorized membership and competency owners.
template<class Authorize>
AiGroupStatus evaluateAiOrganization(Simulation& sim,Entity group,std::uint64_t observedRevision,
    std::uint32_t office,std::span<const AiOfficeCandidate> candidates,std::uint16_t margin,
    std::uint32_t budget,Authorize authorize){
    auto& w=sim.world();const World& read=w;const auto tick=sim.tick();
    const auto* c=read.tryGetConst<AiOrganizationComponent>(group);
    const auto* p=read.tryGetConst<AiBudgetParticipant>(group);
    if(!c||!validAiOrganizationComponent(*c)||!p||p->revision!=observedRevision||p->sampleTick!=tick||
        candidates.size()>aiGroupMemberLimit||!budget||budget>131072)return AiGroupStatus::Invalid;
    if(!read.resourceConst<AiSharedBudget>()||!consumeAiChannel(w,group,tick,AiChannel::Organization,budget))
        return AiGroupStatus::BudgetExceeded;
    for(const auto& row:candidates)
        if(!aiGroupMember(read,group,Entity::fromPacked(row.member)))return AiGroupStatus::Invalid;
    const auto revision=c->organization.revision;
    AiOfficeProposal proposal;
    if(authorize(read,group,office,candidates,revision))
        proposal=proposeAiOffice(c->organization,office,candidates,margin,budget);
    auto* out=w.tryGet<AiOrganizationComponent>(group);
    if(!out)return AiGroupStatus::Invalid;
    out->proposal=proposal;out->observedRevision=observedRevision;out->organizationRevision=revision;
    out->tick=tick;out->sampled=true;return proposal.status;
}
// Existing action gate fences the autonomous appointment. The owner callback
// is a read-only final admission predicate; no callback mutates live state.
template<class Authorize>
AiChannelAdmission dispatchAiOrganization(Simulation& sim,Entity group,Authorize authorize){
    auto& w=sim.world();const World& read=w;const auto tick=sim.tick();
    const auto* c=read.tryGetConst<AiOrganizationComponent>(group);
    const auto* p=read.tryGetConst<AiBudgetParticipant>(group);
    if(!c||!p||!validAiOrganizationComponent(*c)||!c->sampled||c->tick!=tick||
        c->observedRevision!=p->revision||c->organizationRevision!=c->organization.revision||
        c->proposal.status!=AiGroupStatus::Complete||
        !evaluatedAiChannel(read,group,tick,AiChannel::Organization))return AiChannelAdmission::Stale;
    const auto proposal=c->proposal;
    const auto member=Entity::fromPacked(proposal.member);const auto revision=p->revision;
    if(!aiGroupMember(read,group,member))return AiChannelAdmission::Stale;
    auto staged=c->organization;
    if(!appointAiOffice(staged,c->organizationRevision,proposal.office,proposal.member,tick))return AiChannelAdmission::Stale;
    auto* out=w.tryGet<AiOrganizationComponent>(group);
    auto* gate=w.tryGet<AiDispatchComponent>(group);
    if(!out||!gate)return AiChannelAdmission::Stale;
    return admitAiChannelProposal(gate->stamp,{AiChannel::Organization,proposal.office,{tick,revision}},
        {tick,revision},[&](AiChannel,std::uint64_t){
            if(!authorize(read,group,proposal))return false;
            out->organization=std::move(staged);return true;
        });
}
// Group matching remains advisory. The actual task owner must independently
// check eligibility, ownership, task availability and its own claim API.
inline bool aiOrganizationTaskAdvice(const Simulation& sim,Entity group,Entity issuer,
    Entity worker,std::uint64_t task,std::uint64_t permission){
    if(!task||!hasAiOrganizationAuthority(sim.world(),group,issuer,permission,sim.tick())||
        !aiGroupMember(sim.world(),group,worker))return false;
    const auto plan=readAiGroupPlan(sim,worker);
    return plan&&std::any_of(plan->assignments.begin(),plan->assignments.end(),
        [&](const auto& a){return a.member==worker.packed()&&a.task==task;});
}
} // namespace aiverse::lib
