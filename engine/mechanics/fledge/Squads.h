#pragma once
// What a group works on and who of it does what: rows of numbers for squads.fdg, which says what stands where.
#include "engine/mechanics/fledge/Life.h"

namespace nemi::fledge {

using ObjectiveWords = std::span<const int64_t, 10>; // weights
bool soundObjectiveWeights(ObjectiveWords weights);
template <class S> bool soundObjectiveRow(std::span<const int64_t, 8> objective, std::span<const S, 3> place);
int32_t objectiveHeld(int32_t kind, int64_t whose, int64_t team);
template <class S> int64_t objectivePoints(ObjectiveWords weights, int64_t team, std::span<const S, 3> from, std::span<const int64_t, 8> objective, std::span<const S, 3> place, int64_t current);
template <class S> int32_t bestObjective(ObjectiveWords weights, int64_t team, std::span<const S, 3> from, LifeWords objectives, std::span<const S> places, int64_t current, int64_t& points);

template <class S> struct SquadLaws {
    std::array<int64_t, 10> whole;
    std::array<S, 4> real;
};
template <class S> bool soundSquadLaws(const SquadLaws<S>& laws);
template <class S> bool soundSquadMemory(std::span<const int64_t, 4> memory, LifeWords roles, std::span<const S, 2> heading);
bool squadCounts(std::span<const int64_t, 4> weights, int64_t many, std::span<int32_t, 4> out);
template <class S> void squadShape(int32_t shape, S spacing, std::span<S> out);
// `orders` has room for three and `goals` for three numbers of each member; `counts` has a last one more for sound. Roles are given anew if memory[1] is now `tick`.
template <class S> bool stepSquadRows(const SquadLaws<S>& laws, std::span<int64_t, 4> memory, std::span<S, 2> heading, LifeRow& roles, LifeWords members, std::span<const S> places, int64_t tick,
                                      std::span<const S, 3> at, int32_t stance, std::span<int64_t> orders, std::span<S> goals, std::span<int32_t, 5> counts);

} // namespace nemi::fledge
