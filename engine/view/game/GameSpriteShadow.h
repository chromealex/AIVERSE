// The block "sprite" of a type and its shadow (Rts2DView), pure part: no GPU, linked into nemi_tests. Read by engine/fledge/sprite_file.fdg.
//
// Data (docs/game-format.md, "type sprite" / "sprites"):
//   rules.json / game.json "sprites": {"shadow": "cast" | "blob" | "none", "lit": bool}
//       game-wide defaults (game.json wins over rules.json); default "blob", unlit (the old look).
//   type "sprite": {"shadow": "cast" | "blob" | "none" | true | false | {"mode", "size", "alpha"},
//                   "castHeight": h, "castDepth": d, "shadowOffset": [right, front], "lit": bool}
//       the object form without "mode" is a blob (old files); size/alpha always describe the blob
//       that stands in for a cast shadow on low tiers.
//
// Tiers (ShadowQuality): Off = blobs only; Low = buildings cast, units keep blobs; Medium/High =
// every "cast" sprite casts (units keep a faint contact blob under the feet).
//
// Blobs and ground-mode sprites are projected decals: cut from the ground surface triangles (the
// exact triangles of the terrain mesh / tile map under them), never flat quads hovering over slopes.
#pragma once
#include <cstdint>
#include <span>
#include "../../data/Json.h"

namespace nemi::game {

enum class SpriteShadowMode : int32_t { None, Blob, Cast };

struct SpriteDefaults {
    SpriteShadowMode shadow = SpriteShadowMode::Blob;
    bool lit = false;
};
// rules.json "sprites" and game.json "sprites" (game.json keys win). Unknown values keep the default.
SpriteDefaults parseSpriteDefaults(const Json& rulesSprites, const Json& gameSprites);

struct SpriteShadowSpec {
    SpriteShadowMode mode = SpriteShadowMode::None;
    float blobW = 0, blobH = 0, blobAlpha = 0.35f;   // world size of the blob (ellipse)
    float castHeight = 0;                            // world height of the caster quad
    float offsetRight = 0, offsetFront = 0;          // added to the sprite's own offset (caster foot)
    float castDepth = 0;                             // > 0: second caster this far behind (a box: buildings)
    int32_t lit = 0;
};

// What a file does not say: the picture, the type and the defaults of the game.
struct SpriteUsual {
    int32_t pictureW = 0, pictureH = 0;
    int32_t footprintW = 0, footprintH = 0;          // cells (structures)
    SpriteShadowMode shadow = SpriteShadowMode::Blob;
    int32_t lit = 0, structure = 0, air = 0, deforms = 0;
};
// `width`/`height`: drawn sprite size; `ground`: "mode": "ground".
SpriteShadowSpec parseSpriteShadow(const Json& sprite, const SpriteUsual& usual, bool ground, float width, float height);

struct SpriteForm {
    enum Mode : int32_t { Billboard, Upright, Ground };
    int32_t frameW = 32, frameH = 32, facings = 1;
    Mode mode = Billboard;
    float anchorX = 0.5f, anchorY = 1.0f;   // pivot in the frame (0..1 from the top-left)
    float width = 1, height = 1;            // world size (cells)
    float offsetRight = 0, offsetFront = 0; // anchor point relative to the object centre (screen right / towards the camera)
    float depthBias = 0;                    // pull towards the camera so terrain does not cut the sprite
    float lift = 0;                         // air units: drawn above the ground, shadow stays
    float corpseTime = 4;                   // seconds the last die frame stays (then fades)
    int32_t mirror = 0, team = 1;
    int32_t rotate = 0;                     // ground mode: the quad turns with the object (image top = its facing)
    int32_t structure = 0;
};
struct SpriteClip { int32_t start = 0, count = 1; float fps = 8; int32_t loop = 1, defined = 0; };
constexpr size_t kSpriteClips = 6;          // the actions of Game2DView.h
SpriteForm parseSpriteForm(const Json& sprite, const SpriteUsual& usual, std::span<SpriteClip, kSpriteClips> clips);

} // namespace nemi::game
