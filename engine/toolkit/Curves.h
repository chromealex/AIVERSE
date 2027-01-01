#pragma once
#include "engine/fledge/Perks.h"
#include <cstdint>
#include <optional>
#include <span>
namespace nemi::lib::systems {
struct CurvePoint {std::int64_t x=0,y=0;};
enum class CurveMode {Step,Linear};
// Nonnegative integer curves; outside the domain clamps to endpoints. Linear rounding is toward the left value.
// Reject unsafe intermediate products instead of platform-dependent overflow; scale domain units accordingly.
inline std::optional<std::int64_t> curve(std::span<const CurvePoint> points,std::int64_t x,CurveMode mode=CurveMode::Linear){
    // The points lie in memory as rows of two numbers.
    static_assert(sizeof(CurvePoint)==2*sizeof(std::int64_t));
    const auto y=fledge::wholeCurve({reinterpret_cast<const std::int64_t*>(points.data()),2*points.size()},x,mode==CurveMode::Linear);
    if(y<0)return {};
    return y;
}
}
