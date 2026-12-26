// GPU-TWIN: exempt — a few prints per walker, each on the ground the one before left; the slopes have GpuGround.h.
#include "GroundEcs.h"
#include "engine/data/SectionReader.h"
#include <algorithm>
#include <cmath>

namespace aiverse::ground {
namespace {
constexpr float kGravity = 9.81f;
float real(Real v) { return float(v.toDouble()); }

struct Place { float x, z; };
bool over(const GroundVolume& v, Vec3 p, Place& at) {
    const auto& c = v.field.config();
    at = {real(p.x - v.origin.x), real(p.z - v.origin.z)};
    const float y = real(p.y - v.origin.y);
    return at.x >= 0 && at.z >= 0 && at.x < float(c.size[0]) * c.cell && at.z < float(c.size[1]) * c.cell && y > -1 && y < c.depth + 1.5f;
}
void walk(GroundVolume& v, GroundWalker& w, Vec3 now) {
    const auto& l = w.load;
    if (!w.known) { w.last = now; w.known = true; return; }
    const float dx = real(now.x - w.last.x), dz = real(now.z - w.last.z), way = std::sqrt(dx * dx + dz * dz);
    if (way > 6) { w.last = now; return; }                    // it was carried or thrown: no prints on the way
    const float step = l.kind == GroundLoad::Feet ? l.stride : std::max(v.field.config().cell, l.kind == GroundLoad::Wheels ? l.radius * .25f : l.length * .1f);
    if (!(way >= step)) return;
    const float fx = dx / way, fz = dz / way;
    const Place from{real(w.last.x - v.origin.x), real(w.last.z - v.origin.z)};
    const int n = std::min(64, int(way / step));
    float sink = 0;
    for (int i = 1; i <= n; ++i) {
        const float x = from.x + fx * step * float(i), z = from.z + fz * step * float(i);
        const auto press = [&](float ahead, float aside, GroundTool t) {
            t.at = {x + fx * ahead + fz * aside, z + fz * ahead - fx * aside};
            t.along = {fx, fz};
            sink = std::max(sink, v.field.press(t).sink);
        };
        const float half = l.gauge / 2, all = l.mass * kGravity;
        switch (l.kind) {
        case GroundLoad::Feet: press(0, w.left ? -half : half, {.shape = GroundTool::Foot, .width = l.width, .length = l.length, .load = all}); w.left = !w.left; break;
        case GroundLoad::Wheels: for (const float side : {-half, half}) for (const float ahead : {-l.length / 2, l.length / 2}) press(ahead, side, {.shape = GroundTool::Wheel, .width = l.width, .radius = l.radius, .load = all / 4}); break;
        case GroundLoad::Tracks: for (const float side : {-half, half}) press(0, side, {.shape = GroundTool::Box, .width = l.width, .length = l.length, .load = all / 2}); break;
        case GroundLoad::Belly: press(0, 0, {.shape = GroundTool::Foot, .width = l.width, .length = l.length, .load = all}); break;
        case GroundLoad::None: return;
        }
        ++w.prints;
    }
    w.sink = sink;
    const Real done = Real::fromInt(n) * Json::number(double(step), 6).fx();
    const Real part = done / Json::number(double(way), 6).fx();
    w.last.x = w.last.x + (now.x - w.last.x) * part; w.last.z = w.last.z + (now.z - w.last.z) * part; w.last.y = now.y;
}
} // namespace

void stepGround(World& world, uint32_t tickRate) {
    if (!world.countExisting<GroundVolume>()) return;
    std::vector<std::pair<Entity, GroundVolume*>> fields;
    world.each<GroundVolume>([&](Entity e, GroundVolume& v) { fields.push_back({e, &v}); });
    std::vector<std::tuple<Entity, GroundWalker*, Vec3>> walkers;
    world.each<GroundWalker, Transform>([&](Entity e, GroundWalker& w, Transform& t) { if (w.load.kind != GroundLoad::None) walkers.push_back({e, &w, t.pos}); });
    const auto first = [](const auto& a, const auto& b) { return std::get<0>(a).packed() < std::get<0>(b).packed(); };
    std::sort(fields.begin(), fields.end(), first);
    std::sort(walkers.begin(), walkers.end(), first);
    std::vector<std::vector<SoftPress>> kicks(fields.size());
    for (auto& [e, w, pos] : walkers) {
        Place at{};
        size_t i = 0;
        while (i < fields.size() && !over(*fields[i].second, pos, at)) ++i;
        if (i == fields.size()) { w->known = false; w->sink = 0; continue; }
        walk(*fields[i].second, *w, pos);
        const float r = std::max(.12f, w->load.gauge / 2 + w->load.width);
        kicks[i].push_back({.shape = SoftPress::Ball, .at = {at.x, fields[i].second->field.heightAt(at.x, at.z) + r, at.z}, .half = {r, r, r}});
    }
    std::vector<std::pair<Entity, GroundBody*>> bodies;
    world.each<GroundBody>([&](Entity e, GroundBody& b) { bodies.push_back({e, &b}); });
    std::sort(bodies.begin(), bodies.end(), first);
    for (auto& [e, b] : bodies) for (size_t i = 0; i < fields.size(); ++i) if (fields[i].first == b->field) {
        b->body.step(1.f / float(std::max(1u, tickRate)), &fields[i].second->field, kicks[i]);
        break;
    }
    for (auto& [e, v] : fields) v->field.step();
}
void installGround(Simulation& sim) {
    sim.registerPersistentComponent<GroundVolume>("ground.volume", 1);
    sim.registerPersistentComponent<GroundBody>("ground.body", 1);
    sim.registerPersistentComponent<GroundWalker>("ground.walker", 1);
    sim.addSystem(SystemAccess::named("ground.step").read<Transform>().write<GroundVolume, GroundBody, GroundWalker>(), [](Simulation& s) { stepGround(s.world(), s.tickRate()); });
}
bool groundHeight(const World& world, float x, float z, float& height) {
    bool found = false;
    world.eachExistingConst<GroundVolume>([&](Entity, const GroundVolume& v) {
        const auto& c = v.field.config();
        const float lx = x - real(v.origin.x), lz = z - real(v.origin.z);
        if (lx < 0 || lz < 0 || lx >= float(c.size[0]) * c.cell || lz >= float(c.size[1]) * c.cell) return;
        const float h = real(v.origin.y) + v.field.heightAt(lx, lz);
        height = found ? std::max(height, h) : h;
        found = true;
    });
    return found;
}

GroundScene parseGround(const Json& j, const std::string& path) {
    GroundScene scene;
    if (j.isNull()) return scene;
    const SectionReader root{path};
    root.keys(j, {"fields", "loads"});
    const auto pair = [](const SectionReader& r, const Json& o, const char* key, double low) {
        const Json& v = o[key];
        if (!v.isArray() || v.size() != 2 || !v[0].isNumber() || !v[1].isNumber() || !(v[0].toDouble() >= low && v[1].toDouble() >= low && v[0].toDouble() <= 1000 && v[1].toDouble() <= 1000)) r.fail(std::string(key) + ": expected [x, z] in metres");
        return std::array<double, 2>{v[0].toDouble(), v[1].toDouble()};
    };
    const auto names = [](const auto& list) { std::string all; for (const auto& m : list) all += (all.empty() ? "" : ", ") + std::string(m.name); return all; };
    size_t bodies = 0;
    for (const Json& v : j["fields"].items()) {
        const auto r = root.at("fields", scene.fields.size());
        r.keys(v, {"at", "size", "is", "depth", "cell", "heaps", "bodies"});
        GroundConfig c;
        c.cell = float(r.number(v, "cell", .1, .01, 1));
        const auto size = pair(r, v, "size", .01);
        for (size_t i = 0; i < 2; ++i) c.size[i] = std::max(1, int(std::ceil(size[i] / double(c.cell) - 1e-3)));
        c.material = v.getStr("is", "snow");
        if (findMaterial(c.material) < 0) r.fail("is: expected one of " + names(materials()));
        c.depth = float(r.number(v, "depth", .4, 0, double(kMaxDepth)));
        GroundScene::Field f;
        try { f.volume.field = GroundField(c); } catch (const std::invalid_argument& e) { r.fail(e.what()); }
        f.volume.origin = r.point(v, "at", false);
        size_t i = 0;
        for (const Json& h : v["heaps"].items()) {
            const auto q = r.at("heaps", i++);
            q.keys(h, {"at", "radius", "height"});
            const auto at = pair(q, h, "at", -1000);
            f.volume.field.heap(float(at[0]), float(at[1]), float(q.number(h, "radius", 1, .05, 500)), float(q.number(h, "height", .5, -double(kMaxDepth), double(kMaxDepth))));
        }
        i = 0;
        for (const Json& b : v["bodies"].items()) {
            const auto q = r.at("bodies", i++);
            q.keys(b, {"is", "at", "size", "cells"});
            SoftBodyConfig s;
            s.material = b.getStr("is", "jelly");
            if (findSoftMaterial(s.material) < 0) q.fail("is: expected one of " + names(softMaterials()));
            const auto at = q.triple(b, "at", false), box = q.triple(b, "size", true);
            for (size_t k = 0; k < 3; ++k) { s.at[k] = float(at[k]); s.size[k] = float(box[k]); }
            if (!b["cells"].isNull()) { const auto n = q.triple(b, "cells", true); for (size_t k = 0; k < 3; ++k) s.cells[k] = int(n[k]); }
            try { f.bodies.emplace_back(s); } catch (const std::invalid_argument& e) { q.fail(e.what()); }
            ++bodies;
        }
        scene.fields.push_back(std::move(f));
    }
    if (scene.fields.size() > 16 || bodies > 64) root.fail("at most 16 fields and 64 bodies");
    if (!j["loads"].isNull() && !j["loads"].isObject()) root.fail("loads: expected {type: load}");
    for (const auto& [type, v] : j["loads"].members()) {
        const SectionReader r{path + ".loads." + type};
        r.keys(v, {"kind", "mass", "width", "length", "gauge", "stride", "radius"});
        GroundLoad l;
        const std::string kind = v.getStr("kind", "feet");
        if (kind == "feet") l = {};
        else if (kind == "wheels") l = {.kind = GroundLoad::Wheels, .mass = 1500, .width = .22f, .length = 2.6f, .gauge = 1.6f};
        else if (kind == "tracks") l = {.kind = GroundLoad::Tracks, .mass = 30000, .width = .5f, .length = 4, .gauge = 2.5f};
        else if (kind == "belly") l = {.kind = GroundLoad::Belly, .mass = 300, .width = .8f, .length = 1.6f, .gauge = 0};
        else if (kind == "none") l.kind = GroundLoad::None;
        else r.fail("kind: expected feet, wheels, tracks, belly or none");
        l.mass = float(r.number(v, "mass", double(l.mass), .01, 1e7));
        l.width = float(r.number(v, "width", double(l.width), .01, 20)); l.length = float(r.number(v, "length", double(l.length), .01, 40));
        l.gauge = float(r.number(v, "gauge", double(l.gauge), 0, 40)); l.stride = float(r.number(v, "stride", double(l.stride), .05, 20)); l.radius = float(r.number(v, "radius", double(l.radius), .02, 10));
        scene.loads[type] = l;
    }
    return scene;
}
void spawnGround(Simulation& sim, GroundScene& scene) {
    for (auto& f : scene.fields) {
        const Entity e = sim.world().create();
        sim.world().add<GroundVolume>(e, std::move(f.volume));
        for (auto& b : f.bodies) sim.world().add<GroundBody>(sim.world().create(), GroundBody{std::move(b), e});
    }
}

} // namespace aiverse::ground
