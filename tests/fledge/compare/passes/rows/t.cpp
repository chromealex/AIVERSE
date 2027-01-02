// The rows of materials and the slots of pictures: old C++ against Fledge
#include <bit>
#include <cstdio>
#include <memory>
#include <vector>
#include <dlfcn.h>
#include "engine/render/Model.h"
#include "engine/render/Renderer3DModelDetails.h"
#include "engine/render/ModelSamplingPolicy.h"
#include "engine/render/graph/ShaderGraph.h"
using namespace nemi; using namespace nemi::render;
struct Row { double* ptr; int64_t len; }; struct Words { int64_t* ptr; int64_t len; };
static const double* at;
static float F() { return float(*at++); } static int64_t I() { return int64_t(*at++); } static bool B() { return *at++ != 0; }
static float2 V2() { float x = F(), y = F(); return {x, y}; } static float3 V3() { float x = F(), y = F(), z = F(); return {x, y, z}; }
static float4 V4() { float x = F(), y = F(), z = F(), w = F(); return {x, y, z, w}; }
static int64_t bits(float x) { return std::bit_cast<uint32_t>(x); }
int main(int argc, char** argv) {
    void* so = dlopen(argv[3], RTLD_NOW); if (!so) return puts(dlerror()), 2;
    auto inputs = (Row(*)(int))dlsym(so, "look_inputs"); auto words = (Words(*)(int))dlsym(so, "look_words"), slots = (Words(*)(int))dlsym(so, "slot_words"), wants = (Words(*)(int))dlsym(so, "slot_inputs");
    auto a1 = std::make_shared<GraphImagePin::element_type>(), a2 = std::make_shared<GraphImagePin::element_type>(); GraphImagePin pins[3] = {{}, a1, a2};
    size_t wrong = 0, deep = 0, graphs = 0; uint64_t h = 1469598103934665603ull, hs = h; auto fold = [](uint64_t h, const std::vector<int64_t>& v) { for (auto x : v) h = (h ^ uint64_t(x)) * 1099511628211ull; return h; };
    for (int seed = atoi(argv[1]); seed < atoi(argv[2]); ++seed) {
        const Row in = inputs(seed); std::vector<double> copy(in.ptr, in.ptr + in.len); at = copy.data();
        Model m; for (int64_t n = I(); n > 0; --n) { Image i; i.tex.id = uint32_t(I()); i.virtualAlphaMask.id = uint32_t(I()); i.proceduralGraphPin = pins[I()]; i.proceduralGraphRetired = B(); i.gpuNormalXY = B(); if (B()) i.macroNormalRelief = std::make_shared<MacroNormalReliefSource>(); if (B()) (n & 1 ? i.proceduralLinearRadiance : i.importedLinearRadiance) = true; m.images.push_back(i); }
        Material t; t.shading = ShadingModel(I()); t.team = TeamMode(I()); t.alpha = AlphaMode(I()); t.coverageFringe = B(); t.vertexOcclusion = B(); t.backOcclusion = B(); t.vertexColors = B(); t.baseColor = V4(); t.emissive = V3();
        for (float* p : {&t.metallic, &t.roughness, &t.normalScale, &t.occlusionStrength, &t.emissiveStrength, &t.alphaCutoff, &t.teamStrength, &t.uvRotation, &t.shadowDiffusion, &t.thinTransmission, &t.sssStrength, &t.sssScale, &t.sssThickness}) *p = F();
        t.uvOffset = V2(); t.uvScale = V2(); t.fixedLight = V4(); t.fixedShade = V2(); t.sssColor = V3(); t.humanProfile = V2(); t.eyeOptics = V4();
        for (int* p : {&t.baseTex, &t.mrTex, &t.normalTex, &t.occlusionTex, &t.emissiveTex, &t.teamTex}) *p = int(I());
        if (int64_t n = I()) { const int channel[6] = {0, 2, 1, 3, 4, 5}; for (int64_t i = 0; i < n; ++i) t.proceduralGraphPins = withGraphMaterialPin(t.proceduralGraphPins, size_t(channel[i]), pins[I()]); }
        for (int& x : t.graphTextures) x = int(I()); for (auto& x : t.graphSourcePins) x = pins[I()];
        if (B()) { auto p = std::make_shared<graph::Program>(); p->linearRadianceSlots = uint8_t(I()); if (B()) p->outputs["thickness"] = "x"; t.shaderGraph = p; ++graphs; }
        auto& s = t.subsurface; s.mode = SubsurfaceMode(I()); s.color = V3(); s.mfp = V3(); s.transmissionTint = V3();
        for (float* p : {&s.strength, &s.backlight, &s.backlightFalloff, &s.wrap, &s.thinTransmission, &s.thickness, &s.anisotropy, &s.ior}) *p = F();
        s.thicknessTex = int(I()); s.thicknessChannel = uint8_t(I()); s.localLights = B(); s.ambientTransmission = B(); s.occlusionAffectsScatter = B();
        const bool grains = B(); float4 g{}; if (grains) g = V4(); const float snow = F(); const float4 reveal = V4(), axis = V4();
        if (at != copy.data() + copy.size()) return puts("rows do not fit"), 2;
        model_detail::ModelSubsurfaceUniforms mu{};
        static_cast<model_detail::ModelMaterialUniforms&>(mu) = model_detail::packModelMaterialU2(t, resolvedLinearEmissive(m, t), resolvedLinearBaseColor(m, t), resolvedBc5Normal(m, t));
        if (grains) { std::memcpy(mu.eyeOptics, &g, 16); if (g.z < 0) mu.misc[3] = float(int(mu.misc[3]) & ~6); }
        else if (t.shading == ShadingModel::Pbr && snow > 0) { mu.eyeOptics[0] = std::min(snow, 1.f); mu.eyeOptics[1] = 1; mu.eyeOptics[2] = mu.eyeOptics[3] = -2; }
        const bool rows = subsurfaceShaderActive(t); if (rows) packModelSubsurfaceRows(mu, t), ++deep;
        if (reveal.w > 0) std::memcpy(mu.reveal, &reveal, 16), std::memcpy(mu.revealAxis, &axis, 16);
        std::vector<int64_t> w; for (int i = 0; i < 60; ++i) w.push_back(bits(reinterpret_cast<const float*>(&mu)[i])); w.push_back(rows ? 60 : 40);
        int i = 1; for (auto slot : {&Material::baseTex, &Material::mrTex, &Material::normalTex, &Material::emissiveTex, &Material::teamTex}) w.push_back(resolvedMaterialTexture(m, t, slot, {uint32_t(i++)}).id);
        w.push_back((subsurfaceThicknessInOcclusionSlot(t, t.subsurface) ? resolvedSubsurfaceThicknessTexture(m, t, {9}) : resolvedMaterialTexture(m, t, &Material::occlusionTex, {9})).id); w.push_back(resolvedMaterialAlphaCoverage(m, t).id);
        for (size_t k = 0; k < 4; ++k) w.push_back(resolvedGraphSourceTexture(m, t, k, {8}).id); w.push_back(rows);
        const Words n = words(seed); std::vector<int64_t> v(n.ptr, n.ptr + n.len); h = fold(h, w);
        if (v != w && ++wrong < 15) for (size_t k = 0; k < std::max(v.size(), w.size()); ++k) if (k >= v.size() || k >= w.size() || v[k] != w[k]) { printf("seed %d word %zu/%zu/%zu old %llx new %llx (light %d)\n", seed, k, w.size(), v.size(), k < w.size() ? (long long)w[k] : -9, k < v.size() ? (long long)v[k] : -9, int(t.shading)); break; }
        const Words q = wants(seed); const std::vector<int64_t> x(q.ptr, q.ptr + q.len);
        const auto p = modelSamplingPlan(int(x[0]), size_t(x[2]), x[1], x[3], x[4], x[5], x[6], true); std::vector<int64_t> o{p.graph + p.virtualTexture * 2 + p.alphaR8 * 4 + p.graphBudgetFallback * 8, p.graphSlot, p.atlasSlot, p.tableSlot, p.dynamicGiSlot,
            modelUsedTextureSlots(p, p.graph ? size_t(x[2]) : 0, x[7], x[5], x[8]), modelMacroUsedTextureSlots(1, x[5], x[9], size_t(x[2]))};
        const Words z = slots(seed); const std::vector<int64_t> u(z.ptr, z.ptr + z.len); hs = fold(hs, o);
        if (u != o && ++wrong < 15) { printf("slots %d:", seed); for (size_t k = 0; k < o.size(); ++k) printf(" %lld/%lld", (long long)o[k], (long long)u[k]); puts(""); }
    }
    printf("%zu wrong, %zu with light inside, %zu graphs, sums %016llx %016llx\n", wrong, deep, graphs, (unsigned long long)h, (unsigned long long)hs);
}
