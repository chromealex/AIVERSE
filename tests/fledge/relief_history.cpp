// The rays of reliefs in two frames (engine/render/MacroSurfaceRay{History,Planar*,Triangle*,Virtual*,ClusterIndices,RasterBudget}.h and
// MacroTemporalReceivers.h): matrices, receivers and their table, budgets, pieces and patches of models, the pixels that show them. The recorded
// results are those of the C++ before.
#include "engine/render/MacroSurfaceRayRasterBudget.h"
#include "engine/render/MacroSurfaceRayStrataProof.h"
#include "engine/render/MacroSurfaceRayTriangleLargeResolve.h"
#include "engine/render/MacroSurfaceRayVirtualPage.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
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
static float3 point(double most) {
    const float x = real(-most, most), y = real(-most, most), z = real(-most, most);
    return {x, y, z};
}

static uint32_t hash = 2166136261u;
static FILE* dump;
static void add(double v) {
    if (dump) std::fprintf(dump, "%.17g\n", v);
    uint64_t bits = 0;
    if (v != 0) std::memcpy(&bits, &v, 8);
    if (v != v) bits = 1;
    for (int i = 0; i < 8; ++i) hash = (hash ^ uint32_t((bits >> (8 * i)) & 255u)) * 16777619u;
}
static uint32_t taken(const char* what) {
    if (dump) std::fprintf(dump, "# %s\n", what);
    const uint32_t out = hash;
    hash = 2166136261u;
    return out;
}
static int failed = 0;
static void expect(const char* what, uint32_t want) {
    const uint32_t is = taken(what);
    if (is != want) std::printf("FAIL %s: %08x, want %08x\n", what, is, want), failed = 1;
}
static void add(float2 v) { add(v.x), add(v.y); }
static void add(float3 v) { add(v.x), add(v.y), add(v.z); }
static void add(float4 v) { add(v.x), add(v.y), add(v.z), add(v.w); }
static void add(const mat4& m) {
    for (const float v : m.m) add(v);
}
template <class T> static void addFloats(const T& x) {
    float v[sizeof(T) / 4];
    std::memcpy(v, &x, sizeof x);
    for (const float f : v) add(f);
}

// ---- matrices and points

static const float kOdd[] = {NAN, INFINITY, -INFINITY, 0, 1e30f, 1};

static mat4 turned(float3 axis, float angle, float3 at) {
    const float l = length(axis);
    axis = l > .01f ? axis * (1 / l) : float3{0, 0, 1};
    const float c = std::cos(angle), s = std::sin(angle), t = 1 - c;
    mat4 m = mat4::identity();
    m.m[0] = t * axis.x * axis.x + c, m.m[1] = t * axis.x * axis.y + s * axis.z, m.m[2] = t * axis.x * axis.z - s * axis.y;
    m.m[4] = t * axis.x * axis.y - s * axis.z, m.m[5] = t * axis.y * axis.y + c, m.m[6] = t * axis.y * axis.z + s * axis.x;
    m.m[8] = t * axis.x * axis.z + s * axis.y, m.m[9] = t * axis.y * axis.z - s * axis.x, m.m[10] = t * axis.z * axis.z + c;
    m.m[12] = at.x, m.m[13] = at.y, m.m[14] = at.z;
    return m;
}

static mat4 place(double most) {
    if (chance(20)) return mat4::identity();
    const float3 axis = point(1);
    const float angle = chance(30) ? 0 : real(-3, 3);
    const float3 at = point(most);
    return turned(axis, angle, at);
}

static mat4 spoiled(mat4 m, uint32_t percent) {
    if (!chance(percent)) return m;
    const uint32_t at = below(16), how = below(3);
    if (how == 0) m.m[at] = kOdd[below(6)];
    else if (how == 1) m.m[at] += real(-.001, .001);
    else m.m[at] *= 1.00004f;
    return m;
}

static Camera camera(double size) {
    Camera c;
    c.target = point(size * .1);
    c.distance = real(size * .8, size * 2);
    c.pitch = real(-.3, .3), c.yaw = real(-.3, .3);
    c.ortho = chance(35);
    c.fovY = real(.2, 1);
    c.zNear = c.distance * real(.1, .5), c.zFar = c.distance * real(2, 20);
    return c;
}

static void matrices() {
    RigidTemporalFrame a, b;
    for (int i = 0; i < 30000; ++i) {
        mat4 m = spoiled(place(2), 40);
        add(rigidTemporalTransform(m));
        const Camera cam = camera(1);
        const bool zero = chance(50);
        mat4 view = cam.proj(1.5f, zero) * cam.view();
        view = spoiled(view, 10);
        mat4 inv = mat4::identity();
        const bool good = surfaceRayPointInverse(view, inv);
        add(good);
        if (good) add(inv);
        for (auto* f : {&a, &b}) {
            f->certified = chance(97);
            f->identity.count = f->identity.depthMembers = chance(95) ? 1 : below(40);
            if (chance(3)) f->identity.depthMembers++;
        }
        a.world = m, b.world = chance(5) ? m : spoiled(place(2), 5);
        mat4 out = mat4::identity();
        add(validRigidTemporalFrame(a)), add(rigidMacroPreviousProjection(a, b, view, out)), add(out);
    }
    expect("matrices", 0x114a0fedu);
    for (int i = 0; i < 60000; ++i) {
        const Camera cam = camera(1);
        const bool zero = chance(50);
        const mat4 view = cam.proj(1.5f, zero) * cam.view();
        const float3 step = point(chance(50) ? 1e-6 : 1e-3);
        const mat4 then = view * mat4::translate(step);
        mat4 back = mat4::identity(), backThen = mat4::identity();
        const bool good = surfaceRayPointInverse(view, back) && surfaceRayPointInverse(then, backThen);
        add(good);
        if (!good) continue;
        const float x = real(-.02, 1.02), y = real(-.02, 1.02);
        const float2 uv{chance(1) ? NAN : x, chance(1) ? 0 : y};
        const float depth = chance(3) ? float(below(2)) : chance(2) ? kOdd[below(6)] : real(0, 1);
        float3 at{};
        float unsure = 0;
        const bool seen = surfaceRayPointUnproject(back, uv, depth, zero, at, &unsure);
        add(seen);
        if (seen) add(at), add(unsure);
        add(surfaceRayPointUnproject(back, uv, depth, zero, at));
        SurfaceRayPointCandidate c;
        const uint32_t w = chance(3) ? below(2) * 40000 : 1 + below(1920), h = 1 + below(1080);
        const bool found = surfaceRayHistoryPointCandidate(back, then, uv, depth, zero, w, h, c);
        add(found), add(c.x), add(c.y), add(c.uv), add(c.expectedDepth);
        if (!found) continue;
        const float jump = chance(50) ? 0 : real(-1e-6, 1e-6);
        const float2 exact = chance(50) ? c.uv : uv;
        const float limit = chance(5) ? kOdd[below(6)] : real(0, chance(50) ? .0002 : .01);
        add(surfaceRayHistoryPointMatch(back, backThen, uv, exact, depth, c.expectedDepth + jump, zero, limit));
    }
    expect("points", 0x910aa478u);
}

