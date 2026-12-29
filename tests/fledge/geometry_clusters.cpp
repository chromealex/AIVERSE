// Clusters of triangles, boxes in a picture, what hides them (engine/render/Geometry.h), and which clusters of a STRATA model a picture needs
// (engine/render/StrataView.h). The recorded results are those of the C++ before.
#include "by_order.h"
#include "engine/render/Geometry.h"
#include "engine/render/StrataView.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <limits>
using namespace nemi;
using namespace nemi::render;

static uint64_t state = 1;
static uint32_t below(uint32_t n) {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return uint32_t(state % n);
}
static float unit() { return float(below(2001)) / 1000 - 1; }
static float3 point(float size) {
    const float x = unit() * size, y = unit() * size, z = unit() * size;
    return {x, y, z};
}

static uint32_t hash = 2166136261u;
static void add(const void* data, size_t size) {
    const auto* bytes = static_cast<const uint8_t*>(data);
    for (size_t i = 0; i < size; ++i) hash = (hash ^ bytes[i]) * 16777619u;
}
template <class T> static void add(T v) { // numbers of 8 bytes, size_t or int64_t
    const uint64_t whole = uint64_t(v);
    add(&whole, sizeof whole);
}
static void add(float v) { add(&v, sizeof v); }
template <class T> static void addAll(const std::vector<T>& list) { add(list.size()), add(list.data(), list.size() * sizeof(T)); }
static uint32_t taken() {
    const uint32_t out = hash;
    hash = 2166136261u;
    return out;
}

static mat4 picture() {
    mat4 m;
    if (!below(8)) {
        for (float& x : m.m) x = unit() * 2;
        return m;
    }
    // A camera around the origin
    const float turn = unit() * 3.2f, tilt = unit(), far = 2 + (unit() + 1) * float(1 + below(40)), wide = 1 + unit() * .5f;
    const float c = std::cos(turn), s = std::sin(turn), u = std::cos(tilt), v = std::sin(tilt);
    const float eye[12] = {c, 0, -s, 0, s * v, u, c * v, 0, s * u, -v, c * u, far};
    for (uint32_t k = 0; k < 4; ++k) {
        m.m[k * 4] = eye[k] * wide;
        m.m[k * 4 + 1] = eye[4 + k];
        m.m[k * 4 + 2] = eye[8 + k] * 1.001f - (k == 3 ? .1f : 0.f);
        m.m[k * 4 + 3] = eye[8 + k];
    }
    return m;
}

static Model sheet(uint32_t w, uint32_t h, uint32_t kind) {
    Model m;
    m.materials.resize(1);
    m.meshes.resize(1);
    const float bumps = kind & 1 ? .1f : 0;
    for (uint32_t y = 0; y <= h; ++y)
        for (uint32_t x = 0; x <= w; ++x) {
            ModelVertex v{};
            const float up = unit() * bumps, aside = kind & 2 ? unit() * .3f : 0;
            v.pos = {(float(x) + aside) / float(w) * 4 - 2, up, float(y) / float(h) * 4 - 2};
            v.nrm = {0, 1, 0};
            v.uv = {float(x) / float(w), float(y) / float(h)};
            if (kind & 4 && x > w / 2) v.color = 0xff00ff00u;
            if (kind & 8 && !below(40)) v.nrm = {1, 0, 0};
            if (kind & 8 && !below(40)) v.tangent.w = -1;
            m.vertices.push_back(v);
        }
    const uint32_t parts = 1 + below(3);
    for (uint32_t p = 0; p < parts; ++p) {
        Primitive part{};
        part.firstIndex = uint32_t(m.indices.size());
        const uint32_t from = h * p / parts, to = h * (p + 1) / parts;
        for (uint32_t y = from; y < to; ++y)
            for (uint32_t x = 0; x < w; ++x) {
                if (kind & 16 && !below(30)) continue; // a hole
                const uint32_t i = y * (w + 1) + x;
                for (const uint32_t k : {i, i + w + 1, i + 1, i + 1, i + w + 1, i + w + 2}) m.indices.push_back(k);
                if (kind & 32 && !below(30)) for (const uint32_t k : {i, i + 1, i + w + 1}) m.indices.push_back(k); // from behind
                if (kind & 32 && !below(30)) for (int k = 0; k < 3; ++k) m.indices.push_back(below(uint32_t(m.vertices.size())));
            }
        part.indexCount = uint32_t(m.indices.size()) - part.firstIndex;
        if (kind & 64 && !below(3)) part.morphTargets = 1;
        m.meshes[0].primitives.push_back(part);
    }
    if (kind & 128) m.indices.push_back(0); // belongs to no part
    return m;
}

