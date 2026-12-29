#pragma once
// Doubles that do again what somebody did, and signs whose meaning is learned (nemilib/mechanics/portals-rewind/Chronos.h, nemilib/systems/Glyph.h).
// In Fledge: chronos.fdg, sign_glyphs.fdg.
#include <array>
#include <cstdint>
#include <span>

namespace nemi::fledge {

// Who did it, player, ticks in a second, first tick, place of the oldest frame, how many, the double, its first tick, how many it did.
using ClipWords = std::array<int64_t, 9>;
struct ClipFrames {
    const void* first; // 48 bytes each
    size_t many;
};
template <class S> bool soundFrames(ClipFrames frames);
bool clipShaped(const ClipWords& c);
bool clipRecords(const ClipWords& c, uint32_t tick);
int32_t clipPlace(ClipWords& c);
bool clipStarts(ClipWords& c, uint64_t actor, uint32_t tick);
int32_t clipNext(const ClipWords& c, uint32_t tick);
uint64_t clipAims(const ClipWords& c, uint64_t to);
struct ClipAsk {
    uint64_t source;
    uint32_t player, rate, tick, limit;
};
int64_t clipDoubles(const ClipWords& c, const ClipAsk& ask); // the tick when it begins, or -1
bool clipOver(const ClipWords& c, uint32_t rate, uint32_t tick);

// Two numbers for each of 32 signs, and what the signs mean.
using GlyphPages = std::span<uint32_t, 64>;
using GlyphWords = std::span<const uint32_t, 32>;
struct GlyphSaying {
    int32_t verbSign, objectSign;
    uint32_t verb, object;
};
bool soundGlyphs(std::span<const uint32_t, 64> book, GlyphWords words, bool heard);
bool observeSign(GlyphPages book, GlyphWords words, int32_t sign, uint32_t context);
uint32_t signMeaning(std::span<const uint32_t, 64> book, int32_t sign);
void learnSign(GlyphPages book, int32_t sign, uint32_t what);
bool glyphsSay(GlyphWords words, const GlyphSaying& s);
bool readsGlyphs(std::span<const uint32_t, 64> book, const GlyphSaying& s);
bool soundSavedGlyphs(std::span<const uint32_t, 64> book, bool heard);

} // namespace nemi::fledge
