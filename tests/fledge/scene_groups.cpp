// Groups of a scene of still models, the simplified models for them and what is far enough (engine/render/SceneGroups.h): the same as in the old C++.
// NEMI_TIME=1 prints how long it takes.
#ifndef SG_OLD
#include "engine/render/SceneGroups.h"
#endif
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace nemi;
using namespace nemi::render;
static uint32_t gState = 1, gHash = 2166136261u;
static int gFailed = 0;
static uint32_t next() { return gState = gState * 1664525u + 1013904223u, gState >> 8; }
static int upTo(int n) { return int(next() % uint32_t(n)); }
static bool chance(int perThousand) { return upTo(1000) < perThousand; }
static float some(float lo, float hi) { return lo + (hi - lo) * float(next() % 65536) / 65535.f; }
static void put(uint32_t v) {
    for (int i = 0; i < 4; ++i, v >>= 8) gHash = (gHash ^ (v & 255)) * 16777619u;
}
static void put(float v) {
    if (v == 0) v = 0;
    uint32_t bits;
    std::memcpy(&bits, &v, 4);
    put(std::isnan(v) ? 0x7fc00000u : bits);
}
static void expect(const char* what, uint32_t want) {
    if (gHash != want) ++gFailed, std::printf("FAIL %s: %08x, want %08x\n", what, gHash, want);
    gHash = 2166136261u;
}
static volatile size_t gKeep;
template <class F> static void timed(const char* what, int n, F f) {
    if (!std::getenv("NEMI_TIME")) return;
    double best = 1e30;
    for (int k = 0; k < 7; ++k) {
        const auto t = std::chrono::steady_clock::now();
        for (int i = 0; i < n; ++i) f(i);
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t).count() / n);
    }
    std::printf("%s %.3f us\n", what, best);
}
static float3 place(float size) {
    float3 v;
    v.x = some(-size, size), v.y = some(-size, size), v.z = some(-size, size);
    return v;
}
static void put(float3 v) { put(v.x), put(v.y), put(v.z); }
static mat4 matrix(float far) {
    const float3 at = place(far), axis = place(1);
    const float angle = some(-3, 3), x = some(-2, 2), y = some(.2f, 2), z = chance(20) ? 0 : some(.2f, 2);
    return mat4::trs(at, quat::axisAngle(axis, angle), {x, y, z});
}

static std::vector<SceneGroupPlan> grove(int count, bool rows) {
    std::vector<SceneBounds> boxes;
    std::vector<float3> places;
    for (int i = 0; i < count; ++i) {
        mat4 m = matrix(100);
        if (rows) m.at(0, 3) = float(upTo(5)), m.at(2, 3) = float(upTo(4));
        const float3 low = place(2), size = place(1);
        boxes.push_back(sceneBounds(m, low, low + float3{std::fabs(size.x), std::fabs(size.y), std::fabs(size.z)}));
        places.push_back(m.transformPoint({}));
    }
    return planSceneGroups(boxes, places);
}
static void trees() {
    for (int n = 0; n < 1500; ++n) {
        const int count = 1 + upTo(chance(100) ? 300 : 40);
        for (const auto& g : grove(count, chance(300))) {
            put(uint32_t(g.left)), put(uint32_t(g.right)), put(g.bounds.min), put(g.bounds.max);
            for (size_t id : g.ids) put(uint32_t(id));
        }
    }
    expect("trees of groups", 0xbcdcab3b);
}

