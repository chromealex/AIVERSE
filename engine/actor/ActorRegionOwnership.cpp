// Opt-in authoritative region ownership for world-space actor ECS.
// Runs after gameplay movement; never reads render-camera observers.
#include "ActorModule.h"
#include "engine/mechanics/world/RegionOwners.h"
#include "engine/mechanics/world/RegionOwnershipDiagnostics.h"
#include <algorithm>
#include <stdexcept>
#include <utility>
#include <vector>

namespace nemi::actor {
namespace {
// Derived World resources: they follow rollback snapshots, are absent from native
// disk schemas, and are rebuilt by the compatibility pass after disk load.
struct RegionIdentityIndex {std::vector<world::RegionOwners::Pair> ties;}; // handle, id
struct RegionSeatIndex {std::vector<world::RegionOwners::Pair> seats;};    // handle, car
}

bool ActorHost::reportRegionChange(Simulation& sim,Entity entity,
                                    world::RegionDirtyKind kind) {
    auto& ecs=sim.world();
    const auto* queue=ecs.resourceConst<world::RegionDirtyQueue>();
    if(!queue)return true;
    if(!entity.valid() || entity.packed()==UINT64_MAX)return false;
    const uint64_t notificationKey=entity.packed()+1;
    if(!queue->entries.contains(notificationKey) &&
       queue->entries.size()>=world::RegionDirtyQueue::kMaxEntries)return false;
    return ecs.resource<world::RegionDirtyQueue>()->mark(entity,kind);
}

bool ActorHost::reportRegionMoveIfCrossed(Simulation& sim,Entity entity) {
    const World& view=sim.world();
    const auto* ledger=view.resourceConst<world::RegionEntityLedger>();
    if(!ledger)return true; // no W1 opt-in
    if(!view.alive(entity))return false;
    const auto* tag=view.tryGetConst<world::RegionStableIdentity>(entity);
    if(!tag || !tag->id)return false;
    const auto* record=ledger->find(tag->id);
    if(!record || !record->live)return false;
    const auto pos=regionPositionReader()(view,entity);
    if(!pos)return false;
    if(world::SpatialWorld(32).cell(*pos)==record->owner)return true;
    return reportRegionChange(sim,entity,world::RegionDirtyKind::Move);
}

std::vector<uint32_t> ActorHost::portableDerivedResourceTypes(){
    return {nemi::detail::componentTypeId<RegionIdentityIndex>(),nemi::detail::componentTypeId<RegionSeatIndex>(),
        nemi::detail::componentTypeId<world::RegionOwnershipDiagnostics>(),nemi::detail::componentTypeId<world::SimulationLodDiagnostics>(),nemi::detail::componentTypeId<CharacterIndex>()};
}

void ActorHost::invalidateRegionOwnershipCaches(Simulation& sim) {
    admittedRegionMoves_.clear();
    navigationCollisionRevision_=UINT64_MAX;
    navigationReadinessError_.clear();
    collisionAdmissionError_.clear();
    auto& ecs=sim.world();
    ecs.eraseResource<RegionSeatIndex>();
    ecs.eraseResource<RegionIdentityIndex>();
    ecs.eraseResource<world::RegionOwnershipDiagnostics>();
    ecs.eraseResource<world::SimulationLodDiagnostics>();
    ecs.resetComponentChanges<CharacterBody>();
    ecs.resetComponentChanges<Vehicle>();
    ecs.resetComponentChanges<Loot>();
    ecs.resetComponentChanges<Projectile>();
}

SystemAccess ActorHost::regionOwnershipAccess() {
    return SystemAccess::named("actor.regionOwnership")
        .read<CharacterBody, CharacterId, Vehicle, Loot, Projectile, vehicles::VehicleDrive,
              vehicles::VehicleOccupant, world::RegionDormant, world::RegionDormantAnchor>()
        .write<world::RegionStableIdentity>().readResource<CharacterIndex>()
        .writeResource<world::RegionEntityLedger, world::RegionDirtyQueue, RegionIdentityIndex,
                       RegionSeatIndex, world::RegionOwnershipDiagnostics>().changesStructure();
}

void ActorHost::synchronizeRegionOwnership(Simulation& sim) {
    auto& ecs=sim.world();
    const World& view=ecs;
    const auto* ledger=view.resourceConst<world::RegionEntityLedger>();
    if(!ledger)return;
    // Enable lazily, including after native restore. The compatibility scan
    // below bootstraps ownership even when no journal history exists.
    const bool journalReady=view.componentChangesTracked<CharacterBody>() &&
        view.componentChangesTracked<Vehicle>() && view.componentChangesTracked<Loot>() &&
        view.componentChangesTracked<Projectile>();
    ecs.trackComponentChanges<CharacterBody>();
    ecs.trackComponentChanges<Vehicle>();
    ecs.trackComponentChanges<Loot>();
    ecs.trackComponentChanges<Projectile>();
    const auto position=regionPositionReader();
    const world::SpatialWorld grid(32);
    const auto* dirty=view.resourceConst<world::RegionDirtyQueue>();
    const auto bodyChanges=view.peekComponentChanges<CharacterBody>();
    const auto vehicleChanges=view.peekComponentChanges<Vehicle>();
    const auto lootChanges=view.peekComponentChanges<Loot>();
    const auto projectileChanges=view.peekComponentChanges<Projectile>();
    world::RegionOwners now;
    now.overflow=bodyChanges.overflow || vehicleChanges.overflow || lootChanges.overflow || projectileChanges.overflow;
    // Dirty notifications carry runtime handles, never durable IDs. The
    // previous derived index maps destruction notifications after tags vanish.
    const auto* previousIdentity=view.resourceConst<RegionIdentityIndex>();
    const auto* previousSeats=view.resourceConst<RegionSeatIndex>();
    if(previousIdentity)now.hadTies=&previousIdentity->ties;
    if(previousSeats)now.hadSeats=&previousSeats->seats;
    // Explicit opt-in contract: all canonical writes must use tracked World APIs
    // or report dirty events. Never enable for vehicle graphs yet.
    const bool soloCharacters=streamManifest_.getBool("regionDirtyOnlySolo");
    const bool strict=streamManifest_.getBool("strictRegionJournalAudit");
    now.onlyChanges=journalReady && !now.overflow && dirty && previousIdentity &&
        (streamManifest_.getBool("regionDirtyOnlyLoot") || soloCharacters) && !strict &&
        (soloCharacters || (view.countExisting<CharacterBody>()==0 && bodyChanges.entities.empty())) &&
        view.countExisting<Vehicle>()==0 && vehicleChanges.entities.empty() &&
        view.countExisting<Projectile>()==0 && projectileChanges.entities.empty() &&
        previousSeats && previousSeats->seats.empty();
    now.audit=strict && journalReady && !now.overflow;
    for(const auto* changes:{&bodyChanges,&vehicleChanges,&lootChanges,&projectileChanges})
        now.marks.insert(now.marks.end(),changes->entities.begin(),changes->entities.end());
    if(dirty)for(const auto& [id,flags]:dirty->entries) { (void)flags; now.marks.push_back(id-1); }
    std::sort(now.marks.begin(),now.marks.end());
    now.marks.erase(std::unique(now.marks.begin(),now.marks.end()),now.marks.end());

    auto track=[&](Entity e) {
        const auto pos=position(view,e);
        if(!pos)throw std::logic_error("regionOwnership: missing actor position");
        world::RegionOwners::Thing t{e.packed(),0,0,5,grid.cell(*pos),uint8_t(view.has<world::RegionDormant>(e))};
        if(const auto* tag=view.tryGetConst<world::RegionStableIdentity>(e))t.id=t.key=tag->id,t.rank=0;
        else if(const auto* id=view.tryGetConst<CharacterId>(e))t.key=id->slot,t.rank=1;
        else if(const auto* car=view.tryGetConst<Vehicle>(e))t.key=car->id,t.rank=2;
        else if(const auto* loot=view.tryGetConst<Loot>(e))t.key=loot->id,t.rank=3;
        else if(const auto* shot=view.tryGetConst<Projectile>(e))t.key=shot->id,t.rank=4;
        now.things.push_back(t);
    };
    if(now.onlyChanges) {
        for(const auto packed:now.marks) {
            const auto e=Entity::fromPacked(packed);
            if(view.alive(e) && (view.has<Loot>(e) || (soloCharacters && view.has<CharacterBody>(e))))track(e);
            // Parked (residency) entities lose Loot but stay live in the ledger.
            else if(!(view.alive(e) && view.has<world::RegionDormant>(e)))now.lost.push_back(packed);
        }
    } else {
        view.eachExistingConst<CharacterBody>([&](Entity e,const CharacterBody&) {if(view.alive(e))track(e);});
        view.eachExistingConst<Vehicle>([&](Entity e,const Vehicle&) {if(view.alive(e))track(e);});
        view.eachExistingConst<Loot>([&](Entity e,const Loot&) {if(view.alive(e))track(e);});
        view.eachExistingConst<Projectile>([&](Entity e,const Projectile&) {if(view.alive(e))track(e);});
        // Parked entities (residency) have no tracked component but stay live:
        // they keep their ledger owner and identity until woken or retired.
        view.eachExistingConst<world::RegionDormant>([&](Entity e,const world::RegionDormant&) {
            const auto* tag=view.tryGetConst<world::RegionStableIdentity>(e);
            if(!tag)throw std::logic_error("regionOwnership: invalid parked entity identity");
            now.parked.push_back({e.packed(),tag->id});
        });
    }
    // Occupied vehicles are one atomic ownership graph. Legacy arcade seats
    // use CharacterBody.vehicle + Vehicle.driver; typed vehicles use the one
    // shared VehicleDrive/VehicleOccupant model and the existing seat adapter.
    view.eachExistingConst<CharacterBody>([&](Entity passenger,const CharacterBody& body) {
        if(body.vehicle && view.alive(passenger))now.riders.push_back({passenger.packed(),body.vehicle});
    });
    const auto cars=vehicleEntities(sim);
    for(const Entity car:cars) {
        const auto* v=view.tryGetConst<Vehicle>(car);
        if(!v)throw std::logic_error("regionOwnership: invalid or duplicate car id");
        world::RegionOwners::Ride ride{car.packed(),v->id,0,grid.cell(v->pos),int32_t(now.members.size()),0,view.has<vehicles::VehicleDrive>(car)};
        if(ride.typed) {
            world::VehicleRegionGroup gathered;
            std::string error;
            if(!vehicleRegionGroup(sim,car,gathered,&error))
                throw std::logic_error("regionOwnership: invalid car seats: "+error);
            for(const Entity e:gathered.members)now.members.push_back(e.packed());
            ride.count=int32_t(gathered.members.size());
        }else if(v->driver) {
            if(v->driver>characterCount(sim))throw std::logic_error("regionOwnership: bad driver slot");
            const Entity driver=characterEntity(sim,v->driver);
            if(!view.alive(driver))throw std::logic_error("regionOwnership: missing driver");
            ride.driver=driver.packed()+1;
        }
        now.cars.push_back(ride);
    }
    if(streamManifest_.getBool("async"))now.ready=[&](size_t car) {
        const Vec3 pos=view.tryGetConst<Vehicle>(cars[car])->pos;
        const world::Bounds required{pos-Vec3{2_fx,2_fx,2_fx},pos+Vec3{2_fx,2_fx,2_fx}};
        return streamedCollision_ && streamedCollision_->covers(required);
    };

    // Exclusive simulation-thread transaction; only changed records are saved.
    world::RegionEntityLedger::Transaction staged(*ecs.resource<world::RegionEntityLedger>());
    now.reconcile(staged);
    struct NewIdentityRollback {
        World& ecs;
        std::vector<Entity> entities;
        bool committed=false;
        ~NewIdentityRollback() {
            if(!committed)for(auto it=entities.rbegin();it!=entities.rend();++it)
                ecs.remove<world::RegionStableIdentity>(*it);
        }
    } rollback{ecs,{},false};
    // New ids stand in order. One that another entity wears, though the ledger never gave it, cannot be used.
    std::vector<world::RegionEntityId> fresh;
    for(const auto& t:now.things)if(t.rank)fresh.push_back(t.id);
    if(!fresh.empty())view.eachExistingConst<world::RegionStableIdentity>([&](Entity,const world::RegionStableIdentity& tag) {
        if(std::binary_search(fresh.begin(),fresh.end(),tag.id))throw std::logic_error("regionOwnership: cannot allocate actor identity");
    });
    for(const auto& t:now.things) {
        const Entity e=Entity::fromPacked(t.who);
        if(!t.rank)continue;
        rollback.entities.push_back(e);
        ecs.add<world::RegionStableIdentity>(e,world::RegionStableIdentity{t.id});
    }
    // The full reconciliation covered all canonical writers, including raw
    // pools and overflow. Drain only after successful reconciliation.
    // Do not convert conservative mutable accesses into persisted dirty flags:
    // that would change checksums based on non-authoritative access patterns.
    // ACK after successful authoritative reconciliation; failures keep
    // pending observations for retry/rollback.
    if(dirty && !dirty->entries.empty()) {
        const size_t count=dirty->entries.size();
        if(count>UINT64_MAX-dirty->acknowledged)
            throw std::logic_error("regionOwnership: dirty ACK overflow");
        auto* queue=ecs.resource<world::RegionDirtyQueue>();
        queue->acknowledged+=count;
        queue->entries.clear();
    }
    staged.commit();
    rollback.committed=true;
    const world::RegionOwnershipDiagnostics diagnostics{
        now.things.size(),cars.size(),now.candidateCars,now.pendingGroups,
        now.uncoveredSolo,now.uncoveredGroups,now.uncoveredLifecycle,now.overflow,now.onlyChanges};
    // Avoid replacing the derived resources on ticks with unchanged membership.
    const bool sameTies=previousIdentity && previousIdentity->ties==now.ties, sameSeats=previousSeats && previousSeats->seats==now.seats;
    if(!sameTies)ecs.setResource<RegionIdentityIndex>(RegionIdentityIndex{std::move(now.ties)});
    if(!sameSeats)ecs.setResource<RegionSeatIndex>(RegionSeatIndex{std::move(now.seats)});
    ecs.setResource<world::RegionOwnershipDiagnostics>(diagnostics);
    (void)ecs.drainComponentChanges<CharacterBody>();
    (void)ecs.drainComponentChanges<Vehicle>();
    (void)ecs.drainComponentChanges<Loot>();
    (void)ecs.drainComponentChanges<Projectile>();
}
} // namespace nemi::actor
