#include "Solids.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

SolidResult combineSolids(std::span<const SolidCorner> first, std::span<const SolidCorner> second, SolidOperation operation) {
    static_assert(sizeof(SolidCorner) == sizeof(Corner));
    const auto corners = [](std::span<const SolidCorner> list) {
        return fl_arr_Corner{reinterpret_cast<Corner*>(const_cast<SolidCorner*>(list.data())), int64_t(list.size())};
    };
    SolidResult result;
    if (first.size() % 3 || second.size() % 3) {
        result.failure = "a triangle has three corners";
        return result;
    }
    const ThreadMemory memory;
    fl_arr_Corner made{};
    if (nemi_fdg_solids_combine(corners(first), corners(second), int32_t(operation), &made)) {
        result.failure = nemi_fdg_error();
        return result;
    }
    result.corners.resize(size_t(made.len));
    if (made.len) std::memcpy(result.corners.data(), made.ptr, result.corners.size() * sizeof(SolidCorner));
    return result;
}

std::vector<std::vector<CellSide>> breakBox(CellPoint low, CellPoint high, std::span<const CellPoint> sites) {
    static_assert(sizeof(CellPoint) == sizeof(Spot));
    const ThreadMemory memory;
    const fl_arr_Rim rims = nemi_fdg_solids_cells({low.x, low.y, low.z}, {high.x, high.y, high.z},
        {reinterpret_cast<Spot*>(const_cast<CellPoint*>(sites.data())), int64_t(sites.size())});
    std::vector<std::vector<CellSide>> cells(sites.size());
    for (int64_t i = 0; i < rims.len; ++i) {
        const Rim& rim = rims.ptr[i];
        auto& sides = cells[size_t(rim.cell)];
        if (size_t(rim.side) == sides.size()) sides.push_back({{}, rim.area, rim.neighbour});
        sides.back().points.push_back({rim.at.x, rim.at.y, rim.at.z});
    }
    return cells;
}

} // namespace nemi::fledge
