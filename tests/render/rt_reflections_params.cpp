// RT reflections (rt/reflections stage 4) CPU checks, no GPU:
//  * PRISMA catalog: rayTracedReflections exists with its parameters/defaults (Studio and MCP read the
//    catalog), JSON round trip, mode parsing (hybrid default, full, invalid -> issue + hybrid);
//  * reflection plan sizes (resolutionScale quantized, minimum size), samples, cost model monotonic;
//  * GLSL kernel -> SPIR-V 1.4 with RayQueryKHR + PhysicalStorageBufferAddresses (vendored glslang);
//  * derived SSR hit body (anchors present in the current kSsr text), MSL kernel structure
//    ("check on Mac": compiled there at run time only).
#include "engine/data/Json.h"
#include "engine/gfx/vulkan/VkShaderCompiler.h"
#include "engine/render/PrismaData.h"
#include "engine/render/PrismaShadersExtra.h"
#include "engine/render/RtReflectionComposite.h"
#include "engine/render/RtDenoise.h"
#include "engine/render/RtDenoiseShaders.h"
#include "engine/render/RtReflections.h"
#include "engine/render/SurfaceGBuffer.h"

#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

using namespace aiverse;
using namespace aiverse::render;

namespace {
int g_errors = 0, g_checks = 0;
#define CHECK(c) do { ++g_checks; if (!(c)) { ++g_errors; std::printf("FAILED %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)
bool has(const std::string& s, const char* what) { return s.find(what) != std::string::npos; }
}