// ---- receivers

struct Scene {
    std::shared_ptr<const SurfaceRayProgram> programs[2];
    std::vector<std::shared_ptr<const SurfaceRayPlanarChart>> charts;
    std::vector<std::shared_ptr<const SurfaceRayTrianglePatch>> patches;
};

static SurfaceRayProgram program(bool small) {
    const std::string bound = small ? "0.0001" : "0.001";
    const std::string text = R"({"version":1,"size":64,"nodes":[{"id":"a","op":"macroGrains","inputs":[]},{"id":"c","op":"macroHeight","inputs":["a"],"properties":{"amplitudeMetres":)" +
                             std::string(small ? "0.00005" : "0.0002") + R"(,"reliefBoundMetres":)" + bound +
                             R"(}},{"id":"n","op":"normal","inputs":["c"],"properties":{"normalMetric":"physical","reliefBoundMetres":)" + bound +
                             R"(}}],"outputs":{"height":"c","normal":"n"}})";
    std::string error;
    auto p = SurfaceRayProgram::compile(tg::compile(Json::parse(text)), &error);
    if (!p) std::printf("no program: %s\n", error.c_str()), std::exit(1);
    return std::move(*p);
}

// A sheet of nu x nv squares with a picture that repeats every `tile` metres; `bend` turns each column against the one before.
static Model sheet(uint32_t nu, uint32_t nv, float tile, float across, float along, float bend) {
    Model m;
    MeshDef mesh;
    float x = -.5f * float(nu) * across * tile, z = 0;
    const mat4 pose = chance(50) ? mat4::identity() : place(.01);
    std::vector<float> xs{x}, zs{z};
    for (uint32_t i = 0; i < nu; ++i) {
        const float a = bend * float(i);
        x += across * tile * std::cos(a), z += across * tile * std::sin(a);
        xs.push_back(x), zs.push_back(z);
    }
    for (uint32_t j = 0; j <= nv; ++j)
        for (uint32_t i = 0; i <= nu; ++i) {
            ModelVertex v{};
            const float a = bend * (float(i) - .5f);
            v.pos = pose.transformPoint({xs[i], (float(j) - .5f * float(nv)) * along * tile, zs[i]});
            v.nrm = normalize(pose.transformDir({-std::sin(a), 0, std::cos(a)}));
            v.uv = {float(i) * across, float(j) * along};
            m.vertices.push_back(v);
        }
    for (uint32_t j = 0; j < nv; ++j)
        for (uint32_t i = 0; i < nu; ++i) {
            const uint32_t a = j * (nu + 1) + i, b = a + 1, c = b + nu + 1, d = a + nu + 1;
            for (const uint32_t k : {a, b, c, a, c, d}) m.indices.push_back(k);
        }
    Primitive p;
    p.vertexCount = uint32_t(m.vertices.size()), p.indexCount = uint32_t(m.indices.size()), p.material = 0;
    mesh.primitives.push_back(p);
    m.meshes.push_back(std::move(mesh));
    return m;
}

static void spoil(Model& m) {
    auto& v = m.vertices[below(uint32_t(m.vertices.size()))];
    auto& p = m.meshes[0].primitives[0];
    switch (below(14)) {
        case 0: v.pos.x += real(-1e-5, 1e-5); break;
        case 1: v.pos.z += real(-1e-7, 1e-7); break;
        case 2: v.uv.x += real(-.01, .01); break;
        case 3: v.nrm = {0, 1, 0}; break;
        case 4: v.nrm = v.nrm * real(.999, 1.001); break;
        case 5: v.pos.y = NAN; break;
        case 6: v.uv.y = 5000; break;
        case 7: m.indices[below(uint32_t(m.indices.size()))] = below(uint32_t(m.vertices.size())); break;
        case 8: m.indices[below(uint32_t(m.indices.size()))] = 1000000; break;
        case 9: p.indexCount -= 1 + below(3); break;
        case 10: p.vertexCount -= 1; break;
        case 11: p.jointPalette.push_back(1); break;
        case 12: p.firstIndex = 3; break;
        case 13: std::swap(m.indices[0], m.indices[1]); break;
    }
}

static void add(const SurfaceRayPlanarChart& c) {
    add(c.origin), add(c.u), add(c.v), add(c.n), add(c.originUv), add(c.tileMetres);
    for (const auto& k : c.corners) add(k);
    add(c.mesh), add(c.primitive), add(c.firstIndex), add(c.indexCount);
}
static void add(const SurfaceRayTrianglePatch& p) {
    add(p.mesh), add(p.primitive), add(p.firstIndex), add(p.indexCount), add(double(p.faces.size()));
    for (const auto& f : p.faces) {
        add(f.chart);
        for (const auto& n : f.normals) add(n);
        for (const uint32_t i : f.vertexIndices) add(i);
    }
}

static Model someSheet(uint32_t most) {
    const uint32_t nu = 1 + below(most), nv = 1 + below(most);
    const float across = real(.3, 1.2), along = real(.3, 1.2), bend = chance(40) ? 0 : real(-.09, .09);
    return sheet(nu, nv, .01f, across, along, bend);
}

static void add(const SurfaceRayVirtualBounds& b) {
    for (const float v : b.lo) add(v);
    for (const float v : b.hi) add(v);
}

