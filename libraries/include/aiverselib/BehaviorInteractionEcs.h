#pragma once
#include <aiverselib/BehaviorEnvironmentEcs.h>
#include <limits>
#include <set>

namespace aiverse::lib {

// Lease references are owned by the project interaction owner; occupancy
// itself remains in its one existing ReservationBook. The scope is a bounded
// cleanup index, not another source of capacity. It retains dead handles
// until the owner barrier, so despawn does not leak tickets.
struct AiInteractionLease {
    AiSmartLeaseRef ref;
    Entity object{kNullEntity};
    std::uint64_t action{},revision{};
    std::uint32_t acquiredTick{},expiresAt{}; // exclusive tick
};
struct AiInteractionLeaseScope {std::vector<AiInteractionLease> leases;};
inline constexpr std::size_t aiInteractionLeaseLimit=4096;
inline std::optional<std::int64_t> aiInteractionOwnerId(Entity actor){
    if(!actor.valid()||actor.packed()>=std::uint64_t(INT64_MAX))return {};
    return static_cast<std::int64_t>(actor.packed()+1);
}
inline bool validAiInteractionScope(const AiInteractionLeaseScope& scope){
    if(scope.leases.size()>aiInteractionLeaseLimit)return false;
    std::int64_t previous=0;
    std::set<std::uint64_t> actors;
    for(const auto& l:scope.leases){
        const auto id=aiInteractionOwnerId(l.ref.actor);
        if(!id||*id!=l.ref.owner||l.ref.ticket<=previous||l.ref.capacityKey<=0||
           !l.ref.slot.valid()||!l.object.valid()||!l.action||
           l.expiresAt<=l.acquiredTick||!actors.insert(l.ref.actor.packed()).second)return false;
        previous=l.ref.ticket;
    }
    return true;
}
inline void io(Archive& a,AiInteractionLeaseScope& scope){
    if(a.writing()&&!validAiInteractionScope(scope)){a.fail();return;}
    std::uint32_t count=static_cast<std::uint32_t>(scope.leases.size());a(count);
    if(!a.ok()||count>aiInteractionLeaseLimit){a.fail();return;}
    if(!a.writing())scope.leases.assign(count,{});
    for(auto& l:scope.leases)
        a(l.ref.ticket,l.ref.owner,l.ref.capacityKey,l.ref.actor,l.ref.slot,
          l.object,l.action,l.revision,l.acquiredTick,l.expiresAt);
    if(!validAiInteractionScope(scope))a.fail();
}
inline bool aiInteractionTicketMatches(const systems::ReservationBook& book,const AiInteractionLease& lease){
    const auto it=book.tickets.find(lease.ref.ticket);
    return it!=book.tickets.end()&&it->second.owner==lease.ref.owner&&
        it->second.amounts.size()==1&&it->second.amounts.contains(lease.ref.capacityKey)&&
        it->second.amounts.at(lease.ref.capacityKey)==1;
}
inline bool aiInteractionScopeMatches(const systems::ReservationBook& book,const AiInteractionLeaseScope& scope){
    if(!validAiInteractionScope(scope))return false;
    for(const auto& lease:scope.leases)
        if(book.tickets.contains(lease.ref.ticket)&&!aiInteractionTicketMatches(book,lease))return false;
    return true;
}
// Use only at the existing reservation owner's deterministic command barrier.
// The ticket is allocated by that owner. No duplicate or unrelated ticket is
// adopted. A single actor can hold one lease within the explicit scope.
template<class Authorize>
systems::ReserveResult acquireAiInteractionLease(const World& world,systems::ReservationBook& book,
    const systems::Quantities& capacity,AiInteractionLeaseScope& scope,
    Entity actor,Entity slot,Entity expectedObject,std::uint64_t expectedAction,
    std::int64_t ticket,std::uint64_t revision,std::uint32_t tick,std::uint32_t expiresAt,
    Authorize authorize){
    using R=systems::ReserveResult;
    const auto id=aiInteractionOwnerId(actor);
    const auto* c=world.tryGetConst<AiSmartSlotComponent>(slot);
    if(!id||!world.alive(actor)||!c||c->object!=expectedObject||c->action!=expectedAction||
       !world.alive(expectedObject)||ticket<=0||expiresAt<=tick||
       !aiInteractionScopeMatches(book,scope)||scope.leases.size()>=aiInteractionLeaseLimit)return R::Invalid;
    if(book.tickets.contains(ticket)||std::any_of(scope.leases.begin(),scope.leases.end(),
        [&](const auto& l){return l.ref.ticket==ticket||l.ref.actor==actor;}))return R::Conflict;
    // Reserve scope storage before the canonical owner changes occupancy.
    scope.leases.reserve(scope.leases.size()+1);
    const AiInteractionLease lease{{ticket,*id,c->capacityKey,actor,slot},expectedObject,
        expectedAction,revision,tick,expiresAt};
    const auto result=claimEcsSmartSlot(world,actor,slot,book,capacity,ticket,*id,authorize);
    if(result==R::Ok){
        const auto at=std::lower_bound(scope.leases.begin(),scope.leases.end(),ticket,
            [](const auto& l,auto key){return l.ref.ticket<key;});
        scope.leases.insert(at,lease);
    }
    return result;
}
// Exact lease cancellation/finish; never releases another subsystem's ticket.
inline bool releaseAiInteractionLease(systems::ReservationBook& book,AiInteractionLeaseScope& scope,
    Entity actor,std::int64_t ticket){
    if(!aiInteractionScopeMatches(book,scope))return false;
    const auto at=std::lower_bound(scope.leases.begin(),scope.leases.end(),ticket,
        [](const auto& l,auto key){return l.ref.ticket<key;});
    if(at==scope.leases.end()||at->ref.ticket!=ticket||at->ref.actor!=actor)return false;
    const auto result=systems::release(book,ticket,at->ref.owner);
    if(result!=systems::ReserveResult::Ok&&result!=systems::ReserveResult::Missing)return false;
    scope.leases.erase(at);return true;
}
// Run before new claims, even when actors have been destroyed. Revalidate
// slot generation, exact object/action, expiry and actual owner activity.
// Missing reservations are removed idempotently; malformed scopes fail closed.
template<class Keep>
AiSmartCleanupResult reconcileAiInteractionLeases(const World& world,systems::ReservationBook& book,
    AiInteractionLeaseScope& scope,std::uint32_t tick,std::size_t budget,Keep keep){
    if(!budget||budget>aiInteractionLeaseLimit||scope.leases.size()>budget||
       !aiInteractionScopeMatches(book,scope))return {};
    std::vector<AiSmartLeaseRef> refs;refs.reserve(scope.leases.size());
    for(const auto& l:scope.leases)refs.push_back(l.ref);
    const auto result=cleanupAiSmartReservations(world,book,refs,budget,
        [&](const AiSmartLeaseRef& ref,Entity object,std::uint64_t action){
            const auto at=std::lower_bound(scope.leases.begin(),scope.leases.end(),ref.ticket,
                [](const auto& l,auto key){return l.ref.ticket<key;});
            return at!=scope.leases.end()&&at->ref.ticket==ref.ticket&&at->object==object&&
                at->action==action&&tick>=at->acquiredTick&&tick<at->expiresAt&&keep(*at);
        });
    if(result.valid)std::erase_if(scope.leases,[&](const auto& l){return !book.tickets.contains(l.ref.ticket);});
    return result;
}
} // namespace aiverse::lib
