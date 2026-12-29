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
#include <functional>
#include <string>
#include <vector>

namespace nemi::vivid {

inline constexpr const char* kHumanHairFringeSuffix = "#vivid-fringe";

bool isHumanHairFringe(const render::Material& m);

// Adds one fringe twin per primitive whose material `isCard` accepts. Returns the number of twins.
// Idempotent: a model that already has fringe materials gets none.
int addHumanHairFringes(render::Model& m, const std::function<bool(const render::Material&)>& isCard);

// Re-derives every fringe material from its (already looked) source: same shading, graph, textures and
// colour, blended, coverage below the source's alpha cutoff only. A source that is not alpha-tested has
// no edge to soften: its fringe stays invisible. Which card shows what is Fledge: engine/fledge/people_show.fdg.
enum class HairCardLayout { Authored, FittedQuarterAtlas };
int syncHumanHairFringes(std::vector<render::Material>& materials, HairCardLayout layout = HairCardLayout::Authored);

// Texture facts of card materials that decide their VIVID look (data, not names):
//  - opaque: the colour texture has no coverage (baked opaque atlas or a 1x1 white lash image);
//  - attributeAtlas: red replicates alpha (coverage) - the MetaHuman card attribute layout, whose green
//    channel carries the card depth and blue the strand seed.
struct HumanCardTexture { bool known = false, opaque = false, attributeAtlas = false; };
HumanCardTexture inspectHumanCardTexture(const render::Model& m, const render::Material& mat);

} // namespace nemi::vivid
