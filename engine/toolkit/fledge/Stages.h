#pragma once
// Things done one after another, and what may be done with something: stages.fdg.
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

struct ActionStep {
    int64_t action;
    uint64_t least, most;
};
struct ActionRun {
    uint64_t stage, since, tick;
    int32_t phase;
    bool begun;
};
struct ActionAnswers {
    bool (*begin)(void*, int64_t);
    int32_t (*look)(void*, int64_t);
    void (*end)(void*, int64_t, bool);
    void* owner;
};
bool stepActions(std::span<const ActionStep> plan, ActionRun& run, uint64_t tick, const ActionAnswers& answers);

struct TaggedAct {
    int64_t id, weight;
    uint64_t all, some, none;
};
// Places in the list, the heaviest first.
std::vector<int32_t> actsFor(std::span<const TaggedAct> list, uint64_t tags);

} // namespace nemi::fledge