// The boxes of the C++ before were put in order by their middles, those of the package by their low corners: only the tree has to be right, and its
// numbers are recorded apart.
static std::vector<double> trees;
static bool good(const SurfaceRayVirtualBvh& t, uint32_t faces, uint32_t at, uint32_t end, std::vector<char>& seen) {
    const auto& n = t.nodes[at];
    for (const float v : n.bounds.lo) trees.push_back(v);
    for (const float v : n.bounds.hi) trees.push_back(v);
    trees.push_back(n.skip), trees.push_back(n.face);
    if (n.skip != end) return false;
    if (n.face) return n.face <= faces && !seen[n.face - 1]++ && end == at + 1;
    const uint32_t left = at + 1, right = t.nodes[left].skip;
    if (right >= end || !good(t, faces, left, right, seen) || !good(t, faces, right, end, seen)) return false;
    for (size_t k = 0; k < 3; ++k)
        if (n.bounds.lo[k] != std::min(t.nodes[left].bounds.lo[k], t.nodes[right].bounds.lo[k]) || n.bounds.hi[k] != std::max(t.nodes[left].bounds.hi[k], t.nodes[right].bounds.hi[k]))
            return false;
    return true;
}
static void add(const SurfaceRayVirtualBvh& t, uint32_t faces) {
    add(t.count);
    std::vector<char> seen(faces);
    add(t.count == 0 || (t.count == 2 * faces - 1 && good(t, faces, 0, t.count, seen)));
}

static void pieces() {
    for (int i = 0; i < 6000; ++i) {
        Model m = someSheet(chance(60) ? 1 : 5);
        if (chance(40)) spoil(m);
        SurfaceRayPlanarChart chart;
        const bool flat = certifySurfaceRayPlanarChart(m, 0, chance(98) ? 0 : 1, chart);
        add(flat);
        if (flat) add(chart);
        SurfaceRayTrianglePatch patch;
        const uint32_t most = chance(50) ? 16 : 1 + below(130);
        add(certifySurfaceRayTrianglePatch(m, 0, 0, patch, most)), add(patch), add(validSurfaceRayTrianglePatch(patch));
        if (patch.faces.empty()) continue;
        SurfaceRayVirtualPage page;
        const bool paged = packSurfaceRayVirtualPage(patch, page);
        add(paged), add(page.info), add(double(page.texels.size()));
        const size_t first = 2 + 10 * patch.faces.size(), last = first + 2 * page.bvh.count;
        for (size_t k = 0; k < page.texels.size(); ++k)
            if (k < first || k >= last) add(page.texels[k]);
        add(page.bvh, uint32_t(patch.faces.size()));
        for (uint32_t k = 0; k < page.bvh.count; ++k) {
            const auto &a = page.texels[first + 2 * k], &b = page.texels[first + 2 * k + 1];
            const auto& n = page.bvh.nodes[k];
            const SurfaceRayVirtualNode same{{{a.x, a.y, a.z}, {b.x, b.y, b.z}}, uint32_t(a.w), uint32_t(b.w)};
            if (std::memcmp(&same, &n, sizeof n)) add(-1);
        }
        SurfaceRayClusterIndexLookup lookup;
        add(buildSurfaceRayStrataLookup(patch, lookup));
        std::vector<uint32_t> chosen;
        const uint32_t from = below(uint32_t(patch.faces.size()));
        for (size_t k = from; k < patch.faces.size() && chosen.size() < 60; k += 1 + below(3)) {
            const auto& t = patch.faces[k].vertexIndices;
            const uint32_t turn = below(3);
            for (uint32_t c = 0; c < 3; ++c) chosen.push_back(t[(turn + c) % 3]);
        }
        if (chance(10)) std::swap(chosen[0], chosen[1]);
        if (chance(5)) chosen.pop_back();
        if (chance(5)) chosen.push_back(chosen[0]), chosen.push_back(chosen[1]), chosen.push_back(chosen[2]);
        SurfaceRayClusterIndexMatch match;
        add(lookup.match(chosen, match)), add(match.count);
        for (const uint32_t f : match.sourceFaces) add(f);
        const auto own = buildSurfaceRayStrataPatch(patch, lookup, chosen, chance(95) ? below(100000) : 4294967295u);
        add(own != nullptr);
        if (own) add(*own);
        patch.faces[below(uint32_t(patch.faces.size()))].chart.firstIndex += 3;
        add(validSurfaceRayTrianglePatch(patch));
    }
    expect("pieces", 0xf152435fu);
    for (int i = 0; i < 20000; ++i) {
        SurfaceRayVirtualFaceInput f;
        const mat4 m = place(chance(95) ? .1 : 2);
        const auto wide = [](float3 v) { return VirtualVec3{v.x, v.y, v.z}; };
        f.origin = wide({m.m[12], m.m[13], m.m[14]}), f.u = wide({m.m[0], m.m[1], m.m[2]}), f.v = wide({m.m[4], m.m[5], m.m[6]}), f.n = wide({m.m[8], m.m[9], m.m[10]});
        const double size = chance(90) ? .02 : 3;
        for (auto& c : f.metres)
            for (double& v : c) v = real(-size, size);
        if (chance(3)) f.n[below(3)] = kOdd[below(6)];
        if (chance(3)) f.metres[1] = f.metres[0];
        SurfaceRayVirtualBounds b;
        const bool good = surfaceRayVirtualExpandedBounds(f, b);
        add(good);
        if (good) add(b);
        const VirtualVec3 at = wide(point(.1)), to = wide(point(1));
        add(surfaceRayVirtualLineCouldHit(b, at, to, chance(3) ? NAN : real(0, .01)));
    }
    for (int i = 0; i < 4000; ++i) {
        std::vector<SurfaceRayVirtualBounds> list(1 + below(chance(5) ? 140 : 40));
        const bool even = chance(20);
        for (auto& b : list)
            for (size_t k = 0; k < 3; ++k) {
                b.lo[k] = even ? float(below(4)) * .25f : real(-1, 1);
                b.hi[k] = b.lo[k] + (chance(10) ? 0 : real(0, .1));
            }
        if (chance(3)) list[0].lo[1] = NAN;
        SurfaceRayVirtualBvh tree;
        add(buildSurfaceRayVirtualBvh(list, tree)), add(tree, uint32_t(list.size()));
    }
    expect("boxes", 0x30b3ddbbu);
    if (dump) return;
    for (const double v : trees) add(v);
    expect("trees", 0xd61aa5f0u);
}

