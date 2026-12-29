// What a place server, its players without a person and its load test tell on the terminal, in Fledge (place_report.fdg).
// What the numbers are stands at the functions there.
#pragma once
#include <array>
#include <cstdint>
#include <string>

namespace nemi::fledge::place_report {

std::string opening(const std::array<int32_t, 5>& counts, bool tickets, bool plain);
std::string state(const std::array<int64_t, 15>& counts, const std::array<double, 3>& numbers);
std::string bots(const std::string& what, const std::array<int64_t, 7>& counts, const std::array<double, 6>& numbers);
std::string load(const std::array<int64_t, 12>& counts, const std::array<double, 8>& numbers, bool same);

} // namespace nemi::fledge::place_report