static bool less(float a, float b) { return a < b; }

static void addPicture(const GeometryData& data, const GeometryOcclusion& behind, bool zero) {
    const mat4 clip = picture();
    const int width = 1 + int(below(4000)), height = 1 + int(below(3000));
    const float pixels = float(below(400)) / 100;
    const bool coarse = below(4), hide = below(2);
    for (const auto& clusters : data.primitives) {
        std::vector<std::pair<uint32_t, uint32_t>> runs;
        uint32_t culled = 0, coarser = 0;
        for (const auto& c : clusters) {
            const bool in = geometryBoxVisible(clip, c.min, c.max), hidden = behind.hidden(clip, c.min, c.max);
            const float error = geometryErrorPixels(clip, c.min, c.max, c.error, width, height, zero);
            add(uint64_t(in) * 2 + hidden), add(error);
            if (!in || (hide && hidden)) {
                ++culled;
                continue;
            }
            const bool take = coarse && c.coarseCount <= c.indexCount && error <= pixels;
            if (take && c.coarseCount < c.indexCount) ++coarser;
            const uint32_t first = take ? c.coarseFirst : c.firstIndex, count = take ? c.coarseCount : c.indexCount;
            if (!runs.empty() && runs.back().first + runs.back().second == first) runs.back().second += count;
            else runs.push_back({first, count});
        }
        add(runs.size() > 4 ? 99 : runs.size());
        const auto choice = chooseClusters(clusters, clip, width, height, pixels, coarse, zero, hide ? &behind : nullptr);
        bool same = choice.count == (runs.size() > 4 ? -1 : int(runs.size()));
        if (choice.count >= 0) {
            uint64_t sum = 0;
            for (size_t i = 0; same && i < runs.size(); ++i) same = choice.runs[i] == runs[i], sum += runs[i].second;
            same = same && culled == choice.culled && coarser == choice.coarser && sum == choice.indices;
        }
        if (!same) std::puts("a choice differs"), std::exit(1);
    }
}

static void meshes(uint32_t count, uint32_t most) {
    for (uint32_t i = 0; i < count; ++i) {
        const uint32_t w = 2 + below(most), h = 2 + below(most);
        Model m = sheet(w, h, below(256));
        const auto before = m.indices;
        prepareGeometry(m, 32 + below(120));
        addAll(m.indices);
        for (const auto& list : m.geometry->primitives) addAll(list);
        for (const auto& list : m.geometry->occluders) addAll(list);
        GeometryOcclusion behind;
        const bool zero = below(2), both = below(2);
        behind.clear(zero);
        const mat4 clip = picture();
        for (const auto& list : m.geometry->occluders)
            for (const auto& t : list) behind.triangle(clip, t, both);
        for (int k = 0; k < 40; ++k) {
            const float3 at = point(3), size = point(.4f);
            add(uint64_t(behind.hidden(clip, at - float3{std::fabs(size.x), std::fabs(size.y), std::fabs(size.z)}, at)));
        }
        for (int k = 0; k < 6; ++k) addPicture(*m.geometry, behind, zero);
    }
}

