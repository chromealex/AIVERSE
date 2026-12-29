// How much each GI probe matters to the person who plays. Presentation only: no ECS, no GPU.
// Strongest first with a cursor from above: the cursor, then units (chosen or moving), and the focus of the camera as a broad base. Each
// is a bell; the weight of a probe is their sum and a floor, so far probes are not left out. Use with
// GiUpdateScheduler::claim(budget, focus, weight). The code is Fledge: engine/fledge/gi_lattice.fdg.
#pragma once
#include "Math3D.h"
#include <functional>
#include <vector>

namespace nemi::render {

struct GiAttentionSource {
    float3 position{};
    float radius = 1.0f;     // metres; the term is importance * exp(-d^2 / r^2)
    float importance = 1.0f; // >= 0
};

struct GiAttentionParams {
    float3 cameraFocus{};
    float cameraRadius = 20.0f;
    float cameraImportance = 1.0f;
    bool hasCursor = false;
    GiAttentionSource cursor{{}, 6.0f, 4.0f};   // only with hasCursor; the strongest
    float floor = 0.05f;                        // everywhere
};

// A weight that claim() knows: it works out all waiting probes in one call.
struct GiAttentionWeight {
    float floor = 0;
    std::vector<GiAttentionSource> sources; // the camera first
    float operator()(float3 p) const;
};

std::function<float(float3)> makeGiAttentionWeight(const GiAttentionParams& params, std::vector<GiAttentionSource> units);

} // namespace nemi::render
