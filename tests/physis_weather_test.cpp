// PHYSIS weather and lightning: numbers against measurements, banks, strokes,
// thunder, map install, saves, both numeric modes.
#include "engine/physis/PhysisProjectConfig.h"
#include "engine/physis/PhysisAutoInstall.h"
#include <memory>
#include <cmath>
#include <cstdio>
#include <set>
#include <string>
using namespace aiverse;
using namespace aiverse::physis;

namespace {
int failures = 0;
#define CHECK(v) do { if (!(v)) { std::printf("PHYSIS WEATHER FAIL %s:%d %s\n", __FILE__, __LINE__, #v); ++failures; } } while (0)

double d(Real v) { return double(q16(v)) / double(kQ16One); }
bool near(Real v, double want, double part) {
    const bool ok = std::fabs(d(v) - want) <= std::fabs(want) * part;
    if (!ok) std::printf("  got %.5f, wanted %.5f\n", d(v), want);
    return ok;
}
Settings grid(int cells = 8, int side = 500) {
    Settings s; s.width = s.height = cells; s.cellSizeMeters = side; s.seed = 11;
    s.baseTemperature = 18_fx; s.baseHumidity = Real::fromRatio(45, 100);
    return s;
}

void powers() {
    for (double x : {.02, .1, .5, 1., 1.7, 3., 40., 866., 3900.})
        for (double p : {-.62, .25, .63, .687, 2.2}) {
            const double want = std::pow(x, p);
            if (want < .02 || want > 1e6) continue;
            CHECK(near(weather_detail::power(realFromDouble(x), realFromDouble(p)), want, .004));
        }
}

void fallingThings() {
    // Gunn and Kinzer (1949): a 2 mm drop falls at 6.49 m/s, 1 mm at 4.03, 5 mm at 9.09.
    WeatherAir a = weatherAirPreset(WeatherAirKind::Water);
    CHECK(near(a.dropSpeed, 6.49, .08));
    a.dropMillimetres = 1_fx; CHECK(near(prepareWeatherAir(a).dropSpeed, 4.03, .08));
    a.dropMillimetres = 5_fx; CHECK(near(prepareWeatherAir(a).dropSpeed, 9.09, .15));
    CHECK(near(a.flakeSpeed, 1.1, .02));
    // Lorenz (1993): the largest drops of Titan, 9.5 mm, float down at about 1.6 m/s.
    WeatherAir titan = weatherAirPreset(WeatherAirKind::Methane);
    CHECK(titan.dropSpeed > 1_fx);
    titan.dropMillimetres = Real::fromRatio(95, 10); CHECK(near(prepareWeatherAir(titan).dropSpeed, 1.6, .15));
    CHECK(weatherAirPreset(WeatherAirKind::Acid).dropSpeed > Real{});
    const WeatherAir earth = weatherAirPreset(WeatherAirKind::Water);
    CHECK(near(precipitationRate(earth, 1_fx), 40, .01));
    CHECK(near(precipitationRate(earth, Real::fromRatio(1, 2)), 40 * std::pow(.5, 2.2), .02));
    CHECK(precipitationRate(earth, Real{}) == Real{});
    CHECK(near(rainExtinctionPerKm(25_fx), .365 * std::pow(25, .63), .01));
    CHECK(snowExtinctionPerKm(4_fx) > rainExtinctionPerKm(4_fx) * 9);
    WeatherAir bad; bad.gravity = Real{};
    bool thrown = false; try { (void)prepareWeatherAir(bad); } catch (const std::invalid_argument&) { thrown = true; }
    CHECK(thrown);
}

void pointSamples() {
    World w; initialize(w, grid());
    const Vec3 p{1100_fx, 2_fx, 1100_fx};
    CHECK(!weatherAt(w, p).valid);                                  // no air resource: nothing runs
    w.setResource<WeatherAir>(weatherAirPreset(WeatherAirKind::Water));
    CHECK(!weatherAt(w, {-9000_fx, 0_fx, 0_fx}).valid);              // outside the grid
    const Entity cell = cellAtPosition(w, p);
    auto& air = *w.tryGet<Atmosphere>(cell);
    air.wind = {}; air.humidity = Real::fromRatio(1, 2);
    WeatherSample s = weatherAt(w, p);
    CHECK(s.valid && s.rain == Real{} && s.fog == Real{} && s.dust == Real{} && near(s.visibilityMeters, 97800, .02));
    air.rain = Real::fromRatio(1, 2);
    s = weatherAt(w, p);
    CHECK(s.snowShare == Real{} && s.fallSpeed == w.resourceConst<WeatherAir>()->dropSpeed);
    CHECK(s.visibilityMeters < 6000_fx && s.visibilityMeters > 1000_fx);
    air.rain = Real{}; air.snow = Real::fromRatio(1, 2); air.temperature = -5_fx;
    const WeatherSample snow = weatherAt(w, p);
    CHECK(snow.snowShare == 1_fx && near(snow.fallSpeed, 1.1, .02) && snow.visibilityMeters * 4 < s.visibilityMeters);
    // Fog in moist calm air, gone in the wind.
    air = Atmosphere{}; air.humidity = Real::fromRatio(74, 100); air.temperature = 8_fx; air.wind = {};
    s = weatherAt(w, p);
    CHECK(s.fog > Real::fromRatio(9, 10) && near(s.visibilityMeters, 150, .1));
    air.wind = {9_fx, Real{}};
    CHECK(weatherAt(w, p).fog == Real{});
    // Dry ground under a strong wind.
    air.humidity = Real::fromRatio(1, 10); air.wind = {25_fx, Real{}};
    CHECK(weatherAt(w, p).dust > Real::fromRatio(1, 2));
    w.tryGet<Surface>(cell)->wetness = 1_fx;
    CHECK(weatherAt(w, p).dust == Real{});
    // Mars: nothing falls, whatever the cell says. Venus: only above thirty kilometres.
    air = Atmosphere{}; air.rain = 1_fx; air.wind = {};
    w.setResource<WeatherAir>(weatherAirPreset(WeatherAirKind::Dust));
    CHECK(weatherAt(w, p).rain == Real{});
    w.setResource<WeatherAir>(weatherAirPreset(WeatherAirKind::Acid));
    CHECK(weatherAt(w, p).rain == Real{} && weatherAt(w, {p.x, 40000_fx, p.z}).rain == 1_fx);
    w.setResource<WeatherAir>(weatherAirPreset(WeatherAirKind::Methane));
    air.temperature = -80_fx;
    CHECK(weatherAt(w, p).snowShare == Real{});
    w.setResource<WeatherAir>(weatherAirPreset(WeatherAirKind::None));
    CHECK(!weatherAt(w, p).valid);
}

void banks() {
    World w; initialize(w, grid());
    w.setResource<WeatherAir>(weatherAirPreset(WeatherAirKind::Water));
    WeatherBank fog;
    fog.center = {1000_fx, 0_fx, 1000_fx}; fog.radiusMeters = 600_fx; fog.heightMeters = 80_fx;
    fog.rampTicks = 10; fog.durationTicks = 100; fog.driftPerTick = {2_fx, 0_fx, 0_fx};
    CHECK(weatherBankLife(fog, 0) == Real{} && weatherBankLife(fog, 5) == Real::fromRatio(1, 2));
    CHECK(weatherBankLife(fog, 50) == 1_fx && weatherBankLife(fog, 95) == Real::fromRatio(1, 2) && weatherBankLife(fog, 100) == Real{});
    CHECK(weatherBankAt(fog, {1000_fx, 2_fx, 1000_fx}, 50) == 1_fx);
    CHECK(weatherBankAt(fog, {1000_fx, 90_fx, 1000_fx}, 50) == Real{});     // over the fog
    CHECK(weatherBankAt(fog, {1700_fx, 2_fx, 1000_fx}, 50) == Real{});      // beside it
    const Entity e = addWeatherBank(w, fog);
    for (int i = 0; i < 50; ++i) advanceEnvironmentWithWeather(w);
    CHECK(w.tryGetConst<WeatherBank>(e)->center.x == 1100_fx);
    for (const Entity c : w.resourceConst<State>()->cells) w.tryGet<Atmosphere>(c)->wind = {};
    CHECK(weatherAt(w, {1100_fx, 2_fx, 1000_fx}).visibilityMeters < 160_fx);
    CHECK(weatherAt(w, {1100_fx, 100_fx, 1000_fx}).fog == Real{});
    // A thunderstorm rains into the climate and wets the ground under it alone.
    World t; initialize(t, grid());
    t.setResource<WeatherAir>(weatherAirPreset(WeatherAirKind::Water));
    WeatherBank storm;
    storm.kind = WeatherBankKind::Thunderstorm; storm.center = {1000_fx, 0_fx, 1000_fx};
    storm.radiusMeters = 1200_fx; storm.heightMeters = 9000_fx; storm.rampTicks = 0;
    (void)addWeatherBank(t, storm);
    for (int i = 0; i < 40; ++i) advanceEnvironmentWithWeather(t);
    CHECK(weatherAt(t, storm.center).rain > Real::fromRatio(3, 4) && weatherAt(t, storm.center).thunder == 1_fx);
    CHECK(weatherAt(t, {3700_fx, 0_fx, 3700_fx}).rain == Real{});
    storm.cloudBaseMeters = storm.heightMeters;
    bool thrown = false; try { (void)addWeatherBank(t, storm); } catch (const std::invalid_argument&) { thrown = true; }
    CHECK(thrown);
}

void dustFront() {
    WeatherBank b; b.kind = WeatherBankKind::DustFront; b.center = {1000_fx, 0_fx, 1000_fx}; b.radiusMeters = 2000_fx; b.heightMeters = 400_fx;
    b.driftPerTick = {0_fx, 0_fx, 1_fx}; b.rampTicks = 20; b.strength = Real::fromRatio(8, 10); b.durationTicks = 400;
    CHECK(validWeatherBank(b));
    { WeatherBank x = b; x.driftPerTick = {}; CHECK(!validWeatherBank(x)); x = b; x.heightMeters = 600_fx; CHECK(!validWeatherBank(x)); }
    // Where its foot is on the line of its way.
    const auto foot = [&](const WeatherBank& f, Real x) { Real z = f.center.z; while (dustFrontInside(f, {x, 0_fx, z}) > 0_fx) z += 5_fx; return z; };
    const Real edge = foot(b, 1000_fx);
    CHECK(edge > 1700_fx && edge < 2400_fx);                                      // half its depth from the middle, give and take its lobes
    CHECK(dustFrontAt(b, {1000_fx, 2_fx, edge + 20_fx}, 100) == Real{});          // clear right before it
    CHECK(dustFrontAt(b, {1000_fx, 2_fx, edge - 300_fx}, 100) == b.strength);     // thick behind it
    CHECK(dustFrontAt(b, {1000_fx, 300_fx, edge - 40_fx}, 100) < dustFrontAt(b, {1000_fx, 2_fx, edge - 40_fx}, 100));   // it leans back
    CHECK(dustFrontAt(b, {1000_fx, 450_fx, 1000_fx}, 100) == Real{} && dustFrontAt(b, {9000_fx, 2_fx, 1000_fx}, 100) == Real{});
    CHECK(dustFrontAt(b, {1000_fx, 2_fx, 1000_fx}, 0) == Real{} && dustFrontHeight(b, 10) == 200_fx);                 // it rises
    Real least = 1000000_fx, most{};
    for (int x = 0; x <= 2000; x += 50) { const Real z = foot(b, Real::fromInt(x)); least = fxMin(least, z); most = fxMax(most, z); }
    CHECK(most - least > 60_fx);                                                  // not a straight line
    // Turned by a quarter it is the same front.
    WeatherBank east = b; east.driftPerTick = {1_fx, 0_fx, 0_fx};
    CHECK(near(dustFrontInside(east, {1900_fx, 0_fx, 700_fx}), dustFrontInside(b, {1300_fx, 0_fx, 1900_fx}).toDouble(), .02));
    // As large as they come: nothing overflows, the middle is deep inside.
    WeatherBank huge = b; huge.radiusMeters = 1000000_fx; huge.heightMeters = 8000_fx; huge.center = {-3000000_fx, 0_fx, 3000000_fx};
    CHECK(dustFrontAt(huge, huge.center, 100) == huge.strength && dustFrontInside(huge, huge.center) > 100000_fx);
    CHECK(dustFrontAt(huge, {9000000_fx, 0_fx, -9000000_fx}, 100) == Real{});
    // It comes over a point of the world, and what one sees there drops from kilometres to half of one.
    World w; initialize(w, grid());
    w.setResource<WeatherAir>(weatherAirPreset(WeatherAirKind::Dust));
    b.center = {1500_fx, 0_fx, 300_fx}; b.startTick = 0; b.driftPerTick = {0_fx, 0_fx, 5_fx};
    (void)addWeatherBank(w, b);
    const Vec3 eye{1500_fx, 2_fx, 1900_fx};
    for (int i = 0; i < 30; ++i) advanceEnvironmentWithWeather(w);
    const Real before = weatherAt(w, eye).visibilityMeters;
    for (int i = 0; i < 200; ++i) advanceEnvironmentWithWeather(w);
    const auto after = weatherAt(w, eye);
    CHECK(before > 5000_fx && after.dust >= Real::fromRatio(79, 100) && after.visibilityMeters < 600_fx);
}

void lightning() {
    World w; initialize(w, grid());
    initializeDisasters(w);
    w.setResource<WeatherAir>(weatherAirPreset(WeatherAirKind::Water));
    w.setResource<LightningField>(LightningField{});
    // One cell is a mountain: strokes to the ground should find it more often than its share.
    const Entity peak = cellAtPosition(w, {1750_fx, 0_fx, 1750_fx});
    w.tryGet<Cell>(peak)->elevation = 400_fx;
    WeatherBank b;
    b.kind = WeatherBankKind::Thunderstorm; b.center = {1750_fx, 0_fx, 1750_fx};
    b.radiusMeters = 1500_fx; b.heightMeters = 9000_fx; b.rampTicks = 0; b.strikesPerMinute = 60_fx; b.igniteChance = 1_fx;
    (void)addWeatherBank(w, b);
    int count = 0, kinds[3] = {}, onPeak = 0; std::uint32_t last = 0;
    for (int i = 0; i < 12000; ++i) {
        ++w.resource<State>()->tick;                                // the climate itself is not the subject
        count += int(advanceLightning(w, 20));
        for (const auto& s : w.resourceConst<LightningField>()->strikes) {
            if (s.id <= last) continue;
            last = s.id; ++kinds[int(s.kind)];
            CHECK(s.from.y >= 900_fx && s.from.y <= 9000_fx && s.flashes >= 1 && s.flashes <= 5);
            CHECK(s.power >= Real::fromRatio(1, 2) && s.power <= 2_fx);
            if (s.kind == LightningKind::Ground) { CHECK(s.to.y == 0_fx || s.to.y == 400_fx); onPeak += s.to.y == 400_fx; }
            else CHECK(s.to.y >= 900_fx && s.to.y <= 9000_fx);
        }
    }
    CHECK(count > 520 && count < 680);                               // 60 a minute for ten minutes
    CHECK(kinds[0] > count / 6 && kinds[0] < count / 3 && kinds[1] > count * 2 / 5 && kinds[2] > count / 6);
    CHECK(onPeak * 20 > kinds[0]);
    CHECK(w.resourceConst<LightningField>()->strikes.size() <= kMaxLightningStrikes);
    int burning = 0;
    for (const Entity c : w.resourceConst<State>()->cells) burning += w.tryGetConst<HazardCell>(c)->fire > Real{};
    CHECK(burning > 0);
    // Thunder: three seconds a kilometre.
    LightningStrike s; s.kind = LightningKind::Ground; s.tick = 100; s.from = {0_fx, 900_fx, 0_fx}; s.to = {};
    const Thunder far = thunderAt(s, {3400_fx, 0_fx, 0_fx}, 340_fx, 20), close = thunderAt(s, {50_fx, 0_fx, 0_fx}, 340_fx, 20);
    CHECK(far.audible && far.arrivesTick >= 299 && far.arrivesTick <= 300 && close.arrivesTick == 102 && close.loudness > Real::fromRatio(99, 100));
    CHECK(far.loudness > Real{} && far.loudness < Real::fromRatio(1, 4) && far.lastsTicks > 10);
    CHECK(!thunderAt(s, {21000_fx, 0_fx, 0_fx}, 340_fx, 20).audible);
    // The channel starts and ends where the stroke does and is the same twice.
    s.seed = 77;
    const LightningBolt x = lightningBolt(s), y = lightningBolt(s);
    CHECK(x.trunk.front() == s.from && x.trunk.back() == s.to && x.trunk == y.trunk);
    CHECK(x.branchCount >= 2 && x.branchCount <= 4 && x.branches[0].points == y.branches[0].points);
    Real longest{};
    for (std::size_t i = 1; i < x.trunk.size(); ++i) longest = fxMax(longest, weather_detail::length(x.trunk[i] - x.trunk[i - 1]));
    CHECK(longest < 200_fx && x.trunk[16] != Vec3({0_fx, 450_fx, 0_fx}));
}

void measuredHurricane() {
    // Holland (1980), B = 1.5, 60 m/s at 40 km: within a quarter out to 300 km.
    StormEvent s;
    s.kind = StormKind::MeasuredHurricane; s.eyeRadiusMeters = 40000_fx; s.outerRadiusMeters = 1100000_fx;
    s.heightMeters = 15000_fx; s.tangentialWind = 60_fx; s.radialInflow = 0_fx; s.updraft = 0_fx; s.precipitationBoost = 1_fx;
    const auto wind = [&](std::int64_t metres) { return stormContribution(s, {Real::fromInt(metres), 0_fx, 0_fx}, 0).wind.z; };
    for (std::int64_t r : {40000, 60000, 80000, 120000, 200000, 300000}) {
        const double q = std::pow(40000. / double(r), 1.5), want = 60 * std::sqrt(q * std::exp(1 - q));
        CHECK(near(wind(r), want, .25));
    }
    CHECK(wind(8000) < 1_fx && wind(40000) > wind(30000) && wind(40000) > wind(50000));
    CHECK(wind(1099000) < Real::fromRatio(1, 2));
    CHECK(stormContribution(s, {10000_fx, 0_fx, 0_fx}, 0).precipitationBoost == Real{});
    CHECK(stormContribution(s, {45000_fx, 0_fx, 0_fx}, 0).precipitationBoost > Real::fromRatio(4, 5));
    for (std::int64_t r = 41000; r < 1100000; r += 1000) CHECK(wind(r) <= wind(r - 1000));
}

class HostModule final {
public:
    std::string name() const { return "host"; }
    void setup(Simulation&, const Json&, const Json&) {}
    void applyCommand(Simulation&, const Command&) {}
    void hashState(Simulation&, Hasher&) {}
    int result(Simulation&) { return 0; }
    bool serializeState(Simulation&, Archive& a) { return a.ok(); }
};

const char* kMap = R"({"physis":{
  "grid":{"originX":0,"originZ":0,"width":12,"height":12,"cellSizeMeters":250,"seed":5},
  "climate":{"baseTemperature":21,"baseHumidity":0.4},
  "enableDisasters":true,"enableStorms":true,
  "storms":[{"id":"h","kind":"MeasuredHurricane","center":[1500,0,1500],"eyeRadiusMeters":400,"outerRadiusMeters":9000}],
  "weather":{"air":"water","banks":[
    {"id":"squall","kind":"Thunderstorm","center":[1500,1500],"drift":[3,0,0],"radiusMeters":1200,"strikesPerMinute":120,"rampSeconds":1},
    {"id":"mist","kind":"Fog","center":[600,600],"radiusMeters":300,"heightMeters":40,"durationSeconds":60},
    {"id":"haboob","kind":"DustFront","center":[1500,-2000],"drift":[0,20],"radiusMeters":3000,"heightMeters":600,"rampSeconds":1}]}}})";

