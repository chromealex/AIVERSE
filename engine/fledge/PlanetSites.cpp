#include "engine/fledge/PlanetSites.h"
#include "engine/fledge/Call.h"
#include "engine/core/Fixed.h"
#include <bit>

namespace nemi::fledge {
using namespace detail;

#define CALL(name) pick<S>(nemi_fdg_##name, nemi_fdg_##name##_float)

template <class S> int32_t holdOnGround(std::span<const S, 3> pull, std::span<const S, 3> outward, S clearance, std::span<const S, 3> rules, std::span<S, 7> out) {
    return CALL(site_hold)(items(pull), items(outward), value(clearance), items(rules), items(out));
}
template <class S> bool sectionColumn(std::span<const S, 6> frame, S radius, const GroundSection& s, int64_t x, std::span<S, 3> out) {
    return CALL(site_column)(items(frame), value(radius), s.wide, s.cell, x, items(out));
}
template <class S> bool sectionFits(std::span<const S, 6> frame, S radius, const GroundSection& s, std::span<S, 3> across) {
    return CALL(site_fits)(items(frame), value(radius), s.wide, s.cell, s.deep, items(across));
}
template <class S> void sectionCorners(std::span<const S, 9> frame, S radius, const GroundSection& s, int64_t x, std::span<S, 12> out) {
    CALL(site_corners)(items(frame), value(radius), s.wide, s.cell, s.deep, x, items(out));
}
template <class S> S sectionTop(int64_t clearance, int64_t below, int64_t cell, int64_t mass, int64_t capacity) {
    return std::bit_cast<S>(CALL(site_top)(clearance, below, cell, mass, capacity));
}
template <class S> bool faceOutward(std::span<S, 12> corners, std::span<const S, 3> outward, std::span<S, 3> normal) {
    return CALL(site_face)(items(corners), items(outward), items(normal));
}
template <class S> int32_t weatherSource(std::span<const S, 3> place, std::span<const S, 3> middle, S radius, std::span<const int64_t> ids, std::span<const S> sources) {
    return CALL(site_source)(items(place), items(middle), value(radius), items(ids), items(sources));
}
template <class S> uint32_t crownShade(int64_t radius, S far, bool tree, bool above) { return uint32_t(CALL(site_shade)(radius, value(far), tree, above)); }
template <class S> bool seedLands(std::span<const S, 9> frame, S radius, int64_t east, int64_t south, std::span<S, 3> out) {
    return CALL(site_lands)(items(frame), value(radius), east, south, items(out));
}
bool woodSpent(uint64_t first, uint64_t left, uint32_t share) { return nemi_fdg_site_spent(int64_t(first), int64_t(left), share); }
template <class S> void treeLeans(std::span<const S, 3> pull, std::span<const S, 9> frame, std::span<int64_t, 2> out) { CALL(site_leans)(items(pull), items(frame), items(out)); }
template <class S> bool trunkFrame(std::span<const S, 3> up, std::span<const S, 3> heading, std::span<S, 9> out) { return CALL(site_trunk)(items(up), items(heading), items(out)); }

#define BOTH(S) \
    template int32_t holdOnGround(std::span<const S, 3>, std::span<const S, 3>, S, std::span<const S, 3>, std::span<S, 7>); \
    template bool sectionColumn(std::span<const S, 6>, S, const GroundSection&, int64_t, std::span<S, 3>); \
    template bool sectionFits(std::span<const S, 6>, S, const GroundSection&, std::span<S, 3>); \
    template void sectionCorners(std::span<const S, 9>, S, const GroundSection&, int64_t, std::span<S, 12>); \
    template S sectionTop<S>(int64_t, int64_t, int64_t, int64_t, int64_t); \
    template bool faceOutward(std::span<S, 12>, std::span<const S, 3>, std::span<S, 3>); \
    template int32_t weatherSource(std::span<const S, 3>, std::span<const S, 3>, S, std::span<const int64_t>, std::span<const S>); \
    template uint32_t crownShade(int64_t, S, bool, bool); \
    template bool seedLands(std::span<const S, 9>, S, int64_t, int64_t, std::span<S, 3>); \
    template void treeLeans(std::span<const S, 3>, std::span<const S, 9>, std::span<int64_t, 2>); \
    template bool trunkFrame(std::span<const S, 3>, std::span<const S, 3>, std::span<S, 9>);
BOTH(Fixed)
BOTH(FloatReal)

} // namespace nemi::fledge
