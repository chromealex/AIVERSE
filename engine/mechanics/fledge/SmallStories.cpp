// Small stories: small_stories.fdg.
#include "engine/fledge/Call.h"
#include "engine/mechanics/Narrative.h"

namespace nemi::lib::mechanics {

using namespace fledge::detail;

namespace {

struct Rows {
    std::vector<int64_t> keys, values;
    explicit Rows(const std::map<int64_t, int64_t>& from) {
        keys.reserve(from.size());
        values.reserve(from.size());
        for (const auto& [key, value] : from) {
            keys.push_back(key);
            values.push_back(value);
        }
    }
};

struct Packed {
    std::vector<::TalePlace> places;
    std::vector<::TaleChoice> choices;
    std::vector<::TaleFact> facts;
    explicit Packed(const Story& graph) {
        places.reserve(graph.size());
        for (const auto& [key, node] : graph) {
            places.push_back({.key = key, .id = node.id, .choices = int32_t(node.choices.size()), .text = !node.textKey.empty()});
            for (const auto& c : node.choices) {
                choices.push_back({.id = c.id, .next = c.next, .conditions = int32_t(c.conditions.size()), .changes = int32_t(c.changes.size()), .text = !c.textKey.empty()});
                for (const auto& f : c.conditions) facts.push_back({.key = f.key, .low = f.minimum, .high = f.maximum, .adds = false});
                for (const auto& f : c.changes) facts.push_back({.key = f.key, .low = f.value, .high = f.value, .adds = f.add});
            }
        }
    }
};

#define PACKED(p) items(std::span(p.places)), items(std::span(p.choices)), items(std::span(p.facts))

} // namespace

bool valid(const Story& graph) {
    const ThreadMemory memory;
    const Packed p(graph);
    return nemi_fdg_small_story_valid(PACKED(p));
}

std::optional<StoryState> beginStory(const Story& graph, int64_t node, std::map<int64_t, int64_t> facts) {
    const ThreadMemory memory;
    const Packed p(graph);
    const Rows known(facts);
    if (!nemi_fdg_small_story_may_begin(PACKED(p), node, items(std::span(known.keys)))) return {};
    StoryState s;
    s.node = node;
    s.facts = std::move(facts);
    s.visits[node] = 1;
    return s;
}

std::vector<int64_t> storyChoices(const Story& graph, const StoryState& s) {
    if (s.complete) return {};
    const ThreadMemory memory;
    const Packed p(graph);
    const Rows known(s.facts);
    return copiedAs<int64_t>(nemi_fdg_small_story_choices(PACKED(p), s.node, items(std::span(known.keys)), items(std::span(known.values))));
}

bool chooseStory(const Story& graph, StoryState& state, int64_t id, uint64_t command) {
    if (state.complete || command <= state.lastCommand) return false;
    const ThreadMemory memory;
    const Packed p(graph);
    const Rows known(state.facts), visits(state.visits);
    const auto told = nemi_fdg_small_story_choose(PACKED(p), state.node, id, items(std::span(known.keys)), items(std::span(known.values)), items(std::span(visits.keys)), items(std::span(visits.values)));
    const int64_t* n = told.ptr;
    if (n[0] < 0) return false;
    const auto table = [](const int64_t* from, int64_t count) {
        std::map<int64_t, int64_t> out;
        for (int64_t i = 0; i < count; ++i) out.emplace_hint(out.end(), from[i], from[count + i]);
        return out;
    };
    state.node = n[0];
    state.complete = n[0] == 0;
    state.lastCommand = command;
    state.facts = table(n + 2, n[1]);
    state.visits = table(n + 2 + 2 * n[1], (told.len - 2) / 2 - n[1]);
    return true;
}

} // namespace nemi::lib::mechanics
