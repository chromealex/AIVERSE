#pragma once
#include <cstdint>

namespace nemi::spatial {

// How the levels of a pyramid of the farthest depths are made, for the renderer. The algorithm: engine/fledge/occlusion.fdg
// (struct Kind) and engine/compute/shaders/hidden_box.fdg.
struct HzbConvention {
    uint32_t baseShift=0,levelShift=1,refineSpan=1,maxSpan=3;
    bool zeroToOneClip=false;
    static constexpr HzbConvention metalTiled(){return {2,2,11,11,true};}
    static constexpr HzbConvention halving(){return {0,1,1,3,false};}
};

} // namespace nemi::spatial
