// PHYSIS weather for the eye: reads a committed PHYSIS World and fills the
// renderer's WeatherView (engine/render/WeatherVolumes.h): what falls and hangs
// in the air at the camera (PhysisWeather.h), lightning (PhysisLightning.h),
// tornado funnels (PhysisTornado.h), the nearest hurricane (PhysisStorm.h) and the nearest wall of dust
// (WeatherBankKind::DustFront).
// Presentation only: floats, never fed back, never writes the World.
#pragma once
#include "engine/physis/PhysisLightning.h"
#include "engine/physis/PhysisTornado.h"
#include "engine/physis/PhysisWeather.h"
#include "engine/render/WeatherVolumes.h"
#include "engine/world/PhysisNaturePresentation.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <map>
#include <vector>

namespace aiverse::world {

// Light of a stroke `seconds` after its first flash: it flares `flashes` times
// within half a second, every time for about a twentieth of a second.
inline float lightningGlow(double seconds, std::uint32_t flashes, float power) {
    if (!(seconds >= 0) || seconds > 1.2) return 0;
    const std::uint32_t n = std::clamp<std::uint32_t>(flashes, 1, 8);
    double light = 0;
    for (std::uint32_t i = 0; i < n; ++i) {
        const double since = seconds - .5 * i / n;
        if (since >= 0) light = std::max(light, std::exp(-since / .055) * (i ? .8 : 1.0));
    }
    return light < .01 ? 0.f : float(light) * std::clamp(power, 0.f, 2.f);
}

// The drawn channel of a stroke; a point of brightness 0 parts trunk and branches.
inline render::WeatherBolt weatherBolt(const physis::LightningStrike& s, float light) {
    const auto at = [](Vec3 p) {
        return render::float3{nature_detail::toF(p.x), nature_detail::toF(p.y), nature_detail::toF(p.z)};
    };
    const auto shape = physis::lightningBolt(s);
    render::WeatherBolt out;
    out.light = light;
    for (const auto& p : shape.trunk) out.points.push_back({at(p), 1.f});
    for (std::uint32_t i = 0; i < shape.branchCount; ++i) {
        const auto& b = shape.branches[i];
        out.points.push_back({at(b.points[0]), 0.f});
        for (std::size_t k = 0; k < b.points.size(); ++k)
            out.points.push_back({at(b.points[k]), (.2f + nature_detail::toF(b.power)) * (1.f - .08f * float(k))});
    }
    return out;
}

class PhysisWeatherPresentation {
public:
    void reset() { *this = {}; }

    // eye: camera, scene metres. since: seconds since the committed tick was
    // published. dt: seconds since the last frame, 0 = paused. A new token
    // (map load, restore) starts afresh.
    render::WeatherView update(const World& world, render::float3 eye, double since, double secondsPerTick,
                               double dt, std::uint64_t token) {
        using nature_detail::clamp01;
        using nature_detail::toF;
        const auto* state = world.resourceConst<physis::State>();
        if (token != token_) { reset(); token_ = token; }
        render::WeatherView v;
        if (!state || !std::isfinite(eye.x) || !std::isfinite(eye.y) || !std::isfinite(eye.z)) return v;
        dt = std::isfinite(dt) ? std::clamp(dt, 0.0, .25) : 0.0;
        since = std::isfinite(since) ? std::clamp(since, 0.0, std::max(secondsPerTick, 0.0)) : 0.0;
        clock_ += dt;
        v.enabled = true;
        v.seconds = clock_;
        const float dust = front(world, *state, eye, since, secondsPerTick, dt, v);
        fall(world, eye, dt, dust, v);
        funnels(world, *state, eye, dt, v);
        hurricane(world, *state, eye, dt, v);
        lightning(world, *state, eye, since, secondsPerTick, v);
        return v;
    }

private:
    static Real fx(float metres) {
        return Real::fromRatio(std::int64_t(std::llround(std::clamp(double(metres), -1e7, 1e7) * 256.0)), 256);
    }

