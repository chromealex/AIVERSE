#include "ActorModule.h"
#include "ActorMap.h"
#include "engine/fledge/Packet.h"
#include "engine/mechanics/world/RegionResidencyConfig.h"
#include "engine/mechanics/LocomotionMap.h"
#include <algorithm>
#include <set>
#include "engine/core/FixedMath.h"
#include <stdexcept>

namespace nemi::actor {
namespace {
void lastStandingIo(Archive& a,LastStandingRun& r) {
    using lib::mechanics::io;
    a(r.enabled);if(!r.enabled)return;
    io(a,r.zone);io(a,r.bombardment);io(a,r.drops);io(a,r.flight);
    uint32_t n=a.count(r.divers.size());if(n>256){a.fail();return;}if(!a.writing())r.divers.resize(n);for(auto& d:r.divers)io(a,d);
    io(a,r.standings);a(r.lastAttacker,r.lastWeapon);
    uint32_t feed=a.count(r.feed.size());if(feed>6){a.fail();return;}if(!a.writing())r.feed.resize(feed);for(auto& e:r.feed)lib::mechanics::io(a,e);
}
}
// Portable resource codec for the canonical match State. This does not alter
// the existing interleaved native match snapshot layout.
void io(Archive& a,State& s) {
    a(s.round,s.winner,s.nextObject,s.match);
    if(!a.ok()||!s.round||!s.nextObject||(a.writing()&&s.history.size()>121)){a.fail();return;}
    uint32_t n=a.count(s.history.size());
    if(!a.ok()||n>121){a.fail();return;}
    if(!a.writing())s.history.resize(n);
    uint32_t previous=0;bool first=true;
    for(auto& frame:s.history){
        a(frame.tick);
        if(!a.ok()||(!first&&frame.tick<=previous)||(a.writing()&&frame.characters.size()>255)){a.fail();return;}
        previous=frame.tick;first=false;
        uint32_t count=a.count(frame.characters.size());
        if(!a.ok()||count>255){a.fail();return;}
        if(!a.writing())frame.characters.resize(count);
        for(size_t i=0;i<frame.characters.size();++i){
            auto& character=frame.characters[i];
            io(a,character);ioMelee(a,character);
            if(!a.ok()||character.slot!=i+1){a.fail();return;}
        }
    }
    lastStandingIo(a,s.lastStanding);
}
void ActorHost::equipInitial(CharacterSnapshot& a) const {
    a.weaponIndex=0;a.owned=config_.mode=="bomb"?1:uint8_t((1u<<config_.weapons.size())-1);
    for(size_t i=0;i<config_.weapons.size();++i){a.storedAmmo[i]=config_.weapons[i].magazine;a.storedReserve[i]=config_.weapons[i].reserve;}
    a.ammo=a.storedAmmo[0];a.reserve=a.storedReserve[0];
    if(config_.systems.enabled)a.bag={{1,2},{3,2},{4,2},{5,2}};
}
// ---------------------------------------------------------------- ECS accessors
size_t ActorHost::characterCount(const Simulation& sim) const {
    const auto* index=sim.world().resourceConst<CharacterIndex>();
    return index?index->bySlot.size():0;
}
Entity ActorHost::characterEntity(const Simulation& sim,uint8_t slot) const {
    const auto* index=sim.world().resourceConst<CharacterIndex>();
    if(!index||slot==0||size_t(slot)>index->bySlot.size())return kNullEntity;
    const Entity e=index->bySlot[size_t(slot-1)];
    return sim.world().alive(e)?e:kNullEntity;
}
CharacterRef ActorHost::character(Simulation& sim,uint8_t slot) const {
    const Entity e=characterEntity(sim,slot);
    if(!e.valid())throw std::out_of_range("actor: no character in slot "+std::to_string(slot));
    return makeCharacterRef<false>(sim.world(),e);
}
ConstCharacterRef ActorHost::character(const Simulation& sim,uint8_t slot) const {
    const Entity e=characterEntity(sim,slot);
    if(!e.valid())throw std::out_of_range("actor: no character in slot "+std::to_string(slot));
    return makeCharacterRef<true>(sim.world(),e);
}
CharacterSnapshot ActorHost::snapshot(const Simulation& sim,uint8_t slot) const { return actor::snapshot(character(sim,slot)); }
std::vector<CharacterSnapshot> ActorHost::snapshots(const Simulation& sim) const {
    std::vector<CharacterSnapshot> out;const size_t n=characterCount(sim);out.reserve(n);
    for(size_t slot=1;slot<=n;++slot)out.push_back(actor::snapshot(character(sim,uint8_t(slot))));
    return out;
}
std::vector<HitPose> ActorHost::livePoses(Simulation& sim) const {
    const World& w=sim.world();const auto* index=w.resourceConst<CharacterIndex>();
    std::vector<HitPose> out;if(!index)return out;out.reserve(index->bySlot.size());
    for(const Entity e:index->bySlot){
        const auto* id=w.tryGetConst<CharacterId>(e);const auto* body=w.tryGetConst<CharacterBody>(e);const auto* health=w.tryGetConst<CharacterHealth>(e);
        if(!id||!body||!health)throw std::logic_error("actor: character components missing");
        out.push_back({id->slot,id->team,id->life,health->health,body->pos,body->crouched,body->prone,health->downed});
    }
    return out;
}
lib::systems::GearLoadout* ActorHost::gear(Simulation& sim,uint8_t slot) const {
    return sim.world().tryGet<lib::systems::GearLoadout>(characterEntity(sim,slot));
}
const LocomotionBody* ActorHost::locomotion(const Simulation& sim,uint8_t slot) const {
    const Entity e=characterEntity(sim,slot);return e.valid()?sim.world().tryGetConst<LocomotionBody>(e):nullptr;
}
const lib::systems::GearLoadout* ActorHost::gear(const Simulation& sim,uint8_t slot) const {
    return sim.world().tryGetConst<lib::systems::GearLoadout>(characterEntity(sim,slot));
}
template<class T> std::vector<Entity> ActorHost::orderedById(const Simulation& sim) const {
    const World& w=sim.world();std::vector<std::pair<uint32_t,Entity>> items;
    w.eachExistingConst<T>([&](Entity e,const T& v){if(w.alive(e))items.push_back({v.id,e});});
    std::sort(items.begin(),items.end(),[](const auto& a,const auto& b){return a.first<b.first;});
    std::vector<Entity> out;out.reserve(items.size());
    for(const auto& item:items)out.push_back(item.second);
    return out;
}
std::vector<Entity> ActorHost::projectileEntities(const Simulation& sim) const { return orderedById<Projectile>(sim); }
std::vector<Entity> ActorHost::lootEntities(const Simulation& sim) const { return orderedById<Loot>(sim); }
std::vector<Entity> ActorHost::vehicleEntities(const Simulation& sim) const { return orderedById<Vehicle>(sim); }
namespace {
template<class T> std::vector<T> values(const World& w,const std::vector<Entity>& entities) {
    std::vector<T> out;out.reserve(entities.size());
    for(const Entity e:entities)out.push_back(*w.tryGetConst<T>(e));
    return out;
}
}
std::vector<Projectile> ActorHost::projectiles(const Simulation& sim) const { return values<Projectile>(sim.world(),projectileEntities(sim)); }
std::vector<Loot> ActorHost::loot(const Simulation& sim) const { return values<Loot>(sim.world(),lootEntities(sim)); }
std::vector<Vehicle> ActorHost::vehicles(const Simulation& sim) const { return values<Vehicle>(sim.world(),vehicleEntities(sim)); }
Entity ActorHost::vehicleEntity(const Simulation& sim,uint32_t id) const {
    Entity found=kNullEntity;if(!id)return found;
    const World& w=sim.world();
    w.eachExistingConst<Vehicle>([&](Entity e,const Vehicle& v){if(v.id==id&&w.alive(e))found=e;});
    return found;
}
void ActorHost::spawnProjectile(Simulation& sim,Projectile projectile) {
    World& w=sim.world();
    if(w.countExisting<Projectile>()>=kMaxProjectiles)throw std::logic_error("Actor projectile limit exceeded at spawn");
    const Entity e=w.create();w.add<Projectile>(e,std::move(projectile));
}
void ActorHost::spawnLoot(Simulation& sim,Loot loot) {
    World& w=sim.world();const Entity e=w.create();w.add<Loot>(e,std::move(loot));
    if(!reportRegionChange(sim,e,world::RegionDirtyKind::Spawn))
        throw std::logic_error("regionOwnership: dirty loot spawn rejected");
}
Entity ActorHost::spawnVehicle(Simulation& sim,Vehicle vehicle) {
    World& w=sim.world();const Entity e=w.create();w.add<Vehicle>(e,std::move(vehicle));
    if(!reportRegionChange(sim,e,world::RegionDirtyKind::Spawn))
        throw std::logic_error("regionOwnership: dirty vehicle spawn rejected");
    return e;
}
void ActorHost::clearProjectiles(Simulation& sim) {
    World& w=sim.world();
    for(const Entity e:projectileEntities(sim))w.destroy(e);
}
void ActorHost::resetLootAndVehicles(Simulation& sim) {
    World& w=sim.world();
    for(const Entity e:lootEntities(sim)) {
        if(!reportRegionChange(sim,e,world::RegionDirtyKind::Retire))
            throw std::logic_error("regionOwnership: dirty loot retire rejected");
        w.destroy(e);
    }
    for(const auto& l:initialLoot_)spawnLoot(sim,l);
    // Vehicles are never created or destroyed after setup: restore their initial values in place
    // (the entity and a typed vehicle's VehicleDrive stay).
    for(const Entity e:vehicleEntities(sim)){
        auto& v=*w.tryGet<Vehicle>(e);
        for(const auto& initial:initialVehicles_)if(initial.id==v.id){
            v=initial;
            if(!reportRegionMoveIfCrossed(sim,e))
                throw std::logic_error("regionOwnership: round car reset dirty report failed");
            break;
        }
    }
}
// ---------------------------------------------------------------- setup
void ActorHost::setup(Simulation& sim,const Json& rules,const Json& map) {
    config_=readConfig(rules);
    if(sim.tickRate()!=config_.tickRate)throw JsonError("actor.tickRate differs from simulation tickRate");
    if(sim.players().empty()||sim.players().size()>config_.maxPlayers)throw JsonError("actor: invalid player count");
    streamedCollision_.reset();streamManifest_=map["world"];
    if(streamManifest_.getBool("async"))world::WorldAssets::parse(streamManifest_);
    collision_.clear();gridColliders_.clear();spawns_.clear();bots_.clear();
    const auto* shared=sim.world().resourceConst<SharedMatch>();
    gridDamageTypes_.assign(config_.weapons.size(),kNoDamageType);
    if(shared)for(size_t i=0;i<config_.weapons.size();++i) {
        const auto& name=config_.weapons[i].damageType;
        if(name.empty())continue;
        const auto it=std::find(shared->damageTypes.begin(),shared->damageTypes.end(),name);
        if(it==shared->damageTypes.end())throw JsonError("actor.weapon.damageType: unknown damage type '"+name+"'");
        gridDamageTypes_[i]=uint16_t(it-shared->damageTypes.begin());
    }
    MapNumbers numbers;
    readMap(fledge::detail::pick<Real>(nemi_fdg_match_walls,nemi_fdg_match_walls_float),fledge::RulesDoc(map["colliders"]),numbers,[&](MapAsk what,int64_t a,int64_t)->bool {
        switch(what) {
        case MapAsk::Known: return collision_.colliders().contains(uint32_t(a));
        case MapAsk::Box: return collision_.add({uint32_t(a),{numbers.at(0),numbers.at(3)}});
        default: return collision_.addTriangle(uint32_t(a),{numbers.at(0),numbers.at(3),numbers.at(6)});
        }
    },shared!=nullptr);
    locomotionMap_=config_.locomotion ? world::LocomotionMap::read(map,collision_) : nullptr;
    auto buildingLoot=buildMapBuildings(map);
    {
        const size_t count=sim.players().size();
        std::vector<int32_t> teams;for(const auto& p:sim.players())teams.push_back(p.team);
        std::vector<Real> places(3*count);std::vector<uint8_t> bots(count);
        using namespace fledge::detail;
        readMap(pick<Real>(nemi_fdg_match_starts,nemi_fdg_match_starts_float),fledge::RulesDoc({&map["spawns"],&map["players"]}),numbers,
            [&](MapAsk,int64_t,int64_t){return collision_.blocked({numbers.at(0),numbers.at(3)});},
            items(std::span<const int32_t>(teams)),value(config_.motor.radius),value(config_.motor.height),value(config_.worldLimit),items(std::span(places)),items(std::span(bots)));
        for(size_t i=0;i<count;++i) {
            spawns_.push_back({places[3*i],places[3*i+1],places[3*i+2]});
            bots_.push_back(bots[i]!=0);
        }
    }
    std::vector<CharacterSnapshot> characters;
    for(size_t i=0;i<spawns_.size();++i) {
        CharacterSnapshot a;a.slot=uint8_t(i+1);a.team=sim.players()[i].team;a.pos=spawns_[i];
        equipInitial(a);characters.push_back(a);
    }
    World& world=sim.world();
    world.setResource<State>();
    // One character entity per player slot, never destroyed during the match.
    CharacterIndex index;
    for(const auto& a:characters){
        const Entity e=world.create();addCharacterComponents(world,e,a);index.bySlot.push_back(e);
        if(config_.locomotion){LocomotionBody l;l.life=a.life;world.add<LocomotionBody>(e,l);}
    }
    world.setResource<CharacterIndex>(std::move(index));
    auto& s=state(sim);
    setupSystems(sim,map);
    if(config_.systems.enabled)for(auto l:buildingLoot)if(world.countExisting<Loot>()<kMaxLoot){l.id=s.nextObject++;spawnLoot(sim,l);}
    setupLastStanding(sim,map);
    if(!config_.gear.empty())for(const Entity e:world.resourceConst<CharacterIndex>()->bySlot)world.add<lib::systems::GearLoadout>(e);
    setupVehicles(sim,map);
    // Explicit, game-independent world capability. No change in the ECS
    // schema or save checksum unless rules.regionOwnership is present.
    // World-space characters and vehicles retain their canonical positions
    // in CharacterBody/Vehicle rather than duplicating them in Transform.
    if(rules.has("regionOwnership")) {
        const Json& ownership=rules["regionOwnership"];
        if(!ownership.isObject())
            throw JsonError("regionOwnership: expected an object");
        (void)world::readRegionResidency(ownership);   // shared key/range validation
        // residency installs the ledger, identity and cold state through the
        // shared RegionLifecycleRuntime; the plain block keeps its old schema.
        if(ownership.has("residency"))setupResidency(sim,ownership["residency"]);
        else {
            world::registerRegionEntityLedger(sim);
            world::registerRegionStableIdentity(sim);
        }
        world::registerRegionMoveRequests(sim);
        world::registerRegionDirtyQueue(sim);
        sim.world().setResource<world::RegionDirtyQueue>(
            world::RegionDirtyQueue{});
        if(!residencyRadius_)
            sim.world().setResource<world::RegionEntityLedger>(
                world::RegionEntityLedger{});
        sim.world().setResource<world::RegionMoveRequests>(
            world::RegionMoveRequests{});
    }
    setupRace(sim,rules,map);
    setupBots(sim,map);
    // Track the final setup state (races may reposition/seat cars). No
    // extra resources or save fields are added without the rules block.
    if(sim.world().resourceConst<world::RegionEntityLedger>())
        sim.addStateRestoredHook([this](Simulation& s){invalidateRegionOwnershipCaches(s);});
    synchronizeRegionOwnership(sim);
    meleeAttacks_.clear();
    if(config_.melee.enabled){
        const auto& m=config_.melee;auto total=m.windup+m.active+m.recovery;
        meleeAttacks_[1]={1,m.windup,m.active,m.recovery,total,m.bufferTicks,{1}};
        if(!lib::mechanics::valid(meleeAttacks_))throw JsonError("actor.melee: invalid attack timing");
    }
    readPeopleRules(sim);
    Hasher hash;hash.str(rules.dump(-1));hash.str(map.dump(-1));if(streamManifest_.getBool("async"))hash.str("world-stream-v1");contentHash_=hash.value();
    sim.setCommandAccess(SystemAccess::named("commands")
        .write<CharacterId, CharacterBody, CharacterHealth, CharacterWeapons,
               CharacterInventory, CharacterControl, CharacterAction, CharacterMelee>()
        .readResource<CharacterIndex>());
    // Destination admission has already completed in readyToStep. Commit
    // authorized region moves ahead of every movement/projectile system.
    if(sim.world().resourceConst<world::RegionMoveRequests>())
        sim.addSystem(SystemAccess::named("actor.regionMoves")
            .read<world::RegionStableIdentity, world::RegionDormant, vehicles::VehicleOccupant>()
            .write<CharacterBody, Vehicle, vehicles::VehicleDrive>()
            .readResource<CharacterIndex, world::RegionEntityLedger>()
            .writeResource<world::RegionMoveRequests, world::RegionDirtyQueue>(),[](Simulation& s){
            host(s).applyRegionMoves(s);
        });
    // Stage order: programmed projectiles, ordinary projectiles (bullets, grenades, smoke), then the
    // match / lastStanding / character tick. Immediate hits of the projectile stages precede everything else.
    // Both simulation stages may resolve a character event through the same mutable
    // CharacterRef and create or retire entities. Keep their event order explicit.
    SystemAccess actorAccess;
    declareCharacters(actorAccess);
    if(sim.world().resourceConst<GridHits>()) {
        actorAccess.writeResource<GridHits>();
        sim.addSystem(SystemAccess::named("actor.gridColliders").include(actorAccess),[](Simulation& s){host(s).syncGridColliders(s);});
    }
    sim.addSystem(SystemAccess::named("actor.projectilePrograms").include(actorAccess),[](Simulation& s) {
        ActorHost& actor=host(s);
        if(actor.state(s).winner)return;
        actor.tickProjectilePrograms(s);
    });
    sim.addSystem(SystemAccess::named("actor.ordinaryProjectiles").include(actorAccess),[](Simulation& s) {
        ActorHost& actor=host(s);
        if(actor.state(s).winner || !actor.config_.systems.enabled)return;
        actor.tickOrdinaryProjectiles(s);
    });
    sim.addSystem(SystemAccess::named("actor").include(actorAccess)
        .write<BotMemory, LocomotionBody, vehicles::VehicleDrive, vehicles::VehicleOccupant>()
        .read<world::RegionStableIdentity, world::RegionDormantAnchor>()
        .readResource<world::RegionEntityLedger>()
        .writeResource<world::SimulationLodDiagnostics, vehicles::RaceState>(),[](Simulation& s){host(s).tick(s);});
    if(sim.world().resourceConst<world::RegionEntityLedger>())
        sim.addSystem(regionOwnershipAccess(),[](Simulation& s){
            host(s).synchronizeRegionOwnership(s);
        });
}
// Beside grid systems id 1 is also their move order (game::kCmdMove). An input has its eight arguments and names no
// units and no target; a move order without units does nothing, so the two never compete for one command.
bool ActorHost::ownsCommand(const Command& c) {
    return c.type==kInputCommand&&c.args.size()==8&&c.units.empty()&&!c.target.valid();
}
size_t ActorHost::touchSavePools(World& w) {
    const auto touch=[&]<class... T>(){((void)w.pool<T>(),...);return sizeof...(T);};
    // VehicleDrive and VehicleOccupant are not counted: the shared vehicle system's pools are in the grid's save list.
    return touch.operator()<CharacterId,CharacterBody,CharacterHealth,CharacterWeapons,CharacterInventory,CharacterControl,
        CharacterAction,CharacterMelee,lib::systems::GearLoadout,BotMemory,Projectile,Loot,Vehicle,LocomotionBody>();
}
void ActorHost::applyCommand(Simulation& sim,const Command& c) {
    Input input;
    if(c.player==0||c.player>characterCount(sim)||!decodeInput(c,input))return;
    auto p=character(sim,c.player);
    if(input.sequence==0||input.sequence<=p.lastSequence||input.viewTick>sim.tick()||
       (p.lastSequence&&p.lastInputTick==sim.tick()))return;
    p.input=input;p.lastSequence=input.sequence;p.lastInputTick=sim.tick();
}
// ---------------------------------------------------------------- tick
void ActorHost::tick(Simulation& sim) {
    auto& s=state(sim);if(s.winner)return;
    // Programmed and ordinary projectiles have already advanced in the preceding stages.
    if(config_.systems.enabled)tickRounds(sim);
    tickLastStanding(sim);
    if(s.winner)return;
    s.history.push_back({sim.tick(),snapshots(sim)});
    while(s.history.size()>size_t(config_.rewindTicks)+1)s.history.pop_front();
    if(config_.simulationLod.enabled)sim.world().setResource<world::SimulationLodDiagnostics>(world::SimulationLodDiagnostics{sim.tick()});
    tickPeople(sim);
    if(race_){tickRace(sim);return;}
    tickVehicles(sim);
    if(config_.mode=="bomb")return;
    if(config_.lastStanding){settleLastStanding(sim);if(s.winner)return;}
    endPeople(sim);
}
// ---------------------------------------------------------------- checksum and save
void ActorHost::hashState(Simulation& sim,Hasher& hash) {
    // Read-only: const World access never detaches copy-on-write snapshot pools. The byte layout is the one of
    // the former actor state stream (characters / projectiles / loot / vehicles in slot / id order), so match
    // checksums do not depend on the storage.
    const Simulation& view=sim;const World& w=view.world();
    const State* stored=w.resourceConst<State>();
    if(!stored)throw std::logic_error("Actor state missing during checksum");
    State& s=const_cast<State&>(*stored);   // Archive writes only read their arguments
    auto characters=snapshots(view);auto shots=projectiles(view);auto items=loot(view);auto cars=vehicles(view);
    hash.u64(contentHash_);
    {
        std::string bytes;Archive a(&bytes);
        a(s.round,s.winner,characters,s.nextObject,shots,items,cars,s.match);
        a.count(s.history.size());
        for(auto& frame:s.history)a(frame.tick,frame.characters);
        hash.str(bytes);
    }
    if(config_.melee.enabled){std::string extra;Archive m(&extra);for(auto& c:characters)ioMelee(m,c);hash.str(extra);}
    for(auto& p:shots)if(p.program.enabled){std::string extra;Archive e(&extra);if(p.program.origin==projectile::FlightOrigin::Unknown)e.formatVersion=12;e(p.id,p.program,p.programSpeed,p.programTarget);hash.str(extra);}
    if(s.lastStanding.enabled){std::string extra;Archive r(&extra);lastStandingIo(r,s.lastStanding);hash.str(extra);}
    for(size_t slot=1;slot<=characters.size();++slot)if(const auto* g=gear(view,uint8_t(slot)))hash.u64(lib::systems::gearHash(*g));
    if(w.countExisting<vehicles::VehicleDrive>())vehicles::hashVehicles(w,hash,false);   // typed vehicles (the shared vehicle system)
    if(race_)race_->hash(w,hash);
    if(botHost_)for(const Entity e:w.resourceConst<CharacterIndex>()->bySlot)if(const auto* m=w.tryGetConst<BotMemory>(e))hash.str(m->bytes);
    if(config_.locomotion)for(const Entity e:w.resourceConst<CharacterIndex>()->bySlot)if(const auto* l=w.tryGetConst<LocomotionBody>(e))hashLocomotionBody(hash,*l);
}
// Actor save version 10: written from the components (characters in slot order, dynamic objects in id order,
// each with its entity handle); older versions are not readable. Typed vehicles write the shared VehicleDrive record
// (engine/vehicles); maps with a race (map "race") append the shared RaceState; other maps write no race bytes.
// Validate the content-specific invariants before a reconstructed ECS world
// is exposed to the authoritative host. The normal native serializer remains
// the owner of its existing wire format.
namespace {
// A match as match_saved.fdg takes it, field by field in its order.
struct SavedMatch {
    fledge::Packed p;
    const Config& config;
    SavedMatch(const Config& c,size_t players,bool carried,uint32_t tick,const State& s) : config(c) {
        p(players,c.weapons.size(),carried,tick,s.nextObject,c.worldLimit,s.round);
        const auto& r=s.lastStanding;
        // Standing where the rules have none, or the other way round, is no match of these rules.
        p(r.enabled||c.lastStanding.has_value());
        if(!r.enabled&&!c.lastStanding)return;
        using lib::mechanics::valid;
        bool good=r.enabled&&c.lastStanding&&valid(r.zone)&&valid(r.bombardment)&&valid(r.drops)&&valid(r.flight)&&valid(r.standings);
        for(const auto& d:r.divers)good=good&&valid(d);
        p(good,r.standings.players.size(),r.divers.size(),c.lastStanding&&c.lastStanding->flight.has_value(),r.lastWeapon.size(),r.lastAttacker);
    }
    void person(const CharacterSnapshot& a) {
        const auto& m=a.melee;
        p(a.slot,a.life,a.team,a.pos,a.weaponIndex,a.actionTarget,a.activeAction,a.owned,a.armor,a.health,a.money,a.bag.size());
        for(const auto& item:a.bag)p(item.type,item.count);
        p(a.lockTarget,m.attack,m.queued,m.started,m.queuedAt,m.lastTick,m.hitTargets);
    }
    void history(const State& s) {
        p(s.history.size());
        for(const auto& frame:s.history){p(frame.tick,frame.characters.size());for(const auto& a:frame.characters)person(a);}
    }
    void shot(const Projectile& v) {
        p(v.id,v.owner,v.kind,v.weapon,v.piercedCount,v.weapon<config.weapons.size()&&projectile::valid(v.program,v.programSpeed,config.weapons[v.weapon].flight),v.pos);
    }
    void thing(const Loot& v) { p(v.id,v.pos); }
    void car(const Vehicle& v,const vehicles::VehicleDrive* d,bool driverSits=true) {
        p(v.id,v.driver,v.health,v.pos,d!=nullptr);
        if(!d)return;
        p(config.vehicleTypes&&config.vehicleTypes->vehicles.contains(d->type)&&vehicles::valid(*d),d->player,d->driver.valid(),driverSits,d->seats.occupants.size());
        for(const auto& [seat,who]:d->seats.occupants)p(who);
    }
    bool well() const {
        const fledge::detail::ThreadMemory memory;
        return fledge::detail::pick<Real>(nemi_fdg_match_saved,nemi_fdg_match_saved_float)(fledge::detail::items(std::span<const int64_t>(p.n)));
    }
};
}
bool ActorHost::validatePortableWorld(const World& w,uint32_t tick)const{
    const auto* index=w.resourceConst<CharacterIndex>();
    const auto* state=w.resourceConst<State>();
    const size_t n=spawns_.size();
    if(!index||!state||index->bySlot.size()!=n)return false;
    if(w.countExisting<Projectile>()>kMaxProjectiles||w.countExisting<Loot>()>kMaxLoot||w.countExisting<Vehicle>()>kMaxVehicles)return false;
    SavedMatch saved(config_,n,true,tick,*state);
    saved.p(n);
    for(const Entity e:index->bySlot){
        if(!w.alive(e))return false;
        const auto* gear=w.tryGetConst<lib::systems::GearLoadout>(e);
        const auto* loco=w.tryGetConst<LocomotionBody>(e);
        if(bool(gear)!=!config_.gear.empty()||(gear&&!lib::systems::valid(config_.gear,*gear))||
           bool(loco)!=bool(config_.locomotion)||(loco&&!valid(*loco))||
           w.has<BotMemory>(e)!=bool(botHost_))return false;
        const auto v=actor::snapshot(makeCharacterRef<true>(w,e));
        saved.p(v.lastInputTick);saved.person(v);
    }
    saved.history(*state);
    saved.p(w.countExisting<Projectile>());
    w.eachExistingConst<Projectile>([&](Entity,const Projectile& v){saved.shot(v);});
    saved.p(w.countExisting<Loot>());
    w.eachExistingConst<Loot>([&](Entity,const Loot& v){saved.thing(v);});
    std::vector<Entity> typed;
    saved.p(w.countExisting<Vehicle>());
    w.eachExistingConst<Vehicle>([&](Entity e,const Vehicle& v){
        const auto* d=w.tryGetConst<vehicles::VehicleDrive>(e);
        if(d)typed.push_back(e);
        saved.car(v,d);
    });
    const auto* race=w.resourceConst<vehicles::RaceState>();
    return saved.well()&&bool(race)==bool(race_)&&(!race||validRace(*race,typed));
}

uint32_t ActorHost::minimumSaveVersion(const Simulation& sim) const {
    bool provenance=false;
    sim.world().eachExistingConst<Projectile>([&](Entity,const Projectile& p) {
        provenance |= p.program.origin != projectile::FlightOrigin::Unknown;
    });
    return provenance ? 13u : 0u;
}

bool ActorHost::serializeState(Simulation& sim,Archive& archive) {
    uint32_t version=10;uint64_t content=contentHash_;archive(version,content);
    if(version!=10||content!=contentHash_)return false;
    struct Character { Entity entity;CharacterSnapshot value; };
    struct Object { Entity entity; };
    struct SavedProjectile : Object { Projectile value; };
    struct SavedLoot : Object { Loot value; };
    struct SavedVehicle : Object { Vehicle value;bool typed=false;vehicles::VehicleDrive drive; };
    State s;std::vector<Character> characters;std::vector<SavedProjectile> shots;std::vector<SavedLoot> items;std::vector<SavedVehicle> cars;
    std::vector<lib::systems::GearLoadout> gears;std::vector<std::string> bots;
    std::vector<LocomotionBody> locos;   // rules `locomotion` only
    vehicles::RaceState race;   // race maps only
    World& world=sim.world();
    if(archive.writing()){
        const Simulation& view=sim;const World& w=view.world();
        s=state(view);
        if(race_)if(const auto* r=vehicles::VehicleRace::state(w))race=*r;
        for(size_t slot=1;slot<=characterCount(view);++slot){
            characters.push_back({characterEntity(view,uint8_t(slot)),snapshot(view,uint8_t(slot))});
            if(const auto* g=gear(view,uint8_t(slot)))gears.push_back(*g);
            if(const auto* m=w.tryGetConst<BotMemory>(characters.back().entity))bots.push_back(m->bytes);
            if(const auto* l=w.tryGetConst<LocomotionBody>(characters.back().entity))locos.push_back(*l);
        }
        for(const Entity e:projectileEntities(view))shots.push_back({{e},*w.tryGetConst<Projectile>(e)});
        for(const Entity e:lootEntities(view))items.push_back({{e},*w.tryGetConst<Loot>(e)});
        for(const Entity e:vehicleEntities(view)){
            SavedVehicle v{{e},*w.tryGetConst<Vehicle>(e),false,{}};
            if(const auto* d=w.tryGetConst<vehicles::VehicleDrive>(e)){v.typed=true;v.drive=*d;}
            cars.push_back(std::move(v));
        }
    }
    archive(s.round,s.winner,s.nextObject,s.match);
    auto sized=[&](auto& list,size_t limit){
        uint32_t n=archive.count(list.size());
        if(n>limit){archive.fail();return false;}
        if(!archive.writing())list.resize(n);
        return true;
    };
    if(!sized(characters,256))return false;
    for(auto& c:characters){archive(c.entity);io(archive,c.value);ioMelee(archive,c.value);}
    if(!sized(shots,kMaxProjectiles))return false;
    for(auto& p:shots){archive(p.entity);io(archive,p.value);archive(p.value.program,p.value.programSpeed,p.value.programTarget);}
    if(!sized(items,kMaxLoot))return false;
    for(auto& l:items){archive(l.entity);io(archive,l.value);}
    if(!sized(cars,kMaxVehicles))return false;
    for(auto& v:cars){
        archive(v.entity);io(archive,v.value);archive(v.typed);
        if(v.typed)vehicles::io(archive,v.drive);
    }
    if(!sized(s.history,121))return false;
    for(auto& frame:s.history){
        archive(frame.tick);
        if(!sized(frame.characters,256))return false;
        for(auto& c:frame.characters){io(archive,c);ioMelee(archive,c);}
    }
    lastStandingIo(archive,s.lastStanding);
    if(!sized(gears,256))return false;
    for(auto& g:gears)lib::systems::io(archive,g);
    archive(bots);
    if(race_)vehicles::VehicleRace::io(archive,race);   // only maps with a race carry the race block
    if(config_.locomotion){if(!sized(locos,256))return false;for(auto& l:locos)io(archive,l);}   // only rules `locomotion` append it
    if(!archive.ok())return false;
    // Validation (also when writing: a corrupt in-memory state must not produce a save).
    const size_t n=spawns_.size();
    if(characters.size()!=n||bots.size()!=(botHost_?n:0)||gears.size()!=(config_.gear.empty()?0:n)||locos.size()!=(config_.locomotion?n:0))return false;
    for(const auto& l:locos)if(!valid(l))return false;
    for(const auto& g:gears)if(!lib::systems::valid(config_.gear,g))return false;
    if(race_){
        std::vector<Entity> typed;for(const auto& c:cars)if(c.typed)typed.push_back(c.entity);
        if(!validRace(race,typed))return false;
    }
    SavedMatch saved(config_,n,false,0,s);
    saved.p(n);
    for(const auto& c:characters){saved.p(c.value.lastInputTick);saved.person(c.value);}
    saved.history(s);
    saved.p(shots.size());for(const auto& o:shots)saved.shot(o.value);
    saved.p(items.size());for(const auto& o:items)saved.thing(o.value);
    saved.p(cars.size());
    for(const auto& o:cars){
        const auto& d=o.drive;
        saved.car(o.value,o.typed?&d:nullptr,o.typed&&d.player>=1&&d.player<=n&&d.driver==characters[d.player-1].entity);
    }
    if(!saved.well())return false;
    // Entity handles: alive in the (restored) allocator and distinct.
    std::vector<Entity> handles;
    for(const auto& c:characters)handles.push_back(c.entity);
    for(const auto& o:shots)handles.push_back(o.entity);
    for(const auto& o:items)handles.push_back(o.entity);
    for(const auto& o:cars)handles.push_back(o.entity);
    for(const Entity e:handles)if(!world.alive(e))return false;
    std::sort(handles.begin(),handles.end(),[](Entity a,Entity b){return a.index<b.index;});
    if(std::adjacent_find(handles.begin(),handles.end(),[](Entity a,Entity b){return a.index==b.index;})!=handles.end())return false;
    if(archive.writing())return true;
    // Load: replace every actor component pool with the saved contents.
    world.pool<CharacterId>().clear();world.pool<CharacterBody>().clear();world.pool<CharacterHealth>().clear();
    world.pool<CharacterWeapons>().clear();world.pool<CharacterInventory>().clear();world.pool<CharacterControl>().clear();
    world.pool<CharacterAction>().clear();world.pool<CharacterMelee>().clear();world.pool<lib::systems::GearLoadout>().clear();
    world.pool<BotMemory>().clear();world.pool<Projectile>().clear();world.pool<Loot>().clear();world.pool<Vehicle>().clear();
    world.pool<LocomotionBody>().clear();
    if(config_.vehicleTypes)world.pool<vehicles::VehicleDrive>().clear();   // else the grid's cars of a shared match
    CharacterIndex index;
    for(size_t i=0;i<characters.size();++i){
        const Entity e=characters[i].entity;addCharacterComponents(world,e,characters[i].value);index.bySlot.push_back(e);
        if(!gears.empty())world.add<lib::systems::GearLoadout>(e,gears[i]);
        if(!bots.empty())world.add<BotMemory>(e,BotMemory{bots[i]});
        if(!locos.empty())world.add<LocomotionBody>(e,locos[i]);
    }
    for(auto& o:shots)world.add<Projectile>(o.entity,std::move(o.value));
    for(auto& o:items)world.add<Loot>(o.entity,std::move(o.value));
    for(auto& o:cars){world.add<Vehicle>(o.entity,o.value);if(o.typed)world.add<vehicles::VehicleDrive>(o.entity,std::move(o.drive));}
    if(race_)world.setResource<vehicles::RaceState>(std::move(race));
    world.setResource<CharacterIndex>(std::move(index));
    world.setResource<State>(std::move(s));
    return true;
}
}
