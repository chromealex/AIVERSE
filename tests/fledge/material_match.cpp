// Whether materials look the same to the graphics card, and the number of each look (engine/fledge/material_match.fdg): a digest of
// what the C++ code gave.
#include "engine/render/GpuMaterialState.h"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <random>
#include <vector>

using namespace nemi;
using namespace nemi::render;
static uint64_t g = 1469598103934665603ull;
static void put(uint64_t v) { g = (g ^ v) * 1099511628211ull, g ^= g >> 29; }
static std::mt19937 r(7);
static int below(int n) { return int(uint32_t(r()) % uint32_t(n)); }

template <class F> static void timed(const char* what, int n, F f) {
    if (!std::getenv("NEMI_TIME")) return;
    double best = 1e9;
    for (int k = 0; k < 15; ++k) {
        const auto t = std::chrono::steady_clock::now();
        for (int i = 0; i < n; ++i) f(i);
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t).count() / n);
    }
    std::printf("%s: %.3f us\n", what, best);
}

static std::vector<float*> numbers(Material& m) {
    Subsurface& s = m.subsurface;
    auto& p = m.macro;
    auto& a = p.appearance;
    auto& t = p.transmission;
    auto& q = p.grain;
    return {&m.alphaCutoff, &m.teamStrength, &m.normalScale, &m.occlusionStrength, &m.baseColor.x, &m.baseColor.y, &m.baseColor.z, &m.baseColor.w, &m.metallic,
            &m.roughness, &m.emissive.x, &m.emissive.y, &m.emissive.z, &m.emissiveStrength, &m.uvOffset.x, &m.uvOffset.y, &m.uvScale.x, &m.uvScale.y,
            &m.uvRotation, &m.fixedLight.x, &m.fixedLight.y, &m.fixedLight.z, &m.fixedLight.w, &m.thinTransmission, &m.shadowDiffusion, &m.fixedShade.x,
            &m.fixedShade.y, &m.sssStrength, &m.sssColor.x, &m.sssColor.y, &m.sssColor.z, &m.sssScale, &m.sssThickness, &m.humanProfile.x, &m.humanProfile.y,
            &m.eyeOptics.x, &m.eyeOptics.y, &m.eyeOptics.z, &m.eyeOptics.w, &s.color.x, &s.color.y, &s.color.z, &s.mfp.x, &s.mfp.y, &s.mfp.z, &s.strength,
            &s.backlight, &s.backlightFalloff, &s.wrap, &s.thinTransmission, &s.transmissionTint.x, &s.transmissionTint.y, &s.transmissionTint.z, &s.thickness,
            &s.anisotropy, &s.ior, &m.macroParticleMix.cellMetres, &m.macroParticleMix.fraction, &p.tileMetresU, &p.tileMetresV, &p.maxDisplacementMetres,
            &p.density, &a.strength, &a.chroma, &a.firstScaleMetres, &a.minScaleMetres, &a.persistence, &a.grainMix, &a.grainTint, &a.roughnessVariation,
            &a.anisotropy, &a.dielectricIor, &a.diffuseCoupling, &p.coating.coverage, &p.coating.thicknessMetres, &p.coating.scaleMetres, &t.strength, &t.ior,
            &t.thicknessMetres, &t.absorptionR, &t.absorptionG, &t.absorptionB, &q.microShadowStrength, &q.cellMetres, &q.minDiameter, &q.maxDiameter,
            &q.maxHeight, &q.minAspect, &p.fineRelief.amplitudeMetres};
}

// One thing of a material is another one.
static void change(Material& m) {
    if (below(3)) {
        const auto all = numbers(m);
        float& v = *all[size_t(below(int(all.size())))];
        switch (below(8)) {
            case 0: v = 0.f; break;
            case 1: v = -0.f; break;
            case 2: v = std::numeric_limits<float>::quiet_NaN(); break;
            case 3: v = 1.f; break;
            case 4: v = -v; break;
            default: v *= .5f + float(below(100)) * .01f; break;
        }
        return;
    }
    const auto turn = [](bool& b) { b = !b; };
    switch (below(38)) {
        case 0: m.shading = ShadingModel(below(6)); break;
        case 1: m.alpha = AlphaMode(below(5)); break;
        case 2: turn(m.doubleSided); break;
        case 3: turn(m.vertexOcclusion); break;
        case 4: turn(m.backOcclusion); break;
        case 5: turn(m.vertexColors); break;
        case 6: turn(m.castShadow); break;
        case 7: turn(m.receiveShadow); break;
        case 8: turn(m.transparent); break;
        case 9: turn(m.coverageFringe); break;
        case 10: m.team = TeamMode(below(5)); break;
        case 11: m.subsurface.mode = SubsurfaceMode(below(4)); break;
        case 12: m.subsurface.preset = below(2) ? "wax" : ""; break;
        case 13: m.subsurface.thicknessTex = below(9) - 1; break;
        case 14: m.subsurface.thicknessChannel = uint8_t(below(4)); break;
        case 15: turn(m.subsurface.localLights); break;
        case 16: turn(m.subsurface.ambientTransmission); break;
        case 17: turn(m.subsurface.occlusionAffectsScatter); break;
        case 18: m.baseTex = below(9) - 1; break;
        case 19: m.mrTex = below(9) - 1; break;
        case 20: m.normalTex = below(9) - 1; break;
        case 21: m.occlusionTex = below(9) - 1; break;
        case 22: m.emissiveTex = below(9) - 1; break;
        case 23: m.teamTex = below(9) - 1; break;
        case 24: m.macroParticleMix.material = below(3) - 1; break;
        case 25: m.macroParticleMix.seed = uint32_t(below(3)); break;
        case 26: turn(m.macroParticleMix.vertexAlpha); break;
        case 27: m.macro.grain.seed = uint64_t(below(3)); break;
        case 28: m.macro.grain.layoutVersion = uint8_t(1 + below(10)); break;
        case 29: m.macro.appearance.pattern = macro::AppearancePattern(below(7)); break;
        case 30: m.macro.appearance.maxOctaves = uint8_t(below(20)); break;
        case 31: m.macro.coating.kind = macro::CoatingKind(below(5)); break;
        case 32: m.macro.mode = macro::MaterialMode(below(4)); break;
        case 33: m.macro.maxDetail = uint8_t(1 + below(3)); break;
        case 34: m.macro.fineRelief.subdivisionsU = uint8_t(1 + below(4)); break;
        case 35: m.macro.heightTex = below(9) - 1; break;
        case 36: m.macroDerivedHeightTex = below(9) - 1; break;
        default: m.graphTextures[below(4)] = below(9) - 1; break;
    }
}

