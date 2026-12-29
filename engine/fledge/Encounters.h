// Statuses of an actor, when bosses come and what they do, and how mobs behave in Fledge (status_rules.fdg, boss_schedule.fdg,
// boss_brain.fdg and mobs.fdg, which say what each number is), for Fixed and for FloatReal where there are places and ways.
#pragma once
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace nemi::fledge {

using EncounterWords = std::span<const int64_t>;
using EncounterRow = std::vector<int64_t>;
// Numbers at the end of a row.
template <class... V> void put(EncounterRow& to, V... v) {
    const size_t n = to.size();
    to.resize(n + sizeof...(v));
    int64_t* at = to.data() + n;
    ((*at++ = int64_t(v)), ...);
}
// Structs in place: their memory as numbers of 64 bits.
struct EncounterMemory {
    void* data = nullptr;
    size_t words = 0;
};
template <class List> EncounterMemory memoryOf(List&& list) {
    return {const_cast<void*>(static_cast<const void*>(std::data(list))), std::size(list) * sizeof(*std::data(list)) / 8};
}

bool soundStatus(EncounterWords def);
int64_t applyStatus(EncounterWords def, EncounterMemory active, int32_t held, bool immune, int64_t source, uint64_t serial, uint32_t last, uint32_t tick);
// These write what they give to `out`.
void stepStatuses(EncounterWords defs, EncounterMemory active, uint32_t tick, EncounterRow& out);
std::string gameStatus(EncounterWords def, const std::string& slow, const std::string& every);

struct BossPlan {
    EncounterWords rules, windows, variants;
};
bool soundSchedule(const BossPlan& p);
bool scheduleAllows(EncounterWords rules, int64_t seen, int64_t latest, int64_t archetype);
int64_t scheduleRecorded(EncounterWords rules, int64_t seen, int64_t archetype);
int64_t chooseBoss(const BossPlan& p, std::span<int64_t, 5> state, int64_t before, std::span<int64_t, 2> chance);
void stepSchedule(const BossPlan& p, std::span<int64_t, 5> state, EncounterWords chosen, EncounterMemory requests, uint32_t tick, EncounterWords players, std::span<int64_t, 2> chance, EncounterRow& out);
int32_t findBossRequest(EncounterMemory requests, int64_t window, int64_t player);
bool bossCame(EncounterMemory requests, int64_t window, int64_t player, int64_t entity, uint32_t tick);
// Windows as they lie in the memory of the caller: how many bytes each has and where its marks begin.
struct BossWindows {
    EncounterMemory all;
    size_t size = 0, marks = 0;
};
bool bossWon(const BossWindows& w, EncounterMemory requests, int64_t entity, uint32_t tick);
int32_t cancelBosses(EncounterMemory requests, int64_t player);
bool usualWaves(const BossWindows& w, EncounterMemory requests, uint32_t tick, int64_t player);
int32_t bossWins(EncounterMemory requests, int64_t player);

template <class S> struct BossBook {
    int64_t id = 0;
    EncounterWords phases, attacks;
    std::span<const S> ranges;
    EncounterWords waves;
    std::span<const S> rings;
    EncounterWords rage;
};
struct BossMoment {
    uint32_t tick = 0;
    int64_t health = 0, most = 0;
    bool there = false, busy = false;
    int64_t rest = 0;
};
int64_t bossShare(int64_t harm, int64_t thousandths);
template <class S> bool soundBoss(const BossBook<S>& b);
template <class S> bool soundBossPhase(const BossBook<S>& b, bool first);
template <class S> void stepBoss(const BossBook<S>& b, std::span<int64_t> state, const BossMoment& now, S far, std::span<int64_t, 2> chance, EncounterRow& out);

template <class S> struct MobRules {
    std::span<const int64_t, 10> words;
    std::span<const S, 10> numbers;
};
template <class S> struct MobRun {
    std::span<int64_t, 5> state;
    std::span<S, 4> ways;
    std::span<const int64_t, 5> self;
    std::span<const S, 7> places;
    EncounterMemory seen, around;
    std::span<int64_t, 2> chance;
};
template <class S> bool soundMobs(const MobRules<S>& r);
template <class S> void keepApart(const MobRules<S>& r, int64_t id, std::span<const S, 7> places, S x, S y, EncounterMemory near, std::span<S, 2> out);
// `walks` tells whether there is a way to `point`.
template <class S> int32_t stepMob(const MobRules<S>& r, const MobRun<S>& run, uint32_t tick, std::span<S, 2> point, void* owner, bool (*walks)(void*), std::span<S, 4> out);

} // namespace nemi::fledge
