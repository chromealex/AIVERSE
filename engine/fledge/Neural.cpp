#include "Neural.h"
#include "Call.h"

namespace nemi::fledge::neural {
namespace {
using namespace detail;

fl_arr_int ints(const int32_t* first, size_t many) { return {const_cast<int32_t*>(first), int64_t(many)}; }

// The slots and the constants are read as ints, bit for bit.
template<class Out> fl_arr_int bits(std::span<Out> list) { return ints(reinterpret_cast<const int32_t*>(list.data()), list.size()); }

} // namespace

uint32_t parts(const Step<float>& s) {
    const ThreadMemory memory;
    return uint32_t(nemi_fdg_neural_parts(int32_t(s.kernel), int32_t(s.count), ints(s.i.data(), s.i.size())));
}

void run(const Step<float>& s, uint32_t from, uint32_t to) {
    const ThreadMemory memory;
    nemi_fdg_neural_run(view(s.w), view(std::span<const float>(s.a)), bits(s.w), bits(std::span<const uint32_t>(s.slot)), ints(s.i.data(), s.i.size()),
                        view(std::span<const float>(s.f)), int32_t(s.kernel), int32_t(from), int32_t(to));
}

void run(const Step<float>& s) { run(s, 0, parts(s)); }

void run(const Step<double>& s) {
    const ThreadMemory memory;
    nemi_fdg_neural_fold({s.a.data(), int64_t(s.a.size())}, bits(std::span<const uint32_t>(s.slot)), ints(s.i.data(), s.i.size()),
                         view(std::span<const float>(s.f)), int32_t(s.kernel), int32_t(s.count));
}

Factor factor(double r) {
    const ThreadMemory memory;
    const auto q = nemi_fdg_neural_factor(r);
    return {q.m, q.n};
}

int32_t requantize(int32_t sum, int32_t m, int32_t n) { return nemi_fdg_neural_requantize(sum, m, n); }

} // namespace nemi::fledge::neural
