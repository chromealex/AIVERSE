// Scenes of a story: story_scenes.fdg.
#include "engine/mechanics/fledge/Stories.h"
#include "engine/fledge/Call.h"

namespace nemi::fledge {
using namespace detail;

namespace {
::StoryLimits of(const StoryLimits& c) {
    return {.wait = c.wait, .skip = c.skip, .backlog = c.backlog, .rest = c.rest, .breath = c.breath, .pending = c.pending, .requests = c.requests, .low = c.low, .high = c.high, .first = c.first};
}
StoryRow row(const auto& list) { return {list.ptr, list.ptr + list.len}; }
}

std::string storyFault(const StoryRow& story) {
    const ThreadMemory memory;
    return text(nemi_fdg_story_fault(items(std::span(story))));
}
std::string storyLimitsFault(const StoryLimits& limits) {
    const SmallMemory memory;
    return text(nemi_fdg_story_limits_fault(of(limits)));
}
std::string storyStateFault(const StoryRow& story, const StoryLimits& limits, const StoryRow& state) {
    const ThreadMemory memory;
    return text(nemi_fdg_story_state_fault(items(std::span(story)), of(limits), items(std::span(state))));
}
StoryRow beginStory(const StoryRow& story, const StoryLimits& limits, const StoryRow& others) {
    const ThreadMemory memory;
    return row(nemi_fdg_story_begin(items(std::span(story)), of(limits), items(std::span(others))));
}
bool storyHolds(const StoryRow& story, const StoryRow& state, int32_t conditions) {
    const ThreadMemory memory;
    return nemi_fdg_story_holds(items(std::span(story)), items(std::span(state)), conditions);
}
StoryRow storyChoices(const StoryRow& story, const StoryRow& state) {
    const ThreadMemory memory;
    return row(nemi_fdg_story_choices(items(std::span(story)), items(std::span(state))));
}
int64_t storyGoesOn(int64_t line, int64_t own, int64_t usual) { return nemi_fdg_story_goes_on(line, own, usual); }
StoryRow stepStory(const StoryRow& story, const StoryLimits& limits, const StoryRow& state, int64_t tick, std::span<const StoryCommand> orders, const StoryRow& requests) {
    const ThreadMemory memory;
    return row(nemi_fdg_story_step(items(std::span(story)), of(limits), items(std::span(state)), tick, items(orders), items(std::span(requests))));
}

} // namespace nemi::fledge
