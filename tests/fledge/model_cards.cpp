// Pictures and cards that stand for models far away (engine/render/StaticImpostorLod.h, TerraWeaveImpostorAtlas.h, TerraWeaveArborBillboard.h).
// The recorded results are those of the C++ before.
#include "engine/render/ImpostorMaskBounds.h"
#include "engine/render/StaticImpostorLod.h"
#include "engine/render/TerraWeaveImpostorAtlas.h"
#include "engine/world/TerraWeaveTreePresets.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <stdexcept>
using namespace nemi;
using namespace nemi::render;
using namespace nemi::terraweave;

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
static float between(float a, float b) { return a + (b - a) * float(below(1001)) / 1000; }

static uint32_t hash = 2166136261u;
static FILE* dump;
static void add(float v) {
    if (dump) std::fprintf(dump, "%.9g\n", double(v));
    uint32_t bits = 0;
    if (v != 0) std::memcpy(&bits, &v, 4);
    for (int i = 0; i < 4; ++i) hash = (hash ^ ((bits >> (8 * i)) & 255u)) * 16777619u;
}
static void add(int v) { add(float(v)); }
static void add(float3 v) { add(v.x), add(v.y), add(v.z); }
static void add(const std::string& s) {
    for (char c : s) add(int(c));
}
static uint32_t taken(const char* what) {
    if (dump) std::fprintf(dump, "# %s\n", what);
    const uint32_t out = hash;
    hash = 2166136261u;
    return out;
}
static int failed = 0, refused = 0, done = 0;
static void expect(const char* what, uint32_t is, uint32_t want) {
    if (is != want) std::printf("FAIL %s: %08x, want %08x\n", what, is, want), failed = 1;
}
template <class F> static void run(F&& f) {
    try {
        f();
        ++done;
    } catch (const std::exception& e) {
        ++refused;
        add(std::string(e.what()));
    }
}
template <class F> static void timed(const char* what, int times, F&& f) {
    double best = 1e30;
    for (int r = 0; r < 15; ++r) {
        const auto from = std::chrono::steady_clock::now();
        for (int i = 0; i < times; ++i) f();
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - from).count() / times);
    }
    std::printf("%-24s %10.3f us\n", what, best);
}

static void add(const Image& i) {
    add(i.name), add(i.width), add(i.height);
    for (uint8_t b : i.rgba) hash = (hash ^ b) * 16777619u;
    if (dump) {
        const uint32_t before = hash;
        std::fprintf(dump, "picture %08x\n", before);
    }
}
static void add(const Model& m) {
    for (const ModelVertex& v : m.vertices) add(v.pos), add(v.nrm), add(v.uv.x), add(v.uv.y), add(v.tangent.x), add(v.tangent.w), add(int(v.color >> 24u));
    for (uint32_t i : m.indices) add(int(i));
    for (const MeshDef& d : m.meshes) {
        add(d.name);
        for (const Primitive& p : d.primitives) add(int(p.firstVertex)), add(int(p.vertexCount)), add(int(p.firstIndex)), add(int(p.indexCount)), add(p.material);
        for (const ModelLod& l : d.lods) add(l.mesh), add(l.maxPixels);
    }
    for (const Material& a : m.materials) add(a.name), add(a.baseTex), add(a.uvOffset.x), add(a.uvScale.x), add(a.alphaCutoff), add(int(a.castShadow));
    for (const Image& i : m.images) add(i);
}

static Image picture(bool holes) {
    Image i;
    i.name = "p";
    i.width = 1 + int(below(40)), i.height = 1 + int(below(40));
    i.rgba.resize(size_t(i.width) * size_t(i.height) * 4);
    for (size_t k = 0; k < i.rgba.size(); ++k) i.rgba[k] = k % 4 == 3 && !(holes && below(3) == 0) ? 255 : uint8_t(below(256));
    if (!below(12)) i.rgba.resize(i.rgba.size() / 2);
    return i;
}

