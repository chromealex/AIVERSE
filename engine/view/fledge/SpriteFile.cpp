// Calls of sprite_file.fdg: the block "sprite" of a type. No GPU and no view: nemi_tests use it too.
#include "engine/view/game/GameSpriteShadow.h"
#include "DocumentRows.h"

#include <bit>
#include <cstddef>

namespace nemi::game {
using namespace fledge::detail;

static_assert(sizeof(SpriteShadowSpec) == sizeof(::SpriteShade) && offsetof(SpriteShadowSpec, castHeight) == offsetof(::SpriteShade, height) &&
              offsetof(SpriteShadowSpec, castDepth) == offsetof(::SpriteShade, deep) && offsetof(SpriteShadowSpec, lit) == offsetof(::SpriteShade, is_lit));
static_assert(sizeof(SpriteForm) == sizeof(::SpriteForm) && offsetof(SpriteForm, anchorX) == offsetof(::SpriteForm, anchor_x) &&
              offsetof(SpriteForm, depthBias) == offsetof(::SpriteForm, nearer) && offsetof(SpriteForm, structure) == offsetof(::SpriteForm, is_structure));
static_assert(sizeof(SpriteClip) == sizeof(::SpriteClip) && offsetof(SpriteClip, fps) == offsetof(::SpriteClip, fps));
static_assert(sizeof(SpriteUsual) == sizeof(::SpriteUsual) && offsetof(SpriteUsual, deforms) == offsetof(::SpriteUsual, is_soft));

constexpr bool kSteps = std::is_same_v<Real, Fixed>;

SpriteDefaults parseSpriteDefaults(const Json& rulesSprites, const Json& gameSprites) {
    const SpriteDefaults first;
    int now = int(first.shadow) | (first.lit ? 4 : 0);
    for (const Json* block : {&rulesSprites, &gameSprites}) {
        const DocumentRows doc(*block);
        const ThreadMemory memory;
        now = nemi_fdg_sprites_usual(doc.texts(), doc.spots(), now);
    }
    return {SpriteShadowMode(now & 3), (now & 4) != 0};
}

SpriteShadowSpec parseSpriteShadow(const Json& sprite, const SpriteUsual& usual, bool ground, float width, float height) {
    const DocumentRows doc(sprite);
    const ThreadMemory memory;
    return std::bit_cast<SpriteShadowSpec>(nemi_fdg_sprite_shade(doc.texts(), doc.spots(), kSteps, value(usual), ground, width, height));
}

SpriteForm parseSpriteForm(const Json& sprite, const SpriteUsual& usual, std::span<SpriteClip, kSpriteClips> clips) {
    const DocumentRows doc(sprite);
    const ThreadMemory memory;
    return std::bit_cast<SpriteForm>(nemi_fdg_sprite_form(doc.texts(), doc.spots(), kSteps, value(usual), items(clips)));
}

} // namespace nemi::game
