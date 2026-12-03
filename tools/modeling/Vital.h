#pragma once
#include "AnatomyRig.h"
#include "engine/character/vivid/Face.h"
#include "engine/core/TimeSeries.h"

namespace aiverse::modeling::anatomy {
struct Response {
    Posture posture;
    vivid::HumanDNA dna;
    vivid::FaceFrame face;
    std::string reaction;
    float fatigue = 0, tint = 0;
    Json report() const;
};

// Replay has no clock or shared mutable cursor. Events contain absolute targets.
class Vital {
public:
    explicit Vital(const Json& events);
    static Json example();
    Response sample(int64_t ms,const vivid::HumanDNA& dna={},Posture pose={}) const;
    const series::Recording& motion() const {return tracks;}
    int64_t durationMs() const {return cues.back().ms;}
private:
    struct Cue {
        int64_t ms;
        std::string emotion;
        float strength, fatigue, tint;
    };
    series::Recording tracks;
    std::vector<Cue> cues;
};
} // namespace aiverse::modeling::anatomy
