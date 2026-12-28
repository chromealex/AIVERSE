// PHYSIS over the Fledge rules (climate.fdg, snow.fdg, snow_volume.fdg, disasters.fdg, winds.fdg, weather.fdg, lightning.fdg,
// tornado.fdg, snow_tracks.fdg): worlds with everything in them end in the same bits as with the C++ that they took the place of. The digests come from that C++.
#include "engine/physis/PhysisAreaSnowpack.h"
#include "engine/physis/PhysisForces.h"
#include "engine/physis/PhysisLightning.h"
#include "engine/physis/PhysisSnowContactFootprint.h"
#include "engine/physis/PhysisTornado.h"
#include "engine/physis/PhysisWeather.h"
#include <bit>
#include <cstdio>

using namespace nemi;
using namespace nemi::physis;

namespace {

uint64_t state, sum;
int failures = 0;

int64_t pick(int64_t low, int64_t high) {
    state = splitMix64(state);
    return low + int64_t(state % uint64_t(high - low + 1));
}
// In hundredths: from low/100 to high/100.
Real part(int64_t low, int64_t high) { return Real::fromRatio(pick(low, high), 100); }

void add(uint64_t v) { sum = splitMix64(sum ^ v); }
void add(Real v) { add(std::bit_cast<uint64_t>(v)); }
void add(Vec3 v) { add(v.x); add(v.y); add(v.z); }

void expect(const char* what, uint64_t fixed, uint64_t floating) {
    const uint64_t want = sizeof(Real) == sizeof(double) && Real::fromRatio(1, 3) * 3 == Real::fromInt(1) ? floating : fixed;
    if (sum != want) {
        std::printf("%s: 0x%llx, not 0x%llx\n", what, (unsigned long long)sum, (unsigned long long)want);
        ++failures;
    }
    sum = 0;
}

Vec3 place() { return {part(-20000, 180000), part(-1000, 9000), part(-20000, 180000)}; }
template <class T> void put(World& world, const T& value) { world.add<T>(world.create(), value); }

World nature(bool layers) {
    World world;
    Settings s;
    s.originX = -2; s.originZ = 3; s.width = 17; s.height = 13; s.cellSizeMeters = 100;
    s.seed = uint64_t(pick(1, 1000000));
    s.baseTemperature = part(-800, 1200); s.baseHumidity = part(40, 90);
    initialize(world, s);
    const auto cells = world.resourceConst<State>()->cells;
    for (const Entity cell : cells) {
        world.get<Cell>(cell).elevation = part(-500, 2000);
        if (pick(0, 1)) world.add<ClimateZone>(cell, ClimateZone{part(-900, 900), part(-20, 20), part(-900, 900), {part(-900, 900), part(-900, 900)}, part(0, 2000), part(0, 30), uint32_t(pick(0, 200)), uint32_t(pick(0, 90))});
        if (pick(0, 1)) world.add<SurfaceMaterial>(cell, SurfaceMaterial{{part(0, 90), part(0, 9), part(0, 40), part(0, 9), part(0, 90), part(0, 90), part(-300, 300)}});
    }
    if (layers) initializeSnowpack(world, {20, 60000, 900, 800, 90000, 110, 620, 2, 15});
    DisasterConfig rules;
    rules.evaporationRate = Real::fromRatio(1, 500);
    initializeDisasters(world, rules);
    for (const Entity cell : cells)
        if (pick(0, 2) == 0) world.get<HazardCell>(cell) = {part(10, 100), part(0, 100), part(0, 300), Real{}};
    for (int i = 0; i < 2; ++i) {
        put(world, WeatherFront{{part(-200, 1500), part(300, 1600)}, {part(-50, 50), part(-50, 50)}, part(200, 900), part(-900, 900), part(-30, 30), part(-900, 900), {part(-900, 900), part(-900, 900)}, part(-20, 90)});
        put(world, WindZone{place(), part(20000, 90000), {part(-3000, 3000), part(-900, 900), part(-3000, 3000)}, part(0, 1500), uint64_t(pick(1, 9999)), 3, 50, 4});
        put(world, WindShelter{place(), part(10000, 60000), part(0, 100)});
        put(world, GravityField{GravityMode(i + 1), place(), part(30000, 90000), {}, part(100, 3000), i, i == 1, true});
        put(world, QuakeEvent{int32_t(pick(0, 9)), int32_t(pick(3, 12)), part(200, 900), part(20, 150), 5, 30});
    }
    for (int kind = 0; kind < 3; ++kind)
        put(world, StormEvent{place(), {part(-300, 300), Real{}, part(-300, 300)}, part(2000, 9000), part(60000, 200000), part(20000, 90000), part(1000, 9000), part(0, 900), part(0, 3000), part(0, 90), part(0, 9000), 2, 60, StormKind(kind), kind == 1, true});
    for (int kind = 0; kind < 4; ++kind)
        put(world, WeatherBank{WeatherBankKind(kind), place(), {part(-300, 300), Real{}, part(100, 300)}, part(40000, 90000), part(2000, 9000), part(30, 100), 1, 0, 9, part(500, 1900), part(10000, 60000), part(20, 100), true});
    world.setResource<WeatherAir>(weatherAirPreset(WeatherAirKind::Water));
    world.setResource<LightningField>(LightningField{});
    for (int i = 0; i < 20; ++i) {
        const Entity body = world.create();
        world.add<ForceReceiver>(body, ForceReceiver{place(), {part(-900, 900), part(-900, 900), part(-900, 900)}, part(10, 90000), part(0, 200), part(0, 900), part(50, 300), part(-200, 200), true});
        world.add<ForceOutput>(body, ForceOutput{});
    }
    TornadoTrack track;
    track.mode = TornadoPathMode::Wander;
    track.speedPerTick = Real::fromInt(4); track.turnPerTick = part(1, 9); track.rng = 77;
    track.maxDebris = 40; track.debrisPerTick = Real::fromInt(3); track.debrisLifeTicks = 30; track.rampTicks = 5;
    StormEvent twister;
    twister.center = {Real::fromInt(600), Real{}, Real::fromInt(900)};
    twister.eyeRadiusMeters = Real::fromInt(40); twister.outerRadiusMeters = Real::fromInt(400); twister.heightMeters = Real::fromInt(900);
    twister.tangentialWind = Real::fromInt(70); twister.updraft = Real::fromInt(40);
    TornadoNature fire = defaultTornadoNature();
    fire.emberPerTick = Real::fromInt(2);
    spawnTornado(world, twister, track, fire);
    return world;
}

void addNature(const World& world) {
    for (const Entity cell : world.resourceConst<State>()->cells) {
        const auto& a = *world.tryGetConst<Atmosphere>(cell);
        for (const Real v : {a.temperature, a.humidity, a.pressure, a.wind.x, a.wind.y, a.rain, a.snow}) add(v);
        const auto& g = *world.tryGetConst<Surface>(cell);
        for (const Real v : {g.wetness, g.snowpack, g.ice}) add(v);
        const auto& h = *world.tryGetConst<HazardCell>(cell);
        for (const Real v : {h.fuel, h.fire, h.waterDepth, h.quake}) add(v);
        if (const auto* layer = world.tryGetConst<SnowpackLayer>(cell)) { add(layer->depth); add(uint64_t(layer->driftCarry)); add(layer->meltedSWE); }
    }
    world.eachExistingConst<ForceOutput>([](Entity, const ForceOutput& out) { add(out.result.windVelocity); add(out.result.gravityAcceleration); add(out.result.totalForce); });
    for (const auto& piece : world.resourceConst<TornadoDebrisField>()->pieces) { add(piece.position); add(piece.velocity); }
    for (const auto& ember : world.resourceConst<TornadoEmberField>()->embers) add(ember.position);
}

void worlds(bool layers) {
    World world = nature(layers);
    for (int tick = 0; tick < 70; ++tick) {
        advanceEnvironmentWithWeather(world);
        advanceDisasters(world);
        advanceForces(world);
        advanceTornadoes(world);
        advanceLightning(world, 20);
        if (tick % 10 == 9) addNature(world);
        const auto s = weatherAt(world, place());
        for (const Real v : {s.rain, s.millimetresPerHour, s.snowShare, s.fallSpeed, s.fallMillimetres, s.fog, s.dust, s.thunder, s.extinctionPerKm, s.visibilityMeters}) add(v);
    }
    for (const auto& stroke : world.resourceConst<LightningField>()->strikes) {
        const auto bolt = lightningBolt(stroke);
        for (const Vec3 p : bolt.trunk) add(p);
        for (const auto& branch : bolt.branches) { add(branch.points[4]); add(branch.power); }
        const auto thunder = thunderAt(stroke, place(), Real::fromInt(340), 20);
        add(thunder.loudness); add(thunder.arrivesTick); add(uint64_t(thunder.lastsTicks));
    }
}

// Tornadoes with a nature of their own over water, fires and ground, that harm and carry what is in the way.
void tornadoes() {
    for (int round = 0; round < 6; ++round) {
        World world = nature(false);
        world.resource<GroundScourField>()->cellMeters = int32_t(pick(1, 9));
        for (int i = 0; i < 4; ++i) {
            TornadoTrack track;
            track.mode = TornadoPathMode(i % 3);
            track.speedPerTick = part(0, 900); track.turnPerTick = part(0, 9); track.rng = uint64_t(pick(1, 9999)); track.rampTicks = uint32_t(pick(0, 20));
            track.waypoints = {place(), place(), place()}; track.loop = i > 1;
            track.damagePerTick = part(10, 300); track.damageRadiusMeters = i & 1 ? part(5000, 20000) : Real{};
            track.fireSuppression = part(0, 100); track.fireFanning = part(0, 100);
            track.maxDebris = 30; track.debrisPerTick = part(50, 400); track.debrisLifeTicks = uint32_t(pick(5, 60));
            StormEvent storm;
            storm.center = {part(0, 150000), Real{}, part(30000, 160000)};
            storm.eyeRadiusMeters = part(500, 6000); storm.outerRadiusMeters = part(7000, 50000); storm.heightMeters = part(20000, 90000);
            storm.tangentialWind = part(3000, 11000); storm.updraft = part(1000, 8000); storm.durationTicks = i & 1 ? 40 : 0;
            TornadoNature n = defaultTornadoNature();
            n.kind = TornadoSurfaceKind(pick(0, 2)); n.rng = uint64_t(pick(1, 9999)); n.emberPerTick = part(50, 300); n.scourPerTick = part(1, 9); n.ignitePerTick = part(10, 90);
            if (i < 3) spawnTornado(world, storm, track, n);
            else spawnTornado(world, storm, track);
        }
        for (int i = 0; i < 40; ++i) {
            const Entity e = world.create();
            world.add<Transform>(e, Transform{});
            world.get<Transform>(e).pos = place();
            if (i & 1) continue;
            NatureCarriable thing;
            thing.massKg = part(10, 2000); thing.areaSqMeters = part(1, 300); thing.liftWindSpeed = part(100, 4000);
            world.add<NatureCarriable>(e, thing);
        }
        TornadoHooks hooks;
        hooks.damage = [](void*, Entity target, Real amount, Entity) { add(target.packed()); add(amount); };
        hooks.waterDepth = [](void*, Real x, Real) { return Real::fromRatio(floorDiv(x.floorInt(), 300) & 3, 4); };
        for (int tick = 0; tick < 60; ++tick) {
            advanceEnvironmentWithWeather(world);
            advanceDisasters(world);
            const auto s = advanceTornadoes(world, hooks);
            for (const auto v : {s.active, s.debris, s.carried, s.damaged, s.embers, s.ignitions, s.scoured}) add(uint64_t(v));
        }
        addNature(world);
        world.eachExistingConst<TornadoNature>([](Entity, const TornadoNature& n) { for (const Real v : {n.vigor, n.spray, n.heat, n.fireness, n.soil, n.emberAccumulator}) add(v); add(n.rng); });
        world.eachExistingConst<TornadoTrack>([](Entity, const TornadoTrack& t) { add(t.intensity); add(t.lastMove); add(t.heading); add(uint64_t(t.nextWaypoint)); add(t.rng); });
        world.eachExistingConst<Transform>([](Entity, const Transform& t) { add(t.pos); });
        for (const auto& c : world.resourceConst<GroundScourField>()->cells) { add(uint64_t(c.x)); add(uint64_t(c.z)); add(c.delta); }
    }
}

void columns() {
    for (int i = 0; i < 200; ++i) {
        const SnowpackConfig rules{uint32_t(pick(1, 60)), uint32_t(pick(0, 90000)), uint32_t(pick(0, 3000)), uint32_t(pick(0, 5000)), uint32_t(pick(0, 90000)), uint32_t(pick(50, 300)), uint32_t(pick(310, 900)), 4, 21};
        AreaSnowColumn column;
        const Real water = part(0, 1000);
        if (!makeAreaSnowColumn(uint64_t(pick(1, 100000000)), {water, snowDepthFor(water, rules.freshDensityPermille)}, rules, column)) ++failures;
        for (int tick = 0; tick < 20; ++tick) add(advanceAreaSnowColumn(column, {part(0, 100), part(-900, 900), part(0, 3000)}, rules));
        if (!validAreaSnowColumn(column, rules)) ++failures;
        add(column.water); add(column.bulk);
    }
}

// Footprints on columns of snow, tick after tick.
void tracks() {
    for (int round = 0; round < 12; ++round) {
        World world;
        SnowContactState start;
        start.config = {uint32_t(pick(2, 40)), uint32_t(pick(0, 9000)), uint32_t(pick(9001, 200000)), uint32_t(pick(0, 9000)), uint32_t(pick(1, 2000)), uint32_t(pick(0, 1000)), uint32_t(pick(1, 120))};
        start.topology = SnowContactTopology(round % 2);
        world.setResource<SnowContactState>(start);
        std::vector<Entity> columns, slots;
        std::vector<SnowContactColumnInput> snow;
        for (int i = 0; i < 9; ++i) {
            columns.push_back(world.create());
            const auto area = uint64_t(pick(10000, 90000000));
            snow.push_back({{area, area * uint64_t(pick(20000, 200000)), area * uint64_t(pick(0, 20000))}, 0, i != 4});
        }
        for (int i = 0; i < 400; ++i) { slots.push_back(world.create()); world.add<SnowLoadContact>(slots.back(), SnowLoadContact{}); }
        for (uint64_t tick = 1; tick <= 20; ++tick) {
            std::vector<SnowLoadContact> loads;
            for (int i = 0; i < 6; ++i) {
                const auto n = size_t(pick(0, 8));
                const auto u = uint32_t(pick(0, 60000)), v = uint32_t(pick(0, 60000));
                const SnowContactRectangle foot{columns[n], u, v, u + uint32_t(pick(1, 5000)), v + uint32_t(pick(1, 5000)), uint64_t(pick(1, 900000000))};
                if (const auto parts = rasterizeSnowContactRectangle(foot, snow[n].bulk.area, tick, start.config); parts && loads.size() + parts->size() <= slots.size())
                    loads.insert(loads.end(), parts->begin(), parts->end());
            }
            if (!publishSnowContactSamples(world, tick, slots, loads)) ++failures;
            for (auto& column : snow) column.freshDepthRaw = uint32_t(pick(0, 3) ? 0 : pick(0, 900));
            const auto plan = planSnowContactTick(world, tick, start.topology, [&](Entity e, SnowContactColumnInput& out) { out = snow[e.index - columns[0].index]; return true; });
            if (!plan) { ++failures; return; }
            for (const auto& c : plan->columns) {
                auto& bulk = snow[c.column.index - columns[0].index].bulk;
                bulk.bulk = round % 2 ? c.bulk : (c.bulk + c.area - 1) / c.area * c.area;
                add(c.bulk);
            }
            for (const auto& t : plan->next.tracks) { add(uint64_t(t.site.v) << 16 | t.site.u); add(uint64_t(t.indent.depthRaw)); add(uint64_t(t.indent.rateCarry)); }
            for (const auto& r : plan->next.remainders) add(r.volume);
            add(uint64_t(plan->compactedBins));
            world.setResource<SnowContactState>(plan->next);
        }
    }
}

} // namespace

int main() {
    state = 1; worlds(false); expect("simple snow", 0xab386460bbbad6e7, 0x4839fc0bd55e61ed);
    state = 2; worlds(true); expect("snow in layers", 0xad96d4b4b8b6f29d, 0x585ad58d09f65b76);
    state = 3; columns(); expect("columns of unequal area", 0x3f88b78b84c8116c, 0x644c439931fdcbae);
    state = 4; tornadoes(); expect("tornadoes", 0xe9032457f160b31e, 0x157b9b4881d1c869);
    state = 5; tracks(); expect("tracks in the snow", 0xd183f8e527f967fa, 0xd183f8e527f967fa);
    if (!failures) std::puts("PHYSIS over Fledge: PASS");
    return failures != 0;
}
