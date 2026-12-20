#pragma once
#include "engine/core/Fixed.h"

namespace aiverse::lib::mechanics::resonance {

template<class S> struct BasicDrive {
    S frequencyHz{};
    S intensity{}; // Zero switches the source off.
};

template<class S> struct BasicResonator {
    S naturalHz = S::fromInt(1);
    S halfWidthHz = S::fromInt(1);
    S damping = S::fromRatio(1,4); // Fraction of envelope error removed per fixed tick.
    S threshold = S::fromRatio(1,2);
};

template<class S> struct BasicResponse {
    S level{};
    bool crossed = false; // Rising edge only.
};
using Drive = BasicDrive<Real>;
using Resonator = BasicResonator<Real>;
using Response = BasicResponse<Real>;

template<class S> constexpr bool valid(BasicDrive<S> drive, BasicResonator<S> body, S prior) {
    const S one = S::fromInt(1);
    const S maxHz = S::fromInt(20000);
    return drive.frequencyHz >= S{} && drive.frequencyHz <= maxHz
        && (drive.frequencyHz > S{} || drive.intensity == S{})
        && drive.intensity >= S{} && drive.intensity <= one
        && body.naturalHz > S{} && body.naturalHz <= maxHz
        && body.halfWidthHz >= one && body.halfWidthHz <= maxHz
        && body.damping > S{} && body.damping <= one
        && body.threshold > S{} && body.threshold <= one
        && prior >= S{} && prior <= one;
}

// One source, one receiver and one fixed tick. Never writes structural links,
// device outputs or sound. Invalid input leaves the supplied level untouched.
// SIMD: exempt — one scalar state transition with no bulk CPU loop.
template<class S> BasicResponse<S> advance(BasicDrive<S> drive, BasicResonator<S> body, S prior) {
    if (!valid(drive, body, prior)) return {prior, false};
    const S offset = drive.frequencyHz - body.naturalHz;
    const S band = body.halfWidthHz * body.halfWidthHz;
    const S target = drive.intensity * (band / (band + offset * offset));
    const S gap = fxAbs(target - prior);
    // Guarantee the last quantized step reaches rest, even at low damping.
    const S step = fxMin(gap, fxMax(gap * body.damping, S::fromRatio(1,65536)));
    const S next = step == gap ? target : (target < prior ? prior - step : prior + step);
    return {next, prior < body.threshold && next >= body.threshold};
}

} // namespace aiverse::lib::mechanics::resonance