// Triangles and boxes at the edge of the picture and beyond it, and numbers that are none
static void edges(uint32_t count) {
    const float odd[] = {0, -0.f, 1, -1, 1e-7f, 1e30f, -1e38f, std::numeric_limits<float>::infinity(), std::numeric_limits<float>::quiet_NaN()};
    GeometryOcclusion behind;
    behind.clear(true);
    for (uint32_t i = 0; i < count; ++i) {
        if (i % 50 == 0) behind.clear(below(2));
        mat4 clip = below(3) ? picture() : mat4::identity();
        if (!below(20)) clip.m[below(16)] = odd[below(9)];
        std::array<float3, 3> t{};
        for (auto& p : t) p = point(below(2) ? 1.f : 20.f);
        if (!below(3)) for (auto& p : t) p.z = .5f;
        if (!below(20)) t[below(3)].x = odd[below(9)];
        behind.triangle(clip, t, below(2));
        float3 a = point(below(2) ? 1.f : 5.f), b = a + float3{below(2) ? .1f : 3.f, .2f, .1f};
        if (!below(20)) a.y = odd[below(9)];
        const bool zero = below(2);
        const int width = 1 + int(below(3000));
        const float error = float(below(1000)) * .001f, pixels = geometryErrorPixels(clip, a, b, error, width, 700, zero);
        add(uint64_t(geometryBoxVisible(clip, a, b)) * 2 + behind.hidden(clip, a, b));
        if (pixels == pixels) add(pixels);
    }
}

static strata::Asset tree(uint32_t roots, uint32_t most) {
    strata::Asset a;
    const auto node = [&](float3 low, float3 high, float error) {
        strata::ClusterNode n{};
        n.firstIndex = uint32_t(a.nodes.size()) * 3;
        n.indexCount = 3 * (1 + below(100));
        n.materialGroup = below(4);
        n.geometricError = error;
        n.resident = below(200) != 0;
        a.nodes.push_back(n);
        strata::ClusterBounds box{};
        const float from[3] = {low.x, low.y, low.z}, to[3] = {high.x, high.y, high.z};
        for (int k = 0; k < 3; ++k) box.min[k] = from[k], box.max[k] = to[k];
        a.bounds.push_back(box);
    };
    for (uint32_t i = 0; i < roots; ++i) {
        const float3 at = point(3);
        a.roots.push_back(i);
        node(at, at + float3{2, 2, 2}, .5f);
        a.nodes.back().resident = true;
    }
    for (uint32_t i = 0; i < a.nodes.size() && a.nodes.size() < most; ++i) {
        if (!below(5)) continue;
        const uint32_t children = 1 + below(5);
        a.nodes[i].firstChild = uint32_t(a.nodes.size());
        a.nodes[i].childCount = children;
        const auto box = a.bounds[i];
        const float error = a.nodes[i].geometricError;
        for (uint32_t k = 0; k < children; ++k) {
            float low[3], high[3];
            for (int x = 0; x < 3; ++x) {
                const float half = (box.max[x] - box.min[x]) * .5f, from = box.min[x] + half * (unit() + 1) * .5f;
                low[x] = from, high[x] = from + half;
            }
            node({low[0], low[1], low[2]}, {high[0], high[1], high[2]}, error * .6f);
        }
    }
    a.indices.resize(a.nodes.size() * 3 + 300);
    return a;
}

static void addPlan(const strata::Asset& a, bool known) {
    std::vector<uint8_t> before, here(a.nodes.size());
    for (auto& x : here) x = below(100) != 0;
    for (const uint32_t r : a.roots) here[r] = 1;
    for (int k = 0; k < 6; ++k) {
        strata::ViewConfig view;
        view.objectToClip = picture();
        view.width = 1 + int(below(3000));
        view.height = 1 + int(below(2000));
        view.clipDepthZeroToOne = below(2);
        view.frustumCull = below(3);
        view.coarsenOutsideFrustum = below(2);
        view.trustedSource = known;
        view.errorThresholdPixels = .2f + float(below(100)) * .1f;
        view.maxSelectedNodes = below(4) ? 65536 : 1 + below(500);
        view.hysteresisFraction = below(2) ? .1f : 0;
        if (view.hysteresisFraction > 0 && !before.empty()) view.previousRefined = &before;
        if (!below(40)) view.width = 0;
        strata::ViewPlan plan;
        std::string error;
        const bool good = strata::planView(a, view, plan, &error, below(2) ? &here : nullptr);
        add(uint64_t(good)), add(uint64_t(error.empty()));
        addAll(plan.ranges), addAll(plan.refinedNodes);
        add(plan.triangles), add(uint64_t(plan.testedNodes)), add(uint64_t(plan.culledNodes)), add(uint64_t(plan.missingRefinements)), add(uint64_t(plan.budgetExceeded));
        if (!plan.refinedNodes.empty()) before = plan.refinedNodes;
    }
}

