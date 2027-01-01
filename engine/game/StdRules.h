#pragma once
// Rules that every match has unless its game brings scripts/std/<name>.lua: victory, waves, automatic buildings, selling. What
// they decide is in Fledge (engine/fledge/match_rules.fdg); here it meets the world. Also the questions about the world that
// those rules share with the `core` table of Lua (ScriptStd.cpp).
#include "GameCore.h"
#include <optional>

namespace nemi::game {

void sysVictoryRules(Simulation& sim);   // every kVictoryPeriod ticks
void sysWaveRules(Simulation& sim);
void autoBuild(Simulation& sim, uint8_t player, int64_t type);   // type: of the pool, below 0: any that the player can build
void sellStructure(Simulation& sim, uint8_t player, Entity structure);
inline constexpr uint32_t kVictoryPeriod = 10;

struct LaneSpawner { Entity from; uint16_t type; int count; uint8_t owner; };

bool sendsWaves(const GameState& state, uint8_t slot);
int ownedKinds(Simulation& sim, uint8_t slot);   // fledge::MatchSide::Owns
bool anyKeyType(const Rules& rules);
int64_t victoryLimit(Simulation& sim);           // ticks
int64_t laneWaveTicks(Simulation& sim);          // between lane waves; -1: none
std::vector<LaneSpawner> laneSpawners(Simulation& sim);
std::optional<Vec3> waveObjective(Simulation& sim, uint8_t player, Vec3 from);
Entity spawnOnCell(Simulation& sim, uint16_t type, uint8_t owner, Vec3 at, int radius);   // null: no free cell

} // namespace nemi::game
