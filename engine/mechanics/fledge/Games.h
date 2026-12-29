#pragma once
// Ball games: rows of numbers for sports.fdg (the rules) and sports_team.fdg (how a team stands, the player of the machine), which say what stands where.
#include "engine/core/Random.h"
#include "engine/mechanics/fledge/Life.h"

namespace nemi::fledge {

template <class S> struct GameRules {
    std::array<int64_t, 16> whole;
    std::array<S, 12> real;
    std::array<S, 7> field;
    int32_t boundary = 0;
    std::vector<S>& spots;
};
template <class S> struct GameNow {
    std::array<int64_t, 21> whole;
    std::array<S, 6> real;
    std::vector<int64_t>& stunned; // with room for all players
    std::array<int32_t, 1> many{};
    std::vector<int64_t>& players;
    std::vector<S>& bodies;
};
template <class S> struct GameTeam {
    std::array<int64_t, 5> whole;
    std::array<S, 9> real;
    int64_t id = 0;
    std::vector<int64_t>& slots;
    std::vector<S>& places;
    std::vector<int64_t>& mates;
    std::array<int64_t, 6> memory;
    std::vector<int64_t>& held;
};

template <class S> bool soundGameField(std::span<const S, 7> field, int32_t boundary, std::span<const S> spots);
template <class S> bool soundGameRules(std::span<const int64_t, 16> whole, std::span<const S, 12> real);
template <class S> bool soundGame(const GameNow<S>& now);
int32_t gameAttacks(std::span<const int64_t, 16> rules, std::span<const int64_t, 21> now, int64_t team);
int64_t gameTicksLeft(std::span<const int64_t, 16> rules, std::span<const int64_t, 21> now);
template <class S> void ballRolled(std::span<S, 4> ball, S friction, S dt, int64_t ticks);
template <class S> int64_t ballMeets(std::span<S, 4> ball, S friction, S pickup, S x, S y, S speed, S dt, int64_t horizon);
template <class S> bool stepGame(const GameRules<S>& rules, GameNow<S>& now, int64_t tick, S dt, LifeWords actions, std::span<const S> targets, Random& rng, LifeRow& events);

template <class S> bool soundTeam(int64_t id, LifeWords slots, std::span<const S> places);
template <class S> bool soundTeamSettings(std::span<const int64_t, 5> whole, std::span<const S, 9> real);
bool soundTeamMemory(LifeWords held, std::span<const int64_t, 6> memory);
template <class S> std::array<S, 2> teamTarget(std::span<const S, 7> field, std::span<const S, 7> place, int32_t way, int32_t phase, S x, S y);
template <class S> void teamAssigned(std::span<const S, 7> field, LifeWords slots, std::span<const S> places, int32_t way, LifeWords mates, std::span<const S> at, LifeWords held, std::vector<int32_t>& out);
// `what` and `goes` have room for an order of each player of the team; `team.held` becomes who has which slot now.
template <class S> bool planTeam(GameTeam<S>& team, const GameRules<S>& rules, const GameNow<S>& now, int64_t whose, int64_t tick, S dt, Random& rng, LifeRow& what, std::vector<S>& goes);

} // namespace nemi::fledge
