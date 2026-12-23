// Compression of surface maps: every instruction set and any number of threads give the same bytes, the picture stays close to the
// source, distant mips too, and the block of a material survives the trip through its file.
#include "engine/core/WorkerPool.h"
#include "engine/render/Model.h"
#include "engine/render/neural/NeuralSurface.h"
#include "engine/view/AppearanceAuthoringService.h"
#include "tests/AlwaysCheck.h"
#include <cmath>
#include <cstring>
#include <iostream>
using namespace aiverse;
using namespace aiverse::render;
using namespace aiverse::render::neural;

// Tiles with joints, stains and a relief that belongs to them.
static SurfaceMaps tiles(int w, int h) {
    SurfaceMaps m; m.width = w; m.height = h;
    const auto high = [&](int x, int y) { const float u = float((x + w) % w) / 32, v = float((y + h) % h) / 32, a = std::abs(u - std::round(u)), b = std::abs(v - std::round(v)); return std::min(1.f, std::min(a, b) * 9); };
    for (int y = 0; y < h; ++y) for (int x = 0; x < w; ++x) {
        const float t = high(x, y), stain = .5f + .5f * std::sin(float(x) * 6.2831853f * 3 / float(w)) * std::cos(float(y) * 6.2831853f * 2 / float(h));
        float3 n = normalize(float3{high(x - 1, y) - high(x + 1, y), high(x, y - 1) - high(x, y + 1), 1.2f});
        const auto b = [](float v) { return uint8_t(std::clamp(v, 0.f, 1.f) * 255 + .5f); };
        for (float v : {.25f + .5f * t * (.6f + .4f * stain), .22f + .3f * t, .2f + .2f * t * stain, 1.f}) m.color.push_back(b(v));
        for (float v : {n.x * .5f + .5f, n.y * .5f + .5f, n.z * .5f + .5f, 1.f}) m.normal.push_back(b(v));
        for (float v : {.5f + .5f * t, .9f - .5f * t * stain, 0.f, 1.f}) m.orm.push_back(b(v));
    }
    return m;
}
template <class F> static void refuses(F f, const char* why) {
    try { f(); } catch (const std::exception& e) { if (!std::strstr(e.what(), why)) std::cerr << e.what() << "\n"; AIVERSE_TEST_CHECK(std::strstr(e.what(), why)); return; }
    std::cerr << "accepted: " << why << "\n"; AIVERSE_TEST_CHECK(false);
}

int main() {
    const auto source = tiles(256, 128);
    CompressOptions o; o.steps = 160; o.backend = simd::SimdBackend::Scalar;
    const auto first = compress(source, o);
    const auto same = [&](const NeuralSurface& s) { return s.weights == first.weights && s.features == first.features; };
    for (auto b : {simd::SimdBackend::Auto, simd::SimdBackend::Sse2, simd::SimdBackend::Avx2, simd::SimdBackend::Neon, simd::SimdBackend::Wasm128}) {
        o.backend = b;
        AIVERSE_TEST_CHECK(same(compress(source, o)));
        for (int level : {0, 1, 3}) AIVERSE_TEST_CHECK(decode(first, level, b).color == decode(first, level, simd::SimdBackend::Scalar).color);
    }
    WorkerPool pool(3); o.pool = &pool;
    AIVERSE_TEST_CHECK(same(compress(source, o)));
    o.seed = 2; AIVERSE_TEST_CHECK(!same(compress(source, o)));

    o.seed = 1; o.steps = 2500; o.backend = simd::SimdBackend::Auto;
    for (Tier tier : {Tier::Detail, Tier::Small}) {
        o.tier = tier;
        float last = 1; o.progress = [&](float, float e) { last = e; return true; };
        const auto s = compress(source, o);
        const auto c = compare(source, s);
        std::cout << (tier == Tier::Small ? "small " : "detail ") << comparisonJson(c).dump(-1) << "\n";
        const double floor = tier == Tier::Small ? 30 : 36;
        AIVERSE_TEST_CHECK(c.neural.color > floor && c.neural.normal > floor - 4 && c.neural.roughness > floor && c.neural.metalness > 50 && last < .03f);
        AIVERSE_TEST_CHECK(c.distant.color > 30 && c.distant.normal > 28);
        AIVERSE_TEST_CHECK(c.sourceBytes > s.bytes() * size_t(tier == Tier::Small ? 38 : 9) && s.bytes() < c.blocks.bytes);

        const Json block = toJson(s, "a.png", "b.png");
        auto back = fromJson(Json::parse(block.dump()));
        AIVERSE_TEST_CHECK(back.weights == s.weights && back.tier == s.tier && back.source == sourceHash(source) && back.color && back.normal && back.orm);
        back.features = s.features;
        AIVERSE_TEST_CHECK(decode(back).normal == decode(s).normal);

        // on a material: the maps are gone, the average is what light bounces see, a second pass changes nothing
        Material m; m.baseTex = m.normalTex = m.mrTex = m.occlusionTex = 7;
        Json look = Json::object(), color = Json::array();
        for (double v : {.5, 1., 1., 1.}) color.push(Json::number(v, 2));
        look.set("neural", block); look.set("color", color);
        for (int i = 0; i < 2; ++i) view::AppearanceAuthoringService::applyMaterial(m, Json::object(), look, [](const std::string& p) { return p == "a.png" ? 3 : p == "b.png" ? 4 : -1; }, [](const std::string& w) { std::cerr << w << "\n"; AIVERSE_TEST_CHECK(false); });
        AIVERSE_TEST_CHECK(m.shaderGraph && m.graphTextures[0] == 3 && m.graphTextures[1] == 4 && m.baseTex < 0 && m.normalTex < 0 && m.mrTex < 0 && m.occlusionTex < 0);
        AIVERSE_TEST_CHECK(std::abs(m.baseColor.x - s.average[0] * .5f) < 1e-3f && std::abs(m.baseColor.y - s.average[1]) < 1e-3f);
        for (const char* output : {"color", "normal", "roughness", "metallic", "occlusion"}) AIVERSE_TEST_CHECK(m.shaderGraph->outputs.count(output));
        AIVERSE_TEST_CHECK(m.shaderGraph->glsl.find('%') == std::string::npos && m.shaderGraph->msl.find('%') == std::string::npos && m.shaderGraph->msl.find("vec4(") == std::string::npos);
    }

    // one map alone, and what is refused
    SurfaceMaps bare; bare.width = 256; bare.height = 128; bare.color = source.color;
    o.steps = 60; o.progress = {};
    const auto s = compress(bare, o);
    AIVERSE_TEST_CHECK(s.color && !s.normal && !s.orm && decode(s).orm.empty() && !neuralProgram(s, "a", "b")->outputs.count("normal"));
    refuses([&] { SurfaceMaps m; m.width = m.height = 64; compress(m); }, "no maps");
    refuses([&] { auto m = bare; m.width = 250; compress(m); }, "multiples of 32");
    refuses([&] { auto m = bare; m.normal.resize(8); compress(m); }, "same size");
    refuses([&] { auto p = o; p.progress = [](float, float) { return false; }; compress(bare, p); }, "stopped");
    refuses([] { fromJson(Json::parse(R"({"size":[64,64],"maps":["color"],"features":["a","b"],"weights":"AAAA"})")); }, "weights");
    refuses([] { fromJson(Json::parse(R"({"size":[64,64],"maps":["height"]})")); }, "unknown map");
    std::cout << "neural surface: OK\n";
}
