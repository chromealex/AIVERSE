#include "SpaceIndex.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

std::vector<int32_t> boxTree(std::span<const SpaceBox> boxes) {
    const ThreadMemory memory;
    return copiedAs<int32_t>(nemi_fdg_box_tree(items(boxes)));
}

std::vector<double> pointTree(std::span<const SpacePoint> points) {
    const ThreadMemory memory;
    return copiedAs<double>(nemi_fdg_point_tree(items(points)));
}

std::vector<NearPoint> nearPoints(std::span<const SpacePoint> points, std::span<const SpacePoint> questions, uint32_t count) {
    const ThreadMemory memory;
    return copiedAs<NearPoint>(nemi_fdg_near_points(items(points), items(questions), int32_t(count)));
}

std::optional<std::vector<BoxContact>> boxContacts(std::span<const MovingBox> moving, std::span<const SpaceBox> still) {
    const ThreadMemory memory;
    int32_t valid = 0;
    auto found = copiedAs<BoxContact>(nemi_fdg_box_contacts(items(moving), items(still), items(std::span(&valid, 1))));
    if (!valid) return std::nullopt;
    return found;
}

} // namespace nemi::fledge
