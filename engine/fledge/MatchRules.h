#pragma once
// Rules that every match has: who is out, who won, waves, automatic buildings, selling. For engine/game/StdRules.cpp. Written in
// Fledge (match_rules.fdg). `S` is Fixed or FloatReal.
#include <cstdint>
#include <span>
#include <vector>
#include "engine/core/Fixed.h"

namespace nemi::fledge {

struct MatchRules {
    int64_t limit;                            // ticks
    int32_t mode;                             // VictoryMode
    int32_t keyLoses, anyKey, hasTerritory;   // 1 or 0; anyKey: some type of the game is a key one
    int32_t byTeam;                           // 1: a side stays while one of its team does
    int32_t waveTeam;                         // the team of the first side that sends waves, 0 without one
};

struct MatchSide {
    enum Owns : int32_t { Any = 1, Built = 2, Units = 4, Key = 8, Structure = 16, Deployer = 32 };
    int64_t land; // cells
    int32_t slot, team;
    int32_t alive, waves, hasTickets; // 1 or 0; waves: it only sends them
    int32_t owns;                     // Owns
};

// The slots that are out now. `tickets`: of the team of each side.
template <class S> std::vector<int32_t> lostSides(const MatchRules& rules, std::span<const MatchSide> sides, std::span<const S> tickets);

// The team that has won, 0 for nobody; -1: the match goes on. `points`: of the team of each side; `share`: the part of
// `total` cells that wins.
template <class S>
int wonBy(const MatchRules& rules, std::span<const MatchSide> sides, std::span<const S> points, int64_t tick, S share, int64_t total);

struct MatchWave {
    int64_t tick, every;
    int32_t repeats; // -1: without end
    int32_t done;
    int32_t first, last; // its groups, without the last one
};

struct WaveGroup {
    int32_t kind, count;
};

// Send `count` units of `kind`. With kind -1 the wave has been sent, and `count` is how often by now.
struct WaveStep {
    int64_t count;
    int32_t wave, kind;
};

// `growth`: of the counts, each time the wave comes again.
template <class S>
std::vector<WaveStep> dueWaves(std::span<const MatchWave> waves, std::span<const S> growth, std::span<const WaveGroup> groups, int64_t tick);

// How far from the place of its wave a unit stands on one axis. `chance`: from 0 to 1.
template <class S> S waveOffset(S chance, S spread);

struct RandomBelow {
    int32_t (*ask)(void* context, int32_t n);
    void* context;
};

// The type to build for the player who asks for `wanted` (below 0, or not a type: any that they can); -1: none.
int pickBuilding(std::span<const int32_t> pool, std::span<const int32_t> canBuild, int64_t wanted, int32_t kinds, RandomBelow random);

// What a thing costs after `built` others.
template <class S> S grownCost(S cost, S growth, int64_t built);

// The part of its price that comes back for a thing with this health.
template <class S> S sellShare(S refund, S health, S full);

} // namespace nemi::fledge
