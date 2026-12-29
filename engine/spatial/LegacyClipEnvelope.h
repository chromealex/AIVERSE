#pragma once
#include "AffineWorldBounds.h"
#include <span>

namespace nemi::spatial {

struct LegacyClipInstance {
    GpuBounds local{};
    float objectToWorld[16]{};
};

// The planes of a view for boxes in the world, a little outside of it: by the most that a shader can be wrong which multiplies the matrix of the
// view with that of a thing and then with its corners, over all instances (engine/fledge/box_tests.fdg). False for planes that are none and
// numbers that are too large. No proof that a device computes like this; that needs a test on it.
bool legacyClipEnvelope(const float (&vp)[16], std::span<const LegacyClipInstance> instances, GpuQueryParams& out);

} // namespace nemi::spatial
