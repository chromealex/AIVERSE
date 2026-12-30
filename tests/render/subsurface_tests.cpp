// Universal subsurface block (docs/subsurface.md), CPU side and shader sources:
//   * preset catalog = engine/assets/materials/subsurface-presets.json (embedded header in sync), all presets parse;
//   * JSON parsing (preset + overrides, ranges, unknown keys, thickness map loader), round trip;
//   * legacy fields -> block -> GPU rows exactly as the former packing (thin * 255, depth fract, ratio 3);
//   * material resolution (explicit block, legacy PBR fields, legacy skin profile, graph outputs, unlit);
//   * batching keys see the block;
//   * glTF KHR_materials_diffuse_transmission / volume / transmission and extras.aiverseSubsurface;
//   * Shader Graph accepts subsurfaceColor / thickness / transmission;
//   * SUBSURFACE injection: unique anchors in GLSL and MSL, base sources untouched, every permutation compiles as
//     GLSL ES 3.00, GLSL 3.30 core and Vulkan SPIR-V (the MSL twin is checked as text only: needs the Metal compiler).
#include "glslang/Public/ShaderLang.h"
#include "glslang/Public/ResourceLimits.h"
#include "engine/gfx/ColorSpace.h"
#include "engine/gfx/vulkan/VkShaderCompiler.h"
#include "engine/render/GpuMaterialState.h"
#include "engine/render/MaterialSubsurface.h"
#include "engine/render/ModelShaders.h"
#include "engine/render/Subsurface.h"
#include "engine/render/SubsurfaceShaders.h"
#include "engine/render/graph/ShaderGraph.h"
#include <cmath>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

using namespace aiverse;
using namespace aiverse::render;

namespace {
int g_checks = 0, g_failures = 0;
void check(bool ok, const std::string& what) {
    ++g_checks;
    if (!ok) { ++g_failures; std::fprintf(stderr, "FAIL: %s\n", what.c_str()); }
}
bool near(float a, float b, float eps = 1e-6f) { return std::fabs(a - b) <= eps; }

std::string base64(const std::string& in) {
    static const char* t = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string out;
    size_t i = 0;
    for (; i + 2 < in.size(); i += 3) {
        const uint32_t v = (uint8_t(in[i]) << 16) | (uint8_t(in[i + 1]) << 8) | uint8_t(in[i + 2]);
        out += t[v >> 18]; out += t[(v >> 12) & 63]; out += t[(v >> 6) & 63]; out += t[v & 63];
    }
    if (i + 1 == in.size()) { const uint32_t v = uint8_t(in[i]) << 16; out += t[v >> 18]; out += t[(v >> 12) & 63]; out += "=="; }
    else if (i + 2 == in.size()) { const uint32_t v = (uint8_t(in[i]) << 16) | (uint8_t(in[i + 1]) << 8); out += t[v >> 18]; out += t[(v >> 12) & 63]; out += t[(v >> 6) & 63]; out += '='; }
    return out;
}

// One-triangle glTF whose single material carries `materialJson`.
std::unique_ptr<Model> gltfWithMaterial(const std::string& materialJson, std::vector<std::string>& warnings) {
    const float pos[9] = {0, 0, 0, 1, 0, 0, 0, 1, 0};
    const std::string bytes(reinterpret_cast<const char*>(pos), sizeof pos);
    const std::string doc = R"({"asset":{"version":"2.0"},"buffers":[{"byteLength":36,"uri":"data:application/octet-stream;base64,)" +
        base64(bytes) + R"("}],"bufferViews":[{"buffer":0,"byteLength":36}],
        "accessors":[{"bufferView":0,"componentType":5126,"count":3,"type":"VEC3","min":[0,0,0],"max":[1,1,0]}],
        "meshes":[{"primitives":[{"attributes":{"POSITION":0},"material":0}]}],"nodes":[{"mesh":0}],"scenes":[{"nodes":[0]}],
        "materials":[)" + materialJson + "]}";
    return loadModel("subsurface.gltf", [&](const std::string& path, std::string& out) {
        if (path != "subsurface.gltf") return false;
        out = doc;
        return true;
    }, &warnings);
}

bool compileGlsl(const char* label, const std::string& src, int version, EProfile profile) {
    glslang::TShader sh(EShLangFragment);
    const char* s = src.c_str();
    sh.setStrings(&s, 1);
    const bool ok = sh.parse(GetDefaultResources(), version, profile, false, true, EShMsgDefault);
    if (!ok) std::fprintf(stderr, "%s: FAILED\n%s\n", label, sh.getInfoLog());
    return ok;
}
} // namespace

