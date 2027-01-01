#pragma once
// CPU-only rotating admission for ONE renderer's automatic MACRO scratch
// pool. Previous consecutive submission requests are a prediction, not a
// GPU completion token or proof of the current view's visibility.
#include "MacroAdaptiveReplay.h"
#include <array>
#include <atomic>
#include <cstdint>

namespace nemi::render::macro {

constexpr uint32_t maxReplayFairViews=32;

// Generation identity for a presentation history, never a borrowed pointer,
// user view ID or GPU handle. Different post owners may reuse camera IDs.
// Copying a history does not copy its scheduling identity. Zero is a
// conservative anonymous participant for hosts without a stable history.
class ReplayViewIdentity {
public:
    ReplayViewIdentity()=default;
    ReplayViewIdentity(const ReplayViewIdentity&)noexcept{}
    ReplayViewIdentity& operator=(const ReplayViewIdentity&)noexcept{value_=0;return *this;}
    uint64_t get()noexcept{
        if(value_)return value_;
        static std::atomic<uint64_t> next{1};
        auto n=next.load(std::memory_order_relaxed);
        while(n&&n!=UINT64_MAX){
            if(next.compare_exchange_weak(n,n+1,std::memory_order_relaxed)){
                value_=n;break;
            }
        }
        return value_;
    }
private:
    uint64_t value_=0;
};

struct ReplayFairGrant {
    uint32_t jobs=0,previousContenders=0;
    bool deferred=false,duplicate=false,registryFull=false;
};

// A fixed-capacity registry of previous/current eligible contenders. At
// the first demand of a consecutive submission, reserve up to the actual
// stable availability for distinct previous contenders, rotating in stable
// identity order. A caller cannot steal a later camera's reserved job.
// No mid-submission reallocation: absent cameras can waste a reservation
// for one submission, then disappear. New cameras join the next rotation.
// Single-view/empty-roster admission retains the existing burst policy.
class ReplayViewScheduler {
public:
    void clear()noexcept{*this=ReplayViewScheduler{};}
    ReplayFairGrant claim(uint64_t fence,uint64_t identity,uint32_t wanted,
                           uint32_t stableAvailable,uint32_t burstAvailable)noexcept;
private:
    // ViewTurns of engine/fledge/screen_tiles.fdg: the views of the last submission, of this one, and those with a reservation.
    struct State {
        uint64_t fence=0,last=0;
        int32_t previous=0,current=0,reserved=0;
    } state_;
    std::array<uint64_t,2*maxReplayFairViews+stableTileScratchJobsPerSubmission> views_{};
};

} // namespace nemi::render::macro
