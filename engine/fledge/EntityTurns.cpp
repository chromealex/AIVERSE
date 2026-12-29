#include "EntityTurns.h"
#include "Call.h"
#include <algorithm>

namespace nemi::fledge {
using namespace detail;

std::vector<int64_t> planTurns(const TurnsAsked& a, std::array<int64_t, 5>& state) {
    const ThreadMemory memory;
    return copiedAs<int64_t>(nemi_fdg_turns_plan(items(a.items), items(a.waiting), items(a.wake), items(std::span(state)), a.tick, int64_t(std::min(a.visits, kMost)), int64_t(std::min(a.most, kMost))));
}

} // namespace nemi::fledge
