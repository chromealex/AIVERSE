#include "shadow/lab_log.h"
#include "engine/world/PhysisNatureRuntime.h"
#include "engine/world/PhysisNatureGrass.h"
#include "engine/world/PhysisTerraWeaveFallBridge.h"
#include "engine/physis/PhysisIntegration.h"
#include "engine/physis/PhysisTornadoAssets.h"
#include "engine/physis/PhysisPresentation.h"
#include "engine/physis/PhysisAutoInstall.h"
#include "engine/physis/PhysisProjectConfig.h"
#include "engine/physis/PhysisDiagnostics.h"
struct Row { const void* data; std::int64_t len; };
extern "C" { Row lab_nemi_fdg_lab_world(Row); Row lab_nemi_fdg_lab_world_float(Row); void lab_nemi_fdg_on_error(void (*)(void*, const char*), void*); }
#include <cstdio>
#include <cstring>
#include <map>
#include <memory>
using namespace nemi;
using namespace nemi::physis;
using LoadedHash = PersistentEcsRegistry::LoadedHash;
using Bytes = std::string;
static std::uint64_t g = 1;
static std::uint64_t next() { g += 0x9e3779b97f4a7c15ull; auto z = g; z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ull; z = (z ^ (z >> 27)) * 0x94d049bb133111ebull; return z ^ (z >> 31); }
static int upto(int n) { return int(next() % std::uint64_t(n)); }
static bool one(int n) { return upto(n) == 0; }
static Real num(int lo, int hi) { return Real::fromRatio(std::int64_t(lo) * 1024 + std::int64_t(next() % (std::uint64_t(hi - lo) * 1024 + 1)), 1024); }
static Real share() { return one(6) ? Real{} : one(6) ? Real::fromInt(1) : num(0, 1); }
template<class... A> static void put(Bytes& b, A... v) { Archive a(&b); a(v...); }

