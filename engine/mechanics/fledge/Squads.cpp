// The C++ side of squads.fdg.
#include "engine/mechanics/fledge/Squads.h"
#include "engine/fledge/Call.h"

namespace nemi::fledge {
namespace {

using namespace detail;

#define BOTH(name) pick<S>(nemi_fdg_##name, nemi_fdg_##name##_float)
#define PLACE(p) value(p[0]), value(p[1]), value(p[2])

} // namespace

bool soundObjectiveWeights(ObjectiveWords weights) { return nemi_fdg_squads_sound_weights(items(weights)); }
template <class S> bool soundObjectiveRow(std::span<const int64_t, 8> objective, std::span<const S, 3> place) { return BOTH(squads_sound_objective)(items(objective), items(place)); }
int32_t objectiveHeld(int32_t kind, int64_t whose, int64_t team) { return nemi_fdg_squads_stance(kind, whose, team); }
template <class S> int64_t objectivePoints(ObjectiveWords weights, int64_t team, std::span<const S, 3> from, std::span<const int64_t, 8> objective, std::span<const S, 3> place, int64_t current) {
    return BOTH(squads_score)(items(weights), team, PLACE(from), items(objective), items(place), current);
}
template <class S> int32_t bestObjective(ObjectiveWords weights, int64_t team, std::span<const S, 3> from, LifeWords objectives, std::span<const S> places, int64_t current, int64_t& points) {
    return BOTH(squads_choose)(items(weights), team, PLACE(from), items(objectives), items(places), current, items(std::span(&points, 1)));
}

template <class S> bool soundSquadLaws(const SquadLaws<S>& laws) { return BOTH(squads_sound_settings)(items(std::span(laws.whole)), items(std::span(laws.real))); }
template <class S> bool soundSquadMemory(std::span<const int64_t, 4> memory, LifeWords roles, std::span<const S, 2> heading) { return BOTH(squads_sound_memory)(items(memory), items(roles), items(heading)); }
bool squadCounts(std::span<const int64_t, 4> weights, int64_t many, std::span<int32_t, 4> out) {
    const SmallMemory memory;
    return nemi_fdg_squads_counts(items(weights), many, items(out));
}
template <class S> void squadShape(int32_t shape, S spacing, std::span<S> out) { BOTH(squads_offsets)(shape, int32_t(out.size() / 2), value(spacing), items(out)); }
template <class S> bool stepSquadRows(const SquadLaws<S>& laws, std::span<int64_t, 4> memory, std::span<S, 2> heading, LifeRow& roles, LifeWords members, std::span<const S> places, int64_t tick,
                                      std::span<const S, 3> at, int32_t stance, std::span<int64_t> orders, std::span<S> goals, std::span<int32_t, 5> counts) {
    const SmallMemory small;
    const fl_arr_long now = BOTH(squads_step)(items(std::span(laws.whole)), items(std::span(laws.real)), items(memory), items(heading), items(LifeWords(roles)), items(members), items(places), tick, PLACE(at), stance,
                                              items(orders), items(goals), items(counts));
    if (!counts[4]) return false;
    if (memory[1] == tick) roles.assign(now.ptr, now.ptr + now.len);
    return true;
}

#define FOR(S)                                                                                                                                                                                      \
    template bool soundObjectiveRow<S>(std::span<const int64_t, 8>, std::span<const S, 3>);                                                                                                         \
    template int64_t objectivePoints<S>(ObjectiveWords, int64_t, std::span<const S, 3>, std::span<const int64_t, 8>, std::span<const S, 3>, int64_t);                                               \
    template int32_t bestObjective<S>(ObjectiveWords, int64_t, std::span<const S, 3>, LifeWords, std::span<const S>, int64_t, int64_t&);                                                            \
    template bool soundSquadLaws<S>(const SquadLaws<S>&);                                                                                                                                           \
    template bool soundSquadMemory<S>(std::span<const int64_t, 4>, LifeWords, std::span<const S, 2>);                                                                                               \
    template void squadShape<S>(int32_t, S, std::span<S>);                                                                                                                                          \
    template bool stepSquadRows<S>(const SquadLaws<S>&, std::span<int64_t, 4>, std::span<S, 2>, LifeRow&, LifeWords, std::span<const S>, int64_t, std::span<const S, 3>, int32_t, std::span<int64_t>, \
                                   std::span<S>, std::span<int32_t, 5>);
FOR(Fixed)
FOR(FloatReal)
#undef FOR

} // namespace nemi::fledge
