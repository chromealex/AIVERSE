#include "Geodesic.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

Geodesic geodesicSphere(int parts) {
    Geodesic made;
    const size_t square = size_t(parts) * size_t(parts);
    made.centres.resize(10 * square + 2);
    made.first.resize(made.centres.size() + 1);
    made.next.resize(60 * square);
    made.areas.resize(made.centres.size());
    const ThreadMemory memory;
    nemi_fdg_geodesic_sphere(parts, items(std::span(made.centres)), detail::view(made.first), detail::view(made.next), items(std::span(made.areas)),
                             items(std::span(made.faceCentres)), detail::view(made.faceStarts));
    return made;
}

std::vector<uint32_t> sphereChords(std::span<const SpherePoint> centres, std::span<const uint32_t> first, std::span<const uint32_t> next) {
    std::vector<uint32_t> out(next.size());
    const ThreadMemory memory;
    nemi_fdg_sphere_chords(items(centres), detail::view(first), detail::view(next), detail::view(out));
    return out;
}

} // namespace nemi::fledge
