// SpectraFX — significance-aware, bounded presentation cue scheduling.
// A game-independent ordering policy. It never discards gameplay events,
// mutates ECS, or issues RHI commands. Existing FIFO drain remains the default.
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <span>
#include <vector>

namespace nemi::fx {

// engine/fledge/cue_graph.fdg, `rank`. Actions are 0 Play, 1 Move, 2 Stop, 3 Kill. Gives how many places are in `out`.
size_t rankCues(std::span<const uint64_t> keys, std::span<const uint8_t> actions, std::span<const double> scores,
                size_t limit, std::span<uint32_t> out);

// Each nonzero instance key is a FIFO group: a Stop/Kill can NEVER overtake
// that instance's Play/Move, even if another effect has higher significance.
// Key zero denotes independent one-shot Play events.
template<class Cue, class Score>
std::vector<size_t> rankPresentationCues(const std::deque<Cue>& queued,
                                         size_t limit, Score&& significance) {
    const size_t n=queued.size();
    if(limit==0 || n==0) return {};
    std::vector<uint64_t> keys(n);
    std::vector<uint8_t> actions(n);
    std::vector<double> scores(n);
    std::vector<uint32_t> order(std::min(limit,n));
    for(size_t i=0;i<n;++i) {
        keys[i]=queued[i].key;
        actions[i]=static_cast<uint8_t>(queued[i].action);
        scores[i]=static_cast<double>(significance(queued[i]));
    }
    order.resize(rankCues(keys,actions,scores,order.size(),order));
    return {order.begin(),order.end()};
}

} // namespace nemi::fx