// Sheets around a middle. The first materials are wood and leaves.
static Model model(int sheets, int nodes, float size) {
    Model m;
    m.path = "m";
    for (int k = 0; k < 2; ++k) m.images.push_back(picture(true));
    const int looks = below(9) ? 2 : 1;
    for (int k = 0; k < looks; ++k) {
        Material a;
        a.name = "a" + std::to_string(k);
        a.baseColor.x = between(0, 1), a.baseColor.y = between(0, 1), a.baseColor.z = between(0, 1), a.baseColor.w = below(5) ? 1.f : between(0, 1);
        a.baseTex = int(below(4)) - 1, a.occlusionTex = int(below(3)) - 1;
        a.alpha = below(2) ? AlphaMode::Mask : AlphaMode::Opaque;
        a.alphaCutoff = between(0.1f, 0.9f);
        a.doubleSided = below(2) != 0;
        a.uvScale.x = between(0.5f, 3), a.uvScale.y = between(0.5f, 3), a.uvOffset.x = between(-1, 1), a.uvOffset.y = between(-1, 1);
        m.materials.push_back(a);
    }
    for (int n = 0; n < nodes; ++n) {
        MeshDef d;
        d.name = "mesh" + std::to_string(n);
        for (int k = 0; k < 2; ++k) {
            Primitive p;
            p.material = below(12) ? int(below(2)) : -1;
            p.firstVertex = uint32_t(m.vertices.size()), p.firstIndex = uint32_t(m.indices.size());
            for (int i = 0; i < sheets; ++i) {
                const float3 a = point(size) + float3{0, size * 1.2f, 0};
                const float wide = below(3) ? size * 0.3f : size * 1.5f;
                for (int c = 0; c < 3; ++c) {
                    ModelVertex v{};
                    v.pos = below(40) ? a + point(wide) : a;
                    v.nrm = below(30) ? point(1) : float3{0, 0, 0};
                    v.uv.x = between(-2, 2), v.uv.y = between(-2, 2);
                    m.indices.push_back(uint32_t(m.vertices.size()));
                    m.vertices.push_back(v);
                }
            }
            p.vertexCount = uint32_t(m.vertices.size()) - p.firstVertex, p.indexCount = uint32_t(m.indices.size()) - p.firstIndex;
            d.primitives.push_back(p);
        }
        Node node;
        node.name = "n" + std::to_string(n), node.mesh = int(m.meshes.size());
        m.meshes.push_back(d), m.nodes.push_back(node);
    }
    m.finalize();
    return m;
}

static TreeProfile profile(int which) {
    const auto& all = botanicalTreePresets();
    return all[size_t(which) % all.size()].profile;
}

static ArborImpostorAtlasSettings small(bool relief) {
    ArborImpostorAtlasSettings s;
    s.tile.width = 32 + below(5) * 8, s.tile.height = 32 + below(10) * 9, s.tile.margin = 2 + below(4), s.azimuthViews = below(3) ? 4 : 8, s.relief = relief;
    return s;
}

