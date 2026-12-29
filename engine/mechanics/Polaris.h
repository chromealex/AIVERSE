#pragma once
#include "engine/core/Fixed.h"
#include <cstdint>

namespace nemi::lib::mechanics::polaris {

enum class Pole : int8_t { South = -1, Passive = 0, North = 1 };

// Passive material responds to a magnet when susceptibility is positive.
template<class S> struct BasicMagnet {
    Pole pole = Pole::Passive;
    S susceptibility{};
    S radiusM = S::fromInt(1);
    S maxForceN = S::fromInt(1);
};
using Magnet = BasicMagnet<Real>;

// The rules are in Fledge (engine/fledge/magnets.fdg), for Fixed and FloatReal.
template<class S> bool valid(const BasicMagnet<S>& m);

namespace detail {
template<class S> struct Pair {
    BasicVec3<S> delta{};
    S radius = S::fromInt(1);
    S signedLimit{};
    S responseA{}, responseB{};
};

// Shared admission for scalar calls and GPU uploads. Reject extreme coordinates
// before absolute value, squaring or division. A rejected packet has zero gain.
template<class S> Pair<S> prepare(const BasicMagnet<S>& a, const BasicMagnet<S>& b, BasicVec3<S> delta);
} // namespace detail

// One candidate at a time. delta = positionB - positionA in metres.
// Force on A in newtons. Apply its exact negation to B, never re-evaluate the pair.
template<class S> BasicVec3<S> force(const BasicMagnet<S>& a, const BasicMagnet<S>& b, BasicVec3<S> delta);

} // namespace nemi::lib::mechanics::polaris
