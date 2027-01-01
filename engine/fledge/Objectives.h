// Rounds of a match, its goals and races over checkpoints in Fledge (match_rounds.fdg, objectives.fdg and race.fdg, which say what each
// number is), for Fixed and for FloatReal where there are places and ways.
#pragma once
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

using Words = std::span<const int64_t>;
using State = std::span<int64_t>;
// Four numbers for each event, or one number, -1, if something is not sound.
using Told = std::vector<int64_t>;
inline bool unsound(const Told& told) { return told.size() == 1 && told[0] < 0; }

bool soundMatchRules(Words rules);
bool awardPoints(int64_t phase, State teams, int64_t team, uint64_t event, int64_t points);
// How many of the events gave points, or -1.
int32_t awardPoints(int64_t phase, State teams, Words scoring, Words events, uint64_t last);
int64_t pointsToWin(Words rules, Words teams, int64_t team);
struct MatchLead { int64_t team = -1, most = -1; };
MatchLead matchLead(Words teams, bool wins);
bool stepRounds(Words rules, State state, State teams, int64_t tick);
int32_t stepCaptureZone(State state, Words there, int64_t needs, int64_t tick);

enum class Goal : int32_t { ZoneRules, Zone, LifeRules, ExitRules, BombRules, Bomb, ClockRules, Clock, Watcher };
bool soundGoal(Goal what, Words words);
bool soundLives(Words state, Words players, Words gone);
bool soundExit(Words state, Words progress, Words gone);
bool soundRoute(Words state, Words racers);
Told stepGoalZone(Words rules, State state, int64_t zone, Words there, int64_t tick);
int32_t hillNow(int64_t turn, int64_t many, int64_t start, int64_t tick);
Told stepLives(Words rules, State state, State players, Words gone, Words deaths, int64_t tick);
// First how many have progress, a player and its ticks for each, then the events.
Told stepExit(Words rules, State state, Words progress, Words gone, Words inside, int64_t tick);
Told stepBombs(Words rules, State state, int64_t tick, int64_t site, bool down, Words defusers, Words pickups);
Told stepGates(int64_t gates, int64_t laps, State state, State racers, Words passed, int64_t tick);
Told gateStandings(Words racers);
bool startGoalClock(Words rules, State state, int64_t tick);
bool extendGoalClock(Words rules, State state, int64_t ticks);
Told stepGoalClock(Words rules, State state, int64_t tick, bool fought);
bool watcherDied(Words rules, State state, int64_t killer, int64_t tick);
Told stepWatcher(Words rules, State state, int64_t tick, Words others, int32_t turn);

template <class S> struct CartTrack {
    std::span<const S> points, ways, marks; // three numbers for a point
    S whole;
};
// The ways between the points and then all of it; empty if the track is not sound.
template <class S> std::vector<S> cartWays(std::span<const S> points, std::span<const S> marks);
template <class S> bool soundTrack(const CartTrack<S>& track);
template <class S> bool onTrack(const CartTrack<S>& track, S distance, std::span<S, 3> out);
template <class S> bool soundCartRules(std::span<const S, 3> numbers, Words rules);
template <class S> bool soundCart(S at, Words state);
template <class S> Told stepCart(std::span<const S, 3> numbers, Words rules, const CartTrack<S>& track, S& at, State state, int64_t pushers, int64_t defenders, int64_t tick);
template <class S> bool passesGate(std::span<const S, 7> gate, std::span<const S, 3> from, std::span<const S, 3> to);

template <class S> struct RacePlaces {
    std::span<const S> checks, slots;
};
template <class S> struct RaceRows {
    std::vector<int64_t> route, racers, states;
    std::vector<S> last; // where each racer was
};
template <class S> bool soundCourse(const RacePlaces<S>& places, int64_t laps);
template <class S> bool soundRaceRules(Words rules, std::span<const S, 2> speeds);
template <class S> bool soundRace(const RaceRows<S>& rows, int64_t tick);
// `samples`: `many` of a racer, a place and a speed, as they lie in memory.
template <class S> Told stepRaceRows(Words rules, std::span<const S, 2> speeds, const RacePlaces<S>& places, RaceRows<S>& rows, const void* samples, size_t many, Words asks, int64_t tick);
template <class S> std::vector<int32_t> raceOrder(const RacePlaces<S>& places, const RaceRows<S>& rows, std::vector<S>& far);
struct RaceStart { int64_t checkpoint = -1, slot = -1; };
RaceStart raceStart(Words racers, int64_t racer, size_t checkpoints, size_t slots);

} // namespace nemi::fledge
