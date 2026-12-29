// Pairs of magnets: magnets.fdg.
#include "engine/fledge/Call.h"
#include "engine/mechanics/Polaris.h"
#include <array>

namespace nemi::lib::mechanics::polaris {

using namespace fledge::detail;

#define CALL(name) pick<S>(nemi_fdg_##name, nemi_fdg_##name##_float)

template <class S> bool valid(const BasicMagnet<S>& m) {
    const std::array n{m.susceptibility, m.radiusM, m.maxForceN};
    return CALL(magnet_sound)(items(std::span(n)), int32_t(m.pole));
}

namespace detail {
template <class S> Pair<S> prepare(const BasicMagnet<S>& a, const BasicMagnet<S>& b, BasicVec3<S> delta) {
    static_assert(sizeof(Pair<S>) == 7 * sizeof(S));
    const std::array n{a.susceptibility, a.radiusM, a.maxForceN, b.susceptibility, b.radiusM, b.maxForceN, delta.x, delta.y, delta.z};
    const SmallMemory memory;
    Pair<S> out;
    CALL(magnet_pair)(items(std::span(n)), int32_t(a.pole), int32_t(b.pole), items(std::span(&out.delta.x, 7)));
    return out;
}
} // namespace detail

template <class S> BasicVec3<S> force(const BasicMagnet<S>& a, const BasicMagnet<S>& b, BasicVec3<S> delta) {
    const auto p = detail::prepare(a, b, delta);
    BasicVec3<S> out{};
    if (p.signedLimit == S{}) return out;
    const SmallMemory memory;
    CALL(magnet_force)(items(std::span(&p.delta.x, 7)), items(std::span(&out.x, 3)));
    return out;
}

#define BOTH(S) \
    template bool valid(const BasicMagnet<S>&); \
    template detail::Pair<S> detail::prepare(const BasicMagnet<S>&, const BasicMagnet<S>&, BasicVec3<S>); \
    template BasicVec3<S> force(const BasicMagnet<S>&, const BasicMagnet<S>&, BasicVec3<S>);
BOTH(Fixed)
BOTH(FloatReal)

} // namespace nemi::lib::mechanics::polaris
