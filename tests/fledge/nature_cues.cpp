// Fire, wind and tornadoes for a picture and its sound (engine/fledge/nature_view.fdg and nature_cues.fdg behind engine/world/
// PhysisNaturePresentation.h, PhysisNatureCues.h, PhysisTornadoCues.h). The digests are those of the C++ before. Prints times with an argument.
#include "engine/core/HashPrimitives.h"
#include "engine/core/Random.h"
#include "engine/physis/PhysisClimate.h"
#include "engine/physis/PhysisTornado.h"
#include "engine/world/PhysisNatureRuntimeConfig.h"
#include "engine/world/PhysisTornadoCues.h"
#include "engine/world/PhysisNatureCues.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <stdexcept>
#include <string>

using namespace nemi;
using namespace nemi::physis;
namespace {
int failed = 0;
template <class T> void add(uint64_t& h, T v) {
    if constexpr (std::is_floating_point_v<T>) v += 0; // -0 is 0
    h = fnv1a64(reinterpret_cast<const uint8_t*>(&v), sizeof v, h);
}
template <class... T> void all(uint64_t& h, const T&... v) { (add(h, v), ...); }
void same(const char* what, uint64_t h, uint64_t wanted) {
    std::printf("%s %016llx\n", what, (unsigned long long)h);
    if (h != wanted) std::printf("FAILED %s, expected %016llx\n", what, (unsigned long long)wanted), ++failed;
}
Real part(Random& r) { return Real::fromRatio(int64_t(r.below(1001)), 1000); }
float number(Random& r, float low, float high) { return low + (high - low) * float(r.below(100001)) / 100000.0f; }

World weather(int metres) {
    Settings s;
    s.originX = -7, s.originZ = -5, s.width = 18, s.height = 14, s.cellSizeMeters = metres, s.seed = 11;
    World w;
    initialize(w, s);
    initializeDisasters(w);
    StormEvent e;
    e.center = {Real::fromInt(metres * 3), Real{}, Real::fromInt(metres * 2)};
    e.eyeRadiusMeters = Real::fromInt(3), e.outerRadiusMeters = Real::fromInt(14), e.heightMeters = Real::fromInt(60);
    e.tangentialWind = Real::fromInt(45), e.updraft = Real::fromInt(18), e.durationTicks = 0;
    for (int i = 0; i < 3; ++i) {
        TornadoTrack t;
        t.mode = TornadoPathMode::Waypoints, t.speedPerTick = Real::fromRatio(1 + i, 10);
        t.waypoints = {{Real::fromInt(50 - 30 * i), Real{}, Real::fromInt(24)}};
        t.maxDebris = 16, t.debrisPerTick = Real::fromRatio(1, 2);
        (void)spawnTornado(w, e, t);
        e.center.x += Real::fromInt(metres * 2), e.tangentialWind = Real::fromInt(30);
    }
    return w;
}
// Other fire, fuel, water, snow and scars on every call.
void stir(World& w, Random& r, uint32_t fires) {
    for (const Entity e : w.resourceConst<State>()->cells) {
        w.get<HazardCell>(e).fire = r.below(100) < fires ? part(r) : Real{};
        w.get<HazardCell>(e).fuel = part(r);
        w.get<Surface>(e).wetness = part(r), w.get<Surface>(e).snowpack = part(r);
        w.get<Cell>(e).elevation = part(r) * Real::fromInt(9);
    }
    GroundScourField scars;
    scars.cellMeters = 1 + int(r.below(3));
    const int side = int(r.below(80));
    for (int z = 0; z < side; ++z)
        for (int x = 0; x < side; ++x)
            if (r.below(3)) scars.cells.push_back({x - 40, z - 30, part(r) - Real::fromRatio(1, 2)});
    w.setResource<GroundScourField>(std::move(scars));
    advanceEnvironmentWithStorms(w);
    (void)advanceTornadoes(w);
}

struct Digest { uint64_t view = kFnv64Offset, looks = kFnv64Offset, effects = kFnv64Offset, sounds = kFnv64Offset; };
void view(Digest& d, const world::NaturePresentationFrame& f, Random& r) {
    all(d.view, f.originX, f.originZ, f.width, f.height, f.meanWindX, f.meanWindZ, f.maxWindSpeed, f.burningArea, f.flameSpacing, f.scourRevision);
    all(d.view, f.flames.size(), f.clusters.size(), f.scour.size(), f.tornadoes.size(), f.debris.size());
    for (const auto& p : f.flames) all(d.view, p.key, p.x, p.y, p.z, p.intensity, p.smoke, p.wetness);
    for (const auto& c : f.clusters) all(d.view, c.key, c.x, c.y, c.z, c.intensity, c.burningArea, c.flames);
    for (const auto& s : f.scour) all(d.view, s.key, s.x, s.z, s.size, s.depth);
    const float x0 = float(f.originX) * f.cellSize, z0 = float(f.originZ) * f.cellSize, x1 = float(f.width) * f.cellSize, z1 = float(f.height) * f.cellSize;
    auto last = f.sample(x0 + 1, z0 + 1);
    for (int i = 0; i < 200; ++i) {
        const float x = x0 + number(r, -0.1f, 1.1f) * x1, z = z0 + number(r, -0.1f, 1.1f) * z1;
        const auto s = f.sample(x, z), b = world::blendNatureSample(last, s, 0.3f);
        all(d.looks, s.fire, s.charred, s.wetness, s.snow, s.windX, s.windZ, s.valid, b.fire, b.windX, b.valid, f.elevationAt(x, z));
        all(d.looks, f.signature(x, z, x + 3, z + 5));
        last = s;
    }
    for (int nodes : {2, 9, 33}) {
        const auto field = world::forestWindFieldFromNature(f, nodes);
        if (!field) continue;
        all(d.looks, field->originXcm, field->originZcm, field->spacingCm, field->columns, field->rows);
        for (const auto& s : field->samples) all(d.looks, s.xCmPerSec, s.zCmPerSec, s.gustPermille);
    }
    const auto mean = world::forestWindFromNature(f);
    all(d.looks, mean.xCmPerSec, mean.zCmPerSec, mean.gustPermille);
}
template <class C> void effects(uint64_t& h, const std::vector<C>& list) {
    add(h, list.size());
    for (const auto& c : list)
        all(h, int(c.op), int(c.layer), c.key, c.x, c.y, c.z, c.scale, c.tint[0], c.tint[1], c.tint[2], c.tint[3]);
}
template <class C> void sounds(uint64_t& h, const std::vector<C>& list) {
    add(h, list.size());
    for (const auto& c : list) {
        all(h, int(c.op), int(c.sound), c.key, c.x, c.y, c.z, c.volume, c.pitch);
        if constexpr (requires { c.positional; }) add(h, c.positional);
    }
}
template <class F> double seconds(const F& f) {
    double best = 1e9;
    for (int i = 0; i < 15; ++i) {
        const auto t = std::chrono::steady_clock::now();
        f();
        best = std::min(best, std::chrono::duration<double>(std::chrono::steady_clock::now() - t).count());
    }
    return best;
}
} // namespace

