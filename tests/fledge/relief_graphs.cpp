// Rays through the relief of a graph (engine/render/MacroSurfaceRay{Program,Reintersection,Transition}.h): which graphs become steps, heights and
// how sure they are, rays, pairs of rays, the lines for the shaders. The recorded results are those of the C++ before.
#include "engine/render/MacroSurfaceRayReintersection.h"
#include "engine/render/MacroSurfaceRayText.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <set>
#include <stdexcept>
using namespace nemi;
using namespace nemi::render;
using namespace nemi::render::macro;
namespace tg = nemi::render::texture_graph;

static uint64_t state = 1;
static uint32_t below(uint32_t n) {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return uint32_t(state % n);
}
static bool chance(uint32_t percent) { return below(100) < percent; }
static float real(double lo, double hi) { return float(lo + (hi - lo) * (below(1u << 24u) / double(1u << 24u))); }

static uint32_t hash = 2166136261u;
static FILE* dump;
static void add(double v) {
    if (dump) std::fprintf(dump, "%.17g\n", v);
    uint64_t bits = 0;
    if (v != 0) std::memcpy(&bits, &v, 8);
    if (v != v) bits = 1;
    for (int i = 0; i < 8; ++i) hash = (hash ^ uint32_t((bits >> (8 * i)) & 255u)) * 16777619u;
}
static void add(const std::string& s) {
    if (dump) std::fprintf(dump, "%s\n", s.c_str());
    for (const char c : s) hash = (hash ^ uint8_t(c)) * 16777619u;
    hash = (hash ^ 0xffu) * 16777619u;
}
static uint32_t taken(const char* what) {
    if (dump) std::fprintf(dump, "# %s\n", what);
    const uint32_t out = hash;
    hash = 2166136261u;
    return out;
}
static int failed = 0;
static void expect(const char* what, uint32_t is, uint32_t want) {
    if (is != want) std::printf("FAIL %s: %08x, want %08x\n", what, is, want), failed = 1;
}

static std::string say(double v) {
    char out[40];
    std::snprintf(out, sizeof out, "%.7g", v);
    return std::strchr(out, 'e') ? "0" : out;
}
template <size_t N> static const char* one(const char* const (&list)[N]) { return list[below(N)]; }

static const char* const kPatterns[] = {"macroGrains", "macroFibres", "macroCells", "macroVeins", "macroCracks", "macroPores", "macroFlakes", "macroScratches"};
static const char* const kFine[] = {"0.001", "0.002", "0.0005", "0.0025"};
static const char* const kTwo[] = {"macroLayer", "add", "multiply", "subtract", "min", "max"};
static const char* const kOther[] = {"threshold", "blur", "noise", "gradient"};

struct Written { std::string text; };

// A graph for relief; now and then one that is not. The names of the places are out of order now and then.
static Written writeGraph() {
    std::string nodes;
    int count = 0;
    const std::string bound = chance(80) ? "0.001" : "0.0004", other = "0.002";
    const auto put = [&](const char* op, std::initializer_list<int> from, const std::string& q) {
        nodes += (nodes.empty() ? "" : ",") + ("{\"id\":\"n" + std::to_string(count)) + "\",\"op\":\"" + op + "\",\"inputs\":[";
        bool first = true;
        for (const int i : from) nodes += (first ? "\"n" : ",\"n") + std::to_string(i) + "\"", first = false;
        nodes += "],\"properties\":{" + q + "}}";
        return count++;
    };
    const auto pick = [&] { return int(below(uint32_t(count))); };
    const uint32_t patterns = below(chance(10) ? 9 : 4);
    if (!patterns) put("constant", {}, "\"value\":" + say(real(0, 1)));
    for (uint32_t i = 0; i < patterns; ++i) {
        const char* op = one(kPatterns);
        std::string q = std::string("\"tileMetresU\":") + (chance(98) ? "0.01" : "0.02");
        const std::string fine = one(kFine);
        q += ",\"featureMetresU\":" + fine + ",\"featureMetresV\":";
        q += one(kFine);
        q += ",\"width\":" + say(real(.05, .49));
        q += ",\"density\":" + say(real(.3, 1));
        q += ",\"seed\":" + std::to_string(below(1u << 31u));
        if (chance(50)) q += ",\"axis\":\"v\"";
        const int mask = put(op, {}, q);
        if (chance(80)) {
            const std::string amplitude = say(real(-.0004, .0004));
            put("macroHeight", {mask}, "\"amplitudeMetres\":" + amplitude + ",\"reliefBoundMetres\":" + (chance(98) ? bound : other));
        }
    }
    const uint32_t more = below(chance(10) ? 30 : 6);
    for (uint32_t i = 0; i < more; ++i) {
        const int a = pick(), b = pick(), c = pick();
        const uint32_t kind = below(20);
        if (kind == 0) put("constant", {}, "\"value\":" + say(real(0, 1)));
        else if (kind < 3) put("invert", {a}, "");
        else if (kind < 6) {
            const std::string low = say(real(0, 1));
            put("remap", {a}, "\"low\":" + low + ",\"high\":" + say(real(0, 1)));
        } else if (kind < 8) put("blend", {a, b, c}, "");
        else if (kind == 8 && chance(30)) {
            const std::string op = one(kOther);
            if (op == "noise" || op == "gradient") put(op.c_str(), {}, "");
            else put(op.c_str(), {a}, "");
        } else put(one(kTwo), {a, b}, "");
    }
    const int height = chance(80) ? count - 1 : pick();
    std::string q = std::string("\"normalMetric\":\"") + (chance(98) ? "physical" : "legacy") + "\",\"reliefBoundMetres\":" + bound;
    if (chance(3)) q += ",\"tileMetresV\":0.02";
    const int normal = put("normal", {chance(97) ? height : pick()}, q);
    std::string outputs = "\"normal\":\"n" + std::to_string(normal) + "\"";
    if (chance(98)) outputs += ",\"height\":\"n" + std::to_string(height) + "\"";
    return {std::string("{\"version\":1,\"size\":") + (chance(98) ? "64" : "1024") + ",\"nodes\":[" + nodes + "],\"outputs\":{" + outputs + "}}"};
}

