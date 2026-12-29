#include "PadCursor.h"
#include "Call.h"
#include <bit>

namespace nemi::fledge::pad {
using namespace nemi::fledge::detail;

Kind kindOf(std::string_view what) {
    const SmallMemory memory;
    return Kind(nemi_fdg_pad_kind(given(what)));
}

Way frame(Hand& hand, std::array<float, kSlots>& since, const Rules& rules, const Sticks& sticks, float dt, float width, float height, std::span<const float> things,
          const std::array<int32_t, kSlots>& kinds, std::span<const Pair> pairs, std::array<Said, 19>& out) {
    const SmallMemory memory;
    return std::bit_cast<Way>(nemi_fdg_pad_frame(Items{&hand, 1, sizeof(Hand)}, items(std::span(since)), value(rules), value(sticks), dt, width, height, items(things),
                                                 items(std::span(kinds)), Items{const_cast<Pair*>(pairs.data()), pairs.size() * 4, sizeof(int32_t)}, items(std::span(out))));
}

} // namespace nemi::fledge::pad
