#pragma once
#include <cmath>

namespace nemi::lib::nereid {
// Body-local wave vector in turns, fractional time in turns and amplitude in metres.
// Presentation only. The simulation never reads these floating point values.
struct SwellFrame {
    float x{}, y{}, z{}, phase{}, amplitude{};
    float offset(float nx, float ny, float nz) const {
        if (amplitude == 0) return 0;
        return amplitude * std::sin(6.283185307179586f * (phase + x*nx + y*ny + z*nz));
    }
};
} // namespace nemi::lib::nereid
