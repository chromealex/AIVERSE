// A failed opt-in checked route must not use a previous ordinary BVH.
#pragma once
#include <cstdint>

namespace aiverse::render {
class LumaCheckedViewDemand {
public:
    // Called after beginView. Same demand is idempotent; conflicting or
    // invalid revisions poison this view until its next explicit boundary.
    bool require(uint64_t revision) noexcept {
        if(required_&&revision_!=revision)revision_=0;
        else if(!required_)revision_=revision;
        required_=true;
        return revision_!=0;
    }
    bool required()const noexcept{return required_;}
    uint64_t revision()const noexcept{return revision_;}
    bool admits(uint64_t revision)const noexcept{
        return !required_||(revision!=0&&revision==revision_);
    }
    void reset()noexcept{required_=false;revision_=0;}
private:
    bool required_=false;
    uint64_t revision_=0;
};
} // namespace aiverse::render
