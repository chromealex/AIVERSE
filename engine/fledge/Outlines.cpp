#include "Outlines.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

OutlinePlan planOutlines(std::span<const FlatPoint> points, std::span<const uint32_t> ends, float eps, float bevel, float smooth) {
    static_assert(sizeof(FlatPoint) == sizeof(Flat) && sizeof(RimPoint) == sizeof(Rimmed));
    OutlinePlan plan;
    plan.ringEnds.resize(ends.size());
    plan.regionRings.resize(ends.size());
    plan.regionCaps.resize(ends.size());
    // Every hole adds two points to the outline that is cut into triangles.
    plan.caps.resize((points.size() + ends.size() * 2) * 3);
    int32_t counts[4]{};
    const ThreadMemory memory;
    fl_arr_Rimmed made{};
    if (nemi_fdg_outlines({reinterpret_cast<Flat*>(const_cast<FlatPoint*>(points.data())), int64_t(points.size())}, view(ends), eps, smooth,
                          {&bevel, 1}, view(plan.ringEnds), view(plan.regionRings), view(plan.caps), view(plan.regionCaps), {counts, 4}, &made)) {
        OutlinePlan refused;
        refused.failure = nemi_fdg_error();
        return refused;
    }
    plan.ringEnds.resize(size_t(counts[0]));
    plan.regionRings.resize(size_t(counts[1]));
    plan.regionCaps.resize(size_t(counts[1]));
    plan.caps.resize(size_t(counts[2]));
    plan.holes = counts[3];
    plan.bevel = bevel;
    plan.points.resize(size_t(made.len));
    if (made.len) std::memcpy(plan.points.data(), made.ptr, plan.points.size() * sizeof(RimPoint));
    return plan;
}

} // namespace nemi::fledge