static Scene scene() {
    Scene s;
    s.programs[0] = std::make_shared<const SurfaceRayProgram>(program(true));
    s.programs[1] = std::make_shared<const SurfaceRayProgram>(program(false));
    while (s.charts.size() < 6) {
        SurfaceRayPlanarChart c;
        const float across = real(.4, 1), along = real(.4, 1);
        if (certifySurfaceRayPlanarChart(sheet(1, 1, .01f, across, along, 0), 0, 0, c)) s.charts.push_back(std::make_shared<const SurfaceRayPlanarChart>(c));
    }
    while (s.patches.size() < 12) {
        SurfaceRayTrianglePatch p;
        const uint32_t nu = s.patches.size() < 6 ? 1 : 1 + below(5);
        const uint32_t nv = 1 + below(s.patches.size() < 6 ? 2 : 6);
        const float across = real(.3, 1), along = real(.3, 1), bend = real(-.03, .03);
        if (certifySurfaceRayTrianglePatch(sheet(nu, nv, .01f, across, along, bend), 0, 0, p, 128)) s.patches.push_back(std::make_shared<const SurfaceRayTrianglePatch>(p));
    }
    return s;
}

struct Shot {
    Camera camera;
    mat4 projection{};
    float2 jitter{};
    bool jittered = false, zero = true;
    uint32_t width = 96, height = 96;
};

static Shot shot(const Shot* before) {
    Shot s;
    if (before) {
        s = *before;
        const float3 step = point(chance(30) ? 0 : chance(70) ? 1e-6 : 1e-4);
        s.camera.target = s.camera.target + step;
        if (chance(10)) s.camera.yaw += real(-.001, .001);
    } else {
        s.camera = camera(.012);
        s.width = 64 + below(64), s.height = 64 + below(64);
        s.jittered = chance(40), s.zero = chance(60);
    }
    s.projection = s.camera.proj(float(s.width) / float(s.height), s.zero) * s.camera.view();
    if (s.jittered) {
        const float x = real(-.45, .45), y = real(-.45, .45);
        s.jitter = {x / float(s.width), y / float(s.height)};
        s.projection = mat4::translate({2 * s.jitter.x, 2 * s.jitter.y, 0}) * s.projection;
    }
    return s;
}

static float3 eyeOf(const Camera& c) { return c.ortho ? normalize(c.eye() - c.target) : c.eye(); }

static TemporalReceiverSource receiver(const Scene& sc, const Shot& s, uint32_t entity) {
    TemporalReceiverSource r;
    const uint32_t kind = below(10);
    r.owner = entity;
    r.revision = 5, r.world = chance(50) ? mat4::identity() : place(.002);
    r.key.entity = 70 + entity, r.key.modelNamespace = 1, r.key.node = entity % 3;
    if (kind < 2) { // not a relief
        r.key.indexCount = 6, r.mode = uint8_t(below(4));
        return r;
    }
    auto& p = r.graphHistory;
    r.mode = 3, r.historyEligible = false, r.graphCurrentOnly = true;
    p.generation = p.planarProgram = sc.programs[chance(85) ? 0 : 1];
    if (kind < 6) {
        p.planarChart = sc.charts[below(uint32_t(sc.charts.size()))];
        r.key.indexCount = p.planarChart->indexCount;
    } else {
        p.trianglePatch = sc.patches[below(uint32_t(sc.patches.size()))];
        r.key.indexCount = p.trianglePatch->indexCount;
        if (kind == 9) p.strataPairedOnly = r.key.strataCluster = true, r.key.modelNamespace = uint64_t(reinterpret_cast<uintptr_t>(p.trianglePatch.get()));
    }
    p.projection = s.projection, p.ray = eyeOf(s.camera), p.featureMetres = p.planarProgram->minFeature();
    p.vertex.id = 1, p.index.id = 2, p.geometryRevision = 3, p.materialRevision = 4, p.indexCount = r.key.indexCount;
    p.width = s.width, p.height = s.height, p.orthographic = s.camera.ortho, p.zeroToOne = s.zero;
    p.nativeJitterGrid = s.jittered, p.jitterUv = s.jitter;
    return r;
}

static void spoil(TemporalReceiverSource& r, const Scene& sc) {
    auto& p = r.graphHistory;
    switch (below(28)) {
        case 0: r.owner = below(3) * 70000; break;
        case 1: r.key.entity = 0; break;
        case 2: r.key.frameLocal = true; break;
        case 3: r.key.strataCluster = !r.key.strataCluster; break;
        case 4: r.mode = uint8_t(below(6)); break;
        case 5: r.historyEligible = !r.historyEligible; break;
        case 6: r.graphCurrentOnly = !r.graphCurrentOnly; break;
        case 7: r.revision++; break;
        case 8: r.world = spoiled(r.world, 100); break;
        case 9: p.generation = std::make_shared<const int>(1); break;
        case 10: p.planarChart = std::make_shared<const SurfaceRayPlanarChart>(*sc.charts[0]); break;
        case 11: p.trianglePatch = std::make_shared<const SurfaceRayTrianglePatch>(*sc.patches[0]); break;
        case 12: p.planarProgram.reset(); break;
        case 13: p.projection = spoiled(p.projection, 100); break;
        case 14: p.ray = p.ray * 1.0001f; break;
        case 15: p.ray.x = kOdd[below(6)]; break;
        case 16: p.featureMetres = below(2) ? p.featureMetres * 2 : -1; break;
        case 17: p.vertex.id = below(3); break;
        case 18: p.index.id = below(5); break;
        case 19: p.geometryRevision++; break;
        case 20: p.firstIndex += 3; break;
        case 21: p.indexCount += below(4); break;
        case 22: p.baseVertex = int(below(3)) - 1; break;
        case 23: p.width = below(3) * 20000; break;
        case 24: p.orthographic = !p.orthographic; break;
        case 25: p.nativeJitterGrid = !p.nativeJitterGrid; break;
        case 26: p.jitterUv.x += .001f; break;
        case 27: p.strataPairedOnly = !p.strataPairedOnly; break;
    }
}

