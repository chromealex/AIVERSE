// What a map says about PHYSIS and edits of its fields (engine/fledge/climate_files.fdg, climate_edits.fdg) against the digests of the C++ code they came
// from: random maps, two of three with faults, and what is read, refused, in which words, and which keys were asked for.
#include "engine/physis/PhysisFieldRuntime.h"
#include <cstdio>
#include <cstring>
#include <map>
#include <random>
using namespace nemi;
using namespace nemi::physis;
static std::mt19937_64 rng;
static int64_t in(int64_t a, int64_t b) { return a + int64_t(rng() % uint64_t(b - a + 1)); }
static int wrong = 0; // of a thousand
static bool chance(int per_mille) { return in(0, 999) < per_mille; }
static bool bad() { return chance(wrong); }
struct Sum {
    uint64_t h = 1469598103934665603ull; long n = 0;
    void u(uint64_t v) { h = (h ^ v) * 1099511628211ull; h ^= h >> 29; ++n; }
    void r(Real v) { uint64_t b; Real w = v == Real{} ? Real{} : v; std::memcpy(&b, &w, 8); u(b); }
    void v(Vec3 p) { r(p.x); r(p.y); r(p.z); }
    void s(const std::string& t) { u(t.size()); for (unsigned char c : t) u(c); }
};
static std::string junk() {
    static const char* all[] = {"null", "true", "false", "\"x\"", "[]", "{}", "-1", "1.5", "1e3", "99999999999", "[1,2]", "[1,2,3]", "[1,\"a\",3]", "-0.5", "0", "[1,2,3,4]", "99999999999999999999999"};
    return all[in(0, 16)];
}
static std::string num(double a, double b) {
    if (bad()) return junk();
    char t[60]; const double v = a + (b - a) * double(in(0, 10000)) / 10000.0;
    std::snprintf(t, sizeof t, chance(300) ? "%.0f" : "%.4f", v); return t;
}
static std::string whole(int64_t a, int64_t b) { return bad() ? junk() : std::to_string(in(a, b)); }
static std::string flag() { return bad() ? junk() : chance(500) ? "true" : "false"; }
static std::string vec(double m) { if (bad()) return junk(); std::string s = "["; const int n = bad() ? int(in(1, 4)) : 3; for (int i = 0; i < n; ++i) s += (i ? "," : "") + num(-m, m); return s + "]"; }
static std::string point(double m) { if (bad()) return junk(); std::string s = "["; const int n = int(in(2, 3)); for (int i = 0; i < n; ++i) s += (i ? "," : "") + num(-m, m); return s + "]"; }
static std::string word(std::initializer_list<const char*> w) { if (bad()) return junk(); return "\"" + std::string(w.begin()[in(0, int64_t(w.size()) - 1)]) + "\""; }
static std::string name() { static const char* odd[] = {"", "a b", "ä", "x/y", "0123456789012345678901234567890123456789012345678901234567890123456789"}; if (bad()) return "\"" + std::string(odd[in(0, 4)]) + "\""; std::string s = "\""; for (int i = int(in(1, 3)); i > 0; --i) s += "abZ-_.09"[in(0, 7)]; s += std::to_string(in(0, 400)); return s + "\""; }
struct Obj {
    std::string s = "{"; bool any = false;
    void put(const char* k, const std::string& v) { s += (any ? ",\"" : "\"") + std::string(k) + "\":" + v; any = true; }
    void may(const char* k, const std::string& v) { if (chance(450)) put(k, v); }
    void must(const char* k, const std::string& v) { if (!bad()) put(k, v); }
    std::string end() { if (bad()) put("surprise", "1"); return s + "}"; }
};
template <class F> static std::string list(int most, F&& f) { if (bad()) return junk(); std::string s = "["; const int n = int(in(0, most)); for (int i = 0; i < n; ++i) s += (i ? "," : "") + (bad() ? junk() : f()); return s + "]"; }
static std::string wind() { Obj o; o.must("id", name()); o.must("center", vec(2e5)); o.may("radiusMeters", num(1, 1000)); o.must("velocity", vec(200)); o.may("gustAmplitude", num(0, 100)); o.may("seed", whole(0, 99999)); o.may("startTick", whole(0, 99999)); o.may("durationTicks", whole(0, 99)); o.may("gustPeriodTicks", whole(0, 9)); return o.end(); }
static std::string storm() { Obj o; o.must("id", name()); o.must("center", vec(2e5)); o.must("kind", word({"Hurricane", "Tornado", "MeasuredHurricane"})); o.may("eyeRadiusMeters", num(1, 300)); o.may("outerRadiusMeters", num(290, 90000)); o.may("heightMeters", num(1, 9000)); o.may("driftPerTick", vec(1000)); o.may("tangentialWind", num(0, 200)); o.may("radialInflow", num(0, 100)); o.may("updraft", num(0, 150)); o.may("precipitationBoost", num(0, 1)); o.may("pressureDrop", num(0, 150)); o.may("startTick", whole(0, 999)); o.may("durationTicks", whole(0, 999)); o.may("clockwise", flag()); o.may("enabled", flag()); return o.end(); }
static std::string gravity() { Obj o; o.must("id", name()); o.must("center", vec(2e5)); o.must("mode", word({"Uniform", "Attract", "Repel"})); o.may("radiusMeters", num(1, 300)); o.may("acceleration", vec(200)); o.may("radialMagnitude", num(0, 200)); o.may("priority", whole(0, 1000000)); o.may("overrideBaseline", flag()); o.may("enabled", flag()); return o.end(); }
static void time(Obj& o, const char* a, const char* b) { if (chance(300)) o.put(a, whole(0, 9999)); if (chance(bad() ? 900 : 0) || (o.s.find(a) == std::string::npos && chance(400))) o.put(b, num(0, 500)); }
static std::string tornado() {
    Obj o; o.must("id", name()); o.must("center", point(2e5)); o.may("coreRadiusMeters", num(1, 30)); o.may("outerRadiusMeters", num(29, 900)); o.may("heightMeters", num(1, 9000)); o.may("tangentialWind", num(0, 150)); o.may("updraft", num(0, 100)); o.may("radialInflow", num(0, 100)); o.may("precipitationBoost", num(0, 1)); o.may("pressureDrop", num(0, 150)); o.may("clockwise", flag()); o.may("enabled", flag());
    time(o, "startTick", "startSeconds"); time(o, "durationTicks", "durationSeconds"); time(o, "rampTicks", "rampSeconds");
    if (chance(800)) { Obj p; const std::string m = word({"drift", "wander", "waypoints"}); if (chance(950)) p.put("mode", m); p.may("speed", num(0, 100)); p.may("turnDegreesPerSecond", num(0, 720)); p.may("heading", num(0, 360)); p.may("seed", whole(0, 99999)); if (chance(400)) { std::string b = "[" + num(-900, 0); b += "," + num(-900, 0); b += "," + num(1, 900); b += "," + num(1, 900); p.put("bounds", b + "]"); } p.may("loop", flag()); if (m == "\"waypoints\"" || chance(200)) p.must("points", list(4, [] { return point(999); })); p.may("velocity", point(100)); o.put("path", bad() ? junk() : p.end()); }
    o.may("damagePerSecond", num(0, 100000)); o.may("damageRadiusMeters", num(0, 20000));
    if (chance(600)) { Obj f; f.may("suppression", num(0, 20)); f.may("fanning", num(0, 20)); f.may("whirl", flag()); for (const char* k : {"intake", "decay", "quench", "ignite", "embersPerSecond"}) f.may(k, num(0, 100)); f.may("halfHeat", num(1, 999)); f.may("igniteStrength", num(0, 1)); f.may("emberIgnite", num(0, 1)); f.may("maxEmbers", whole(0, 512)); time(f, "emberLifeTicks", "emberLifeSeconds"); f.may("heatDamagePerSecond", num(0, 1000)); o.put("fire", bad() ? junk() : f.end()); }
    if (chance(600)) { Obj d; d.may("max", whole(0, 512)); d.may("perSecond", num(0, 1000)); d.may("massKg", num(1, 1000)); d.may("areaSqMeters", num(1, 100)); time(d, "lifeTicks", "lifeSeconds"); o.put("debris", chance(300) ? flag() : bad() ? junk() : d.end()); }
    if (chance(600)) { Obj d; d.may("kind", word({"auto", "land", "water"})); d.may("waterThresholdMeters", num(1, 100)); for (const char* k : {"waterDecay", "recover", "spoutLandDecay"}) d.may(k, num(0, 100)); d.may("spoutStrength", num(0.1, 1)); o.put("surface", chance(300) ? word({"auto", "land", "water"}) : bad() ? junk() : d.end()); }
    if (chance(600)) { Obj d; d.may("rate", num(0, 10)); d.may("maxDepthMeters", num(1, 50)); d.may("deposit", num(0, 100)); d.may("capacityCubicMeters", num(0, 1e6)); o.put("erosion", chance(300) ? flag() : bad() ? junk() : d.end()); }
    return o.end();
}
static std::string bank() { Obj o; o.must("id", name()); o.must("kind", word({"Fog", "Dust", "Thunderstorm", "DustFront"})); o.must("center", point(2e5)); if (chance(850)) o.put("drift", point(100)); o.may("strength", num(0, 1)); if (chance(200)) o.put("radiusMeters", num(1, 90000)); if (chance(200)) o.put("heightMeters", num(1000, 30000)); time(o, "startTick", "startSeconds"); time(o, "durationTicks", "durationSeconds"); time(o, "rampTicks", "rampSeconds"); o.may("cloudBaseMeters", num(1, 5000)); o.may("strikesPerMinute", num(0, 600)); o.may("igniteChance", num(0, 1)); o.may("enabled", flag()); std::string s = o.end(); return s; }
static std::string weather() { Obj o; o.may("air", word({"water", "methane", "acid", "dust", "none"})); o.may("gravity", num(1, 300)); o.may("airDensity", num(1, 1000)); o.may("viscosity", num(1, 1000)); o.may("soundSpeed", num(10, 10000)); o.may("dropMillimetres", num(1, 20)); o.may("dropDensity", num(1, 20000)); o.may("dropSkin", num(1, 1000)); o.may("downpourMmPerHour", num(0, 1000)); o.may("rainFloorMeters", num(-1e6, 1e6)); o.may("dustWind", num(1, 200)); o.may("naturalFog", flag()); o.may("banks", list(4, bank)); return o.end(); }
static std::string map() {
    Obj m, p, g, c;
    g.must("originX", whole(-1000, 1000)); g.must("originZ", whole(-1000, 1000)); g.must("width", whole(1, 1024)); g.must("height", whole(1, 300)); g.must("cellSizeMeters", whole(1, 1000)); g.must("seed", whole(0, 99999));
    c.must("baseTemperature", num(-80, 80)); c.must("baseHumidity", num(0, 1));
    p.must("grid", bad() ? junk() : g.end()); p.must("climate", bad() ? junk() : c.end()); if (chance(100)) p.put("enabled", flag());
    for (const char* k : {"enableDisasters", "enableForces"}) p.may(k, flag());
    for (const char* k : {"enableStorms", "enableWindZones", "enableGravityFields"}) if (!bad()) p.put(k, bad() ? flag() : "true");
    if (chance(400)) { Obj s; s.must("topology", bad() ? junk() : "\"plane\""); s.may("snowfallMmPerHour", whole(0, 1000)); s.may("meltMmPerHourPerC", whole(0, 1000)); s.may("compactMmPerHour", whole(0, 1000)); s.may("driftMmPerHour", whole(0, 1000)); s.may("freshDensityPermille", whole(50, 600)); s.may("packedDensityPermille", whole(500, 900)); s.may("windStartMps", whole(0, 25)); s.may("windFullMps", whole(20, 100)); p.put("snowpack", bad() ? junk() : s.end()); }
    p.may("windZones", list(4, wind)); p.may("storms", list(4, storm)); p.may("gravityFields", list(4, gravity)); p.may("tornadoes", list(3, tornado)); p.may("weather", bad() ? junk() : weather());
    p.may("ignitions", list(4, [] { Obj o; o.must("center", point(999)); o.may("radiusMeters", num(0, 999)); o.may("strength", num(0.1, 1)); time(o, "startTick", "startSeconds"); return o.end(); }));
    if (chance(300)) { Obj d; for (const char* k : {"fireSpreadRate", "fireGrowthRate", "fuelConsumptionRate", "rainSuppressionRate", "wetnessSuppressionRate"}) d.may(k, num(0, 1)); p.put("disasterConfig", bad() ? junk() : d.end()); }
    p.may("scourCellMeters", whole(1, 64));
    if (chance(500)) { p.put("streaming", bad() ? junk() : "{\"chunkCells\":" + whole(4, 1024) + "}"); p.may("anchors", list(4, [] { Obj a; a.must("x", num(-1e6, 1e6)); a.must("z", num(-1e6, 1e6)); a.must("radiusMeters", num(1, 9e5)); return a.end(); })); }
    p.may("workerThreads", whole(0, 16)); p.may("snowIce", word({"physis", "external"})); p.may("floodMode", word({"LocalShallow", "ExternalAuthority"}));
    if (!chance(20)) m.put("physis", bad() ? junk() : p.end());
    if (bad()) m.put("world", "{\"bodies\":[1]}");
    return m.end();
}
static void put(Sum& s, const WindZone& v) { s.v(v.center); s.r(v.radiusMeters); s.v(v.velocity); s.r(v.gustAmplitude); s.u(v.seed); s.u(v.startTick); s.u(v.durationTicks); s.u(v.gustPeriodTicks); }
static void put(Sum& s, const StormEvent& v) { s.v(v.center); s.v(v.driftPerTick); for (Real r : {v.eyeRadiusMeters, v.outerRadiusMeters, v.heightMeters, v.tangentialWind, v.radialInflow, v.updraft, v.precipitationBoost, v.pressureDrop}) s.r(r); s.u(v.startTick); s.u(v.durationTicks); s.u(uint64_t(v.kind) * 4 + v.clockwise * 2 + v.enabled); }
static void put(Sum& s, const GravityField& v) { s.u(uint64_t(v.mode)); s.v(v.center); s.r(v.radiusMeters); s.v(v.acceleration); s.r(v.radialMagnitude); s.u(uint64_t(v.priority)); s.u(v.overrideBaseline * 2 + v.enabled); }
static void put(Sum& s, const TornadoTrack& t) { for (Real r : {t.speedPerTick, t.heading, t.turnPerTick, t.baseTangential, t.baseInflow, t.baseUpdraft, t.intensity, t.damagePerTick, t.damageRadiusMeters, t.fireSuppression, t.fireFanning, t.debrisPerTick, t.debrisAccumulator, t.debrisMassKg, t.debrisAreaSqMeters}) s.r(r); s.v(t.boundsMin); s.v(t.boundsMax); s.v(t.lastMove); s.u(t.rng); s.u(t.nextWaypoint); s.u(t.rampTicks); s.u(t.maxDebris); s.u(t.debrisLifeTicks); s.u(uint64_t(t.mode) * 2 + t.loop); s.u(t.waypoints.size()); for (auto& w : t.waypoints) s.v(w); }
static void put(Sum& s, const TornadoNature& n) { for (Real r : {n.vigor, n.waterThresholdMeters, n.waterDecayPerTick, n.recoverPerTick, n.spoutStrength, n.spoutLandDecayPerTick, n.spray, n.heat, n.fireness, n.absorbed, n.intakePerTick, n.heatDecayPerTick, n.quenchPerTick, n.halfHeat, n.ignitePerTick, n.igniteStrength, n.emberPerTick, n.emberAccumulator, n.emberIgnite, n.heatDamagePerTick, n.scourPerTick, n.maxScourMeters, n.depositPerTick, n.soilCapacity, n.soil}) s.r(r); s.u(n.rng); s.u(n.surfaceTicks); s.u(n.maxEmbers); s.u(n.emberLifeTicks); s.u(uint64_t(n.kind) * 32 + n.classified * 16 + n.waterspout * 8 + n.overWater * 4 + n.dissipated * 2 + n.fire); }
static void put(Sum& s, const WeatherAir& a) { s.u(uint64_t(a.kind) * 2 + a.naturalFog); for (Real r : {a.gravity, a.density, a.viscosity, a.soundSpeed, a.dropMillimetres, a.dropDensity, a.dropSkin, a.downpourMmPerHour, a.rainFloorMeters, a.dustWind, a.dropSpeed, a.flakeSpeed}) s.r(r); }
static void put(Sum& s, const WeatherBank& b) { s.u(uint64_t(b.kind) * 2 + b.enabled); s.v(b.center); s.v(b.driftPerTick); for (Real r : {b.radiusMeters, b.heightMeters, b.strength, b.cloudBaseMeters, b.strikesPerMinute, b.igniteChance}) s.r(r); s.u(b.startTick); s.u(b.durationTicks); s.u(b.rampTicks); }
template <class F> static std::string guarded(Sum& s, F&& f) {
    try { f(); return ""; }
    catch (const std::out_of_range& e) { s.s(e.what()); s.u(2); return e.what(); }
    catch (const std::invalid_argument& e) { s.s(e.what()); s.u(1); return e.what(); }
    catch (const JsonError& e) { s.s(e.what()); s.u(3); return e.what(); }
}
namespace edits {
static Real num(int64_t a, int64_t b, int edge = 60) { const int64_t e = in(0, edge); return e == 0 ? Real::fromInt(a) : e == 1 ? Real::fromInt(b) : e == 2 ? Real::fromInt(b) + Real::fromRatio(1, 1000) : e == 3 ? Real::fromInt(a) - Real::fromRatio(1, 1000) : Real::fromRatio(in(a * 64, b * 64), 64); }
static Vec3 vec(int64_t m) { const Real x = num(-m, m, 200), y = num(-m, m, 200), z = num(-m, m, 200); return {x, y, z}; }
static uint32_t ticks() { return in(0, 60) ? uint32_t(in(0, 2147483647)) : uint32_t(rng()); }
static std::string name() { std::string s; const int n = in(0, 60) ? int(in(1, 3)) : int(in(0, 70)); for (int i = 0; i < n; ++i) s += "abcZ-_.09"[in(0, 8)]; if (in(0, 60) == 0) s += char(rng()); return s; }
static AuthoredField field() {
    AuthoredField f; f.id = name(); f.kind = AuthoredFieldKind(in(0, 2));
    const int data = in(0, 60) ? int(f.kind) : int(in(0, 2));
    if (data == 0) { WindZone v; v.center = vec(1000000); v.radiusMeters = num(1, 100000); v.velocity = vec(200); v.gustAmplitude = num(0, 100); v.seed = in(0, 40) ? ticks() : rng(); v.startTick = in(0, 40) ? ticks() : rng(); v.durationTicks = ticks(); v.gustPeriodTicks = ticks(); f.data = v; }
    if (data == 1) { StormEvent v; v.center = vec(1000000); v.driftPerTick = vec(1000); v.eyeRadiusMeters = num(1, 1000); v.outerRadiusMeters = num(900, 100000); v.heightMeters = num(1, 100000); v.tangentialWind = num(0, 200); v.radialInflow = num(0, 100); v.updraft = num(0, 150); v.precipitationBoost = num(0, 1); v.pressureDrop = num(0, 150); v.startTick = in(0, 40) ? ticks() : rng(); v.durationTicks = ticks(); v.kind = StormKind(in(0, 40) ? in(0, 2) : in(0, 255)); f.data = v; }
    if (data == 2) { GravityField v; v.mode = GravityMode(in(0, 40) ? in(0, 2) : in(0, 255)); v.center = vec(1000000); v.radiusMeters = num(v.mode == GravityMode::Uniform ? 0 : 1, 100000); v.acceleration = vec(200); v.radialMagnitude = num(0, 200); v.priority = int(in(0, 40) ? in(0, 1000000) : in(-5, 1000005)); f.data = v; }
    return f;
}
}
static uint64_t one_map(int c) {
    wrong = c % 3 == 0 ? 0 : c % 3 == 1 ? 2 : 12;
    const std::string text = map();
    const Json doc = Json::parse(text);
    const uint32_t rate = uint32_t(in(0, 120));
    Sum all; std::string said;
    JsonAccessLog log; if (c % 5 == 0) Json::setAccessLog(&log);
    InstallOptions o;
    said += guarded(all, [&] {
        const auto got = optionsFromMap(doc); all.u(got.has_value()); if (!got) return; o = *got;
        const auto& k = o.climate; for (int64_t v : {int64_t(k.originX), int64_t(k.originZ), int64_t(k.width), int64_t(k.height), int64_t(k.cellSizeMeters), int64_t(k.seed)}) all.u(uint64_t(v)); all.r(k.baseTemperature); all.r(k.baseHumidity);
        for (bool b : {o.enableDisasters, o.enableStorms, o.enableTornadoes, o.enableWeather, o.enableForces, o.enableWindZones, o.enableGravityFields, o.enableSnowpack, o.externalSnowIce}) all.u(b);
        const auto& s = o.snowpack; for (uint32_t v : {s.tickRate, s.snowfallMmPerHour, s.meltMmPerHourPerC, s.compactMmPerHour, s.driftMmPerHour, s.freshDensityPermille, s.packedDensityPermille, s.windStartMps, s.windFullMps}) all.u(v);
        const auto& d = o.disasters; for (Real r : {d.fireSpreadRate, d.fireGrowthRate, d.fuelConsumptionRate, d.rainSuppressionRate, d.wetnessSuppressionRate, d.rainInflowRate, d.waterFlowFraction, d.evaporationRate}) all.r(r);
        put(all, o.weatherAir); all.u(uint64_t(o.scourCellMeters)); all.u(uint64_t(o.streamingChunkCells)); all.u(o.workerThreads); all.u(uint64_t(o.floodMode)); all.u(o.anchors.size()); for (auto& x : o.anchors) { all.v(x.position); all.r(x.radiusMeters); }
    });
    const Json& p = doc["physis"];
    said += "|" + guarded(all, [&] { const auto l = parseFieldAssets(p, o); all.u(l.size()); for (auto& x : l) { all.s(x.id); all.u(uint64_t(x.kind)); std::visit([&](const auto& v) { put(all, v); }, x.data); } });
    said += "|" + guarded(all, [&] { const auto l = parseTornadoes(p, rate); all.u(l.size()); for (auto& x : l) { all.s(x.id); put(all, x.storm); put(all, x.track); put(all, x.nature); } });
    said += "|" + guarded(all, [&] { const auto l = parseWeather(p, rate); all.u(l.has_value()); if (!l) return; put(all, l->air); all.u(l->banks.size()); for (auto& x : l->banks) { all.s(x.first); put(all, x.second); } });
    said += "|" + guarded(all, [&] { const auto l = parseIgnitions(p, rate); all.u(l.size()); for (auto& x : l) { all.v(x.center); all.r(x.radiusMeters); all.r(x.strength); all.u(x.tick); } });
    Json::setAccessLog(nullptr);
    { std::vector<std::string> keys; for (auto& [obj, key] : log.keys) keys.push_back(key); std::sort(keys.begin(), keys.end()); keys.erase(std::unique(keys.begin(), keys.end()), keys.end()); if (said == "||||") for (auto& k : keys) all.s(k); }
    return all.h;
}
static uint64_t one_edit() {
    using namespace edits;
    std::string out;
    for (int i = 0; i < 40; ++i) { const bool ok = validRuntimeField(field()); out += ok ? '1' : '0'; }
    std::vector<FieldRevision> a, b;
    const auto set = [&](std::vector<FieldRevision>& to) { for (int i = int(in(0, 9)); i > 0; --i) { FieldRevision r; r.id = std::string(1, "abcdefgh\xf0\x90"[in(0, 9)]); r.id += in(0, 3) ? "" : "x"; r.id += in(0, 1) ? "" : "\x01"; r.kind = AuthoredFieldKind(in(0, 2) ? 0 : 1); r.canonicalJson = std::string("\0\xff", 2) + char(in(0, 2)); bool dup = false; for (auto& x : to) dup |= x.id == r.id; if (!dup || in(0, 40) == 0) to.push_back(r); } };
    set(a); set(b);
    try { for (const auto& x : planFieldChanges(a, b)) { out += " " + std::to_string(int(x.operation)) + std::to_string(int(x.kind)); for (unsigned char h : x.id) out += "," + std::to_string(int(h)); } }
    catch (const std::invalid_argument& e) { out += e.what(); }
    Sum all; all.s(out);
    return all.h;
}
int main(int argc, char**) {
    const bool print = argc > 1;
    int faults = 0;
    std::map<std::string, uint64_t> sums;
    rng.seed(20261229);
    for (int c = 0; c < 500; ++c) sums["maps"] = sums["maps"] * 1099511628211ull ^ one_map(c);
    for (int c = 0; c < 500; ++c) sums["edits"] = sums["edits"] * 1099511628211ull ^ one_edit();
    const auto check = [&](const char* name, uint64_t fixed, [[maybe_unused]] uint64_t floats) {
#if NEMI_NUMERIC_FLOAT
        const uint64_t was = floats;
#else
        const uint64_t was = fixed;
#endif
        const uint64_t is = sums[name];
        if (print) std::printf("%s %016llx\n", name, (unsigned long long)is);
        else if (is != was) { std::printf("climate_files: %s is %016llx\n", name, (unsigned long long)is); ++faults; }
    };
    check("maps", 0x2a510fbf58941e58, 0x18bc1fad28bc887e);
    check("edits", 0x5911c79fe35bfda8, 0x5911c79fe35bfda8);
    if (!print && !faults) std::printf("climate_files ok\n");
    return faults ? 1 : 0;
}
