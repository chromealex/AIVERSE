// Universal ECS timed gameplay building blocks.
// Works with characters, units, vehicles, turrets, spells and project-native
// entities. The host supplies inputs/config; no game-specific module dependencies.
#pragma once
#include "engine/mechanics/Namespace.h"
#include "engine/mechanics/EcsWeaponLaunchSystems.h"
#include "engine/mechanics/FixedRegeneration.h"
#include <algorithm>
#include <cstdint>
#include <limits>
#include <string>
#include <utility>
#include <vector>

namespace nemi::lib::mechanics {

// Mutable state is owned by ECS, not copied into a per-game state machine.
struct WeaponReloadComponent {
    int32_t reserve=0;
    int32_t magazineCapacity=30;
    uint32_t durationTicks=60;
    uint32_t finishesAt=0; // 0 means idle; finish tick is strictly positive
};
struct ReloadIntentComponent {bool requested=false;};

// Deterministic shared one-tick reload policy, also usable from transitional
// legacy host adapters. The native actor adapter feeds the CharacterWeapons
// component values without introducing a second mutable weapon state.
// In Fledge: engine/fledge/weapon_clock.fdg.
void stepWeaponReload(WeaponStateComponent& weapon,WeaponReloadComponent& reload,uint32_t tick,bool requested);

// A transport adapter may compose an Actor's legacy save fields into these
// data-only parameters; systems and adapters MUST both use this one function.

// Register before weapon launch. Completion occurs before a new reload request
// is considered; requests are consumed even when no ammo/reserve is available.
// External systems should only submit one-tick ReloadIntent values.
void addWeaponReloadSystem(Simulation& sim,std::string systemName);

// Optional gate, immediately after reload and before weapon launch: a weapon
// reloading cannot emit a shot. FireIntent is consumed once, not buffered.
void addReloadFireGateSystem(Simulation& sim,std::string systemName);

// Health uses the SAME HitPointsComponent as the generic impact/damage system.
// Fractional fixed-point remainder is persistent and included in snapshots.
struct HealthRegenerationComponent {
    Real pointsPerSecond{};
    Real remainder{};
    bool enabled=true;
};
void addHealthRegenerationSystem(Simulation& sim,std::string systemName);

struct EnergyRegenerationComponent {
    Real current{};
    Real maximum=100_fx;
    Real perSecond{};
    bool enabled=true;
};
void addEnergyRegenerationSystem(Simulation& sim,std::string systemName);

struct TimedExpiryComponent {
    uint32_t expiresAtTick=0; // zero means infinite lifetime
};
void addTimedExpirySystem(Simulation& sim,std::string systemName);

} // namespace nemi::lib::mechanics
