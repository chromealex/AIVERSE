#include "MatchRules.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

template <class S> std::vector<int32_t> lostSides(const MatchRules& r, std::span<const MatchSide> sides, std::span<const S> tickets) {
    const ThreadMemory memory;
    return copiedAs<int32_t>(pick<S>(nemi_fdg_match_lost, nemi_fdg_match_lost_float)(value(r), items(sides), items(tickets)));
}

template <class S>
int wonBy(const MatchRules& r, std::span<const MatchSide> sides, std::span<const S> points, int64_t tick, S share, int64_t total) {
    const ThreadMemory memory;
    return pick<S>(nemi_fdg_match_won, nemi_fdg_match_won_float)(value(r), items(sides), items(points), tick, value(share), total);
}

template <class S>
std::vector<WaveStep> dueWaves(std::span<const MatchWave> waves, std::span<const S> growth, std::span<const WaveGroup> groups, int64_t tick) {
    const ThreadMemory memory;
    return copiedAs<WaveStep>(pick<S>(nemi_fdg_match_waves, nemi_fdg_match_waves_float)(items(waves), items(growth), items(groups), tick));
}

int pickBuilding(std::span<const int32_t> pool, std::span<const int32_t> canBuild, int64_t wanted, int32_t kinds, RandomBelow random) {
    const ThreadMemory memory;
    return nemi_fdg_match_pick(items(pool), items(canBuild), wanted < 0 || wanted >= kinds ? -1 : int32_t(wanted), kinds,
                               {random.ask, random.context});
}

template <class S, class N> static S number(const N& from) {
    static_assert(sizeof(N) == sizeof(S));
    S out;
    std::memcpy(static_cast<void*>(&out), &from, sizeof out);
    return out;
}

template <class S> S waveOffset(S chance, S spread) {
    return number<S>(pick<S>(nemi_fdg_match_offset, nemi_fdg_match_offset_float)(value(chance), value(spread)));
}

template <class S> S grownCost(S cost, S growth, int64_t built) {
    return number<S>(pick<S>(nemi_fdg_match_grown, nemi_fdg_match_grown_float)(value(cost), value(growth), built));
}

template <class S> S sellShare(S refund, S health, S full) {
    return number<S>(pick<S>(nemi_fdg_match_returned, nemi_fdg_match_returned_float)(value(refund), value(health), value(full)));
}

#define NEMI_MATCH_RULES(S)                                                                                                        \
    template std::vector<int32_t> lostSides(const MatchRules&, std::span<const MatchSide>, std::span<const S>);                    \
    template int wonBy(const MatchRules&, std::span<const MatchSide>, std::span<const S>, int64_t, S, int64_t);                    \
    template std::vector<WaveStep> dueWaves(std::span<const MatchWave>, std::span<const S>, std::span<const WaveGroup>, int64_t);  \
    template S waveOffset(S, S);                                                                                                   \
    template S grownCost(S, S, int64_t);                                                                                           \
    template S sellShare(S, S, S);
NEMI_MATCH_RULES(Fixed)
NEMI_MATCH_RULES(FloatReal)
#undef NEMI_MATCH_RULES

} // namespace nemi::fledge
