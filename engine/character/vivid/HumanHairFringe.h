#pragma once
// VIVID hair-card fringes: soft, stable edges for alpha-tested hair, brow, beard and lash cards.
//
// Alpha-tested cards are stable (depth-written, no per-frame sorting) but end in a hard staircase; sorted
// blending of whole grooms is soft but flickers with draw order. A fringe is the established middle way
// (two-pass hair cards): every card primitive gets a twin that shares its vertex and index span (no new
// geometry, morph deltas aliased) and draws, blended and depth-tested after the opaque pass, ONLY the
// coverage below the card's cutoff, faded to 0 at the strand edge (Material::coverageFringe; the model
// shader discards everything the alpha-tested draw already owns). Deterministic: no dither, no history.
//
// Package step (shared CPU model, before prepareModelUpload): addHumanHairFringes.
// Per-look step (after applyHumanAppearance on the per-human material copy): syncHumanHairFringes.
// Presentation only: no ECS state, no gameplay data.
#include "engine/render/Model.h"
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <string>
#include <string_view>
#include <vector>

namespace aiverse::vivid {

inline constexpr const char* kHumanHairFringeSuffix = "#vivid-fringe";

inline bool isHumanHairFringe(const render::Material& m) {
    const std::string_view n(m.name), s(kHumanHairFringeSuffix);
    return n.size() > s.size() && n.substr(n.size() - s.size()) == s;
}

// Adds one fringe twin per primitive whose material `isCard` accepts. Returns the number of twins.
// Idempotent: materials that already have a fringe twin are not doubled.
inline int addHumanHairFringes(render::Model& m, const std::function<bool(const render::Material&)>& isCard) {
    std::vector<int> fringeOf(m.materials.size(), -1);
    for (std::size_t i = 0; i < m.materials.size(); ++i)
        if (isHumanHairFringe(m.materials[i])) return 0;
    int added = 0;
    for (std::size_t mi = 0; mi < m.meshes.size(); ++mi) {
        auto& mesh = m.meshes[mi];
        const std::size_t count = mesh.primitives.size();
        for (std::size_t pi = 0; pi < count; ++pi) {
            const auto source = mesh.primitives[pi];
            if (source.material < 0 || std::size_t(source.material) >= fringeOf.size() || source.indexCount == 0) continue;
            if (source.morphAliasMesh >= 0) continue;   // generated LODs keep their own path
            if (!isCard(m.materials[std::size_t(source.material)])) continue;
            int& fm = fringeOf[std::size_t(source.material)];
            if (fm < 0) {
                render::Material f = m.materials[std::size_t(source.material)];
                f.name += kHumanHairFringeSuffix;
                f.alpha = render::AlphaMode::Blend;
                f.coverageFringe = false;   // armed by syncHumanHairFringes once the look is known
                f.transparent = true;
                f.castShadow = false;
                f.baseColor.w = 0;
                m.materials.push_back(std::move(f));
                fm = int(m.materials.size()) - 1;
            }
            render::Primitive twin = source;
            twin.material = fm;
            twin.variantMaterial.clear();
            twin.shadowBatched = false;
            if (source.morphTargets > 0) {   // same vertex span: borrow the source's morph texels
                twin.morphDeltas.clear();
                twin.morphAliasMesh = int(mi);
                twin.morphAliasPrimitive = int(pi);
            }
            mesh.primitives.push_back(std::move(twin));
            ++added;
        }
    }
    return added;
}

// Re-derives every fringe material from its (already looked) source: same shading, graph, textures and
// colour, blended, coverage below the source's alpha cutoff only. A source that is not alpha-tested has
// no edge to soften: its fringe stays invisible.
enum class HairCardLayout { Authored, FittedQuarterAtlas };
inline int syncHumanHairFringes(std::vector<render::Material>& materials,
                                HairCardLayout layout = HairCardLayout::Authored) {
    int armed = 0;
    const std::size_t suffix = std::string(kHumanHairFringeSuffix).size();
    for (auto& f : materials) {
        if (!isHumanHairFringe(f)) continue;
        const std::string sourceName = f.name.substr(0, f.name.size() - suffix);
        const auto it = std::find_if(materials.begin(), materials.end(), [&](const render::Material& s) { return s.name == sourceName; });
        if (it == materials.end()) { f.baseColor.w = 0; f.coverageFringe = false; continue; }
        // The four-tile VIVID atlas has a known U span per strand strip.
        // Set the +6 profile only for an armed pair, so subpixel coverage
        // discarded by the mask can always be recovered by its blended twin.
        if (it->shading == render::ShadingModel::Hair && it->name == "Hair") {
            auto& profile = it->humanProfile.x;
            if (profile >= 6.f && profile <= 7.f) profile -= 6.f;
            if (layout == HairCardLayout::FittedQuarterAtlas && profile >= 0.f && profile <= 1.f &&
                it->alpha == render::AlphaMode::Mask && it->alphaCutoff > 0.f && it->baseColor.w > 0.f)
                profile += 6.f;
        }
        render::Material next = *it;
        next.name = f.name;
        next.transparent = true;
        next.castShadow = false;
        if (it->alpha == render::AlphaMode::Mask && it->alphaCutoff > 0.0f && it->baseColor.w > 0.0f) {
            next.alpha = render::AlphaMode::Blend;
            next.coverageFringe = true;
            ++armed;
        } else {
            next.alpha = render::AlphaMode::Blend;
            next.coverageFringe = false;
            next.baseColor.w = 0;
        }
        f = std::move(next);
    }
    return armed;
}

// Texture facts of card materials that decide their VIVID look (data, not names):
//  - opaque: the colour texture has no coverage (baked opaque atlas or a 1x1 white lash image);
//  - attributeAtlas: red replicates alpha (coverage) - the MetaHuman card attribute layout, whose green
//    channel carries the card depth and blue the strand seed.
struct HumanCardTexture { bool known = false, opaque = false, attributeAtlas = false; };
inline HumanCardTexture inspectHumanCardTexture(const render::Model& m, const render::Material& mat) {
    HumanCardTexture r;
    if (mat.baseTex < 0 || std::size_t(mat.baseTex) >= m.images.size()) return r;
    const auto& im = m.images[std::size_t(mat.baseTex)];
    const std::vector<std::uint8_t>* px = !im.rgba.empty() ? &im.rgba : im.sharedRgba.get();
    if (!px || px->size() < 4) return r;
    r.known = true;
    std::size_t n = 0, transparent = 0, redIsAlpha = 0;
    const std::size_t step = px->size() / 4 > 4096 ? 61 : 1;
    for (std::size_t i = 0; i + 3 < px->size(); i += 4 * step) {
        ++n;
        if ((*px)[i + 3] < 200) ++transparent;
        if (std::abs(int((*px)[i]) - int((*px)[i + 3])) <= 2) ++redIsAlpha;
    }
    r.opaque = transparent * 100 < n;
    r.attributeAtlas = !r.opaque && redIsAlpha * 100 >= n * 98;
    return r;
}

} // namespace aiverse::vivid
