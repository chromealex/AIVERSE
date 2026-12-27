#include "Solids.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

static_assert(sizeof(SolidCorner) == sizeof(Corner));

static fl_arr_Corner corners(std::span<const SolidCorner> list) {
    return {reinterpret_cast<Corner*>(const_cast<SolidCorner*>(list.data())), int64_t(list.size())};
}

static std::vector<SolidCorner> copied(const fl_arr_Corner& list) {
    std::vector<SolidCorner> out(static_cast<size_t>(list.len));
    if (!out.empty()) std::memcpy(out.data(), list.ptr, out.size() * sizeof(SolidCorner));
    return out;
}

SolidResult combineSolids(std::span<const SolidCorner> first, std::span<const SolidCorner> second, SolidOperation operation) {
    if (first.size() % 3 || second.size() % 3) return {{}, "a triangle has three corners"};
    const ThreadMemory memory;
    fl_arr_Corner made{};
    if (nemi_fdg_solids_combine(corners(first), corners(second), int32_t(operation), &made)) return {{}, nemi_fdg_error()};
    return {copied(made), {}};
}

std::vector<SolidCorner> cutHalf(std::span<const SolidCorner> list, int axis, float at, float side, float slack) {
    const ThreadMemory memory;
    return copied(nemi_fdg_solids_half(corners(list), axis, at, side, slack));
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
