// Small helpers shared by the unit module implementation files (not part of the public API).
#pragma once
#include "GameCore.h"
#include "Progression.h"   // in-match progression hooks (rules "progression")
#include "Helpers.h"

namespace aiverse::game {
// Scheduling storage is installed once at script setup, before callbacks can run.
template<class T> T& scriptPart(World& w, const ScriptStore& st) {
    return st.scheduleSeat.valid() ? w.get<T>(st.scheduleSeat) : *w.resource<T>();
}
template<class T> const T& scriptPart(const World& w, const ScriptStore& st) {
    return st.scheduleSeat.valid() ? *w.tryGetConst<T>(st.scheduleSeat) : *w.resourceConst<T>();
}
// Only native command games without a Lua stream need the extra v19 field.
inline bool hasNativeCooldowns(const World& world) {
    const auto* st = world.resourceConst<ScriptStore>();
    return st && !st->userScripts && world.countExisting<ScriptCooldowns>() != 0;
}
// Declared access of GameCore's tick systems by system name (GameCoreAccess.cpp); throws for an unknown name.
SystemAccess coreSystemAccess(const std::string& name);
void sysFields(Simulation& sim);
void sysTargeting(Simulation& sim);
// Characters of a shared match among units (SharedMatch.cpp); called only when the host systems have characters.
void setupSharedCharacters(Simulation& sim, const Json& rules);
void sysSharedBodies(Simulation& sim);       // before the host's systems
void sysSharedCharacters(Simulation& sim);   // right after them
void sysSharedDamage(Simulation& sim);       // before "death"
SystemAccess sharedAccess(const GameCore& core, const char* name);
// False when the host's own walls stand between a unit and the character `target`; true for any other target.
bool characterInSight(Simulation& sim, Vec3 from, Entity target);
void sysWeapons(Simulation& sim);
void sysProjectiles(Simulation& sim);
void sysAbilities(Simulation& sim);
void sysDeath(Simulation& sim);
void sysProjectilePrograms(Simulation& sim, const std::vector<Entity>& projectiles);
void sysMovement(Simulation& sim);
void sysMech(Simulation& sim);
void sysFidelity(Simulation& sim);
void sysOriginals(Simulation& sim);
void sysModes(Simulation& sim);
void sysEconomy(Simulation& sim);
void sysProduction(Simulation& sim);
void sysGarrison(Simulation& sim);
void sysSettlers(Simulation& sim);
void sysDungeon(Simulation& sim);
void sysSendGroups(Simulation& sim);
void sysConstruction(Simulation& sim);
void sysNeutrals(Simulation& sim);
void sysOrders(Simulation& sim);
void sysEffects(Simulation& sim);
void sysLanes(Simulation& sim);
void sysRoutes(Simulation& sim);
void sysCreep(Simulation& sim);
void sysTransit(Simulation& sim);
void sysMatchStats(Simulation& sim, bool pointStats);
void sysCapture(Simulation& sim);
void sysVision(Simulation& sim);
void updateFogMemory(Simulation& sim, const Rules& rules, const GameCore& queries);
uint8_t matchTeam(Simulation& sim, uint8_t player);
int mapRegionAt(const GameState& state, Vec3 point);
// Legacy ABI v2 offers and replay must agree on the installed ECS declaration.
bool compatibleNativeCode(const NativeModule& installed, const NativeModule& candidate);
// Whether any gameplay data pool written by game code is in use (Save.cpp; saves then need version 18).
bool usesGameplayData(const World& w);
}
