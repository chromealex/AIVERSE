// What the view of roads and the simulation ask of a network that is built: samples, nearest places and decks of a road (road_lines.fdg), materials
// and bridges (road_stuff.fdg), puddles, the wet film and the height under a wheel (road_rain.fdg). The digests are those of the C++ before.
#include "engine/render/SpriteBatch.h"
#include "engine/roads/RoadBridgeAdapter.h"
#include "engine/roads/RoadKit.h"
#include "engine/roads/RoadView.h"
#include <cstdio>
#include <type_traits>
using namespace nemi;
using namespace nemi::roads;

using Ground = fledge::RoadGround;
using Spot = fledge::RoadPuddleSpot;

struct Digest {
    uint64_t h = 1469598103934665603ull;
    void bytes(const void* p, size_t n) {
        for (size_t i = 0; i < n; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 1099511628211ull;
    }
    void put(Real x) { const int64_t q = q16(x); bytes(&q, 8); }
    void put(float x) { x += 0.0f; bytes(&x, 4); }
    void put(uint32_t x) { bytes(&x, 4); }
    void put(const std::string& s) { bytes(s.data(), s.size() + 1); }
};

static uint32_t state = 12345;
static uint32_t dice(uint32_t n) { state = state * 1664525u + 1013904223u; return (state >> 8) % n; }
static float chance(float low, float high) { return low + (high - low) * float(dice(65536)) / 65536.0f; }
static Real some(int low, int high) { return Real::fromRatio(int64_t(low) * 256 + int64_t(dice(uint32_t(high - low) * 256)), 256); }

static RoadNetwork network(const std::vector<RoadTypeDef>& types) {
    static const char* kSchemes[] = {"", "beam", "cable-stayed", "movable-bascule", "movable-lift"};
    RoadNetwork n;
    const int count = 2 + int(dice(5));
    for (int i = 0; i < count; ++i) {
        const Real x = Real::fromInt(i * 30) + some(-6, 6), z = some(-20, 20);
        n.nodes.push_back({i + 1, {x, z}, dice(2) ? Real{} : some(-9, 10)});
    }
    for (int i = 0; i + 1 < count; ++i) {
        RoadEdge e;
        e.id = i + 1;
        e.a = i + 1;
        e.b = i + 2;
        e.typeIndex = int(dice(uint32_t(types.size())));
        e.type = types[size_t(e.typeIndex)].id;
        const Vec2 a = n.nodes[size_t(i)].p, b = n.nodes[size_t(i) + 1].p;
        e.curved = dice(2) != 0;
        const Real bend = some(-10, 10), other = some(-10, 10);
        e.c1 = a + (b - a) / Real::fromInt(3) + Vec2{{}, bend};
        e.c2 = a + (b - a) * Real::fromRatio(2, 3) + Vec2{{}, other};
        e.y1 = n.nodes[size_t(i)].y;
        e.y2 = n.nodes[size_t(i) + 1].y;
        e.bridge.scheme = kSchemes[dice(5)];
        e.bridge.openFraction = dice(2) ? Real{} : Real::fromRatio(int64_t(dice(100)), 100);
        n.edges.push_back(e);
    }
    return n;
}

int main() {
    const std::vector<RoadTypeDef> types = loadRoadTypes(Json());
    Digest lines, decks, looks, bridges, rain, wheels;
    size_t many = 0;
    for (int round = 0; round < 400; ++round) {
        const RoadNetwork n = network(types);
        const RoadGeometry g = buildRoadGeometry(n, types);
        const Json all = roadDecks(n, types, g);
        many += all.size();
        decks.put(all.dump(-1));
        for (const Json& d : all.items())
            for (const Json& p : d["path"].items())
                for (const Json& x : p.items()) decks.put(x.fx());
        for (const RoadEdgeGeom& e : g.edges)
            for (int k = 0; k < 20; ++k) {
                const RoadSample at = roadSampleAt(e, some(-5, 50));
                for (const Real x : {at.p.x, at.p.y, at.t.x, at.t.y, at.s, at.y, at.e}) lines.put(x);
                const Real px = some(-20, 200), pz = some(-40, 40);
                Real along, beside;
                roadProject(e, {px, pz}, along, beside);
                lines.put(along);
                lines.put(beside);
            }
    }
    Real along = Real::fromInt(7), beside = along;
    roadProject({}, {}, along, beside);
    lines.put(along);
    lines.put(roadSampleAt({}, Real::fromInt(3)).s);

    for (int m = -1; m <= RoadView::kMatCount; ++m) {
        const render::Material look = roadkit::material(m);
        looks.put(look.name);
        for (const float x : {look.baseColor.x, look.baseColor.y, look.baseColor.z, look.baseColor.w, look.roughness, look.metallic, look.emissive.x,
                              look.emissive.y, look.emissive.z, look.emissiveStrength}) looks.put(x);
        looks.put(uint32_t(look.vertexColors) | uint32_t(look.castShadow) << 1 | uint32_t(look.alpha) << 2);
    }
    const auto& style = defaultRoadBridgeStyle();
    for (const auto& m : style.materials) {
        looks.put(m.id);
        for (const float x : {m.color[0], m.color[1], m.color[2], m.metallic, m.roughness, m.emissive[0], m.emissive[1], m.emissive[2], m.emissiveStrength})
            looks.put(x);
    }
    for (int k = 0; k < 40; ++k) {
        RoadEdge e;
        e.id = k - 2;
        e.bridge.scheme = k % 3 == 0 ? "truss-through" : k % 3 == 1 ? "arch-under" : "suspension";
        e.bridge.material = k % 2 ? "steel" : "stone";
        e.bridge.waterLevel = some(-2, 8);
        e.bridge.openFraction = some(-1, 2);
        const float length = chance(5, 340), wide = chance(1, 40), high = chance(0, 50);
        const auto spec = bridgeSpecForRoadSpan(e, length, wide, high);
        for (const float x : {spec.length, spec.width, spec.deckHeight, spec.waterLevel, spec.openFraction}) bridges.put(x);
    }

    for (int round = 0; round < 300; ++round) {
        std::vector<Spot> spots(dice(40));
        for (Spot& p : spots) {
            p.c.x = chance(-200, 200);
            p.c.y = chance(-3, 9);
            p.c.z = chance(-200, 200);
            p.dir.x = chance(-1, 1); // no sine: it is not the same on every platform
            p.dir.y = chance(-1, 1);
            p.len = chance(0.1f, 4);
            p.width = chance(0.1f, 2);
            p.from = chance(0, 1.1f);
            p.dirt = dice(2) != 0;
            rain.put(fledge::roadPuddleGrown(p.from, chance(0, 1)));
        }
        const int step = int(dice(33));
        std::vector<render::SpriteVertex> film = fledge::roadPuddles(spots, step);
        for (const render::SpriteVertex& v : film) {
            for (const float x : {v.pos.x, v.pos.y, v.pos.z, v.uv.x, v.uv.y, v.rpos.x, v.rpos.y, v.rpos.z, v.rpos.w}) rain.put(x);
            rain.put(v.color);
            rain.put(v.team);
        }
        fledge::wetRoads(1 + int(dice(32)), film);
        for (const render::SpriteVertex& v : film) rain.put(v.color);
    }

    for (int round = 0; round < 20; ++round) {
        Ground ground;
        for (int tx = -8; tx < 18; ++tx)
            for (int i = 0; i < 10; ++i) { // the order of RoadParts::heights: the tiles below 0 come after the others
                if (dice(3) == 0) continue;
                std::vector<int16_t> steps(64 * 64);
                for (int16_t& h : steps) h = dice(4) ? int16_t(int(dice(30000)) - 15000) : int16_t(INT16_MIN);
                ground.add(tx, i < 5 ? i : i - 10, steps);
            }
        for (int k = 0; k < 20000; ++k) {
            const float x = chance(-60, 140), z = chance(-35, 35);
            wheels.put(ground.at(x, z, chance(-1, 1)));
        }
    }

    const bool fixed = std::is_same_v<Real, Fixed>;
    const struct { const char* name; uint64_t got, recorded; } all[] = {
        {"samples", lines.h, fixed ? 0x27505b96fb9cbd6d : 0x068d0f5ff3fab259}, {"decks", decks.h, fixed ? 0x7e81dc818f381dee : 0x088b5b800cd22bdb},
        {"looks", looks.h, 0xd23e1c3f04b2cd2b}, {"bridges", bridges.h, 0xf3f58a37f5e74ae6},
        {"rain", rain.h, 0xea1b44a3e952b86a}, {"wheels", wheels.h, 0xda6fae7276f61124}};
    int failed = many < 100;
    for (const auto& a : all) {
        if (a.got == a.recorded) continue;
        std::printf("%s: 0x%016llx, recorded 0x%016llx\n", a.name, static_cast<unsigned long long>(a.got), static_cast<unsigned long long>(a.recorded));
        ++failed;
    }
    std::printf("road_view: %s, %zu decks\n", failed ? "FAIL" : "PASS", many);
    return failed ? 1 : 0;
}
