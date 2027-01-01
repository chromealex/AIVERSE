#include "Objectives.h"
#include "Call.h"
#include "engine/core/Fixed.h"

namespace nemi::fledge {
using detail::Items;
using detail::items;
using detail::pick;
using detail::SmallMemory;
using detail::value;

namespace {
template <class List> Told told(const List& list) { return Told(list.ptr, list.ptr + list.len); }
}

bool soundMatchRules(Words rules) { return nemi_fdg_match_sound(items(rules)); }
bool awardPoints(int64_t phase, State teams, int64_t team, uint64_t event, int64_t points) {
    return nemi_fdg_match_award(phase, items(teams), team, int64_t(event), points);
}
int32_t awardPoints(int64_t phase, State teams, Words scoring, Words events, uint64_t last) {
    return nemi_fdg_match_award_all(phase, items(teams), items(scoring), items(events), int64_t(last));
}
int64_t pointsToWin(Words rules, Words teams, int64_t team) { return nemi_fdg_match_points_to_win(items(rules), items(teams), team); }
MatchLead matchLead(Words teams, bool wins) {
    MatchLead out;
    out.team = nemi_fdg_match_lead(items(teams), wins ? 2 : 1, items(std::span(&out.most, 1)));
    return out;
}
bool stepRounds(Words rules, State state, State teams, int64_t tick) {
    return nemi_fdg_match_step(items(rules), items(state), items(teams), tick);
}
int32_t stepCaptureZone(State state, Words there, int64_t needs, int64_t tick) {
    return nemi_fdg_match_capture(items(state), items(there), needs, tick);
}

bool soundGoal(Goal what, Words words) { return nemi_fdg_objectives_sound(int32_t(what), items(words)); }
bool soundLives(Words state, Words players, Words gone) {
    const SmallMemory memory;
    return nemi_fdg_objectives_sound_lives(items(state), items(players), items(gone));
}
bool soundExit(Words state, Words progress, Words gone) { return nemi_fdg_objectives_sound_exit(items(state), items(progress), items(gone)); }
bool soundRoute(Words state, Words racers) {
    const SmallMemory memory;
    return nemi_fdg_objectives_sound_route(items(state), items(racers));
}
Told stepGoalZone(Words rules, State state, int64_t zone, Words there, int64_t tick) {
    const SmallMemory memory;
    return told(nemi_fdg_objectives_zone(items(rules), items(state), zone, items(there), tick));
}
int32_t hillNow(int64_t turn, int64_t many, int64_t start, int64_t tick) { return nemi_fdg_objectives_hill(turn, many, start, tick); }
Told stepLives(Words rules, State state, State players, Words gone, Words deaths, int64_t tick) {
    const SmallMemory memory;
    return told(nemi_fdg_objectives_lives(items(rules), items(state), items(players), items(gone), items(deaths), tick));
}
Told stepExit(Words rules, State state, Words progress, Words gone, Words inside, int64_t tick) {
    const SmallMemory memory;
    return told(nemi_fdg_objectives_exit(items(rules), items(state), items(progress), items(gone), items(inside), tick));
}
Told stepBombs(Words rules, State state, int64_t tick, int64_t site, bool down, Words defusers, Words pickups) {
    const SmallMemory memory;
    return told(nemi_fdg_objectives_bomb(items(rules), items(state), tick, site, down, items(defusers), items(pickups)));
}
Told stepGates(int64_t gates, int64_t laps, State state, State racers, Words passed, int64_t tick) {
    const SmallMemory memory;
    return told(nemi_fdg_objectives_route(gates, laps, items(state), items(racers), items(passed), tick));
}
Told gateStandings(Words racers) {
    const SmallMemory memory;
    return told(nemi_fdg_objectives_standings(items(racers)));
}
bool startGoalClock(Words rules, State state, int64_t tick) { return nemi_fdg_objectives_start_clock(items(rules), items(state), tick); }
bool extendGoalClock(Words rules, State state, int64_t ticks) { return nemi_fdg_objectives_extend(items(rules), items(state), ticks); }
Told stepGoalClock(Words rules, State state, int64_t tick, bool fought) {
    const SmallMemory memory;
    return told(nemi_fdg_objectives_clock(items(rules), items(state), tick, fought));
}
bool watcherDied(Words rules, State state, int64_t killer, int64_t tick) {
    return nemi_fdg_objectives_died(items(rules), items(state), killer, tick);
}
Told stepWatcher(Words rules, State state, int64_t tick, Words others, int32_t turn) {
    const SmallMemory memory;
    return told(nemi_fdg_objectives_watch(items(rules), items(state), tick, items(others), turn));
}

#define CALL(name) pick<S>(nemi_fdg_##name, nemi_fdg_##name##_float)
#define TRACK(t) items((t).points), items((t).ways), items((t).marks), value((t).whole)

template <class S> std::vector<S> cartWays(std::span<const S> points, std::span<const S> marks) {
    const SmallMemory memory;
    return detail::copiedAs<S>(CALL(objectives_track)(items(points), items(marks)));
}
template <class S> bool soundTrack(const CartTrack<S>& t) { return CALL(objectives_sound_track)(TRACK(t)); }
template <class S> bool onTrack(const CartTrack<S>& t, S distance, std::span<S, 3> out) {
    return CALL(objectives_on_track)(TRACK(t), value(distance), items(out));
}
template <class S> bool soundCartRules(std::span<const S, 3> numbers, Words rules) {
    return CALL(objectives_sound_cart_rules)(items(numbers), items(rules));
}
template <class S> bool soundCart(S at, Words state) { return CALL(objectives_sound_cart)(value(at), items(state)); }
template <class S> Told stepCart(std::span<const S, 3> numbers, Words rules, const CartTrack<S>& t, S& at, State state, int64_t pushers, int64_t defenders, int64_t tick) {
    const SmallMemory memory;
    return told(CALL(objectives_cart)(items(numbers), items(rules), TRACK(t), items(std::span(&at, 1)), items(state), pushers, defenders, tick));
}
template <class S> bool passesGate(std::span<const S, 7> gate, std::span<const S, 3> from, std::span<const S, 3> to) {
    return CALL(objectives_passes)(items(gate), items(from), items(to));
}

template <class S> bool soundCourse(const RacePlaces<S>& p, int64_t laps) { return CALL(race_sound_course)(items(p.checks), items(p.slots), laps); }
template <class S> bool soundRaceRules(Words rules, std::span<const S, 2> speeds) { return CALL(race_sound_rules)(items(rules), items(speeds)); }
template <class S> bool soundRace(const RaceRows<S>& r, int64_t tick) {
    const SmallMemory memory;
    return CALL(race_sound_state)(items(Words(r.route)), items(Words(r.racers)), items(Words(r.states)), items(std::span<const S>(r.last)), tick);
}
template <class S> Told stepRaceRows(Words rules, std::span<const S, 2> speeds, const RacePlaces<S>& p, RaceRows<S>& r, const void* samples, size_t many, Words asks, int64_t tick) {
    const SmallMemory memory;
    const Items seen{const_cast<void*>(samples), many * 7, 8};
    return told(CALL(race_step)(items(rules), items(speeds), items(p.checks), items(p.slots), items(State(r.route)), items(State(r.racers)),
                                items(State(r.states)), items(std::span<S>(r.last)), seen, seen, items(asks), tick));
}
template <class S> std::vector<int32_t> raceOrder(const RacePlaces<S>& p, const RaceRows<S>& r, std::vector<S>& far) {
    const SmallMemory memory;
    far.resize(r.last.size() / 3);
    return detail::copiedAs<int32_t>(CALL(race_standings)(items(p.checks), items(Words(r.racers)), items(std::span<const S>(r.last)), items(std::span<S>(far))));
}
RaceStart raceStart(Words racers, int64_t racer, size_t checkpoints, size_t slots) {
    const SmallMemory memory;
    const auto at = nemi_fdg_race_again(items(racers), racer, int32_t(checkpoints), int32_t(slots));
    return at.len == 2 ? RaceStart{at.ptr[0], at.ptr[1]} : RaceStart{};
}

#define BOTH(S) \
    template std::vector<S> cartWays(std::span<const S>, std::span<const S>); \
    template bool soundTrack(const CartTrack<S>&); \
    template bool onTrack(const CartTrack<S>&, S, std::span<S, 3>); \
    template bool soundCartRules(std::span<const S, 3>, Words); \
    template bool soundCart(S, Words); \
    template Told stepCart(std::span<const S, 3>, Words, const CartTrack<S>&, S&, State, int64_t, int64_t, int64_t); \
    template bool passesGate(std::span<const S, 7>, std::span<const S, 3>, std::span<const S, 3>); \
    template bool soundCourse(const RacePlaces<S>&, int64_t); \
    template bool soundRaceRules(Words, std::span<const S, 2>); \
    template bool soundRace(const RaceRows<S>&, int64_t); \
    template Told stepRaceRows(Words, std::span<const S, 2>, const RacePlaces<S>&, RaceRows<S>&, const void*, size_t, Words, int64_t); \
    template std::vector<int32_t> raceOrder(const RacePlaces<S>&, const RaceRows<S>&, std::vector<S>&);
BOTH(Fixed)
BOTH(FloatReal)

} // namespace nemi::fledge
