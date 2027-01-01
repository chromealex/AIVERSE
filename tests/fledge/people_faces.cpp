// The faces of people (engine/fledge/face_form.fdg, face_mix.fdg, face_idle.fdg behind HumanFaceShape.cpp, Face.cpp and FaceIdle.cpp of
// engine/character/vivid). The digests are those of the C++ before. Prints times with an argument.
#include "engine/character/vivid/HumanFaceShape.h"
#include "engine/character/vivid/HumanIdleFace.h"
#include "engine/core/HashPrimitives.h"
#include "engine/core/Random.h"
#include <chrono>
#include <cmath>
#include <cstdio>

using namespace nemi;
using namespace nemi::vivid;
using render::float3;
namespace {
int failed = 0;
void check(bool good, const char* what) {
    if (!good) { std::printf("FAILED %s\n", what); ++failed; }
}
struct Digest {
    uint64_t h = kFnv64Offset;
    void add(float x) {
        x += 0.0f;
        h = fnv1a64(reinterpret_cast<const uint8_t*>(&x), sizeof x, h);
    }
    void add(float3 v) { add(v.x), add(v.y), add(v.z); }
    void add(const FaceFrame& f) { for (float x : f.values) add(x); }
};
float number(Random& r, float most) { return (float(r.below(200001)) / 100000.0f - 1.0f) * most; }

// A head of a skinned part with ways of expressions, a coarser mesh of it, eyes with a shell and brows without joints.
render::Model head(int rings, const char* name) {
    using namespace render;
    Random r(7);
    Model m;
    m.materials.resize(3);
    m.materials[0].name = "Skin", m.materials[1].name = "Eyes", m.materials[2].name = "Brows";
    m.nodes.resize(5);
    m.nodes[0].name = "root";
    m.nodes[1].name = "neck", m.nodes[1].parent = 0, m.nodes[1].t = {0, 1.4f, 0};
    m.nodes[2].name = "head", m.nodes[2].parent = 1, m.nodes[2].t = {0, 0.1f, 0.01f}, m.nodes[2].r = quat::axisAngle({1, 0.2f, 0}, 0.1f);
    m.nodes[3].name = "face";
    m.nodes[4].name = "brows", m.nodes[4].parent = 2, m.nodes[4].s = {1.1f, 0.9f, 1.0f};
    m.finalize();
    m.nodes[3].mesh = 0, m.nodes[3].skin = 0, m.nodes[4].mesh = 2;
    m.skins.resize(1);
    for (int j : {1, 2}) {
        m.skins[0].joints.push_back(j);
        m.skins[0].inverseBind.push_back(m.bindWorld[size_t(j)].inverse());
    }
    m.meshes.resize(3);
    m.meshes[0].name = name, m.meshes[1].name = "lod", m.meshes[2].name = "brows";
    m.meshes[0].lods.resize(1), m.meshes[0].lods[0].mesh = 1;
    m.meshes[0].morphTargetNames = {"VIVID_ID_one", "jawOpen", "VIVID_ID_two"};
    const auto part = [&](int mesh, int material, int n, float3 middle, float size, int targets, bool joints) {
        Primitive p;
        p.material = material;
        p.firstVertex = uint32_t(m.vertices.size()), p.firstIndex = uint32_t(m.indices.size());
        for (int y = 0; y <= n; ++y)
            for (int x = 0; x <= n; ++x) {
                const float a = float(x) / float(n) * 6.2831853f, b = float(y) / float(n) * 3.1415927f;
                ModelVertex v;
                v.nrm = {std::sin(b) * std::sin(a), std::cos(b), std::sin(b) * std::cos(a)};
                v.pos = middle + float3{v.nrm.x * 0.08f, v.nrm.y * 0.12f, v.nrm.z * 0.1f} * size;
                v.uv = {float(x) / float(n), float(y) / float(n)};
                v.tangent = {std::cos(a), 0, -std::sin(a), 1};
                const int w = int(r.below(256));
                v.joints[0] = 0, v.joints[1] = 1, v.weights[0] = uint8_t(w), v.weights[1] = uint8_t(255 - w);
                m.vertices.push_back(v);
            }
        for (int y = 0; y < n; ++y)
            for (int x = 0; x < n; ++x)
                for (int k : {0, 1, n + 1, n + 1, 1, n + 2}) m.indices.push_back(p.firstVertex + uint32_t(y * (n + 1) + x + k));
        p.indexCount = uint32_t(m.indices.size()) - p.firstIndex;
        p.vertexCount = uint32_t(m.vertices.size()) - p.firstVertex;
        if (joints) p.jointPalette = {0, 1};
        p.morphTargets = targets;
        for (uint32_t i = 0; i < uint32_t(targets) * p.vertexCount * 6; ++i) p.morphDeltas.push_back(number(r, 0.004f));
        m.meshes[size_t(mesh)].primitives.push_back(p);
        return m.vertices.size() - p.vertexCount;
    };
    part(0, 0, rings, {0, 1.6f, 0}, 1, 3, true);
    const auto eyes = part(0, 1, 24, {0.03f, 1.62f, 0.08f}, 0.15f, 3, true);
    // a clear shell in front of the iris
    for (size_t i = eyes; i < m.vertices.size(); ++i) {
        auto& v = m.vertices[i];
        if (v.nrm.z > 0.4f && i % 2) v.uv = {0.95f, 0.95f}, v.pos.z += 0.004f;
        else if (v.nrm.z > 0.2f) v.uv = {0.294f + v.nrm.x * 0.15f, 0.703f + v.nrm.y * 0.15f};
        if (i % 7 == 0) v.pos.x = -v.pos.x;
    }
    for (size_t i = eyes; i + 5 < m.vertices.size(); i += 2)
        if (m.vertices[i].nrm.z > 0.3f) {
            for (size_t k : {size_t(1), size_t(3), size_t(5)}) m.indices.push_back(uint32_t(i + k));
            m.meshes[0].primitives[1].indexCount += 3;
        }
    m.meshes[1].morphTargetNames = m.meshes[0].morphTargetNames;
    part(1, 0, rings / 2, {0, 1.6f, 0}, 1, 3, true);
    part(2, 2, 12, {0, 0.05f, 0.09f}, 0.3f, 0, false);
    m.finalize();
    return m;
}
void add(Digest& d, const render::Model& m) {
    for (const auto& v : m.vertices) d.add(v.pos), d.add(v.nrm), d.add(float3{v.tangent.x, v.tangent.y, v.tangent.z}), d.add(v.uv.x), d.add(v.uv.y);
    for (const auto& mesh : m.meshes)
        for (const auto& p : mesh.primitives)
            for (float x : p.morphDeltas) d.add(x);
}

uint64_t forms() {
    Digest d;
    Random r(3);
    const auto schema = HumanFaceShape::schema();
    for (const char* name : {"face", "VividHead"}) {
        const auto source = head(30, name);
        for (int turn = 0; turn < 12; ++turn) {
            HumanFaceShape s;
            s.meshes = {name};
            if (turn % 2 && s.meshes[0] == "face") s.meshes.push_back("brows");
            for (const auto& f : schema.items())
                if (turn > 8 || r.below(6) == 0) s.values[f.getStr("key")] = number(r, float(f["max"].toDouble()));
            for (int k = 0; k < (turn % 3) * 6; ++k)
                s.landmarks.push_back({{number(r, 0.5f) + 0.5f, number(r, 0.5f) + 0.5f, number(r, 0.5f) + 0.5f},
                                       {number(r, 0.5f) + 0.5f, number(r, 0.5f) + 0.5f, number(r, 0.5f) + 0.5f}, 0.05f + float(k) * 0.05f, 0.3f});
            if (turn % 4 == 3 && s.meshes.size() == 1) s.identities = {{"two", 0.4f}, {"one", 0.35f}};
            auto m = source;
            applyHumanFaceShape(m, s);
            add(d, m);
        }
        HumanFaceShape one;
        one.meshes = {name};
        const auto board = humanFacePickSurface(source, one);
        d.add(board.lo), d.add(board.hi);
        for (const auto& p : board.triangles) d.add(p);
        int hits = 0;
        for (int i = 0; i < 400; ++i) {
            HumanFaceHit hit;
            const float3 from{number(r, 0.2f), 1.6f + number(r, 0.2f), 0.5f}, to{number(r, 0.05f), 1.6f + number(r, 0.08f), 0};
            if (raycastHumanFace(board, from, to - from, hit)) ++hits, d.add(hit.point), d.add(hit.normal), d.add(hit.distance);
            float u = -1, v = -1;
            if (humanFaceUvAt(source, one, i % 2 ? std::vector<std::string>{"Skin"} : std::vector<std::string>{}, number(r, 0.5f) + 0.5f, number(r, 0.5f) + 0.5f, u, v)) d.add(u), d.add(v);
        }
        check(hits > 250, "ways meet the face");
        const auto scan = head(41, "scan");
        for (const auto& l : faceShapeFromScan(source, scan, one, 0.03f, 0.7f).landmarks) d.add(l.from), d.add(l.to);
    }
    for (const auto& f : schema.items()) {
        for (char c : f.getStr("key") + f.getStr("label")) d.add(float(static_cast<unsigned char>(c)));
        d.add(float(f["min"].toDouble())), d.add(float(f["max"].toDouble()));
    }
    return d.h;
}

uint64_t mixer() {
    Digest d;
    Random r(11);
    for (int turn = 0; turn < 60; ++turn) {
        FaceController f(turn % 5 == 0 ? 0.0f : 0.01f * float(r.below(30)));
        for (int k = 0; k < 25; ++k) {
            switch (r.below(7)) {
                case 0: f.set(Layer(r.below(3)), Channel(r.below(52)), number(r, 1.3f)); break;
                case 1: f.setEmotion(Emotion(r.below(7)), number(r, 1.2f)); break;
                case 2: f.setViseme(Viseme(r.below(6)), number(r, 1.2f)); break;
                case 3: {
                    std::array<float, kVisemeCount> w{};
                    for (float& x : w) x = number(r, 1);
                    f.setVisemeWeights(w, number(r, 1.2f));
                    break;
                }
                case 4: f.setLayerWeight(Layer(r.below(3)), number(r, 1.2f)); break;
                case 5: f.clear(Layer(r.below(3))); break;
                default: r.below(4) ? (void)f.advance(0.002f * float(r.below(40))) : f.snap();
            }
            d.add(f.frame());
        }
    }
    for (const char* name : humanPreviewExpressions)
        for (int i = 0; i < 60; ++i) d.add(humanPreviewExpressionFrame(name, float(i) * 0.031f));
    HumanExpressionTransition way;
    HumanPreviewAnimation s;
    for (int i = 0; i < 400; ++i) {
        if (i % 23 == 0) s.expression = humanPreviewExpressions[r.below(8)];
        s.playing = i % 90 < 80;
        d.add(way.sample(s, 0.016f));
    }
    for (size_t i = 0; i < kChannelCount; ++i)
        for (char c : channelName(Channel(i))) d.add(float(c));
    return d.h;
}

uint64_t idle() {
    Digest d;
    Random r(5);
    for (int turn = 0; turn < 40; ++turn) {
        HumanIdleFaceSettings s;
        s.seed = uint32_t(r.below(1u << 30)) * 7u;
        s.saccades = turn % 4 != 0;
        s.expressions = turn % 2;
        s.expressionPeriod = 12.0f + float(r.below(50));
        s.expressionIntensity = float(r.below(101)) / 100.0f;
        if (turn % 3) s.microMotion = float(r.below(101)) / 100.0f, s.lidRest = 0.004f * float(r.below(100));
        s.subtle = turn % 5 == 1;
        FaceController f(0);
        for (int i = 0; i < 200; ++i) {
            const float t = float(i) * 0.37f + float(turn) * 40.0f;
            check(humanIdleFace(f, t, s), "a face moves");
            f.snap();
            d.add(f.frame());
        }
        d.add(humanIdleBlink(float(turn) * 0.1f)), d.add(humanIdleNaturalBlink(float(turn) * 0.1f, s.seed)), d.add(humanIdleDrift(float(turn), s.seed, 3));
        d.add(humanIdleGaze(float(turn), s.seed)[1]), d.add(humanIdleMildMood(float(turn), s)[0]), d.add(humanIdleHash(s.seed, uint32_t(turn) * 100000000u));
    }
    return d.h;
}

template <class F> double best(F&& f, int times = 7) {
    double out = 1e30;
    for (int i = 0; i < times; ++i) {
        const auto start = std::chrono::steady_clock::now();
        f();
        out = std::min(out, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - start).count());
    }
    return out;
}
void times() {
    const auto source = head(150, "face");
    HumanFaceShape s;
    s.meshes = {"face"};
    auto m = source;
    const double copy = best([&] { m = source; m.finalize(); });
    s.values = {{"width", 0.1f}, {"noseTip", 0.02f}};
    std::printf("two controls %.0f us", best([&] { m = source; applyHumanFaceShape(m, s); }, 5) - copy);
    const auto schema = HumanFaceShape::schema();
    for (const auto& f : schema.items()) s.values[f.getStr("key")] = 0.01f;
    std::printf(", all %.0f", best([&] { m = source; applyHumanFaceShape(m, s); }, 5) - copy);
    s.values.clear();
    for (int i = 0; i < 128; ++i) s.landmarks.push_back({{float(i % 11) / 11.0f, float(i) / 128.0f, 0.9f}, {float(i % 11) / 11.0f, float(i) / 128.0f, 0.92f}, 0.18f, 1});
    std::printf(", 128 places %.0f", best([&] { m = source; applyHumanFaceShape(m, s); }, 5) - copy);
    s.landmarks.clear();
    s.identities = {{"one", 0.3f}, {"two", 0.2f}};
    std::printf(", ready faces %.0f", best([&] { applyHumanFaceShape(m, s); }, 40));
    s.identities.clear();
    const auto scan = head(200, "scan");
    std::printf(", scan %.0f", best([&] { faceShapeFromScan(source, scan, s, 0.05f, 1); }, 3));
    const auto board = humanFacePickSurface(source, s);
    std::printf(", board %.0f", best([&] { humanFacePickSurface(source, s); }, 5));
    HumanFaceHit hit;
    std::printf(", 100 ways %.0f", best([&] { for (int i = 0; i < 100; ++i) raycastHumanFace(board, {0.001f * float(i % 30), 1.6f, 1}, {0, 0, -1}, hit); }));
    float u, v;
    std::printf(", skin at %.0f\n", best([&] { humanFaceUvAt(source, s, {"Skin"}, 0.4f, 0.5f, u, v); }));
    volatile float sum = 0;
    FaceController f;
    f.setEmotion(Emotion::Fear);
    std::printf("1000 steps of a mixer %.0f us", best([&] { for (int i = 0; i < 1000; ++i) f.advance(0.001f); }));
    std::printf(", moods %.0f", best([&] { for (int i = 0; i < 1000; ++i) f.setEmotion(Emotion(i % 7), 0.5f); }));
    std::printf(", mouths %.0f", best([&] { for (int i = 0; i < 1000; ++i) f.setVisemeWeights({0.1f, 0.2f, 0.1f, 0.3f, 0, 0.2f}, 1); }));
    HumanIdleFaceSettings idle;
    std::printf(", idle %.0f", best([&] { for (int i = 0; i < 1000; ++i) humanIdleFace(f, float(i) * 0.1f, idle); }));
    idle.microMotion = 0.5f, idle.expressions = true;
    std::printf(", alive %.0f", best([&] { for (int i = 0; i < 1000; ++i) humanIdleFace(f, float(i) * 0.1f, idle); }));
    std::printf(", talk %.0f", best([&] { for (int i = 0; i < 1000; ++i) sum = sum + humanPreviewExpressionFrame("talk", float(i) * 0.1f).values[24]; }));
    Channel c;
    std::printf(", names %.0f\n", best([&] { for (int i = 0; i < 1000; ++i) channelFromName(i % 2 ? "mouthUpperUpLeft" : "VIVID_ID_one", c); }));
}
}

int main(int count, char**) {
    if (count > 1) return times(), 0;
    const uint64_t a = forms(), b = mixer(), c = idle();
    std::printf("faces %016llx mixer %016llx idle %016llx\n", (unsigned long long)a, (unsigned long long)b, (unsigned long long)c);
    return failed;
}
