// GPU-TWIN: exempt — copies a few sources into the field; the field itself has GpuHeat.h.
#include "HeatEcs.h"
#include "engine/data/SectionReader.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace aiverse::heat {
namespace {
float real(Real v) { return float(v.toDouble()); }

} // namespace

void stepHeat(World& world, const HeatClimate& climate) {
    const World& read = world;
    std::vector<std::pair<Entity, HeatSource>> sources;
    read.eachExistingConst<HeatSource>([&](Entity e, const HeatSource& s) {
        if (!s.enabled || !read.alive(e)) return;
        HeatSource here = s;
        if (const auto* t = read.tryGetConst<Transform>(e)) { here.at.x = here.at.x + t->pos.x; here.at.y = here.at.y + t->pos.y; here.at.z = here.at.z + t->pos.z; }
        sources.push_back({e, here});
    });
    std::sort(sources.begin(), sources.end(), [](const auto& a, const auto& b) { return a.first.packed() < b.first.packed(); });
    world.each<HeatVolume>([&](Entity, HeatVolume& v) {
        HeatField& f = v.field;
        const float cell = f.config().cell;
        if (float kelvin; v.climate && climate && climate(read, v.origin, kelvin)) f.setAmbient(kelvin);
        else f.calm();
        for (const auto& [e, s] : sources) f.air({{real(s.at.x - v.origin.x) / cell, real(s.at.y - v.origin.y) / cell, real(s.at.z - v.origin.z) / cell}, real(s.radius) / cell, real(s.kelvin), real(s.wind)});
        const HeatReport r = f.step();
        v.melted += uint64_t(r.melted); v.frozen += uint64_t(r.frozen); v.boiled += uint64_t(r.boiled);
    });
}
void installHeat(Simulation& sim, HeatClimate climate) {
    sim.registerPersistentComponent<HeatVolume>("heat.volume", 1);
    sim.registerPersistentComponent<HeatSource>("heat.source", 1);
    sim.addSystem(SystemAccess::named("heat.step").read<HeatSource, Transform>().write<HeatVolume>(), [climate = std::move(climate)](Simulation& s) { stepHeat(s.world(), climate); });
}

HeatScene parseHeat(const Json& j, uint32_t tickRate, const std::string& path) {
    HeatScene scene;
    if (j.isNull()) return scene;
    const SectionReader root{path};
    root.keys(j, {"volumes", "sources"});
    constexpr double kZero = 273.15;
    int i = 0;
    for (const Json& v : j["volumes"].items()) {
        const SectionReader r{path + ".volumes[" + std::to_string(i++) + "]"};
        r.keys(v, {"at", "size", "cell", "ambient", "speed", "climate", "walls", "ground", "drains", "airExchange", "matter"});
        HeatConfig c;
        const Vec3 size = r.point(v, "size", true);
        c.cell = float(r.number(v, "cell", .25, .02, 5));
        c.size = {int(std::ceil(real(size.x) / c.cell - 1e-3f)), int(std::ceil(real(size.y) / c.cell - 1e-3f)), int(std::ceil(real(size.z) / c.cell - 1e-3f))};
        c.ambient = float(r.number(v, "ambient", 20, -270, 3700) + kZero);
        c.speed = float(r.number(v, "speed", 60, .01, 100000));
        c.airExchange = float(r.number(v, "airExchange", 12, 0, 1000));
        c.warmGround = v.getBool("ground");
        c.drains = v.getBool("drains");
        c.seconds = 1.f / float(std::max(1u, tickRate));
        HeatVolume volume;
        try { volume.field = HeatField(c); } catch (const std::invalid_argument& e) { r.fail(e.what()); }
        volume.origin = r.point(v, "at", false);
        volume.climate = v.getBool("climate");
        volume.walls = v.getBool("walls");
        int k = 0;
        for (const Json& m : v["matter"].items()) {
            const SectionReader q{r.path + ".matter[" + std::to_string(k++) + "]"};
            q.keys(m, {"is", "at", "size", "temperature"});
            const Vec3 at = q.point(m, "at", false), box = q.point(m, "size", true);
            const auto cells = [&](Real a) { return int(std::lround(real(a) / c.cell)); };
            const std::array<int, 3> from{cells(at.x), cells(at.y), cells(at.z)}, to{cells(at.x + box.x), cells(at.y + box.y), cells(at.z + box.z)};
            if (!volume.field.box(from, {std::max(1, to[0] - from[0]), std::max(1, to[1] - from[1]), std::max(1, to[2] - from[2])}, m.getStr("is"), float(q.number(m, "temperature", double(c.ambient) - kZero, -273, 3700) + kZero))) {
                std::string all;
                for (const auto& x : materials()) all += (all.empty() ? "" : ", ") + std::string(x.name);
                q.fail("is: expected one of water, air, " + all);
            }
        }
        scene.volumes.push_back(std::move(volume));
    }
    i = 0;
    for (const Json& s : j["sources"].items()) {
        const SectionReader r{path + ".sources[" + std::to_string(i++) + "]"};
        r.keys(s, {"at", "radius", "temperature", "wind", "enabled"});
        HeatSource source;
        source.at = r.point(s, "at", false);
        const auto fixed = [](double v) { return Json::number(v, 4).fx(); };
        source.radius = fixed(r.number(s, "radius", 1, .01, 1000));
        source.kelvin = fixed(r.number(s, "temperature", 900, -273, 3700) + kZero);
        source.wind = fixed(r.number(s, "wind", 6, 0, 100));
        source.enabled = s.getBool("enabled", true);
        scene.sources.push_back(source);
    }
    if (scene.volumes.size() > 16 || scene.sources.size() > 256) root.fail("at most 16 volumes and 256 sources");
    return scene;
}
void spawnHeat(Simulation& sim, HeatScene scene) {
    for (auto& v : scene.volumes) sim.world().add<HeatVolume>(sim.world().create(), std::move(v));
    for (auto& s : scene.sources) sim.world().add<HeatSource>(sim.world().create(), s);
}

} // namespace aiverse::heat
