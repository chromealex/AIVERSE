// The angles of the simulation (engine/core/FixedMath.h) as Fledge code has them (real.fdg), many at once. `S` is Fixed or
// FloatReal. The C++ functions stay until nothing in C++ calls them: a call for one angle would cost more than the angle.
#pragma once
#include <span>
#include <vector>
#include "engine/core/Fixed.h"

namespace nemi::fledge {

enum class Turn { Sine, Cosine, Tangent, Bearing, ArcSine, ArcCosine };

// `b` is x for Bearing, where `a` is y; the others do not read it.
template <class S> std::vector<S> turns(Turn which, std::span<const S> a, std::span<const S> b = {});

} // namespace nemi::fledge
