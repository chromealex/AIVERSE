// Navigation meshes from triangles (engine/nav/NavGround.h over the Fledge package `navigation/ground`): floors one above another,
// ramps, low ceilings, buildings, areas, agents of other sizes, and paths over the mesh. The package tests its own rules.
#include "engine/core/Hash.h"
#include "engine/nav/NavGround.h"
#include <cstdio>
#include <cstdlib>
#include <limits>

using namespace nemi;
using namespace nemi::nav;
using fledge::GroundBox;
using fledge::GroundPoint;
using fledge::GroundFloor;
using fledge::GroundTriangle;

static int failures = 0;
#define CHECK(cond) do{if(!(cond)){++failures;std::fprintf(stderr,"FAIL %s:%d %s\n",__FILE__,__LINE__,#cond);if(failures>30)std::exit(1);}}while(0)

namespace {
using Shape = std::vector<GroundTriangle>;

GroundPoint q(int x, int y, int z) { return {x / 4.0, y / 4.0, z / 4.0}; }   // world units in quarters
void quad(Shape& t, GroundPoint a, GroundPoint b, GroundPoint c, GroundPoint d) {
    t.push_back({a, b, c});
    t.push_back({a, c, d});
}
void box(Shape& t, int x0, int y0, int z0, int x1, int y1, int z1) {
    const GroundPoint p[8] = {q(x0, y0, z0), q(x1, y0, z0), q(x1, y0, z1), q(x0, y0, z1), q(x0, y1, z0), q(x1, y1, z0), q(x1, y1, z1), q(x0, y1, z1)};
    quad(t, p[0], p[3], p[2], p[1]); quad(t, p[4], p[5], p[6], p[7]);
    quad(t, p[0], p[1], p[5], p[4]); quad(t, p[1], p[2], p[6], p[5]);
    quad(t, p[2], p[3], p[7], p[6]); quad(t, p[3], p[0], p[4], p[7]);
}

// 40 x 40 world units in columns of 0.5.
struct Courtyard {
    fledge::GroundSettings settings;
    Shape withoutBuilding, all;
    std::vector<GroundBox> areas{{q(4, -4, 4), q(30, 4, 30), 2}};
    Courtyard() {
        settings.low = {0, -1, 0};
        settings.high = {40, 15, 40};
        settings.cell = 0.5; settings.step = 0.25;
        auto& t = withoutBuilding;
        quad(t, q(0, 0, 0), q(0, 0, 160), q(160, 0, 160), q(160, 0, 0));
        box(t, 96, 0, 16, 136, 6, 56);                                           // platform 24..34 x 4..14, 1.5 high
        quad(t, q(80, 0, 24), q(80, 0, 48), q(96, 6, 48), q(96, 6, 24));         // ramp 20..24
        quad(t, q(140, 0, 70), q(140, 0, 90), q(144, 16, 90), q(144, 16, 70));   // too steep
        box(t, 8, 10, 104, 32, 11, 144);                                         // bridge 2..8 x 26..36 at 2.5
        box(t, 100, 5, 144, 150, 6, 156);                                        // low ceiling 25..37.5 x 36..39 at 1.25
        all = t;
        box(all, 40, 0, 40, 64, 12, 80);                                         // building 10..16 x 10..20, 3 high
    }
};

const GroundFloor* floorAt(const fledge::GroundFloors& g, int x, int z, double height) {
    const size_t c = size_t(z * g.width + x);
    for (int32_t i = g.first[c]; i < g.first[c + 1]; ++i)
        if (std::abs(g.floors[size_t(i)].height - height) < 0.3) return &g.floors[size_t(i)];
    return nullptr;
}

void courtyard() {
    const Courtyard s;
    const auto g = fledge::groundFloors(s.settings, s.all, s.areas);
    CHECK(g && g->width == 80 && g->depth == 80);
    if (!g) return;
    CHECK(floorAt(*g, 6, 40, 0) && floorAt(*g, 6, 40, 0)->height == 0);
    CHECK(floorAt(*g, 6, 6, 0) && floorAt(*g, 6, 6, 0)->area == 2 && floorAt(*g, 40, 6, 0)->area == 0);
    CHECK(floorAt(*g, 26, 30, 3) && floorAt(*g, 58, 18, 1.5) && floorAt(*g, 44, 18, 0.75));
    CHECK(!floorAt(*g, 71, 40, 2));                                              // the steep ramp
    CHECK(floorAt(*g, 10, 60, 0) && floorAt(*g, 10, 60, 2.75) && !floorAt(*g, 60, 75, 0));
    CHECK(!floorAt(*g, 19, 30, 0) && floorAt(*g, 16, 30, 0));                    // beside the wall
    Mesh mesh;
    std::string err;
    CHECK(buildGroundMesh(mesh, s.settings, s.all, s.areas, &err) && err.empty());
    Query query;
    query.yTolerance = Real::fromInt(1);
    std::vector<Vec3> path;
    const auto at = [](int x, Real y, int z) { return Vec3{Real::fromInt(x), y, Real::fromInt(z)}; };
    const Vec3 floor = at(3, {}, 20), top = at(30, Real::fromRatio(3, 2), 9), west = at(8, {}, 15), east = at(18, {}, 15);
    CHECK(mesh.findPath(floor, top, query, path));
    CHECK(mesh.findPath(west, east, query, path));                               // around the building
    Real length;
    for (size_t i = 1; i < path.size(); ++i) length = length + (path[i] - path[i - 1]).xz().length();
    CHECK(length > Real::fromInt(11));
    CHECK(!mesh.findPath(west, at(13, Real::fromInt(3), 15), query, path));      // the roof
    // a box on the ramp, then no building
    auto closed = s.areas;
    closed.push_back({q(78, -4, 16), q(100, 12, 56), -1});
    CHECK(buildGroundMesh(mesh, s.settings, s.all, closed) && !mesh.findPath(floor, top, query, path));
    CHECK(buildGroundMesh(mesh, s.settings, s.withoutBuilding, s.areas) && mesh.findPath(west, east, query, path) && path.size() == 2);
    std::printf("courtyard PASS (%zu floors, %zu rectangles)\n", g->floors.size(), mesh.rectCount());
}

void agents() {
    size_t floors[3] = {};
    Courtyard s;
    for (int r = 0; r < 3; ++r) {
        s.settings.radius = r * 0.5;
        const auto g = fledge::groundFloors(s.settings, s.all);
        CHECK(g);
        if (g) floors[r] = g->floors.size();
    }
    CHECK(floors[0] > floors[1] && floors[1] > floors[2]);
    s.settings.radius = 0.5;
    s.settings.tall = 3;
    const auto g = fledge::groundFloors(s.settings, s.all);
    CHECK(g && !floorAt(*g, 10, 60, 0));                                         // too tall for the bridge
    for (const double bad : {0.0, -1.0, std::numeric_limits<double>::infinity(), std::numeric_limits<double>::quiet_NaN()}) {
        auto settings = Courtyard().settings;
        settings.cell = bad;
        CHECK(!fledge::groundFloors(settings, s.all));
    }
    const GroundBox wrong{{}, {1, 1, 1}, 99};
    CHECK(!fledge::groundFloors(Courtyard().settings, s.all, {&wrong, 1}));
    CHECK(fledge::groundFloors(Courtyard().settings, {})->floors.empty());
    std::printf("agents PASS (radius 0: %zu floors, 0.5: %zu, 1: %zu)\n", floors[0], floors[1], floors[2]);
}

// The same on every machine, with triangles that lie anywhere.
void digest() {
    uint64_t state = 0x9e3779b97f4a7c15ull;
    const auto next = [&](double range) {
        state ^= state << 13; state ^= state >> 7; state ^= state << 17;
        return double(state >> 40) / double(1 << 24) * range;
    };
    Hasher h;
    for (int scene = 0; scene < 6; ++scene) {
        Courtyard s;
        s.settings.radius = scene % 3 * 0.4;
        for (int i = 0; i < 60; ++i) {
            const GroundPoint a{next(40), next(3), next(40)};
            const auto near = [&] { return GroundPoint{a.x + next(6) - 3, a.y + next(1), a.z + next(6) - 3}; };
            s.all.push_back({a, near(), near(), scene % 2});
        }
        const auto g = fledge::groundFloors(s.settings, s.all, s.areas);
        CHECK(g);
        if (!g) return;
        for (int32_t v : g->first) h.u32(uint32_t(v));
        for (const auto& f : g->floors) for (int32_t v : {int32_t(f.height * 1024), f.area, f.east, f.north}) h.u32(uint32_t(v));
    }
    constexpr uint64_t kRecorded = 0x6d12b09e7a0f92fdull;
    if (h.value() != kRecorded) std::fprintf(stderr, "digest 0x%016llxull\n", static_cast<unsigned long long>(h.value()));
    CHECK(h.value() == kRecorded);
}
} // namespace

int main() {
    courtyard();
    agents();
    digest();
    if (failures) { std::fprintf(stderr, "nav_generation: %d failures\n", failures); return 1; }
    std::printf("nav_generation PASS\n");
    return 0;
}
