// Light that is worked out when a scene loads: rays, light maps, probes, bounces, the grid of the lamps, how open a mesh is, and the files.
// The recorded results are those of the C++ before.
#include "engine/render/LightGridCache.h"
#include "engine/render/MeshOcclusionCache.h"
#include "engine/render/ProbeEnvironment.h"
#include "engine/render/StaticPointBounce.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <string>
using namespace nemi;
using namespace nemi::render;

static uint64_t state = 1;
static uint32_t below(uint32_t n) {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return uint32_t(state % n);
}
static float between(float a, float b) { return a + (b - a) * float(below(1u << 20u)) / float(1u << 20u); }
static float3 spot(float side) {
    const float x = between(-side, side), y = between(-side, side), z = between(-side, side);
    return {x, y, z};
}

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
static void add(float4 v) { add(v.x), add(v.y), add(v.z), add(v.w); }
static void add(const std::string& s) {
    add(int(s.size()));
    for (const char c : s) add(int(uint8_t(c)));
}
template <class T> static void add(const std::vector<T>& list) {
    add(int(list.size()));
    for (const T& v : list) add(v);
}
static void add(const StaticPointShadow& s) { add(s.resolution), add(s.distances), add(s.normals), add(s.squares); }
static void add(const StaticDiffuseField& f) {
    add(f.origin), add(f.spacing), add(f.nx), add(f.ny), add(f.nz), add(int(f.occludeAmbient));
    for (const auto& p : f.probes) {
        for (const auto* list : {&p.irradiance, &p.sun, &p.sky})
            for (const float4 v : *list) add(v);
        add(p.skyVisibility), add(p.visibility);
    }
}
static void add(const StaticLightGrid& g) { add(g.texels), add(g.origin), add(g.size), add(g.maxCellLights); }

static int failed = 0;
static void expect(const char* what, uint32_t want) {
    if (dump) std::fprintf(dump, "# %s\n", what);
    if (hash != want) std::printf("FAIL %s: %08x, want %08x\n", what, hash, want), failed = 1;
    hash = 2166136261u;
}
// The message of an error, or "".
template <class F> static void refused(F&& f) {
    try {
        f();
        add(0);
    } catch (const std::runtime_error&) { add(1); }
}

// Loose triangles, no two of which share an edge: at an edge it is open which of both a ray meets.
static StaticShadowGeometry loose(int count, float side) {
    StaticShadowGeometry g;
    for (int i = 0; i < count; ++i) {
        const float3 a = spot(side), b = spot(side * .3f), c = spot(side * .3f);
        g.triangles.push_back({a, a + b, a + c, below(9)});
    }
    for (int i = 0; i < 8; ++i) {
        const float r = between(0, 1), v = between(0, 1), b = between(0, 1);
        g.albedos.push_back({r, v, b});
    }
    g.build();
    return g;
}

static PointLight lamp(float side) {
    PointLight l;
    l.pos = spot(side);
    l.radius = between(1, 6);
    const float r = between(0, 1), v = between(0, 1), b = between(0, 1);
    l.color = {r, v, b};
    l.intensity = between(0, 4);
    l.sourceRadius = below(2) ? between(0, 1.5f) : 0;
    return l;
}

static void rays() {
    for (int round = 0; round < 60; ++round) {
        const auto g = loose(int(below(400)) + (round % 9 ? 1 : 0), 10);
        for (int i = 0; i < 300; ++i) {
            const float3 from = spot(12);
            float3 way = spot(1);
            if (!below(5)) way = {below(2) ? 1.f : -1.f, 0, 0};
            way = normalize(way);
            float3 normal, albedo;
            add(g.distance(from, way, 30, &normal, &albedo));
            add(normal), add(albedo);
            add(g.distance(from, way, between(1, 9)));
        }
        const float3 from = spot(3);
        add(g.bake(from, 9, 4 + int(below(9))));
        add(g.bakeMoments(from, 5, 4, 1 + int(below(5))));
        refused([&] { (void)g.bake(from, below(2) ? -1.f : std::numeric_limits<float>::infinity(), 16); });
        refused([&] { (void)g.bake(from, 1, below(2) ? 3 : 257); });
        refused([&] { (void)g.bakeMoments(from, 1, below(2) ? 3 : 65); });
        refused([&] { (void)g.bakeMoments(from, 1, 8, below(2) ? 0 : 9); });
        for (int face = 0; face < 6; ++face) {
            const float u = between(-1, 1), v = between(-1, 1);
            add(StaticShadowGeometry::cubeDirection(face, u, v));
        }
    }
    expect("rays", 0x1dd51eba);
}

