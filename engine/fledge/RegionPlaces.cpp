#include "engine/fledge/RegionPlaces.h"
#include "engine/core/Fixed.h"
#include "engine/fledge/Call.h"

namespace nemi::fledge {
using namespace detail;

#define CALL(name) pick<S>(nemi_fdg_##name, nemi_fdg_##name##_float)

bool soundArea(const LandArea& a) { return nemi_fdg_area_sound(a.x, a.z, a.halfX, a.halfZ); }
int32_t nearestObserver(std::span<const int64_t, 4> box, std::span<const int32_t> observers, int64_t cell, std::span<int32_t, 2> at) {
    return nemi_fdg_area_nearest(items(box), items(observers), cell, items(at));
}
template <class S> void groundOffset(std::span<const S, 9> frame, std::span<const S, 3> up, S radius, std::span<S, 2> out) {
    CALL(area_offset)(items(frame), items(up), value(radius), items(out));
}
template <class S> bool insideArea(S x, S z, const LandArea& a) { return CALL(area_inside)(value(x), value(z), a.x, a.z, a.halfX, a.halfZ); }
template <class S> bool groundWay(std::span<const S, 9> frame, S radius, S x, S z, std::span<S, 3> out) {
    return CALL(area_way)(items(frame), value(radius), value(x), value(z), items(out));
}
template <class S> int32_t waterDrift(std::span<const S, 3> up, std::span<const S, 3> flow, std::span<const int32_t> cells, std::span<const S> ways, int64_t& speed) {
    return CALL(water_drift)(items(up), items(flow), items(cells), items(ways), items(std::span(&speed, 1)));
}

#define BOTH(S) \
    template void groundOffset(std::span<const S, 9>, std::span<const S, 3>, S, std::span<S, 2>); \
    template bool insideArea(S, S, const LandArea&); \
    template bool groundWay(std::span<const S, 9>, S, S, S, std::span<S, 3>); \
    template int32_t waterDrift(std::span<const S, 3>, std::span<const S, 3>, std::span<const int32_t>, std::span<const S>, int64_t&);
BOTH(Fixed)
BOTH(FloatReal)

} // namespace nemi::fledge