    // The climate has one value a cell and a tick; the eye gets it over about a second, so nothing jumps
    // where the camera crosses a cell or a storm begins.
    // front: share of the dust of a DustFront at the eye.
    void fall(const World& world, render::float3 eye, double dt, float front, render::WeatherView& v) {
        using nature_detail::toF;
        const auto w = physis::weatherAt(world, {fx(eye.x), fx(eye.y), fx(eye.z)});
        render::WeatherFall now = fall_;
        now.amount = now.extinction = now.grains = 0;
        float shade = 0;
        if (w.valid) {
            const float rain = nature_detail::clamp01(toF(w.rain));
            now.amount = std::pow(rain, .6f);
            now.extinction = std::max(0.f, toF(w.extinctionPerKm) - .04f) * .001f;   // clear air belongs to the sky
            now.wind = {toF(w.wind.x), toF(w.wind.y), toF(w.wind.z)};
            if (rain > 0) { now.snow = toF(w.snowShare); now.speed = std::max(.05f, toF(w.fallSpeed)); }
            const float dust = toF(physis::dustExtinctionPerKm(w.dust)), all = std::max(toF(w.extinctionPerKm), 1e-4f);
            const float k = nature_detail::clamp01(dust / all);
            now.color = {.80f + (.55f - .80f) * k, .84f + (.40f - .84f) * k, .90f + (.26f - .90f) * k};
            if (front > 0) {     // the wind that carries the dust; under so much of it the day turns into dusk
                now.wind = {now.wind.x + front_.way.x * frontSpeed_ * front, now.wind.y, now.wind.z + front_.way.z * frontSpeed_ * front};
                now.grains = front;
                const float dim = 1 - .35f * front;
                now.color = {(now.color.x + (front_.color.x - now.color.x) * front) * dim, (now.color.y + (front_.color.y - now.color.y) * front) * dim,
                             (now.color.z + (front_.color.z - now.color.z) * front) * dim};
            }
            shade = std::max(.6f * now.amount, .55f * nature_detail::clamp01(toF(w.thunder)));
        }
        const float k = started_ ? float(1 - std::exp(-dt / .8)) : 1.f;
        started_ = true;
        const auto to = [k](float& a, float b) { a += (b - a) * k; if (std::abs(a) < 1e-6f) a = 0; };
        to(fall_.amount, now.amount); to(fall_.extinction, now.extinction); to(fall_.grains, now.grains);
        to(fall_.snow, now.snow); to(fall_.speed, now.speed); to(shade_, shade);
        to(fall_.wind.x, now.wind.x); to(fall_.wind.y, now.wind.y); to(fall_.wind.z, now.wind.z);
        to(fall_.color.x, now.color.x); to(fall_.color.y, now.color.y); to(fall_.color.z, now.color.z);
        fall_.fallen += double(fall_.speed) * dt;
        fall_.carried[0] += double(fall_.wind.x) * dt;
        fall_.carried[1] += double(fall_.wind.y) * dt;
        fall_.carried[2] += double(fall_.wind.z) * dt;
        v.fall = fall_;
        v.daylight = (1 - shade_) * (1 - .5f * front);
    }

    // The nearest wall of dust; returns the share of its dust at the eye.
    float front(const World& world, const physis::State& state, render::float3 eye, double since, double secondsPerTick,
                double dt, render::WeatherView& v) {
        using nature_detail::toF;
        double best = 1e30;
        std::uint64_t key = 0;
        float share = 0;
        const auto* air = world.resourceConst<physis::WeatherAir>();
        if (!air || air->kind == physis::WeatherAirKind::None) return 0;
        const Vec3 at{fx(eye.x), fx(eye.y), fx(eye.z)};
        world.eachExistingConst<physis::WeatherBank>([&](Entity e, const physis::WeatherBank& b) {
            if (b.kind != physis::WeatherBankKind::DustFront || physis::weatherBankLife(b, state.tick) <= Real{}) return;
            share = std::max(share, toF(physis::dustFrontAt(b, at, state.tick)));
            const double away = std::hypot(toF(b.center.x) - eye.x, toF(b.center.z) - eye.z) - toF(b.radiusMeters);
            if (away > best || (away == best && e.packed() > key)) return;
            best = away; key = e.packed();
            const Vec3 way = physis::dustFrontWay(b);
            const double ticks = secondsPerTick > 0 ? since / secondsPerTick : 0;    // between two ticks it goes on
            const double dx = b.driftPerTick.x.toDouble(), dy = b.driftPerTick.y.toDouble(), dz = b.driftPerTick.z.toDouble();
            auto& f = front_;
            f.enabled = true;
            f.center = {float(b.center.x.toDouble() + dx * ticks), float(b.center.y.toDouble() + dy * ticks), float(b.center.z.toDouble() + dz * ticks)};
            f.way = {toF(way.x), 0, toF(way.z)};
            f.halfWidth = toF(b.radiusMeters); f.height = toF(b.heightMeters);
            f.grown = nature_detail::clamp01(toF(physis::dustFrontHeight(b, state.tick) / b.heightMeters));
            f.strength = nature_detail::clamp01(toF(b.strength));
            f.color = air->kind == physis::WeatherAirKind::Dust ? render::float3{.80f, .43f, .22f} : render::float3{.70f, .49f, .30f};
            frontSpeed_ = secondsPerTick > 0 ? float(std::hypot(dx, dz) / secondsPerTick) : 0.f;
        });
        if (!key) { frontKey_ = 0; front_ = {}; return 0; }
        if (key != frontKey_) { frontKey_ = key; front_.rolled = 0; }
        front_.rolled += double(frontSpeed_) * dt;
        v.front = front_;
        return share;
    }