int aiverseMain(int, char**) {
    // ---- catalog
    const PrismaTypeDef* def = prismaType("rayTracedReflections");
    CHECK(def && def->type == PrismaType::RayTracedReflections && def->cost == PrismaCostClass::Heavy);
    if (def) {
        std::vector<std::string> names;
        for (const auto& p : def->params) names.push_back(p.name);
        for (const char* n : {"intensity", "mode", "resolutionScale", "maxRoughness", "rayDistance", "shadowRays",
                              "samplesPerPixel", "temporal", "ssrAccept", "bounces", "bounceMaxRoughness",
                              "denoise", "denoiseIterations", "historyFrames", "fireflyClamp"})
            CHECK(std::find(names.begin(), names.end(), std::string(n)) != names.end());
    }
    const PrismaEffect d = defaultPrismaEffect(PrismaType::RayTracedReflections);
    CHECK(d.text == "hybrid" && d.get("resolutionScale") == 0.5f && d.get("maxRoughness") == 0.5f &&
          d.get("rayDistance") == 0.0f && d.get("shadowRays") == 0.0f && d.get("samplesPerPixel") == 1.0f &&
          d.get("intensity") == 1.0f && d.get("temporal") == 1.0f);
    std::vector<std::string> issues;
    PrismaEffect full = parsePrismaEffect(Json::parse(R"({"type":"rayTracedReflections","mode":"full","maxRoughness":0.3,"shadowRays":true,"samplesPerPixel":2})"), false, &issues);
    CHECK(issues.empty() && full.text == "full" && full.get("maxRoughness") == 0.3f && full.get("shadowRays") == 1.0f);
    issues.clear();
    PrismaEffect bad = parsePrismaEffect(Json::parse(R"({"type":"rayTracedReflections","mode":"diagonal","resolutionScale":4})"), false, &issues);
    CHECK(bad.text == "hybrid" && issues.size() == 2 && bad.get("resolutionScale") == 1.0f);
    const Json round = prismaEffectJson(full);
    PrismaEffect again = parsePrismaEffect(round, true);
    CHECK(again.text == "full" && again.get("samplesPerPixel") == 2.0f);
    // Unknown on old builds: the type id is part of the catalog JSON the editor lists.
    bool listed = false;
    for (const auto& t : prismaCatalog()) if (std::string(t.id) == "rayTracedReflections") listed = true;
    CHECK(listed);

    // ---- plan + cost
    const RtReflectionPlan half = rtReflectionPlan(d, 1920, 1080);
    CHECK(half.width == 960 && half.height == 540 && half.hybrid && half.samplesPerPixel == 1);
    const RtReflectionPlan fullPlan = rtReflectionPlan(full, 1920, 1080);
    CHECK(fullPlan.width == 960 && fullPlan.height == 540);
    CHECK(!fullPlan.hybrid && fullPlan.samplesPerPixel == 2);
    PrismaEffect tiny = d; tiny.values[1] = 0.25f;   // resolutionScale (mode is a Text param: no float)
    const RtReflectionPlan small = rtReflectionPlan(tiny, 40, 30);
    CHECK(small.width == 16 && small.height == 16);
    // bounces: default 1, capped per quality tier; bounceMaxRoughness 0 = maxRoughness.
    CHECK(half.bounces == 1 && half.requestedBounces == 1 && half.bounceMaxRoughness == 0.5f);
    {
        const PrismaEffect b4 = parsePrismaEffect(Json::parse(R"({"type":"rayTracedReflections","bounces":4,"maxRoughness":0.3})"), false);
        CHECK(rtReflectionPlan(b4, 64, 64).bounces == 4 && rtReflectionPlan(b4, 64, 64).bounceMaxRoughness == 0.3f);
        CHECK(rtReflectionPlan(b4, 64, 64, PrismaQuality::Medium).bounces == 2 && rtReflectionPlan(b4, 64, 64, PrismaQuality::Low).bounces == 1);
        const PrismaEffect b9 = parsePrismaEffect(Json::parse(R"({"type":"rayTracedReflections","bounces":9,"bounceMaxRoughness":0.2})"), false);
        CHECK(rtReflectionPlan(b9, 64, 64).bounces == 4 && rtReflectionPlan(b9, 64, 64).bounceMaxRoughness == 0.2f);
        CHECK(prismaEffectWork(b4, PrismaQuality::High).units > prismaEffectWork(d, PrismaQuality::High).units);
    }
    {
        const PrismaEffect noDn = parsePrismaEffect(Json::parse(R"({"type":"rayTracedReflections","denoise":false})"), false);
        const PrismaEffect dn5 = parsePrismaEffect(Json::parse(R"({"type":"rayTracedReflections","denoiseIterations":5})"), false);
        CHECK(prismaEffectWork(d, PrismaQuality::High).units > prismaEffectWork(noDn, PrismaQuality::High).units);
        CHECK(prismaEffectWork(dn5, PrismaQuality::High).units > prismaEffectWork(d, PrismaQuality::High).units);
    }
    const PrismaWork wHybrid = prismaEffectWork(d, PrismaQuality::High), wFull = prismaEffectWork(full, PrismaQuality::High);
    CHECK(wHybrid.units > 0 && wFull.units > wHybrid.units);
    CHECK(prismaEffectWork(d, PrismaQuality::Medium).units == 0);   // High tier by default

    // ---- kernel compile (SPIR-V)
    for (uint32_t capacity : {64u, 4096u}) {
        std::vector<uint32_t> spirv;
        std::string error;
        const bool ok = gfx::vk::compileRayQueryComputeProgram(rtReflectionKernelGlsl(capacity), spirv, error);
        if (!ok) std::printf("kernel compile (%u): %s\n", capacity, error.c_str());
        CHECK(ok && spirv.size() > 100);
        bool rayQuery = false, psb = false;
        // OpCapability (opcode 17, word count 2): RayQueryKHR = 4472, PhysicalStorageBufferAddresses = 5347.
        for (size_t i = 5; i + 1 < spirv.size(); ++i)
            if (spirv[i] == ((2u << 16) | 17u)) {
                if (spirv[i + 1] == 4472u) rayQuery = true;
                if (spirv[i + 1] == 5347u) psb = true;
            }
        CHECK(rayQuery && psb);
        std::printf("kernel capacity %u: %zu SPIR-V words, RayQueryKHR %d, PhysicalStorageBuffer %d\n",
                    capacity, spirv.size(), int(rayQuery), int(psb));
    }
    // ---- derived SSR hit body
    const std::string gb = gbuffer::prismaSsrBody(prisma::kSsr);
    const std::string hit = rtrefl::ssrHitBody(gb);
    CHECK(!gb.empty() && !hit.empty() && !has(hit, "RETURN(color)") && has(hit, "RETURN(vec4(reflected, clamp(fade, 0.0, 1.0)));"));
    CHECK(rtrefl::ssrHitBody("RETURN(color);").empty());   // anchors missing -> hybrid disabled
    // ---- specular G-buffer injection (GLSL; MSL structure)
    {
        std::string fs = "out vec4 o_color;\nvoid main() {\n#if defined(LUMAWEAVE_SURFACE)\n#endif\n"
                         "    vec3 col = diff * (amb * ao + direct) + sun * spec * sh + ambSpec * ao;\n}\n";
        CHECK(gbuffer::injectModelGlsl(fs) && gbuffer::injectSpecularGlsl(fs));
        CHECK(has(fs, "layout(location = 3) out vec4 o_rtEnvSpecular;") && has(fs, "o_rtEnvSpecular = vec4(ambSpec * ao, 1.0);"));
        CHECK(fs.find("o_rtEnvSpecular = vec4(ambSpec * ao, 1.0);") < fs.find("vec3 col = diff"));   // captured before use
        std::string noAnchor = "out vec4 o_color;\nvoid main() {\n#if defined(LUMAWEAVE_SURFACE)\n#endif\n}\n";
        CHECK(gbuffer::injectModelGlsl(noAnchor) && !gbuffer::injectSpecularGlsl(noAnchor));   // missing anchor reported
    }
    // ---- denoiser: catalog defaults, JSON, three compute kernels -> SPIR-V, MSL structure (one body each)
    CHECK(d.get("denoise") == 1.0f && d.get("denoiseIterations") == 3.0f && d.get("historyFrames") == 32.0f &&
          d.get("fireflyClamp") == 4.0f && d.get("bounces") == 1.0f && d.get("bounceMaxRoughness") == 0.0f);
    {
        issues.clear();
        const PrismaEffect dn = parsePrismaEffect(Json::parse(R"({"type":"rayTracedReflections","mode":"hybrid","bounces":2,"denoise":false,"denoiseIterations":5,"historyFrames":64,"fireflyClamp":0})"), false, &issues);
        CHECK(issues.empty() && dn.get("denoise") == 0.0f && dn.get("denoiseIterations") == 5.0f && dn.get("historyFrames") == 64.0f &&
              dn.get("fireflyClamp") == 0.0f && dn.get("bounces") == 2.0f);
        const PrismaEffect again2 = parsePrismaEffect(prismaEffectJson(dn), true);
        CHECK(again2.get("denoise") == 0.0f && again2.get("historyFrames") == 64.0f && again2.get("bounces") == 2.0f);
        const PrismaEffect clampd = parsePrismaEffect(Json::parse(R"({"type":"rayTracedReflections","denoiseIterations":9,"historyFrames":0})"), false);
        CHECK(clampd.get("denoiseIterations") == 5.0f && clampd.get("historyFrames") == 1.0f);
    }
    const std::pair<const char*, std::string> dnKernels[] = {
        {"temporal", rtDenoiseTemporalGlsl()}, {"a-trous", rtDenoiseAtrousGlsl()}, {"upsample", rtDenoiseUpsampleGlsl()}};
    for (const auto& [name, src] : dnKernels) {
        std::vector<uint32_t> spirv;
        std::string error;
        const bool ok = gfx::vk::compileComputeProgram(src, spirv, error);
        if (!ok) std::printf("denoiser %s: %s\n", name, error.c_str());
        CHECK(ok && spirv.size() > 100);
        std::printf("denoiser %s kernel: %zu SPIR-V words\n", name, spirv.size());
    }
    for (const std::string& m : {rtDenoiseTemporalMsl(), rtDenoiseAtrousMsl(), rtDenoiseUpsampleMsl()}) {
        CHECK(has(m, "kernel void cs_main(") && has(m, "constant DnU& cb [[buffer(8)]]") && has(m, "[[texture(4)]]") &&
              has(m, "#define vec4 float4") && has(m, "#define DN_FN static") && !has(m, "texelFetch") && !has(m, "imageStore"));
    }
    CHECK(has(rtDenoiseUpsampleMsl(), "depth2d<float> in2 [[texture(6)]]"));            // depth input = Metal depth texture
    CHECK(has(rtDenoiseTemporalMsl(), "texture2d<float, access::write> out3 [[texture(3)]]"));
    CHECK(!has(rtDenoiseTemporalMsl(), "[[texture(4)]],\n    texture2d<float> in0 [[texture(4)]]"));
    CHECK(sizeof(rtdn::Uniforms) == 304);
    // Composite: the denoised branch (p1.z) exists, the stage-4 upsample is kept for denoise off.
    CHECK(has(rtrefl::kRtComposite, "if (p1.z > 0.5)") && has(rtrefl::kRtComposite, "exp(-abs(a.z - vd)"));
    // ---- MSL kernel (structure only; compiled on the Mac by Device::createCompute)
    const std::string msl = rtReflectionKernelMsl(4096);
    CHECK(has(msl, "#include <metal_raytracing>") && has(msl, "kernel void cs_main(") &&
          has(msl, "intersection_query<triangle_data, instancing>") && has(msl, "[[buffer(11)]]") &&
          has(msl, "constant AiverseTextureTable& table [[buffer(10)]]") && has(msl, "get_committed_user_instance_id"));
    CHECK(has(msl, "static float3 rtrPath(") && has(msl, "rtrShadeHitParts(") && has(rtReflectionKernelGlsl(64), "vec3 rtrPath("));
    std::printf("rt_reflections_params: %d checks, %d failures\n", g_checks, g_errors);
    return g_errors ? 1 : 0;
}
