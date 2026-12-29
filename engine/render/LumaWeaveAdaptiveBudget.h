// Conservative advisory controller for LumaWeave screen-space quality.
// Device::gpuFrameMs() is the WHOLE previous GPU frame, not LumaWeave time.
// Therefore adaptive changes are intentionally slow, hysteretic and optional;
// no source is ever discarded to meet a timing target.
#pragma once
#include "LumaWeaveQuality.h"
#include <cstdint>

namespace nemi::render {

struct LumaAdaptiveSettings {
    float targetGpuFrameMs=16.6f;
    float degradeRatio=1.15f;
    float upgradeRatio=.72f;
    uint32_t consecutiveSlowFrames=8;
    uint32_t consecutiveFastFrames=120;
    uint32_t cooldownFrames=120;
    LumaWeaveQuality minimum=LumaWeaveQuality::Mobile;
    LumaWeaveQuality maximum=LumaWeaveQuality::Ultra;
};

class LumaWeaveAdaptiveBudget {
public:
    explicit LumaWeaveAdaptiveBudget(
            LumaAdaptiveSettings config={},
            LumaWeaveQuality initial=LumaWeaveQuality::Balanced);

    LumaWeaveQuality quality() const{return LumaWeaveQuality(pace_.quality);}
    float estimatedGpuFrameMs() const{return pace_.mean;}
    uint64_t observations() const{return pace_.seen;}
    uint64_t qualityChanges() const{return pace_.changes;}
    void setQuality(LumaWeaveQuality quality);
    void reset() {
        pace_.mean=0;pace_.seen=pace_.changes=0;
        pace_.slow=pace_.fast=pace_.wait=0;
    }

    // Returns true only if an advisory tier change occurred. If the backend
    // has no reliable GPU frame timing, pass 0 or valid=false to do NOTHING.
    bool observe(float completedGpuFrameMs,bool valid);

private:
    // LumaPace of engine/fledge/luma_lights.fdg.
    struct Pace {
        uint64_t seen=0,changes=0;
        float target=0,slower=0,faster=0,mean=0;
        uint32_t slowFrames=0,fastFrames=0,waitFrames=0,slow=0,fast=0,wait=0;
        int32_t low=0,high=0,quality=0;
    } pace_;
};

} // namespace nemi::render
