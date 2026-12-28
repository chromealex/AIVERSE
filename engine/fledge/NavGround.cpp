#include "NavGround.h"
#include "Call.h"
#include <cmath>

namespace nemi::fledge {
using namespace detail;

std::optional<GroundFloors> groundFloors(const GroundSettings& s, std::span<const GroundTriangle> triangles, std::span<const GroundBox> boxes) {
    const auto columns = [&](double side) { return std::ceil(side / s.cell - 0.000001); }; // as the package counts them
    const double width = columns(s.high.x - s.low.x), depth = columns(s.high.z - s.low.z);
    if (!(width >= 1 && depth >= 1 && width * depth <= double(1 << 30))) return {};
    GroundFloors out{int32_t(width), int32_t(depth), {}, {}};
    out.first.resize(size_t(width) * size_t(depth) + 1);
    const double row[] = {s.low.x, s.low.y, s.low.z, s.high.x, s.high.y, s.high.z, s.cell, s.step, s.tall, s.climb, s.radius, s.slope};
    const ThreadMemory memory;
    const auto counts = std::span(out.first).subspan(1);
    const auto found = nemi_fdg_nav_ground(items(std::span(row)), items(triangles), items(boxes), items(counts));
    if (counts[0] < 0) return {};
    static_assert(sizeof(*found.ptr) == sizeof(GroundFloor));
    out.floors = copiedAs<GroundFloor>(found);
    for (size_t i = 1; i < out.first.size(); ++i) out.first[i] += out.first[i - 1];
    return out;
}

} // namespace nemi::fledge
