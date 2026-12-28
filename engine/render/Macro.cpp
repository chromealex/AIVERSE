// Calls engine/fledge/macro_plan.fdg.
#include "Macro.h"
#include "MacroFlat.h"
#include <algorithm>

namespace nemi::render::macro {
using namespace fledge::detail;

int32_t whole(uint32_t v) { return int32_t(std::min<uint32_t>(v, uint32_t(std::numeric_limits<int32_t>::max()))); }

::GrainPatch flatPatch(const Patch& p, DetailLevel most, bool ready) {
    ::GrainPatch out{};
    out.surface = p.surfaceId;
    out.first_u = p.firstCellU, out.first_v = p.firstCellV;
    out.side = whole(p.sideCells);
    out.x = p.origin.x, out.y = p.origin.y, out.z = p.origin.z;
    out.ux = p.axisU.x, out.uy = p.axisU.y, out.uz = p.axisU.z;
    out.vx = p.axisV.x, out.vy = p.axisV.y, out.vz = p.axisV.z;
    out.lift = p.maxSurfaceDisplacementMetres;
    out.look = flatGrain(p.profile);
    out.most = int32_t(most);
    out.ready = ready;
    return out;
}

Grain grainOf(const ::Grain& g) { return {g.hash, g.u, g.v, {g.x, g.y, g.z}, g.size, g.aspect, g.turn, g.chance}; }

namespace {

::GrainView flat(const ViewConfig& v) {
    ::GrainView out{};
    out.x = v.cameraPosition.x, out.y = v.cameraPosition.y, out.z = v.cameraPosition.z;
    out.fx = v.cameraForward.x, out.fy = v.cameraForward.y, out.fz = v.cameraForward.z;
    out.scale = v.pixelScale;
    out.nearest = v.nearDepth;
    out.flat = v.orthographic;
    out.from_zero = v.clipDepthZeroToOne;
    out.cut = v.frustumCull;
    out.point = v.pointPixels, out.surfel = v.surfelPixels, out.analytic = v.analyticPixels;
    out.most = int32_t(v.maxDetail);
    out.nodes = whole(v.maxVisitedNodes), out.regions = whole(v.maxRegions);
    out.grains = int64_t(std::min<uint64_t>(v.maxExplicitGrains, uint64_t(std::numeric_limits<int64_t>::max())));
    return out;
}

fl_arr_f32 clip(const ViewConfig& v) { return view(std::span<const float>(v.worldToClip.m)); }

template <class Plan> void take(Plan& plan, const fl_arr_int& rows, const int64_t (&counts)[6]) {
    plan.regions.reserve(size_t(rows.len / 4));
    for (int64_t i = 0; i < rows.len; i += 4) {
        const int32_t* r = rows.ptr + i;
        plan.regions.push_back({uint32_t(r[0]), uint32_t(r[1]), uint32_t(r[2]), Representation(r[3])});
    }
    plan.virtualGrains = uint64_t(counts[0]);
    plan.explicitGrains = uint64_t(counts[1]);
    plan.aggregateGrains = uint64_t(counts[2]);
    plan.culledGrains = uint64_t(counts[3]);
    plan.visitedNodes = uint32_t(counts[4]);
    plan.budgetLimited = counts[5] != 0;
}

} // namespace

bool validatePatch(const Patch& p) { return nemi_fdg_macro_good_patch(flatPatch(p)); }

bool sampleGrain(const Patch& p, uint32_t u, uint32_t v, Grain& out) {
    const ::Grain g = nemi_fdg_macro_grain(flatPatch(p), whole(u), whole(v));
    if (!(g.size > 0)) return false;
    out = grainOf(g);
    return true;
}

bool planView(const Patch& p, const ViewConfig& v, ViewPlan& out, std::string* error) {
    const ThreadMemory memory;
    int64_t counts[6]{};
    fl_arr_int rows{};
    const bool good = !nemi_fdg_macro_plan(flatPatch(p), clip(v), flat(v), {counts, 6}, &rows);
    if (error) *error = good ? "" : nemi_fdg_error();
    if (good) take(out = {}, rows, counts);
    return good;
}

bool planScene(std::span<const ScenePatch> patches, const ViewConfig& v, ScenePlan& out, std::string* error) {
    const ThreadMemory memory;
    std::vector<::GrainPatch> flats;
    flats.reserve(std::min<size_t>(patches.size(), maxScenePatches + 1));
    for (const auto& p : patches.first(std::min<size_t>(patches.size(), maxScenePatches + 1))) flats.push_back(flatPatch(p.patch, p.maxDetail, p.ready));
    std::vector<::GrainChoice> choices(flats.size());
    int64_t counts[6]{};
    fl_arr_int rows{};
    const bool good = !nemi_fdg_macro_scene(items(std::span(flats)), clip(v), flat(v), {counts, 6}, items(std::span(choices)), &rows);
    if (error) *error = good ? "" : nemi_fdg_error();
    if (!good) return false;
    take(out = {}, rows, counts);
    out.patches.reserve(choices.size());
    for (const auto& c : choices)
        out.patches.push_back({PatchRoute(c.route), uint32_t(c.first), uint32_t(c.count), uint64_t(c.drawn), uint64_t(c.left), uint64_t(c.hidden), uint32_t(c.nodes)});
    return true;
}

} // namespace nemi::render::macro
