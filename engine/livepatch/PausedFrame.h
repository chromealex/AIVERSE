#pragma once
#include "engine/markup/MarkupSession.h"

namespace aiverse::livepatch {
// A refresh is evidence of a NEW presented frame at the SAME paused tick,
// not a rebinding of the old annotation or its GPU ID/depth data.
inline bool matchesPausedRefresh(markup::FrameKey before,markup::FrameKey after,
        std::optional<std::uint64_t> beforeTick,std::optional<std::uint64_t> currentTick) noexcept {
    return before.valid()&&after.valid()&&beforeTick&&currentTick&&
        beforeTick==currentTick&&before.epoch==after.epoch&&
        after.serial>before.serial&&before.width==after.width&&before.height==after.height;
}
} // namespace aiverse::livepatch
