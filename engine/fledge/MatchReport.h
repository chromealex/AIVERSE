// What a match without a screen tells on the terminal, in Fledge (headless_report.fdg). What the numbers are stands at the functions there.
#pragma once
#include <array>
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace nemi::fledge::match_report {

struct Rows { // tiles by how many rectangles they have for a cell
    std::array<int64_t, 18> counts{}; // tiles, queries
    std::array<double, 18> ms{};      // on the grid, on the mesh
};

std::string ways(const std::string& name, const std::array<int64_t, 3>& counts, const std::array<double, 3>& numbers);
std::string solver(const std::string& name, const std::array<int64_t, 5>& counts, const std::array<double, 5>& numbers);
size_t row(double ratio);
std::string text(const Rows& rows);
std::string profile(const std::vector<std::string>& names, std::span<const int64_t> ns, uint32_t ticks);
std::string group(const std::string& kind, bool planet, const std::array<int64_t, 11>& counts, double ms);
std::string player(const std::string& name, std::span<const int64_t> counts, const std::vector<std::string>& resources);

} // namespace nemi::fledge::match_report
