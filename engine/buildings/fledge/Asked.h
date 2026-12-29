#pragma once
// Questions that a function of Fledge asks C++: what these throw waits until Fledge is done.
#include "engine/buildings/BuildingRules.h"
#include "engine/fledge/Call.h"
#include <exception>

namespace nemi::building::rules {
struct Asked {
    Asker to;
    std::exception_ptr thrown;
    static int64_t at(void* user, int32_t what, int32_t a, int32_t b) {
        auto& self = *static_cast<Asked*>(user);
        if (self.thrown) return 0;
        try {
            return self.to.answer(self.to.user, what, a, b);
        } catch (...) {
            self.thrown = std::current_exception();
            return 0;
        }
    }
};
// `call` gets what Fledge takes as `ask`, and gives the answer of the call.
template <class Call> auto asked(Asker ask, const Call& call) {
    Asked state{ask, {}};
    const auto out = [&] {
        const fledge::detail::ThreadMemory memory;
        return call(&Asked::at, &state);
    }();
    if (state.thrown) std::rethrow_exception(state.thrown);
    return out;
}
} // namespace nemi::building::rules
