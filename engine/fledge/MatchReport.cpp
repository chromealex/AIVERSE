#include "MatchReport.h"
#include "Call.h"

namespace nemi::fledge::match_report {
using namespace nemi::fledge::detail;

std::string ways(const std::string& name, const std::array<int64_t, 3>& counts, const std::array<double, 3>& numbers) {
    const ThreadMemory memory;
    return detail::text(nemi_fdg_match_ways(given(name), items(std::span(counts)), items(std::span(numbers))));
}

std::string solver(const std::string& name, const std::array<int64_t, 5>& counts, const std::array<double, 5>& numbers) {
    const ThreadMemory memory;
    return detail::text(nemi_fdg_match_solver(given(name), items(std::span(counts)), items(std::span(numbers))));
}

size_t row(double ratio) {
    const SmallMemory memory;
    return size_t(nemi_fdg_match_row(ratio));
}

std::string text(const Rows& rows) {
    const ThreadMemory memory;
    return detail::text(nemi_fdg_match_rows(items(std::span(rows.counts)), items(std::span(rows.ms))));
}

std::string profile(const std::vector<std::string>& names, std::span<const int64_t> ns, uint32_t ticks) {
    const ThreadMemory memory;
    return detail::text(nemi_fdg_match_profile(GivenTexts(names), items(ns), ticks));
}

std::string group(const std::string& kind, bool planet, const std::array<int64_t, 11>& counts, double ms) {
    const ThreadMemory memory;
    return detail::text(nemi_fdg_match_group(given(kind), planet, items(std::span(counts)), ms));
}

std::string player(const std::string& name, std::span<const int64_t> counts, const std::vector<std::string>& resources) {
    const ThreadMemory memory;
    return detail::text(nemi_fdg_match_player(given(name), items(counts), GivenTexts(resources)));
}

} // namespace nemi::fledge::match_report
