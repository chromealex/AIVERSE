// Slides of ground, zones where banks wear off, rings on drawn water and maps of its current (engine/fledge/slopes.fdg, zones.fdg, ripples.fdg,
// key_spans.fdg, flow_map.fdg). The digests are those of the C++ before. Prints times with an argument.
#include "engine/core/FixedMath.h"
#include "engine/core/HashPrimitives.h"
#include "engine/core/Random.h"
#include "engine/world/NereidFlowMap.h"
#include "engine/world/NereidRipples.h"
#include "engine/world/TerraWeaveErosionZones.h"
#include "engine/world/TerraWeaveSlopeFailure.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <set>
#include <stdexcept>

using namespace nemi;
using namespace nemi::terraweave;
namespace nw = lib::nereid;
namespace {
int failed = 0;
template <class T> void add(uint64_t& h, const std::vector<T>& list) { h = fnv1a64(reinterpret_cast<const uint8_t*>(list.data()), list.size() * sizeof(T), h); }
void same(const char* what, uint64_t h, uint64_t wanted) {
    std::printf("%s %016llx\n", what, (unsigned long long)h);
    if (h != wanted) std::printf("FAILED %s, expected %016llx\n", what, (unsigned long long)wanted), ++failed;
}
void fail(const char* what) { std::printf("FAILED %s\n", what), ++failed; }
template <class E, class F> void throws(const char* what, const F& f) {
    try {
        f();
    } catch (const E&) { return; }
    fail(what);
}
int between(Random& r, int low, int high) { return low + int(r.below(uint32_t(high - low + 1))); }
Real part(Random& r, int low, int high) { return Real::fromRatio(between(r, low, high), 100); }
template <class F> double seconds(const F& f) {
    double best = 1e9;
    for (int i = 0; i < 15; ++i) {
        const auto t = std::chrono::steady_clock::now();
        f();
        best = std::min(best, std::chrono::duration<double>(std::chrono::steady_clock::now() - t).count());
    }
    return best;
}

EarthworksLayer hills(int spacing, int high, int bedrock) {
    return EarthworksLayer(spacing, [=](int64_t x, int64_t z) {
        const uint64_t h = uint64_t(x / spacing) * 0x9e3779b97f4a7c15ull ^ uint64_t(z / spacing) * 0xc2b2ae3d27d4eb4full;
        return std::max(bedrock, int32_t((h >> 40) % uint32_t(high)));
    }, bedrock);
}
SlopeSoil soilAt(EarthVertex v) {
    const auto a = uint64_t(v.x * 7 + v.z * 13 + 100000);
    return {nw::ShoreSoil(a % 23 == 0 ? 5 : a % 5), uint32_t(a * 37 % 1001), uint32_t(a * 91 % 1001)};
}
uint64_t slides(Random& r) {
    uint64_t h = kFnv64Offset;
    for (int round = 0; round < 150; ++round) {
        const int spacing = between(r, 10, 400);
        const int high = between(r, 1, 1500);
        const int bedrock = round % 5 ? -100 : high / 2;
        auto earth = hills(spacing, high, bedrock);
        SlopeFailureSettings s;
        s.maxSlidesPerTick = uint32_t(round % 4 ? 4096 : between(r, 1, 30));
        s.maxMoveCmPerSlide = uint32_t(between(r, 1, 500));
        s.slopeFactorPermille = uint32_t(between(r, 100, 4000));
        s.waterWeakeningPermille = uint32_t(between(r, 0, 900));
        s.rootStrengthPermille = uint32_t(between(r, 0, 2000));
        std::vector<EarthVertex> changed;
        const int64_t edge = round % 9 ? 0 : (kWorldLimitCm - spacing) / spacing - 5;
        for (int i = between(r, 0, 300); i-- > 0;) {
            const int64_t x = between(r, -20, 5) + edge;
            changed.push_back({x, between(r, -20, 20)});
        }
        for (int tick = 0; tick < 3; ++tick) {
            const auto plan = planSlopeFailures(earth, changed, soilAt, s);
            std::vector<int64_t> all{int64_t(plan.movedVolumeCm3)};
            for (const auto& a : plan.slides) all.insert(all.end(), {a.from.x, a.from.z, a.to.x, a.to.z, a.movedCm, int64_t(a.soil), a.slopePermille, a.criticalPermille});
            for (const auto& e : plan.edits) all.insert(all.end(), {e.vertex.x, e.vertex.z, e.beforeCm, e.afterCm});
            add(h, all);
            (void)applySlopeFailures(earth, changed, soilAt, s);
        }
        add(h, std::vector<uint32_t>{criticalSlopePermille(soilAt({round, 1}), s), slopeReposePermille(nw::ShoreSoil(round % 6))});
    }
    return h;
}

std::string zoneText(Random& r) {
    static const char* soils[] = {"sand", "silt", "loam", "clay", "gravel", "rock"};
    std::string t = "[";
    for (int i = 0, n = between(r, 1, 40); i < n; ++i) {
        t += i ? ",{" : "{";
        const auto number = [&](int low, int high) { return std::to_string(between(r, low, high)) + "." + std::to_string(between(r, 0, 999)); };
        if (r.below(2)) {
            t += "\"x\":" + number(-90, 90);
            t += ",\"z\":" + number(-90, 90);
            t += ",\"radius\":" + number(1, 40);
        } else {
            t += "\"shape\":\"polygon\",\"points\":[";
            for (int k = 0, m = between(r, 3, 12); k < m; ++k) {
                t += k ? ",[" : "[";
                t += number(-90, 90) + ",";
                t += number(-90, 90) + "]";
            }
            t += "]";
        }
        if (r.below(3)) t += std::string(",\"soil\":\"") + soils[r.below(6)] + "\"";
        if (r.below(3)) t += ",\"coefficient\":" + number(0, 9);
        t += "}";
    }
    return t + "]";
}
uint64_t zones(Random& r) {
    uint64_t h = kFnv64Offset;
    for (int round = 0; round < 60; ++round) {
        const auto set = ErosionZoneSet::parse(Json::parse(zoneText(r)));
        std::vector<int32_t> all;
        for (int i = 0; i < 400; ++i) {
            const int x = between(r, -9500, 9500);
            const int z = between(r, -9500, 9500);
            const auto hit = set.at(x, z);
            all.insert(all.end(), {hit.inside, hit.soil ? int32_t(*hit.soil) : -1, int32_t(hit.ratePermille)});
        }
        add(h, all);
    }
    for (const char* bad : {"{}", "[3]", "[{\"x\":1}]", "[{\"x\":1,\"z\":2,\"radius\":0}]", "[{\"points\":[[0,1],[2,3]]}]", "[{\"points\":[[0,1],[2,3],[4]]}]", "[{\"shape\":\"square\"}]",
                            "[{\"x\":1,\"z\":2,\"radius\":1e9}]", "[{\"x\":1,\"z\":2,\"radius\":1,\"soil\":\"mud\"}]", "[{\"x\":1,\"z\":2,\"radius\":1,\"coefficient\":10.5}]",
                            "[{\"x\":1,\"z\":\"a\",\"radius\":1}]"}) {
        try {
            (void)ErosionZoneSet::parse(Json::parse(bad));
            fail(bad);
        } catch (const JsonError& e) {
            const std::string what = e.what();
            add(h, std::vector<char>(what.begin(), what.end()));
        }
    }
    for (int k = 0; k < 6; ++k)
        if (erosionSoilFromName(erosionSoilName(nw::ShoreSoil(k))) != nw::ShoreSoil(k)) fail("names of soils");
    if (erosionSoilFromName("mud") || !ErosionZoneSet::parse(Json()).empty()) fail("no soil, no zones");
    return h;
}

std::vector<nw::WaterPresentationEvent> events(Random& r, int count, uint32_t tick) {
    std::vector<nw::WaterPresentationEvent> out;
    for (int i = 0; i < count; ++i) {
        nw::WaterPresentationEvent e;
        e.source = Entity{r.below(50), 1};
        e.event.water = r.below(20) ? Entity{4 + r.below(4), 1} : kNullEntity;
        e.event.kind = nw::WaterInteractionKind(r.below(5));
        e.event.position.x = part(r, -20000, 20000);
        e.event.position.y = part(r, -100, 100);
        e.event.position.z = part(r, -20000, 20000);
        e.event.radius = part(r, 0, 800);
        e.event.strength = part(r, -50, 2000);
        e.event.tick = r.below(30) ? tick : tick + 1;
        const int way = between(r, 0, 4);
        e.movementDirection = way == 4 ? Vec2{} : Vec2{Real::fromInt(way == 0 ? 1 : way == 1 ? -1 : 0), Real::fromInt(way == 2 ? 1 : way == 3 ? -1 : 0)};
        out.push_back(e);
    }
    return out;
}
void add(uint64_t& h, const world::NereidRippleShaderPacket& p) {
    std::vector<float> all;
    for (const auto& a : p.rings) all.insert(all.end(), {a.x, a.y, a.z, a.w});
    for (const auto& a : p.shapes) all.insert(all.end(), {a.x, a.y, a.z, a.w});
    add(h, all);
}
uint64_t rings(Random& r) {
    uint64_t h = kFnv64Offset;
    world::NereidRippleField field;
    for (uint32_t tick = 1; tick < 220; ++tick) {
        int heard = 0;
        field.ingest(events(r, between(r, 0, tick < 100 ? 4 : 12), tick), tick, [&](const auto&) { ++heard; });
        if (tick == 90) field.setLimit(100), field.setShaderPacketBudget(9);
        if (tick == 110) field.setLimit(256), field.setShaderPacketBudget(16);
        field.setSpatialIndexEnabled(tick % 5 != 0);
        field.advance(float(between(r, 0, 30)) / 100.0f, [&](uint64_t water, double x, double, double z) {
            return Vec3{Real::fromInt(int64_t(water % 5) - 2), Real{}, Real::fromRatio(int64_t(x + z) % 300, 100)};
        });
        field.applyVisualWind(0.1f, [&](double x, double) { return world::NereidVisualWind{x > 150 ? std::nanf("") : 9.0f, -3.0f, 0.4f, 1.5f}; });
        std::vector<double> all{double(heard), double(field.size())};
        for (const auto& a : field.ripples())
            all.insert(all.end(), {double(a.waterId % 1000), double(a.sourceId % 1000), a.x, a.y, a.z, a.age, a.lifetime, a.speed, a.initialRadius, a.amplitude, a.width, double(int(a.kind))});
        const auto source = field.selectionSource(3.5, -7.25);
        all.push_back(source ? double(source->events.size()) : -1);
        if (source)
            for (size_t i = 0; i < source->events.size(); ++i) {
                for (float v : source->events[i].ring) all.push_back(v);
                for (float v : source->events[i].shape) all.push_back(v);
                all.insert(all.end(), {double(source->events[i].body[0]), double(source->events[i].body[1]), source->exact[i].x, source->exact[i].z, source->exact[i].radius});
            }
        add(h, all);
        for (int i = 0; i < 20; ++i) {
            const uint64_t water = Entity{4 + r.below(5), 1}.packed() + 1;
            const double x = between(r, -220, 220), z = between(r, -220, 220), wide = between(r, 0, 90);
            const size_t most = size_t(between(r, 0, 20));
            const auto p = field.shaderPacketForTile(water, 3.5, -7.25, x, x + wide, z, z + 30, most);
            const auto n = field.lastQueryStats();
            add(h, p);
            add(h, std::vector<size_t>{n.exactCandidates, n.selected, n.indexed, n.rebuild});
            const auto q = field.selectionQuery(source, water, 3.5, -7.25, x, x + wide, z, z + 30, most);
            const auto d = render::resolveDeferredRipplePacket(q);
            for (size_t k = 0; k < 16; ++k) add(h, std::vector<float>(d.rings[k].begin(), d.rings[k].end())), add(h, std::vector<float>(d.shapes[k].begin(), d.shapes[k].end()));
            add(h, field.shaderPacket(water, 3.5, -7.25, x, z));
        }
    }
    return h;
}

uint64_t flows(Random& r) {
    uint64_t h = kFnv64Offset;
    for (int round = 0; round < 120; ++round) {
        nw::WaterBodyComponent body;
        body.footprint = nw::WaterFootprint(r.below(3));
        body.center.x = part(r, -9000, 9000), body.center.z = part(r, -9000, 9000);
        body.halfExtents.x = part(r, 100, 6000), body.halfExtents.y = part(r, 100, 6000), body.radius = part(r, 100, 6000);
        body.flow.x = part(r, -300, 300), body.flow.y = part(r, -20, 20), body.flow.z = part(r, -300, 300);
        nw::WaterGeometryComponent shape;
        shape.kind = round % 3 ? nw::WaterGeometryKind::RiverSpline : nw::WaterGeometryKind::Polygon;
        const int n = between(r, 3, 9);
        for (int i = 0; i < n; ++i) {
            const Real a = Real::fromRatio(i, n), far = part(r, 1500, 4000);
            shape.points.push_back({fxCosTurns(a) * far, fxSinTurns(a) * far, part(r, 100, 900)});
        }
        shape.enabled = r.below(8) != 0;
        nw::WaterRiverGradeComponent grade;
        grade.origin = {part(r, -900, 900), part(r, -900, 900)}, grade.risePerMetre = {part(r, -5, 5), part(r, -5, 5)};
        grade.automaticCurrent = r.below(3) != 0, grade.enabled = r.below(8) != 0;
        nw::WaterCurrentFieldComponent currents;
        for (int i = 0; i < n; ++i) currents.nodes.push_back({part(r, -300, 300), part(r, -100, 100), part(r, -100, 100)});
        nw::WaterVortexFieldComponent eddies;
        for (int i = between(r, 1, 5); i-- > 0;) eddies.vortices.push_back({{part(r, -3000, 3000), part(r, -3000, 3000)}, part(r, 300, 2000), part(r, -400, 400), part(r, -200, 200)});
        world::NereidFlowMapSource source{body, r.below(3) ? &shape : nullptr, r.below(2) ? &grade : nullptr, r.below(2) ? &currents : nullptr, r.below(2) ? &eddies : nullptr, 0.7f, 1.5f, {}};
        if (r.below(3) == 0) source.resolve = [](Vec3 at, Vec3 flow) { return Vec3{flow.x + at.z * Real::fromRatio(1, 50), flow.y, flow.z - at.y}; };
        world::NereidFlowMapOptions options;
        options.cellMetres = double(between(r, 5, 90)) / 16, options.maxDimension = uint32_t(between(r, 2, 80)), options.maxTexels = size_t(between(r, 4, 3000));
        if (r.below(4)) options.infinitePatch = world::NereidFlowBounds{-31.5, 12.25, 40, 90.125};
        const auto map = world::buildNereidFlowMap(source, options);
        std::vector<float> all{float(map.minX), float(map.minZ), float(map.cellMetres), float(map.width), float(map.height)};
        for (const auto& t : map.texels) all.insert(all.end(), {t.x, t.y, t.z, t.w});
        for (int i = 0; i < 20; ++i) {
            const double x = double(between(r, -9000, 9000)) / 100;
            const auto t = map.sample(x, double(between(r, -9000, 9000)) / 100);
            all.insert(all.end(), {t.x, t.y, t.z, t.w});
        }
        const auto t = map.rect(5, 7);
        all.insert(all.end(), {t.x, t.y, t.z, t.w});
        add(h, all);
    }
    return h;
}
} // namespace

