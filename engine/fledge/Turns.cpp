#include "Turns.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

template <class S> std::vector<S> turns(Turn which, std::span<const S> a, std::span<const S> b) {
    if (which == Turn::Bearing && a.size() != b.size()) return {};
    const ThreadMemory memory;
    return copiedAs<S>(pick<S>(nemi_fdg_turns, nemi_fdg_turns_float)(int32_t(which), items(a), items(b)));
}

template std::vector<Fixed> turns(Turn, std::span<const Fixed>, std::span<const Fixed>);
template std::vector<FloatReal> turns(Turn, std::span<const FloatReal>, std::span<const FloatReal>);

} // namespace nemi::fledge