static void probes() {
    for (int round = 0; round < 40; ++round) {
        const auto g = loose(int(below(200)), 5);
        const float3 low = spot(3);
        const float a = between(0, 3), b = between(0, 3), c = between(0, 3), spacing = between(.5f, 2);
        auto f = makeDiffuseVolume(g, low, low + float3{a, b, c}, spacing);
        const float3 sun = spot(1);
        const int samples = 16 + int(below(30)), bounces = 1 + int(below(4));
        const bool shown = below(2);
        bakeProbeEnvironment(g, f, sun, samples, between(3, 30), bounces, shown);
        add(f);
        for (int i = 0; i < 40; ++i) {
            const float3 at = spot(6), n = normalize(spot(1));
            add(runtimeSkyIrradiance(g, f, at, n));
        }
        std::vector<PointLight> lamps;
        for (uint32_t i = below(4); i > 0; --i) lamps.push_back(lamp(3));
        const int rays = 4 + int(below(29));
        const float strength = between(0, 2);
        const auto bounce = bakePointBounce(g, lamps, rays, between(1, 4), strength);
        add(int(bounce.size()));
        for (const auto& s : bounce) add(s.normal), add(s.light.pos), add(s.light.radius), add(s.light.color), add(s.light.intensity), add(s.light.groundY), add(int(s.light.spot()));
        add(bakeDiffuseField(g, lamps, bounce, between(1.5f, 4)));
        std::vector<ProbeTransportLink> links;
        for (int i = 0; i < 20; ++i) {
            const float3 at = spot(5), n = normalize(spot(1)), way = normalize(spot(1)), color = spot(1);
            appendProbeTransport(links, g, f, below(uint32_t(f.probes.size())), at, n, way, color);
        }
        add(int(links.size()));
        for (const auto& l : links) {
            add(int(l.receiver)), add(l.count);
            for (size_t k = 0; k < size_t(l.count); ++k) add(int(l.sources[k])), add(l.weights[k]);
        }
        propagateProbeTransport(f, links, 16, 1 + int(below(4)));
        add(f);
        refused([&] { bakeProbeEnvironment(g, f, {0, 0, 0}, 32); });
        refused([&] { bakeProbeEnvironment(g, f, {0, 1, 0}, below(2) ? 15 : 129); });
        refused([&] { bakeProbeEnvironment(g, f, {0, 1, 0}, 32, 1001); });
        refused([&] { (void)makeDiffuseVolume(g, {0, 0, 0}, {-1, 0, 0}, 1); });
        refused([&] { (void)makeDiffuseVolume(g, {0, 0, 0}, {90, 90, 90}, 1); });
        refused([&] { (void)bakePointBounce(g, lamps, 3); });
        refused([&] { (void)bakePointBounce(g, lamps, 8, 21); });
        refused([&] { (void)bakeDiffuseField(g, lamps, bounce, 5); });
    }
    expect("probes", 0xb5ce5677);
}

static StaticPointShadow map(int size, float far) {
    StaticPointShadow s;
    s.resolution = size;
    s.bias = between(0, .1f);
    s.fastFilter = below(2);
    if (!below(3)) s.emitterNormal = normalize(spot(1));
    const bool normals = below(2);
    for (int i = 0; i < 6 * size * size; ++i) {
        s.distances.push_back(between(0, far));
        if (normals) s.normals.push_back(spot(1));
    }
    return s;
}

static void spoil(StaticDiffuseField& f) {
    const float bad = below(2) ? std::numeric_limits<float>::quiet_NaN() : -1;
    auto& p = f.probes[below(uint32_t(f.probes.size()))];
    switch (below(6)) {
    case 0: p.sun[below(3)].y = std::numeric_limits<float>::infinity(); break;
    case 1: p.visibility.distances[below(96)] = bad; break;
    case 2: p.visibility.distances.pop_back(); break;
    case 3: p.visibility.resolution = 8; break;
    case 4: f.nx += 1; break;
    default: f.spacing = .1f;
    }
}

