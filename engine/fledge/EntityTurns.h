#pragma once
// Whose turn it is to work: entity_turns.fdg.
#include <array>
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

// Of `state`: 1 if there was a tick before, that tick, the ids + 1 of the last ones of both kinds that were served, 1 if a woken one is next.
struct TurnsAsked {
    std::span<const int64_t> items;   // an id, 1 if it is due
    std::span<const int64_t> waiting; // an id, since which tick, 1 if it was woken
    std::span<const int64_t> wake;
    int64_t tick = 0;
    size_t visits = 0, most = 0;
};
// How many left, came, were woken, were woken in vain, are served as woken ones, wait on as woken ones and are served; then rows as `waiting` has them,
// first those that are served. Nothing if something is not sound.
std::vector<int64_t> planTurns(const TurnsAsked& asked, std::array<int64_t, 5>& state);

} // namespace nemi::fledge
