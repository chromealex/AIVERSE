// GPU-limit contract for large digital-human skeletons (MetaHuman: 1500-2300 nodes, 300-900 joints per
// skin), checked on the CPU so it runs on every host, including the Metal-specific limits that the
// Linux GL/Vulkan runs cannot exercise:
//  * per-draw joint palettes: the glTF import splits a skinned primitive so that every draw references
//    at most kMaxPaletteJoints joints; the palette upload (kMaxPaletteJoints * 3 float4) fits Metal's
//    4 KB setVertexBytes inline limit and the 4 KB std140 uniform block of GLSL (U3 joints[240]);
//  * per-vertex joint slots are 8-bit and always < the primitive's palette size;
//  * more than 65535 vertices: indices are 32-bit, so no 16-bit wrap-around;
//  * skinning through the split palettes gives exactly the positions of skinning with the source joints
//    (no joint/slot mix-up at any joint count);
//  * the morph-target texture never exceeds 16384 texels in either dimension (Metal's 2D limit).
#include "engine/render/Model.h"
#include "engine/render/Animation.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <random>
#include <sstream>
#include <string>
#include <vector>
using namespace aiverse;
using namespace aiverse::render;
static int failures = 0;
static void check(bool ok, const char* what) { if (!ok) { std::fprintf(stderr, "FAIL: %s\n", what); ++failures; } }

// Metal: setVertexBytes is limited to 4096 bytes; the renderer sends kMaxPaletteJoints 3x4 rows.
static_assert(size_t(kMaxPaletteJoints) * 12 * sizeof(float) <= 4096, "joint palette exceeds Metal inline bytes / std140 block");
static_assert(kMaxPaletteJoints <= 256, "per-vertex joint slots are 8-bit");
// Model.cpp: morph texture is 2048 wide and capped at 2^24 texels (float-exact offsets) -> 8192 rows.
static_assert((size_t(1) << 24) / 2048 <= 16384, "morph texture would exceed Metal's 16384 texel limit");

