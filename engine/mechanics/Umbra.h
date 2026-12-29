#pragma once
#include "engine/core/Fixed.h"
#include <array>
#include <optional>

namespace nemi::lib::mechanics::umbra {

// Positions in metres in one local simulation frame. Authored selections,
// light eligibility and transforms are resolved before projection. In Fledge: engine/fledge/umbra.fdg, for Fixed and for FloatReal.
template<class S> struct BasicProjection {
    BasicVec3<S> source{};
    std::array<BasicVec3<S>,3> caster{};
    S receiverY{};
};
template<class S> using BasicContour = std::array<BasicVec2<S>,3>; // (x,z) at receiverY
using Projection = BasicProjection<Real>;
using Contour = BasicContour<Real>;

template<class S> bool valid(const BasicProjection<S>& p);

// Shared postcondition for CPU and decoded GPU contours. Check bounds before
// products so even malformed readback cannot overflow deterministic arithmetic.
template<class S> std::optional<BasicContour<S>> checkedContour(const BasicContour<S>& c);

// One point light and one triangular occluder. No renderer or shadow-map reads.
template<class S> std::optional<BasicContour<S>> project(const BasicProjection<S>& p);

} // namespace nemi::lib::mechanics::umbra
