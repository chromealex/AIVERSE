// NEREID lite mobile water program (GLES Low): the mobile NEREID fragment program compiled with
// AIVERSE_NEREID_MOBILE_LITE, which leaves out branches an open-water packet never takes (local flow
// texture, whitewater, cascade streaks, contact-wake probes, interior volumes, Studio visualizer) and
// stops the ripple loop at the first empty slot. Renderer3D uses it only for packets where every removed
// branch is inactive, and packs their active ripples first, so the image is identical to the mobile program
// (tests/render/nereid_gles_parity.cpp --mobile-lite: exact RGBA). Fewer live registers and no 16-step loop
// on still water are the only differences. Presentation only; no ECS, no simulation state.
// AIVERSE_NEREID_MOBILE_LITE=1 builds and uses it (diagnostic); auto (default) and 0 keep the mobile program.
#pragma once
#include <array>
#include <cmath>
#include <cstddef>
#include <string_view>

namespace aiverse::render {

enum class NereidMobileLiteMode { Auto, ForceOn, ForceOff, Invalid };
inline NereidMobileLiteMode parseNereidMobileLiteMode(std::string_view value) {
    if (value.empty() || value == "auto") return NereidMobileLiteMode::Auto;
    if (value == "1" || value == "on") return NereidMobileLiteMode::ForceOn;
    if (value == "0" || value == "off") return NereidMobileLiteMode::ForceOff;
    return NereidMobileLiteMode::Invalid;
}
// Opt-in only (=1). Exact by construction, but on the Adreno 610 the driver compiles it into a SLOWER program:
// nereid_gles_parity --variant-profile, full-coverage throughput, 2026-12-05: mobile 30.2 / 35.8 / 41.9 ms,
// lite 50.8 / 66.8 / 54.8 ms (still water / optics / ripples). Auto therefore keeps the mobile program; an invalid
// value fails closed. Diagnostic NEREID shaders keep their own single program.
inline bool nereidMobileLiteRequested(NereidMobileLiteMode mode, bool gles, bool diagnostic) {
    return gles && !diagnostic && mode == NereidMobileLiteMode::ForceOn;
}

// The per-packet facts the lite program relies on. The thresholds are the shader's own branch conditions,
// with a margin where the GPU recomputes a value (the current speed).
struct NereidMobileLitePacket {
    bool markedWater = false;      // kDrawWaterSurface
    bool cascade = false;          // kDrawNereidCascade (u_params.x = -3: waterfall streaks)
    bool localFlowTexture = false; // NereidFlowBinding::available(): flow texture sampled per pixel
    bool debugView = false;        // draw-call or Studio visualizer
    bool interiorVolumes = false;  // any interior volume in the light block (interiorSky() != 1)
    float rapidIntensity = 0;      // waterHydraulics.z: whitewater when > 0.001
    float currentX = 0, currentZ = 0; // waterHydraulics.xy: contact-wake probes when speed > 0.01
    float foamDepth = 0;           // color.y: contact foam (and its wake) when > 0.001
};
inline bool nereidMobileLiteEligible(const NereidMobileLitePacket& p) {
    if (!p.markedWater || p.cascade || p.localFlowTexture || p.debugView || p.interiorVolumes) return false;
    if (!(p.rapidIntensity <= 0.001f)) return false;   // NaN fails closed
    const float speed = std::hypot(p.currentX, p.currentZ);
    const bool wake = p.foamDepth > 0.001f && !(speed <= 0.009f);
    return !wake;
}

// Moves the events with weight > 0 (ring .w) to the front, keeping their order; the rest are zeroed. The lite
// shader stops at the first event with weight <= 0, so the same events are summed in the same order.
// rings / shapes: N events of 4 floats each (DrawUniforms::waterRipples / waterWakeShapes). Returns the count.
template <std::size_t Floats>
inline std::size_t nereidPackActiveRipples(float (&rings)[Floats], float (&shapes)[Floats]) {
    static_assert(Floats % 4 == 0, "ripple arrays hold vec4 events");
    std::size_t out = 0;
    for (std::size_t i = 0; i < Floats / 4; ++i) {
        if (!(rings[i * 4 + 3] > 0.0f)) continue;
        if (out != i)
            for (int c = 0; c < 4; ++c) { rings[out * 4 + c] = rings[i * 4 + c]; shapes[out * 4 + c] = shapes[i * 4 + c]; }
        ++out;
    }
    for (std::size_t i = out; i < Floats / 4; ++i)
        for (int c = 0; c < 4; ++c) { rings[i * 4 + c] = 0.0f; shapes[i * 4 + c] = 0.0f; }
    return out;
}

} // namespace aiverse::render
