#include "engine/mechanics/fledge/Doubles.h"
#include "engine/core/Fixed.h"
#include "engine/fledge/Call.h"

namespace nemi::fledge {
using namespace detail;
#define ROW(x) items(std::span(x))

template <class S> bool soundFrames(ClipFrames frames) {
    const auto rows = [&](size_t size) { return Items{const_cast<void*>(frames.first), frames.many * 6, size}; };
    return pick<S>(nemi_fdg_chronos_sound_frames, nemi_fdg_chronos_sound_frames_float)(rows(8), rows(sizeof(S)));
}
template bool soundFrames<Fixed>(ClipFrames);
template bool soundFrames<FloatReal>(ClipFrames);
bool clipShaped(const ClipWords& c) { return nemi_fdg_chronos_shaped(ROW(c)); }
bool clipRecords(const ClipWords& c, uint32_t tick) { return nemi_fdg_chronos_records(ROW(c), tick); }
int32_t clipPlace(ClipWords& c) { return nemi_fdg_chronos_place(ROW(c)); }
bool clipStarts(ClipWords& c, uint64_t actor, uint32_t tick) { return nemi_fdg_chronos_starts(ROW(c), int64_t(actor), tick); }
int32_t clipNext(const ClipWords& c, uint32_t tick) { return nemi_fdg_chronos_next(ROW(c), tick); }
uint64_t clipAims(const ClipWords& c, uint64_t to) { return uint64_t(nemi_fdg_chronos_aims(ROW(c), int64_t(to))); }
int64_t clipDoubles(const ClipWords& c, const ClipAsk& ask) { return nemi_fdg_chronos_doubles(ROW(c), int64_t(ask.source), ask.player, ask.rate, ask.tick, ask.limit); }
bool clipOver(const ClipWords& c, uint32_t rate, uint32_t tick) { return nemi_fdg_chronos_over(ROW(c), rate, tick); }

bool soundGlyphs(std::span<const uint32_t, 64> book, GlyphWords words, bool heard) { return nemi_fdg_glyphs_sound(view(book), view(words), heard); }
bool observeSign(GlyphPages book, GlyphWords words, int32_t sign, uint32_t context) { return nemi_fdg_glyphs_observe(view(book), view(words), sign, int32_t(context)); }
uint32_t signMeaning(std::span<const uint32_t, 64> book, int32_t sign) { return uint32_t(nemi_fdg_glyphs_meaning(view(book), sign)); }
void learnSign(GlyphPages book, int32_t sign, uint32_t what) { nemi_fdg_glyphs_learn(view(book), sign, int32_t(what)); }
bool glyphsSay(GlyphWords words, const GlyphSaying& s) { return nemi_fdg_glyphs_says(view(words), s.verbSign, s.objectSign, int32_t(s.verb), int32_t(s.object)); }
bool readsGlyphs(std::span<const uint32_t, 64> book, const GlyphSaying& s) { return nemi_fdg_glyphs_reads(view(book), s.verbSign, s.objectSign, int32_t(s.verb), int32_t(s.object)); }
bool soundSavedGlyphs(std::span<const uint32_t, 64> book, bool heard) { return nemi_fdg_glyphs_sound_saved(view(book), heard); }

} // namespace nemi::fledge
