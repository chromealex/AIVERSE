#include "Senses.h"
#include "Call.h"
#include "engine/core/Fixed.h"

namespace nemi::fledge {
using detail::Items;
using detail::items;
using detail::pick;
using detail::SmallMemory;
using detail::value;

#define CALL(name) pick<S>(nemi_fdg_senses_##name, nemi_fdg_senses_##name##_float)
#define WORDS(w) items(w), Items{const_cast<int64_t*>((w).data()), (w).size(), sizeof(int64_t)}

int64_t senseScaled(int64_t v, int64_t milli) {
    return nemi_fdg_senses_scaled(v, milli);
}
int64_t senseFaded(int64_t lifetime, int64_t laid, int64_t strength, int64_t tick) {
    return nemi_fdg_senses_faded(lifetime, laid, strength, tick);
}
int32_t senseLevel(int64_t meter, int64_t suspicious, int64_t searching, int64_t alert) {
    return nemi_fdg_senses_level(meter, suspicious, searching, alert);
}
int64_t senseDisguised(SenseWords w, int64_t disguise, int64_t team, int64_t zone) {
    return nemi_fdg_senses_disguised(items(w), disguise, team, zone);
}

template <class S> std::string sensesWrong(SenseWords w) {
    const SmallMemory memory;
    return detail::text(CALL(wrong)(WORDS(w)));
}
template <class S> bool soundSenseRules(SenseWords w) {
    return CALL(sound_rules)(WORDS(w));
}
template <class S> bool soundSenseState(SenseWords w) {
    return CALL(sound_state)(WORDS(w));
}
template <class S> int32_t senseSight(SenseWords w, int32_t watcher, int32_t target, std::span<int64_t, 2> strengths, S& far) {
    const SmallMemory memory;
    return CALL(seen)(WORDS(w), watcher, target, items(strengths), items(std::span(&far, 1)));
}
template <class S> int64_t senseLoud(std::span<const S, 4> noise, int64_t loudness, S x, S y, S z) {
    return CALL(loud)(items(noise), loudness, value(x), value(y), value(z));
}
template <class S> std::vector<int64_t> sensePlan(SenseWords w, int32_t place, std::span<const int32_t> goals, int64_t most) {
    const detail::ThreadMemory memory;
    return detail::copiedAs<int64_t>(CALL(plan)(WORDS(w), place, items(goals), most));
}
template <class S> void senseStep(SenseWords w, const SenseQuestions& ask, std::vector<int64_t>& out) {
    const detail::ThreadMemory memory;
    const auto told = CALL(step)(WORDS(w), {ask.sees, ask.owner}, {ask.comesThrough, ask.owner});
    out.assign(told.ptr, told.ptr + told.len);
}

#define BOTH(S) \
    template std::string sensesWrong<S>(SenseWords); \
    template bool soundSenseRules<S>(SenseWords); \
    template bool soundSenseState<S>(SenseWords); \
    template int32_t senseSight(SenseWords, int32_t, int32_t, std::span<int64_t, 2>, S&); \
    template int64_t senseLoud(std::span<const S, 4>, int64_t, S, S, S); \
    template std::vector<int64_t> sensePlan<S>(SenseWords, int32_t, std::span<const int32_t>, int64_t); \
    template void senseStep<S>(SenseWords, const SenseQuestions&, std::vector<int64_t>&);
BOTH(Fixed)
BOTH(FloatReal)

} // namespace nemi::fledge