int main(int argc, char**) {
    Random r(5);
    Digest d;
    for (int metres : {4, 8, 32}) {
        World w = weather(metres);
        world::NatureFxPolicy few;
        few.maxFlames = 20, few.maxSmoke = 9, few.smokeEvery = 3;
        world::NatureFxPlanner fire(metres == 8 ? few : world::NatureFxPolicy{});
        world::TornadoFxPolicy lean;
        lean.maxFunnels = 2, lean.maxDebris = 7, lean.maxScars = 30;
        world::TornadoFxPlanner storm(metres == 8 ? lean : world::TornadoFxPolicy{});
        world::NatureAudioPlanner fireSound;
        world::TornadoAudioPlanner stormSound;
        for (int round = 0; round < 40; ++round) {
            if (round % 3 == 0) stir(w, r, round % 9 == 0 ? 60 : 8);
            world::NaturePresentationPolicy p;
            p.centerX = number(r, -40, 40), p.centerZ = number(r, -40, 40), p.radiusMeters = number(r, 20, 300);
            p.flameSpacingMeters = round % 4 == 1 ? number(r, 0.5f, 5) : 0, p.maxFlames = round % 5 == 1 ? 40 : 192, p.clusterCells = 1 + int(r.below(3));
            if (round % 4 == 2) p.groundHeight = [](float x, float z) { return x > 30 ? std::nanf("") : x * 0.25f + z; };
            auto f = world::buildNaturePresentation(w, p);
            if (round % 13 == 12) f.valid = false;
            // Two places can have the same key, and which of them was first was not fixed before.
            const auto less = [](const auto& a, const auto& b) { return a.key != b.key ? a.key < b.key : a.x != b.x ? a.x < b.x : a.z < b.z; };
            std::sort(f.flames.begin(), f.flames.end(), less), std::sort(f.scour.begin(), f.scour.end(), less);
            float at = 0;
            for (auto& t : f.tornadoes) t.fireness = std::max(0.f, number(r, -0.5f, 1)), t.spray = std::max(0.f, number(r, -1, 1)), at += t.x;
            for (uint32_t i = r.below(9); i-- > 0;) f.embers.push_back({100 + i, number(r, -9, 9), number(r, 0, 9), 3, 1, -2, 1});
            view(d, f, r);
            f.flames.erase(std::unique(f.flames.begin(), f.flames.end(), [](const auto& a, const auto& b) { return a.key == b.key; }), f.flames.end());
            f.scour.erase(std::unique(f.scour.begin(), f.scour.end(), [](const auto& a, const auto& b) { return a.key == b.key; }), f.scour.end());
            for (int step = 0; step < 3; ++step) {
                const float x = number(r, -60, 60), z = number(r, -60, 60), dt = step == 2 ? 0.4f : 0.02f;
                effects(d.effects, fire.plan(f)), effects(d.effects, storm.plan(f, dt, 0.05));
                sounds(d.sounds, fireSound.plan(f, x, 2, z, dt)), sounds(d.sounds, stormSound.plan(f, at / 3, 2, z, dt));
                all(d.effects, fire.active(world::NatureFxLayer::Flame), fire.active(world::NatureFxLayer::Smoke), storm.active(world::TornadoFxLayer::Scar));
                all(d.sounds, fireSound.fireVoices(), fireSound.windVoice(), stormSound.voices(), stormSound.fireVoices());
                for (const auto& t : f.tornadoes) add(d.sounds, stormSound.fireVolume(t.key));
            }
        }
        effects(d.effects, fire.clear()), effects(d.effects, storm.clear()), sounds(d.sounds, fireSound.clear()), sounds(d.sounds, stormSound.clear());
    }
    same("view", d.view, 0x52546f36cf7db699), same("looks", d.looks, 0x73e071f5bc257fbf), same("effects", d.effects, 0x2f71792416afee1d), same("sounds", d.sounds, 0x3cf5162f310a45d8);

    uint64_t texts = kFnv64Offset;
    for (const std::string& text : {world::physisFlameEffectJson(), world::physisSmokeEffectJson(), world::physisTornadoEffectJson(), world::physisTornadoDebrisEffectJson(),
                                   world::physisTornadoFireEffectJson(), world::physisTornadoSprayEffectJson(), world::physisTornadoEmberEffectJson(),
                                   world::physisTornadoScarEffectJson()})
        for (const char c : Json::parse(text).dump()) add(texts, c);
    Json bank;
    const int added = world::addPhysisNatureSounds(bank) + world::addPhysisTornadoSounds(bank) * 10 + world::addPhysisNatureSounds(bank) * 100;
    for (const char c : bank.dump()) add(texts, c);
    add(texts, added);
    same("texts", texts, 0x134854eff2873d9c);

    World w = weather(8);
    stir(w, r, 40);
    world::NaturePresentationPolicy p;
    p.groundHeight = [](float, float) -> float { throw std::runtime_error("no ground"); };
    try {
        (void)world::buildNaturePresentation(w, p);
        std::printf("FAILED: the error of the ground is lost\n"), ++failed;
    } catch (const std::runtime_error&) {}
    if (argc > 1) {
        p.groundHeight = nullptr;
        const auto f = world::buildNaturePresentation(w, p);
        std::printf("a view with %zu flames and %zu scars %.1f us\n", f.flames.size(), f.scour.size(), 1e6 * seconds([&] { (void)world::buildNaturePresentation(w, p); }));
        auto none = w;
        for (const Entity e : none.resourceConst<State>()->cells) none.get<HazardCell>(e).fire = Real{};
        none.setResource<GroundScourField>(GroundScourField{});
        std::printf("a view without fire and scars %.1f us\n", 1e6 * seconds([&] { (void)world::buildNaturePresentation(none, p); }));
        float sum = 0;
        std::printf("one look %.1f ns\n", 1e6 * seconds([&] { for (int i = 0; i < 1000; ++i) sum += f.sample(float(i) * 0.05f, 9).fire; }));
        std::printf("a signature %.1f ns\n", 1e6 * seconds([&] { for (int i = 0; i < 1000; ++i) sum += float(f.signature(float(i) * 0.05f, 9, 40, 30) & 7); }));
        world::NatureFxPlanner fire;
        world::TornadoFxPlanner storm;
        world::NatureAudioPlanner a;
        world::TornadoAudioPlanner b;
        std::printf("fires %.2f us\n", 1e3 * seconds([&] { for (int i = 0; i < 1000; ++i) sum += float(fire.plan(f).size()); }));
        std::printf("whirls %.2f us\n", 1e3 * seconds([&] { for (int i = 0; i < 1000; ++i) sum += float(storm.plan(f, 0.01f, 0.05).size()); }));
        std::printf("sounds %.2f us\n", 1e3 * seconds([&] { for (int i = 0; i < 1000; ++i) sum += float(a.plan(f, 1, 2, 3, 0.01f).size() + b.plan(f, 1, 2, 3, 0.01f).size()); }));
        std::printf("a field of wind %.2f us\n", 1e3 * seconds([&] { for (int i = 0; i < 1000; ++i) sum += float(world::forestWindFieldFromNature(f, 24)->rows); }));
        std::printf("(%g)\n", double(sum));
    }
    if (failed) return 1;
    std::printf("cues are what they were\n");
    return 0;
}
