// Pictures of a model that must fit into a budget and the triangle of a model under the mouse (engine/render/ModelTextureBudget.h,
// ModelSurfacePicking.h): the same as in the old C++. NEMI_TIME=1 prints how long it takes.
#include "engine/render/ModelSurfacePicking.h"
#include "engine/render/ModelTextureBudget.h"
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


static Image picture(int most) {
    Image i;
    i.width = 1 + upTo(most), i.height = 1 + upTo(most);
    i.repeat = chance(500), i.nearest = chance(300);
    i.rgba.resize(size_t(i.width) * size_t(i.height) * 4);
    for (auto& b : i.rgba) b = uint8_t(next());
    if (chance(300)) i.sharedRgba = std::make_shared<std::vector<uint8_t>>(std::move(i.rgba)), i.rgba.clear();
    return i;
}

static void budgets() {
    int lower = 0;
    for (int n = 0; n < 250; ++n) {
        Model a, b;
        for (Model* m : {&a, &b})
            for (int k = upTo(7); k > 0; --k) {
                Image i = picture(chance(200) ? 400 : 150);
                i.name = std::to_string(k);
                if (chance(80)) i.importedLinearRadiance = true;
                if (chance(80)) i.virtualFallbackMaxDimension = 64;
                if (chance(50)) i.width = 0;
                if (chance(80)) i.compressed = std::make_shared<CompressedImage>(), i.compressed->levels.resize(size_t(upTo(3)), std::vector<uint8_t>(size_t(5000)));
                m->images.push_back(std::move(i));
            }
        const uint64_t room = chance(200) ? 0 : chance(100) ? 1 : uint64_t(upTo(600000));
        const int start = chance(600) ? 0 : 1 + upTo(200);
        if (chance(500)) {
            const auto r = applyModelTextureBudget({&a, nullptr, &b}, room, start);
            put(uint32_t(r.budgetBytes)), put(uint32_t(r.estimatedBytesBefore)), put(uint32_t(r.estimatedBytesAfter)), put(uint32_t(r.maxDimension)), put(uint32_t(r.images));
            put(uint32_t(r.reduced)), put(uint32_t(r.compressedKept)), put(uint32_t(r.notReducible)), put(uint32_t(r.reason.size())), put(uint32_t(r.largest.size()));
            for (const auto& e : r.largest) put(uint32_t(e.bytes)); // of those with the same size the old code took any
            lower += int(r.reduced);
        } else {
            ModelTextureBudgetLedger l;
            l.budgetBytes = room;
            l.apply(a, "a"), l.apply(b, "b");
            const auto t = l.totals();
            put(uint32_t(t.budget)), put(uint32_t(t.before)), put(uint32_t(t.used)), put(uint32_t(t.cap)), put(uint32_t(t.images)), put(uint32_t(t.reduced)), put(uint32_t(t.compressedKept));
            put(uint32_t(t.overBudget));
            for (const auto& e : t.models) put(uint32_t(e.before)), put(uint32_t(e.after)), put(uint32_t(e.images)), put(uint32_t(e.reduced)), put(uint32_t(e.cap));
        }
        for (const Model* m : {&a, &b})
            for (const Image& i : m->images) {
                put(uint32_t(i.width)), put(uint32_t(i.height)), put(uint32_t(modelImageGpuBytes(i))), put(uint32_t(modelImageReducible(i)));
                for (const uint8_t v : i.sharedRgba ? *i.sharedRgba : i.rgba) gHash = (gHash ^ v) * 16777619u;
            }
    }
    for (const double g : {-1., 0., .5, 2., 3., 4., 8.}) put(uint32_t(autoTextureBudgetMiB(g, true))), put(uint32_t(autoTextureBudgetMiB(g, false)));
    if (lower < 100) ++gFailed, std::printf("FAIL too few smaller pictures: %d\n", lower);
    expect("texture budget", 0xb204de99);
}

static Material skin(int pictures) {
    Material m;
    m.alpha = AlphaMode(upTo(3));
    m.alphaCutoff = some(0, 1), m.doubleSided = chance(500), m.vertexColors = chance(300);
    m.baseColor.w = some(0, 1.2f);
    m.baseTex = chance(600) ? upTo(pictures + 1) : -1;
    if (chance(500)) m.uvScale.x = some(-3, 3), m.uvScale.y = some(-3, 3), m.uvRotation = some(-4, 4), m.uvOffset.x = some(-1, 1), m.uvOffset.y = some(-1, 1);
    return m;
}

