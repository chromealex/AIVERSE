// CorrectionSmoother keeps the rows; what happens to them is Fledge (engine/fledge/net_pace.fdg).
#include "Smoothing.h"
#include "../fledge/Call.h"

namespace nemi::net {
using namespace nemi::fledge::detail;

void CorrectionSmoother::correct(uint64_t id, float dx, float dy) {
    static_assert(sizeof(Offset) == sizeof(ShownOffset));
    const auto count = int32_t(offsets_.size());
    offsets_.emplace_back();
    const SmallMemory memory;
    offsets_.resize(size_t(nemi_fdg_shown_correct(items(std::span(offsets_)), count, id, dx, dy, cfg_.snapDistance)));
}

void CorrectionSmoother::advance(float dtMs) {
    if (offsets_.empty()) return;
    const SmallMemory memory;
    offsets_.resize(size_t(nemi_fdg_shown_fade(items(std::span(offsets_)), int32_t(offsets_.size()), dtMs, cfg_.halfLifeMs)));
}

void CorrectionSmoother::offset(uint64_t id, float& dx, float& dy) const {
    dx = dy = 0;
    if (offsets_.empty()) return;
    const SmallMemory memory;
    const ShownOffset found = nemi_fdg_shown_offset(items(std::span(offsets_)), int32_t(offsets_.size()), id);
    dx = found.x;
    dy = found.y;
}

} // namespace nemi::net
