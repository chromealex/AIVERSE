#pragma once
// A race from the start to the results (engine/mechanics/RaceSession.h). In Fledge: race_session.fdg.
#include <array>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace nemi::fledge {

using SessionRules = std::array<int64_t, 3>; // ticks until the signal, after the first one finished, after the signal
using SessionWords = std::array<int64_t, 9>; // phase, ticks: signal, first finished, end, pedals, step; are the first finished, pedals and step known
enum class SessionStep : int32_t { Refused = -1, Over, Waiting, Running, Started };
enum class Pedals : int32_t { Hold, Own, Computer };
struct SessionDriver {
    int32_t driver;
    Pedals role;
};

bool soundSessionRules(const SessionRules& rules);
bool soundSession(const SessionWords& s, std::span<const int64_t> racers, std::span<const int64_t> bots, std::span<const int64_t> places);
std::optional<SessionWords> startSession(const SessionRules& rules, std::span<const int64_t> racers, bool bots, bool line, uint32_t tick);
// `at`: place and speed of each of `who`. Rising by racer; none if something is not sound.
template <class S>
std::optional<std::vector<SessionDriver>> sessionPedals(SessionWords& s, std::span<const int64_t> racers, std::span<const bool> finished, std::span<const int64_t> bots,
                                                        std::span<const int64_t> who, std::span<const S> at, uint32_t tick);
SessionStep beginSession(SessionWords& s, uint32_t tick);
bool finishSession(const SessionRules& rules, SessionWords& s, uint32_t tick, bool came, bool all);
uint32_t shownLap(uint32_t lap, bool finished, uint32_t laps);

} // namespace nemi::fledge
