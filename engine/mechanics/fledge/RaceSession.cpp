#include "engine/mechanics/fledge/RaceSession.h"
#include "engine/core/Fixed.h"
#include "engine/fledge/Call.h"
#include <algorithm>

namespace nemi::fledge {
using namespace detail;

bool soundSessionRules(const SessionRules& rules) { return nemi_fdg_race_session_sound_rules(items(std::span(rules))); }
bool soundSession(const SessionWords& s, std::span<const int64_t> racers, std::span<const int64_t> bots, std::span<const int64_t> places) {
    return nemi_fdg_race_session_sound(items(std::span(s)), items(racers), items(bots), items(places));
}
std::optional<SessionWords> startSession(const SessionRules& rules, std::span<const int64_t> racers, bool bots, bool line, uint32_t tick) {
    const SmallMemory memory;
    const auto words = nemi_fdg_race_session_start(items(std::span(rules)), items(racers), bots, line, tick);
    SessionWords s;
    if (words.len != int64_t(s.size())) return {};
    std::copy_n(words.ptr, s.size(), s.begin());
    return s;
}
template <class S>
std::optional<std::vector<SessionDriver>> sessionPedals(SessionWords& s, std::span<const int64_t> racers, std::span<const bool> finished, std::span<const int64_t> bots,
                                                        std::span<const int64_t> who, std::span<const S> at, uint32_t tick) {
    std::vector<SessionDriver> out(who.size());
    const Items told{out.data(), out.size() * 2, 4};
    if (!pick<S>(nemi_fdg_race_session_pedals, nemi_fdg_race_session_pedals_float)(items(std::span(s)), items(racers), items(finished), items(bots), items(who), items(at), tick, told)) return {};
    return out;
}
template std::optional<std::vector<SessionDriver>> sessionPedals(SessionWords&, std::span<const int64_t>, std::span<const bool>, std::span<const int64_t>, std::span<const int64_t>,
                                                                 std::span<const Fixed>, uint32_t);
template std::optional<std::vector<SessionDriver>> sessionPedals(SessionWords&, std::span<const int64_t>, std::span<const bool>, std::span<const int64_t>, std::span<const int64_t>,
                                                                 std::span<const FloatReal>, uint32_t);
SessionStep beginSession(SessionWords& s, uint32_t tick) { return SessionStep(nemi_fdg_race_session_begin(items(std::span(s)), tick)); }
bool finishSession(const SessionRules& rules, SessionWords& s, uint32_t tick, bool came, bool all) {
    return nemi_fdg_race_session_finish(items(std::span(rules)), items(std::span(s)), tick, came, all);
}
uint32_t shownLap(uint32_t lap, bool finished, uint32_t laps) { return uint32_t(nemi_fdg_race_session_shown_lap(lap, finished, laps)); }

} // namespace nemi::fledge