static std::shared_ptr<const graph::Program> program() {
    auto p = std::make_shared<graph::Program>();
    p->domain = below(5) ? "material" : "particle";
    p->glsl = below(2) ? "vec4 c = sg_input;" : "vec4 c = sg_input * 2.0;";
    p->msl = below(4) ? "float4 c = sg_input;" : "";
    if (!below(6)) p->vertexGlsl = "vec3 o;";
    if (!below(6)) p->vertexMsl = "float3 o;";
    for (int n = below(6); n > 0; --n) p->textures.push_back(below(2) ? "a.png" : "b.png");
    if (below(8)) p->outputs["color"] = below(5) ? "c" : "d";
    if (!below(8)) p->outputs["vertexOffset"] = "o";
    p->linearRadianceSlots = below(4) ? 0u : unsigned(below(16));
    p->usesVirtualTexture = !below(5);
    p->minQuality = below(5) ? 0 : 1;
    return p;
}

static Model pictures(int shift) {
    Model m;
    m.images.resize(8);
    for (int i = 0; i < 8; ++i) {
        Image& p = m.images[size_t(i)];
        p.tex = {i == 5 ? 0u : uint32_t(1 + (i + shift) / 2)};
        p.width = p.height = 64;
        p.gpuNormalXY = i == 2;
        p.importedLinearRadiance = i == 3;
        if (i == 4) p.virtualAlphaMask = {77u + uint32_t(shift)};
    }
    return m;
}

int main() {
    const Model one = pictures(0), two = pictures(1);
    std::vector<std::shared_ptr<const graph::Program>> graphs;
    for (int i = 0; i < 40; ++i) graphs.push_back(program());
    int alike = 0;
    for (int i = 0; i < 60000; ++i) {
        Material a;
        if (!below(3)) a.shaderGraph = graphs[size_t(below(40))];
        if (below(2)) a.macro = macro::microstructurePreset(macro::MicrostructurePreset(below(23)));
        if (!below(3)) a.macro.mode = macro::MaterialMode::NormalHeight, a.macro.heightTex = below(8);
        for (int n = below(12); n > 0; --n) change(a);
        Material b = a;
        for (int n = below(3); n > 0; --n) change(b);
        if (a.shaderGraph && !below(3)) b.shaderGraph = graphs[size_t(below(40))];
        if (a.shaderGraph && !below(3)) b.shaderGraph = std::make_shared<graph::Program>(*a.shaderGraph);
        const Model& other = below(6) ? one : two;
        const bool same = equivalentGpuMaterial(one, a, other, b);
        alike += same;
        put(same), put(gpuMaterialStateHash(one, a)), put(gpuMaterialStateHash(other, b));
        put(equivalentGpuPaletteState(one, a, other, b)), put(gpuPaletteStateHash(other, b));
        put(equivalentGpuIcbPbrPipelineMaterial(a, b)), put(gpuIcbPbrPipelineHash(b));
        put(gpuIcbFragmentGraphEligible(a)), put(equivalentGpuIcbGraphPipelineMaterial(a, b)), put(gpuIcbGraphPipelineHash(b));
        const float through = *numbers(b)[size_t(below(60))], deep = *numbers(a)[size_t(below(60))];
        const float thin = gpuPackThinSss(through, deep);
        uint32_t bits;
        std::memcpy(&bits, &thin, 4);
        put(bits);
    }
    std::printf("%d of 60000 pairs look the same, digest %llx\n", alike, (unsigned long long)g);
    const bool good = g == 0x15f42716f90bb924ull;
    Material plain, rich = plain;
    rich.macro = macro::microstructurePreset(macro::MicrostructurePreset::Sand);
    const Material twin = plain, richTwin = rich;
    timed("two plain materials", 10000, [&](int) { put(equivalentGpuMaterial(one, plain, one, twin)); });
    timed("two materials of sand", 10000, [&](int) { put(equivalentGpuMaterial(one, rich, one, richTwin)); });
    timed("number of a plain one", 10000, [&](int) { put(gpuMaterialStateHash(one, plain)); });
    timed("number of sand", 10000, [&](int) { put(gpuMaterialStateHash(one, rich)); });
    timed("two without colours", 10000, [&](int) { put(equivalentGpuPaletteState(one, plain, one, twin)); });
    timed("light through a thin thing", 10000, [&](int i) { put(uint64_t(gpuPackThinSss(float(i) * 1e-4f, .2f) * 1000.f)); });
    return good ? 0 : 1;
}
