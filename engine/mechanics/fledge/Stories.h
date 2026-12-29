#pragma once
// Scenes of a story (engine/fledge/story_scenes.fdg), asked in rows of numbers: the definitions and the state as that file describes them.
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace nemi::fledge {

using StoryRow = std::vector<int64_t>;
struct StoryLimits { int64_t wait, skip, backlog, rest, breath, pending, requests, low, high, first; };
struct StoryCommand { uint64_t id; int64_t kind, value; };

// What is wrong, or nothing.
std::string storyFault(const StoryRow& story);
std::string storyLimitsFault(const StoryLimits& limits);
std::string storyStateFault(const StoryRow& story, const StoryLimits& limits, const StoryRow& state);

// A fresh state, or nothing where the definitions, the limits or one of the other facts (id, value) are wrong.
StoryRow beginStory(const StoryRow& story, const StoryLimits& limits, const StoryRow& others);
bool storyHolds(const StoryRow& story, const StoryRow& state, int32_t conditions);
StoryRow storyChoices(const StoryRow& story, const StoryRow& state);
int64_t storyGoesOn(int64_t line, int64_t own, int64_t usual);
// The state after a tick, then its events, cues and remarks; nothing where the tick is refused.
StoryRow stepStory(const StoryRow& story, const StoryLimits& limits, const StoryRow& state, int64_t tick, std::span<const StoryCommand> orders, const StoryRow& requests);

} // namespace nemi::fledge
