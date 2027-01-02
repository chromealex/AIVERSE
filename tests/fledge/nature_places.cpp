// Plants that nature has broken (engine/fledge/plant_falls.fdg) and where the pictures of nature look (nature_places.fdg) against the digests of the C++
// code they came from: ledgers that take, refuse, take back and forget falls, and random skies around random cameras with what maps say about them.
#include "engine/world/PhysisNatureFallHost.h"
#include "engine/world/PhysisNatureRuntimeConfig.h"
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
    void r(Real v) { u(uint64_t(q16(v))); }
    void s(const std::string& t) { for (char c : t) u(uint8_t(c)); u(t.size()); }
};
static std::map<std::string, uint64_t> sums;
static void show(const char* k, const Sum& s) { sums[k] = sums[k] * 1099511628211ull ^ s.h; }

static void swirl(const world::NaturePresentationFrame& f, float x, float z, Vec3& wind) { world::nature_runtime_detail::tornadoWaterWind(f, x, z, wind); }
static bool ledgerSound(const std::vector<world::NatureFallRecord>& r) { return world::natureFallsValid(r); }

static world::NatureFallRecord fall(Entity e, uint64_t tick, uint64_t key, world::NatureFallPlantId plant) {
    world::NatureFallRecord r;
    r.entityPacked = e.packed(); r.climateTick = tick; r.eventKey = key; r.plant = plant; r.habit = uint8_t(chance(5) ? 2 : in(0, 1));
    r.xCm = in(-900000, 900000); r.zCm = in(-900000, 900000); r.plantedHeightCm = int32_t(in(-400, 90000)); r.directionXPermille = int32_t(in(-1010, 1010));
    r.directionZPermille = int32_t(in(-1000, 1000)); r.supportPermille = uint32_t(in(0, 1010)); r.exposedCm = uint32_t(in(0, 300)); r.soilRevision = rng();
    return r;
}
static void ledger() {
    Sum s;
    World w;
    w.setResource<world::NatureFallHostState>(world::NatureFallHostState{});
    std::vector<Entity> all;
    std::vector<world::NatureFallRecord> told;
    for (int i = 0; i < 8; ++i) all.push_back(w.create());
    const auto plant = [] { const uint32_t a = uint32_t(in(0, 3)); return world::NatureFallPlantId{a, uint64_t(in(0, 4)) << 33}; };
    for (int k = 0; k < 90; ++k) {
        const Entity e = all[size_t(in(0, 7))];
        switch (in(0, 7)) {
        case 0: { const auto p = plant(); s.u(world::bindNatureFallPlant(w, e, p)); break; }
        case 1: s.u(chance(40) && world::unbindNatureFallPlant(w, e)); break;
        case 2: { const uint64_t before = uint64_t(in(0, 12)), most = uint64_t(in(1, 4)); s.u(world::pruneNatureFallHistory(w, before, most)); break; }
        case 3: {
            const auto& records = w.resourceConst<world::NatureFallHostState>()->records;
            if (records.empty()) break;
            const auto r = records[size_t(in(0, int64_t(records.size()) - 1))];
            NatureFractureOutboxComponent box; box.delivery = chance(80) ? NatureFractureDelivery::Empty : NatureFractureDelivery::Pending; box.eventKey = r.eventKey; box.climateTick = r.climateTick;
            const Entity owner = Entity::fromPacked(r.entityPacked);
            w.remove<NatureFractureOutboxComponent>(owner); w.add<NatureFractureOutboxComponent>(owner, box);
            s.u(world::retireNatureFall(w, owner, r.eventKey, r.climateTick));
            break;
        }
        default: {
            NatureFractureEvent event; event.entity = e; event.climateTick = uint64_t(in(0, 9)); event.eventKey = uint64_t(in(1, 3));
            const auto* bound = world::natureFallPlantOf(w, e);
            auto r = fall(e, event.climateTick, event.eventKey, bound && chance(95) ? *bound : plant());
            if (!told.empty() && chance(30)) { r = told[size_t(in(0, int64_t(told.size()) - 1))]; event.entity = Entity::fromPacked(r.entityPacked); event.climateTick = r.climateTick; event.eventKey = r.eventKey; if (chance(30)) ++r.exposedCm; }
            NatureFractureOutboxComponent box; box.delivery = chance(95) ? NatureFractureDelivery::Pending : NatureFractureDelivery::Empty; box.eventKey = event.eventKey; box.climateTick = event.climateTick;
            w.remove<NatureFractureOutboxComponent>(event.entity); w.add<NatureFractureOutboxComponent>(event.entity, box);
            const auto what = world::stageNatureFall(w, event, r);
            s.u(uint64_t(what)); if (what == NatureFractureDisposition::DurablyCommitted) told.push_back(r);
        }
        }
        const auto& state = *w.resourceConst<world::NatureFallHostState>();
        s.u(state.revision); s.u(state.records.size());
        for (const auto& r : state.records) { s.u(r.entityPacked); s.u(r.climateTick); s.u(r.eventKey); s.u(r.active); s.u(r.exposedCm); }
        std::string why; s.u(world::natureFallPlantsValid(w, why)); s.u(ledgerSound(state.records));
        auto broken = state.records;
        if (!broken.empty()) { auto& r = broken[size_t(in(0, int64_t(broken.size()) - 1))]; switch (in(0, 3)) { case 0: r.active = !r.active; break; case 1: r.climateTick = uint64_t(in(0, 9)); break; case 2: r.plant = plant(); break; default: r.directionZPermille = 1001; } s.u(ledgerSound(broken)); }
    }
    show("ledger", s);
}