static void plans(uint32_t count) {
    for (uint32_t i = 0; i < count; ++i) addPlan(tree(1 + below(4), 1 + below(i % 20 ? 200 : 5000)), below(2));
}

template <class F> static void time(const char* name, int times, F work) {
    double best = 1e30;
    for (int round = 0; round < 7; ++round) {
        const auto start = std::chrono::steady_clock::now();
        for (int i = 0; i < times; ++i) work();
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - start).count() / times);
    }
    std::printf("%-34s %10.3f us\n", name, best);
}

int main(int argc, char** argv) {
    if (std::getenv("NEMI_TIME")) {
        state = 7;
        Model big = sheet(160, 160, 1);
        const Model plain = big;
        time("clusters of 51200 triangles", 1, [&] {
            big = plain;
            prepareGeometry(big);
        });
        const auto& clusters = big.geometry->primitives[0];
        std::vector<mat4> clips(64);
        for (auto& c : clips) {
            c = picture();
        }
        size_t at = 0;
        uint64_t sum = 0;
        std::printf("%zu clusters\n", clusters.size());
        time("one box in the picture", 100000, [&] { ++at; sum += geometryBoxVisible(clips[at & 63], clusters[at % clusters.size()].min, clusters[at % clusters.size()].max); });
        time("one error in pixels", 100000, [&] { ++at; sum += less(geometryErrorPixels(clips[at & 63], clusters[at % clusters.size()].min, clusters[at % clusters.size()].max, .1f, 1920, 1080), 4); });
        GeometryOcclusion behind;
        const auto& wall = big.geometry->occluders[0];
        time("1024 triangles that hide", 100, [&] {
            behind.clear(true);
            behind.triangles(clips[at & 63], wall);
            ++at;
        });
        time("one box behind them", 100000, [&] { ++at; sum += behind.hidden(clips[at & 63], clusters[at % clusters.size()].min, clusters[at % clusters.size()].max); });
        time("choose the clusters of a model", 2000, [&] {
            const mat4& clip = clips[at++ & 63];
            sum += uint64_t(chooseClusters(clusters, clip, 1920, 1080, 1, true, true, &behind).count);
        });
        const strata::Asset small = tree(1, 60), large = tree(4, 20000);
        for (const auto* a : {&small, &large}) {
            strata::ViewConfig view;
            view.width = 1920, view.height = 1080, view.trustedSource = true;
            time(a == &small ? "STRATA picture, 60 clusters" : "STRATA picture, 20000 clusters", a == &small ? 5000 : 50, [&] {
                view.objectToClip = clips[at++ & 63];
                strata::ViewPlan plan;
                sum += strata::planView(*a, view, plan, nullptr) + plan.ranges.size();
            });
        }
        return sum == 1;
    }
    const uint32_t scale = argc > 1 ? uint32_t(std::atoi(argv[1])) : 1;
    meshes(30 * scale, 24);
    const uint32_t first = taken();
    edges(20000 * scale);
    const uint32_t second = taken();
    plans(100 * scale);
    const uint32_t third = taken();
    std::printf("%08x %08x %08x\n", first, second, third);
    if (scale != 1) return 0;
    const bool same = first == 0x57b0e12cu && second == 0x33255470u && third == BY_ORDER(0xadbdb6e8u, 0xac8ea581u);
    std::puts(same ? "ok" : "differs from the C++ before");
    return !same;
}
