// The host's side of match_people.fdg: shots, harm, actions, blades, thrown things and rounds of a match are Fledge. This file lends it the rows of
// the World and the rules as lists, and answers what only the host knows: the world of boxes, bags, gear, new and lost objects, events.
// Nothing here decides anything; how a field lies in its row is checked below against the constants of match_people.fdg.
#include "ActorModule.h"
#include "engine/core/Columns.h"
#include "engine/fledge/Call.h"
#include "engine/gameplay/Inventory.h"
#include <algorithm>
#include <array>
#include <cstddef>
#include <exception>
#include <optional>
#include <stdexcept>
#include <utility>

namespace nemi::actor {
using fledge::detail::Items;
using fledge::detail::items;

struct PeopleRules {
    std::vector<int64_t> whole, guns;
    std::vector<Real> numbers, gun, ladders, sites, spawns;
    std::vector<uint8_t> bots;
};

namespace {
constexpr size_t kReal = sizeof(Real);
static_assert(kReal == 8);
// Id of a person, body, health, weapons, bag, keys, action, blade.
static_assert(sizeof(CharacterId) == 12 && offsetof(CharacterId, slot) == 0 && offsetof(CharacterId, team) == 1 && offsetof(CharacterId, life) == 4 &&
              offsetof(CharacterId, kills) == 8);
static_assert(sizeof(CharacterBody) == 80 && offsetof(CharacterBody, pos) == 0 && offsetof(CharacterBody, velocity) == 24 && offsetof(CharacterBody, yaw) == 48 &&
              offsetof(CharacterBody, pitch) == 56 && offsetof(CharacterBody, grounded) == 64 && offsetof(CharacterBody, crouched) == 65 &&
              offsetof(CharacterBody, prone) == 66 && offsetof(CharacterBody, climbing) == 67 && offsetof(CharacterBody, frozen) == 68 &&
              offsetof(CharacterBody, vehicle) == 72);
static_assert(sizeof(CharacterHealth) == 28 && offsetof(CharacterHealth, health) == 0 && offsetof(CharacterHealth, armor) == 4 && offsetof(CharacterHealth, downed) == 8 &&
              offsetof(CharacterHealth, respawnAt) == 12 && offsetof(CharacterHealth, bleedUntil) == 16 && offsetof(CharacterHealth, blindUntil) == 20 &&
              offsetof(CharacterHealth, lastDamage) == 24);
static_assert(sizeof(CharacterWeapons) == 88 && offsetof(CharacterWeapons, weaponIndex) == 0 && offsetof(CharacterWeapons, ammo) == 4 &&
              offsetof(CharacterWeapons, reserve) == 8 && offsetof(CharacterWeapons, storedAmmo) == 12 && offsetof(CharacterWeapons, storedReserve) == 28 &&
              offsetof(CharacterWeapons, shots) == 44 && offsetof(CharacterWeapons, hits) == 48 && offsetof(CharacterWeapons, switchUntil) == 52 &&
              offsetof(CharacterWeapons, fireHeld) == 56 && offsetof(CharacterWeapons, reloadUntil) == 60 && offsetof(CharacterWeapons, nextFire) == 64 &&
              offsetof(CharacterWeapons, recoil) == 72 && offsetof(CharacterWeapons, aiming) == 80 && offsetof(CharacterWeapons, owned) == 81 &&
              offsetof(CharacterWeapons, attachments) == 82);
static_assert(offsetof(CharacterInventory, money) == 0 && sizeof(CharacterInventory) % 8 == 0);
static_assert(sizeof(CharacterControl) == 56 && offsetof(Input, forward) == 0 && offsetof(Input, right) == 4 && offsetof(Input, yaw) == 8 && offsetof(Input, pitch) == 16 &&
              offsetof(Input, buttons) == 24 && offsetof(Input, viewTick) == 28 && offsetof(Input, sequence) == 32 && offsetof(Input, action) == 36 &&
              offsetof(Input, argument) == 40 && offsetof(CharacterControl, input) == 0 && offsetof(CharacterControl, lastInputTick) == 48 &&
              offsetof(CharacterControl, lastSequence) == 52);
static_assert(sizeof(CharacterAction) == 40 && offsetof(CharacterAction, activeAction) == 0 && offsetof(CharacterAction, actionUntil) == 4 &&
              offsetof(CharacterAction, actionTarget) == 8 && offsetof(CharacterAction, actionOrigin) == 16);
static_assert(sizeof(CharacterMelee) % 8 == 0 && offsetof(CharacterMelee, meleeTip) == 0 && offsetof(CharacterMelee, parryUntil) == 24 &&
              offsetof(CharacterMelee, staggerUntil) == 28 && offsetof(CharacterMelee, lockTarget) == 32 && offsetof(CharacterMelee, blockHeld) == 33 &&
              offsetof(CharacterMelee, meleeHasTip) == 34);
// Vehicles, units of the grid, the round and what flies.
static_assert(sizeof(Vehicle) == 80 && offsetof(Vehicle, id) == 0 && offsetof(Vehicle, pos) == 8 && offsetof(Vehicle, velocity) == 32 && offsetof(Vehicle, yaw) == 56 &&
              offsetof(Vehicle, speed) == 64 && offsetof(Vehicle, driver) == 72 && offsetof(Vehicle, health) == 76);
static_assert(sizeof(GridBody) == 64 && offsetof(GridBody, team) == 0 && offsetof(GridBody, structure) == 1 && offsetof(GridBody, min) == 16 && offsetof(GridBody, max) == 40);
static_assert(sizeof(RoundState) == 64 && offsetof(RoundState, start) == 0 && offsetof(RoundState, end) == 4 && offsetof(RoundState, bombExplodes) == 8 &&
              offsetof(RoundState, scoreA) == 12 && offsetof(RoundState, scoreB) == 16 && offsetof(RoundState, winner) == 20 && offsetof(RoundState, planted) == 24 &&
              offsetof(RoundState, bombPos) == 32 && offsetof(RoundState, carrier) == 56);
static_assert(offsetof(Projectile, expires) == 4 && offsetof(Projectile, owner) == 8 && offsetof(Projectile, kind) == 9 && offsetof(Projectile, pos) == 16 &&
              offsetof(Projectile, velocity) == 40 && offsetof(Projectile, damage) == 64 && offsetof(Projectile, remaining) == 72 && offsetof(Projectile, weapon) == 80 &&
              offsetof(Projectile, penetration) == 88 && offsetof(Projectile, pierced) == 96 && offsetof(Projectile, piercedCount) == 128);

enum class Ask : int32_t {
    Sweep, Blocked, Top, Near, Next, Emit, Absorb, GearFalls, Loot, Moved, CarMoved, CarChanged, HitBody, Past, Chance, Bullet, Bag, Has, ShotRoom, Throw, LootRoom,
    Seat, Loots, LootAt, Wear, LootGone, Typed, MayFire, Fresh, NewRound, Skydive, Think, Clouds, Cloud, Steer, Walk, Strike, Cuts
};
enum class Do : int32_t { Damage, Car, Flight, Rounds, People, Ending, Unit };

// `bytes` of the same memory as numbers of a type.
template<class As> Items seen(const void* memory,size_t bytes) { return {const_cast<void*>(memory),bytes/sizeof(As),sizeof(As)}; }
template<class As,class T> Items seen(std::span<const T> rows) { return seen<As>(rows.data(),rows.size_bytes()); }
template<class T> Items list(const std::vector<T>& v) { return items(std::span<const T>(v)); }

std::optional<lib::gameplay::ItemType> item(int64_t id){if(id<1||id>9)return {};return lib::gameplay::ItemType{id,20,1,0};}
bool change(std::vector<Item>& bag,int32_t type,int32_t count,size_t slots) {
    std::vector<lib::gameplay::ItemStack> items;for(auto i:bag)items.push_back({i.type,i.count});
    auto result=count>0?lib::gameplay::addItem(items,{slots,100},{type,count},item):lib::gameplay::removeItem(items,{type,-count});
    if(!result)return false;
    bag.clear();
    for(auto i:items)bag.push_back({int32_t(i.type),int32_t(i.count)});
    return true;
}
void need(bool reported,const char* what) { if(!reported)throw std::logic_error(std::string("regionOwnership: ")+what); }
}

// The rows of one World for as long as nothing else adds or removes people and vehicles; an error of an answer is thrown after the call.
struct ActorPeople {
    static constexpr size_t kColumns=8; // IN of match_people.fdg
    ActorHost& host;Simulation& sim;World& w;State& state;const PeopleRules& rules;
    std::vector<int32_t> rows,cars,past4;std::vector<Real> past;
    std::array<Real,12> q{};std::array<int64_t,8> words{};
    std::vector<Entity> loots,clouds;
    struct Near { uint32_t id;Real part; };
    std::vector<Near> near;
    std::exception_ptr failure;
    Pool<Vehicle>* vehicles;const Pool<GridBody>* bodies;

