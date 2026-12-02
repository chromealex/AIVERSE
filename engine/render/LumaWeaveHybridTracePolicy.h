#pragma once
#include <cstdint>

namespace aiverse::render::hybrid {
enum class Tier : uint8_t { Low, Medium, High, Ultra };
enum class Trace : uint8_t { None, Screen, DistanceField, Hardware, Probe };
struct Capabilities {
    bool depthPyramid{}, distanceField{}, hardwareRayQuery{}, radianceProbes{};
};
struct Plan {
    uint32_t resolutionDivisor{4}, screenSteps{}, sdfSteps{}, raysPerPixel{}, probeUpdates{};
    bool temporal{};
    Trace primary{Trace::None}, secondary{Trace::None}, fallback{Trace::None};
};
// Capabilities describe ready resources, not merely API support.
// Budgets are admission limits, not measured GPU timings.
constexpr Plan makePlan(Tier tier, Capabilities c, bool thermalPressure = false) noexcept {
    if (thermalPressure && tier != Tier::Low)
        tier = static_cast<Tier>(static_cast<unsigned>(tier)-1);
    Plan p{};
    p.fallback = c.radianceProbes ? Trace::Probe : Trace::None;
    if (tier == Tier::Low) return p;
    p.resolutionDivisor = tier == Tier::Medium ? 4 : 2;
    p.temporal = true;
    p.raysPerPixel = 1;
    if (c.depthPyramid) { p.primary = Trace::Screen; p.screenSteps = tier == Tier::Medium ? 12 : 24; }
    Trace world = Trace::None;
    if (tier == Tier::Ultra && c.hardwareRayQuery) world = Trace::Hardware;
    else if (tier >= Tier::High && c.distanceField) { world = Trace::DistanceField; p.sdfSteps = 16; }
    if (p.primary == Trace::None) p.primary = world;
    else p.secondary = world;
    if (p.primary == Trace::None) { p.raysPerPixel = 0; p.temporal = false; }
    p.probeUpdates = c.radianceProbes && tier >= Tier::High ? 16 : 0;
    return p;
}
} // namespace aiverse::render::hybrid
