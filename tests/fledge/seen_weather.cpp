// The weather of PHYSIS for the picture (engine/fledge/seen_weather.fdg) against the digests of the C++ code it came from: random skies with walls of dust,
// funnels, hurricanes and lightning, seen by a camera that goes about, stands still, loses its map and has frames of every length.
#include "engine/world/PhysisSkyBridge.h"
#include "engine/world/PhysisWeatherPresentation.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <map>
#include <random>
#include <string>
using namespace nemi;
using namespace nemi::physis;
static std::mt19937_64 rng;
static int64_t in(int64_t a, int64_t b) { return a + int64_t(rng() % uint64_t(b - a + 1)); }
static bool chance(int p) { return in(0, 99) < p; }
static Real num(int64_t a, int64_t b) { return Real::fromRatio(in(a * 4096, b * 4096), 4096); }
static float flt(float a, float b) { return a + (b - a) * float(in(0, 1 << 20)) / float(1 << 20); }
struct Sum {
    uint64_t h = 1469598103934665603ull;
    void u(uint64_t v) { h = (h ^ v) * 1099511628211ull; h ^= h >> 29; }
    void f(float v) { uint32_t b; if (v == 0) v = 0; std::memcpy(&b, &v, 4); u(v != v ? 1 : b); }
    void d(double v) { uint64_t b; if (v == 0) v = 0; std::memcpy(&b, &v, 8); u(v != v ? 1 : b); }
    void v(render::float3 p) { f(p.x); f(p.y); f(p.z); }
};
static std::map<std::string, uint64_t> sums;
static void show(const char* k, const Sum& s) { sums[k] = sums[k] * 1099511628211ull ^ s.h; }
static World make() {
    World w;
    Settings s;
    s.width = int(in(1, 8)); s.height = int(in(1, 8)); s.originX = int(in(-6, 0)); s.originZ = int(in(-6, 0)); s.cellSizeMeters = int(in(20, 900)); s.seed = rng();
    initialize(w, s);
    if (chance(92)) w.setResource<WeatherAir>(weatherAirPreset(WeatherAirKind(in(0, 4))));
    for (Entity e : std::vector<Entity>(w.resourceConst<State>()->cells)) {
        auto& a = w.get<Atmosphere>(e);
        a.rain = chance(40) ? Real{} : num(0, 1); a.snow = chance(60) ? Real{} : num(0, 1); a.temperature = num(-20, 40); a.humidity = num(0, 1); a.wind = {num(-40, 40), num(-40, 40)};
    }
    const auto place = [&](int m) { const Real x = num(-m, m), y = num(-50, 300), z = num(-m, m); return Vec3{x, y, z}; };
    for (int i = int(in(0, 5)); i > 0; --i) {
        WeatherBank b;
        b.kind = WeatherBankKind(in(0, 3)); if (chance(40)) b.kind = WeatherBankKind::DustFront;
        b.center = place(chance(50) ? 500 : 9000); b.driftPerTick = {num(-2, 2), num(-1, 1), num(-2, 2)}; b.heightMeters = num(50, 2000); b.radiusMeters = b.heightMeters * num(4, 20);
        b.strength = chance(10) ? Real{} : num(0, 1); b.startTick = uint64_t(in(0, 20)); b.durationTicks = uint32_t(in(0, 60)); b.rampTicks = uint32_t(in(0, 20)); b.enabled = chance(90);
        const Entity e = w.create(); w.add<WeatherBank>(e, b);
    }
    for (int i = int(in(0, 9)); i > 0; --i) {
        StormEvent s1;
        s1.kind = StormKind(chance(60) ? 1 : in(0, 2)); s1.center = place(2000); s1.eyeRadiusMeters = num(0, 60); s1.outerRadiusMeters = num(60, 4000); s1.heightMeters = num(10, 9000);
        s1.tangentialWind = num(0, 90); s1.clockwise = chance(50); s1.enabled = chance(90); s1.startTick = uint64_t(in(0, 6)); s1.durationTicks = uint32_t(in(0, 60));
        if (chance(15)) s1.center = {Real::fromInt(int(in(-1, 1)) * 100), Real{}, Real{}};
        const Entity e = w.create(); w.add<StormEvent>(e, s1);
        if (chance(70)) { TornadoTrack t; t.intensity = chance(20) ? Real{} : num(0, 2); w.add<TornadoTrack>(e, t); }
        if (chance(50)) { TornadoNature n; n.waterspout = chance(50); n.fireness = num(0, 2); w.add<TornadoNature>(e, n); }
    }
    if (chance(80)) {
        LightningField f;
        for (int i = int(in(0, 14)); i > 0; --i) {
            LightningStrike s1;
            s1.id = f.nextId++; s1.kind = LightningKind(in(0, 2)); s1.tick = uint64_t(in(0, 60)); s1.from = place(3000); s1.to = place(3000); s1.from.y = num(500, 1500); s1.seed = rng();
            s1.flashes = uint32_t(in(0, 10)); s1.power = num(0, 3);
            f.strikes.push_back(s1);
        }
        w.setResource<LightningField>(std::move(f));
    }
    return w;
}
static void look() {
    Sum funnels, storm, wall, air, bolts, sky;
    World w = make();
    world::PhysisWeatherPresentation p;
    world::PhysisSkyBinding clouds;
    render::PhysicalSkySettings authored; authored.enabled = true; authored.cloudScale = flt(100, 9000); authored.extinction = flt(0, .02f); authored.haze = flt(0, .001f);
    world::PhysisSkyPolicy policy; if (chance(30)) policy = {flt(-1, 2), flt(-1, 2), flt(-1, 2), flt(0, 9), chance(20) ? NAN : flt(0, 9)};
    uint64_t token = 1;
    render::float3 eye{flt(-900, 900), flt(-2, 300), flt(-900, 900)};
    const double step = chance(5) ? 0 : chance(20) ? 1.0 : .05;
    const std::vector<Entity> cells = w.resourceConst<State>()->cells;
    for (int k = 0; k < 24; ++k) {
        if (chance(60)) w.resource<State>()->tick += uint64_t(chance(5) ? in(0, 2000) : in(1, 3));
        if (chance(3)) w.resource<State>()->tick = uint64_t(in(0, 40));
        if (chance(3)) ++token;
        if (chance(50)) { eye.x += flt(-90, 90); eye.z += flt(-90, 90); }
        if (chance(20)) { const Entity e = cells[size_t(in(0, int64_t(cells.size()) - 1))]; auto& a = w.get<Atmosphere>(e); a.rain = num(0, 1); a.wind = {num(-40, 40), num(-40, 40)}; }
        auto at = eye; if (chance(2)) at.y = NAN;
        const double dt = chance(10) ? 0 : chance(3) ? NAN : chance(5) ? 3 : double(flt(0, .1f)), since = chance(3) ? INFINITY : double(flt(-.01f, 1.2f));
        const auto v = p.update(w, at, since, step, dt, token);
        air.u(v.enabled); air.d(v.seconds); air.f(v.daylight); air.d(v.fall.fallen); for (double c : v.fall.carried) air.d(c); air.v(v.fall.wind); air.v(v.fall.color);
        for (float c : {v.fall.amount, v.fall.snow, v.fall.speed, v.fall.extinction, v.fall.grains}) air.f(c);
        for (const auto& f : v.funnels) { funnels.d(f.turned); funnels.v(f.foot); funnels.v(f.dust); for (float c : {f.ceiling, f.radius, f.grown, f.fire}) funnels.f(c); funnels.u(uint64_t(f.id) * 4 + f.clockwise * 2 + f.waterspout); }
        const auto& h = v.hurricane; storm.d(h.turned); storm.v(h.center); for (float c : {h.eyeRadius, h.outerRadius, h.height, h.strength}) storm.f(c); storm.u(h.enabled * 2 + h.clockwise);
        const auto& f = v.front; wall.d(f.rolled); wall.v(f.center); wall.v(f.way); wall.v(f.color); for (float c : {f.halfWidth, f.height, f.grown, f.strength}) wall.f(c); wall.u(f.enabled);
        bolts.f(v.flash); bolts.u(v.bolts.size()); for (const auto& b : v.bolts) { bolts.f(b.light); for (const auto& q : b.points) { bolts.v(q.position); bolts.f(q.bright); } }
        const Vec3 spot{Real::fromRatio(int64_t(eye.x * 16), 16), Real::fromInt(2), Real::fromRatio(int64_t(eye.z * 16), 16)};
        const auto c = clouds.update(w, spot, token, step, authored, policy);
        sky.u(c.hasAtmosphere); sky.u(c.tick); sky.f(c.displacementMeters.x); sky.f(c.displacementMeters.y);
        for (float q : {c.settings.coverage, c.settings.extinction, c.settings.haze, c.settings.windX, c.settings.windZ}) sky.f(q);
    }
    for (int k = 0; k < 20; ++k) { const double s = double(flt(-.1f, 1.4f)); const uint32_t n = uint32_t(in(0, 12)); const float q = flt(-1, 3); bolts.f(world::lightningGlow(s, n, q)); }
    show("funnels", funnels); show("storm", storm); show("wall", wall); show("air", air); show("bolts", bolts); show("sky", sky);
}
int main(int argc, char** argv) {
    const bool print = argc > 1;
    int faults = 0;
    rng.seed(argc > 2 ? std::strtoull(argv[2], nullptr, 10) : 20261229);
    for (int c = argc > 3 ? std::atoi(argv[3]) : 400; c > 0; --c) look();
    const auto check = [&](const char* name, [[maybe_unused]] uint64_t fixed, [[maybe_unused]] uint64_t floats) {
#if NEMI_NUMERIC_FLOAT
        const uint64_t was = floats;
#else
        const uint64_t was = fixed;
#endif
        const uint64_t is = sums[name];
        if (print) std::printf("%s %016llx\n", name, (unsigned long long)is);
        else if (is != was) { std::printf("seen_weather: %s is %016llx\n", name, (unsigned long long)is); ++faults; }
    };
    check("funnels", 0x25c8bc20d031af9e, 0x25c8bc20d031af9e);
    check("storm", 0xb05f9467be3a5a0a, 0xb05f9467be3a5a0a);
    check("wall", 0x331dcb85d7407db3, 0x3fb2caaa56465360);
    check("air", 0x10a8934e38c646cd, 0x7177208527c62bd2);
    check("bolts", 0x28b8da0663d51757, 0x132f6d04c093c302);
    check("sky", 0xd75494cc7938afca, 0x295cffbe0701f549);
    if (!print && !faults) std::printf("seen_weather ok\n");
    return faults ? 1 : 0;
}
