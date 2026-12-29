#include "JointReach.h"
#include "engine/fledge/Call.h"

namespace nemi::fledge {
using namespace detail;

void jointReach(std::span<const std::array<float, 4>> points, std::span<const std::array<float, 4>> corners,
                std::span<const std::array<float, 4>> transforms, const ReachCounts& counts, uint32_t first, std::span<float> distances,
                std::span<uint32_t> inside) {
    const ThreadMemory memory;
    nemi_fdg_joint_reach(items(points), items(corners), items(transforms), value(counts), int32_t(first), items(distances), items(inside));
}

} // namespace nemi::fledge
