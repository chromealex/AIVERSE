#include "engine/world/SnowBoxLoads.h"
#include "engine/fledge/Call.h"

namespace nemi::physics::snow_box_detail {
using namespace fledge::detail;

bool addLoads(const Points& p, uint32_t tickRate, uint64_t footprintAreaCm2, SnowBoxContactBatch& batch) {
    const size_t many = p.sites.size();
    if (!many) return true;
    std::vector<int64_t> columns(many), loads(4 * std::min(many, size_t(256)));
    std::vector<int32_t> places(many);
    for (size_t i = 0; i < many; ++i) {
        columns[i] = int64_t(p.sites[i].column.packed());
        places[i] = int32_t(uint32_t(p.sites[i].v) << 16 | p.sites[i].u);
    }
    const auto numbers = [](const std::vector<Vec3>& v) { return items(std::span(&v.data()->x, v.size() * 3)); };
    int64_t covered[1];
    const ThreadMemory memory;
    const auto got = pick<Real>(nemi_fdg_snow_loads, nemi_fdg_snow_loads_float)(
        numbers(p.normals), numbers(p.ups), items(std::span(p.impulses)), items(std::span(columns)), items(std::span(places)), items(std::span(p.areas)),
        int64_t(tickRate), int64_t(footprintAreaCm2), items(std::span(loads)), items(std::span(covered)));
    if (got < 0 || size_t(got) > physis::snowContactMaxSamples - batch.samples.size()) return false;
    if (!got) return true;
    batch.requestedAreaCm2 += footprintAreaCm2;
    batch.coveredAreaCm2 += uint64_t(covered[0]);
    for (size_t i = 0; i < size_t(got); ++i) {
        const int64_t* load = &loads[4 * i];
        const auto column = uint64_t(load[0]);
        batch.acceptedLoadMilliN += uint64_t(load[2]);
        batch.samples.push_back({{Entity{uint32_t(column), uint32_t(column >> 32)}, uint16_t(load[1]), uint16_t(load[1] >> 16)}, batch.completedTick, uint64_t(load[2]),
                                 uint64_t(load[3]), true});
    }
    return true;
}

} // namespace nemi::physics::snow_box_detail
