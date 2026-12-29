// Places of a model in the picture of baked light and their file (engine/render/LightmapUv.h). The recorded result is that of the C++ before.
#include "engine/render/LightmapUv.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
using namespace nemi;
using namespace nemi::render;

static uint64_t state = 1;
static uint32_t below(uint32_t n) {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return uint32_t(state % n);
}

static uint32_t hash = 2166136261u;
static void add(const void* data, size_t size) {
    const auto* bytes = static_cast<const uint8_t*>(data);
    for (size_t i = 0; i < size; ++i) hash = (hash ^ bytes[i]) * 16777619u;
}
static void add(uint64_t v) { add(&v, sizeof v); }
static void add(const std::string& s) { add(uint64_t(s.size())), add(s.data(), s.size()); }
static void add(const Model& m) {
    add(uint64_t(m.vertices.size())), add(m.vertices.data(), m.vertices.size() * sizeof(ModelVertex));
    add(uint64_t(m.indices.size())), add(m.indices.data(), m.indices.size() * 4);
    for (size_t i = 0; i < m.meshes.size(); ++i) {
        add(uint64_t(meshHasLightmapUv(m, int(i))));
        for (const auto& p : m.meshes[i].primitives) {
            uint32_t first = 0, count = 0;
            primitiveVertexRange(m, p, first, count);
            for (const uint64_t v : {p.firstVertex, p.vertexCount, p.firstIndex, p.indexCount, first, count, uint32_t(p.lightmapUv), uint32_t(p.morphTargets)}) add(v);
        }
    }
}

static Model model(uint32_t meshes, uint32_t most) {
    Model m;
    m.meshes.resize(meshes);
    for (auto& mesh : m.meshes) {
        mesh.primitives.resize(below(4));
        for (auto& p : mesh.primitives) {
            const uint32_t count = 3 + below(most), first = uint32_t(m.vertices.size());
            for (uint32_t i = 0; i < count; ++i) {
                ModelVertex v{};
                v.pos = {float(below(1000)) * .01f, float(i), float(below(9))};
                v.nrm = {0, 1, float(below(3))};
                v.uv = {float(below(100)) * .01f, .5f};
                v.color = below(0xffffffffu);
                for (auto& w : v.weights) w = uint8_t(below(256));
                m.vertices.push_back(v);
            }
            p.firstIndex = uint32_t(m.indices.size());
            p.indexCount = below(20) ? 3 * (1 + below(most)) : 0;
            for (uint32_t i = 0; i < p.indexCount; ++i) m.indices.push_back(first + below(count));
            if (below(3)) p.firstVertex = first, p.vertexCount = count;
            if (!below(8)) p.vertexCount = 1 + below(count); // not true
            if (!below(8)) p.jointPalette = {0};
            if (!below(4)) p.morphTargets = 2, p.morphDeltas.resize(4);
        }
    }
    return m;
}

static std::vector<LightmapUvMesh> places(const Model& m) {
    std::vector<LightmapUvMesh> out;
    for (size_t i = 0; i < m.meshes.size(); ++i) {
        if (!below(4)) continue;
        LightmapUvMesh mesh;
        mesh.mesh = int(i);
        for (const auto& p : m.meshes[i].primitives) {
            auto& to = mesh.prims.emplace_back();
            uint32_t first = 0, count = 0;
            primitiveVertexRange(m, p, first, count);
            if (!count) continue;
            const uint32_t vertices = 3 + below(count * 2);
            for (uint32_t k = 0; k < vertices; ++k) {
                to.xref.push_back(below(count));
                to.uv.push_back(uint16_t(below(65536)));
                to.uv.push_back(uint16_t(below(65536)));
            }
            for (uint32_t k = 0; k < p.indexCount; ++k) to.indices.push_back(below(vertices));
        }
        out.push_back(std::move(mesh));
    }
    return out;
}

template <class F> static void time(const char* name, F work) {
    double best = 1e30;
    for (int round = 0; round < 9; ++round) {
        const auto start = std::chrono::steady_clock::now();
        work();
        best = std::min(best, std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count());
    }
    std::printf("%-12s %8.3f ms\n", name, best);
}

int main(int argc, char** argv) {
    if (std::getenv("NEMI_TIME")) {
        const Model m = model(20, 20000);
        const auto list = places(m);
        std::string file;
        uint64_t key = 0;
        time("hash", [&] { key += lightmapSourceHash(m); });
        time("write", [&] { file = encodeLightmapUvs(lightmapSourceHash(m), list); });
        Model to;
        time("copy", [&] { to = m; });
        time("copy, read", [&] {
            to = m;
            key += applyLightmapUvs(to, file);
        });
        return std::printf("%zu vertices, %zu bytes\n", m.vertices.size(), file.size()), key == 1;
    }
    uint32_t good = 0;
    const int rounds = argc > 1 ? std::atoi(argv[1]) : 400;
    for (int round = 0; round < rounds; ++round) {
        const Model m = model(below(5), 40);
        const auto list = places(m);
        add(lightmapSourceHash(m));
        const std::string file = encodeLightmapUvs(lightmapSourceHash(m), list);
        add(file);
        Model direct = m;
        applyLightmapUvMeshes(direct, list);
        add(direct);
        for (int k = 0; k < 12; ++k) {
            std::string bytes = file;
            if (k > 9) bytes.resize(below(uint32_t(bytes.size()) + 1));
            else if (k > 2) {
                const size_t word = below(uint32_t(bytes.size() / 4));
                const uint32_t v = below(3) ? below(8) : below(0xffffffffu);
                std::memcpy(bytes.data() + word * 4, &v, 4);
            } else if (k == 2) bytes += "abc";
            Model to = m;
            std::string error;
            const bool fits = applyLightmapUvs(to, bytes, &error);
            good += fits;
            add(uint64_t(fits));
            if (error == "primitive count differs") error = "truncated"; // a file that ends there may say either
            add(error);
            add(to);
        }
    }
    std::printf("%08x, %u files fit\n", hash, good);
    if (argc < 2 && hash != 0xe7bf1019u) return std::puts("not what the C++ gave"), 1;
}
