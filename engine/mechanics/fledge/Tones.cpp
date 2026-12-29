// The C++ side of resonance.fdg and umbra.fdg, for Fixed and for FloatReal.
#include "engine/fledge/Call.h"
#include "engine/mechanics/Resonance.h"
#include "engine/mechanics/UmbraSupport.h"
#include <array>
#include <bit>

using namespace nemi::fledge::detail;

#define CALL(name) pick<S>(nemi_fdg_##name, nemi_fdg_##name##_float)

namespace nemi::lib::mechanics::resonance {
namespace {
template <class S> std::array<S, 7> row(const BasicDrive<S>& d, const BasicResonator<S>& b, S prior) {
    return {d.frequencyHz, d.intensity, b.naturalHz, b.halfWidthHz, b.damping, b.threshold, prior};
}
} // namespace

template <class S> bool valid(BasicDrive<S> drive, BasicResonator<S> body, S prior) {
    auto v = row(drive, body, prior);
    return CALL(tone_sound)(items(std::span(v)));
}
template <class S> BasicResponse<S> advance(BasicDrive<S> drive, BasicResonator<S> body, S prior) {
    auto v = row(drive, body, prior);
    const bool crossed = CALL(tone_swung)(items(std::span(v)));
    return {v[6], crossed};
}
template <class S> bool valid(const BasicLink<S>& l) { return CALL(tone_joint)(value(l.incoming), value(l.retention), value(l.integrity), l.children); }
template <class S> S transmit(const BasicLink<S>& l) {
    return std::bit_cast<S>(CALL(tone_handed)(value(l.incoming), value(l.retention), value(l.integrity), l.children));
}

#define BOTH(S)                                                                                                                                                                    \
    template bool valid(BasicDrive<S>, BasicResonator<S>, S);                                                                                                                      \
    template BasicResponse<S> advance(BasicDrive<S>, BasicResonator<S>, S);                                                                                                        \
    template bool valid(const BasicLink<S>&);                                                                                                                                      \
    template S transmit(const BasicLink<S>&);
BOTH(Fixed)
BOTH(FloatReal)
#undef BOTH
} // namespace nemi::lib::mechanics::resonance

namespace nemi::lib::mechanics::umbra {
namespace {
// The numbers of a struct that holds nothing else.
template <class S, class T> auto numbers(const T& t) {
    static_assert(sizeof(T) % sizeof(S) == 0);
    return items(std::span(reinterpret_cast<S*>(const_cast<T*>(&t)), sizeof(T) / sizeof(S)));
}
static_assert(sizeof(BasicProjection<Fixed>) == 13 * sizeof(Fixed) && sizeof(BasicContour<Fixed>) == 6 * sizeof(Fixed) && sizeof(BasicSupport<Fixed>) == 15 * sizeof(Fixed));
} // namespace

template <class S> bool valid(const BasicProjection<S>& p) { return CALL(umbra_sound)(numbers<S>(p)); }
template <class S> std::optional<BasicContour<S>> checkedContour(const BasicContour<S>& c) {
    if (!CALL(umbra_contour)(numbers<S>(c))) return {};
    return c;
}
template <class S> std::optional<BasicContour<S>> project(const BasicProjection<S>& p) {
    BasicContour<S> out{};
    if (!CALL(umbra_shadow)(numbers<S>(p), numbers<S>(out))) return {};
    return out;
}
template <class S> bool valid(const BasicSupport<S>& s) { return CALL(umbra_support)(numbers<S>(s)); }
template <class S> std::optional<BasicVec2<S>> carry(const BasicSupport<S>& s) {
    BasicVec2<S> out{};
    if (!CALL(umbra_carried)(numbers<S>(s), numbers<S>(out))) return {};
    return out;
}

#define BOTH(S)                                                                                                                                                                    \
    template bool valid(const BasicProjection<S>&);                                                                                                                                \
    template std::optional<BasicContour<S>> checkedContour(const BasicContour<S>&);                                                                                                \
    template std::optional<BasicContour<S>> project(const BasicProjection<S>&);                                                                                                    \
    template bool valid(const BasicSupport<S>&);                                                                                                                                   \
    template std::optional<BasicVec2<S>> carry(const BasicSupport<S>&);
BOTH(Fixed)
BOTH(FloatReal)
#undef BOTH
} // namespace nemi::lib::mechanics::umbra
