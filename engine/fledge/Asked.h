#pragma once
#include <cstdint>

namespace nemi::fledge {
// Asks the caller something; Fledge calls it while it works.
struct Asked {
    int64_t (*fn)(void*, int64_t);
    void* self;
};
template <class F> Asked asked(F& f) {
    return {[](void* self, int64_t v) { return int64_t((*static_cast<F*>(self))(v)); }, &f};
}
} // namespace nemi::fledge