static void grids() {
    for (int round = 0; round < 80; ++round) {
        std::vector<PointLight> lamps;
        for (uint32_t i = below(30); i > 0; --i) lamps.push_back(below(9) || lamps.empty() ? lamp(8) : lamps[below(uint32_t(lamps.size()))]);
        std::vector<StaticPointShadow> maps;
        for (size_t i = 0; i < lamps.size(); ++i) maps.push_back(below(3) ? StaticPointShadow{} : map(16, 5));
        const auto g = loose(int(below(60)), 5);
        const float3 low = spot(3);
        const float a = between(0, 6), b = between(0, 6), c = between(0, 6);
        StaticDiffuseField f = makeDiffuseVolume(g, low, low + float3{a, b, c}, 2);
        if (below(2)) bakeProbeEnvironment(g, f, {0, 1, .3f}, 16, 20);
        if (below(2))
            for (auto& p : f.probes) {
                p.visibility.squares.clear();
                for (int i = 0; i < 96; ++i) p.visibility.normals.push_back(spot(1));
            }
        const bool shadows = below(2), field = below(2);
        StaticLightGrid grid;
        const float cell = between(.5f, 3);
        refused([&] { grid.build(lamps, cell, shadows ? &maps : nullptr, field ? &f : nullptr); });
        add(grid);
        add(int(grid.indexLights(lamps)));
        for (size_t i = 0; i < lamps.size(); ++i) {
            for (const uint32_t t : grid.lightRecords[i]) add(int(t));
            add(grid.bakedRadiance[i]);
            std::vector<uint32_t> changed{7};
            const float r = between(0, 2);
            const float b = below(9) ? 1.f : -1.f;
            const bool told = below(5);
            add(int(grid.setLightScale(i, {r, 1, b}, told ? &changed : nullptr)));
            for (const uint32_t t : changed) add(int(t));
        }
        add(int(grid.setLightScale(lamps.size(), {1, 1, 1})));
        add(grid.texels);
        const float3 sun = spot(3), sky = spot(3);
        auto joined = grid;
        joined.combineEnvironment({std::abs(sun.x), std::abs(sun.y), std::abs(sun.z)}, {std::abs(sky.x), std::abs(sky.y), std::abs(sky.z)});
        add(joined.texels);
        refused([&] { joined.combineEnvironment(sun, sky); });
        if (!grid.texels.empty()) {
            auto bytes = encodeLightGrid(grid, 5);
            add(bytes.substr(0, 200)), add(bytes.substr(bytes.size() - 8));
            add(decodeLightGrid(bytes, 5));
            refused([&] { (void)decodeLightGrid(bytes, 6); });
            for (int i = 0; i < 6; ++i) {
                auto bad = bytes;
                bad[below(i % 2 ? 64 : uint32_t(bytes.size()))] ^= char(1u << below(8));
                refused([&] { (void)decodeLightGrid(bad, 5); });
            }
            // Spoiled rows with a right sum over all bytes.
            for (int i = 0; i < 12; ++i) {
                auto bad = grid;
                auto& t = bad.texels[below(below(2) ? uint32_t(bad.texels.size()) : uint32_t(bad.size.x * bad.size.y * bad.size.z))];
                const float x = below(2) ? between(-9, 3000) : float(int(below(300)) - 9);
                (below(4) == 0 ? t.x : below(3) == 0 ? t.y : below(2) ? t.z : t.w) = x;
                if (!below(5)) bad.maxCellLights = 513;
                const auto again = encodeLightGrid(bad, 5);
                refused([&] { (void)decodeLightGrid(again, 5); });
            }
        }
        refused([&] { grid.build(lamps, .1f); });
        if (!lamps.empty()) {
            auto bad = lamps;
            switch (below(5)) {
            case 0: bad[0].radius = 0; break;
            case 1: bad[0].intensity = -1; break;
            case 2: bad[0].color.y = 1.5f; break;
            case 3: bad[0].pos.x = std::numeric_limits<float>::quiet_NaN(); break;
            default: bad[0].pos.x = 900;
            }
            refused([&] { grid.build(bad, 1); });
            maps.pop_back();
            refused([&] { grid.build(lamps, 1, &maps); });
            maps.push_back(map(16, 5));
            switch (below(4)) {
            case 0: maps.back().distances.pop_back(); break;
            case 1: maps.back().distances[5] = -1; break;
            case 2: maps.back().emitterNormal = {0, 2, 0}; break;
            default: maps.back().normals.resize(7);
            }
            refused([&] { grid.build(lamps, 1, &maps); });
        }
        spoil(f);
        refused([&] { grid.build(lamps, 1, nullptr, &f); });
    }
    expect("grids", 0xeb6bedd9);
}