static Model shape(int triangles) {
    Model m;
    for (int k = 1 + upTo(3); k > 0; --k) m.images.push_back(picture(12));
    if (chance(100)) m.images[0].rgba.resize(3);
    for (int k = 1 + upTo(3); k > 0; --k) m.materials.push_back(skin(int(m.images.size())));
    for (int k = 1 + upTo(3); k > 0; --k) {
        auto& mesh = m.meshes.emplace_back();
        mesh.deformable = chance(50);
        for (int n = 1 + upTo(3); n > 0; --n) {
            Primitive p;
            p.firstIndex = uint32_t(m.indices.size()), p.firstVertex = uint32_t(m.vertices.size());
            p.material = upTo(int(m.materials.size()) + 1) - 1;
            const int corners = 3 + upTo(triangles);
            p.boundsMin = {1e9f, 1e9f, 1e9f}, p.boundsMax = {-1e9f, -1e9f, -1e9f};
            for (int c = 0; c < corners; ++c) {
                ModelVertex v{};
                v.pos = place(2), v.uv.x = some(-1, 2), v.uv.y = some(-1, 2), v.color = next() << 24 | 0xffffff;
                p.boundsMin = min3(p.boundsMin, v.pos), p.boundsMax = max3(p.boundsMax, v.pos);
                m.vertices.push_back(v);
            }
            p.vertexCount = chance(800) ? uint32_t(corners) : 0;
            for (int c = 1 + upTo(triangles) * 3; c > 0; --c) m.indices.push_back(chance(5) ? next() << 8 : p.firstVertex + uint32_t(upTo(corners)));
            p.indexCount = uint32_t(m.indices.size()) - p.firstIndex;
            if (chance(30)) p.indexCount += 9999;
            if (chance(30)) p.morphTargets = 1;
            mesh.primitives.push_back(p);
        }
    }
    for (int k = 1 + upTo(4); k > 0; --k) {
        Node n;
        n.mesh = upTo(int(m.meshes.size()) + 2) - 1, n.skin = chance(50) ? 0 : -1;
        m.nodes.push_back(n);
        const float3 at = place(1), axis = place(1);
        const float angle = some(-3, 3), size = some(-2, 2);
        m.bindWorld.push_back(mat4::trs(at, quat::axisAngle(axis, angle), {size, 1, 1}));
    }
    return m;
}

static void picks() {
    int hits = 0;
    for (int n = 0; n < 1500; ++n) {
        const Model m = shape(20);
        const auto other = std::vector<Material>{skin(1), skin(1)};
        const std::vector<int> named{-1, 1, 0};
        const float3 at = place(1);
        const mat4 world = mat4::translate(at);
        std::vector<mat4> posed = m.bindWorld;
        std::reverse(posed.begin(), posed.end());
        for (int k = 0; k < 8; ++k) {
            const float3 from = place(6), to = place(1);
            float3 way = normalize(to - from);
            if (chance(100)) way = {0, chance(500) ? 1.f : -1.f, 0};
            if (chance(20)) way = way * 1.2f;
            const size_t most = chance(50) ? size_t(upTo(30)) : 1000000;
            const bool p = chance(200), o = chance(200), q = chance(200);
            const auto h = pickModelSurface(m, world, from, way, most, p ? &posed : nullptr, o ? &other : nullptr, q ? &named : nullptr);
            put(h.distance), put(uint32_t(h.node)), put(uint32_t(h.mesh)), put(uint32_t(h.primitive)), put(uint32_t(h.triangle));
            hits += bool(h);
        }
        for (const Material& s : m.materials) {
            float2 uv;
            uv.x = some(-2, 2), uv.y = some(-2, 2);
            put(modelPickAlpha(m, s, uv));
        }
        const float3 a = place(1), b = place(1), c = place(1), from = place(2), way = place(1);
        put(rayModelTriangle(from, way, a, b, c));
        const float far = some(0, 3);
        put(uint32_t(rayModelBounds(from, way, a, b, world, far)));
    }
    if (hits < 3000) ++gFailed, std::printf("FAIL too few hits: %d\n", hits);
    expect("picked models", 0x7d8850fa);
}

static void times() {
    Model m;
    m.images.push_back(picture(1)), m.images[0].width = m.images[0].height = 1024, m.images[0].sharedRgba.reset(), m.images[0].rgba.assign(1024 * 1024 * 4, 9);
    timed("a picture of 1024 to 512", 5, [&](int) { int w, h; gKeep = halveRgba8(m.images[0].rgba, 1024, 1024, w, h).size(); });
    timed("budget of a picture that fits", 2000, [&](int) { gKeep = applyModelTextureBudget({&m}, 1u << 30).images; });
    gState = 7;
    Model big = shape(30000);
    while (big.indices.size() < 150000) big = shape(30000);
    for (auto& s : big.materials) s.alpha = AlphaMode::Opaque;
    std::printf("%zu triangles\n", big.indices.size() / 3);
    timed("a ray through them", 5, [&](int) { gKeep = size_t(pickModelSurface(big, mat4{}, {0, 0, 9}, {0, 0, -1}).triangle); });
    Model small = shape(3);
    timed("a ray through a few", 2000, [&](int) { gKeep = size_t(pickModelSurface(small, mat4{}, {0, 0, 9}, {0, 0, -1}).triangle); });
}

int main() {
    budgets(), picks(), times();
    if (!gFailed) std::puts("texture budget and picked models: as before");
    return gFailed;
}
