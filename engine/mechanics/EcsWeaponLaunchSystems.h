// Shared ECS weapon fire -> deferred projectile spawn.
// Compose with EcsProjectileSystems.h and EcsDamageSystems.h. Game modules
// provide input and configuration; no game-module dependency in this pipeline.
#pragma once
#include "engine/mechanics/Namespace.h"
#include "engine/mechanics/EcsDamageSystems.h"
#include "engine/mechanics/WeaponCadence.h"
#include "engine/core/FixedMath.h"
#include <algorithm>
#include <cstdint>
#include <limits>
#include <string>
#include <utility>
#include <vector>

namespace nemi::lib::mechanics {

struct WeaponParametersComponent {
    Real muzzleSpeed=20_fx;
    Real gravity{};
    Real radius=Real::fromRatio(1,20);
    uint32_t lifetime=60;
    uint32_t fireInterval=6;
    int32_t directDamage=25;
    Real firePeriod{}; // positive seconds opts into fractional cadence; zero uses fireInterval
};

struct WeaponStateComponent {
    int32_t ammo=30;
    uint32_t nextFireTick=0;
    Real remainingCooldown{}; // authoritative for firePeriod > 0; persist/hash with the owner
};

struct FireIntentComponent {
    Vec3 origin{};
    Vec3 direction{Real{},Real{},1_fx};
    bool requested=false;
};

struct ProjectileSpawnCommand {
    ProjectileFlightComponent flight;
    ProjectileDamageComponent damage;
};

struct ProjectileSpawnQueue {
    uint32_t nextShotId=1;
    std::vector<ProjectileSpawnCommand> pending;
};

bool validWeaponParameters(const WeaponParametersComponent& p);

// Shared post-acceptance weapon accounting. Call only after the host has
// validated its own firing rules (hitscan with rewind, unit target policy, etc.).
// This pure policy has no game-specific dependency, RNG use or structural ECS writes.
inline void commitAcceptedShot(int32_t& ammo,uint32_t& nextFireTick,
                               uint32_t now,uint32_t interval,
                               uint32_t* shots=nullptr) {
    --ammo;
    nextFireTick=now+interval;
    if(shots)++*shots;
}

// A fire request is consumed exactly once. Successful shots are collected
// in source Entity dense order, but no Entity is created while iterating the
// weapon pool. Config is read-only; ammo and fire intent are writable.
// In Fledge: engine/fledge/weapon_clock.fdg.
void addWeaponLaunchSystem(Simulation& sim,std::string name);

// Register after launch and before flight. Structural ECS changes occur only
// here, at their own system barrier, in the original source submission order.
void addProjectileSpawnSystem(Simulation& sim,std::string name);

} // namespace nemi::lib::mechanics
