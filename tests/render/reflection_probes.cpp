// Local reflection probes (engine/render/ReflectionProbes.h): GPU-free checks in CTest.
// Box projection, influence weights and front-to-back blend, per-frame selection, uniform packing,
// atlas layout, JSON parse / validation / round trip, and the model-shader frame block contract
// (U1 of the probe permutation = the shared frame block + the probe constants).
// Shader compilation of the probe permutations: tests/render/ssr_shader_compile.cpp.
#include "engine/render/ReflectionProbes.h"
#include "engine/render/ReflectionProbeShaders.h"
#include "engine/render/ModelShaders.h"
#include "tests/TestCheck.h"
#include <cmath>
#include <cstdio>
#include <string>

using namespace nemi;
using namespace nemi::render;

namespace {
bool near(float a, float b, float eps = 1e-4f) { return std::fabs(a - b) <= eps * std::max(1.f, std::fabs(b)); }
bool near3(float3 a, float3 b, float eps = 1e-4f) { return near(a.x, b.x, eps) && near(a.y, b.y, eps) && near(a.z, b.z, eps); }

ReflectionProbe hall() {
    ReflectionProbe p;
    p.id = "hall"; p.boxMin = {-5, 0, -10}; p.boxMax = {5, 4, 10}; p.position = {0, 1.5f, 0}; p.blendDistance = 1;
    return p;
}

void unitProjection() {
    const ReflectionProbe p = hall();
    // Floor point under the camera, mirror ray straight up: hits the ceiling right above it,
    // which the capture point sees towards (x, 4 - 1.5, z) -> not the sky "up" of the global path.
    const float3 x{3, 0.01f, 6};
    float3 d = reflection_probe::boxProject(p, x, {0, 1, 0});
    NEMI_TEST_CHECK(near3(d, normalize(float3{3, 2.5f, 6})));
    // A grazing ray along +z ends at the far wall z = 10.
    d = reflection_probe::boxProject(p, {0, 1.5f, 0}, {0, 0, 1});
    NEMI_TEST_CHECK(near3(d, {0, 0, 1}));
    const float3 r = normalize(float3{1, 1, 1});
    d = reflection_probe::boxProject(p, {-4, 0.5f, -9}, r);
    // far hit: t = min((5+4), (4-0.5), (10+9)) / component = 3.5*sqrt(3) -> point (-0.5, 4, -5.5)
    NEMI_TEST_CHECK(near3(d, normalize(float3{-0.5f, 2.5f, -5.5f})));
    // Rough lobes lean back to R; rough 1 gives R exactly.
    NEMI_TEST_CHECK(near3(reflection_probe::boxProject(p, x, r, 1.f), r));
    const float3 mid = reflection_probe::boxProject(p, x, {0, 1, 0}, 0.5f);
    NEMI_TEST_CHECK(near(length(mid), 1.f) && mid.y > normalize(float3{3, 2.5f, 6}).y);
    // Axis-aligned rays (zero components) stay finite.
    d = reflection_probe::boxProject(p, {0, 2, 0}, {0, -1, 0});
    NEMI_TEST_CHECK(std::isfinite(d.x) && std::isfinite(d.y) && std::isfinite(d.z) && d.y < 0);
}

void unitWeights() {
    ReflectionProbe p = hall();
    NEMI_TEST_CHECK(near(reflection_probe::weight(p, {0, 2, 0}), 1));
    NEMI_TEST_CHECK(near(reflection_probe::weight(p, {4.9f, 2, 0}), 1));         // inside, next to a wall
    NEMI_TEST_CHECK(near(reflection_probe::weight(p, {0, 0, 0}), 1));            // the floor lies on the box face
    NEMI_TEST_CHECK(near(reflection_probe::weight(p, {5.5f, 2, 0}), 0.5f));      // 0.5 m outside (door opening)
    NEMI_TEST_CHECK(near(reflection_probe::weight(p, {6, 2, 0}), 0));            // beyond the blend distance
    NEMI_TEST_CHECK(near(reflection_probe::weight(p, {5.3f, -0.4f, 0}), 0.5f));  // corner: euclidean distance 0.5
    p.blendDistance = 0;
    NEMI_TEST_CHECK(near(reflection_probe::weight(p, {5, 0, 10}), 1) && near(reflection_probe::weight(p, {5.01f, 2, 0}), 0));
    // Nested probes: the smaller (active first) wins, the outer one fills the rest.
    std::vector<ReflectionProbe> probes{hall()};
    ReflectionProbe alcove; alcove.id = "alcove"; alcove.boxMin = {-1, 0, 4}; alcove.boxMax = {1, 3, 8};
    alcove.position = {0, 1, 6}; alcove.blendDistance = 0.5f;
    probes.push_back(alcove);
    const auto active = reflection_probe::selectActive(probes, {1, 1}, {0, 1.6f, 0}, nullptr);
    NEMI_TEST_CHECK(active.size() == 2 && active[0] == 1 && active[1] == 0);
    auto b = reflection_probe::blendAt(probes, active, {0, 1.5f, 6});
    NEMI_TEST_CHECK(b.count == 1 && b.index[0] == 1 && near(b.total, 1));
    b = reflection_probe::blendAt(probes, active, {1.25f, 1.5f, 6});              // 0.25 m outside the alcove x face
    NEMI_TEST_CHECK(b.count == 2 && near(b.weight[0], 0.5f) && near(b.weight[1], 0.5f) && near(b.total, 1));
    b = reflection_probe::blendAt(probes, active, {20, 1, 0});
    NEMI_TEST_CHECK(b.count == 0 && b.total == 0);
}

void unitSelection() {
    std::vector<ReflectionProbe> probes;
    for (int i = 0; i < 12; ++i) {
        ReflectionProbe p; p.id = "p" + std::to_string(i);
        p.boxMin = {float(i) * 20.f, 0, 0}; p.boxMax = {float(i) * 20.f + 10.f + float(i), 4, 10};
        p.position = (p.boxMin + p.boxMax) * 0.5f;
        probes.push_back(p);
    }
    std::vector<uint8_t> baked(12, 1);
    baked[1] = 0;                 // unbaked: never bound
    probes[2].enabled = false;    // disabled: never bound
    auto active = reflection_probe::selectActive(probes, baked, {5, 2, 5}, nullptr);
    NEMI_TEST_CHECK(active.size() == size_t(reflection_probe::kMaxActive));
    for (int i : active) NEMI_TEST_CHECK(i != 1 && i != 2 && i <= 9);   // the 8 nearest of the eligible
    for (size_t k = 1; k < active.size(); ++k)                               // smallest box first
        NEMI_TEST_CHECK(reflection_probe::volume(probes[size_t(active[k - 1])]) <= reflection_probe::volume(probes[size_t(active[k])]));
    active = reflection_probe::selectActive(probes, baked, {5, 2, 5}, [](const ReflectionProbe& p) { return p.id == "p7"; });
    NEMI_TEST_CHECK(active.size() == 1 && active[0] == 7);
    // Packing: header and the three vec4 of the first active probe.
    std::vector<int> tiles(12);
    for (int i = 0; i < 12; ++i) tiles[size_t(i)] = 11 - i;
    float u[reflection_probe::kUniformVec4 * 4];
    reflection_probe::packUniforms(probes, {7}, tiles, 12, u);
    NEMI_TEST_CHECK(u[0] == 1 && u[1] == 12 && near(u[2], 1.f / (12 * 130)) && near(u[3], 1.f / 264));
    NEMI_TEST_CHECK(u[4] == 140 && u[7] == 1 && u[8] == 157 && u[11] == 0.5f && near(u[12], 148.5f) && u[15] == 4);
    NEMI_TEST_CHECK(u[16] == 0 && u[19] == 0);   // unused probe slots are zero
    // Atlas: one row of 130 x 264 tiles, inside the GLES 3 minimum texture size at the maximum.
    NEMI_TEST_CHECK(reflection_probe::atlasWidth(1) == 130 && reflection_probe::atlasHeight(1) == 264);
    NEMI_TEST_CHECK(reflection_probe::atlasWidth(reflection_probe::kMaxProbes) <= 2048 &&
                       reflection_probe::atlasHeight(reflection_probe::kMaxProbes) == 264);
    NEMI_TEST_CHECK(reflection_probe::kTileHeight == 4 * 66 && reflection_probe::kTileWidth == 130);
}

void unitParse() {
    auto probes = reflection_probe::parse(Json::parse(R"([
        {"id":"hall1","boxMin":[-5,0,-10],"boxMax":[5,4,10],"position":[0,1.6,0],"blendDistance":0.8,"resolution":64,"intensity":1.25},
        {"boxMin":[10,0,0],"boxMax":[14,3,4]}])"));
    NEMI_TEST_CHECK(probes.size() == 2 && probes[0].id == "hall1" && near(probes[0].position.y, 1.6f) &&
                       near(probes[0].blendDistance, 0.8f) && probes[0].resolution == 64 && near(probes[0].intensity, 1.25f));
    NEMI_TEST_CHECK(probes[1].id == "probe1" && near3(probes[1].position, {12, 1.5f, 2}) && probes[1].resolution == 128 && probes[1].enabled);
    const auto again = reflection_probe::parse(reflection_probe::toJson(probes));     // round trip
    NEMI_TEST_CHECK(again.size() == 2 && again[0].id == "hall1" && near3(again[0].boxMax, {5, 4, 10}) &&
                       again[0].resolution == 64 && near(again[1].blendDistance, 0.5f) && again[1].id == "probe1");
    NEMI_TEST_CHECK(reflection_probe::parse(Json()).empty());
    for (const char* bad : {
             R"({"boxMin":[0,0,0]})",                                                       // not an array
             R"([{"boxMin":[0,0,0]}])",                                                     // no boxMax
             R"([{"boxMin":[0,0,0],"boxMax":[1,0.01,1]}])",                                 // flat box
             R"([{"boxMin":[0,0,0],"boxMax":[1,1,1],"position":[2,0,0]}])",                 // capture point outside
             R"([{"boxMin":[0,0,0],"boxMax":[1,1,1],"blendDistance":11}])",                 // blend > 10 m
             R"([{"boxMin":[0,0,0],"boxMax":[1,1,1],"resolution":8}])",
             R"([{"boxMin":[0,0,0],"boxMax":[1,1,1],"resolution":64.5}])",
             R"([{"boxMin":[0,0,0],"boxMax":[1,1,1],"intensity":-1}])",
             R"([{"boxMin":[0,0,0],"boxMax":[1,1,1],"enabled":1}])",
             R"([{"boxMin":[0,0,0],"boxMax":[1,1,1],"boxmax":[1,1,1]}])",                  // unknown key
             R"([{"boxMin":[0,0,"a"],"boxMax":[1,1,1]}])",
             R"([{"id":"a","boxMin":[0,0,0],"boxMax":[1,1,1]},{"id":"a","boxMin":[0,0,0],"boxMax":[1,1,1]}])"}) {
        bool threw = false;
        try { reflection_probe::parse(Json::parse(bad)); } catch (const std::exception&) { threw = true; }
        if (!threw) std::fprintf(stderr, "accepted: %s\n", bad);
        NEMI_TEST_CHECK(threw);
    }
    std::string many = "[";
    for (int i = 0; i <= reflection_probe::kMaxProbes; ++i)
        many += std::string(i ? "," : "") + R"({"boxMin":[0,0,0],"boxMax":[1,1,1],"id":"p)" + std::to_string(i) + "\"}";
    bool threw = false;
    try { reflection_probe::parse(Json::parse(many + "]")); } catch (const std::exception&) { threw = true; }
    NEMI_TEST_CHECK(threw);
}

