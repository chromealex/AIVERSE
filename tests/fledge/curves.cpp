// Curves and the surfaces along them (engine/fledge/Curves.h). The recorded results are those of the C++ that it took the
// place of. Only shapes without sines have one: those differ a little between the C libraries.
#include "engine/fledge/Curves.h"
#include <array>
#include <bit>
#include <cmath>
#include <cstdio>
#include <map>
using namespace nemi::fledge;

static int failures = 0;
static void check(bool ok, const char* what) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

struct Hash {
    uint32_t value = 2166136261u;
    void add(uint32_t v) { value = (value ^ v) * 16777619u; }
    void add(float v) { add(std::bit_cast<uint32_t>(v)); }
    void add(EditPlace p) { add(p.x), add(p.y), add(p.z); }
};

static void recorded(const char* what, uint32_t hash, uint32_t wanted) {
    if (hash != wanted) std::fprintf(stderr, "%s: 0x%08x\n", what, hash);
    check(hash == wanted, what);
}

static uint32_t hashOf(const SurfaceMesh& m) {
    Hash h;
    for (uint32_t i : m.indices) h.add(i);
    for (const auto& v : m.vertices) h.add(v.position), h.add(v.normal), h.add(v.u), h.add(v.v);
    return h.value;
}

static float distance(EditPlace a, EditPlace b) { return std::hypot(a.x - b.x, a.y - b.y, a.z - b.z); }
static bool near(float a, float b) { return std::abs(a - b) < 1e-4f; }

// The space inside; every edge is used once in each direction, or the result is NaN.
static float volume(const SurfaceMesh& m) {
    using Key = std::array<int, 3>;
    const auto key = [&](uint32_t i) {
        const auto& p = m.vertices[i].position;
        return Key{int(std::lround(p.x * 10000)), int(std::lround(p.y * 10000)), int(std::lround(p.z * 10000))};
    };
    std::map<std::pair<Key, Key>, int> edges;
    float sum = 0;
    for (size_t t = 0; t + 2 < m.indices.size(); t += 3) {
        const uint32_t i[3]{m.indices[t], m.indices[t + 1], m.indices[t + 2]};
        const auto a = m.vertices[i[0]].position, b = m.vertices[i[1]].position, c = m.vertices[i[2]].position;
        sum += (a.x * (b.y * c.z - b.z * c.y) + a.y * (b.z * c.x - b.x * c.z) + a.z * (b.x * c.y - b.y * c.x)) / 6;
        for (int k = 0; k < 3; ++k) {
            const Key from = key(i[k]), to = key(i[(k + 1) % 3]);
            from < to ? ++edges[{from, to}] : --edges[{to, from}];
        }
    }
    for (const auto& [edge, balance] : edges)
        if (balance) return NAN;
    return sum;
}

static CurveStyle curve(CurveKind kind, int closed, int steps) {
    CurveStyle s{};
    s.kind = kind;
    s.closed = closed;
    s.flat = 1;
    s.steps = steps;
    return s;
}

static const std::vector<EditPlace> kSquare{{0, 0, 0}, {2, 0, 0}, {2, 2, 0}, {0, 2, 0}};
static const std::vector<FlatPoint> kOutline{{0, 0}, {1, 0}, {1, .25f}, {.25f, .25f}, {.25f, 1}, {0, 1}}; // an L

