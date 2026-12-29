// Mesh-local NEREID range bounds and conservative per-view rejection.
#pragma once
#include "Math3D.h"
namespace nemi::render {
struct NereidRangeBounds {
    float3 lo{},hi{};
    bool valid=false;
};
// Resident ocean vertices use a translation only. Arbitrary external model
// transforms are kept. By engine/fledge/water_looks.fdg.
bool nereidRangeVisible(const NereidRangeBounds& bounds,
        const mat4& model,const mat4& vp,bool zeroToOne);
} // namespace nemi::render
