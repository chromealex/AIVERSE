#pragma once
#include <cstdint>
#include <limits>

namespace aiverse::studio {
// UI-thread admission only: the native shell supplies the owner identity.
// The generation never wraps or restarts when a WebView is retired.
class StudioSceneCaptureGeneration {
public:
    using Owner=std::uintptr_t;
    using Id=std::uint64_t;
    struct Counters {
        Id acquired=0,retired=0,accepted=0,rejected=0,ownerConflicts=0,stale=0,reordered=0,
           unavailable=0,malformed=0,overflows=0,recovered=0,heartbeats=0,watchdogExpirations=0;
    };
    enum class Reject {OwnerConflict,Stale,Reordered,Unavailable,Malformed};
    constexpr const Counters& counters()const{return counters_;}
    constexpr void reject(Reject why){
        increment(counters_.rejected);
        switch(why){
            case Reject::OwnerConflict:increment(counters_.ownerConflicts);break;
            case Reject::Stale:increment(counters_.stale);break;
            case Reject::Reordered:increment(counters_.reordered);break;
            case Reject::Unavailable:increment(counters_.unavailable);break;
            case Reject::Malformed:increment(counters_.malformed);break;
        }
    }
    constexpr bool mayRecover(Owner owner)const{return owner&&(!owner_||owner_==owner);}
    constexpr void noteOverflow(){increment(counters_.overflows);}
    constexpr void noteRecovery(){increment(counters_.recovered);}
    static constexpr Id leaseTimeoutMs=4000;
    constexpr void noteHeartbeat(){increment(counters_.heartbeats);}
    // The host supplies a monotonic clock and invokes expiry before admitting
    // input as well as on its UI tick. Retire once; the host rolls back capture.
    constexpr bool expire(Id nowMs){
        if(!owner_||nowMs<lastActivityMs_||nowMs-lastActivityMs_<leaseTimeoutMs)return false;
        increment(counters_.watchdogExpirations);retire();return true;
    }
    constexpr Owner owner()const{return owner_;}
    constexpr Id generation()const{return owner_?generation_:0;}
    constexpr bool mayAcquire(Owner owner,Id previous)const{
        if(!owner||generation_==std::numeric_limits<Id>::max())return false;
        if(owner_==owner)return previous!=0&&previous==generation_;
        return previous==0;
    }
    constexpr Id acquire(Owner owner,Id previous,Id nowMs=0){
        if(!mayAcquire(owner,previous)){
            reject(!owner?Reject::Malformed:owner_&&owner_!=owner?Reject::OwnerConflict:Reject::Stale);
            return 0;
        }
        owner_=owner;sequence_=0;lastActivityMs_=nowMs;increment(counters_.acquired);return ++generation_;
    }
    constexpr bool accept(Owner owner,Id generation,Id sequence,Id nowMs=0){
        if(!owner||!generation||!sequence){reject(Reject::Malformed);return false;}
        if(!owner_){reject(Reject::Stale);return false;}
        if(owner!=owner_){reject(Reject::OwnerConflict);return false;}
        if(generation!=generation_){reject(Reject::Stale);return false;}
        if(sequence<=sequence_){reject(Reject::Reordered);return false;}
        sequence_=sequence;lastActivityMs_=nowMs;increment(counters_.accepted);return true;
    }
    constexpr void retire(){if(owner_)increment(counters_.retired);owner_=0;sequence_=0;lastActivityMs_=0;}
private:
    static constexpr void increment(Id& value){if(value<std::numeric_limits<Id>::max())++value;}
    Counters counters_{};
    Owner owner_=0;
    Id generation_=0,sequence_=0,lastActivityMs_=0;
};
}
