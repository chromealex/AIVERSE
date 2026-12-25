// PHYSIS world -> render::WeatherView: rain, storms, lightning, pause, smoothness, new map, read-only.
#include "engine/physis/PhysisProjectConfig.h"
#include "engine/world/PhysisNatureRuntimeConfig.h"
#include "engine/world/PhysisWeatherPresentation.h"
#include <cmath>
#include <cstdio>
using namespace aiverse;
using namespace aiverse::physis;

namespace {
int failures = 0;
#define CHECK(v) do { if (!(v)) { std::printf("PHYSIS WEATHER PRESENTATION FAIL %s:%d %s\n", __FILE__, __LINE__, #v); ++failures; } } while (0)
Vec3 at(int x, int y, int z) { return {Real::fromInt(x), Real::fromInt(y), Real::fromInt(z)}; }

void initialise(World& w) {
    Settings s; s.width = s.height = 8; s.originX = s.originZ = -4; s.cellSizeMeters = 500; s.seed = 11;
    initialize(w, s);
    w.setResource<WeatherAir>(weatherAirPreset(WeatherAirKind::Water));
}

void flag() {
    const auto read = [](const char* text) { return world::natureRuntimeConfigFromMap(Json::parse(text)); };
    CHECK(!read(R"({"physis":{}})")->weather);                                   // former maps draw what they drew
    CHECK(read(R"({"physis":{"presentation":{"weather":true}}})")->weather);
    bool thrown = false;
    try { (void)read(R"({"physis":{"presentation":{"weather":1}}})"); } catch (const std::invalid_argument&) { thrown = true; }
    CHECK(thrown);
}

void rainAndPause() {
    World w; initialise(w);
    world::PhysisWeatherPresentation p;
    const render::float3 eye{0, 2, 0};
    auto& air = *w.tryGet<Atmosphere>(cellAtPosition(w, at(0, 2, 0)));
    air = {}; air.rain = 1_fx; air.temperature = 12_fx; air.humidity = Real::fromRatio(1, 2); air.wind = {8_fx, 0_fx};
    auto v = p.update(w, eye, 0, .05, 0, 1);
    CHECK(v.enabled && v.fall.amount == 1 && v.fall.snow == 0 && v.fall.speed > 5 && v.fall.speed < 8 && v.fall.wind.x > 7);
    CHECK(v.fall.extinction > .002f && v.fall.extinction < .01f && v.daylight < .5f && v.fall.color.z > v.fall.color.x);
    const auto still = p.update(w, eye, 0, .05, 0, 1);
    CHECK(still.fall.fallen == v.fall.fallen && still.seconds == v.seconds);     // a pause stops the drops
    auto moved = p.update(w, eye, 0, .05, .1, 1);
    CHECK(std::fabs(moved.fall.fallen - v.fall.speed * .1) < 1e-3 && std::fabs(moved.fall.carried[0] - .8) < .05);
    air.rain = Real{}; air.snow = 1_fx; air.temperature = -8_fx;
    v = p.update(w, eye, 0, .05, .016, 1);
    CHECK(v.fall.snow > 0 && v.fall.snow < .1f);                                  // it changes over about a second
    for (int i = 0; i < 300; ++i) v = p.update(w, eye, 0, .05, .033, 1);
    CHECK(v.fall.snow > .99f && std::fabs(v.fall.speed - 1.1f) < .05f);
    air = {}; air.humidity = Real::fromRatio(1, 2);
    v = p.update(w, eye, 0, .05, .016, 2);                                       // a new map does not inherit the snow
    CHECK(v.fall.amount == 0 && v.fall.fallen < 1);
    v = p.update(w, {NAN, 0, 0}, 0, .05, .016, 2);
    CHECK(!v.enabled);
    World bare;
    CHECK(!world::PhysisWeatherPresentation{}.update(bare, eye, 0, .05, .016, 1).enabled);
}

void storms() {
    World w; initialise(w);
    world::PhysisWeatherPresentation p;
    for (int i = 0; i < 6; ++i) {
        StormEvent s; s.kind = StormKind::Tornado; s.center = at(300 + 200 * i, 0, 0);
        s.eyeRadiusMeters = 20_fx; s.outerRadiusMeters = 150_fx; s.heightMeters = 600_fx; s.tangentialWind = 50_fx; s.clockwise = i == 1;
        w.add<StormEvent>(w.create(), s);
    }
    StormEvent h; h.kind = StormKind::MeasuredHurricane; h.center = at(0, 0, -900);
    h.eyeRadiusMeters = 300_fx; h.outerRadiusMeters = 4000_fx; h.heightMeters = 8000_fx; h.tangentialWind = 60_fx;
    w.add<StormEvent>(w.create(), h);
    auto v = p.update(w, {0, 2, 0}, 0, .05, .1, 1);
    CHECK(v.funnels[0].foot.x == 300 && v.funnels[3].foot.x == 900);             // the four nearest, the nearest first
    CHECK(v.funnels[0].grown == 1 && v.funnels[0].radius == 20 && v.funnels[1].clockwise && !v.funnels[0].clockwise);
    CHECK(std::fabs(v.funnels[0].turned - .25) < 1e-6);                          // 50 m/s round 20 m for a tenth of a second
    CHECK(v.hurricane.enabled && v.hurricane.eyeRadius == 300 && v.hurricane.strength == 1 && std::fabs(v.hurricane.turned - .02) < 1e-6);
    const double turned = v.funnels[3].turned; const auto id = v.funnels[3].id;
    v = p.update(w, {900, 2, 0}, 0, .05, .1, 1);                                 // the camera moves, a funnel keeps its turning
    CHECK(v.funnels[0].id == id && std::fabs(v.funnels[0].turned - turned - .25) < 1e-6);
}

void lightning() {
    World w; initialise(w);
    LightningField field;
    const std::uint64_t tick = w.resourceConst<State>()->tick;
    for (int i = 0; i < 3; ++i) {
        LightningStrike s; s.id = std::uint32_t(i + 1); s.kind = LightningKind(i); s.tick = tick; s.seed = 5 + std::uint64_t(i);
        s.from = at(500 * i, 900, 400); s.to = at(500 * i + 60, 0, 420);
        field.strikes.push_back(s);
    }
    w.setResource<LightningField>(field);
    world::PhysisWeatherPresentation p;
    auto v = p.update(w, {0, 2, 0}, 0, .05, .016, 1);
    CHECK(v.bolts.size() == 2 && v.flash > .8f);                                  // that within the cloud only lightens
    CHECK(v.bolts[0].points.size() > 33 && v.bolts[0].points.size() <= render::WeatherView::kBoltPoints);
    CHECK(v.bolts[0].points[0].position.y == 900 && v.bolts[0].points[32].position.y == 0 && v.bolts[0].points[33].bright == 0);
    v = p.update(w, {0, 2, 0}, .05, .05, .016, 1);
    CHECK(v.flash < .6f && v.flash > .2f);
    w.resource<State>()->tick = tick + 40;
    v = p.update(w, {0, 2, 0}, 0, .05, .016, 1);
    CHECK(v.bolts.empty() && v.flash == 0);
    CHECK(world::lightningGlow(.25, 2, 1) > .7f && world::lightningGlow(.2, 2, 1) < .1f);   // the second flash
}

void dustFront() {
    World w; initialise(w);
    WeatherBank b; b.kind = WeatherBankKind::DustFront; b.center = at(300, 5, -9000); b.radiusMeters = 12000_fx; b.heightMeters = 1200_fx;
    b.driftPerTick = {Real::fromRatio(3, 10), 0_fx, Real::fromRatio(4, 10)}; b.rampTicks = 0;
    const Entity e = addWeatherBank(w, b);
    world::PhysisWeatherPresentation p;
    auto v = p.update(w, {0, 2, 0}, 0, .05, .1, 1);
    CHECK(v.front.enabled && v.front.halfWidth == 12000 && v.front.height == 1200 && v.front.grown == 1 && v.front.center.y == 5);
    CHECK(std::fabs(v.front.way.x - .6f) < 1e-3f && std::fabs(v.front.way.z - .8f) < 1e-3f && std::fabs(v.front.rolled - 1) < .01);   // 10 m/s for a tenth of a second
    v = p.update(w, {0, 2, 0}, .05, .05, 0, 1);
    CHECK(std::fabs(v.front.center.x - 300.3f) < .01f);                          // it goes on between two ticks
    // What is drawn and what PHYSIS computes have one outline.
    const auto drawn = p.update(w, {0, 2, 0}, 0, .05, 0, 1).front;
    float worst = 0;
    for (int x = -11000; x <= 11000; x += 550) for (int z = -16000; z <= 0; z += 400) {
        const float a = render::dustFrontInside(drawn, {float(x), 0, float(z)}), c = world::nature_detail::toF(dustFrontInside(b, at(x, 0, z)));
        if (std::fabs(a) < 3000) worst = std::max(worst, std::fabs(a - c));
    }
    if (worst > 12) std::printf("outline differs by %.1f m\n", double(worst));
    CHECK(worst < 12);
    // Its shadow lies before it when the star stands behind.
    render::float3 foot{300, 5, -9000};
    while (render::dustFrontInside(drawn, foot) > -500) foot = foot + drawn.way * 20.f;
    const render::float3 low = render::normalize(drawn.way * -1.f + render::float3{0, .3f, 0});
    CHECK(render::dustFrontLight(drawn, foot, low) < .2f && render::dustFrontLight(drawn, foot, {0, 1, 0}) > .99f);
    CHECK(render::dustFrontLight(drawn, foot + drawn.way * 30000.f, low) > .99f);
    // Within it: thick, sand in the wind, dusk.
    w.tryGet<WeatherBank>(e)->center = at(0, 0, -1000);
    world::PhysisWeatherPresentation q;
    v = q.update(w, {0, 2, 0}, 0, .05, 0, 1);
    CHECK(v.fall.extinction > .008f && v.fall.grains > .99f && v.fall.wind.z > 7 && v.daylight < .6f && v.fall.color.x > v.fall.color.z * 1.5f);
    w.tryGet<WeatherBank>(e)->enabled = false;
    v = q.update(w, {0, 2, 0}, 0, .05, .016, 1);
    CHECK(!v.front.enabled);
}
} // namespace

int main() {
    flag(); rainAndPause(); storms(); lightning(); dustFront();
    if (!failures) std::puts("physis weather presentation ok");
    return failures ? 1 : 0;
}