void unitShaderContract() {
    // The probe U1 must keep every member of the shared frame block in the same order (std140 offsets).
    std::string frame = NEMI_GLSL_FRAME;
    std::string probes = NEMI_GLSL_MODEL_FRAME;
    const std::string tail = " };\n";
    NEMI_TEST_CHECK(frame.size() > tail.size() && frame.compare(frame.size() - tail.size(), tail.size(), tail) == 0);
    const std::string prefix = frame.substr(0, frame.size() - tail.size());
    NEMI_TEST_CHECK(probes.find(prefix + " vec4 u_reflectionProbe[25]; };\n") != std::string::npos);
    std::string mslFrame = NEMI_MSL_FRAME, mslProbes = NEMI_MSL_MODEL_FRAME;
    const std::string mslPrefix = mslFrame.substr(0, mslFrame.size() - tail.size());
    NEMI_TEST_CHECK(mslProbes.find(mslPrefix + " float4 reflectionProbe[25]; };\n") != std::string::npos);
    NEMI_TEST_CHECK(reflection_probe::kUniformVec4 == 25);
    // Both model sources use the probes only under the define, GLSL and MSL alike.
    const std::string fs = shaders::kModelFS, msl = shaders::kModelMSL;
    NEMI_TEST_CHECK(fs.find("reflectionProbeSpecular(v_wpos, R, envRough, probeTotal)") != std::string::npos);
    NEMI_TEST_CHECK(msl.find("reflectionProbeSpecular(f, reflectionProbeAtlas, in.wpos, R, envRough, probeTotal)") != std::string::npos);
    NEMI_TEST_CHECK(msl.find("reflectionProbeAtlas [[texture(REFLECTION_PROBE_SLOT)]]") != std::string::npos);
    NEMI_TEST_CHECK(reflection_probe::glslAtlasDeclaration(14) == "uniform highp sampler2D tex14;\n#define REFLECTION_PROBE_ATLAS tex14\n");
}
} // namespace

int main() {
    unitProjection();
    unitWeights();
    unitSelection();
    unitParse();
    unitShaderContract();
    std::printf("reflection_probes unit: ok\n");
    return 0;
}
