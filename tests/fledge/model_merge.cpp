// Models whose parts are put together, their own coarser forms, and pieces of clips (engine/render/ModelMerge.h, AutoLodRuntime.h, ModelClips.h).
// The recorded results are those of the C++ before.
#include "engine/render/Animation.h"
#include "engine/render/AutoLodRuntime.h"
#include "engine/render/ModelClips.h"
#include "engine/render/ModelMerge.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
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
static void add(uint64_t v) { add(&v, sizeof v); }
template <class T> static void addAll(const std::vector<T>& list) { add(uint64_t(list.size())), add(list.data(), list.size() * sizeof(T)); }
static uint32_t taken() {
    const uint32_t out = hash;
    hash = 2166136261u;
    return out;
}
static void add(const Primitive& p) {
    for (const uint64_t v : {p.firstVertex, p.vertexCount, p.firstIndex, p.indexCount, uint32_t(p.material), uint32_t(p.shadowBatched)}) add(v);
}
static void add(const Model& m) {
    addAll(m.vertices), addAll(m.indices);
    add(uint64_t(m.meshes.size()));
    for (const auto& mesh : m.meshes) {
        for (const auto& p : mesh.primitives) add(p);
        add(mesh.shadowBatch);
        for (const auto& b : mesh.materialBatches) add(b.primitive), addAll(b.parts);
        for (const auto& l : mesh.lods) add(uint64_t(l.mesh)), add(&l.maxPixels, 4);
    }
    for (const auto& n : m.nodes) add(uint64_t(n.mesh + 1));
}

// Bumpy sheets; parts may share vertices.
static Model model(uint32_t meshes, uint32_t most, bool shapes, bool smooth = false) {
    Model m;
    m.path = "models/test.obj";
    m.materials.resize(1 + below(4));
    for (auto& mat : m.materials) {
        mat.doubleSided = !below(3);
        mat.castShadow = below(5) != 0;
        if (!below(6)) mat.alpha = AlphaMode::Blend;
    }
    m.meshes.resize(meshes);
    for (auto& mesh : m.meshes) {
        const uint32_t w = 2 + below(most), h = 2 + below(most), first = uint32_t(m.vertices.size());
        for (uint32_t i = 0; i < (w + 1) * (h + 1); ++i) {
            ModelVertex v{};
            v.pos = {float(i % (w + 1)) * .1f, unit() * .01f, float(i / (w + 1)) * .1f};
            v.nrm = below(20) ? float3{unit() * .1f, 1, unit() * .1f} : float3{};
            v.uv = {v.pos.x, v.pos.z};
            v.tangent = {1, unit() * .1f, 0, below(2) ? 1.f : -1.f};
            v.color = below(3) ? 0xffffffffu : below(0xffffffffu);
            for (auto& j : v.joints) j = uint8_t(below(256));
            if (smooth) {
                v.pos.y = v.pos.x * v.pos.x * .02f;
                v.nrm = {0, 1, 0}, v.tangent = {1, 0, 0, 1}, v.color = 0xff8040ffu;
                for (auto& j : v.joints) j = 7;
            }
            m.vertices.push_back(v);
        }
        const uint32_t parts = 1 + below(4);
        mesh.primitives.resize(parts);
        if (shapes) mesh.morphTargetNames = {"a", "b"};
        for (uint32_t k = 0; k < parts; ++k) {
            auto& p = mesh.primitives[k];
            p.material = int(below(uint32_t(m.materials.size())));
            p.firstIndex = uint32_t(m.indices.size());
            for (uint32_t y = h * k / parts; y < h * (k + 1) / parts; ++y)
                for (uint32_t x = 0; x < w; ++x) {
                    const uint32_t i = first + y * (w + 1) + x;
                    for (const uint32_t v : {i, i + w + 1, i + 1, i + 1, i + w + 1, i + w + 2}) m.indices.push_back(v);
                }
            p.indexCount = uint32_t(m.indices.size()) - p.firstIndex;
            p.firstVertex = first;
            p.vertexCount = (w + 1) * (h + 1);
            if (shapes) {
                p.morphTargets = 2;
                p.morphDeltas.resize(size_t(p.vertexCount) * 12);
                for (auto& x : p.morphDeltas) x = smooth ? .01f : below(4) ? 0 : unit() * .05f;
            }
        }
    }
    const uint32_t nodes = 1 + below(4);
    for (uint32_t i = 0; i < nodes; ++i) {
        Node n;
        n.name = "node" + std::to_string(i);
        n.mesh = int(below(meshes));
        n.parent = i && below(2) ? int(below(i)) : -1;
        n.t = point(2);
        const float3 axis = point(1) + float3{0, 1.5f, 0};
        n.r = quat::axisAngle(axis, unit() * 3);
        n.s = {1 + unit() * .5f, below(4) ? 1.f : -1.f, 1};
        m.nodes.push_back(n);
    }
    m.finalize();
    return m;
}