static Model model(int meshes) {
    Model m;
    const int looks = 1 + int(below(4));
    m.materials.resize(size_t(looks));
    for (auto& a : m.materials) {
        a.doubleSided = below(2);
        if (!below(6)) a.alpha = AlphaMode::Mask;
        if (!below(6)) a.shading = ShadingModel::Skin;
        if (!below(6)) a.team = TeamMode::Tint;
        if (!below(9)) a.transparent = true;
        if (!below(40)) a.vertexOcclusion = true;
        if (!below(40)) a.team = TeamMode::VertexAlpha;
    }
    for (int k = 0; k < meshes; ++k) {
        MeshDef mesh;
        mesh.deformable = !below(8);
        for (uint32_t parts = 1 + below(3); parts > 0; --parts) {
            Primitive p;
            p.material = int(below(uint32_t(looks)));
            p.firstIndex = uint32_t(m.indices.size());
            const auto first = uint32_t(m.vertices.size());
            const uint32_t count = 3 + below(20);
            for (uint32_t i = 0; i < count; ++i) {
                ModelVertex v;
                v.pos = spot(1);
                v.nrm = below(20) ? normalize(spot(1)) : float3{};
                if (!below(200)) v.color = 0xff8080ffu;
                if (!below(900)) v.color = 0x80ffffffu;
                m.vertices.push_back(v);
            }
            p.indexCount = 3 * (1 + below(12)) + below(2);
            for (uint32_t i = 0; i < p.indexCount; ++i) m.indices.push_back(first + below(count));
            if (!below(60)) m.indices.back() = 0;
            if (!below(12)) p.morphTargets = 1;
            if (!below(12)) p.jointPalette = {0, 1};
            mesh.primitives.push_back(p);
        }
        m.meshes.push_back(mesh);
    }
    return m;
}

static void add(const Model& m) {
    for (const auto& v : m.vertices) add(int(v.color >> 24)), add(int(v.color & 0xffffff));
    for (const auto& a : m.materials) add(int(a.vertexOcclusion)), add(int(a.backOcclusion)), add(int(a.vertexColors));
}

static void meshes() {
    for (int round = 0; round < 300; ++round) {
        Model m = model(1 + int(below(4)));
        const Model before = m;
        const float radius = between(.02f, 2);
        const int rays = 16 + int(below(60));
        const uint64_t key = meshOcclusionKey(m, radius, rays);
        add(int(key & 0xffffff)), add(int(key >> 40));
        refused([&] { add(int(bakeMeshOcclusion(m, radius, rays))); });
        add(m);
        const auto bytes = encodeMeshOcclusion(m, key);
        add(bytes);
        Model again = before;
        refused([&] { decodeMeshOcclusion(again, bytes, key); });
        add(again);
        for (int i = 0; i < 4; ++i) {
            auto bad = bytes;
            bad[below(uint32_t(bytes.size()))] ^= char(1u << below(8));
            refused([&] { decodeMeshOcclusion(again, i ? bad : bytes.substr(0, below(uint32_t(bytes.size()))), key); });
        }
        add(again);
        Model moved = before;
        moved.vertices[below(uint32_t(moved.vertices.size()))].pos.x += below(2) ? 1e-7f : .5f;
        refused([&] { decodeMeshOcclusion(moved, bytes, key); });
        refused([&] { bakeMeshOcclusion(moved, radius, 15); });
        refused([&] { bakeMeshOcclusion(moved, .01f, 32); });
        const auto g = loose(int(below(30)), 1);
        const float3 at = spot(1), n = below(9) ? spot(1) : float3{};
        add(localDiffuseVisibility(g, at, n, radius, rays));
    }
    expect("meshes", 0xecdae05f);
}

template <class F> static void time(const char* what, int count, F&& f) {
    double best = 1e30;
    for (int k = 0; k < 7; ++k) {
        const auto from = std::chrono::steady_clock::now();
        for (int i = 0; i < count; ++i) f(i);
        best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - from).count() / count);
    }
    std::printf("%-34s %14.0f\n", what, best);
}

