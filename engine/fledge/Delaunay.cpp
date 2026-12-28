#include "Delaunay.h"
#include "Call.h"
#include <bit>

namespace nemi::fledge {
using namespace detail;

int exactSide(const ExactPoint& a, const ExactPoint& b, const ExactPoint& c, const ExactPoint& d, bool slow) {
    const ThreadMemory memory;
    return nemi_fdg_exact_side(value(a), value(b), value(c), value(d), slow);
}

int exactSphere(const ExactPoint& a, const ExactPoint& b, const ExactPoint& c, const ExactPoint& d, const ExactPoint& e, bool slow) {
    const ThreadMemory memory;
    return nemi_fdg_exact_sphere(value(a), value(b), value(c), value(d), value(e), slow);
}

int exactTurn(const ExactPoint& a, const ExactPoint& b, const ExactPoint& c) {
    const ThreadMemory memory;
    return nemi_fdg_exact_turn(value(a), value(b), value(c));
}

std::vector<PlaneTriangle> triangulatePlane(std::span<const PlaneDot> points) {
    const ThreadMemory memory;
    return copiedAs<PlaneTriangle>(nemi_fdg_delaunay_plane(items(points)));
}

SpaceMesh triangulateSpace(std::span<const ExactPoint> points) {
    SpaceMesh mesh;
    mesh.first.resize(points.size());
    int32_t info[2]{};
    const ThreadMemory memory;
    mesh.cells = copiedAs<SpaceCell>(nemi_fdg_delaunay_space(items(points), detail::view(mesh.first), {info, 2}));
    mesh.places = uint32_t(info[0]);
    mesh.failure = decltype(mesh.failure)(info[1]);
    return mesh;
}

SpaceSpot findInSpace(std::span<const ExactPoint> points, std::span<const SpaceCell> cells, std::span<const SpaceSide> sides, const ExactPoint& at, uint32_t hint) {
    const ThreadMemory memory;
    return std::bit_cast<SpaceSpot>(nemi_fdg_delaunay_find(items(points), items(cells), items(sides), value(at), int32_t(hint)));
}

} // namespace nemi::fledge
