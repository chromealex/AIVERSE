// SpectraFX — camera/host significance for visual presentation cues.
// The weight is in engine/fledge/effect_budget.fdg. Opt-in and read-only. No ECS, gameplay/game, renderer, or RHI ownership.
#pragma once
#include "SpectraFxCueBridge.h"
#include "SpectraFxView.h"
#include <cmath>
#include <cstdint>
#include <unordered_map>

namespace nemi::fx {

class SpectraFxSignificance {
public:
    struct Config {
        bool enabled=false;
        float nearDistance=12.0f;
        float farDistance=250.0f;
        float targetRadiusPixels=24.0f;
        float peripheralMultiplier=0.25f;
        float behindMultiplier=0.05f;
    };
    bool configure(const Config& cfg);
    bool enabled() const {return config_.enabled;}
    const Config& config() const {return config_;}
    // Event weights are presentation importance only; they never suppress
    // a Play/Move/Stop/Kill, alter gameplay events or change a cue's identity.
    bool setEventWeight(uint32_t eventId,float weight) {
        if(!bounded(weight,0.01f,100.0f))return false;
        if(weight==1.0f)weights_.erase(eventId);
        else weights_[eventId]=weight;
        return true;
    }
    void clearEventWeights() {weights_.clear();}
    float eventWeight(uint32_t id) const {
        const auto it=weights_.find(id);
        return it==weights_.end()?1.0f:it->second;
    }
    float score(const SpectraFxCue& cue,const SpectraFxView& view) const;
private:
    static bool bounded(float x,float lo,float hi) {
        return std::isfinite(x)&&x>=lo&&x<=hi;
    }
    Config config_{};
    std::unordered_map<uint32_t,float> weights_;
};

} // namespace nemi::fx
