#pragma once
// The world as a planner sees it: up to 64 facts, a bit each (engine/fledge/Minds.h).
#include <cstdint>

namespace nemi::lib {

// Pure policy. The ECS owner supplies facts, stores selected intents and executes
// them via its validated command path. No action side effects during search.
using AiFacts = std::uint64_t;

struct AiCondition {
    AiFacts yes{}, no{};
    constexpr bool valid() const { return (yes & no) == 0; }
    constexpr bool matches(AiFacts facts) const {
        return (facts & yes) == yes && (facts & no) == 0;
    }
};
struct AiAction {
    std::uint32_t id{}, cost{};
    AiCondition requiresFacts{};
    AiFacts set{}, clear{};
};

} // namespace nemi::lib