int main(int argc, char**) {
    Random r(11);
    const uint64_t a = slides(r), b = zones(r), c = rings(r), d = flows(r);
    same("slides", a, 0xacf706da812986de), same("zones", b, 0x34deff1cd8861fb9), same("rings", c, 0xb0081737408a8ac4), same("flows", d, 0xfbcfad4b7140ced6);
    const auto earth = hills(100, 900, -500);
    throws<std::runtime_error>("the soil's own error", [&] { (void)planSlopeFailures(earth, {{0, 0}}, [](EarthVertex) -> SlopeSoil { throw std::runtime_error("no soil"); }); });
    throws<std::out_of_range>("a corner out of the world", [&] { (void)planSlopeFailures(earth, {{INT64_MAX, 0}}, soilAt); });
    throws<std::invalid_argument>("soil too wet", [&] { (void)planSlopeFailures(earth, {{0, 0}}, [](EarthVertex) { return SlopeSoil{nw::ShoreSoil::Sand, 1001, 0}; }); });
    if (argc > 1) {
        std::vector<EarthVertex> many, few{{3, 4}, {3, 5}, {4, 4}};
        for (int z = 0; z < 128; ++z) for (int x = 0; x < 128; ++x) many.push_back({x, z});
        std::printf("slides of 16384 corners %.1f us\n", 1e6 * seconds([&] { (void)planSlopeFailures(earth, many, soilAt); }));
        std::printf("slides of 3 corners %.2f us\n", 1e4 * seconds([&] { for (int i = 0; i < 100; ++i) (void)planSlopeFailures(earth, few, soilAt); }));
        const Json text = Json::parse(zoneText(r));
        const auto set = ErosionZoneSet::parse(text);
        std::printf("zones read %.1f us\n", 1e6 * seconds([&] { (void)ErosionZoneSet::parse(text); }));
        int inside = 0;
        float seen = 0;
        std::printf("a place in %zu zones %.1f ns\n", size_t(text.size()), 1e6 * seconds([&] { for (int i = 0; i < 1000; ++i) inside += set.at(i * 7 - 3000, 100).inside; }));
        for (int count : {12, 256}) {
            world::NereidRippleField field;
            auto e = events(r, 1000, 1);
            e.resize(size_t(count) * 3 / 2);
            field.setLimit(size_t(count));
            field.ingest(e, 1);
            const uint64_t water = Entity{5, 1}.packed() + 1;
            std::printf("rings %zu: a tile %.1f ns", field.size(), 1e6 * seconds([&] { for (int i = 0; i < 1000; ++i) seen += field.shaderPacketForTile(water, 0, 0, i % 40 * 10 - 200, i % 40 * 10 - 190, i / 40 * 16 - 200, i / 40 * 16 - 184).rings[0].x; }));
            std::printf(", all %.1f ns", 1e6 * seconds([&] { for (int i = 0; i < 1000; ++i) seen += field.shaderPacket(water, 0, 0, i % 40, 0).rings[0].x; }));
            std::printf(", grow and one tile %.2f us", 1e4 * seconds([&] { for (int i = 0; i < 100; ++i) { field.advance(1e-5f); field.applyVisualWind(1e-5f, 3, 4, 0.5f, 1); seen += field.shaderPacketForTile(water, 0, 0, 0, 10, 0, 10).rings[0].x; } }));
            std::printf(", for the card %.2f us\n", 1e4 * seconds([&] { for (int i = 0; i < 100; ++i) seen += field.selectionSource(0, 0) ? 1 : 0; }));
        }
        std::printf("events %.1f us\n", 1e6 * seconds([&] { world::NereidRippleField field; field.ingest(events(r, 256, 1), 1); }));
        nw::WaterBodyComponent body;
        body.halfExtents = {Real::fromInt(120), Real::fromInt(120)};
        nw::WaterGeometryComponent shape;
        shape.kind = nw::WaterGeometryKind::RiverSpline;
        nw::WaterCurrentFieldComponent currents;
        for (int i = 0; i < 8; ++i) shape.points.push_back({Real::fromInt(i * 30 - 100), Real::fromInt(i % 2 * 60), Real::fromInt(12)}), currents.nodes.push_back({Real::fromInt(2), {}, {}});
        nw::WaterRiverGradeComponent grade;
        grade.risePerMetre = {Real::fromRatio(-1, 50), {}};
        world::NereidFlowMapSource source{body, nullptr, nullptr, nullptr, nullptr, 0.5f, 1, {}};
        std::printf("current of a lake %.1f us\n", 1e6 * seconds([&] { (void)world::buildNereidFlowMap(source); }));
        source.geometry = &shape, source.grade = &grade, source.currents = &currents;
        std::printf("current of a river %.1f us\n", 1e6 * seconds([&] { (void)world::buildNereidFlowMap(source); }));
        if (inside < 0 || seen == 1) std::printf(" ");
    }
    if (failed) return 1;
    std::printf("banks and water do what they did\n");
    return 0;
}
