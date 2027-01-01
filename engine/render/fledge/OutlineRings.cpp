#include "OutlineRings.h"
#include "engine/fledge/Call.h"
#include <bit>

namespace nemi::fledge {
static_assert(sizeof(OutlineVertex) == sizeof(Rimmed) && sizeof(OutlineRing) == sizeof(ThickRing) && sizeof(OutlineRingOut) == sizeof(RingSpot));

OutlineRingOut outlineRingVertex(const OutlineVertex& v, const OutlineRing& r) {
    const detail::SmallMemory memory;
    return std::bit_cast<OutlineRingOut>(nemi_fdg_outline_ring(std::bit_cast<Rimmed>(v), std::bit_cast<ThickRing>(r)));
}

} // namespace nemi::fledge
