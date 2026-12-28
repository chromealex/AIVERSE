// What characters notice of others in Fledge (senses.fdg, which says what each word is), for Fixed and for FloatReal.
#pragma once
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace nemi::fledge {

// Words of 8 bytes: whole numbers, and numbers of the type S as they lie in memory.
using SenseWords = std::span<const int64_t>;

// Asked by the places of a watcher and of a target or a noise in their lists.
struct SenseQuestions {
    void* owner = nullptr;
    bool (*sees)(void*, int32_t, int32_t) = nullptr;
    int64_t (*comesThrough)(void*, int32_t, int32_t) = nullptr;
};

int64_t senseScaled(int64_t value, int64_t milli);
int64_t senseFaded(int64_t lifetime, int64_t laid, int64_t strength, int64_t tick);
int32_t senseLevel(int64_t meter, int64_t suspicious, int64_t searching, int64_t alert);
int64_t senseDisguised(SenseWords words, int64_t disguise, int64_t team, int64_t zone);

template <class S> std::string sensesWrong(SenseWords words);
template <class S> bool soundSenseRules(SenseWords words);
template <class S> bool soundSenseState(SenseWords words);
// The zone. `strengths` gets the one of the zone and the one that counts.
template <class S> int32_t senseSight(SenseWords words, int32_t watcher, int32_t target, std::span<int64_t, 2> strengths, S& far);
// `noise`: its place and its radius.
template <class S> int64_t senseLoud(std::span<const S, 4> noise, int64_t loudness, S x, S y, S z);
template <class S> std::vector<int64_t> sensePlan(SenseWords words, int32_t place, std::span<const int32_t> goals, int64_t most);
// Empty if something is not sound.
template <class S> void senseStep(SenseWords words, const SenseQuestions& ask, std::vector<int64_t>& out);

} // namespace nemi::fledge
