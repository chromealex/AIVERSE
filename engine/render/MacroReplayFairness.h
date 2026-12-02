#pragma once
// CPU-only rotating admission for ONE renderer's automatic MACRO scratch
// pool. Previous consecutive submission requests are a prediction, not a
// GPU completion token or proof of the current view's visibility.
#include "MacroAdaptiveReplay.h"
#include <algorithm>
#include <array>
#include <atomic>
#include <cstdint>

namespace aiverse::render::macro {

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
                           uint32_t stableAvailable,uint32_t burstAvailable)noexcept{
        if(!fence||!wanted)return {};
        if(fence!=fence_)begin(fence,stableAvailable);
        ReplayFairGrant g;g.previousContenders=previousCount_;
        if(contains(current_,currentCount_,identity)){
            g.duplicate=true;g.deferred=true;return g;
        }
        if(currentCount_==current_.size()){
            g.registryFull=true;g.deferred=true;return g;
        }
        current_[currentCount_++]=identity;
        if(!previousCount_||(previousCount_==1&&previous_[0]==identity)){
            g.jobs=std::min({wanted,burstAvailable,burstTileScratchJobsPerSubmission});
        }else if(previousCount_>1&&contains(reserved_,reservedCount_,identity)){
            g.jobs=std::min({wanted,stableAvailable,1u});
        }
        g.deferred=g.jobs<wanted;
        return g;
    }
private:
    template<size_t N>
    static bool contains(const std::array<uint64_t,N>& a,uint32_t count,uint64_t id)noexcept{
        return std::find(a.begin(),a.begin()+count,id)!=a.begin()+count;
    }
    void begin(uint64_t fence,uint32_t available)noexcept{
        if(!fence_||fence<=fence_||fence-fence_!=1){
            previousCount_=0;cursor_=0;
        }else{
            previous_=current_;previousCount_=currentCount_;
            std::sort(previous_.begin(),previous_.begin()+previousCount_);
        }
        fence_=fence;currentCount_=reservedCount_=0;
        if(previousCount_<=1)return;
        const auto end=previous_.begin()+previousCount_;
        const auto first=std::upper_bound(previous_.begin(),end,cursor_);
        uint32_t index=first==end?0u:uint32_t(first-previous_.begin());
        const uint32_t count=std::min({available,stableTileScratchJobsPerSubmission,previousCount_});
        for(uint32_t i=0;i<count;++i){
            cursor_=previous_[index];reserved_[reservedCount_++]=cursor_;
            index=(index+1u)%previousCount_;
        }
    }
    uint64_t fence_=0,cursor_=0;
    uint32_t previousCount_=0,currentCount_=0,reservedCount_=0;
    std::array<uint64_t,maxReplayFairViews> previous_{},current_{};
    std::array<uint64_t,stableTileScratchJobsPerSubmission> reserved_{};
};

} // namespace aiverse::render::macro
