// The rules of the duel that tests the network of battles, and its players without a person, in Fledge (hero_duel.fdg, battle_report.fdg).
// S is the number of the simulation: Fixed or FloatReal.
#pragma once
#include <array>
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace nemi::fledge::duel {

template <class S> using Places = std::array<S, 4>; // x and z, then those where it comes back
using Facts = std::array<int32_t, 14>;              // places as in Fact
enum Fact { Slot, Team, Hp, MostHp, Harm, Cool, Away, Dash, Kills, Deaths, Way, Length, AimWay, Buttons };
template <class S> using Shot = std::array<S, 4>; // x and z, then the way in a tick
struct ShotFacts {
    int32_t owner = 0, team = 0, left = 0, killed = -1; // ticks left, 0: gone; the slot of the hero that it killed
};
struct Rules {
    int32_t size = 30, kills = 10;
    uint32_t ticks = 2400, rate = 20; // ticks in a second
};
struct Thumbs {
    uint64_t nextTurn = 0, nextInput = 0; // ms
    int64_t last = -1;                    // the stick that it sent
    float x = 0, z = 0;
};
struct Chance {
    uint64_t state = 0, step = 1;
};
struct Did {
    bool dashed = false, steered = false; // then the stick is Thumbs::last
};

std::string map(int players, int ticks, int kills);
int verdict(std::span<const Facts> heroes, const Rules& rules, uint32_t tick); // the team, -1 for a draw, 0 while it goes on
void steer(Facts& hero, int64_t said);
template <class S> void home(Places<S>& out, size_t i, size_t n, int64_t size);
template <class S> void press(Places<S>& at, Facts& hero, int64_t said, const Rules& rules);
// `shots` has room for one more of each hero after those that fly. Gives how many are new, -1 when the duel is over.
template <class S> int step(std::span<Places<S>> at, std::span<Facts> heroes, std::span<Shot<S>> shots, std::span<ShotFacts> facts, size_t flying, const Rules& rules, uint32_t tick);
template <class S> Did think(Thumbs& thumbs, Chance& chance, int slot, uint64_t now, std::span<const Places<S>> at, std::span<const Facts> heroes);

void times(std::vector<double>& ms, std::array<double, 3>& out); // the middle, the one that 1 in 100 is above, the largest
std::string line(std::span<const int64_t, 16> counts, std::span<const double, 11> numbers);

} // namespace nemi::fledge::duel