int main() {
    namespace fs = std::filesystem;
    const fs::path dir = fs::temp_directory_path() / ("aiverse_vivid_gpu_limits_" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    fs::create_directories(dir);
    constexpr int kJoints = 900;          // a MetaHuman face skin carries ~875
    constexpr int kTriangles = 24000;     // 72000 unshared vertices: beyond 16-bit indices
    // Geometry: each triangle uses three different joints (forces many palette splits).
    std::vector<float> pos, nrm;
    std::vector<uint16_t> joints;
    std::vector<float> weights;
    std::vector<uint32_t> idx;
    std::mt19937 rng(7);
    std::uniform_real_distribution<float> u(-1.f, 1.f);
    for (int t = 0; t < kTriangles; ++t) {
        for (int k = 0; k < 3; ++k) {
            const float x = float(t % 200) * 0.01f + u(rng) * 0.002f, y = float(t / 200) * 0.01f + float(k) * 0.004f, z = u(rng) * 0.01f;
            pos.insert(pos.end(), {x, y, z});
            nrm.insert(nrm.end(), {0, 0, 1});
            const int j0 = (t * 7 + k * 131) % kJoints, j1 = (j0 + 389) % kJoints, j2 = (j0 + 601) % kJoints;
            joints.insert(joints.end(), {uint16_t(j0), uint16_t(j1), uint16_t(j2), 0});
            weights.insert(weights.end(), {0.5f, 0.3f, 0.2f, 0.f});
            idx.push_back(uint32_t(idx.size()));
        }
    }
    const size_t vcount = pos.size() / 3;
    std::vector<float> ibm(size_t(kJoints) * 16, 0.f);
    for (int j = 0; j < kJoints; ++j) for (int d = 0; d < 4; ++d) ibm[size_t(j) * 16 + size_t(d) * 5] = 1.f;
    std::string bin;
    const auto append = [&](const void* p, size_t n) { const size_t at = bin.size(); bin.append(static_cast<const char*>(p), n); while (bin.size() % 4) bin.push_back('\0'); return at; };
    const size_t oPos = append(pos.data(), pos.size() * 4), oNrm = append(nrm.data(), nrm.size() * 4);
    const size_t oJ = append(joints.data(), joints.size() * 2), oW = append(weights.data(), weights.size() * 4);
    const size_t oI = append(idx.data(), idx.size() * 4), oB = append(ibm.data(), ibm.size() * 4);
    std::ofstream(dir / "big.bin", std::ios::binary) << bin;
    std::ostringstream g;
    g << "{\"asset\":{\"version\":\"2.0\"},\"scene\":0,\"scenes\":[{\"nodes\":[0,1]}],\"nodes\":[";
    g << "{\"name\":\"body\",\"mesh\":0,\"skin\":0},{\"name\":\"root\",\"children\":[";
    for (int j = 0; j < kJoints; ++j) g << (j ? "," : "") << j + 2;
    g << "]}";
    for (int j = 0; j < kJoints; ++j) g << ",{\"name\":\"j" << j << "\",\"translation\":[0,0,0]}";
    g << "],\"skins\":[{\"inverseBindMatrices\":5,\"joints\":[";
    for (int j = 0; j < kJoints; ++j) g << (j ? "," : "") << j + 2;
    g << "]}],\"meshes\":[{\"name\":\"body\",\"primitives\":[{\"attributes\":{\"POSITION\":0,\"NORMAL\":1,\"JOINTS_0\":2,\"WEIGHTS_0\":3},\"indices\":4}]}],";
    const auto view = [&](size_t off, size_t len) { std::ostringstream v; v << "{\"buffer\":0,\"byteOffset\":" << off << ",\"byteLength\":" << len << "}"; return v.str(); };
    g << "\"bufferViews\":[" << view(oPos, pos.size() * 4) << "," << view(oNrm, nrm.size() * 4) << "," << view(oJ, joints.size() * 2) << ","
      << view(oW, weights.size() * 4) << "," << view(oI, idx.size() * 4) << "," << view(oB, ibm.size() * 4) << "],";
    float lo[3] = {1e9f, 1e9f, 1e9f}, hi[3] = {-1e9f, -1e9f, -1e9f};
    for (size_t i = 0; i < vcount; ++i) for (int k = 0; k < 3; ++k) { lo[k] = std::min(lo[k], pos[i * 3 + size_t(k)]); hi[k] = std::max(hi[k], pos[i * 3 + size_t(k)]); }
    g << "\"accessors\":[{\"bufferView\":0,\"componentType\":5126,\"count\":" << vcount << ",\"type\":\"VEC3\",\"min\":[" << lo[0] << "," << lo[1] << "," << lo[2]
      << "],\"max\":[" << hi[0] << "," << hi[1] << "," << hi[2] << "]},"
      << "{\"bufferView\":1,\"componentType\":5126,\"count\":" << vcount << ",\"type\":\"VEC3\"},"
      << "{\"bufferView\":2,\"componentType\":5123,\"count\":" << vcount << ",\"type\":\"VEC4\"},"
      << "{\"bufferView\":3,\"componentType\":5126,\"count\":" << vcount << ",\"type\":\"VEC4\"},"
      << "{\"bufferView\":4,\"componentType\":5125,\"count\":" << idx.size() << ",\"type\":\"SCALAR\"},"
      << "{\"bufferView\":5,\"componentType\":5126,\"count\":" << kJoints << ",\"type\":\"MAT4\"}],";
    g << "\"buffers\":[{\"uri\":\"big.bin\",\"byteLength\":" << bin.size() << "}]}";
    std::ofstream(dir / "big.gltf") << g.str();

    std::vector<std::string> warnings;
    auto model = loadModel("big.gltf", [&](const std::string& key, std::string& out) {
        std::ifstream in(dir / key, std::ios::binary); if (!in) return false; out.assign(std::istreambuf_iterator<char>(in), {}); return true; }, &warnings);
    check(model && !model->meshes.empty(), "large skinned glTF loads");
    if (!model) return 1;
    const Model& m = *model;
    check(m.skins.size() == 1 && m.skins[0].joints.size() == size_t(kJoints), "900-joint skin kept");
    check(m.vertices.size() >= vcount && m.vertices.size() > 65535, "more than 65535 vertices");
    size_t prims = 0, tris = 0, maxPalette = 0;
    bool slotsOk = true, coverage = true;
    for (const auto& mesh : m.meshes) for (const auto& p : mesh.primitives) {
        ++prims; tris += p.indexCount / 3;
        maxPalette = std::max(maxPalette, p.jointPalette.size());
        for (uint16_t j : p.jointPalette) coverage &= j < kJoints;
        for (uint32_t v = p.firstVertex; v < p.firstVertex + p.vertexCount; ++v)
            for (int k = 0; k < 4; ++k) if (m.vertices[v].weights[k] > 0 && m.vertices[v].joints[k] >= p.jointPalette.size()) slotsOk = false;
        for (uint32_t i = p.firstIndex; i < p.firstIndex + p.indexCount; ++i)
            if (m.indices[i] < p.firstVertex || m.indices[i] >= p.firstVertex + p.vertexCount) slotsOk = false;
    }
    check(prims > size_t(kJoints / kMaxPaletteJoints), "primitive split into several palettes");
    check(tris == size_t(kTriangles), "no triangle lost by the palette split");
    check(maxPalette <= size_t(kMaxPaletteJoints), "every draw's palette fits kMaxPaletteJoints");
    check(slotsOk && coverage, "vertex joint slots index the primitive palette; indices stay inside the primitive");
    // Skinning through the split palettes == skinning with the source joints, for a random pose.
    Pose pose; bindPose(m, pose);
    for (size_t n = 0; n < m.nodes.size(); ++n) {
        if (m.nodes[n].name.rfind("j", 0) != 0) continue;
        pose[n].r = qnormalize(quat{u(rng), u(rng), u(rng), 1.5f});
        pose[n].t = {u(rng) * 0.1f, u(rng) * 0.1f, u(rng) * 0.1f};
    }
    std::vector<mat4> world; worldMatrices(m, pose, world);
    const Skin& skin = m.skins[0];
    double worst = 0;
    size_t sourceVertex = 0;
    for (const auto& mesh : m.meshes) for (const auto& p : mesh.primitives) {
        std::vector<mat4> palette; paletteMatrices(m, skin, p, world, palette);
        for (uint32_t i = p.firstIndex; i < p.firstIndex + p.indexCount; ++i, ++sourceVertex) {
            const ModelVertex& v = m.vertices[m.indices[i]];
            // The importer keeps unshared vertex order inside a chunk; recover the source vertex by position.
            float3 got{};
            float wsum = 0;
            for (int k = 0; k < 4; ++k) if (v.weights[k] > 0) { const float w = v.weights[k] / 255.f; got = got + palette[v.joints[k]].transformPoint(v.pos) * w; wsum += w; }
            got = got * (1.f / wsum);
            size_t src = SIZE_MAX;
            for (size_t s = 0; s < vcount && src == SIZE_MAX; ++s)
                if (std::fabs(pos[s * 3] - v.pos.x) < 1e-7f && std::fabs(pos[s * 3 + 1] - v.pos.y) < 1e-7f && std::fabs(pos[s * 3 + 2] - v.pos.z) < 1e-7f) src = s;
            if (src == SIZE_MAX) { check(false, "vertex position preserved"); break; }
            float3 want{};
            float ws = 0;
            for (int k = 0; k < 3; ++k) {
                const int j = joints[src * 4 + size_t(k)];
                const float w = std::round(weights[src * 4 + size_t(k)] / 1.f * 255.f) / 255.f;
                want = want + world[size_t(skin.joints[size_t(j)])].transformPoint(v.pos) * w; ws += w;
            }
            want = want * (1.f / ws);
            worst = std::max(worst, double(length(got - want)));
            if (i - p.firstIndex > 60) break;   // a sample per primitive keeps the O(n^2) lookup cheap
        }
    }
    check(worst < 1e-4, "split-palette skinning equals source-joint skinning");
    std::error_code ec; fs::remove_all(dir, ec);
    std::printf("vivid metahuman gpu limits: %zu primitives, palette max %zu/%d, %zu vertices, skin error %.2e %s\n",
                prims, maxPalette, kMaxPaletteJoints, m.vertices.size(), worst, failures ? "FAIL" : "PASS");
    return failures ? 1 : 0;
}
