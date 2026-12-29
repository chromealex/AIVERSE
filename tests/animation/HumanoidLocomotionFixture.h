// Moved to the engine: engine/render/ProceduralHumanoid.h (shared procedural humanoid,
// locomotion clips and mannequin body). Tests and tools keep their old namespace.
#pragma once
#include "engine/render/ProceduralHumanoid.h"
#include <algorithm>
#include <cmath>

namespace nemi::motionweave_fixture {
using namespace nemi::render::humanoid;
inline float smooth01(float x) { x = std::clamp(x, 0.f, 1.f); return x * x * (3 - 2 * x); }
inline float frac(float x) { return x - std::floor(x); }
}
