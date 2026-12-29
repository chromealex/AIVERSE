// Numbers of 16 bits as probes and pictures keep them, the nearest one, of two the even one. The code is Fledge (engine/fledge/radiance.fdg).
#pragma once
#include <cstdint>

namespace nemi::bake {
uint16_t floatToHalf(float f);
float halfToFloat(uint16_t h);
} // namespace nemi::bake
