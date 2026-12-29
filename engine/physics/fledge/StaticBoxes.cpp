#include "engine/physics/StaticBoxBatch.h"

#include "engine/fledge/Call.h"

namespace nemi::physics {
using namespace fledge::detail;

bool prepareStaticBoxes(const std::array<double, 3>& translation, const std::vector<StaticBoxInput>& boxes, std::vector<StaticBoxBody>& out) {
    if (boxes.size() > kStaticBoxBatchLimit) return false;
    const ThreadMemory memory;
    auto made = copiedAs<StaticBoxBody>(nemi_fdg_static_boxes(items(std::span(boxes)), translation[0], translation[1], translation[2]));
    if (made.empty()) return false;
    out = std::move(made);
    return true;
}

} // namespace nemi::physics