static void add(const SurfaceRayResult& r) {
    add(r.hit.x), add(r.hit.y), add(r.hit.z), add(r.hit.w);
    add(r.normal.x), add(r.normal.y), add(r.normal.z), add(r.normal.w);
}

static SurfaceRayQuery someRay(const SurfaceRayProgram& p) {
    SurfaceRayQuery q;
    q.chart.x = chance(95) ? real(-2, 2) : real(-9000, 9000);
    q.chart.y = real(-2, 2);
    q.chart.z = chance(60) ? 0 : p.minFeature() * real(0, chance(70) ? 1 : 12);
    q.chart.w = chance(80) ? .01f : real(0, .002);
    const float a = real(0, 6.28), s = chance(70) ? real(0, .5) : real(0, 1);
    q.toward = {s * std::cos(a), s * std::sin(a), std::sqrt(1 - s * s), 0};
    if (chance(2)) q.toward.z = -q.toward.z;
    const uint32_t wrong = below(300);
    if (wrong == 0) q.toward.w = 1;
    if (wrong == 1) q.toward.z = 2;
    if (wrong == 2) q.chart.x = NAN;
    if (wrong == 3) q.chart.z = -1;
    if (wrong == 4) q.chart.w = INFINITY;
    if (wrong == 5) q.chart.z = INFINITY;
    return q;
}

static void graphs() {
    int accepted = 0;
    std::set<std::string> keys;
    for (int round = 0; round < 6000; ++round) {
        const Written w = writeGraph();
        if (dump) std::fprintf(dump, "graph %s\n", w.text.c_str());
        tg::Program graph;
        try {
            graph = tg::compile(Json::parse(w.text));
        } catch (const std::exception&) {
            add("refused");
            continue;
        }
        const uint32_t spoil = below(200);
        if (spoil == 0) graph.order.pop_back();
        if (spoil == 1) std::swap(graph.order.front(), graph.order.back());
        if (spoil == 2) graph.order.front() = graph.order.back();
        if (spoil == 3) graph.order.front() = 99;
        if (spoil == 4) graph.nodes[below(uint32_t(graph.nodes.size()))].inputs.push_back(0);
        if (spoil == 5) graph.nodes[below(uint32_t(graph.nodes.size()))].info = nullptr;
        if (spoil == 6) graph.outputs["height"] = 99;
        std::string error = "?";
        tg::MetricNormalSpec metric;
        add(surfaceGraphMetric(graph, metric, &error)), add(error), add(metric.tileU), add(metric.tileV), add(metric.bound), add(metric.physical);
        error = "?";
        const auto p = SurfaceRayProgram::compile(graph, &error);
        add(p.has_value()), add(error);
        if (!p) continue;
        ++accepted, keys.insert(p->specializationKey());
        add(double(p->instructions().size())), add(p->periodU()), add(p->periodV()), add(p->minFeature()), add(p->maxMorphFeature()), add(p->farPositive());
        for (const bool metal : {true, false}) {
            const SurfaceRayText t = surfaceRayText(*p, metal);
            add(t.relief), add(t.limits), add(t.size);
        }
        for (int i = 0; i < 12; ++i) {
            const float2 uv{real(-2, 2), real(-2, 2)}, radius{chance(30) ? 0 : real(-.1, .1), chance(30) ? 0 : real(0, .01)};
            const auto f = p->field(uv, radius, chance(50) ? 0 : p->minFeature() * real(0, 10));
            add(f.value), add(f.error);
        }
        for (int i = 0; i < 12; ++i) {
            const SurfaceRayQuery q = someRay(*p);
            const SurfaceRayResult r = p->trace(q);
            add(r), add(validSurfaceRayPairInput(*p, q)), add(surfaceRayPairFullyResolved(*p, q)), add(certifiedSurfaceRayPairRoot(*p, r));
            // the ray of an eye that has moved, to the same place or nearly
            SurfaceRayPairQuery pair{q, someRay(*p)};
            if (chance(90)) {
                SurfaceRayQuery& b = pair.previous;
                b.chart.z = q.chart.z;
                const float at = r.hit.x + (chance(80) ? 0 : real(-.0001, .0001));
                const float up = b.toward.z > .1f ? q.toward.z * at / b.toward.z : 0;
                b.chart.x = q.chart.x + (q.toward.x * at - b.toward.x * up) / p->metric().tileU;
                b.chart.y = q.chart.y + (q.toward.y * at - b.toward.y * up) / p->metric().tileV;
            }
            const SurfaceRayPairResult both = reintersectSurfaceRayPair(*p, pair);
            add(both.current), add(both.previous), add(both.match.x), add(both.match.y), add(both.match.z), add(both.match.w);
        }
    }
    add(accepted), add(double(keys.size()));
    if (std::getenv("NEMI_COUNT")) std::printf("%d graphs with %zu shaders\n", accepted, keys.size());
    expect("graphs", taken("graphs"), 0x28db15e1u);
}