static std::vector<ModelVertex> cloud(int count) {
    std::vector<ModelVertex> out;
    for (int i = 0; i < count; ++i) {
        ModelVertex v{};
        v.pos = place(3), v.nrm = normalize(place(1)), v.uv.x = some(0, 1), v.uv.y = some(0, 1);
        const float3 t = place(1);
        v.tangent = {t.x, t.y, t.z, chance(500) ? 1.f : -1.f};
        if (chance(10)) v.nrm = {}, v.tangent = {};
        v.color = next(), v.joints[1] = uint8_t(next()), v.weights[2] = uint8_t(next());
        out.push_back(v);
    }
    return out;
}
static void joined() {
    for (int n = 0; n < 1500; ++n) {
        std::vector<ModelVertex> to;
        std::vector<uint32_t> sides;
        std::vector<Primitive> parts;
        const int materials = 1 + upTo(5);
        for (int k = upTo(6); k >= 0; --k) {
            const auto from = cloud(3 + upTo(60));
            std::vector<uint32_t> list;
            const int low = upTo(int(from.size()));
            for (int i = 3 * upTo(40); i > 0; --i) list.push_back(uint32_t(low + upTo(int(from.size()) - low)));
            Primitive p;
            p.material = upTo(materials), p.firstIndex = uint32_t(sides.size()), p.indexCount = uint32_t(list.size());
            const mat4 m = matrix(50);
            joinSceneTriangles(m, from, list, to, sides);
            parts.push_back(p);
            put(sceneStretch(m));
        }
        joinSceneParts(sides, parts, size_t(materials));
        for (const auto& p : parts) put(uint32_t(p.material)), put(p.firstIndex), put(p.indexCount);
        for (uint32_t i : sides) put(i);
        for (const auto& v : to) put(v.pos), put(v.nrm), put(v.uv.x), put(v.uv.y), put(v.tangent.x), put(v.tangent.y), put(v.tangent.z), put(v.tangent.w), put(v.color), put(uint32_t(v.joints[1])), put(uint32_t(v.weights[2]));
        std::vector<int> drawn;
        const int kinds = 1 + upTo(9);
        for (int i = upTo(300); i > 0; --i) drawn.push_back(upTo(kinds));
        put(uint32_t(sceneDraws(drawn)));
    }
    expect("joined models", 0xc4d7fa83);
}

static void choices() {
    int far = 0;
    for (int n = 0; n < 30000; ++n) {
        SceneView v;
        const float3 eye = place(60), to = place(10);
        const float wide = some(.3f, 1.5f), aspect = some(.5f, 2);
        v.width = 100 + upTo(3000), v.height = 100 + upTo(2000), v.zeroToOne = chance(500);
        v.clip = mat4::perspective(wide, aspect, .1f, 500, v.zeroToOne) * mat4::lookAt(eye, to, {0, 1, 0});
        const float3 low = place(20), size = place(3);
        const float3 high = low + float3{std::fabs(size.x), std::fabs(size.y), std::fabs(size.z)};
        const float largest = some(1, 600), error = some(0, .2f), most = some(.1f, 8);
        const bool a = sceneFar(v, low, high, largest), b = sceneFar(v, low, high, largest, error, most);
        put(uint32_t(a)), put(uint32_t(b)), far += b;
        const uint32_t drawn = chance(50) ? 0 : next() % 3000000u, wanted = 1 + next() % 2000000u;
        put(sceneErrorScale(some(1, 32), drawn, wanted));
    }
    if (far < 2000 || far > 25000) ++gFailed, std::printf("FAIL far: %d\n", far);
    expect("what is far", 0x86005700);
}

static void times() {
    gState = 7;
    timed("groups of 2000", 5, [&](int) { gKeep = grove(2000, false).size(); });
    const auto from = cloud(20000);
    std::vector<uint32_t> list;
    for (int i = 0; i < 60000; ++i) list.push_back(uint32_t(std::clamp(i / 3 + upTo(60) - 30, 0, 19999)));
    const mat4 m = matrix(50);
    timed("20000 triangles of one", 5, [&](int) {
        std::vector<ModelVertex> to;
        std::vector<uint32_t> sides;
        joinSceneTriangles(m, from, list, to, sides);
        gKeep = to.size();
    });
    SceneView v;
    v.clip = mat4::perspective(1, 1.5f, .1f, 500, false) * mat4::lookAt({30, 30, 30}, {}, {0, 1, 0}), v.width = 1920, v.height = 1080;
    timed("is a group far", 100000, [&](int) { gKeep = size_t(sceneFar(v, {1, 1, 1}, {2, 2, 2}, 256, .01f, 2)); });
}

int main() {
    trees(), joined(), choices(), times();
    if (!gFailed) std::puts("scene groups: as before");
    return gFailed;
}