    void funnels(const World& world, const physis::State& state, render::float3 eye, double dt, render::WeatherView& v) {
        using nature_detail::toF;
        struct Near { double away; std::uint64_t key; render::WeatherFunnel f; double wind; };
        std::vector<Near> near;
        world.eachExistingConst<physis::StormEvent>([&](Entity e, const physis::StormEvent& s) {
            if (!physis::isTornado(s) || !physis::stormActive(s, state.tick)) return;
            Near n;
            n.key = e.packed();
            const auto* track = world.tryGetConst<physis::TornadoTrack>(e);
            const float grown = track ? nature_detail::clamp01(toF(track->intensity)) : 1.f;
            if (grown <= 0) return;
            n.f.id = std::uint32_t(physis::mix64(n.key) & 0x7fffffffu) + 1u;
            n.f.foot = {toF(s.center.x), toF(s.center.y), toF(s.center.z)};
            n.f.radius = toF(s.eyeRadiusMeters);
            n.f.ceiling = toF(s.heightMeters);
            n.f.grown = std::min(1.f, .35f + .65f * grown) * std::min(1.f, grown * 8.f);
            n.f.clockwise = s.clockwise;
            if (const auto* nature = world.tryGetConst<physis::TornadoNature>(e)) {
                n.f.waterspout = nature->waterspout;
                n.f.fire = nature_detail::clamp01(toF(nature->fireness));
            }
            n.wind = toF(s.tangentialWind);
            n.away = std::hypot(double(n.f.foot.x - eye.x), double(n.f.foot.z - eye.z));
            near.push_back(n);
        });
        std::sort(near.begin(), near.end(), [](const Near& a, const Near& b) {
            return a.away != b.away ? a.away < b.away : a.key < b.key;
        });
        std::map<std::uint64_t, double> turned;
        for (std::size_t i = 0; i < near.size(); ++i) {
            auto& n = near[i];
            const auto was = turned_.find(n.key);
            n.f.turned = (was == turned_.end() ? 0.0 : was->second) + n.wind / std::max(double(n.f.radius), 1.0) * dt;
            turned[n.key] = n.f.turned;
            if (i < render::WeatherView::kFunnels) v.funnels[i] = n.f;
        }
        turned_ = std::move(turned);
    }

    void hurricane(const World& world, const physis::State& state, render::float3 eye, double dt, render::WeatherView& v) {
        using nature_detail::toF;
        double best = 1e30, wind = 0;
        std::uint64_t key = 0;
        world.eachExistingConst<physis::StormEvent>([&](Entity e, const physis::StormEvent& s) {
            if (physis::isTornado(s) || !physis::stormActive(s, state.tick)) return;
            const double away = std::hypot(toF(s.center.x) - eye.x, toF(s.center.z) - eye.z) / std::max(1.f, toF(s.outerRadiusMeters));
            if (away > best || (away == best && e.packed() > key)) return;
            best = away; key = e.packed();
            auto& h = v.hurricane;
            const float height = toF(s.heightMeters), base = std::min(1000.f, height * .15f);
            h.enabled = true;
            h.center = {toF(s.center.x), toF(s.center.y) + base, toF(s.center.z)};
            h.eyeRadius = toF(s.eyeRadiusMeters); h.outerRadius = toF(s.outerRadiusMeters);
            h.height = std::max(50.f, height - base);
            h.clockwise = s.clockwise;
            wind = toF(s.tangentialWind);
            // As fierce as Saffir and Simpson begin to count, 33 m/s, it has its whole cloud.
            h.strength = nature_detail::clamp01(float(wind) / 33.f);
        });
        if (!key) { hurricane_ = 0; return; }
        if (key != hurricane_) { hurricane_ = key; hurricaneTurned_ = 0; }
        hurricaneTurned_ += wind / std::max(double(v.hurricane.eyeRadius), 1.0) * dt;
        v.hurricane.turned = hurricaneTurned_;
    }

    static void lightning(const World& world, const physis::State& state, render::float3 eye, double since,
                          double secondsPerTick, render::WeatherView& v) {
        using nature_detail::toF;
        const auto* field = world.resourceConst<physis::LightningField>();
        if (!field || !(secondsPerTick > 0)) return;
        struct Lit { double away; float light; const physis::LightningStrike* s; };
        std::vector<Lit> lit;
        for (const auto& s : field->strikes) {
            if (s.tick > state.tick) continue;
            const float light = lightningGlow(double(state.tick - s.tick) * secondsPerTick + since, s.flashes, toF(s.power));
            if (light <= 0) continue;
            const double away = std::hypot(double(toF(s.to.x) - eye.x), double(toF(s.to.z) - eye.z));
            // Far strokes lighten the air less.
            v.flash = std::max(v.flash, light * float(1.0 / (1.0 + away / 4000.0)));
            if (s.kind != physis::LightningKind::Cloud) lit.push_back({away, light, &s});
        }
        std::sort(lit.begin(), lit.end(), [](const Lit& a, const Lit& b) {
            return a.away != b.away ? a.away < b.away : a.s->id < b.s->id;
        });
        for (std::size_t i = 0; i < std::min(lit.size(), render::WeatherView::kBolts); ++i)
            v.bolts.push_back(weatherBolt(*lit[i].s, lit[i].light));
    }

    std::uint64_t token_ = ~std::uint64_t(0), hurricane_ = 0, frontKey_ = 0;
    float frontSpeed_ = 0;
    render::WeatherDustFront front_;
    double clock_ = 0, hurricaneTurned_ = 0;
    bool started_ = false;
    float shade_ = 0;
    render::WeatherFall fall_;
    std::map<std::uint64_t, double> turned_;
};

} // namespace aiverse::world
