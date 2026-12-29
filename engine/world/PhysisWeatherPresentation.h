// PHYSIS weather for the eye: reads a committed PHYSIS World and fills the
// renderer's WeatherView (engine/render/WeatherVolumes.h): what falls and hangs
// in the air at the camera (PhysisWeather.h), lightning (PhysisLightning.h),
// tornado funnels (PhysisTornado.h), the nearest hurricane (PhysisStorm.h) and the nearest wall of dust
// (WeatherBankKind::DustFront).
// Presentation only: floats, never fed back, never writes the World. The sums are in Fledge: engine/fledge/seen_weather.fdg.
#pragma once
#include "engine/physis/PhysisLightning.h"
#include "engine/physis/PhysisTornado.h"
#include "engine/physis/PhysisWeather.h"
#include "engine/render/WeatherVolumes.h"
#include "engine/world/PhysisNaturePresentation.h"
#include <cstdint>
#include <vector>

namespace nemi::world {

// Light of a stroke `seconds` after its first flash: it flares `flashes` times
// within half a second, every time for about a twentieth of a second.
float lightningGlow(double seconds, std::uint32_t flashes, float power);

// The drawn channel of a stroke; a point of brightness 0 parts trunk and branches.
render::WeatherBolt weatherBolt(const physis::LightningStrike& s, float light);

class PhysisWeatherPresentation {
public:
    void reset() { *this = {}; }

    // eye: camera, scene metres. since: seconds since the committed tick was
    // published. dt: seconds since the last frame, 0 = paused. A new token
    // (map load, restore) starts afresh.
    render::WeatherView update(const World& world, render::float3 eye, double since, double secondsPerTick,
                               double dt, std::uint64_t token);

private:
    struct Turn { std::uint64_t key = 0; double turned = 0; };   // of a funnel
    std::uint64_t token_ = ~std::uint64_t(0), hurricane_ = 0, frontKey_ = 0;
    float frontSpeed_ = 0;
    render::WeatherDustFront front_;
    double clock_ = 0, hurricaneTurned_ = 0;
    bool started_ = false;
    float shade_ = 0;
    render::WeatherFall fall_;
    std::vector<Turn> turned_;
};

} // namespace nemi::world
