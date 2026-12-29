// Signals of a game wait here until effects may start (engine/fledge/fx_signals.fdg, `Inbox`). It reads no game and touches no graphics card.
// All calls come from the thread that shows effects; signals of several threads are put in one sequence before.
#pragma once

#include "SpectraFxCue.h"
#include <cstddef>
#include <memory>
#include <utility>
#include <vector>

namespace nemi::fx {

class SpectraFxCueInbox {
public:
    static constexpr size_t kDefaultCapacity=1024;
    struct Stats {
        uint64_t submitted=0,accepted=0,coalescedMoves=0;
        uint64_t dropped=0,hidden=0,invalid=0,stale=0,evicted=0;
        uint64_t drained=0,dispatchFailed=0,resets=0;
        uint64_t coalescedStops=0,reservedLifecycle=0;
        uint64_t priorityDrained=0;
    };

    explicit SpectraFxCueInbox(size_t capacity=kDefaultCapacity);
    ~SpectraFxCueInbox();

    uint64_t epoch() const;
    size_t pending() const;
    size_t capacity() const {return capacity_;}
    const Stats& stats() const {return stats_;}
    void resetStats();

    // `expectedEpoch` is what `epoch` gave when the match began: signals of an earlier world are refused. Only the game knows
    // whether the player may see it.
    bool submit(const SpectraFxCue& cue,bool visibleToViewer,uint64_t expectedEpoch);

    // `translator` makes a cue of an event and says whether it is seen; it gives false for events that no effect answers.
    template<class Events,class Translator>
    void translate(const Events& events,Translator&& translator,uint64_t expectedEpoch) {
        for(const auto& event:events) {
            SpectraFxCue cue;
            bool visible=false;
            if(translator(event,cue,visible))submit(cue,visible,expectedEpoch);
        }
    }

    // When effects may start. What `dispatch` sends in meanwhile waits for the next frame.
    template<class Dispatch>
    void drain(Dispatch&& dispatch,size_t limit=256) {give(taken(limit),dispatch);}

    // The same, what matters most first; signals with one key keep their sequence, and ends do not wait behind other effects.
    template<class Score,class Dispatch>
    void drainPrioritized(Score&& score,Dispatch&& dispatch,size_t limit=256) {
        const auto all=waiting();
        std::vector<double> scores;
        scores.reserve(all.size());
        for(const auto& cue:all)scores.push_back(double(score(cue)));
        give(taken(limit,&scores),dispatch);
    }

    // A new match, a jump in time or another world.
    void reset();

private:
    struct State;
    std::vector<SpectraFxCue> waiting() const;
    std::vector<SpectraFxCue> taken(size_t limit,const std::vector<double>* scores=nullptr);
    void failed(size_t count);
    void count();
    template<class Dispatch>
    void give(const std::vector<SpectraFxCue>& all,Dispatch& dispatch) {
        size_t lost=0;
        for(const auto& cue:all)lost+=!dispatch(cue);
        if(lost)failed(lost);
    }
    size_t capacity_;
    std::unique_ptr<State> state_;
    Stats stats_{};
};

} // namespace nemi::fx