static void add(const ReceiverMotionMappings& rows) {
    for (const auto& r : rows) addFloats(r);
}
static void add(const SurfaceRayPlanarResolvePlan& p, const Scene& sc) {
    addFloats(p.uniforms);
    add(p.program == sc.programs[0].get() ? 1 : p.program ? 2 : 0), add(p.sites), add(p.estimatedPixels);
}
static void add(const SurfaceRayPlanarReplayView& v) { add(v.projection), add(v.inverse), add(v.ray), add(v.width), add(v.height), add(v.orthographic), add(v.zeroToOne); }
static void add(const SurfaceRayPlanarRasterQuery& q) { add(q.query.chart), add(q.query.toward), add(q.base), add(q.toward), add(q.reserve); }
static void add(const SurfaceRayPairResult& r) { addFloats(r); }

static int looked, met, planned;

// Rays of pixels that show a relief in both frames.
static void pixels(const Scene& sc, const TemporalReceiverSource& now, const TemporalReceiverSource& before) {
    const auto& p = now.graphHistory;
    const bool patch = p.trianglePatch != nullptr;
    SurfaceRayPlanarReplayView v, w;
    SurfaceRayTriangleReplayView tv, tw;
    const bool good = patch ? makeSurfaceRayTriangleReplayView(now, tv) && makeSurfaceRayTriangleReplayView(before, tw)
                            : makeSurfaceRayPlanarReplayView(now, v) && makeSurfaceRayPlanarReplayView(before, w);
    add(good), add(patch ? sameSurfaceRayTriangleSource(before, now) : sameSurfaceRayPlanarSource(before, now));
    if (!good) return;
    if (patch) v = tv.raster, w = tw.raster;
    else add(surfaceRayPlanarProjectedPixels(v));
    add(v);
    for (int i = 0; i < 6; ++i) {
        const uint32_t x = chance(3) ? p.width : p.width / 4 + below(p.width / 2), y = p.height / 4 + below(p.height / 2);
        SurfaceRayTriangleRasterQuery q, old;
        float depth = 1, depthThen = 1;
        const auto root = [&](const auto& view, const auto& tview, uint32_t px, uint32_t py, SurfaceRayTriangleRasterQuery& out, float& d) {
            if (!(patch ? surfaceRayTriangleRasterQuery(tview, px, py, out) : surfaceRayPlanarRasterQuery(view, px, py, out.ray))) return false;
            const auto hit = view.program->trace(out.ray.query);
            return patch ? surfaceRayTriangleRootDepth(tview, out, hit, px, py, d) : surfaceRayPlanarRootDepth(view, out.ray, hit, d);
        };
        if (patch) {
            uint32_t face = 0;
            float unsure = 0;
            add(surfaceRayTriangleLocate(tv, x, y, face, &unsure)), add(face), add(unsure);
        }
        const bool seen = root(v, tv, x, y, q, depth);
        add(seen), add(q.face), add(q.ray);
        if (!seen) continue;
        add(depth);
        const float route = p.nativeJitterGrid ? 4 : 3;
        SurfaceRayPlanarRasterSample a{x, y, {depth, float(now.owner), 0, route}, depth};
        SurfaceRayPointCandidate c;
        const bool found = patch ? surfaceRayTrianglePreviousCandidate(now, before, a, c) : surfaceRayPlanarPreviousCandidate(now, before, a, c);
        add(found), add(c.x), add(c.y), add(c.uv), add(c.expectedDepth);
        ++looked;
        if (!found || !root(w, tw, c.x, c.y, old, depthThen)) continue;
        SurfaceRayPlanarRasterSample b{c.x, c.y, {depthThen, float(before.owner), 0, route}, depthThen};
        const uint32_t wrong = below(30);
        if (wrong == 0) b.metadata.y += 1;
        if (wrong == 1) b.x++;
        if (wrong == 2) b.metadata.w = 2;
        if (wrong == 3) b.nativeDepth = b.metadata.x = b.nativeDepth * 1.00001f;
        SurfaceRayPairResult r;
        uint32_t face = 0;
        const bool same = patch ? verifySurfaceRayTriangleReintersection(now, before, a, b, r, &face) : verifySurfaceRayPlanarReintersection(now, before, a, b, r);
        met += same;
        add(same), add(r), add(face);
    }
    (void)sc;
}

