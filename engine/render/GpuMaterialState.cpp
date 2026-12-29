// material_match.fdg for the renderer: a material as two rows, in the order of that file.
#include "GpuMaterialState.h"
#include "engine/core/HashPrimitives.h"
#include "engine/fledge/Call.h"
#include <array>
#include <cstring>

namespace nemi::render {
namespace {
using fledge::detail::items;

struct Rows {
    std::array<float, 89> n;
    std::array<uint64_t, 50> k;
};

void rows(const Model& model, const Material& m, bool palette, Rows& out) {
    const macro::MaterialProfile& p = m.macro;
    const Subsurface& s = m.subsurface;
    const auto& mix = m.macroParticleMix;
    const auto &c = p.appearance;
    const auto& g = p.grain;
    const auto& t = p.transmission;
    // Per-command factors of a palette are not part of the look.
    const float4 base = palette ? float4{1, 1, 1, 1} : m.baseColor;
    out.n = {m.alphaCutoff, m.teamStrength, m.normalScale, m.occlusionStrength, base.x, base.y, base.z, base.w, palette ? 0 : m.metallic, palette ? 0 : m.roughness,
             m.emissive.x, m.emissive.y, m.emissive.z, m.emissiveStrength, m.uvOffset.x, m.uvOffset.y, m.uvScale.x, m.uvScale.y, m.uvRotation,
             m.fixedLight.x, m.fixedLight.y, m.fixedLight.z, m.fixedLight.w, m.thinTransmission, m.shadowDiffusion, m.fixedShade.x, m.fixedShade.y,
             m.sssStrength, m.sssColor.x, m.sssColor.y, m.sssColor.z, m.sssScale, m.sssThickness, m.humanProfile.x, m.humanProfile.y,
             m.eyeOptics.x, m.eyeOptics.y, m.eyeOptics.z, m.eyeOptics.w,
             s.color.x, s.color.y, s.color.z, s.mfp.x, s.mfp.y, s.mfp.z, s.strength, s.backlight, s.backlightFalloff, s.wrap, s.thinTransmission,
             s.transmissionTint.x, s.transmissionTint.y, s.transmissionTint.z, s.thickness, s.anisotropy, s.ior,
             mix.cellMetres, mix.fraction, p.tileMetresU, p.tileMetresV,
             c.strength, c.chroma, c.firstScaleMetres, c.minScaleMetres, c.persistence, c.grainMix, c.grainTint, c.roughnessVariation, c.anisotropy, c.dielectricIor,
             c.diffuseCoupling, p.coating.coverage, p.coating.thicknessMetres, p.coating.scaleMetres,
             t.strength, t.ior, t.thicknessMetres, t.absorptionR, t.absorptionG, t.absorptionB,
             g.microShadowStrength, g.cellMetres, g.minDiameter, g.maxDiameter, g.maxHeight, g.minAspect, p.density, p.maxDisplacementMetres, p.fineRelief.amplitudeMetres};
    const auto texture = [&](int Material::* slot) { return uint64_t(resolvedMaterialTexture(model, m, slot).id); };
    const bool relief = macro::heightReliefMaterialEnabled(m);
    out.k = {uint64_t(m.shading), uint64_t(m.alpha), m.doubleSided, m.vertexOcclusion, m.backOcclusion, m.vertexColors, m.castShadow, m.receiveShadow, m.transparent,
             m.coverageFringe, uint64_t(m.team), uint64_t(s.mode), uint64_t(int64_t(s.thicknessTex)), s.thicknessChannel,
             (s.localLights ? 1u : 0u) | (s.ambientTransmission ? 2u : 0u) | (s.occlusionAffectsScatter ? 4u : 0u),
             s.thicknessTex >= 0 ? resolvedSubsurfaceThicknessTexture(model, m).id : 0,
             texture(&Material::baseTex), texture(&Material::mrTex), texture(&Material::normalTex), texture(&Material::occlusionTex), texture(&Material::emissiveTex),
             texture(&Material::teamTex), resolvedMaterialAlphaCoverage(model, m).id, resolvedLinearEmissive(model, m), resolvedLinearBaseColor(model, m),
             resolvedBc5Normal(model, m), 0, 0, 0, 0, 0,
             uint32_t(mix.material), mix.seed, mix.vertexAlpha, relief, relief ? macro::resolvedHeightReliefTexture(model, m).id : 0,
             macro::appearanceEnabled(p), macro::coatingEnabled(p), macro::transmissionEnabled(p), macro::analyticSurfaceEnabled(p),
             g.seed, p.maxDetail, c.maxOctaves, uint64_t(c.pattern), uint64_t(p.coating.kind), g.layoutVersion, uint64_t(p.mode),
             p.fineRelief.subdivisionsU, p.fineRelief.subdivisionsV, p.fineRelief.twoSided};
    if (m.shaderGraph) {
        const size_t count = std::min<size_t>(m.shaderGraph->textures.size(), 4);
        for (size_t i = 0; i < count; ++i) out.k[26 + i] = resolvedGraphSourceTexture(model, m, i).id;
        out.k[30] = count;
    }
}

bool sameGraph(const graph::Program& g, const graph::Program& h) {
    return &g == &h || (g.domain == h.domain && g.vertexGlsl == h.vertexGlsl && g.vertexMsl == h.vertexMsl && g.glsl == h.glsl && g.msl == h.msl &&
                        g.outputs == h.outputs && g.linearRadianceSlots == h.linearRadianceSlots && g.minQuality == h.minQuality &&
                        g.usesVirtualTexture == h.usesVirtualTexture);
}

bool same(const Model& ma, const Material& a, const Model& mb, const Material& b, bool palette) {
    if (a.shaderGraph != b.shaderGraph && (!a.shaderGraph || !b.shaderGraph || !sameGraph(*a.shaderGraph, *b.shaderGraph) ||
                                           a.shaderGraph->textures != b.shaderGraph->textures))
        return false;
    if (a.subsurface.preset != b.subsurface.preset || !macro::equivalentAppearance(a.macro, b.macro) || !macro::equivalentTransmission(a.macro, b.macro) ||
        !macro::equivalentAnalyticSurface(a.macro, b.macro))
        return false;
    Rows x, y;
    rows(ma, a, palette, x);
    rows(mb, b, palette, y);
    if (!nemi_fdg_material_same(items(std::span(x.n)), items(std::span(y.n)), items(std::span(x.k)), items(std::span(y.k)))) return false;
    return !macro::heightReliefMaterialEnabled(a) || macro::equivalentHeightReliefProfile(a.macro, b.macro);
}

uint64_t text(uint64_t h, const std::string& from) {
    return nemi_fdg_material_text(h, {reinterpret_cast<uint8_t*>(const_cast<char*>(from.data())), int64_t(from.size())});
}

uint64_t number(const Model& model, const Material& m, bool palette) {
    uint64_t h = nemi_fdg_material_word(kFnv64Offset, m.shaderGraph ? 1 : 0);
    if (m.shaderGraph) {
        const auto& g = *m.shaderGraph;
        for (const std::string* t : {&g.domain, &g.vertexGlsl, &g.vertexMsl, &g.glsl, &g.msl}) h = text(h, *t);
        for (const uint64_t v : {uint64_t(g.minQuality), uint64_t(g.usesVirtualTexture), uint64_t(g.textures.size()), uint64_t(g.linearRadianceSlots)})
            h = nemi_fdg_material_word(h, v);
        for (const auto& t : g.textures) h = text(h, t);
        h = nemi_fdg_material_word(h, g.outputs.size());
        for (const auto& [name, value] : g.outputs) h = text(text(h, name), value);
    }
    Rows x;
    rows(model, m, palette, x);
    std::array<uint32_t, 89> bits;
    std::memcpy(bits.data(), x.n.data(), sizeof bits);
    return nemi_fdg_material_number(h, items(std::span(bits)), items(std::span(x.k)));
}

std::array<uint64_t, 8> pipeline(const Material& m) {
    return {m.shaderGraph != nullptr, uint64_t(m.alpha), m.transparent, m.doubleSided, m.castShadow, m.receiveShadow, m.normalTex >= 0,
            macro::fusedMacroMaterialEnabled(m)};
}
} // namespace

float gpuPackThinSss(float thinTransmission, float sssThickness) { return nemi_fdg_material_thin_and_deep(thinTransmission, sssThickness); }

bool equivalentGpuMaterial(const Model& ma, const Material& a, const Model& mb, const Material& b) { return same(ma, a, mb, b, false); }
uint64_t gpuMaterialStateHash(const Model& model, const Material& m) { return number(model, m, false); }

bool equivalentGpuPaletteState(const Model& aModel, const Material& a, const Model& bModel, const Material& b) { return same(aModel, a, bModel, b, true); }
uint64_t gpuPaletteStateHash(const Model& model, const Material& material) { return number(model, material, true); }

Material withoutGpuPaletteFactors(const Material& source) {
    Material normalized = source;
    normalized.baseColor = {1, 1, 1, 1};
    normalized.metallic = normalized.roughness = 0;
    return normalized;
}

bool equivalentGpuIcbPbrPipelineMaterial(const Material& a, const Material& b) {
    auto x = pipeline(a), y = pipeline(b);
    return nemi_fdg_material_same_pipeline(items(std::span(x)), items(std::span(y)));
}

uint64_t gpuIcbPbrPipelineHash(const Material& m) {
    auto x = pipeline(m);
    return nemi_fdg_material_pipeline_number(items(std::span(x)));
}

bool gpuIcbFragmentGraphEligible(const Material& m) {
    if (!m.shaderGraph || m.alpha != AlphaMode::Opaque || m.transparent) return false;
    const auto& g = *m.shaderGraph;
    return g.domain == "material" && g.textures.size() <= 4 && g.vertexGlsl.empty() && g.vertexMsl.empty() && !g.outputs.count("vertexOffset") &&
           !g.outputs.count("vertexNormal") && g.outputs.count("color") != 0;
}

bool equivalentGpuIcbGraphPipelineMaterial(const Material& a, const Material& b) {
    if (!gpuIcbFragmentGraphEligible(a) || !gpuIcbFragmentGraphEligible(b)) return false;
    auto x = pipeline(a), y = pipeline(b);
    return nemi_fdg_material_same_state(items(std::span(x)), items(std::span(y))) && sameGraph(*a.shaderGraph, *b.shaderGraph) &&
           a.shaderGraph->textures.size() == b.shaderGraph->textures.size();
}

uint64_t gpuIcbGraphPipelineHash(const Material& material) {
    uint64_t h = gpuIcbPbrPipelineHash(material);
    if (!gpuIcbFragmentGraphEligible(material)) return h;
    const auto& g = *material.shaderGraph;
    for (const std::string* t : {&g.domain, &g.glsl, &g.msl, &g.vertexGlsl, &g.vertexMsl}) h = text(h, *t);
    for (const uint64_t v : {uint64_t(g.minQuality), uint64_t(g.usesVirtualTexture), uint64_t(g.textures.size()), uint64_t(g.linearRadianceSlots)})
        h = nemi_fdg_material_word(h, v);
    for (const auto& [name, value] : g.outputs) h = text(text(h, name), value);
    return h;
}
} // namespace nemi::render
