// Houses, structures of games, buildings with rooms and bridges (engine/fledge/house_*.fdg, box_house.fdg) against digests of the C++ they come from.
#include <engine/toolkit/BridgeGenerator.h>
#include <engine/toolkit/BuildingFeatureGenerator.h>

#include <cstdio>
#include <functional>

using namespace nemi;
using namespace nemi::lib::systems;

namespace {

int failed = 0;

void expect(const char* what, uint64_t got, uint64_t wanted) {
    if (got == wanted) return;
    std::printf("%s: 0x%016llx, expected 0x%016llx\n", what, (unsigned long long)got, (unsigned long long)wanted);
    ++failed;
}

struct Digest {
    uint64_t h = 1469598103934665603ull;
    void add(uint64_t v) {
        for (int i = 0; i < 8; ++i) h = (h ^ (v >> (i * 8) & 255)) * 1099511628211ull;
    }
    void add(const std::string& s) {
        for (char c : s) h = (h ^ uint8_t(c)) * 1099511628211ull;
        add(uint64_t(s.size()));
    }
    void add(Real v) { add(uint64_t(int64_t(v.toDouble() * 65536.0))); }
    void add(const Vec3& v) { add(v.x), add(v.y), add(v.z); }
    void add(const BuildingBox& b) { add(b.min), add(b.max); }
    // To a quarter of a millimetre and moved off the middle between two steps: sines differ in their last bit from one system to the next.
    void near(float v) { add(uint64_t(int64_t(std::floor(double(v) * 256.0 + 0.3711)))); }
    void add(const StyledMesh& m) {
        add(uint64_t(m.vertices.size()));
        for (const auto& p : m.parts) {
            add(uint64_t(p.material)), add(uint64_t(p.indices.size()));
            for (uint32_t i : p.indices) add(uint64_t(i));
        }
        for (const auto& s : m.materials) add(s.id), near(s.color[0]);
        for (float v : m.boundsMin) near(v);
        for (float v : m.boundsMax) near(v);
        double all[8]{};
        for (const auto& v : m.vertices) {
            for (int k = 0; k < 3; ++k) all[k] += v.pos[k], all[3 + k] += v.nrm[k];
            all[6] += v.uv[0], all[7] += v.uv[1];
        }
        if (!m.vertices.empty())
            for (double v : all) near(float(v / double(m.vertices.size())));
    }
    void add(const StyledStructure& s) {
        add(s.mesh), add(s.fitError);
        for (const auto& b : s.boxes) add(b);
        for (const auto& g : s.gates) add(g);
        for (const auto& l : s.visualLods) add(uint64_t(l.detailLevel)), add(l.mesh);
    }
};

struct Chance {
    uint32_t r = 977;
    int below(int n) { r = r * 1664525u + 1013904223u; return int((r >> 8) % uint32_t(n)); }
    float from(float a, float b) { const int q = below(1001); return a + (b - a) * float(q) / 1000.f; }
    Real tenths(int a, int b) { const int q = below(b - a + 1); return Real::fromRatio(a + q, 10); }
};

BuildingStyle style(Chance& c) {
    BuildingStyle s;
    s.id = "test";
    for (int i = 0; i < 12; ++i) {
        StyleMaterial m;
        m.id = "m" + std::to_string(i);
        m.color = {float(i) * 0.05f, 0.5f, 0.25f};
        if (i > 9) m.emissive = {1, 1, 0.5f};
        s.materials.push_back(m);
    }
    s.palettes = {{{0, {1, 0, 0}}, {10, {0, 1, 0}}}, {{1, {0, 0, 1}}}};
    s.shell = 0, s.interior = 1, s.roof = 2;
    s.panels.material = 3, s.panels.accent = 4, s.panels.accentChance = 0.2f, s.panels.width = c.from(1, 3);
    s.base.material = 5;
    s.band.material = 6, s.band.light = {10, 0.06f, 0.7f};
    s.corners.material = 7, s.corners.chamfer = c.below(2) ? 0.2f : 0.f;
    s.window.frame = 6, s.window.glass = 8, s.window.lit = 11, s.window.litChance = 0.3f;
    s.door.frame = 6, s.door.canopy = 7, s.door.light = {10, 0.1f, 1};
    s.parapet.material = 5;
    s.roofBlocks.material = 3, s.roofBlocks.min = 1, s.roofBlocks.max = 2;
    for (int k = 0; k < 5; ++k) {
        BuildingStyleProp p;
        p.kind = BuildingStyleProp::Kind(k), p.material = 9, p.min = 0, p.max = 2;
        s.props.push_back(p);
    }
    auto& m = s.structure;
    m.hull = 0, m.plate = 3, m.team = 4, m.dark = 5, m.pad = 6, m.glow = 10, m.beacon = 11, m.exhaust = 7, m.window = 8;
    for (int k = 0; k < 15; ++k) {
        StructureKind q;
        q.id = "k" + std::to_string(k), q.body = StructureBody(k), q.doors = uint32_t(1 + k % 2);
        s.structures.push_back(q);
    }
    return s;
}

} // namespace

