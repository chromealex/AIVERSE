#pragma once
// The game layer in Fledge (engine/fledge/game) works on a match that it gets from C++ and gives back: `runMatchSystem` and `callMatch` hand
// it over, and Simulation::settle() brings it home, at the latest at the end of the step (docs/fledge/world.md).
#include "engine/core/ECS.h"
#include "engine/core/Fixed.h"
#include <cstdint>
#include <string>
#include <vector>

namespace nemi { class Simulation; struct Command; }
namespace nemi::game {

// The systems, in the order of `_run_at` in engine/fledge/nemi_game_fdg.fdg.
enum class MatchSystem : int {
    Economy, Fields, Production, Construction, Settlers, Lanes, Garrison, Waves, Neutrals, Orders, Mech, Abilities,
    Effects, Originals, Targeting, Fieldops, WeaponCadence, Movement, Weapons, Projectiles, Encounters, Commerce, Raid,
    Progression, Environment, Death, Capture, Creep, Gridfields, Vision, Environment3, Modes, Victory, Triggers,
    Traffic, Dungeon, Fidelity, Transit, HeatWalls, Outcome, GameplayClock, ScriptTick, ScriptFlush,
};
// Number of searches submitted to Fledge batches during this call.
uint64_t runMatchSystem(Simulation& sim, MatchSystem system);
void runMatchCommand(Simulation& sim, const Command& command);

// What else C++ asks of a match: numbers in the order of the arguments of the function in engine/fledge/game/calls.fdg.
enum class MatchCall : int {
    DealDamage, CastAbility, AddHeroXp, EnvironmentDamage, CommerceAct, ApplyPayload, MembersAlive, CastPlayerAbility,
    CastPlayerAbilityFree, OrderUnits, ProgressionGrantXp, ProgressionGrantPerk, ProgressionChoose, ProgressionReroll,
    ProgressionOpen, RaidExtract, VictoryRules, WaveRules, AutoBuild, SellStructure, SpawnOnCell, MoveTo, Steer,
    OrbRange, PickupGoal, Reachable, EscapeBudget, EscapeAllowed, AimCandidates, GridBenchmark, GroupBenchmark, HeadlessReport, TriggerRules,
    ScriptAction, ScriptVeto, ScriptOrder,
};
struct MatchArgs {
    std::vector<int64_t> w;
    MatchArgs& add(int64_t v) { w.push_back(v); return *this; }
    MatchArgs& add(Real v);
    MatchArgs& text(const std::string& v);
    MatchArgs& add(const Vec3& v) { return add(v.x).add(v.y).add(v.z); }
    MatchArgs& add(Entity e) { return add(int64_t(e.packed())); }
};
// `more` gets what the function gives besides its result.
int64_t callMatch(Simulation& sim, MatchCall what, const MatchArgs& args, std::vector<int64_t>* more = nullptr);
Real matchReal(int64_t bits);
bool readSentCommand(const std::vector<int64_t>& words, Command& out);
std::string readMatchText(const std::vector<int64_t>& words);

// A computer player thinks; its commands go to the simulation.
void thinkInMatch(Simulation& sim, uint8_t player);

}   // namespace nemi::game