    ActorPeople(ActorHost& h,Simulation& s) : host(h),sim(s),w(s.world()),state(h.state(s)),rules(*h.peopleRules_) {
        const auto& slots=w.resourceConst<CharacterIndex>()->bySlot;
        prepare<CharacterId>();prepare<CharacterBody>();prepare<CharacterHealth>();prepare<CharacterWeapons>();
        prepare<CharacterInventory>();prepare<CharacterControl>();prepare<CharacterAction>();prepare<CharacterMelee>();
        vehicles=w.writeColumn<Vehicle>();if(vehicles)vehicles->prepareParallelWrite();
        bodies=w.readColumn<GridBody>();
        // A world that was read back can hold the columns in different orders, so each has its own rows.
        rows.resize(kColumns*slots.size());
        place<CharacterId>(0,slots);place<CharacterBody>(1,slots);place<CharacterHealth>(2,slots);place<CharacterWeapons>(3,slots);
        place<CharacterInventory>(4,slots);place<CharacterControl>(5,slots);place<CharacterAction>(6,slots);place<CharacterMelee>(7,slots);
        for(const Entity e:slots)w.notifyComponentChange<CharacterBody>(e);
        if(vehicles)for(const Entity e:host.vehicleEntities(sim))cars.push_back(int32_t(vehicles->slots()[e.index]));
    }
    template<class T> void prepare() { auto* pool=w.writeColumn<T>();if(!pool)throw std::logic_error("actor: character components missing");pool->prepareParallelWrite(); }
    template<class T> void place(size_t column,std::span<const Entity> slots) {
        const auto* pool=w.readColumn<T>();const auto where=pool->slots();const auto owners=pool->owners();
        for(size_t k=0;k<slots.size();++k) {
            const Entity e=slots[k];const uint32_t row=e.index<where.size()?where[e.index]:UINT32_MAX;
            if(row>=owners.size()||owners[row]!=e)throw std::logic_error("actor: character components missing");
            rows[kColumns*k+column]=int32_t(row);
        }
    }
    template<class T> std::span<const T> all() { return std::as_const(*w.readColumn<T>()).values(); }