static World sky() {
    World w;
    Settings s;
    s.width = int(in(1, 14)); s.height = int(in(1, 14)); s.originX = int(in(-9, 3)); s.originZ = int(in(-9, 3)); s.cellSizeMeters = int(in(2, 200)); s.seed = rng();
    initialize(w, s);
    if (chance(85)) initializeDisasters(w);
    for (Entity e : std::vector<Entity>(w.resourceConst<State>()->cells)) {
        auto& a = w.get<Atmosphere>(e); a.wind.x = num(-40, 40); a.wind.y = num(-40, 40);
        auto& g = w.get<Surface>(e); g.wetness = num(0, 1); g.snowpack = chance(50) ? Real{} : num(0, 1);
        if (auto* h = w.tryGet<HazardCell>(e)) { h->fire = chance(50) ? Real{} : num(0, 1); h->fuel = num(0, 1); }
    }
    for (int i = int(in(0, 5)); i > 0; --i) {
        StormEvent s1;
        s1.kind = StormKind(chance(80) ? 1 : in(0, 2)); s1.center.x = num(-900, 900); s1.center.z = num(-900, 900); s1.eyeRadiusMeters = num(0, 20); s1.outerRadiusMeters = num(20, 300); s1.heightMeters = num(10, 900);
        s1.tangentialWind = num(0, 90); s1.clockwise = chance(50); s1.durationTicks = uint32_t(in(0, 60));
        const Entity e = w.create(); w.add<StormEvent>(e, s1);
        if (chance(90)) { TornadoTrack t; t.intensity = chance(20) ? Real{} : num(0, 2); w.add<TornadoTrack>(e, t); }
        if (chance(50)) { TornadoNature n; n.waterspout = chance(50); n.fireness = num(0, 2); n.soil = num(-1, 9); n.spray = num(0, 2); w.add<TornadoNature>(e, n); }
    }
    return w;
}
static std::string value(int kind) {
    static const char* const odd[] = {"null", "true", "false", "\"x\"", "[1]", "{}", "-1", "1e3", "9999999"};
    if (chance(6)) return odd[in(0, 8)];
    if (kind == 0) return chance(50) ? "true" : "false";
    const auto two = [](int64_t whole, int64_t part) { return std::to_string(whole) + "." + std::to_string(part); };
    if (kind == 1) { const int64_t a = in(5, 4100), b = in(0, 99); return two(a, b); }
    if (kind == 2) return std::to_string(in(1, 520));
    if (kind == 3) { const int64_t a = in(0, 4), b = in(0, 9999); return two(a, b); }
    return std::to_string(in(0, 65));
}
static void look() {
    Sum rules, frame, winds, water;
    for (int k = 0; k < 6; ++k) {
        std::string text = "{\"physis\":";
        if (chance(5)) text += value(0);
        else {
            text += "{\"seed\":1";
            if (chance(20)) text += ",\"enabled\":" + value(0);
            if (chance(90)) {
                text += ",\"presentation\":";
                if (chance(12)) text += value(0);
                else {
                    static const std::pair<const char*, int> keys[] = {{"fx", 0}, {"audio", 0}, {"vegetationWind", 0}, {"waterWind", 0}, {"sky", 0}, {"tornado", 0}, {"weather", 0}, {"radiusMeters", 1}, {"maxRegionCells", 2}, {"fxWindScale", 3}, {"windFieldNodes", 4}};
                    text += "{\"a\":1";
                    for (const auto& [key, kind] : keys) if (chance(35)) text += std::string(",\"") + key + "\":" + value(kind);
                    text += "}";
                }
            }
            text += "}";
        }
        text += "}";
        try {
            const auto c = world::natureRuntimeConfigFromMap(Json::parse(text));
            rules.u(c.has_value());
            if (c) { for (bool b : {c->fx, c->audio, c->vegetationWind, c->waterWind, c->sky, c->tornado, c->weather, c->any()}) rules.u(b); rules.f(c->radiusMeters); rules.u(uint64_t(c->maxRegionCells)); rules.f(c->fxWindScale); rules.u(uint64_t(c->windFieldNodes)); }
        } catch (const std::out_of_range& e) { rules.u(7); rules.s(e.what());
        } catch (const std::invalid_argument& e) { rules.u(8); rules.s(e.what());
        } catch (const std::exception& e) { rules.u(9); rules.s(e.what()); }
    }
    const World w = sky();
    for (int k = 0; k < 4; ++k) {
        world::NaturePresentationPolicy p;
        p.centerX = chance(5) ? 1e9f : flt(-900, 900); p.centerZ = chance(5) ? -1e9f : flt(-900, 900); p.radiusMeters = flt(1, 700); p.maxRegionCells = int(in(2, 40)); p.maxFlames = 40;
        if (chance(2)) p.radiusMeters = 0;
        world::NaturePresentationFrame f;
        try { f = world::buildNaturePresentation(w, p); } catch (const std::invalid_argument& e) { frame.s(e.what()); continue; }
        for (int v : {f.originX, f.originZ, f.width, f.height}) frame.u(uint64_t(int64_t(v)));
        for (float v : {f.meanWindX, f.meanWindZ, f.maxWindSpeed, f.burningArea, f.cellSize, f.flameSpacing}) frame.f(v);
        for (const auto& c : f.cells) { for (float v : {c.fire, c.charred, c.wetness, c.snow, c.windX, c.windZ, c.elevation}) frame.f(v); frame.u(uint64_t(c.present)); }
        for (const auto& c : f.flames) { frame.u(c.key); frame.f(c.x); frame.f(c.intensity); }
        for (const auto& t : f.tornadoes) { frame.u(t.key); for (float v : {t.x, t.z, t.intensity, t.fireness, t.soil, t.outerRadius}) frame.f(v); }
        try {
            const auto wind = world::forestWindFromNature(f); winds.u(uint64_t(int64_t(wind.xCmPerSec))); winds.u(uint64_t(int64_t(wind.zCmPerSec))); winds.u(wind.gustPermille);
            const int nodes = int(in(0, 70));
            if (const auto field = world::forestWindFieldFromNature(f, nodes)) {
                winds.u(uint64_t(field->originXcm)); winds.u(uint64_t(field->originZcm)); winds.u(uint64_t(field->spacingCm)); winds.u(field->columns); winds.u(field->rows);
                for (const auto& q : field->samples) { winds.u(uint64_t(int64_t(q.xCmPerSec))); winds.u(uint64_t(int64_t(q.zCmPerSec))); winds.u(q.gustPermille); }
            } else winds.u(3);
        } catch (const std::invalid_argument& e) { winds.s(e.what()); }   // a wind that is too strong for plants
        for (int i = 0; i < 6; ++i) {
            Vec3 v; v.x = num(-30, 30); v.y = num(-3, 3); v.z = num(-30, 30);
            float x = flt(-900, 900), z = flt(-900, 900);
            if (!f.tornadoes.empty() && chance(60)) { const auto& t = f.tornadoes[size_t(in(0, int64_t(f.tornadoes.size()) - 1))]; x = t.x; z = t.z; if (chance(80)) { x += flt(-300, 300); z += flt(-300, 300); } }
            swirl(f, x, z, v); water.r(v.x); water.r(v.y); water.r(v.z);
        }
    }
    show("rules", rules); show("frame", frame); show("winds", winds); show("water", water);
}
int main(int argc, char** argv) {
    const bool print = argc > 1;
    int faults = 0;
    rng.seed(argc > 2 ? std::strtoull(argv[2], nullptr, 10) : 20261229);
    for (int c = argc > 3 ? std::atoi(argv[3]) : 300; c > 0; --c) { ledger(); look(); }
    const auto check = [&](const char* name, [[maybe_unused]] uint64_t fixed, [[maybe_unused]] uint64_t floats) {
#if NEMI_NUMERIC_FLOAT
        const uint64_t was = floats;
#else
        const uint64_t was = fixed;
#endif
        const uint64_t is = sums[name];
        if (print) std::printf("%s %016llx\n", name, (unsigned long long)is);
        else if (is != was) { std::printf("nature_places: %s is %016llx\n", name, (unsigned long long)is); ++faults; }
    };
    check("ledger", 0xd484ceb04f7f8440, 0xd484ceb04f7f8440);
    check("rules", 0xd9e37f39b15d81d2, 0x32bd75c7e5d84d10);
    check("frame", 0x803425eb76c5d26e, 0x6925d9a9d1b5254e);
    check("winds", 0x39267a3dc70b273a, 0x61463eade4f062c8);
    check("water", 0xcc4a4679945d67d9, 0xcc4a4679945d67d9);
    if (!print && !faults) std::printf("nature_places ok\n");
    return faults ? 1 : 0;
}