static float sink;
static void times() {
    state = 7;
    // A room of small tiles, as the corners of a scene are: neighbours share their edges.
    StaticShadowGeometry g;
    g.albedos = {{.5f, .4f, .3f}};
    for (int side = 0; side < 6; ++side)
        for (int y = 0; y < 60; ++y)
            for (int x = 0; x < 60; ++x) {
                const auto at = [&](int i, int k) {
                    const float u = float(i) / 30 - 1, v = float(k) / 30 - 1, h = 9 + std::sin(float(i) * .7f) * std::cos(float(k) * .9f);
                    float3 p{u * 9, v * 9, side % 2 ? h : -h};
                    if (side / 2 == 1) p = {p.y, p.z, p.x};
                    if (side / 2 == 2) p = {p.z, p.x, p.y};
                    return p;
                };
                g.triangles.push_back({at(x, y), at(x + 1, y), at(x + 1, y + 1)});
                g.triangles.push_back({at(x, y), at(x + 1, y + 1), at(x, y + 1)});
            }
    const auto given = g.triangles;
    time("tree of 43200 triangles", 1, [&](int) { g.triangles = given, g.build(); });
    std::vector<float3> from, way;
    for (int i = 0; i < 1000; ++i) from.push_back(spot(7)), way.push_back(normalize(spot(1)));
    time("one ray", 1000, [&](int i) { sink += g.distance(from[size_t(i)], way[size_t(i)], 50); });
    time("one ray with its colour", 1000, [&](int i) {
        float3 n, a;
        sink += g.distance(from[size_t(i)], way[size_t(i)], 50, &n, &a) + n.x + a.x;
    });
    time("light map of 64", 1, [&](int i) { sink += g.bake(from[size_t(i)], 30, 64).distances[5]; });
    StaticDiffuseField f;
    time("75 probes", 1, [&](int) { f = makeDiffuseVolume(g, {-4, -4, -4}, {4, 0, 4}, 2); });
    time("sun and sky, 1 bounce", 1, [&](int) { bakeProbeEnvironment(g, f, {0, 1, 0}, 64, 50); });
    time("sun and sky, 3 bounces", 1, [&](int) { bakeProbeEnvironment(g, f, {0, 1, 0}, 64, 50, 3); });
    std::vector<PointLight> lamps;
    for (int i = 0; i < 8; ++i) lamps.push_back(lamp(5)), lamps.back().radius = 20;
    std::vector<StaticBounceSource> bounce;
    time("bounce of 8 lamps", 1, [&](int) { bounce = bakePointBounce(g, lamps, 16, 4); });
    time("probes of a bounce", 1, [&](int) { sink += bakeDiffuseField(g, lamps, bounce, 4).probes[0].irradiance[0].x; });
    lamps.clear();
    for (int i = 0; i < 300; ++i) lamps.push_back(lamp(20));
    std::vector<StaticPointShadow> maps;
    for (int i = 0; i < 300; ++i) maps.push_back(i % 10 ? StaticPointShadow{} : map(64, 5));
    StaticLightGrid grid;
    time("grid of 300 lamps", 1, [&](int) { grid.build(lamps, 2); });
    time("grid with 30 light maps", 1, [&](int) { grid.build(lamps, 2, &maps); });
    time("find the lamps", 1, [&](int) { sink += float(grid.indexLights(lamps)); });
    std::vector<uint32_t> changed;
    time("dim a lamp", 300, [&](int i) {
        changed.clear();
        grid.setLightScale(size_t(i), {float(changed.capacity() % 2) + between(0, 1), 1, 1}, &changed);
    });
    std::string bytes;
    time("file of a grid", 1, [&](int) { bytes = encodeLightGrid(grid, 1); });
    time("read a grid", 1, [&](int) { sink += decodeLightGrid(bytes, 1).texels[0].x; });
    time("grid with probes", 1, [&](int) { grid.build(lamps, 2, nullptr, &f); });
    time("one sky for all probes", 1, [&](int) {
        auto joined = grid;
        joined.combineEnvironment({1, 2, 3}, {3, 2, 1});
        sink += joined.texels[9].x;
    });
    Model m;
    m.materials.resize(1), m.meshes.resize(1);
    for (const auto& t : given)
        for (const float3 p : {t.a, t.b, t.c}) {
            ModelVertex v;
            v.pos = p, v.nrm = normalize(p * -1.f);
            if (m.vertices.size() < 9000) m.vertices.push_back(v), m.indices.push_back(uint32_t(m.indices.size()));
        }
    Primitive p;
    p.indexCount = uint32_t(m.indices.size());
    m.meshes[0].primitives.push_back(p);
    const Model clean = m;
    time("how open 9000 corners are", 1, [&](int) { m = clean, bakeMeshOcclusion(m, 1, 64); });
    uint64_t key = 0;
    time("key of a mesh", 1, [&](int) { key = meshOcclusionKey(m, 1, 64); });
    time("file of a mesh", 1, [&](int) { bytes = encodeMeshOcclusion(m, key); });
    time("read a mesh", 1, [&](int) { decodeMeshOcclusion(m, bytes, key); });
}

int main() {
    if (const char* file = std::getenv("NEMI_DUMP")) dump = std::fopen(file, "w");
    if (std::getenv("NEMI_TIME")) {
        times();
        return sink == 12345.f;
    }
    rays(), probes(), grids(), meshes();
    if (dump) std::fclose(dump);
    if (!failed) std::puts("baked light: ok");
    return failed;
}
