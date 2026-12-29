#pragma once
// What the passes of Renderer3D calculate for a frame; engine/fledge/sun_fit.fdg and stage_times.fdg.
#include "Math3D.h"
#include <array>
#include <cstddef>
#include <span>

namespace nemi::render {

struct SunMapFit {
    mat4 matrix;
    float texel = 0, size = 0, depthRange = 0;
};

struct SunNearAsk {
    float3 sun{};
    bool boxed = false;
    float3 low{}, high{};   // of the box
    float aside = 0, towards = 0, away = 0;
    int size = 0;
    bool zeroToOne = false;
};
// Around the ground that the camera shows, or around the box.
SunMapFit sunNearMap(const Camera& camera, float aspect, const SunNearAsk& ask);
SunMapFit sunFarMap(const Camera& camera, float3 sun, float radius, int size, bool zeroToOne);
bool sunTurned(float3 sun, float3 before);

using StageRow = std::array<double, 8>;   // the whole pass and its seven steps, milliseconds
struct StageTimesSummary {
    StageRow mean{}, middle{}, slow{};
    unsigned spikes = 0, steady = 0;      // a bit for each
    int spiking = 0, lasting = 0, worstSpike = -1, worstSteady = -1;
    double excess = 0, worstMiddle = 0, share = 0;
    bool known = false;
};
void keepStageTimes(std::span<StageRow> ring, size_t at, const StageRow& start, const StageRow& finish);
StageTimesSummary stageTimes(std::span<const StageRow> ring, size_t count);

} // namespace nemi::render
