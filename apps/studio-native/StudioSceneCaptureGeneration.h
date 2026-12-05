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
    constexpr Owner owner()const{return owner_;}
    constexpr Id generation()const{return owner_?generation_:0;}
    constexpr bool mayAcquire(Owner owner,Id previous)const{
        if(!owner||generation_==std::numeric_limits<Id>::max())return false;
        if(owner_==owner)return previous!=0&&previous==generation_;
        return previous==0;
    }
    constexpr Id acquire(Owner owner,Id previous){
        if(!mayAcquire(owner,previous))return 0;
        owner_=owner;sequence_=0;return ++generation_;
    }
    constexpr bool accept(Owner owner,Id generation,Id sequence){
        if(!owner||owner!=owner_||generation!=generation_||!sequence||sequence<=sequence_)return false;
        sequence_=sequence;return true;
    }
    constexpr void retire(){owner_=0;sequence_=0;}
private:
    Owner owner_=0;
    Id generation_=0,sequence_=0;
};
}