    CharacterRef person(int32_t k) { return host.character(sim,uint8_t(k)); }
    Entity entity(int32_t k) { return host.characterEntity(sim,uint8_t(k)); }
    Entity car(int32_t row) { return vehicles->owners()[size_t(row)]; }
    int32_t body(Entity e) {
        if(!bodies||!w.alive(e)||!bodies->has(e.index))return -1;
        return int32_t(bodies->slots()[e.index]);
    }
    Vec3 three(size_t at) const { return {q[at],q[at+1],q[at+2]}; }
    void put(size_t at,Vec3 v) { q[at]=v.x;q[at+1]=v.y;q[at+2]=v.z; }

    bool answer(Ask kind,int32_t a,int32_t b);

    bool run(Do what,int32_t a=0,int32_t b=0,int32_t c=0,Projectile* fly=nullptr) {
        const bool whole=what==Do::People;
        if(whole) { const size_t n=rows.size()/kColumns;past.resize(3*n);past4.resize(4*n); }
        const auto ids=all<CharacterId>();const auto body=all<CharacterBody>();const auto health=all<CharacterHealth>();const auto arms=all<CharacterWeapons>();
        const auto bags=all<CharacterInventory>();const auto keys=all<CharacterControl>();const auto acts=all<CharacterAction>();const auto blades=all<CharacterMelee>();
        const auto car=vehicles?std::span<const Vehicle>(std::as_const(*vehicles).values()):std::span<const Vehicle>();
        const auto units=bodies?bodies->values():std::span<const GridBody>();const auto owners=bodies?bodies->owners():std::span<const Entity>();
        const auto& run=state.lastStanding;const bool credit=run.enabled;
        const size_t flies=fly?offsetof(Projectile,piercedCount)+8:0;
        const auto round=std::span<const RoundState>(&state.match,1);
        int32_t head[2]={int32_t(state.round),state.winner};
        using I=int32_t;using B=uint8_t;using R=Real;
        const fledge::detail::ThreadMemory memory;
        const bool done=fledge::detail::pick<Real>(nemi_fdg_match_people,nemi_fdg_match_people_float)(int32_t(what),a,b,c,int64_t(sim.tick()),
            list(rules.whole),list(rules.numbers),list(rules.guns),list(rules.gun),list(rules.ladders),list(rules.sites),list(rules.spawns),list(rules.bots),list(rows),
            seen<I>(ids),seen<B>(ids),seen<R>(body),seen<I>(body),seen<B>(body),seen<I>(health),seen<B>(health),seen<R>(arms),seen<I>(arms),seen<B>(arms),
            seen<I>(bags),seen<R>(keys),seen<I>(keys),seen<B>(keys),seen<R>(acts),seen<I>(acts),seen<B>(acts),seen<R>(blades),seen<I>(blades),seen<B>(blades),
            list(cars),seen<R>(car),seen<I>(car),seen<B>(car),seen<R>(units),seen<B>(units),seen<I>(owners),
            seen<R>(round),seen<I>(round),seen<B>(round),items(std::span(head)),
            seen<B>(run.lastAttacker.data(),credit?run.lastAttacker.size():0),seen<B>(run.lastWeapon.data(),credit?run.lastWeapon.size():0),
            seen<R>(fly,flies),seen<I>(fly,flies),seen<B>(fly,flies),list(past),list(past4),items(std::span(q)),items(std::span(words)),
            {[](void* own,int32_t kind,int32_t a,int32_t b){
                auto& me=*static_cast<ActorPeople*>(own);
                if(me.failure)return false;
                try { return me.answer(Ask(kind),a,b); } catch(...) { me.failure=std::current_exception();return false; }
            },this});
        state.round=uint32_t(head[0]);state.winner=head[1];
        if(failure)std::rethrow_exception(std::exchange(failure,nullptr));
        return done;
    }
};

bool ActorPeople::answer(Ask kind,int32_t a,int32_t b) {
    const auto& config=host.config_;const auto& collision=host.collision_;
    switch(kind) {
        case Ask::Sweep: {
            const auto hit=collision.cast(three(0),three(3),three(6));if(!hit.hit)return false;
            q[0]=hit.fraction;put(1,hit.normal);words[0]=int64_t(hit.id);return true;
        }
        case Ask::Blocked: return collision.blocked({three(0),three(3)});
        case Ask::Top: q[0]=collision.colliders().at(uint32_t(a)).bounds.max.y;return true;
        case Ask::Near: {
            const Vec3 eye=three(0),delta=three(3),end=eye+delta;near.clear();
            // A shot's end is where the best hit so far lies; the nearest box decides anyway.
            const world::Bounds bounds{{fxMin(eye.x,end.x),fxMin(eye.y,end.y),fxMin(eye.z,end.z)},{fxMax(eye.x,end.x),fxMax(eye.y,end.y),fxMax(eye.z,end.z)}};
            for(const auto id:collision.query(bounds))if(const auto hit=collision.castCollider(id,eye,delta);hit.hit)near.push_back({id,hit.fraction});
            words[0]=int64_t(near.size());return !near.empty();
        }
        case Ask::Next: {
            const auto& n=near[size_t(a)];const auto material=host.penetrable_.find(n.id);const auto building=host.gridColliders_.find(n.id);
            q[0]=n.part;words[0]=int64_t(n.id);words[1]=material!=host.penetrable_.end();if(words[1])q[1]=material->second;
            words[2]=building==host.gridColliders_.end()?-1:body(building->second);return true;
        }
        case Ask::Emit: sim.emit({hostEventType(w,uint16_t(a)),uint8_t(b),{},{},words[0],three(0)});return true;
        case Ask::Absorb: {
            const auto hit=lib::systems::absorbHit(config.gear,*host.gear(sim,uint8_t(a)),uint32_t(b),words[0]);if(!hit)return false;
            words[0]=hit->damage;
            for(auto slot:hit->broken)sim.emit({hostEventType(w,9),uint8_t(a),{},{},int64_t(slot),person(a).pos});
            return true;
        }
        case Ask::GearFalls: {
            auto* loadout=host.gear(sim,uint8_t(a));if(!loadout)return false;
            const Vec3 at=person(a).pos;
            for(const auto& [slot,piece]:loadout->slots){(void)slot;
                if(w.countExisting<Loot>()<ActorHost::kMaxLoot)host.spawnLoot(sim,{state.nextObject++,at,int32_t(200+piece.def),1,int32_t(piece.durability)});}
            *host.gear(sim,uint8_t(a))={};return true;
        }
        case Ask::Loot:
            if(w.countExisting<Loot>()>=ActorHost::kMaxLoot)return false;
            host.spawnLoot(sim,{state.nextObject++,three(0),a,b,int32_t(words[0]),int32_t(words[1]),uint8_t(words[2])});return true;
        case Ask::Moved: need(host.reportRegionMoveIfCrossed(sim,entity(a)),"character move dirty report failed");return true;
        case Ask::CarMoved:
            w.notifyComponentChange<Vehicle>(car(a));need(host.reportRegionMoveIfCrossed(sim,car(a)),"arcade vehicle move dirty report failed");return true;
        case Ask::CarChanged: w.notifyComponentChange<Vehicle>(car(a));return true;
        case Ask::HitBody:
            w.resource<GridHits>()->queue.push_back({bodies->owners()[size_t(a)],uint8_t(words[1]),int32_t(words[0]),b>=0?host.gridDamageTypes_.at(size_t(b)):kNoDamageType});
            return true;
        case Ask::Past: // the newest frame that is not after the view of the shooter; none: the people as they are now
            for(auto it=state.history.rbegin();it!=state.history.rend();++it)if(int64_t(it->tick)<=words[0]) {
                if(it->characters.size()!=rows.size()/kColumns)throw std::logic_error("actor: rewind frame of other people");
                for(size_t i=0;i<it->characters.size();++i){
                    const auto p=HitPose::of(it->characters[i]);past[3*i]=p.pos.x;past[3*i+1]=p.pos.y;past[3*i+2]=p.pos.z;
                    past4[4*i]=p.slot;past4[4*i+1]=int32_t(p.life);past4[4*i+2]=p.health;past4[4*i+3]=p.crouched|p.prone<<1|p.downed<<2;
                }
                return true;
            }
            return false;
        case Ask::Chance: q[0]=sim.rng().unit();return true;
        case Ask::Bullet: {
            if(w.countExisting<Projectile>()>=ActorHost::kMaxProjectiles)return false;
            const auto& weapon=config.weapons[size_t(b)];const Vec3 way=direction(q[3],q[4]);
            Projectile shot{state.nextObject++,sim.tick()+config.tickRate*20,uint8_t(a),0,three(0),way*weapon.bulletSpeed,weapon.damage,weapon.range,uint8_t(b),weapon.penetration};
            if(weapon.flight.enabled){
                shot.programSpeed=weapon.bulletSpeed;
                projectile::initialize(shot.program,shot.programSpeed,weapon.flight,way);
                shot.program.distanceLeft=fxMin(shot.program.distanceLeft,weapon.range);
                shot.velocity=shot.program.direction*shot.programSpeed+Vec3{{},shot.program.verticalSpeed,{}};
            }
            host.spawnProjectile(sim,std::move(shot));return true;
        }
        case Ask::Bag: {
            size_t slots=12;
            if(words[1]){const auto* loadout=host.gear(sim,uint8_t(a));slots=size_t(std::min<int64_t>(24,12+(loadout?lib::systems::gearCapacity(config.gear,*loadout):0)));}
            return change(person(a).bag,b,int32_t(words[0]),slots);
        }
        case Ask::Has: for(auto i:person(a).bag)if(i.type==b&&i.count>0)return true;return false;
        case Ask::ShotRoom: return w.countExisting<Projectile>()<ActorHost::kMaxProjectiles;
        case Ask::Throw: host.spawnProjectile(sim,Projectile{state.nextObject++,uint32_t(words[0]),uint8_t(a),uint8_t(b),three(0),three(3),100,{},0});return true;
        case Ask::LootRoom: return w.countExisting<Loot>()<ActorHost::kMaxLoot;
        case Ask::Seat: return host.vehicleInteract(sim,person(a));
        case Ask::Loots: loots=host.lootEntities(sim);words[0]=int64_t(loots.size());return !loots.empty();
        case Ask::LootAt: {
            const auto& l=*w.tryGetConst<Loot>(loots[size_t(a)]);put(0,l.pos);
            words[0]=l.type;words[1]=l.count;words[2]=l.ammo;words[3]=l.reserve;words[4]=l.attachments;return true;
        }
        case Ask::Wear: {
            auto* loadout=host.gear(sim,uint8_t(b));if(!loadout)return false;
            auto& l=*w.tryGet<Loot>(loots[size_t(a)]);
            const auto previous=lib::systems::equipGear(config.gear,*loadout,{l.type-200,l.ammo});if(!previous)return false;
            if(previous->def){l.type=int32_t(200+previous->def);l.ammo=int32_t(previous->durability);l.count=1;words[0]=1;}   // swapped where it lies
            return true;
        }
        case Ask::LootGone:
            need(host.reportRegionChange(sim,loots[size_t(a)],world::RegionDirtyKind::Retire),"dirty loot retire rejected");
            w.destroy(loots[size_t(a)]);return true;
        case Ask::Typed: return w.has<vehicles::VehicleDrive>(car(a));
        case Ask::MayFire: return host.canFireFromVehicle(sim,person(a));
        case Ask::Fresh: {
            auto p=person(a);CharacterSnapshot fresh;
            fresh.slot=p.slot;fresh.team=p.team;fresh.life=p.life+1;fresh.kills=p.kills;fresh.lastSequence=p.lastSequence;fresh.armor=config.systems.startArmor;
            fresh.money=b?config.systems.startMoney:p.money;fresh.pos=host.spawns_[size_t(a-1)];
            host.equipInitial(fresh);assign(p,fresh);
            need(host.reportRegionMoveIfCrossed(sim,p.entity),b?"deathmatch respawn boundary dirty report failed":"bomb respawn dirty report failed");return true;
        }
        case Ask::NewRound: host.clearProjectiles(sim);host.resetLootAndVehicles(sim);state.history.clear();return true;
        case Ask::Skydive: return host.skydive(sim,person(a));
        case Ask::Think: return host.thinkBot(sim,person(a));
        case Ask::Clouds:
            clouds.clear();
            for(const Entity e:host.projectileEntities(sim))if(w.tryGetConst<Projectile>(e)->kind==4)clouds.push_back(e);
            words[0]=int64_t(clouds.size());return !clouds.empty();
        case Ask::Cloud: put(0,w.tryGetConst<Projectile>(clouds[size_t(a)])->pos);return true;
        case Ask::Steer: host.steerLastStandingBot(sim,person(a));return true;
        case Ask::Walk: {
            auto p=person(a);Input input=p.input;
            input.forward=int32_t(words[0]);input.right=int32_t(words[1]);input.buttons=uint32_t(words[2]);input.action=Action(b);
            if(config.locomotion)moveActorModes(p,*w.tryGet<LocomotionBody>(p.entity),input,config.motor,*config.locomotion,collision,sim.dt(),config.worldLimit,host.locomotionMap_.get());
            else moveActor(p,input,config.motor,collision,sim.dt(),config.worldLimit);
            host.separateFromUnits(sim,p);
            // Only when a boundary was crossed; actor.regionOwnership updates the ledger later, after grouped cars have moved.
            need(host.reportRegionMoveIfCrossed(sim,p.entity),"character move dirty report failed");return true;
        }
        case Ask::Strike: { // SimEvents: 3 = swing started (value = attack id), 4 = contact (value = target slot | MeleeContact << 8, pos = where)
            auto& melee=w.tryGet<CharacterMelee>(entity(a))->melee;const auto now=sim.tick();
            lib::mechanics::stepMelee(host.meleeAttacks_,melee,now,b&2?1:0,[&](int64_t){return (b&1)!=0;});
            const auto phase=lib::mechanics::attackPhase(host.meleeAttacks_,melee,now);
            if(melee.attack&&melee.started==now)sim.emit({hostEventType(w,3),uint8_t(a),{},{},melee.attack,person(a).pos});
            return phase==lib::mechanics::AttackPhase::Active;
        }
        case Ask::Cuts: return lib::mechanics::recordMeleeHit(host.meleeAttacks_,w.tryGet<CharacterMelee>(entity(a))->melee,sim.tick(),words[0]);
    }
    return false;
}

void ActorHost::readPeopleRules(const Simulation& sim) {
    const auto& c=config_;const auto& s=c.systems;const auto& m=c.melee;
    auto r=std::make_shared<PeopleRules>();
    const int64_t mode=c.mode=="deathmatch"?0:c.mode=="elimination"?1:c.mode=="lastStanding"?2:3;
    r->whole={mode,c.friendlyFire,c.tickRate,c.rewindTicks,c.inputTimeout,c.respawnTicks,c.roundTicks,c.zoneStart,c.zoneDuration,c.zoneDamage,
        s.enabled,s.knockdown,s.killReward,s.winReward,s.lossReward,s.healTicks,s.reviveTicks,s.bleedTicks,s.freezeTicks,s.buyTicks,s.plantTicks,s.defuseTicks,s.bombTicks,
        s.roundsToWin,s.grenadeFuse,s.smokeTicks,s.flashTicks,!c.gear.empty(),c.lastStanding.has_value(),race_!=nullptr,m.enabled,m.damage,m.parryTicks,m.staggerTicks,
        int64_t(sizeof(CharacterInventory)/sizeof(int32_t)),int64_t(sizeof(CharacterMelee)/sizeof(int32_t)),int64_t(sizeof(CharacterMelee)/kReal),kGridColliderBase,kGridMeleeBase};
    r->numbers={c.motor.radius,c.motor.height,c.motor.crouchHeight,c.zoneCenter.x,c.zoneCenter.z,c.zoneRadius,c.zoneEndRadius,c.worldLimit,s.interactRange,s.blastRadius,
        s.smokeRadius,s.flashRadius,m.range,m.radius,m.guardTurns,m.lockRange,sim.dt()};
    for(const auto& w:c.weapons){
        for(int64_t v:{int64_t(w.damage),int64_t(w.magazine),int64_t(w.reserve),int64_t(w.interval),int64_t(w.reloadTicks),int64_t(w.switchTicks),int64_t(w.price),int64_t(w.pellets),
                       int64_t(w.automatic),int64_t(w.flight.enabled)})r->guns.push_back(v);
        for(Real v:{w.range,w.spread,w.hipSpread,w.moveSpread,w.recoil,w.bulletSpeed,w.bulletGravity,w.penetration,w.headMultiplier,w.limbMultiplier})r->gun.push_back(v);
    }
    const auto add=[](std::vector<Real>& out,Vec3 v){out.insert(out.end(),{v.x,v.y,v.z});};
    for(const auto& b:ladders_){add(r->ladders,b.min);add(r->ladders,b.max);}
    for(const auto& b:sites_){add(r->sites,b.min);add(r->sites,b.max);}
    for(const Vec3 p:spawns_)add(r->spawns,p);
    r->bots.assign(bots_.begin(),bots_.end());
    peopleRules_=std::move(r);
}

void ActorHost::damage(Simulation& sim,uint8_t source,CharacterRef target,int32_t amount,bool head) {
    ActorPeople people(*this,sim);people.words[0]=amount;people.run(Do::Damage,source,target.slot,head);
}
void ActorHost::damageVehicle(Simulation& sim,uint8_t source,uint32_t vehicleId,int32_t amount) {
    const Entity e=vehicleEntity(sim,vehicleId);if(!e.valid())return;
    ActorPeople people(*this,sim);people.run(Do::Car,source,int32_t(people.vehicles->slots()[e.index]),amount);
}
// Hits on units and buildings of a shared match are queued in GridHits; the grid applies them with its own rules.
void ActorHost::hitGrid(Simulation& sim,uint8_t source,Entity target,int32_t amount,int weapon) {
    ActorPeople people(*this,sim);const int32_t row=people.body(target);if(row<0)return;
    people.words[0]=weapon;people.run(Do::Unit,source,row,amount);
}
void ActorHost::tickOrdinaryProjectiles(Simulation& sim) {
    // Ascending id (creation order). Nothing in this stage reads other projectiles, so removals are applied
    // after the pass, in the same order.
    World& w=sim.world();const auto all=projectileEntities(sim);if(all.empty())return;
    ActorPeople people(*this,sim);std::vector<Entity> removed;
    for(const Entity e:all){
        auto* p=w.tryGet<Projectile>(e);
        if(!p||p->program.enabled)continue;
        if(people.run(Do::Flight,0,0,0,p))removed.push_back(e);
    }
    for(const Entity e:removed)w.destroy(e);
}
void ActorHost::tickRounds(Simulation& sim) { if(config_.mode=="bomb")ActorPeople(*this,sim).run(Do::Rounds); }
void ActorHost::tickPeople(Simulation& sim) { ActorPeople(*this,sim).run(Do::People); }
void ActorHost::endPeople(Simulation& sim) { ActorPeople(*this,sim).run(Do::Ending,!config_.lastStanding&&config_.mode!="deathmatch"); }
}
