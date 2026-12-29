#pragma once
#include "engine/core/Fixed.h"
#include <cstdint>
// Bodies that swing with a tone. In Fledge: engine/fledge/resonance.fdg, for Fixed and for FloatReal.

namespace nemi::lib::mechanics::resonance {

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

template<class S> bool valid(BasicDrive<S> drive, BasicResonator<S> body, S prior);

// One source, one receiver and one fixed tick. Never writes structural links,
// device outputs or sound. Invalid input leaves the supplied level untouched.
template<class S> BasicResponse<S> advance(BasicDrive<S> drive, BasicResonator<S> body, S prior);

// Incoming normalized energy is shared by this vertex and its children.
// Transmission is bounded by the local share, even with no attenuation.
template<class S> struct BasicLink {
    S incoming{}, retention{}, integrity{};
    uint32_t children{};
};
template<class S> bool valid(const BasicLink<S>& link);
template<class S> S transmit(const BasicLink<S>& link);

} // namespace nemi::lib::mechanics::resonance