static void blends() {
    static const float odd[] = {0, -1, NAN, INFINITY, 1, .6f, .8f};
    for (int i = 0; i < 20000; ++i) {
        const auto v = [&](double hi) { return chance(90) ? real(0, hi) : odd[below(7)]; };
        const float foot = v(.003), feature = v(.004), cosine = v(1.1);
        add(surfaceRayBlendWeight(foot, feature, chance(20), cosine));
        const float baked = v(.01), direct = v(.01), weight = v(1.2);
        add(surfaceRayBlendDistance(baked, direct, weight));
    }
    for (int kind = 0; kind < 8; ++kind) {
        const auto m = tg::macroMorphSpec(kPatterns[kind], Json::object());
        for (int i = 0; i < 200; ++i) {
            const float2 radius{real(-.02, .02), real(0, .003)};
            const float fade = real(0, 1);
            add(SurfaceRayProgram::morphError(m, radius, fade, chance(30) ? 0 : real(0, 1)));
        }
    }
    expect("blends", taken("blends"), 0xa83ae7ecu);
}

template <class F> static void timed(const char* what, int count, F f) {
    if (const char* only = std::getenv("NEMI_ROW"); only && !std::strstr(what, only)) return;
    double best = 1e30;
    for (int round = 0; round < 7; ++round) {
        const auto t0 = std::chrono::steady_clock::now();
        for (int i = 0; i < count; ++i) f(i);
        best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - t0).count() / count);
    }
    std::printf("%-40s %12.0f ns\n", what, best);
}

static void times() {
    double keep = 0;
    const char* text = R"({"version":1,"size":64,"nodes":[{"id":"a","op":"macroGrains","inputs":[]},{"id":"b","op":"macroFibres","inputs":[]},
        {"id":"c","op":"macroHeight","inputs":["a"],"properties":{"amplitudeMetres":0.0004}},{"id":"d","op":"macroHeight","inputs":["b"],"properties":{"amplitudeMetres":0.0002}},
        {"id":"e","op":"macroLayer","inputs":["c","d"]},{"id":"n","op":"normal","inputs":["e"],"properties":{"normalMetric":"physical"}}],"outputs":{"height":"e","normal":"n"}})";
    const auto graph = tg::compile(Json::parse(text));
    const auto p = SurfaceRayProgram::compile(graph);
    std::vector<SurfaceRayQuery> rays;
    std::vector<SurfaceRayPairQuery> pairs;
    for (int i = 0; i < 64; ++i) {
        SurfaceRayQuery q;
        const float a = real(0, 6.28), s = real(0, .5);
        q.chart = {real(0, 1), real(0, 1), 0, .01f}, q.toward = {s * std::cos(a), s * std::sin(a), std::sqrt(1 - s * s), 0};
        rays.push_back(q), pairs.push_back({q, q});
    }
    timed("check a graph", 500, [&](int) {
        tg::MetricNormalSpec m;
        keep += surfaceGraphMetric(graph, m);
    });
    timed("steps of a graph", 500, [&](int) { keep += SurfaceRayProgram::compile(graph)->minFeature(); });
    timed("lines of a graph", 500, [&](int i) { keep += double(surfaceRayText(*p, i % 2).bytes()); });
    timed("name of a graph", 2000, [&](int) { keep += double(p->specializationKey().size()); });
    timed("height at a place", 5000, [&](int i) { keep += p->field({float(i) * .01f, .3f}, {}, 0).value; });
    timed("a ray", 640, [&](int i) { keep += p->trace(rays[size_t(i % 64)]).hit.x; });
    timed("two rays", 640, [&](int i) { keep += reintersectSurfaceRayPair(*p, pairs[size_t(i % 64)]).match.x; });
    timed("what is shown", 50000, [&](int i) { keep += surfaceRayBlendWeight(.0001f, .0002f, false, .6f + float(i % 32) * .01f); });
    std::printf("%g\n", keep);
}

int main() {
    if (const char* path = std::getenv("NEMI_DUMP")) dump = std::fopen(path, "w");
    if (std::getenv("NEMI_TIME")) return times(), 0;
    blends();
    graphs();
    if (dump) std::fclose(dump);
    if (!failed) std::printf("relief of graphs: ok\n");
    return failed;
}