std::unique_ptr<Simulation> make(const Json& map) {
    SimConfig cfg; cfg.seed = 3;
    auto sim = std::make_unique<Simulation>(cfg, std::make_unique<HostModule>());
    sim->setup(Json::object(), map);
    sim->setAccessAudit(true);
    return sim;
}

void mapAndSaves() {
    const Json map = Json::parse(kMap);
    auto a = make(map), b = make(map);
    CHECK(a->world().countExisting<WeatherBank>() == 3 && a->systemCount() == 2);
    for (int i = 0; i < 300; ++i) { a->step(); b->step(); }
    CHECK(a->checksum() == b->checksum());
    CHECK(!a->world().resourceConst<LightningField>()->strikes.empty());
    CHECK(weatherAt(a->world(), {1500_fx, 0_fx, 1500_fx}).thunder > Real{});
    auto c = make(map);
    std::string error;
    CHECK(c->deserialize(a->serialize(), &error));
    if (!error.empty()) std::printf("deserialize: %s\n", error.c_str());
    CHECK(c->checksum() == a->checksum());
    CHECK(c->world().resourceConst<WeatherAir>()->dropSpeed == a->world().resourceConst<WeatherAir>()->dropSpeed);
    for (int i = 0; i < 300; ++i) { a->step(); b->step(); c->step(); }
    CHECK(a->checksum() == b->checksum() && c->checksum() == a->checksum());
    CHECK(weatherAt(c->world(), {1500_fx, 0_fx, 100_fx}).dust == weatherAt(a->world(), {1500_fx, 0_fx, 100_fx}).dust);
    CHECK(a->accessViolations().empty() && c->accessViolations().empty());
    // Without the block: no resource, no system, the old schema.
    std::string plain = kMap; plain = plain.substr(0, plain.find(",\n  \"weather\"")) + "}}";
    auto none = make(Json::parse(plain));
    CHECK(none->systemCount() == 1 && !none->world().resourceConst<WeatherAir>());
}

