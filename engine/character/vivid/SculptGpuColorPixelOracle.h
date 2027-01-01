// Stage 7AX — explicit single-pixel GPU colour vs triangle-ID coverage
// contract. The *caller* owns same-frame screen and RHI ID readbacks;
// this function cannot infer GPU/depth parity without pixels.
#pragma once
#include <array>
#include <cstdint>

namespace nemi::vivid {

struct SculptGpuColorPixelResult {
    enum class Verdict : std::uint8_t {
        Covered, ClearBackground, Mismatch, Inconclusive
    };
    Verdict verdict=Verdict::Inconclusive;
    int distanceFromClear=0;
    bool triangleIdVisible=false;
};

// The ID target is linear RGBA8 with ID 0 as clear. Screen RGBA8 may have
// colour-space differences, so do NOT compare its channels with ID bytes.
// Only assert whether a probe pixel is visibly different from the known
// presentation clear colour. This is a *coverage* oracle, not a numerical
// RGB/depth parity oracle. Positive probes must use a strong flat-shaded
// actor colour, separated from the clear colour by the specified margin.
// A nonzero ID but clear-colour screen is necessarily a mismatch; a zero
// ID with nonclear screen may be an unrelated occluder/overlay and remains
// inconclusive until that occluder is matched from Renderer3D.
SculptGpuColorPixelResult compareSculptGpuColorIdCoverage(
        const std::array<std::uint8_t,4>& screenRgba,
        const std::array<std::uint8_t,4>& triangleIdRgba,
        const std::array<std::uint8_t,3>& sceneClearRgb,
        int clearDistanceThreshold=36) noexcept;

// Both samples MUST come from actual GPU Depth32Float attachments in
// the same render frame and at the same top-left pixel. CPU-projected
// depth is not admissible. A clear-depth sample (1.0) cannot prove a
// foreground parity hit, even when both attachments are untouched.
struct SculptGpuDepthComparison {
    bool samplesValid=false;
    bool matching=false;
    float absoluteDifference=0.f;
};
SculptGpuDepthComparison compareSculptGpuDepthPixels(
        float sceneDepth01,float idDepth01,
        float tolerance=0.003f) noexcept;

} // namespace nemi::vivid
