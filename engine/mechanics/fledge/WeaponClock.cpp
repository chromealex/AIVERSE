// The C++ side of weapon_clock.fdg: the systems of magazines, shots, regeneration and lifetimes.
#include "engine/fledge/Call.h"
#include "engine/mechanics/EcsTimedMechanics.h"
#include <array>

namespace nemi::lib::mechanics {

using namespace fledge::detail;

#define CALL(name) pick<Real>(nemi_fdg_##name, nemi_fdg_##name##_float)

bool validWeaponParameters(const WeaponParametersComponent& p) {
    return p.muzzleSpeed>Real{} && p.muzzleSpeed<=1000_fx &&
           p.gravity>=Real{} && p.gravity<=1000_fx &&
           p.radius>=Real{} && p.radius<=2_fx &&
           p.lifetime>0 && p.lifetime<=100000 &&
           p.fireInterval>0 && p.fireInterval<=100000 &&
           p.firePeriod>=Real{} && p.firePeriod<=100000_fx &&
           p.directDamage>0 && p.directDamage<=1000000;
}

void addWeaponLaunchSystem(Simulation& sim,std::string name) {
    sim.addSystem(SystemAccess::named(std::move(name))
        .read<WeaponParametersComponent>().write<WeaponStateComponent, FireIntentComponent>()
        .writeResource<ProjectileSpawnQueue>().hasOrderedEffects(), [](Simulation& current) {
        World& world=current.world();
        auto* weapons=world.prepareExistingWrite<WeaponStateComponent>();
        auto* intents=world.prepareExistingWrite<FireIntentComponent>();
        auto* spawns=world.resource<ProjectileSpawnQueue>();
        if(!weapons || !intents || !spawns)return;
        const World& read=world;
        const auto now=current.tick();
        const size_t count=weapons->size();
        for(size_t i=0;i<count;++i) {
            const Entity owner=weapons->entityAt(i);
            if(!world.alive(owner))continue;
            WeaponStateComponent& state=weapons->dataAt(i);
            FireIntentComponent* intent=intents->tryGet(owner.index);
            const bool requested=intent && intent->requested;
            if(intent)intent->requested=false;
            const auto* p=read.tryGetConst<WeaponParametersComponent>(owner);
            if(!p || !validWeaponParameters(*p))continue;
            const bool asked=requested && intent->direction.lengthSq()>Real{};
            const int64_t ids=spawns->nextShotId ? int64_t(std::numeric_limits<uint32_t>::max())-spawns->nextShotId : 0;
            std::array<Real,2> cooling{state.remainingCooldown,p->firePeriod};
            const Salvo salvo=CALL(weapon_fired)(items(std::span(cooling)),state.ammo,state.nextFireTick,p->fireInterval,now,ids,value(current.dt()),asked);
            state.remainingCooldown=cooling[0];
            state.nextFireTick=uint32_t(salvo.next);
            state.ammo-=salvo.shots;
            for(int32_t shot=0;shot<salvo.shots;++shot) {
                ProjectileSpawnCommand cmd;
                cmd.flight.owner=owner;
                cmd.flight.shotId=spawns->nextShotId++;
                cmd.flight.config.gravity=p->gravity;
                cmd.flight.config.radius=p->radius;
                cmd.flight.config.lifetime=p->lifetime;
                cmd.flight.state.position=intent->origin;
                cmd.flight.state.velocity=fxNormalize(intent->direction)*p->muzzleSpeed;
                cmd.damage.directDamage=p->directDamage;
                spawns->pending.push_back(std::move(cmd));
            }
        }
    });
}

void addProjectileSpawnSystem(Simulation& sim,std::string name) {
    sim.addSystem(SystemAccess::named(std::move(name))
        .write<ProjectileFlightComponent, ProjectileDamageComponent>()
        .writeResource<ProjectileSpawnQueue>().changesStructure(),[](Simulation& current) {
        World& world=current.world();
        auto* pending=world.resource<ProjectileSpawnQueue>();
        if(!pending || pending->pending.empty())return;
        std::vector<ProjectileSpawnCommand> batch;
        batch.swap(pending->pending);
        for(auto& command:batch) {
            const Entity shot=world.create();
            world.add<ProjectileFlightComponent>(shot,std::move(command.flight));
            world.add<ProjectileDamageComponent>(shot,std::move(command.damage));
        }
    });
}

void stepWeaponReload(WeaponStateComponent& weapon,WeaponReloadComponent& reload,uint32_t tick,bool requested) {
    const Magazine next=nemi_fdg_weapon_reloaded({.done=reload.finishesAt,.loaded=weapon.ammo,.spare=reload.reserve},reload.magazineCapacity,reload.durationTicks,tick,requested);
    weapon.ammo=next.loaded;
    reload.reserve=next.spare;
    reload.finishesAt=uint32_t(next.done);
}

void addWeaponReloadSystem(Simulation& sim,std::string systemName) {
    sim.addSystem(SystemAccess::named(std::move(systemName))
            .write<WeaponStateComponent,WeaponReloadComponent,ReloadIntentComponent>().stage("weapons.reload"),[](Simulation& current) {
        World& world=current.world();
        auto* weapons=world.prepareExistingWrite<WeaponStateComponent>();
        auto* magazines=world.prepareExistingWrite<WeaponReloadComponent>();
        auto* intents=world.prepareExistingWrite<ReloadIntentComponent>();
        if(!weapons || !magazines)return;
        const uint32_t tick=current.tick();
        for(size_t i=0;i<weapons->size();++i) {
            const Entity entity=weapons->entityAt(i);
            if(!world.alive(entity))continue;
            WeaponReloadComponent* reload=magazines->tryGet(entity.index);
            if(!reload)continue;
            WeaponStateComponent& weapon=weapons->dataAt(i);
            ReloadIntentComponent* intent=intents?intents->tryGet(entity.index):nullptr;
            const bool requested=intent && intent->requested;
            if(intent)intent->requested=false;
            stepWeaponReload(weapon,*reload,tick,requested);
        }
    });
}

void addReloadFireGateSystem(Simulation& sim,std::string systemName) {
    sim.addSystem(SystemAccess::named(std::move(systemName))
            .read<WeaponReloadComponent>().write<FireIntentComponent>().stage("weapons.reload"),[](Simulation& current) {
        World& world=current.world();
        auto* intents=world.prepareExistingWrite<FireIntentComponent>();
        if(!intents)return;
        const World& read=world;
        for(size_t i=0;i<intents->size();++i) {
            const Entity entity=intents->entityAt(i);
            if(!world.alive(entity))continue;
            const auto* reload=read.tryGetConst<WeaponReloadComponent>(entity);
            if(reload && reload->finishesAt && current.tick()<reload->finishesAt)
                intents->dataAt(i).requested=false;
        }
    });
}

void addHealthRegenerationSystem(Simulation& sim,std::string systemName) {
    sim.addSystem(SystemAccess::named(std::move(systemName))
            .write<HitPointsComponent,HealthRegenerationComponent>().stage("regeneration"),[](Simulation& current) {
        World& world=current.world();
        auto* healths=world.prepareExistingWrite<HitPointsComponent>();
        auto* regens=world.prepareExistingWrite<HealthRegenerationComponent>();
        if(!healths || !regens)return;
        for(size_t i=0;i<healths->size();++i) {
            const Entity entity=healths->entityAt(i);
            if(!world.alive(entity))continue;
            auto* regen=regens->tryGet(entity.index);
            if(!regen || !regen->enabled || regen->pointsPerSecond<=Real{} ||
               regen->pointsPerSecond>1000000_fx)continue;
            auto& health=healths->dataAt(i);
            if(health.maximum<=0 || health.current<=0)continue; // no implicit resurrection
            std::array<Real,2> growth{regen->remainder,regen->pointsPerSecond};
            health.current=CALL(health_grown)(items(std::span(growth)),health.current,health.maximum,value(current.dt()));
            regen->remainder=growth[0];
        }
    });
}

void addEnergyRegenerationSystem(Simulation& sim,std::string systemName) {
    sim.addSystem(SystemAccess::named(std::move(systemName))
            .write<EnergyRegenerationComponent>().stage("regeneration"),[](Simulation& current) {
        eachEcsMechanic<EnergyRegenerationComponent>(current.world(),
            [&](Entity,EnergyRegenerationComponent& energy) {
                if(!energy.enabled || energy.maximum<=Real{} ||
                   energy.perSecond<=Real{} || energy.perSecond>1000000_fx)return;
                energy.current=stepFixedResourceRegeneration(
                    fxMax(Real{},energy.current),energy.maximum,
                    energy.perSecond,current.dt());
            });
    });
}

void addTimedExpirySystem(Simulation& sim,std::string systemName) {
    sim.addSystem(SystemAccess::named(std::move(systemName))
            .read<TimedExpiryComponent>().changesStructure().stage("lifetime"),[](Simulation& current) {
        const World& world=current.world();
        std::vector<Entity> expired;
        world.eachExistingConst<TimedExpiryComponent>(
            [&](Entity entity,const TimedExpiryComponent& timer) {
                if(timer.expiresAtTick && current.tick()>=timer.expiresAtTick &&
                   world.alive(entity))expired.push_back(entity);
            });
        for(const Entity entity:expired)current.world().destroyLater(entity);
    });
}

} // namespace nemi::lib::mechanics