static void merges(uint32_t count) {
    for (uint32_t i = 0; i < count; ++i) {
        const Model m = model(1 + below(4), 12, false);
        Model merged = m;
        ModelMergeOptions o;
        o.maxExtent = 200;
        if (below(3) == 0) o.keepNodes = {"node0"};
        const auto r = mergeStaticPrimitives(merged, o);
        add(uint64_t(r.merged) + r.primitivesBefore * 8 + r.primitivesAfter * 1024 + r.shadowBatched * 65536);
        add(merged);
        Model batches = m;
        add(uint64_t(prepareMaterialBatches(batches)));
        add(batches);
        Model shadows = m;
        add(uint64_t(prepareShadowBatches(shadows)));
        add(shadows);
    }
}

static void lods(uint32_t count) {
    for (uint32_t i = 0; i < count; ++i) {
        Model m = model(1 + below(2), 30, below(2), below(4));
        add(uint64_t(generateMissingModelLods(m)));
        add(m);
    }
}

static AnimClip clip(int nodes, uint32_t most) {
    AnimClip c;
    c.name = "walk";
    c.duration = 1 + unit() * .5f;
    const uint32_t channels = 1 + below(6);
    for (uint32_t i = 0; i < channels; ++i) {
        AnimChannel k;
        k.node = int(below(uint32_t(nodes)));
        k.path = decltype(k.path)(below(4));
        k.interp = decltype(k.interp)(below(3));
        k.comps = k.path == AnimChannel::Rotation ? 4 : k.path == AnimChannel::Weights ? 1 + int(below(5)) : 3;
        const uint32_t keys = below(12) ? 1 + below(most) : 0;
        for (uint32_t n = 0; n < keys; ++n) k.times.push_back(c.duration * float(n) / float(keys));
        const size_t values = size_t(keys) * size_t(k.comps) * (k.interp == AnimChannel::CubicSpline ? 3 : 1);
        for (size_t n = 0; n < values; ++n) k.values.push_back(unit());
        c.channels.push_back(k);
    }
    return c;
}

static void add(const AnimClip& c) {
    add(&c.duration, 4), add(&c.rootSpeed, 4);
    for (const auto& k : c.channels) add(uint64_t(k.node)), add(uint64_t(k.path)), add(uint64_t(k.interp)), add(uint64_t(k.comps)), addAll(k.times), addAll(k.values);
}

static void clips(uint32_t count) {
    for (uint32_t i = 0; i < count; ++i) {
        Model m = model(1, 2, false);
        AnimClip walk = clip(int(m.nodes.size()), 20);
        if (below(2)) packClip(walk);
        const float a = unit() + .5f, b = unit() + 1;
        add(sliceClip(walk, a, b));
        m.clips.push_back(walk);
        char text[400];
        std::snprintf(text, sizeof text, R"({"clips":[{"name":"x","take":"walk","seconds":[%g,%g],"rootMotion":{"node":"node0","bakeXZ":%s,"bakeY":%s,"bakeRotation":%s}},)"
                                         R"({"name":"y","take":"walk","rootMotion":{"node":"node0"}}]})",
                      double(a), double(b), below(2) ? "true" : "false", below(2) ? "true" : "false", below(2) ? "true" : "false");
        applyClipSidecar(m, "", text, [](const std::string&, std::string&) { return false; }, nullptr);
        for (const auto& c : m.clips) add(c);
    }
}

template <class F> static void time(const char* name, F work) {
    double best = 1e30;
    for (int round = 0; round < 9; ++round) best = std::min(best, work());
    std::printf("%-26s %9.3f ms\n", name, best);
}
template <class F> static double took(F work) {
    const auto start = std::chrono::steady_clock::now();
    work();
    return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
}

int main(int argc, char** argv) {
    if (std::getenv("NEMI_TIME")) {
        state = 5;
        const Model m = model(20, 120, false), one = [] {
            Model out = model(1, 100, true, true);
            for (auto& mat : out.materials) mat.alpha = AlphaMode::Opaque;
            return out;
        }();
        ModelMergeOptions o;
        o.maxExtent = 1000;
        Model to;
        time("parts put together", [&] { to = m; return took([&] { mergeStaticPrimitives(to, o); }); });
        time("materials in one draw", [&] { to = m; return took([&] { prepareMaterialBatches(to); }); });
        time("coarser forms", [&] { to = one; return took([&] { generateMissingModelLods(to); }); });
        AnimClip walk;
        for (int i = 0; i < 6; ++i) walk = clip(60, 400);
        time("a piece of a clip", [&] { return took([&] { sliceClip(walk, .1f, .9f); }); });
        return std::printf("%zu vertices, %zu indices, %zu channels\n", m.vertices.size(), m.indices.size(), walk.channels.size()), 0;
    }
    const uint32_t scale = argc > 1 ? uint32_t(std::atoi(argv[1])) : 1;
    merges(300 * scale);
    const uint32_t first = taken();
    lods(20 * scale);
    const uint32_t second = taken();
    clips(600 * scale);
    const uint32_t third = taken();
    std::printf("%08x %08x %08x\n", first, second, third);
#ifdef __clang__   // it makes the arguments of a call, and with them the random files, in another order
    const uint32_t want[2] = {0x71b8b191u, 0xaf0c4a20u};
#else
    const uint32_t want[2] = {0x5ca7fb22u, 0x7f894feeu};
#endif
    if (scale == 1 && (first != 0xbdecc4eeu || second != want[0] || third != want[1])) return std::puts("not what the C++ gave"), 1;
}