void parseErrors() {
    const auto bad = [](const std::string& weather) {
        try { (void)parseWeather(Json::parse(R"({"weather":)" + weather + "}"), 20); } catch (const std::invalid_argument&) { return true; }
        return false;
    };
    CHECK(!bad("{}") && !bad(R"({"air":"methane","gravity":1.35})"));
    CHECK(bad("[]") && bad(R"({"air":"cheese"})") && bad(R"({"air":3})") && bad(R"({"gravity":0})") && bad(R"({"rain":1})"));
    CHECK(bad(R"({"banks":[{"kind":"Fog","center":[0,0]}]})"));                                          // no id
    CHECK(bad(R"({"banks":[{"id":"a","kind":"Hail","center":[0,0]}]})"));
    CHECK(bad(R"({"banks":[{"id":"a","kind":"Fog"}]})"));
    CHECK(bad(R"({"banks":[{"id":"a","kind":"Fog","center":[0,0],"radius":3}]})"));                       // misspelt
    CHECK(bad(R"({"banks":[{"id":"a","kind":"Thunderstorm","center":[0,0],"cloudBaseMeters":10000}]})"));
    CHECK(bad(R"({"banks":[{"id":"a","kind":"DustFront","center":[0,0]}]})"));                              // it goes nowhere
    CHECK(bad(R"({"banks":[{"id":"a","kind":"DustFront","center":[0,0],"drift":[9,0],"radiusMeters":3000,"heightMeters":900}]})"));
    CHECK(!bad(R"({"banks":[{"id":"a","kind":"DustFront","center":[0,0],"drift":[9,0]}]})"));
    CHECK(bad(R"({"banks":[{"id":"a","kind":"Fog","center":[0,0]},{"id":"a","kind":"Fog","center":[0,0]}]})"));
    const auto ok = parseWeather(Json::parse(R"({"weather":{"air":"dust","banks":[
        {"id":"z","kind":"Dust","center":[1,2]},{"id":"b","kind":"Dust","center":[0,0],"durationSeconds":2}]}})"), 20);
    CHECK(ok && ok->banks.size() == 2 && ok->banks[0].first == "b" && ok->banks[0].second.durationTicks == 40);
    CHECK(ok && ok->air.kind == WeatherAirKind::Dust && !ok->air.naturalFog);
    CHECK(!parseWeather(Json::parse("{}"), 20));
}
} // namespace

int main() {
    powers(); fallingThings(); pointSamples(); banks(); dustFront(); lightning(); measuredHurricane(); mapAndSaves(); parseErrors();
    if (failures) { std::printf("PHYSIS WEATHER: %d failures\n", failures); return 1; }
    std::printf("PHYSIS WEATHER: OK\n");
    return 0;
}