int main() {
    Chance c;
    const BuildingStyle look = style(c);
    Digest plans, outsides, hulls, rooms, graphs, bridges;
    for (int i = 0; i < 60; ++i) {
        BuildingDef d;
        d.width = c.tenths(75, 260), d.depth = c.tenths(80, 260), d.floors = uint32_t(1 + c.below(6)), d.partition = c.below(3) != 0, d.roof = c.below(4) != 0;
        const uint64_t seed = uint64_t(c.below(1 << 20)) << (i % 40);
        const uint32_t yaw = uint32_t(c.below(4));
        const Vec3 at{c.tenths(0, 500), c.tenths(0, 50), c.tenths(0, 500)};
        plans.add(uint64_t(valid(d)));
        if (const auto p = generateBuilding(d, seed, at, yaw)) {
            for (const auto& b : p->boxes) plans.add(b);
            for (const auto& o : p->openings) plans.add(o.hole), plans.add(uint64_t(o.floor * 8 + o.side * 2 + o.door));
            for (const auto& s : p->lootSpots) plans.add(s);
            for (const auto& s : p->stairs) plans.add(s.first), plans.add(s.second);
            for (const auto& s : p->stairHalls) plans.add(s.first), plans.add(s.second);
            plans.add(p->door), plans.add(p->doorOutside), plans.add(uint64_t(p->doorSide));
        }
        if (i % 3 == 0) outsides.add(dressBuilding(d, look, seed, at, yaw));
    }
    for (int i = 0; i < 30; ++i) {
        const std::string kind = "k" + std::to_string(i % 15);
        const Vec3 at{c.tenths(0, 500), Real{}, c.tenths(0, 500)};
        const StructureSize size = i % 2 ? StructureSize{c.from(18, 30), c.from(8, 14), c.from(16, 26)} : StructureSize{};
        const uint64_t seed = uint64_t(c.below(1 << 20));
        const uint32_t yaw = uint32_t(i % 4);
        BuildingGenerationOptions opts;
        opts.detail = i % 5 == 4 ? BuildingDetailMode::Strata : BuildingDetailMode::Standard;
        auto s = dressStructure(look, kind, seed, at, yaw, size, opts);
        if (i % 6 == 0) generateStructureVisualLods(look, kind, seed, at, yaw, size, s, opts);
        hulls.add(s);
    }
    for (int i = 0; i < 24; ++i) {
        FunctionalBuildingRecipe r;
        r.width = c.from(12, 30), r.depth = c.from(12, 26), r.floors = uint32_t(1 + i % 3), r.height = float(r.floors) * 3.6f + 0.52f, r.seed = uint64_t(i) << 30;
        r.roomsX = uint32_t(1 + c.below(2)), r.roomsZ = uint32_t(1 + c.below(2));
        r.interiorProfile = BuildingInteriorProfile(i % 6), r.furnitureDensity = 3, r.interiorLighting = r.interiorDecor = i % 6 != 0;
        BuildingFeature door, window, stairs;
        window.kind = BuildingFeatureKind::Window, window.side = BuildingFeatureSide::Left, window.count = 2, window.height = 1.2f, window.width = 1.1f;
        stairs.kind = BuildingFeatureKind::Stairs, stairs.width = 2.8f, stairs.depth = 6.f;
        r.features = {door, window};
        if (r.floors > 1) r.features.push_back(stairs);
        const std::string wrong = validateFunctionalRecipe(r);
        const auto graph = buildFunctionalStructureGraph(r);
        graphs.add(wrong), graphs.add(graph.error), graphs.add(uint64_t(graph.solids.size())), graphs.add(uint64_t(graph.furniture.size()));
        for (const auto& s : graph.solids) graphs.near(s.x0), graphs.near(s.y1), graphs.near(s.z1), graphs.add(uint64_t(s.part));
        for (const auto& s : graph.sockets) graphs.add(s.id), graphs.near(s.x);
        auto b = generateFunctionalBuilding(look, r, {}, uint32_t(i % 4), i % 2 == 0, true, uint32_t(i % 4));
        if (i % 4 == 0) generateFunctionalBuildingVisualLods(look, r, b, {}, uint32_t(i % 4), true);
        rooms.add(b.error), rooms.add(b.building), rooms.add(uint64_t(b.anchors.size()));
        for (const auto& a : b.anchors) rooms.add(a.socketId), rooms.add(a.outside);
    }
    for (int i = 0; i < 32; ++i) {
        BridgeSpec s;
        s.scheme = BridgeScheme(i % 16), s.material = BridgeMaterialSystem(c.below(5)), s.length = c.from(24, 160), s.width = c.from(6, 18), s.deckHeight = c.from(5, 14);
        s.openFraction = c.from(0, 1), s.seed = uint64_t(c.below(1000)) << 33, s.detail = i % 3 ? BuildingDetailMode::Standard : BuildingDetailMode::Strata;
        const Vec3 at{c.tenths(0, 500), Real{}, c.tenths(0, 500)};
        auto b = generateBridge(look, s, at, uint32_t(i % 4));
        if (i % 5 == 0) generateBridgeVisualLods(look, s, b, at, uint32_t(i % 4));
        bridges.add(b.error), bridges.add(b.structure), bridges.add(uint64_t(b.trafficPassable)), bridges.near(b.clearNavigationHeight);
        for (const auto& p : b.piers) bridges.near(p.x), bridges.near(p.topY);
        for (const auto& p : b.pontoons) bridges.near(p.x), bridges.near(p.draft);
    }
    buildingStyleDetail::Mesher boxes(2);
    boxes.box(0, 0, 0, 0, 1, 2, 3), boxes.box(1, -1, 0, 0, 1, 2, 3, 5), boxes.box(1, 0, 0, 0, 0, 1, 1);
    Digest box;
    for (const auto& v : boxes.v) for (float x : v.pos) box.near(x);
    for (const auto& v : boxes.v) box.near(v.uv[0]), box.near(v.uv[1]), box.near(v.nrm[0]);
    for (const auto& p : boxes.perMaterial) for (uint32_t i : p) box.add(uint64_t(i));
    if constexpr (std::is_same_v<Real, Fixed>) expect("plans", plans.h, 0xa4654aa62f2a478aull);
    expect("outsides", outsides.h, 0x10fcac2b65f52c94ull);
    expect("hulls", hulls.h, 0x337fa50e1f5a0bc5ull);
    expect("graphs", graphs.h, 0x322887564253ad3dull);
    expect("rooms", rooms.h, 0xd40395d100a99bcdull);
    expect("bridges", bridges.h, 0xb8c65c247981086full);
    expect("boxes", box.h, 0x2a6b7300e8fa0a57ull);
    // What does not fit is refused.
    BuildingDef small;
    small.width = Real::fromInt(6), small.depth = Real::fromInt(6);
    BridgeSpec far;
    far.length = 1000;
    if (valid(small) || generateBuilding(small, 1, {}) || generateBuilding({}, 1, {}, 4) || !dressBuilding(small, look, 1).vertices.empty() || generateBridge(look, far))
        std::printf("something that does not fit was built\n"), ++failed;
    std::printf(failed ? "%d parts of houses FAILED\n" : "houses: PASS\n", failed);
    return failed != 0;
}
