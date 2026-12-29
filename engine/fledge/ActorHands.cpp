#include "ActorHands.h"
#include "Call.h"
#include <algorithm>
#include <bit>

namespace nemi::fledge::hands {
using namespace nemi::fledge::detail;

namespace {
Items one(Hands& hands) { return {&hands, 1, sizeof(Hands)}; }
} // namespace

const std::vector<std::string>& names() {
    static const std::vector<std::string> list = [] {
        const ThreadMemory memory;
        return texts(nemi_fdg_hands_names());
    }();
    return list;
}

int32_t bit(const char* name) {
    const auto& all = names();
    const auto at = std::find(all.begin(), all.end(), name);
    return at == all.end() ? 0 : int32_t(1) << (at - all.begin());
}

void press(Hands& hands, int32_t which) {
    const SmallMemory memory;
    nemi_fdg_hands_press(one(hands), which);
}

void letGo(Hands& hands) {
    const SmallMemory memory;
    nemi_fdg_hands_let_go(one(hands));
}

void forget(Hands& hands) {
    const SmallMemory memory;
    nemi_fdg_hands_forget(one(hands));
}

Said say(const Hands& hands, float right, float ahead, bool melee, bool moves) {
    const SmallMemory memory;
    return std::bit_cast<Said>(nemi_fdg_hands_say(value(hands), right, ahead, melee, moves));
}

} // namespace nemi::fledge::hands
