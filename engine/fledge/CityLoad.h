// The players without a person that load a city server, and what a run found out as text, in Fledge (city_load.fdg).
#pragma once
#include <array>
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace nemi::fledge::city_load {

struct Thumb { // as CityThumb lies in memory
    uint64_t next = 0; // ms
    int64_t chance = 0;
    int32_t angle = 0, mag = 0;
    bool fire = false;
};

int64_t chance(uint64_t seed, size_t who);
bool wander(Thumb& thumb, uint64_t now);                        // is there something to send?
std::array<double, 3> times(std::vector<double>& ms);           // the mean, the one that 1 in 100 is above, the largest
// What the numbers are stands at the functions of city_load.fdg.
std::string run(const std::string& replicate, const std::array<int64_t, 21>& counts, const std::array<double, 5>& numbers);
std::string top(const std::vector<std::string>& names, std::span<const int64_t> counts, uint64_t sent);
std::string state(const std::array<int64_t, 7>& counts, const std::array<double, 4>& numbers);
std::string far(const std::array<int64_t, 8>& counts);

} // namespace nemi::fledge::city_load
