#include "PlaceReport.h"
#include "Call.h"

namespace nemi::fledge::place_report {
using namespace nemi::fledge::detail;

std::string opening(const std::array<int32_t, 5>& counts, bool tickets, bool plain) {
    const ThreadMemory memory;
    return text(nemi_fdg_place_opening(items(std::span(counts)), tickets, plain));
}

std::string state(const std::array<int64_t, 15>& counts, const std::array<double, 3>& numbers) {
    const ThreadMemory memory;
    return text(nemi_fdg_place_state(items(std::span(counts)), items(std::span(numbers))));
}

std::string bots(const std::string& what, const std::array<int64_t, 7>& counts, const std::array<double, 6>& numbers) {
    const ThreadMemory memory;
    return text(nemi_fdg_place_bots(given(what), items(std::span(counts)), items(std::span(numbers))));
}

std::string load(const std::array<int64_t, 12>& counts, const std::array<double, 8>& numbers, bool same) {
    const ThreadMemory memory;
    return text(nemi_fdg_place_load(items(std::span(counts)), items(std::span(numbers)), same));
}

} // namespace nemi::fledge::place_report
