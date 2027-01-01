#include "CityLoad.h"
#include "Call.h"

namespace nemi::fledge::city_load {
using namespace nemi::fledge::detail;

int64_t chance(uint64_t seed, size_t who) {
    const SmallMemory memory;
    return nemi_fdg_city_chance(seed, int32_t(who));
}

bool wander(Thumb& thumb, uint64_t now) {
    static_assert(sizeof(Thumb) == sizeof(CityThumb));
    const SmallMemory memory;
    return nemi_fdg_city_wander(Items{&thumb, 1, sizeof(Thumb)}, now);
}

std::array<double, 3> times(std::vector<double>& ms) {
    std::array<double, 3> out{};
    const ThreadMemory memory;
    nemi_fdg_city_times(items(std::span(ms)), items(std::span(out)));
    return out;
}

std::string run(const std::string& replicate, const std::array<int64_t, 21>& counts, const std::array<double, 5>& numbers) {
    const ThreadMemory memory;
    return text(nemi_fdg_city_run(given(replicate), items(std::span(counts)), items(std::span(numbers))));
}

std::string top(const std::vector<std::string>& names, std::span<const int64_t> counts, uint64_t sent) {
    const ThreadMemory memory;
    return text(nemi_fdg_city_top(GivenTexts(names), items(counts), int64_t(sent)));
}

std::string state(const std::array<int64_t, 7>& counts, const std::array<double, 4>& numbers) {
    const ThreadMemory memory;
    return text(nemi_fdg_city_state(items(std::span(counts)), items(std::span(numbers))));
}

std::string far(const std::array<int64_t, 8>& counts) {
    const ThreadMemory memory;
    return text(nemi_fdg_city_far(items(std::span(counts))));
}

} // namespace nemi::fledge::city_load