static int hurts;
static Bytes* logTo;
static Real depthOf(Real x, Real z) {
    const auto i = x.floorInt() & 63;
    return i < 18 && (z.floorInt() & 63) < 40 ? Real::fromRatio(i, 9) : Real{};
}
class Host final {
    InstallOptions o_; std::string map_; bool* there_; bool falls_;
public:
    Host(InstallOptions o, std::string map, bool* there, bool falls) : o_(std::move(o)), map_(std::move(map)), there_(there), falls_(falls) {}
    std::string name() const { return "lab"; }
    void setup(Simulation& s, const Json&, const Json&) { if (map_.empty()) install(s, o_); else *there_ = autoInstallFromMap(s, Json::parse(map_)); if (falls_) world::installNatureFallHost(s); }
    void applyCommand(Simulation&, const Command&) {}
    void hashState(Simulation&, Hasher&) {}
    int result(Simulation&) { return 0; }
    bool serializeState(Simulation&, Archive& a) { return a.ok(); }
    void environmentDamage(Simulation& s, Entity e, Real amount, Entity by) {
        put(*logTo, e, amount, by);
        ++hurts;
        if (hurts % 23 == 0) s.world().destroy(e);
        if (hurts % 97 == 0) s.world().destroy(by);
    }
    Real environmentWaterDepth(Simulation&, Real x, Real z) { return depthOf(x, z); }
};
struct Ids { std::vector<std::string> list; };
static Ids idsOf(const InstallOptions& o) {
    Ids r; auto& l = r.list;
    for (auto n : {"cell", "atmosphere", "surface", "climate_zone", "weather_front", "material"}) l.push_back(n);
    if (o.enableWindZones) { l.push_back("wind_zone"); l.push_back("wind_shelter"); }
    if (o.enableGravityFields) { l.push_back("gravity_field"); l.push_back("gravity_settings"); }
    if (o.enableStorms || o.enableTornadoes) l.push_back("storm_event");
    if (o.enableTornadoes) for (auto n : {"tornado_track", "nature_carriable", "tornado_debris", "tornado_nature", "tornado_embers", "ground_scour"}) l.push_back(n);
    if (o.enableWeather) for (auto n : {"weather_air", "weather_bank", "lightning"}) l.push_back(n);
    if (o.enableForces) for (auto n : {"force_receiver", "force_output"}) l.push_back(n);
    if (o.enableNatureContacts) for (auto n : {"nature_probe", "nature_contact"}) l.push_back(n);
    if (o.enableNatureStress) for (auto n : {"nature_stress_receiver", "nature_stress_output"}) l.push_back(n);
    if (o.enableFractureOutbox) l.push_back("fracture_outbox");
    l.push_back("state");
    if (o.enableDisasters) for (auto n : {"hazard", "quake_event", "disaster_state"}) l.push_back(n);
    if (o.enableSnowpack) for (auto n : {"snowpack_layer", "snowpack_state"}) l.push_back(n);
    if (o.streamingChunkCells) for (auto n : {"active_chunks", "activity_anchor"}) l.push_back(n);
    for (auto& s : l) s = "physis." + s;
    return r;
}
static Bytes chunkOf(Simulation& s, const std::string& id) {
    LoadedHash::Chunk c;
    if (!s.persistentEcs().captureSchema(s.world(), id, c)) { std::printf("no schema %s\n", id.c_str()); std::exit(3); }
    return c.bytes;
}
static void places(Simulation& s, Bytes& out) {
    std::uint32_t n = 0;
    s.world().eachExistingConst<Transform>([&](Entity, const Transform&) { ++n; });
    put(out, n);
    s.world().eachExistingConst<Transform>([&](Entity e, const Transform& t) { Entity x = e; Vec3 p = t.pos; put(out, x, p); });
}
// where each chunk of the expected bytes begins, to say what differs
struct Mark { std::size_t at; std::string what; };
static std::vector<Mark> marks;
static void save(Simulation& s, const Ids& ids, Bytes& out, int tick) {
    for (const auto& id : ids.list) {
        const auto b = chunkOf(s, id);
        marks.push_back({out.size(), id + " @" + std::to_string(tick)});
        std::string name = id; put(out, name);
        put(out, std::uint32_t(b.size()));
        out.insert(out.end(), b.begin(), b.end());
    }
    marks.push_back({out.size(), "places @" + std::to_string(tick)});
    places(s, out);
    marks.push_back({out.size(), "ops after @" + std::to_string(tick)});
}
static int X0, Z0, W, D, S;
static Vec3 spot() { return {num(X0 * S - S, (X0 + W) * S + S), num(-5, 60), num(Z0 * S - S, (Z0 + D) * S + S)}; }
static Vec3 arrow(int n) { return {num(-n, n), one(2) ? Real{} : num(-n, n), num(-n, n)}; }
static StormEvent someStorm(bool tornado) {
    StormEvent e; e.center = spot(); e.center.y = num(-3, 10); e.driftPerTick = arrow(2);
    e.eyeRadiusMeters = num(1, 2 * S); e.outerRadiusMeters = e.eyeRadiusMeters + num(1, 6 * S); e.heightMeters = num(20, 300);
    e.tangentialWind = num(5, 70); e.radialInflow = num(0, 15); e.updraft = one(2) ? num(0, 2) : num(0, 40); e.precipitationBoost = share(); e.pressureDrop = num(0, 60);
    e.startTick = std::uint64_t(upto(8)); e.durationTicks = one(2) ? 0 : std::uint32_t(5 + upto(40));
    e.kind = tornado ? StormKind::Tornado : StormKind(upto(2)); e.clockwise = one(2); e.enabled = !one(8);
    return e;
}
static TornadoTrack someTrack() {
    TornadoTrack t; t.mode = TornadoPathMode(upto(3)); t.speedPerTick = num(0, 4); t.heading = num(0, 1); t.turnPerTick = Real::fromRatio(upto(30), 200);
    t.rng = one(5) ? 0 : next();
    if (one(2)) { t.boundsMin = spot(); t.boundsMax = t.boundsMin + Vec3{num(1, 80), Real{}, num(1, 80)}; }
    for (int i = upto(5); i > 0; --i) t.waypoints.push_back(spot());
    t.loop = one(2); t.rampTicks = std::uint32_t(upto(8)); t.damagePerTick = one(3) ? Real{} : num(0, 5); t.damageRadiusMeters = one(2) ? Real{} : num(1, 3 * S);
    t.fireSuppression = share(); t.fireFanning = share(); t.maxDebris = one(4) ? 0 : std::uint32_t(upto(40)); t.debrisPerTick = one(5) ? Real{} : num(0, 5);
    t.debrisMassKg = num(1, 3); t.debrisAreaSqMeters = num(0, 1); t.debrisLifeTicks = std::uint32_t(3 + upto(40));
    return t;
}
static TornadoNature someNature() {
    auto n = defaultTornadoNature(std::uint32_t(5 + upto(20)));
    n.kind = TornadoSurfaceKind(upto(3));
    if (one(2)) { n.waterDecayPerTick = num(0, 1); n.recoverPerTick = share(); n.spoutLandDecayPerTick = share(); }
    if (one(2)) { n.intakePerTick = one(2) ? Real::fromInt(1) : share(); n.ignitePerTick = share(); n.halfHeat = num(0, 9); }
    n.emberPerTick = num(0, 6); n.emberIgnite = one(2) ? Real::fromInt(1) : share(); n.maxEmbers = std::uint32_t(upto(40)); n.emberLifeTicks = std::uint32_t(4 + upto(200));
    n.heatDamagePerTick = one(3) ? Real{} : num(0, 4); n.scourPerTick = one(3) ? Real{} : num(0, 1); n.waterThresholdMeters = num(0, 3); n.depositPerTick = share(); n.soilCapacity = num(1, 50);
    n.fire = !one(5); n.rng = one(6) ? 0 : next();
    return n;
}
static WeatherBank someBank() {
    WeatherBank b; b.kind = one(2) ? WeatherBankKind::Thunderstorm : WeatherBankKind(upto(4)); b.center = spot(); b.driftPerTick = {num(-3, 3), Real{}, num(-3, 3)};
    b.radiusMeters = num(5, 10 * S); b.heightMeters = num(10, 200); b.strength = share(); b.startTick = std::uint64_t(upto(6)); b.durationTicks = one(2) ? 0 : std::uint32_t(10 + upto(40));
    b.rampTicks = std::uint32_t(upto(10)); b.cloudBaseMeters = b.heightMeters + num(100, 900); b.strikesPerMinute = num(0, 60); b.igniteChance = share(); b.enabled = !one(8);
    if (b.kind == WeatherBankKind::Thunderstorm) { b.heightMeters = num(1000, 9000); b.cloudBaseMeters = num(5, 60); b.strikesPerMinute = num(60, 600); b.radiusMeters = num(3, 2 * S); b.enabled = true; b.rampTicks = 1; b.strength = share(); }
    return b;
}
template<class T> static void chunk(Bytes& b, const char* id, T v) {
    Bytes c; Entity e{0, 0}; put(c, std::uint32_t(1), e); { Archive a(&c); a(v); }
    std::string name = id; put(b, name); put(b, std::uint32_t(c.size())); b.insert(b.end(), c.begin(), c.end());
}

