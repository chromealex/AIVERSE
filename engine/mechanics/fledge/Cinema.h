#pragma once
// Cutscenes, asked in rows of numbers: time_domains.fdg, quick_events.fdg, scene_rules.fdg and scene_runs.fdg say what stands where.
#include "engine/mechanics/fledge/Life.h"
#include <utility>

namespace nemi {
class Json;
}

namespace nemi::fledge {

using CinemaRow = std::span<int64_t>;

int64_t clockPace(int64_t much, int64_t of);
std::string clocksFault(LifeWords domains);
bool soundClockAsk(LifeWords domains, std::span<const int64_t, 6> ask);
bool soundClocks(LifeWords clocks, LifeWords active, int64_t next, int64_t last, bool begun);
bool clocksFit(LifeWords domains, LifeWords clocks, LifeWords active, int64_t next, int64_t last, bool begun);
// `active` and `events` have room for all that is asked, `count` requests are there. `told`: requests, events, the next number.
struct ClockTick {
    LifeWords domains;
    CinemaRow clocks, active;
    int32_t count;
    int64_t next, last;
    bool begun;
    int64_t tick;
    LifeWords add, cancel, tags;
    CinemaRow events, domainTicks;
};
bool stepClocks(const ClockTick& c, std::span<int64_t, 3> told);

bool soundKeyOptions(std::span<const int64_t, 5> options);
std::string keysFault(std::span<const int64_t, 16> keys, LifeWords steps);
std::pair<uint32_t, uint32_t> keysWindow(uint32_t open, uint32_t close, int64_t thousandths);
void startKeys(std::span<const int64_t, 16> keys, LifeWords steps, std::span<const int64_t, 5> options, uint32_t tick, std::span<int64_t, 14> to);
int32_t judgeKeys(std::span<const int64_t, 16> keys, LifeWords steps, std::span<int64_t, 14> progress, LifeWords inputs, uint32_t tick);
bool soundKeys(std::span<const int64_t, 14> progress);

template <class S> struct SceneSheet {
    std::array<int64_t, 8> head{};
    LifeWords cues;
    LifeRow &syncs, &waits, &listed, &keys, &steps, &marks, &actors;
    std::vector<S>& places;
    SceneSheet(LifeRoom& room, LifePlaces<S>& spots)
        : syncs(room.row()), waits(room.row()), listed(room.row()), keys(room.row()), steps(room.row()), marks(room.row()), actors(room.row()), places(spots.row()) {}
};
template <class S> std::string sceneFault(const SceneSheet<S>& sheet, LifeWords clocks, LifeWords presets);
std::string sceneRulesFault(LifeWords clocks, LifeWords presets, int64_t scenes);

std::vector<std::array<int64_t, 4>> sceneStopRows(LifeWords syncs, LifeWords keys);
template <class S> auto sceneStops(const SceneSheet<S>& sheet) { return sceneStopRows(sheet.syncs, sheet.keys); }

struct SceneRows {
    std::array<int64_t, 36> state{};
    LifeRow &done, &records, &markers, &people, &results, &queue, &ties;
    explicit SceneRows(LifeRoom& room)
        : done(room.row()), records(room.row()), markers(room.row()), people(room.row()), results(room.row()), queue(room.row()), ties(room.row()) {}
};
bool soundSceneTies(LifeWords ties);
bool soundScenePerson(std::span<const int64_t, 6> person);
bool soundSceneRecord(int64_t over, LifeWords markers);
bool soundScene(const SceneRows& rows);
template <class S> bool sceneFits(const SceneRows& rows, const SceneSheet<S>& sheet);

template <class S> struct SceneAsked {
    LifeRow &others, &othersPeople, &orders, &ties, &finished, &markers, &standing, &keys, &steps;
    std::vector<S>& spots;
    LifeWords arrived, options;
    SceneAsked(LifeRoom& room, LifePlaces<S>& places)
        : others(room.row()), othersPeople(room.row()), orders(room.row()), ties(room.row()), finished(room.row()), markers(room.row()), standing(room.row()),
          keys(room.row()), steps(room.row()), spots(places.row()) {}
};
// Fills `out` with the answer of scene_runs.fdg; false if it refuses, then nothing has changed.
template <class S> bool stepSceneRows(SceneRows& rows, const SceneSheet<S>& sheet, uint32_t tick, const SceneAsked<S>& asked, LifeRow& out);

// The numbers of scene_file.fdg. Throws JsonError.
void readScenes(const Json& file, LifeRow& out);

} // namespace nemi::fledge