static void receivers() {
    const Scene sc = scene();
    std::vector<TemporalReceiverSource> now, before;
    for (int round = 0; round < 5000; ++round) {
        const Shot then = shot(nullptr);
        Shot here = shot(&then);
        now.clear(), before.clear();
        const uint32_t count = 1 + below(chance(10) ? 33 : 6);
        for (uint32_t i = 1; i <= count; ++i) {
            before.push_back(receiver(sc, then, i));
            auto r = before.back();
            auto& p = r.graphHistory;
            r.owner = count + 1 - i;
            if (chance(3)) r.owner += 70000;
            if (chance(30)) r.world.m[12] += real(-1e-6, 1e-6);
            if (p.generation) p.projection = here.projection, p.ray = eyeOf(here.camera), p.jitterUv = here.jitter;
            now.push_back(r);
        }
        if (chance(30)) spoil(now[below(count)], sc);
        if (chance(30)) spoil(before[below(count)], sc);
        if (chance(3)) now.push_back(now[0]);
        for (const auto& r : now) add(validSurfaceRayHistoryProof(r.graphHistory)), add(validSurfaceRayPlanarSource(r)), add(validSurfaceRayTriangleSource(r));
        add(validTemporalReceiverTable(now)), add(validCompactReceiverTable(now)), add(validTemporalReceiverTable(before));
        add(nativeGraphJitterFrameMatches(now, here.projection, here.width, here.height, here.jitter));
        for (size_t i = 0; i < before.size(); ++i) {
            const auto &a = before[i], &b = now[i];
            add(sameSurfaceRayHistoryGeneration(a.graphHistory, b.graphHistory));
            float2 shift{};
            const bool moved = surfaceRayHistoryPixelShift(a.graphHistory, b.graphHistory, a.world, b.world, shift);
            add(moved);
            if (moved) add(shift);
            mat4 mapped, inverse, clip;
            float near = 0;
            const bool good = surfaceRayHistoryPointProjection(a.graphHistory, b.graphHistory, a.world, b.world, mapped, inverse, near, &clip);
            add(good), add(near);
            if (good) add(mapped), add(inverse), add(clip);
            const auto* old = matchPreviousTemporalReceiver(b, before);
            add(old ? double(old - before.data()) : -1);
            mat4 m = mat4::identity();
            if (old) add(temporalReceiverPreviousProjection(*old, b, then.projection, m)), add(m);
        }
        GraphReceiverMappingContext g{here.projection, here.width, here.height, chance(85), here.jittered, here.jitter, then.jitter};
        if (chance(2)) g.width++;
        if (chance(2)) g.previousJitterUv.x += .001f;
        ReceiverMotionMappings rows;
        uint32_t graphs = 0, points = 0;
        add(buildReceiverMotionMappings(now, before, then.projection, rows, chance(95) ? &g : nullptr, &graphs, &points)), add(graphs), add(points), add(rows);
        SurfaceRayTriangleLargeMappings few;
        add(compactSurfaceRayTriangleMappings(rows, few)), addFloats(few);
        auto used = rows;
        if (chance(5)) addFloats(used[below(4)] = {}), used[below(4)].owners[3] *= 1.5f;
        if (chance(3)) used[1].previousProjection[below(16)] += .001f;
        SurfaceRayPlanarResolvePlan first, second;
        SurfaceRayTriangleResolvePlan third;
        const bool large = chance(50);
        const bool one = makeSurfaceRayPlanarResolvePlan(now, before, used, here.width, here.height, first, 0, large);
        add(one), add(first, sc);
        add(makeSurfaceRayPlanarResolvePlan(now, before, used, here.width, here.height, second, one ? uint32_t(first.uniforms.gate.x) : 1, large)), add(second, sc);
        const uint32_t faces = chance(30) ? 2 : chance(50) ? 16 : 1 + below(130);
        const bool two = makeSurfaceRayTriangleResolvePlan(now, before, used, here.width, here.height, third, faces);
        planned += one + two;
        add(two), add(third.base, sc), addFloats(third.extra), add(third.patch ? double(third.patch->faces.size()) : 0);
        SurfaceRayTriangleLargeExtra all;
        add(packSurfaceRayTriangleLargePatch(third, all)), addFloats(all);
        const uint32_t cap = 1 + below(9000), turn = below(1000);
        const bool rotating = chance(70);
        add(applySurfaceRayPlanarResolveSchedule(first, here.width, here.height, cap, turn, rotating)), add(first, sc);
        auto left = used;
        add(restrictSurfaceRayPlanarPointRows(left, first, second)), add(left);
        left = used;
        add(restrictSurfaceRayStrataPointRows(left, now, third.base)), add(left);
        add(disableSurfaceRayPlanarResolveRow(first, left)), add(left);
        for (size_t i = 0; i < before.size() && i < 4; ++i) pixels(sc, now[i], before[i]);
        for (int i = 0; i < 4; ++i) {
            const auto& r = now[below(uint32_t(now.size()))];
            const float depth = real(0, 1), other = chance(50) ? depth : std::nextafter(std::nextafter(depth, 1.f), chance(50) ? 1.f : 0.f);
            const float4 pixel{chance(3) ? kOdd[below(6)] : depth, float(r.owner & 65535u) + (chance(3) ? .5f : 0), float(r.owner >> 16u), float(1 + below(5))};
            const auto* is = decodeTemporalReceiver(pixel, other, now);
            add(is ? double(is - now.data()) : -1);
        }
    }
    expect("receivers", 0xb6c66d6cu);
    for (int i = 0; i < 100000; ++i) {
        const float depth = chance(5) ? kOdd[below(6)] : real(0, 1);
        const float owner = float(below(34)) + (chance(2) ? .5f : 0), high = chance(2) ? 1.f : 0.f, route = float(below(6));
        const float4 raw{depth, owner, high, route};
        float4 packed{}, out{};
        add(packTemporalReceiverHistory(raw, packed)), add(packed);
        if (chance(10)) (&packed.x)[below(4)] += chance(50) ? 1.f : .5f;
        if (chance(5)) packed.w = float(below(230));
        add(unpackTemporalReceiverHistory(packed, out)), add(out);
        const float near = depth * (chance(50) ? 1 : 1.0000001f);
        add(temporalReceiverDepthMatch(depth, near));
        const float x = real(-1, 1), y = real(-1, 1);
        const float2 jitter{x / 1000, y / 700};
        add(validSurfaceRayNativeJitter(jitter, chance(97) ? 1000 : 0, 700));
    }
    expect("pixels", 0x30adc847u);
}

static void add(const SurfaceRayBudgetLimits& l) {
    add(double(l.requestedSites)), add(double(l.sites)), add(l.memberLimit), add(int(l.tier)), add(l.adaptive), add(l.timingFresh), add(l.viewGpuMs), add(double(l.sampleSequence));
}

