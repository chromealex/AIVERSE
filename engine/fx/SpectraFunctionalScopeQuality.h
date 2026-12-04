// Bounded owner-thread client of the existing Device scope timing router.
#pragma once
#include "SpectraFunctionalTimingQuality.h"
#include <array>
namespace aiverse::spectra::functional {
class ScopeQualityClient {
public:
    struct Entry {
        uint64_t key=0,tag=0,fence=0,lastRequest=0,lastUse=0;
        uint32_t width=0,height=0;
        bool active=false;
        TimingQualityPolicy policy{};
        TimingQualityGovernor governor{};
    };
    // One stable nonzero key per effect/view. At most eight tracked contexts.
    template<class Device> Entry* prepare(Device& d,uint64_t key,const TimingQualityPolicy& policy,uint32_t w,uint32_t h){
        const auto now=d.gpuSubmissionFence(),done=d.gpuCompletedFence();
        if(!key||!policy.enabled||!policy.valid()||!now||!w||!h)return nullptr;
        auto& router=d.gpuScopeTimingRouter();router.poll(d);
        Entry* e=nullptr;
        for(auto& x:entries_)if(x.key==key){e=&x;break;}
        if(!e){for(auto& x:entries_)if(!x.key){e=&x;break;}}
        if(!e){return nullptr;} // never evict another active view's state
        if(e->active)return nullptr; // no nested scope for a context
        if(e->key&&!(e->policy==policy)){if(e->tag)router.cancel(e->tag);*e={};}
        if(e->key&&(now<e->lastUse||e->width!=w||e->height!=h)){
            if(e->tag)router.cancel(e->tag);
            e->tag=e->fence=e->lastRequest=0;
            if(now<e->lastUse)e->governor.reset();else e->governor.clearEvidence();
        }
        e->key=key;e->policy=policy;e->width=w;e->height=h;e->lastUse=now;
        if(e->tag){
            if(now<e->fence||now-e->fence>policy.maxAge){router.cancel(e->tag);e->tag=0;e->governor.clearEvidence();}
            else if(done>=e->fence){
                const auto sample=router.take(e->tag);
                if(sample){e->governor.observe(policy,e->fence,done,now,sample->milliseconds,sample->valid);e->tag=0;}
            }
        }
        return e;
    }
    template<class Device> bool begin(Device& d,Entry* e){
        const auto now=d.gpuSubmissionFence();
        if(!e||e->tag||!now||e->lastRequest==now)return false;
        e->lastRequest=now;const auto tag=d.gpuScopeTimingRouter().begin(d);
        if(!tag)return false;
        e->tag=tag;e->fence=now;e->active=true;return true;
    }
    template<class Device> void end(Device& d,Entry* e,bool success){
        if(!e||!e->active)return;
        d.endGpuScope();e->active=false;
        if(!success){d.gpuScopeTimingRouter().cancel(e->tag);e->tag=0;}
    }
    template<class Device> void release(Device& d,uint64_t key){
        for(auto& e:entries_)if(e.key==key){if(e.tag)d.gpuScopeTimingRouter().cancel(e.tag);e={};}
    }
    template<class Device> void reset(Device& d){for(auto& e:entries_){if(e.tag)d.gpuScopeTimingRouter().cancel(e.tag);e={};}}
    const TimingQualityStats* stats(uint64_t key)const{for(const auto& e:entries_)if(e.key&&e.key==key)return &e.governor.stats();return nullptr;}
private:
    std::array<Entry,8> entries_{};
};
} // namespace aiverse::spectra::functional