int aiverseMain(int argc, char** argv) {
    // ---------------------------------------------------------------- presets (data catalog)
    {
        const auto names = subsurfacePresetNames();
        for (const char* wanted : {"foliage", "grass", "skin", "wax", "marble", "jade", "snow", "ice", "cloth_thin",
                                   "paper", "lampshade", "plastic", "fruit"}) {
            bool found = false;
            for (const auto& n : names) found = found || n == wanted;
            check(found, std::string("preset '") + wanted + "' in the catalog");
        }
        for (const auto& name : names) {
            std::vector<std::string> problems;
            Subsurface s;
            const bool ok = applySubsurfaceJson(s, subsurfacePresetCatalog()["presets"][name],
                                                [&](const std::string& m) { problems.push_back(m); });
            check(ok && problems.empty(), "preset '" + name + "' parses without warnings" + (problems.empty() ? "" : ": " + problems[0]));
            const Subsurface p = subsurfacePreset(name);
            check(p.mode != SubsurfaceMode::None && subsurfaceActive(p) && p.preset == name, "preset '" + name + "' is active");
        }
        // The embedded header must equal the JSON file (tools/render/gen_subsurface_presets.py).
        if (argc > 1) {
            std::ifstream in(std::string(argv[1]) + "/engine/assets/materials/subsurface-presets.json", std::ios::binary);
            std::stringstream text; text << in.rdbuf();
            check(in.good() || !text.str().empty(), "preset JSON readable");
            std::string json = text.str();
            std::erase(json, '\r'); // a Windows checkout with core.autocrlf=true has CRLF; the header is LF
            check(json == kSubsurfacePresetsJson, "SubsurfacePresetsData.h matches subsurface-presets.json (run tools/render/gen_subsurface_presets.py)");
        }
        // Skin preset reproduces the former VIVID skin constants at full scattering.
        const Subsurface skin = subsurfacePreset("skin");
        check(skin.mode == SubsurfaceMode::Wrap && near(skin.strength, 0.65f) && near(skin.wrap, 0.45f) &&
              near(skin.backlightFalloff, 3) && near(skin.backlight * skin.strength, 0.12f, 1e-5f) &&
              near(skin.transmissionTint.x, 0.65f) && near(skin.transmissionTint.y, 0.19f) && near(skin.transmissionTint.z, 0.12f) &&
              !skin.occlusionAffectsScatter, "skin preset = former VIVID skin lobe constants");
        const Subsurface half = scaledSubsurface(skin, 0.5f);
        check(near(half.strength, 0.325f) && near(half.wrap, 0.225f) && near(half.backlight, skin.backlight),
              "scaledSubsurface scales strength and wrap");
    }
    // ---------------------------------------------------------------- JSON
    {
        Subsurface s;
        std::vector<std::string> warnings;
        auto warn = [&](const std::string& m) { warnings.push_back(m); };
        check(applySubsurfaceJson(s, Json::parse(R"("wax")"), warn) && s.preset == "wax" && s.mode == SubsurfaceMode::Volume, "preset name");
        check(applySubsurfaceJson(s, Json::parse(R"({"preset":"foliage","thinTransmission":0.6,"transmissionTint":[1,0.5,0.25],"anisotropy":0.4})"), warn) &&
              s.mode == SubsurfaceMode::Thin && near(s.thinTransmission, 0.6f) && near(s.transmissionTint.y, 0.5f) && near(s.anisotropy, 0.4f),
              "preset + overrides");
        warnings.clear();
        check(!applySubsurfaceJson(s, Json::parse(R"({"thinTransmission":1.5})"), warn) && near(s.thinTransmission, 1.0f) && !warnings.empty(),
              "out of range clamps and warns");
        warnings.clear();
        check(!applySubsurfaceJson(s, Json::parse(R"({"colour":[1,1,1]})"), warn) && !warnings.empty(), "unknown key warns");
        check(!applySubsurfaceJson(s, Json::parse(R"("velvet")"), warn), "unknown preset fails");
        check(applySubsurfaceJson(s, Json::parse(R"({"mfp":0.05})"), warn) && near(s.mfp.x, 0.05f) && near(s.mfp.z, 0.05f), "scalar mfp");
        int loaded = -1;
        check(applySubsurfaceJson(s, Json::parse(R"({"thicknessMap":"tex/thick.png","thicknessChannel":"a"})"), warn,
                                  [&](const std::string& p) { loaded = p == "tex/thick.png" ? 5 : -1; return loaded; }) &&
              s.thicknessTex == 5 && s.thicknessChannel == 3, "thickness map through the texture loader");
        Subsurface a = subsurfacePreset("jade"), b;
        a.localLights = false; a.thicknessTex = -1;
        check(applySubsurfaceJson(b, subsurfaceToJson(a)) && b == a, "subsurfaceToJson round trip");
        check(applySubsurfaceJson(s, Json::parse(R"("none")"), warn) && s.mode == SubsurfaceMode::None, "\"none\" clears");
        check(subsurfaceParameter("anisotropy") && subsurfaceParameter("thicknessMap") && !subsurfaceParameter("sssStrength"),
              "parameter catalog");
    }
    // ---------------------------------------------------------------- legacy fields -> block -> rows
    {
        const Subsurface none = legacySubsurface(0, 0, {1, 1, 1}, 0.5f, 0.2f);
        check(none.mode == SubsurfaceMode::None, "no legacy fields: no block");
        const Subsurface thin = legacySubsurface(0.35f, 0, {1, 1, 1}, 0.5f, 0);
        check(thin.mode == SubsurfaceMode::Thin && !thin.localLights && !thin.ambientTransmission, "legacy thin = thin sheet, sun only");
        const Subsurface vol = legacySubsurface(0.35f, 0.6f, {1, 0.4f, 0.2f}, 0.8f, 0.06f);
        check(vol.mode == SubsurfaceMode::Volume && vol.occlusionAffectsScatter && near(vol.backlight, 0.4f), "legacy depth = volume");
        Subsurface mapped=thin;
        mapped.thickness=.00024f;mapped.mfp={.00012f,.00024f,.00006f};
        const auto sheet=gpuPackSubsurface(mapped,1),plain=gpuPackSubsurface(mapped,0);
        check(sheet.v[2][0]==2.f && sheet.v[2][1]==1.f && sheet.v[2][2]>2.f &&
              sheet.v[2][3]==0.f && plain.v[2][0]==0.f, "mapped thin sheet optical depth without volume scattering");
        const auto rows = gpuPackSubsurface(vol);
        const float packed = std::round(0.35f * 255.0f) + 0.06f;
        check(rows.v[3][0] == std::round(0.35f * 255.0f), "thin stored as the former integer");
        check(rows.v[2][3] == packed - std::floor(packed), "depth = fract of the former packed float");
        check(rows.v[2][0] == 3.0f && rows.v[2][1] == 3.0f && rows.v[2][2] == 3.0f, "legacy thickness / mfp ratio exactly 3");
        check(rows.v[1][3] == 0.8f && rows.v[0][3] == 0.6f && rows.v[4][0] == 0.4f && rows.v[3][1] == 0.0f, "wrap, strength, backlight, auto falloff");
        check(rows.v[4][3] == 4.0f, "legacy flags: occlusion on scatter only");
    }
    // ---------------------------------------------------------------- material resolution and keys
    {
        Material m;
        check(!subsurfaceShaderActive(m), "plain material: no SUBSURFACE permutation");
        m.thinTransmission = 0.42f;
        check(subsurfaceShaderActive(m) && effectiveSubsurface(m).mode == SubsurfaceMode::Thin, "legacy thin field");
        m.subsurface = subsurfacePreset("grass");
        check(effectiveSubsurface(m).preset == "grass", "explicit block wins over the fields");
        m.shading = ShadingModel::Unlit;
        check(!subsurfaceShaderActive(m), "unlit never scatters");
        Material skin; skin.shading = ShadingModel::Skin; skin.humanProfile = {0.2f, 0.5f};
        const Subsurface s = effectiveSubsurface(skin);
        check(s.mode == SubsurfaceMode::Wrap && near(s.strength, 0.65f * 0.2f) && near(s.wrap, 0.45f * 0.2f), "legacy skin profile -> skin preset");
        Material graphOnly;
        graphOnly.shaderGraph = std::make_shared<graph::Program>(graph::compile(Json::parse(R"({"version":1,"domain":"material","nodes":[
            {"id":"c","op":"constant","value":[0.8,0.8,0.8,1]},{"id":"t","op":"constant","value":0.5}],
            "outputs":{"color":"c","transmission":"t","subsurfaceColor":"c","thickness":"t"}})"), "material"));
        check(graphWritesSubsurface(graphOnly) && subsurfaceShaderActive(graphOnly), "graph subsurface outputs select the permutation");
        Model model;
        Material x, y; x.subsurface = subsurfacePreset("wax"); y.subsurface = subsurfacePreset("wax");
        check(equivalentGpuMaterial(model, x, model, y) && gpuMaterialStateHash(model, x) == gpuMaterialStateHash(model, y), "equal blocks batch");
        y.subsurface.thickness = 0.5f;
        check(!equivalentGpuMaterial(model, x, model, y) && gpuMaterialStateHash(model, x) != gpuMaterialStateHash(model, y), "different blocks split");
        Material ao; ao.subsurface = subsurfacePreset("marble"); ao.subsurface.thicknessTex = 2;
        check(subsurfaceThicknessSource(ao, ao.subsurface) == 1 && subsurfaceThicknessInOcclusionSlot(ao, ao.subsurface), "thickness takes the free occlusion slot");
        ao.occlusionTex = 2;
        check(subsurfaceThicknessSource(ao, ao.subsurface) == 1 && !subsurfaceThicknessInOcclusionSlot(ao, ao.subsurface), "thickness = occlusion image");
        ao.occlusionTex = 1; ao.mrTex = 2;
        check(subsurfaceThicknessSource(ao, ao.subsurface) == 2, "thickness = metallic-roughness image");
        ao.mrTex = 3;
        check(subsurfaceThicknessSource(ao, ao.subsurface) == 0, "no slot: constant thickness");
    }
    // ---------------------------------------------------------------- glTF
    {
        std::vector<std::string> w;
        auto m = gltfWithMaterial(R"({"name":"leaf","extensions":{"KHR_materials_diffuse_transmission":{
            "diffuseTransmissionFactor":0.4,"diffuseTransmissionColorFactor":[1,0.8,0.3]}}})", w);
        check(m && m->materials[0].subsurface.mode == SubsurfaceMode::Thin && near(m->materials[0].subsurface.thinTransmission, 0.4f) &&
              near(m->materials[0].subsurface.transmissionTint.z, 0.3f), "KHR_materials_diffuse_transmission -> thin");
        w.clear();
        m = gltfWithMaterial(R"({"name":"wax","extensions":{"KHR_materials_diffuse_transmission":{"diffuseTransmissionFactor":0.7},
            "KHR_materials_volume":{"thicknessFactor":0.05,"attenuationDistance":0.02,"attenuationColor":[0.9,0.5,0.2]}}})", w);
        const auto& v = m->materials[0].subsurface;
        check(m && v.mode == SubsurfaceMode::Volume && near(v.thickness, 0.05f) && near(v.strength, 0.7f) &&
              near(v.mfp.x, 0.02f / -std::log(0.9f), 1e-4f) && v.mfp.x > v.mfp.y && v.mfp.y > v.mfp.z, "KHR_materials_volume -> volume with mfp");
        w.clear();
        m = gltfWithMaterial(R"({"name":"frosted","pbrMetallicRoughness":{"roughnessFactor":0.5},
            "extensions":{"KHR_materials_transmission":{"transmissionFactor":0.8}}})", w);
        check(m && m->materials[0].subsurface.mode == SubsurfaceMode::Thin && near(m->materials[0].subsurface.thinTransmission, 0.4f) && !w.empty(),
              "KHR_materials_transmission diffuse part (factor * roughness), warned");
        w.clear();
        m = gltfWithMaterial(R"({"name":"jade","extras":{"aiverseSubsurface":{"preset":"jade","thickness":0.2}}})", w);
        check(m && m->materials[0].subsurface.preset == "jade" && near(m->materials[0].subsurface.thickness, 0.2f) && w.empty(),
              "extras.aiverseSubsurface");
        w.clear();
        m = gltfWithMaterial(R"({"name":"plain"})", w);
        check(m && m->materials[0].subsurface.mode == SubsurfaceMode::None, "no extension: no block");
    }
    // ---------------------------------------------------------------- Shader Graph outputs
    {
        bool ok = true;
        try {
            graph::compile(Json::parse(R"({"version":1,"domain":"material","nodes":[{"id":"c","op":"constant","value":[1,0.5,0.2,1]}],
                "outputs":{"color":"c","subsurfaceColor":"c","thickness":"c","transmission":"c"}})"), "material");
        } catch (const std::exception& e) { ok = false; std::fprintf(stderr, "%s\n", e.what()); }
        check(ok, "material graph accepts subsurfaceColor / thickness / transmission");
        bool rejected = false;
        try {
            graph::compile(Json::parse(R"({"version":1,"domain":"postfx","nodes":[{"id":"c","op":"constant","value":[1,1,1,1]}],"outputs":{"color":"c","transmission":"c"}})"), "postfx");
        } catch (const std::exception&) { rejected = true; }
        check(rejected, "postfx graphs reject subsurface outputs");
    }
    // ---------------------------------------------------------------- shader injection and compilation
    {
        const std::string fs = shaders::kModelFS, msl = shaders::kModelMSL;
        check(fs.find("m_sss") == std::string::npos && msl.find("sss0") == std::string::npos,
              "ordinary model sources carry no subsurface rows (non-subsurface programs unchanged)");
        std::string g = fs, m = msl;
        check(subsurface::injectGlsl(g), "GLSL injection anchors");
        check(subsurface::injectMsl(m), "MSL injection anchors");
        check(g.find("human skin") != std::string::npos && g.find("transmitted * scatter * 0.12") == std::string::npos,
              "GLSL: skin branch kept, its scattering moved to the block");
        check(m.find("transmitted * scatter * 0.12") == std::string::npos && m.find("aiverseSssLocal(sss, lu, tex9") != std::string::npos,
              "MSL: same structure (text check, Metal compiler not available here)");
        for (const char* name : {"aiverseSssAmbientThrough", "aiverseSssThrough", "aiverseSssLobe", "aiverseSssLocal", "aiverseSssSunScatter", "AiverseSss", "sss_color", "sss_thickness", "sss_transmission"})
            check(g.find(name) != std::string::npos && m.find(name) != std::string::npos, std::string("GLSL/MSL twins define ") + name);
        for (const auto* shader : {&g, &m}) {
            check(shader->find("ambBack * ambientThrough - amb") != std::string::npos &&
                  shader->find("ambBack * sss_through") == std::string::npos &&
                  shader->find(" * sss_through - dynamicGiAt") == std::string::npos,
                  "diffuse hemisphere and GI must not follow the phase of the sun");
            check(shader->find("ambientThrough *= exp(") != std::string::npos &&
                  shader->find("backNdl*sss_through") != std::string::npos,
                  "thin mapped absorption retained alongside directional transmission");
        }
        std::string again = g;
        check(!subsurface::injectGlsl(again), "injection is not applied twice");

        glslang::InitializeProcess();
        const std::vector<std::string> permutations = {
            "", "#define NORMALMAP 1\n", "#define ALPHAMASK 1\n", "#define MATERIAL_PALETTE 1\n",
            "#define PROBES 1\n#define AIVERSE_GIQ 2\n", "#define LIGHTMAP 1\n#define AIVERSE_GIQ 1\n",
            "#define AIVERSE_MODEL_ENVIRONMENT 1\n", "#define SKINNED 1\n", "#define MORPH 1\n",
            "#define DYNAMIC_GI 1\n#define DYNAMIC_GI_TEXTURE tex13\n#define DYNAMIC_GI_SLOT 13\n#define DYNAMIC_GI_BUFFER 7\n#define DYNAMIC_GI_UNIFORM U6\n",
            "#define NORMALMAP 1\n#define ALPHAMASK 1\n#define LODFADE 1\n"};
        int compiled = 0;
        for (int q = 0; q <= 2; ++q)
            for (const auto& extra : permutations) {
                const std::string defs = "#define AIVERSE_INST 1\n#define AIVERSE_Q " + std::to_string(q) + "\n" + extra;
                std::string body = defs + shaders::kModelFS;
                const bool injected = subsurface::injectGlsl(body);
                check(injected, "inject Q" + std::to_string(q) + " " + extra);
                const std::string label = "Q" + std::to_string(q) + " [" + extra + "]";
                const bool es = compileGlsl(("ES 300 " + label).c_str(), "#version 300 es\nprecision highp float;\nprecision highp int;\n" +
                                            gfx::colorShaderPrefix(false, false) + body, 300, EEsProfile);
                const bool core = compileGlsl(("330 " + label).c_str(), "#version 330 core\n" + gfx::colorShaderPrefix(false, false) + body, 330, ECoreProfile);
                std::string vertex = defs + shaders::kModelVS;
                check(subsurface::injectGlslVertex(vertex), "vertex U2 rows " + label);
                gfx::vk::SpirvProgram program;
                const bool spirv = gfx::vk::compileProgram(vertex, body, false, program);
                if (!spirv) std::fprintf(stderr, "SPIR-V %s: %s\n", label.c_str(), program.error.c_str());
                gfx::vk::SpirvProgram hdr;
                const bool spirvHdr = gfx::vk::compileProgram(vertex, body, true, hdr);
                check(es && core && spirv && spirvHdr, "SUBSURFACE permutation compiles (ES 3.00, 3.30, SPIR-V, SPIR-V HDR): " + label);
                compiled += es && core && spirv && spirvHdr;
            }
        glslang::FinalizeProcess();
        std::printf("subsurface: %d SUBSURFACE permutations compiled as GLSL ES 3.00, GLSL 3.30 and SPIR-V\n", compiled);
    }
    std::printf("subsurface_tests: %d checks, %d failures\n", g_checks, g_failures);
    return g_failures ? 1 : 0;
}