static void budgets() {
    for (int i = 0; i < 20000; ++i) {
        const uint32_t w = below(chance(90) ? 1920 : 5000), h = 1 + below(1080), cap = below(9000);
        const uint64_t turn = below(100000);
        const bool rotating = chance(60);
        const auto s = makeSurfaceRayPlanarSchedule(w, h, cap, turn, rotating);
        add(s.stride), add(s.phaseCode), add(s.sites), add(surfaceRayPlanarResolveStride(w, h));
        for (int k = 0; k < 8; ++k) {
            const uint32_t x = below(w + 2), y = below(h + 2);
            add(surfaceRayPlanarScheduledSite(x, y, w, h, s.stride, s.phaseCode)), add(surfaceRayPlanarResolveSite(x, y, w, h, s.stride));
        }
        add(surfaceRayTriangleLargeSiteCap(cap, below(20)));
    }
    for (int round = 0; round < 600; ++round) {
        SurfaceRayPlanarBudgetGovernor sites;
        SurfaceRayBudgetGovernor rays;
        ReceiverReplayGovernor replay;
        uint64_t number = below(10), frame = 1 + below(100);
        double target = 16;
        uint64_t authored = below(1u << 26u);
        uint32_t w = 1280;
        const double usual = real(5, 40);
        for (int k = 0; k < 120; ++k) {
            number += below(3), frame += 1 + (chance(3) ? below(20) : 0);
            if (chance(1)) target = chance(50) ? 8 : chance(50) ? NAN : -1;
            if (chance(1)) w += 10;
            if (chance(1)) authored = below(1u << 26u);
            const double ms = chance(3) ? kOdd[below(6)] : usual * real(.6, 1.4);
            const uint64_t read = chance(97) ? frame : 0, done = read + below(chance(95) ? 4 : 12) - (chance(3) ? 1 : 0);
            add(sites.observe(number, ms, read, done, target)), add(sites.cap), add(double(sites.lastSequence)), add(sites.low), add(sites.configured);
            sites.encoded(), add(double(sites.ordinal));
            add(rays.observe(w, 720, authored, chance(99) ? frame : 0, number, ms, read, done));
            replay.observe(number, ms, target, chance(90));
            add(replay.throttled), add(replay.high), add(replay.low);
            SurfaceRayRasterBudget b;
            if (chance(20)) b.reset(authored);
            else b.begin(authored, fixedSurfaceRayLimits(below(1u << 26u)));
            for (int n = 0; n < 5; ++n) {
                const uint32_t pw = below(1300), ph = below(700), members = below(20);
                const uint64_t indices = below(20) * 3 + (chance(5) ? 1 : 0), samples = below(1u << 21u);
                add(b.admitReplay(uint64_t(pw) * ph, samples, indices, members)), add(b.admitTemporalReceivers(samples, indices, members));
                add(b.charge(pw, ph, indices, members)), add(double(b.remainingSites())), add(b.remainingMembers());
            }
            add(b.stats.budgetRejected), add(b.stats.replayBudgetRejected), add(b.stats.temporalReceiverBudgetRejected), add(double(b.stats.chargedSites)), add(b.stats.attempts);
            add(b.stats.limits);
        }
    }
    expect("budgets", 0x8ec3a15du);
}

// ---- what a model keeps

static void add(const std::shared_ptr<const SurfaceRayPlanarCatalog>& c) {
    add(c != nullptr);
    if (!c) return;
    add(double(c->charts.size())), add(double(c->trianglePatches.size())), add(double(c->strataSources.size()));
    for (const auto& x : c->charts) add(x);
    for (const auto& x : c->trianglePatches) add(x);
    for (const auto& x : c->strataSources) add(x);
}

static void flag(const char* name, bool on) {
#ifdef _WIN32
    _putenv_s(name, on ? "1" : "0");
#else
    setenv(name, on ? "1" : "0", 1);
#endif
}