int main() {
    if (const char* at = std::getenv("NEMI_DUMP")) dump = std::fopen(at, "w");
    // Two crossed cards.
    for (int i = 0; i < 80; ++i) {
        const int sheets = 1 + int(below(30));
        Model m = model(sheets, i % 20 == 19 ? 2 : 1, between(0.2f, 5));
        StaticImpostorSettings s;
        s.maxPixels = between(-1, 40), s.tile = 40 + int(below(120)), s.fit = ImpostorFit(below(3));
        if (!below(15)) m.indices[below(uint32_t(m.indices.size()))] = 1u << 30;
        std::string why;
        add(int(appendStaticImpostorLod(m, s, &why))), add(why);
        add(m);
    }
    const uint32_t plain = taken("plain");

    // Trees out of their skeleton.
    for (int i = 0; i < 24; ++i) run([&] {
        const TreeProfile p = profile(i);
        ArborBillboardSettings b;
        b.width = 32 + below(100), b.height = 32 + below(100), b.margin = 1 + below(8);
        add(*makeArborBillboardModel(p, below(1000), b));
        const uint32_t seed = below(1000);
        ArborImpostorAtlas a = makeArborImpostorAtlas(p, seed, small(false));
        add(*a.model);
        for (const auto& v : a.viewMaterials) add(v[0].uvOffset.x), add(v[1].uvOffset.x), add(v[1].uvScale.y);
        const int bands[] = {1, 3, 8, 2};
        trimArborImpostorCards(a, bands[below(4)]);
        if (below(2)) enableArborImpostorCasters(a);
        add(*a.model);
    });
    const uint32_t skeletons = taken("skeletons");

    // Trees drawn from their model.
    const TreeProfile oak = profile(0);
    for (int i = 0; i < 70; ++i) run([&] {
        const ArborImpostorAtlasSettings s = small(i % 2 == 1);
        ArborImpostorAtlas a = makeArborImpostorAtlas(oak, 3, s);
        const int sheets = 1 + int(below(60)), nodes = 1 + int(below(2));
        const Model near = model(sheets, nodes, between(0.3f, 4));
        ArborImpostorAtlasSettings other = s;
        if (!below(20)) other.tile.width += 8;
        bakeArborImpostorFromModel(a, near, other);
        add(int(a.trimBakedLayers)), add(*a.model);
        for (const auto& v : a.viewMaterials) add(v[0].normalTex), add(v[1].roughness), add(v[1].baseColor.x);
        const int bands[] = {1, 3, 8};
        trimArborImpostorCards(a, bands[below(3)]);
        add(*a.model);
    });
    const uint32_t crowns = taken("crowns");

    // Boxes and views.
    for (int i = 0; i < 5000; ++i) {
        ImpostorMaskBounds b;
        const int wide = 1 + int(below(300)), tall = 1 + int(below(300));
        for (uint32_t k = below(4); k > 0; --k) {
            const int x = int(below(uint32_t(wide)));
            b.include(x, int(below(uint32_t(tall))));
        }
        const ImpostorRect r = b.select(wide, tall, ImpostorFit(below(3)));
        add(r.left), add(r.top), add(r.right), add(r.bottom);
    }
    for (int i = 0; i < 20000; ++i) run([&] {
        const uint32_t views = i % 97 == 0 ? 5 : 4u << below(3), turn = i % 89 == 0 ? 360000 : below(360000);
        const int64_t far = i % 3 ? 2000 : 999999999;
        const auto place = [&] { return (int64_t(below(2001)) - 1000) * far / 1000; };
        const int64_t x = place(), z = place(), ex = place(), ez = place();
        add(int(selectArborImpostorAzimuth(turn, x, z, ex, i % 101 ? ez : z, views)));
    });
    const uint32_t views = taken("views");
    std::printf("done %d refused %d\n", done, refused);

    if (std::getenv("NEMI_TIME")) {
        state = 9;
        const Model m = model(300, 1, 3), leaves = model(4000, 1, 3);
        timed("copy", 1, [&] { Model c = m; });
        timed("crossed cards", 1, [&] { Model c = m; appendStaticImpostorLod(c); });
        ArborImpostorAtlasSettings s;
        timed("one side of a tree", 1, [&] { (void)makeArborBillboardModel(oak, 7); });
        timed("tree from 8 sides", 1, [&] { (void)makeArborImpostorAtlas(oak, 7, s); });
        ArborImpostorAtlas a = makeArborImpostorAtlas(oak, 7, s);
        timed("model from 8 sides", 1, [&] { bakeArborImpostorFromModel(a, leaves, s); });
        s.relief = true;
        timed("with relief", 1, [&] { bakeArborImpostorFromModel(a, leaves, s); });
        const Model baked = *a.model;
        timed("cut", 1, [&] { *a.model = baked; trimArborImpostorCards(a, 8); });
        uint32_t sum = 0;
        timed("view", 10000, [&] { sum += selectArborImpostorAzimuth(sum % 1000, 5, 7, 1000 + sum % 100, 30, 8); });
        if (sum == 7) std::puts("");
    }
    expect("plain", plain, 0x82d1f3f9);
    expect("skeletons", skeletons, 0xfa7204e2);
    expect("crowns", crowns, 0x8e6e74a2);
    expect("views", views, 0x5d3429a1);
    return failed;
}
