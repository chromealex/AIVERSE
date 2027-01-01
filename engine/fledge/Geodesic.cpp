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

int sphereCellUnder(const Geodesic& s, const std::array<int64_t, 3>& d) {
    const SmallMemory memory;
    return nemi_fdg_sphere_cell(items(std::span(s.centres)), detail::view(s.first), detail::view(s.next), items(std::span(s.faceCentres)), detail::view(s.faceStarts),
                                d[0], d[1], d[2]);
}

std::vector<int64_t> sphereQuadAreas(std::span<const SpherePoint> corners) {
    const ThreadMemory memory;
    return copiedAs<int64_t>(nemi_fdg_sphere_quads(items(corners)));
}

} // namespace nemi::fledge

namespace nemi::spatial {
int64_t sphereCentreChord(const std::array<int32_t, 3>& a, const std::array<int32_t, 3>& b);
int64_t sphereCentreChord(const std::array<int32_t, 3>& a, const std::array<int32_t, 3>& b) {
    return nemi_fdg_sphere_chord(fledge::detail::value(a), fledge::detail::value(b));
}
} // namespace nemi::spatial
