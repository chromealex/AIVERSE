#include "FlatHand.h"
#include "Call.h"
#include <bit>

namespace nemi::fledge {
using namespace detail;

std::vector<FlatEvent> flatEvents(const FlatHand& before, const FlatSample& sample) {
    const BriefEditorMemory memory;
    return copiedAs<FlatEvent>(nemi_editor_fdg_flat_events(value(before), value(sample)));
}

FlatHand flatNext(const FlatHand& before, const FlatSample& sample) {
    const BriefEditorMemory memory;
    return std::bit_cast<FlatHand>(nemi_editor_fdg_flat_next(value(before), value(sample)));
}
} // namespace nemi::fledge
