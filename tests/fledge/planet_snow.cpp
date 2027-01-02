// Snow on planets and the tracks in it (engine/fledge/planet_snow.fdg, snow_tracks.fdg) against the digests of the C++ code they came from: a planet and a
// moon with some cells covered, winds from everywhere, wrong weather now and then, loads that press the snow, and the ground between the tracks.
#include "engine/world/PhysisPlanetSnowContacts.h"
#include <cstdio>
#include <cstring>
#include <map>
#include <random>
#include <string>
using namespace nemi;
using namespace nemi::physis;
static std::mt19937_64 rng;
static int64_t in(int64_t a, int64_t b) { return a + int64_t(rng() % uint64_t(b - a + 1)); }
static Vec3 unit(Vec3 d) { const Real l = fxSqrt(d.dot(d)); return l > Real{} ? Vec3{d.x / l, d.y / l, d.z / l} : Vec3{Real::fromInt(1), Real{}, Real{}}; }
static bool chance(int p) { return in(0, 99) < p; }
static Real num(int64_t a, int64_t b) { return Real::fromRatio(in(a * 4096, b * 4096), 4096); }
struct Sum {
    uint64_t h = 1469598103934665603ull;
    void u(uint64_t v) { h = (h ^ v) * 1099511628211ull; h ^= h >> 29; }
    void r(Real v) { uint64_t b; Real w = v == Real{} ? Real{} : v; std::memcpy(&b, &w, 8); u(b); }
    void v(Vec3 p) { r(p.x); r(p.y); r(p.z); }
};
static std::map<std::string, uint64_t> sums;
static void show(const char* k, const Sum& s) { sums[k] = sums[k] * 1099511628211ull ^ s.h; }
static game::Surface surface() {
    game::Surface s;
    game::BodyDef planet, moon, star;
    planet.id = chance(50) ? "planet" : "a"; planet.radius = num(20, chance(20) ? 1500 : 200); planet.faceSize = int(in(1, 9));
    moon.id = "moon"; moon.kind = game::BodyKind::Moon; moon.radius = num(5, 100); moon.faceSize = int(in(1, 5));
    star.id = "star"; star.kind = game::BodyKind::Star; star.faceSize = 0;
    s.bodies = {planet, moon, star};
    s.build();
    return s;
}
static void one() {
    Sum area, snow, press, relief;
    const game::Surface s = surface();
    SnowpackConfig cfg;
    cfg.tickRate = uint32_t(in(1, 3)); cfg.snowfallMmPerHour = uint32_t(in(0, 1000)); cfg.meltMmPerHourPerC = uint32_t(in(0, 100)); cfg.compactMmPerHour = uint32_t(in(0, 1000)); cfg.driftMmPerHour = uint32_t(in(0, 100000));
    std::vector<PlanetSnowSeed> seeds;
    for (int b = 0; b < 2; ++b) for (int f = 0; f < 6; ++f) for (int y = 0; y < s.bodies[size_t(b)].faceSize; ++y) for (int x = 0; x < s.bodies[size_t(b)].faceSize; ++x) {
        PlanetSnowSeed seed;
        seed.key = {s.bodies[size_t(b)].id, f, x, y};
        const auto a = planetSnowReferenceArea(s, seed.key);
        area.u(a ? *a : 7);
        if (chance(25)) continue;
        if (chance(70)) { seed.initial.swe = num(0, chance(10) ? 10 : 1); seed.initial.depth = snowDepthFor(seed.initial.swe, uint32_t(in(cfg.freshDensityPermille, cfg.packedDensityPermille))); }
        seeds.push_back(seed);
    }
    World w;
    for (int i = int(in(0, 5)); i > 0; --i) w.create();
    const bool begun = initializePlanetSnowpack(w, s, seeds, cfg);
    snow.u(begun);
    if (!begun) { show("area", area); show("snow", snow); return; }
    SnowContactConfig contacts;
    contacts.tickRate = cfg.tickRate; contacts.subdivisions = uint8_t(in(2, 8));
    const bool tracks = initializePlanetSnowContacts(w, s, contacts);
    press.u(tracks);
    std::vector<Entity> loads;
    if (tracks) for (int i = 0; i < 12; ++i) { const Entity e = w.create(); w.add<SnowLoadContact>(e, SnowLoadContact{}); loads.push_back(e); }
    const auto place = [&] {
        const int body = int(in(0, 1));
        const Real x = num(-1, 1), y = num(-1, 1), z = num(-1, 1);
        Vec3 d{x, y, z};
        if (d == Vec3{}) d.x = Real::fromInt(1);
        return std::pair{body, game::Surface::anchor(body) + unit(d) * s.bodies[size_t(body)].radius};
    };
    for (uint64_t tick = 1; tick <= 6; ++tick) {
        const int broken = chance(4) ? int(in(0, 60)) : -1;
        const uint64_t salt = rng();
        const Real gale = chance(30) ? Real::fromInt(99) : Real::fromInt(30);
        int at = 0;
        const auto weather = [&](const World&, const PlanetSnowSite& site, uint64_t t, PlanetSnowWeather& out) {
            std::mt19937_64 g(salt ^ uint64_t(site.cell) * 7919);
            const auto part = [&] { return Real::fromRatio(int64_t(g() % 8193) - 4096, 4096); };
            out.key = site.key; out.climateTick = t;
            const Real a = part(), b = part(), c = part(), d = part(), e = part();
            out.snowfall = a < Real{} ? Real{} : a; out.temperature = b * Real::fromInt(20) - Real::fromInt(8); out.wind = Vec3{c, d, e} * gale;
            if (g() % 9 == 0) out.wind = {};
            return at++ != broken;
        };
        const auto done = advancePlanetSnowpack(w, s, tick, weather);
        snow.u(done.has_value());
        if (!done) { --tick; if (chance(50)) break; continue; }
        for (uint64_t v : {done->before, done->after, done->accepted, done->rejected, done->melted, done->moved}) snow.u(v);
        for (const auto& t : done->transfers) { snow.u(t.donor.packed()); snow.u(t.receiver.packed()); snow.u(t.water); }
        const World& read = w;
        read.eachExistingConst<PlanetSnowCell>([&](Entity e, const PlanetSnowCell& c) {
            snow.u(e.packed()); for (int64_t v : snowVolume(const_cast<PlanetSnowCell&>(c).column)) snow.u(uint64_t(v));
            PlanetSnowSurfaceSample q; snow.u(samplePlanetSnowpack(read, s, e, q)); snow.v(q.snowTop); snow.r(q.snow.density);
        });
        if (!tracks) continue;
        for (Entity e : loads) {
            const auto [body, p] = place();
            const auto spot = locatePlanetSnowContact(w, s, s.bodies[size_t(body)].id, p);
            press.u(spot.has_value());
            auto& c = w.get<SnowLoadContact>(e);
            c.active = spot && chance(90);
            if (!spot) continue;
            press.u(spot->site.column.packed()); press.u(uint64_t(spot->site.u) * 65536 + spot->site.v); press.u(uint64_t(spot->uRaw) << 32 | spot->vRaw);
            c.site = spot->site; c.completedTick = tick; c.normalLoadMilliN = uint64_t(in(0, 100000000)); c.coveredAreaCm2 = uint64_t(in(1, 3000));
        }
        const bool pressed = advancePlanetSnowContacts(w, s, tick);
        press.u(pressed);
        if (!pressed) { for (Entity e : loads) w.get<SnowLoadContact>(e).active = false; press.u(advancePlanetSnowContacts(w, s, tick)); }
        const auto& state = *read.resourceConst<SnowContactState>();
        for (const auto& t : state.tracks) { press.u(t.site.column.packed()); press.u(t.indent.depthRaw); press.u(t.indent.rateCarry); }
        for (int i = 0; i < 30; ++i) { const auto [body, p] = place(); relief.r(samplePlanetSnowTrackRelief(w, s, s.bodies[size_t(body)].id, p)); }
    }
    show("area", area); show("snow", snow); show("press", press); show("relief", relief);
}
int main(int argc, char** argv) {
    const bool print = argc > 1;
    int faults = 0;
    rng.seed(argc > 2 ? std::strtoull(argv[2], nullptr, 10) : 20261229);
    for (int c = argc > 3 ? std::atoi(argv[3]) : 150; c > 0; --c) one();
    const auto check = [&](const char* name, [[maybe_unused]] uint64_t fixed, [[maybe_unused]] uint64_t floats) {
#if NEMI_NUMERIC_FLOAT
        const uint64_t was = floats;
#else
        const uint64_t was = fixed;
#endif
        const uint64_t is = sums[name];
        if (print) std::printf("%s %016llx\n", name, (unsigned long long)is);
        else if (is != was) { std::printf("planet_snow: %s is %016llx\n", name, (unsigned long long)is); ++faults; }
    };
    check("area", 0xb7fc26f673ca6568, 0xe8c96a8d23d8c954);
    check("snow", 0x11e2fafe422327af, 0x0cd82656d2800ce2);
    check("press", 0x013329ee093b6aca, 0x0cd1d12a42bcae67);
    check("relief", 0xe72ab74ed58ff238, 0xe5d4a865077133e5);
    if (!print && !faults) std::printf("planet_snow ok\n");
    return faults ? 1 : 0;
}