static void feltOut(Bytes& want, NatureFieldSample& s) { put(want, s.tick, s.hasAtmosphere);
                    if (s.hasAtmosphere) { auto& v = s.environment; put(want, v.temperature, v.humidity, v.rain, v.snow, v.wetness, v.snowpack, v.ice, v.tractionMultiplier, v.runoffPotential, v.fireSuppression); }
                    put(want, s.pressureHpa, s.windVelocity, s.gravityAcceleration, s.storms.wind, s.storms.precipitationBoost, s.storms.pressureOffset, s.hasHazards, s.hazards.fuel, s.hazards.fire, s.hazards.waterDepth, s.hazards.quake); }
static std::size_t total, kinds[24], cases, ticks, refused, sizes[14];
static std::size_t mapped, nothing, broken;
#include "map.h"
#include "seen.h"
static bool run(std::uint64_t seed, bool talk) {
    g = seed * 1000003; hurts = 0; marks.clear();
    Seen seen; seen.falls = one(2); seen.pictures = !one(4); seen.mask = one(4) ? upto(16) : 15; lab::own = one(3) ? upto(256) : 0; lab::files = upto(256); lab::lost = one(6) ? 1 << upto(8) : 0; lab::last = 0;
    InstallOptions o;
    X0 = upto(9) - 6; Z0 = upto(9) - 6; W = 1 + upto(11); D = 1 + upto(9); S = 3 + upto(28);
    o.climate = {X0, Z0, W, D, S, next(), num(-15, 35), one(3) ? Real{} : share()};
    o.enableDisasters = !one(4);
    if (one(2)) o.disasters = {share(), share(), Real::fromRatio(upto(9), 50), share(), share(), Real::fromRatio(upto(9), 50), share(), Real::fromRatio(upto(3), 99)};
    o.floodMode = one(4) ? FloodMode::ExternalAuthority : FloodMode::LocalShallow;
    o.enableStorms = one(2); o.enableTornadoes = !one(3); o.scourCellMeters = 1 + upto(3); o.enableWeather = one(2);
    if (o.enableWeather) { o.weatherAir = weatherAirPreset(WeatherAirKind(upto(5))); o.weatherAir.naturalFog = one(2); if (one(3)) o.weatherAir.dropMillimetres = num(1, 4); }
    o.enableForces = !one(3); o.enableNatureContacts = !one(3); o.enableNatureStress = o.enableForces && o.enableNatureContacts && !one(5); o.enableFractureOutbox = o.enableNatureStress && !one(5);
    o.enableWindZones = !one(3); o.enableGravityFields = !one(3);
    if (one(3)) { o.streamingChunkCells = 4 + upto(3); for (int i = upto(4); i > 0; --i) { auto p = spot(); o.anchors.push_back({p, num(1, 5 * S)}); } }
    o.enableSnowpack = one(2); o.externalSnowIce = !o.enableSnowpack && one(4);
    if (one(2)) { o.snowpack.snowfallMmPerHour = std::uint32_t(upto(90000)); o.snowpack.meltMmPerHourPerC = std::uint32_t(upto(9000)); o.snowpack.compactMmPerHour = std::uint32_t(upto(90000)); o.snowpack.driftMmPerHour = std::uint32_t(upto(90000)); }
    // broken ones
    const int bad = one(12) ? 1 + upto(9) : 0;
    if (bad == 1) o.scourCellMeters = 65 * upto(2);
    if (bad == 2) o.streamingChunkCells = 1 + 2000 * upto(2);
    if (bad == 3) o.climate.width = 0;
    if (bad == 4) o.climate.baseHumidity = Real::fromInt(2);
    if (bad == 5) o.disasters.waterFlowFraction = Real::fromRatio(3, 2);
    if (bad == 6) { o.externalSnowIce = o.enableSnowpack = true; }
    if (bad == 7) { o.enableNatureStress = true; o.enableForces = false; }
    if (bad == 8) o.snowpack.windStartMps = 50;
    if (bad == 9) o.climate.originX = 2147483647;
    const int rate = 1 + upto(40);
    std::string map; bool there = true;
    const bool harsh = seen.falls && !one(4);
    if (harsh) o.enableForces = o.enableNatureContacts = o.enableNatureStress = o.enableFractureOutbox = o.enableWindZones = true;
    if (!harsh && one(2)) map = someMap(o);

    Bytes in, want; logTo = &want; lab::to = &want;
    put(in, !map.empty());
    if (!map.empty()) put(in, map);
    else {
    put(in, o.climate.originX, o.climate.originZ, o.climate.width, o.climate.height, o.climate.cellSizeMeters, o.climate.seed, o.climate.baseTemperature, o.climate.baseHumidity,
        o.enableDisasters);
    { auto d = o.disasters; put(in, d.fireSpreadRate, d.fireGrowthRate, d.fuelConsumptionRate, d.rainSuppressionRate, d.wetnessSuppressionRate, d.rainInflowRate, d.waterFlowFraction, d.evaporationRate); }
    put(in, o.floodMode == FloodMode::ExternalAuthority, o.enableStorms, o.enableTornadoes, o.scourCellMeters, o.enableWeather, o.weatherAir.kind, o.weatherAir.naturalFog);
    for (Real r : airNumbers(o.weatherAir)) put(in, r);
    put(in, o.enableForces, o.enableNatureContacts, o.enableNatureStress, o.enableFractureOutbox, o.enableWindZones, o.enableGravityFields, o.streamingChunkCells, std::int32_t(o.anchors.size()));
    for (auto a : o.anchors) put(in, a.position, a.radiusMeters);
    put(in, o.enableSnowpack);
    { auto c = o.snowpack; put(in, c.tickRate, c.snowfallMmPerHour, c.meltMmPerHourPerC, c.compactMmPerHour, c.driftMmPerHour, c.freshDensityPermille, c.packedDensityPermille, c.windStartMps, c.windFullMps); }
    put(in, o.externalSnowIce);
    }
    std::unique_ptr<Simulation> sim;
    std::string error;
    try {
        SimConfig cfg; cfg.tickRate = rate;
        sim = std::make_unique<Simulation>(cfg, std::make_unique<Host>(o, map, &there, seen.falls));
        sim->setup(Json::object(), Json::object());
    } catch (const std::exception& e) { error = e.what(); }
    put(in, std::int64_t(rate));
    if (!error.empty()) { ++refused; put(want, "error: " + error); }
    else if (!there) { ++nothing; std::string t = "nothing"; put(want, t); }
    else {
        auto& w = sim->world();
        if (!map.empty()) { o = *optionsFromMap(Json::parse(map)); ++mapped; const auto& c = o.climate; X0 = c.originX; Z0 = c.originZ; W = c.width; D = c.height; S = c.cellSizeMeters; }
        const auto ids = idsOf(o);
        save(*sim, ids, want, -1);
        const int extra = 30 + upto(40);
        std::vector<Entity> es;
        for (int i = 0; i < extra; ++i) es.push_back(w.create());
        const auto grid = w.resourceConst<State>()->cells;
        for (Entity e : grid) {
            w.tryGet<Cell>(e)->elevation = one(4) ? Real{} : num(-4, 12);
            if (one(3)) { ClimateZone z; z.temperatureOffset = num(-9, 9); z.humidityOffset = num(-1, 1); z.pressureOffset = num(-9, 9); z.prevailingWind = {num(-25, 25), num(-25, 25)};
                z.seasonTemperatureAmplitude = num(0, 20); z.seasonHumidityAmplitude = share(); z.yearTicks = std::uint32_t(1 + upto(100)); z.phaseTicks = std::uint32_t(upto(100)); w.add<ClimateZone>(e, z); }
            if (one(3)) { SurfaceMaterial m; m.simulation = {share(), share(), share(), share(), share(), share(), num(-3, 3)}; m.permeability = share(); m.tractionDry = num(0, 2); w.add<SurfaceMaterial>(e, m); }
            if (auto* h = w.tryGet<HazardCell>(e); h && one(2)) { h->fuel = share(); h->fire = share(); h->waterDepth = one(2) ? Real{} : num(0, 3); }
            if (!o.enableSnowpack && one(2)) { auto* s = w.tryGet<Surface>(e); s->wetness = share(); s->snowpack = num(0, 2); s->ice = share(); }
        }
        const auto who = [&] { return es[std::size_t(upto(int(es.size())))]; };
        const auto add = [&](int most, auto make) { for (int i = upto(most + 1); i > 0; --i) { const Entity e = most >= 20 ? es[std::size_t(upto(14))] : who(); using T = decltype(make()); T v = make(); if (!std::as_const(w).template tryGetConst<T>(e)) w.add<T>(e, v); } };
        add(3, [&] { WeatherFront f; f.center = {num(X0, X0 + W), num(Z0, Z0 + D)}; f.velocity = {num(-1, 1), num(-1, 1)}; f.radiusCells = num(1, 8); f.temperatureDelta = num(-20, 20); f.humidityDelta = num(-1, 1); f.pressureDelta = num(-9, 9); f.windDelta = {num(-9, 9), num(-9, 9)}; f.precipitationBoost = share(); return f; });
        if (o.enableWindZones) {
            add(3, [&] { WindZone z; z.center = spot(); z.radiusMeters = num(1, 6 * S); z.velocity = arrow(30); z.gustAmplitude = num(0, 9); z.seed = next(); z.startTick = std::uint64_t(upto(9)); z.durationTicks = one(2) ? 0 : std::uint32_t(upto(30)); z.gustPeriodTicks = std::uint32_t(1 + upto(9)); return z; });
            add(3, [&] { WindShelter z; z.center = spot(); z.radiusMeters = num(1, 6 * S); z.attenuation = share(); return z; });
        }
        if (o.enableGravityFields) {
            add(4, [&] { GravityField f; f.mode = GravityMode(upto(3)); f.center = spot(); f.radiusMeters = f.mode == GravityMode::Uniform && one(2) ? Real{} : num(1, 9 * S); f.acceleration = arrow(9); f.radialMagnitude = num(0, 30); f.priority = upto(5) - 2; f.overrideBaseline = one(3); f.enabled = !one(6); return f; });
            if (one(2)) w.setResource<GravitySettings>(GravitySettings{arrow(12), num(5, 40)});
        }
        if (o.enableStorms) add(2, [&] { return someStorm(false); });
        if (o.enableTornadoes) for (int i = 1 + upto(3); i > 0; --i) { auto s = someStorm(true); auto t = someTrack(); if (one(4)) (void)spawnTornado(w, s, t); else (void)spawnTornado(w, s, t, someNature()); }
        for (Entity e : es) if (w.alive(e) && !one(3)) w.add<Transform>(e, Transform{spot(), {}, {}});
        if (o.enableTornadoes) add(12, [&] { NatureCarriable c; c.massKg = num(1, 9); c.areaSqMeters = num(0, 2); c.dragCoefficient = num(0, 2); c.liftWindSpeed = num(1, 30); c.enabled = !one(8); return c; });
        if (o.enableForces) { add(20, [&] { ForceReceiver r; r.position = spot(); r.velocity = arrow(9); r.massKg = one(6) ? Real{} : num(1, 90); r.dragCoefficient = num(0, 2); r.areaSqMeters = num(0, 6); r.airDensity = num(0, 2); r.gravityScale = num(-1, 2); r.enabled = !one(9); return r; }); for (Entity e : es) if (!one(4)) w.add<ForceOutput>(e, ForceOutput{}); }
        if (o.enableNatureContacts) { for (Entity e : es) if (!one(4)) { auto* r = std::as_const(w).tryGetConst<ForceReceiver>(e); w.add<NatureProbeComponent>(e, NatureProbeComponent{r && !one(5) ? r->position : spot(), !one(9)}); } for (Entity e : es) if (!one(4)) w.add<NatureContactComponent>(e, NatureContactComponent{}); }
        if (o.enableNatureStress) { add(30, [&] { NatureStressReceiverComponent r; r.leverArmMeters = num(0, 5); r.forceLimitN = num(1, 500); r.bendingLimitNm = num(1, 900); r.fatigueRate = share(); r.fireDamageRate = share(); r.quakeDamageRate = share(); r.recoveryRate = share(); r.catastrophicLoadRatio = num(1, 5); if (harsh) { r.leverArmMeters = num(1, 5); r.forceLimitN = num(1, 9); r.bendingLimitNm = num(1, 20); r.fatigueRate = num(0, 1); } r.enabled = !one(9); return r; }); for (Entity e : es) if (!one(4)) w.add<NatureStressOutputComponent>(e, NatureStressOutputComponent{}); }
        if (o.enableFractureOutbox) for (Entity e : es) if (!one(4)) w.add<NatureFractureOutboxComponent>(e, NatureFractureOutboxComponent{});
        if (harsh) for (int i = 0; i < 14; ++i) { const Entity e = es[std::size_t(i)]; if (!w.alive(e)) continue;
            ForceReceiver r; r.position = spot(); r.massKg = num(1, 90); r.dragCoefficient = num(1, 2); r.areaSqMeters = num(3, 9); r.airDensity = num(1, 2); r.enabled = true;
            NatureStressReceiverComponent q; q.leverArmMeters = num(1, 5); q.forceLimitN = num(1, 9); q.bendingLimitNm = num(1, 20); q.fatigueRate = num(0, 1); q.catastrophicLoadRatio = num(1, 3); q.enabled = true;
            const auto set = [&](auto v) { using T = decltype(v); if (auto* x = w.tryGet<T>(e)) *x = v; else w.add<T>(e, v); };
            set(r); set(q); if (!w.tryGet<ForceOutput>(e)) w.add<ForceOutput>(e, ForceOutput{}); if (!w.tryGet<NatureStressOutputComponent>(e)) w.add<NatureStressOutputComponent>(e, NatureStressOutputComponent{});
            if (!w.tryGet<NatureFractureOutboxComponent>(e)) w.add<NatureFractureOutboxComponent>(e, NatureFractureOutboxComponent{}); set(NatureProbeComponent{r.position, true}); if (!w.tryGet<NatureContactComponent>(e)) w.add<NatureContactComponent>(e, NatureContactComponent{}); }
        if (o.enableDisasters) add(3, [&] { QuakeEvent q; q.centerX = X0 + upto(W); q.centerZ = Z0 + upto(D); q.radiusCells = num(0, 9); q.magnitude = num(0, 2); q.startTick = std::uint64_t(upto(10)); q.durationTicks = std::uint32_t(upto(20)); return q; });
        if (o.enableWeather) for (int i = upto(4); i > 0; --i) { const auto b = someBank(); if (validWeatherBank(b)) (void)addWeatherBank(w, b); }
        if (o.enableSnowpack) for (Entity e : grid) if (one(2)) { auto* s = w.tryGet<Surface>(e); auto* l = w.tryGet<SnowpackLayer>(e); s->snowpack = num(0, 1); l->depth = snowDepthFor(s->snowpack, std::uint32_t(200 + upto(300))); }
        // how many entities there are now beyond the grid and the anchors
        std::int32_t all = 0; { const Entity last = w.create(); all = std::int32_t(last.index); w.destroy(last); }
        put(in, all);
        const std::size_t fix = in.size(); (void)fix;
        put(in, std::int32_t(ids.list.size() + 0));
        for (const auto& id : ids.list) { const auto b = chunkOf(*sim, id); std::string name = id; put(in, name, std::uint32_t(b.size())); in.insert(in.end(), b.begin(), b.end()); }
        places(*sim, in);
        seenBegin(seen, w, in);
        const int many = 12 + upto(30);
        const std::size_t at_many = in.size(); put(in, std::int32_t(many));
        std::vector<Entity> bodies = es;
        for (int t = 0; t < many; ++t) {
            put(in, std::int64_t(sim->tick()));
            const int ops = t == 0 ? 40 : upto(9); std::int32_t made = 0; Bytes list;
            const auto start = [&](int k) { ++made; ++kinds[k]; put(list, std::uint8_t(k)); };
            const Entity e = bodies[std::size_t(upto(int(bodies.size())))];
            for (int k = 0; k < ops; ++k) {
                int what = 1 + upto(33);
                if (t == 0) what = k == 0 ? 21 : k < 26 ? 24 : what;
                else if ((what == 24 || what == 25 || what == 21) && !one(4)) what = 22;
                else if (what == 1 || what == 6 || what == 12) what = one(3) ? what : one(2) ? 26 : 30;
                if (what > 17) { made += seenOp(seen, *sim, es, what, list, want); logTo = lab::to = &want; continue; }
                if (what == 4 && seen.falls && !one(5)) continue;
                if (what == 1) { start(1); const std::int32_t x = X0 - 1 + upto(W + 2), z = Z0 - 1 + upto(D + 2); const Real s = share(); put(list, x, z, s); put(want, ignite(w, x, z, s)); }
                if (what == 2) { start(2); AuthoredIgnition i; i.center = spot(); i.radiusMeters = num(0, 3 * S); i.strength = share(); put(list, i.center, i.radiusMeters, i.strength); put(want, std::uint32_t(applyIgnition(w, i))); }
                if (what == 3 && o.externalSnowIce) { start(3); const std::int32_t x = X0 - 1 + upto(W + 2), z = Z0 - 1 + upto(D + 2); const Real s = num(-1, 12), i = num(-1, 2); put(list, x, z, s, i); put(want, writeSnowIce(w, x, z, s, i)); }
                if (what == 16 && o.externalSnowIce) { start(16); const Real s = num(-1, 12), i = num(-1, 2); put(list, s, i); writeSnowIce(w, s, i); }
                if (what == 4 && o.enableFractureOutbox) { start(4); const std::int32_t most = 1 + upto(9); put(list, most);
                    const auto s = dispatchNatureFractures(w, [&](const NatureFractureEvent& v) { auto c = v; put(want, c.entity, c.eventKey, c.climateTick, c.aerodynamicForceN, c.bendingMomentNm, c.accumulatedDamage); return std::int64_t(v.eventKey % 3) != 0 ? NatureFractureDisposition::DurablyCommitted : NatureFractureDisposition::Retry; }, std::size_t(most));
                    for (auto v : {s.pendingAtStart, s.visited, s.committed, s.retry, s.stale, s.pendingAtEnd}) put(want, std::uint32_t(v)); sizes[0] += s.committed; }
                if (what == 5 && o.enableFractureOutbox) { std::vector<std::pair<Entity, NatureFractureOutboxComponent>> done; w.eachExistingConst<NatureFractureOutboxComponent>([&](Entity x, const NatureFractureOutboxComponent& c) { if (c.delivery == NatureFractureDelivery::Acknowledged) done.push_back({x, c}); });
                    for (auto& [x, c] : done) { start(5); if (one(5)) c.climateTick++; bool fix = !one(4); put(list, x, c.eventKey, c.climateTick, fix); if (fix) if (auto* st = w.tryGet<NatureStressOutputComponent>(x)) *st = {}; const bool r = rearmNatureFractureAfterRepair(w, x, c.eventKey, c.climateTick); sizes[1] += r; put(want, r); } }
                if (what == 6 && one(3)) { start(6); Entity x = e; put(list, x); w.destroy(x); }
                if (what == 7) { start(7); const auto p = spot(); put(list, p); auto s = weatherAt(w, p); if (s.valid) put(want, s.rain, s.millimetresPerHour, s.snowShare, s.fallSpeed, s.fallMillimetres, s.fog, s.dust, s.thunder, s.extinctionPerKm, s.visibilityMeters, s.wind); }
                if (what == 8) { start(8); const auto p = spot(); put(list, p); NatureFieldSample s; sampleNatureField(w, p, s); feltOut(want, s); }
                if (what == 9) { start(9); Entity x = grid[std::size_t(upto(int(grid.size())))]; put(list, x); SnowSurfaceSample s; if (snowSurfaceAt(w, x, s)) { ++sizes[2]; put(want, s.waterEquivalent, s.depth, s.density, s.meltedSWE, s.climateTick, s.layerTick); } }
                if (what == 10 && o.enableWeather) { const auto b = someBank(); if (validWeatherBank(b)) { start(10); put(list, std::int32_t(1)); chunk(list, "physis.weather_bank", b); Entity x = addWeatherBank(w, b); put(want, x); } }
                if (what == 11 && o.enableTornadoes) { start(11); auto s = someStorm(true); auto tr = someTrack(); const bool nat = !one(3); auto n = someNature(); s.startTick += sim->tick();
                    put(list, std::int32_t(nat ? 3 : 2)); chunk(list, "physis.storm_event", s); chunk(list, "physis.tornado_track", tr); if (nat) chunk(list, "physis.tornado_nature", n);
                    Entity x = nat ? spawnTornado(w, s, tr, n) : spawnTornado(w, s, tr); put(want, x); }
                if (what == 17 && one(3)) { start(17); const FieldIndexSettings set{1 + upto(100), std::uint32_t(1 + upto(one(2) ? 9 : 4096)), std::uint32_t(1 + upto(one(2) ? 60 : 65536))}; std::int32_t n = 1 + upto(5);
                    put(list, set.tileSizeMeters, std::int64_t(set.maxTilesPerVolume), std::int64_t(set.maxTotalBucketReferences), n);
                    const FieldSpatialIndex index(w, set); const auto st = index.stats(); put(want, std::uint64_t(st.bucketReferences), std::uint32_t(st.globalReferences)); sizes[11] += st.bucketReferences;
                    for (; n > 0; --n) { const auto p = spot(); put(list, p); Vec3 v = index.windAt(p); put(want, std::uint32_t(index.candidateCount(p)), v); NatureFieldSample s; index.sample(p, s); feltOut(want, s); }
                    std::int32_t m = 1 + upto(3); put(list, m);
                    for (; m > 0; --m) { DiagnosticRequest r{X0 - 2 + upto(W + 2), Z0 - 2 + upto(D + 2), upto(W + 6), upto(D + 6), upto(4), DiagnosticLayer(upto(14))}; put(list, r.originX, r.originZ, r.width, r.height, r.stride, std::int32_t(r.layer));
                        for (int way = 0; way < 2; ++way) { DiagnosticRaster x; const bool ok = way ? sampleDiagnosticRasterIndexed(index, r, x) : sampleDiagnosticRaster(w, r, x); put(want, ok); if (!ok) continue;
                            put(want, x.width, x.height, x.tick); for (std::size_t q = 0; q < x.rawValues.size(); ++q) put(want, x.rawValues[q], x.valid[q]); put(want, x.minRaw, x.maxRaw, x.sampleCount); } } }
                if (what == 12) { start(12); put(want, std::uint64_t(activeCellCount(w))); }
                if (what == 13) { start(13); const auto p = spot(); put(list, p); Vec3 v = windAt(w, p); put(want, v); }
                if (what == 14 && o.enableTornadoes) { start(14); const auto p = spot(); put(list, p.x, p.z); put(want, groundScourAt(w, p.x, p.z)); }
            }
            put(in, made); in.insert(in.end(), list.begin(), list.end());
            marks.push_back({want.size(), "in tick " + std::to_string(t)});
            try { sim->step(); ++ticks; } catch (const std::exception& e) {
                const std::int32_t now = t + 1; std::memcpy(&in[at_many], &now, 4); want.clear(); marks.clear(); put(want, "error: " + std::string(e.what())); ++broken; break; }
            save(*sim, ids, want, t);
            if (seen.falls) ledgerOut(*sim, want, t);
        }
        if (auto* f = w.resourceConst<GroundScourField>()) sizes[3] += f->cells.size();
        if (auto* f = w.resourceConst<TornadoDebrisField>()) sizes[4] += f->pieces.size();
        if (auto* f = w.resourceConst<TornadoEmberField>()) { sizes[5] += f->embers.size(); sizes[6] += f->ignitions; }
        if (auto* f = w.resourceConst<LightningField>()) { sizes[7] += f->strikes.size(); for (auto& s : f->strikes) sizes[8] += s.ignited; }
        w.eachExistingConst<NatureCarriable>([&](Entity, const NatureCarriable& c) { sizes[9] += c.airborne; });
        sizes[10] += std::size_t(hurts);
    }
    ++cases;
    const Row data{in.data(), std::int64_t(in.size())};
#if NEMI_NUMERIC_FLOAT
    auto row = lab_nemi_fdg_lab_world_float(data);
#else
    auto row = lab_nemi_fdg_lab_world(data);
#endif
    struct { const char* data; std::int64_t len; } got{static_cast<const char*>(row.data), row.len};
    total += want.size();
    const std::size_t n = std::size_t(got.len);
    if (n == want.size() && !std::memcmp(got.data, want.data(), n)) return true;
    std::size_t i = 0; while (i < n && i < want.size() && got.data[i] == want[i]) ++i;
    std::string where = "?"; std::size_t base = 0;
    for (auto& m : marks) if (m.at <= i) { where = m.what; base = m.at; }
    std::printf("seed %llu differs at %zu (%zu into %s), sizes %zu %zu; storms %d tor %d snow %d ext %d chunk %d wild %d weather %d\n", (unsigned long long)seed, i, i - base, where.c_str(), n, want.size(), o.enableStorms, o.enableTornadoes, o.enableSnowpack, o.externalSnowIce, o.streamingChunkCells, o.enableDisasters, o.enableWeather);
    if (where.find("force_output") != std::string::npos) { const std::size_t r = base + 31 + (i - base - 31) / 137 * 137 + 8; for (int k = 0; k < 15; ++k) { double a, b; std::memcpy(&a, &want[r + 8 * k], 8); std::memcpy(&b, &got.data[r + 8 * k], 8); std::printf("  %d: %g %g\n", k, a, b); }
        std::int32_t e; std::memcpy(&e, &want[r - 8], 4); if (sim) sim->world().eachExistingConst<ForceReceiver>([&](Entity x, const ForceReceiver& f) { if (std::int32_t(x.index) == e) std::printf("  mass %g drag %g area %g air %g pull %g\n", f.massKg.toDouble(), f.dragCoefficient.toDouble(), f.areaSqMeters.toDouble(), f.airDensity.toDouble(), f.gravityScale.toDouble()); }); }
    if (where.find("seen") == 0) for (const Bytes* z : {&want}) { const std::size_t from = i > base + 48 ? i - 48 : base; std::printf("  old"); for (std::size_t q = from; q < std::min(want.size(), i + 24); ++q) std::printf("%s%02x", q == i ? " |" : "", std::uint8_t(want[q])); std::printf("\n  new"); for (std::size_t q = from; q < std::min(n, i + 24); ++q) std::printf("%s%02x", q == i ? " |" : "", std::uint8_t(got.data[q])); std::printf("\n"); }
    if (where.find("ops") == 0) for (std::size_t q = base; q + 8 <= std::min({n, want.size(), base + 64}); q += 8) { std::int64_t a, b; std::memcpy(&a, &want[q], 8); std::memcpy(&b, &got.data[q], 8); std::printf("  %lld|%lld", (long long)a, (long long)b); }
    if (!map.empty() && talk) std::printf("%s\n", map.c_str());
    if (!error.empty()) std::printf("  old: %s\n", error.c_str());
    if (n > 200) { std::string tail(got.data + n - 90, got.data + n); for (char& c : tail) if (c < 32) c = '.'; std::printf("  end: %s\n", tail.c_str()); }
    else { std::string tail(got.data, got.data + n); for (char& c : tail) if (c < 32) c = '.'; std::printf("  new: %s\n", tail.c_str()); }
    return false;
}
int main(int argc, char** argv) {
    lab_nemi_fdg_on_error([](void*, const char* t) { std::printf("FLEDGE %.600s\n", t); }, nullptr);
    const std::uint64_t from = std::strtoull(argv[1], nullptr, 10), many = std::strtoull(argv[2], nullptr, 10);
    int wrong = 0;
    for (std::uint64_t s = from; s < from + many; ++s) if (!run(s, many == 1) && ++wrong >= 6) break;
    std::printf("cases %zu refused %zu ticks %zu bytes %zu wrong %d\nops", cases, refused, ticks, total, wrong);
    for (int i = 1; i < 18; ++i) std::printf(" %zu", kinds[i]);
    std::printf(" maps %zu none %zu broken %zu tiles %zu", mapped, nothing, broken, sizes[11]); std::printf("\ntold %zu mended %zu snow %zu scars %zu debris %zu embers %zu lit %zu strokes %zu lit %zu flying %zu hurt %zu\n", sizes[0], sizes[1], sizes[2], sizes[3], sizes[4], sizes[5], sizes[6], sizes[7], sizes[8], sizes[9], sizes[10]);
    std::printf("\nseen"); for (int k = 18; k < 34; ++k) std::printf(" %d:%zu", k, seenKinds[k]); std::printf("\nflames %zu whirls %zu debris %zu embers %zu scars %zu bolts %zu funnels %zu hurricanes %zu walls %zu active %zu voices %zu effects %zu fell %zu repaired %zu bodies %zu recalls %zu\n", seenSizes[0], seenSizes[1], seenSizes[2], seenSizes[3], seenSizes[4], seenSizes[5], seenSizes[6], seenSizes[7], seenSizes[8], seenSizes[9], seenSizes[10], seenSizes[11], seenSizes[12], seenSizes[13], seenSizes[14], seenSizes[15]);
    return wrong != 0;
}