static void curves() {
    for (auto [kind, points, wanted] : {std::tuple{CurveKind::CatmullRom, 32u, 0xacf4b497u}, {CurveKind::Points, 4u, 0xb93262dfu}}) {
        const auto c = drawCurve(kSquare, curve(kind, 1, 8));
        Hash h;
        for (const auto& p : c.points) h.add(p);
        for (float l : c.lengths) h.add(l);
        check(c.failure.empty() && c.points.size() == points && c.lengths.size() == points + 1, "a closed curve");
        recorded("closed curve", h.value, wanted);
    }
    auto style = curve(CurveKind::Points, 1, 0);
    style.resample = 16;
    const auto even = drawCurve(kSquare, style);
    check(even.points.size() == 16 && near(even.lengths[16], 8) && near(even.points[5].y, .5f), "equal distances");
    style.resample = 0;
    style.moved = 1;
    style.offset = .5f;
    const auto wide = drawCurve(kSquare, style);
    check(wide.points.size() == 4 && near(wide.points[0].x, -.5f) && near(wide.points[2].y, 2.5f), "the curve next to it");

    style = curve(CurveKind::Line, 1, 6);
    style.radius = .5f;
    const auto round = drawCurve(kSquare, style);
    check(round.points.size() == 28 && std::abs(round.lengths.back() - (4 + 3.14159f)) < .01f, "round corners");
    style = curve(CurveKind::Circle, 1, 64);
    style.radius = 2;
    style.arc = 360;
    style.centre = {1, 1, 0};
    const auto circle = drawCurve({}, style);
    check(circle.points.size() == 64, "a circle");
    for (const auto& p : circle.points) check(near(distance(p, {1, 1, 0}), 2), "a circle is round");
    check(drawCurve(std::vector<EditPlace>(3), curve(CurveKind::Points, 0, 0)).failure == "curve needs 2..4096 samples", "one point only");
}

static void surfaces() {
    SweepStyle sweep{0, {1, 1}, {1, 1}, {0, 1, 0}, 0, 0, 0, 0, 1};
    const std::vector<EditPlace> way{{0, 0, 0}, {0, 0, 1}, {1, 0, 2}, {1, 1, 3}};
    const auto line = drawCurve(way, curve(CurveKind::Points, 0, 0));
    const auto bar = sweepOutline(kOutline, line.points, line.lengths, sweep);
    recorded("an L along a path", hashOf(bar), 0x83211343);
    check(volume(bar) > 1 && volume(bar) < 2.5f, "a closed bar");
    sweep.smooth = 1;
    sweep.last = {.5f, 2};
    recorded("smooth, with another size at the end", hashOf(sweepOutline(kOutline, line.points, line.lengths, sweep)), 0x9fe5fd0e);
    sweep = {6.2831853f, {1, 1}, {1, 1}, {0, 1, 0}, 0, 0, 0, 0, 1};
    std::vector<EditPlace> column;
    for (int i = 0; i <= 256; ++i) column.push_back({0, 0, float(i) / 128});
    const auto tall = drawCurve(column, curve(CurveKind::Points, 0, 0));
    check(std::abs(volume(sweepOutline(kOutline, tall.points, tall.lengths, sweep)) - .875f) < .02f, "a turned bar keeps its volume");

    const std::vector<EditPlace> crossed{{0, 0, 0}, {0, 0, 1}};
    const std::vector<FlatPoint> bow{{0, 0}, {1, 1}, {1, 0}, {0, 1}};
    check(sweepOutline(bow, crossed, std::vector<float>{0, 1}, sweep).failure == "self-intersecting profile", "an outline that crosses itself");
    check(sweepOutline(kOutline, std::vector<EditPlace>(2), std::vector<float>{0, 0}, sweep).failure == "duplicate path points", "no way to go");

    std::vector<FlatPoint> two{{-1, -1}, {1, -1}, {1, 1}, {-1, 1}};
    two.insert(two.end(), {{-1, -1}, {1, -1}, {1, 1}, {-1, 1}});
    const std::vector<LoftSection> sections{{{0, 0, 0}, 0, 0, 0, 1, {1, 1}, 4}, {{0, 0, 3}, 0, 0, 0, 1, {.5f, .5f}, 4}};
    const auto stump = loftOutlines(two, sections, {4, 1, 0, 0, 1});
    recorded("a stump", hashOf(stump), 0x81555611);
    check(near(volume(stump), 7), "the volume of a stump");

    const std::vector<FlatPoint> half{{0, -1}, {1, -1}, {1, 1}, {0, 1}};
    check(std::abs(volume(turnOutline(half, {256, 6.2831853f, 1, 1, 0, 1})) - 6.2831853f) < .01f, "a turned cylinder");
    check(std::abs(volume(turnOutline(half, {64, 1.5707963f, 0, 1, 1, 1})) - 1.5707963f) < .01f, "a quarter of it has walls");
}

int main() {
    curves();
    surfaces();
    if (!failures) std::puts("curves: OK");
    return failures != 0;
}