static void models() {
    const auto binding = std::make_shared<const SurfaceRayBinding>(program(true), Image{}, Image{}, 64);
    for (int i = 0; i < 500; ++i) {
        flag("NEMI_MACRO_SURFACE_RAY_REINTERSECTION", chance(95)), flag("NEMI_MACRO_SURFACE_RAY_TRIANGLE_REPLAY", chance(80));
        flag("NEMI_MACRO_SURFACE_RAY_STRATA_REPLAY", chance(50)), flag("NEMI_MACRO_SURFACE_RAY_TRIANGLE_VIRTUAL_CAPTURE", chance(50));
        Model m;
        m.vb.id = 1, m.ib.id = 2, m.geometryRevision = 7;
        m.materials.resize(3);
        m.materials[0].macroSurfaceRay = binding, m.materials[1].macroSurfaceRay = binding;
        if (chance(30)) m.materials[1].uvScale.x = 2;
        const uint32_t meshes = 1 + below(chance(5) ? 120 : 12);
        for (uint32_t k = 0; k < meshes; ++k) {
            MeshDef mesh;
            const uint32_t parts = below(4);
            for (uint32_t j = 0; j < parts; ++j) {
                Model one = someSheet(chance(50) ? 1 : chance(95) ? 4 : 30);
                if (chance(10)) spoil(one);
                auto p = one.meshes[0].primitives[0];
                for (uint32_t& at : one.indices) at += uint32_t(m.vertices.size());
                p.firstIndex += uint32_t(m.indices.size()), p.firstVertex = uint32_t(m.vertices.size()), p.material = int(below(4)) - (chance(5) ? 1 : 0);
                m.vertices.insert(m.vertices.end(), one.vertices.begin(), one.vertices.end()), m.indices.insert(m.indices.end(), one.indices.begin(), one.indices.end());
                mesh.primitives.push_back(p);
            }
            m.meshes.push_back(mesh);
        }
        m.macroSurfaceRayPlanarCatalog = captureSurfaceRayPlanarCatalog(m);
        add(m.macroSurfaceRayPlanarCatalog);
        for (uint32_t k = 0; k < meshes; ++k)
            for (uint32_t j = 0; j < m.meshes[k].primitives.size(); ++j) {
                const auto& p = m.meshes[k].primitives[j];
                const int32_t base = chance(97) ? 0 : 1;
                const auto a = selectedSurfaceRayPlanarChart(m, m.materials[0], k, j, p.firstIndex, p.indexCount, m.vb, m.ib, p.firstIndex, base);
                const auto b = selectedSurfaceRayTrianglePatch(m, m.materials[0], k, j, p.firstIndex, p.indexCount, m.vb, m.ib, p.firstIndex, base);
                add(a ? a->firstIndex + 1 : 0), add(b ? b->firstIndex + 1 : 0);
            }
    }
    expect("models", 0x42398774u);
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
    const Scene sc = scene();
    std::vector<TemporalReceiverSource> now, before;
    Shot then = shot(nullptr);
    then.camera.ortho = false, then.jittered = false, then.jitter = {};
    Shot here = shot(&then);
    here.camera.target.x += 1e-6f;
    then.projection = then.camera.proj(float(then.width) / float(then.height), then.zero) * then.camera.view();
    here.projection = here.camera.proj(float(here.width) / float(here.height), here.zero) * here.camera.view();
    for (uint32_t i = 1; now.size() < 8; ++i) {
        auto r = receiver(sc, then, i);
        const auto& p = r.graphHistory;
        const size_t n = before.size();
        if (n < 2 ? p.generation != nullptr : n < 4 ? !p.planarChart : n < 6 ? !p.trianglePatch || p.strataPairedOnly : !p.strataPairedOnly) continue;
        r.world = mat4::identity(), r.owner = uint32_t(n + 1), r.key.entity = 100 + n;
        before.push_back(r);
        if (p.generation) r.graphHistory.projection = here.projection, r.graphHistory.ray = eyeOf(here.camera);
        now.push_back(r);
    }
    GraphReceiverMappingContext g{here.projection, here.width, here.height, true};
    ReceiverMotionMappings rows;
    std::printf("%u rows\n", buildReceiverMotionMappings(now, before, then.projection, rows, &g));
    timed("table of 8", 20000, [&](int) { keep += validTemporalReceiverTable(now); });
    timed("rows of 8 receivers", 2000, [&](int) { keep += buildReceiverMotionMappings(now, before, then.projection, rows, &g); });
    SurfaceRayPlanarResolvePlan plan;
    SurfaceRayTriangleResolvePlan patchPlan;
    timed("plan of a piece", 2000, [&](int) { keep += makeSurfaceRayPlanarResolvePlan(now, before, rows, here.width, here.height, plan, 0, true); });
    timed("plan of a patch", 2000, [&](int) { keep += makeSurfaceRayTriangleResolvePlan(now, before, rows, here.width, here.height, patchPlan, 128); });
    SurfaceRayTriangleLargeMappings few;
    timed("fewer rows", 20000, [&](int) { keep += compactSurfaceRayTriangleMappings(rows, few); });
    timed("rows without a plan", 20000, [&](int) {
        auto copy = rows;
        keep += restrictSurfaceRayPlanarPointRows(copy, plan, patchPlan.base) + restrictSurfaceRayStrataPointRows(copy, now, plan);
    });
    timed("one jitter", 20000, [&](int) { keep += nativeGraphJitterFrameMatches(now, here.projection, here.width, here.height, {.001f, .001f}); });
    timed("rays fully described", 100000, [&](int i) { keep += validSurfaceRayHistoryProof(now[size_t(i % 8)].graphHistory); });
    timed("a rigid matrix", 200000, [&](int i) { keep += rigidTemporalTransform(now[size_t(i % 8)].world); });
    timed("matrix back", 100000, [&](int) {
        mat4 m;
        keep += surfaceRayPointInverse(here.projection, m);
    });
    timed("surface of a pixel", 100000, [&](int i) { keep += decodeTemporalReceiver({.5f, float(i % 8 + 1), 0, 3}, .5f, now) != nullptr; });
    timed("pack a pixel", 200000, [&](int i) {
        float4 a, b;
        packTemporalReceiverHistory({.5f, float(i % 8 + 1), 0, 3}, a);
        keep += unpackTemporalReceiverHistory(a, b);
    });
    timed("a pixel in two frames", 200, [&](int i) {
        const auto &a = now[2], &b = before[2];
        SurfaceRayPlanarReplayView v;
        SurfaceRayPlanarRasterQuery q;
        makeSurfaceRayPlanarReplayView(a, v);
        SurfaceRayPairResult r;
        float d = 1;
        const uint32_t x = here.width / 2 + uint32_t(i % 8), y = here.height / 2;
        if (surfaceRayPlanarRasterQuery(v, x, y, q)) keep += q.reserve;
        SurfaceRayPlanarRasterSample s{x, y, {d, 3, 0, 3}, d};
        keep += verifySurfaceRayPlanarReintersection(a, b, s, s, r);
    });
    Model large = sheet(8, 8, .01f, .5f, .5f, .02f);
    SurfaceRayTrianglePatch patch;
    SurfaceRayVirtualPage page;
    timed("patch of 128 triangles", 1000, [&](int) { keep += certifySurfaceRayTrianglePatch(large, 0, 0, patch, 128); });
    timed("picture of 128 triangles", 300, [&](int) { keep += packSurfaceRayVirtualPage(patch, page); });
    Model small = sheet(1, 1, .01f, .5f, .5f, 0);
    timed("a flat piece", 50000, [&](int) {
        SurfaceRayPlanarChart c;
        keep += certifySurfaceRayPlanarChart(small, 0, 0, c);
    });
    SurfaceRayClusterIndexLookup lookup;
    SurfaceRayClusterIndexMatch match;
    std::vector<uint32_t> corners(large.indices.begin(), large.indices.begin() + 192);
    timed("sort 128 triangles", 5000, [&](int) { keep += buildSurfaceRayStrataLookup(patch, lookup); });
    timed("find 64 triangles", 5000, [&](int) { keep += lookup.match(corners, match); });
    timed("patch of a cluster", 5000, [&](int) { keep += buildSurfaceRayStrataPatch(patch, lookup, corners, 0) != nullptr; });
    SurfaceRayPlanarBudgetGovernor sites;
    SurfaceRayBudgetGovernor rays;
    timed("cap of places", 200000, [&](int i) { keep += sites.observe(uint64_t(i), 12, 5, 6, 16); });
    timed("limits of rays", 200000, [&](int i) { keep += double(rays.observe(1280, 720, 1u << 24u, uint64_t(i), uint64_t(i), 12, 5, 6).sites); });
    timed("cost of a draw", 200000, [&](int) {
        SurfaceRayRasterBudget b;
        b.begin(1u << 24u, {});
        keep += b.charge(64, 64, 6);
    });
    timed("places of a view", 200000, [&](int i) { keep += makeSurfaceRayPlanarSchedule(1280, 720, 2048, uint64_t(i), true).phaseCode; });
    std::printf("%g\n", keep);
}

int main() {
    if (const char* path = std::getenv("NEMI_DUMP")) dump = std::fopen(path, "w");
    if (std::getenv("NEMI_TIME")) return times(), 0;
    const char* only = std::getenv("NEMI_ROW");
    const auto part = [&](const char* name, void (*f)()) {
        state = 88172645463325252ull;
        if (!only || std::strstr(only, name)) f();
    };
    part("matrices", matrices), part("pieces", pieces), part("receivers", receivers), part("budgets", budgets), part("models", models);
    if (std::getenv("NEMI_COUNT")) std::printf("%d pixels, %d the same, %d plans\n", looked, met, planned);
    if (dump) std::fclose(dump);
    return failed;
}
