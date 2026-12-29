// The C++ side of seen_weather.fdg: the weather of PHYSIS for the picture.
#include "engine/fledge/Call.h"
#include "engine/world/PhysisSkyBridge.h"
#include "engine/world/PhysisWeatherPresentation.h"
#include <algorithm>
#include <bit>
#include <cmath>

namespace nemi::world {

using namespace fledge::detail;

#define CALL(name) pick<Real>(nemi_fdg_##name, nemi_fdg_##name##_float)

static_assert(sizeof(render::WeatherDustFront) == sizeof(DustWall) && sizeof(render::WeatherFall) == sizeof(DrawnFall));
static_assert(sizeof(render::WeatherFunnel) == sizeof(DrawnFunnel) && sizeof(render::WeatherHurricane) == sizeof(DrawnHurricane));
static_assert(sizeof(render::WeatherBoltPoint) == sizeof(BoltPoint));

float lightningGlow(double seconds, std::uint32_t flashes, float power) {
    const SmallMemory memory;
    return nemi_fdg_eye_glow(seconds, flashes, power);
}

render::WeatherBolt weatherBolt(const physis::LightningStrike& s, float light) {
    const std::array<Real, 6> ends{s.from.x, s.from.y, s.from.z, s.to.x, s.to.y, s.to.z};
    const ThreadMemory memory;
    return {copiedAs<render::WeatherBoltPoint>(CALL(eye_channel)(items(std::span(ends)), s.seed)), light};
}

namespace {

Real fx(float metres) {
    return Real::fromRatio(std::int64_t(std::llround(std::clamp(double(metres), -1e7, 1e7) * 256.0)), 256);
}

// What there is in the air at the eye, nothing where the climate knows nothing.
std::vector<double> airAt(const World& world, Vec3 at) {
    const auto w = physis::weatherAt(world, at);
    if (!w.valid) return {};
    std::vector<double> out;
    for (const Real v : {w.rain, w.millimetresPerHour, w.snowShare, w.fallSpeed, w.fallMillimetres, w.fog, w.dust, w.thunder, w.extinctionPerKm, w.visibilityMeters,
                         physis::dustExtinctionPerKm(w.dust), w.wind.x, w.wind.y, w.wind.z})
        out.push_back(v.toDouble());
    return out;
}

struct Banks {
    physis::WeatherBankRows rows;
    std::vector<std::uint64_t> keys;
    explicit Banks(const World& world) {
        world.eachExistingConst<physis::WeatherBank>([&](Entity e, const physis::WeatherBank& b) { rows.add(b); keys.push_back(e.packed()); });
    }
};

struct Storms {
    std::vector<double> numbers;
    std::vector<std::int32_t> words;
    std::vector<std::uint64_t> keys;
    Storms(const World& world, std::uint64_t tick) {
        world.eachExistingConst<physis::StormEvent>([&](Entity e, const physis::StormEvent& s) {
            if (!physis::stormActive(s, tick)) return;
            const auto* track = physis::isTornado(s) ? world.tryGetConst<physis::TornadoTrack>(e) : nullptr;
            const auto* nature = physis::isTornado(s) ? world.tryGetConst<physis::TornadoNature>(e) : nullptr;
            for (const Real v : {s.center.x, s.center.y, s.center.z, s.eyeRadiusMeters, s.outerRadiusMeters, s.heightMeters, s.tangentialWind,
                                 track ? track->intensity : Real::fromInt(1), nature ? nature->fireness : Real{}})
                numbers.push_back(v.toDouble());
            words.insert(words.end(), {std::int32_t(s.kind), s.clockwise, nature && nature->waterspout});
            keys.push_back(e.packed());
        });
    }
};

std::vector<SeenStroke> strokes(const physis::LightningField& field) {
    std::vector<SeenStroke> out;
    out.reserve(field.strikes.size());
    for (const auto& s : field.strikes)
        out.push_back({s.tick, s.id, s.flashes, float(s.to.x.toDouble()), float(s.to.z.toDouble()), float(s.power.toDouble()), s.kind == physis::LightningKind::Cloud});
    return out;
}

} // namespace

render::WeatherView PhysisWeatherPresentation::update(const World& world, render::float3 eye, double since, double secondsPerTick, double dt, std::uint64_t token) {
    const auto* state = world.resourceConst<physis::State>();
    if (token != token_) { reset(); token_ = token; }
    render::WeatherView v;
    if (!state || !std::isfinite(eye.x) || !std::isfinite(eye.y) || !std::isfinite(eye.z)) return v;
    dt = std::isfinite(dt) ? std::clamp(dt, 0.0, .25) : 0.0;
    since = std::isfinite(since) ? std::clamp(since, 0.0, std::max(secondsPerTick, 0.0)) : 0.0;
    clock_ += dt;
    v.enabled = true;
    v.seconds = clock_;
    const Vec3 at{fx(eye.x), fx(eye.y), fx(eye.z)};
    const auto air = airAt(world, at);
    const Storms storms(world, state->tick);

    const ThreadMemory memory;
    static_assert(sizeof(Turn) == sizeof(FunnelTurn));
    WeatherEye seen{hurricane_, frontKey_, clock_, hurricaneTurned_, std::bit_cast<DustWall>(front_), std::bit_cast<DrawnFall>(fall_), frontSpeed_, shade_, started_};
    const auto one = items(std::span(&seen, 1));
    float dust = 0;
    if (const auto* sky = world.resourceConst<physis::WeatherAir>(); sky && sky->kind != physis::WeatherAirKind::None) {
        const Banks banks(world);
        dust = CALL(eye_front)(one, items(std::span(banks.rows.banks)), items(std::span(banks.rows.words)), items(std::span(banks.keys)), state->tick, value(at.x), value(at.y),
                               value(at.z), eye.x, eye.z, since, secondsPerTick, dt, sky->kind == physis::WeatherAirKind::Dust);
        if (seen.wall) v.front = std::bit_cast<render::WeatherDustFront>(seen.front);
    }
    v.daylight = nemi_fdg_eye_fall(one, items(std::span(air)), dust, dt);
    v.fall = std::bit_cast<render::WeatherFall>(seen.fall);
    const auto numbers = items(std::span(storms.numbers));
    const auto words = items(std::span(storms.words));
    const auto keys = items(std::span(storms.keys));
    turned_ = copiedAs<Turn>(nemi_fdg_eye_funnels(numbers, words, keys, eye.x, eye.z, dt, items(std::span(reinterpret_cast<FunnelTurn*>(turned_.data()), turned_.size())),
                                                  items(std::span(reinterpret_cast<DrawnFunnel*>(v.funnels.data()), v.funnels.size()))));
    v.hurricane = std::bit_cast<render::WeatherHurricane>(nemi_fdg_eye_hurricane(one, numbers, words, keys, eye.x, eye.z, dt));
    if (const auto* field = world.resourceConst<physis::LightningField>()) {
        const auto all = strokes(*field);
        const auto lit = nemi_fdg_eye_lit(items(std::span(all)), state->tick, since, secondsPerTick, eye.x, eye.z, items(std::span(&v.flash, 1)));
        const std::vector<LitStroke> bright(lit.ptr, lit.ptr + std::min<std::int64_t>(lit.len, render::WeatherView::kBolts));
        for (const auto& s : bright) v.bolts.push_back(weatherBolt(field->strikes[std::size_t(s.row)], s.light));
    }
    hurricane_ = seen.storm; frontKey_ = seen.wall; hurricaneTurned_ = seen.storm_turned;
    front_ = std::bit_cast<render::WeatherDustFront>(seen.front);
    fall_ = std::bit_cast<render::WeatherFall>(seen.fall);
    frontSpeed_ = seen.front_speed; shade_ = seen.shade; started_ = seen.started;
    return v;
}

// ---- Clouds of the physical sky ------------------------------------------------------------------

render::PhysicalSkySettings physisSkySettings(const physis::NatureFieldSample& sample, render::PhysicalSkySettings authored, PhysisSkyPolicy p) {
    auto s = render::sanitizePhysicalSky(authored);
    if (!sample.hasAtmosphere) return s;
    const Real falls = std::max({sample.environment.rain, sample.environment.snow, sample.storms.precipitationBoost});
    const SmallMemory memory;
    const auto c = nemi_fdg_eye_clouds(sample.environment.humidity.toDouble(), falls.toDouble(),
                                       {p.dryCoverage, p.humidCoverage, p.stormCoverage, p.stormExtinctionMultiplier, p.stormHazeMultiplier}, s.extinction, s.haze);
    s.coverage = c.x;
    s.extinction = c.y;
    s.haze = c.z;
    s.windX = float(sample.windVelocity.x.toDouble());
    s.windZ = float(sample.windVelocity.z.toDouble());
    return render::sanitizePhysicalSky(s);
}

PhysisSkyFrame PhysisSkyBinding::update(const World& world, Vec3 positionMeters, uint64_t sourceToken, double secondsPerTick, render::PhysicalSkySettings authored,
                                        PhysisSkyPolicy policy) {
    physis::NatureFieldSample sample;
    PhysisSkyFrame frame;
    frame.settings = render::sanitizePhysicalSky(authored);
    if (!sourceToken || !std::isfinite(secondsPerTick) || secondsPerTick <= 0 || secondsPerTick > 60 || !physis::sampleNatureField(world, positionMeters, sample) ||
        !sample.hasAtmosphere) {
        reset();
        return frame;
    }
    frame.hasAtmosphere = true;
    frame.tick = sample.tick;
    frame.settings = physisSkySettings(sample, authored, policy);
    const SmallMemory memory;
    const auto d = nemi_fdg_eye_carried({source_, tick_, x_, z_, secondsPerTick_, windX_, windZ_, scale_, valid_}, sourceToken, sample.tick, secondsPerTick, frame.settings.windX,
                                        frame.settings.windZ, frame.settings.cloudScale);
    valid_ = d.on; source_ = d.source; tick_ = d.tick; x_ = d.x; z_ = d.z; secondsPerTick_ = d.step; windX_ = d.wind_x; windZ_ = d.wind_z; scale_ = d.scale;
    frame.displacementMeters = {float(x_), float(z_)};
    return frame;
}

} // namespace nemi::world
