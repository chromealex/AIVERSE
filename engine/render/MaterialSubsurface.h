// Material -> effective subsurface block (Subsurface.h) and its GPU bindings.
// The renderer, RT tables, batching keys and tools all resolve a material through these functions, so there
// is one answer to "does this surface scatter, and how".
#pragma once
#include "Model.h"
#include "Subsurface.h"

namespace aiverse::render {

// Shader Graph outputs that feed the block (ModelShaders.h SUBSURFACE permutation).
inline bool graphWritesSubsurface(const Material& m) {
    if (!m.shaderGraph) return false;
    const auto& o = m.shaderGraph->outputs;
    return o.count("subsurfaceColor") || o.count("thickness") || o.count("transmission");
}

// The block the renderer uses:
//   * an explicit block (mode != None) as authored;
//   * otherwise the pre-block fields of PBR materials (thinTransmission, sss*) through legacySubsurface();
//   * otherwise the pre-block skin scattering amount of Skin materials (humanProfile.x) through the skin preset;
//   * a graph writing subsurface outputs without a block gets a thin sheet whose fraction the graph sets.
// Unlit materials never scatter.
inline Subsurface effectiveSubsurface(const Material& m) {
    if (m.shading == ShadingModel::Unlit) return {};
    if (m.subsurface.mode != SubsurfaceMode::None) return m.subsurface;
    Subsurface s;
    if (m.shading == ShadingModel::Pbr)
        s = legacySubsurface(m.thinTransmission, m.sssStrength, m.sssColor, m.sssScale, m.sssThickness);
    else if (m.shading == ShadingModel::Skin && std::isfinite(m.humanProfile.x) && m.humanProfile.x > 0)
    {
        static const Subsurface skin = subsurfacePreset("skin");
        s = scaledSubsurface(skin, std::clamp(m.humanProfile.x, 0.0f, 1.0f));
    }
    if (s.mode == SubsurfaceMode::None && graphWritesSubsurface(m)) {
        s = Subsurface{};
        s.mode = SubsurfaceMode::Thin;
    }
    return s;
}

// True when the material needs the SUBSURFACE shader permutation; false keeps the former shader source.
inline bool subsurfaceShaderActive(const Material& m) {
    const Subsurface s = effectiveSubsurface(m);
    return s.mode != SubsurfaceMode::None && (subsurfaceActive(s) || graphWritesSubsurface(m));
}

// Where the thickness texture is read: 0 none (constant thickness), 1 the occlusion slot (tex4), 2 the
// metallic-roughness slot (tex2). A thickness image different from both is bound in the occlusion slot only
// when the material has no occlusion texture (ambient occlusion is then 1); otherwise it is ignored.
inline int subsurfaceThicknessSource(const Material& m, const Subsurface& s) {
    if (s.thicknessTex < 0) return 0;
    if (s.thicknessTex == m.occlusionTex) return 1;
    if (s.thicknessTex == m.mrTex) return 2;
    return m.occlusionTex < 0 ? 1 : 0;
}
// True when the thickness image takes the free occlusion slot (bind it at tex4, force occlusion strength 0).
inline bool subsurfaceThicknessInOcclusionSlot(const Material& m, const Subsurface& s) {
    return s.thicknessTex >= 0 && m.occlusionTex < 0 && s.thicknessTex != m.mrTex;
}
inline gfx::TextureHandle resolvedSubsurfaceThicknessTexture(const Model& model, const Material& m,
                                                             gfx::TextureHandle fallback = {}) noexcept {
    const auto* image = resolveMaterialImageIndex(model, m.subsurface.thicknessTex);
    return image && image->tex.valid() ? image->tex : fallback;
}

} // namespace aiverse::render
