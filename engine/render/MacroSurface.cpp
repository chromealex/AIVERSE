// Calls engine/fledge/macro_surface.fdg.
#include "MacroSurface.h"
#include "MacroFlat.h"
#include <algorithm>
#include <utility>

namespace nemi::render::macro {
using namespace fledge::detail;
namespace {

// Heights, normals, width, height and whether the heights are from a picture; one that is too large is empty.
struct Pictures {
    fl_arr_f32 heights{}, normals{};
    int32_t width = 0, height = 0;
    bool given = false;
    explicit Pictures(const NormalHeightTile& t) : given(t.explicitHeight) {
        if (t.width > maxNormalTileSide || t.height > maxNormalTileSide || t.normals.empty()) return;
        heights = view(t.heights);
        normals = {const_cast<float*>(&t.normals[0].x), int64_t(t.normals.size() * 3)};
        width = int32_t(t.width), height = int32_t(t.height);
    }
};

::SurfaceMap flat(const SurfaceUv& m) { return {m.originU, m.originV, m.uPerU, m.vPerU, m.uPerV, m.vPerV}; }

bool take(const ::GrainPatch& made, Patch& patch) {
    if (made.side == 0) return false;
    patch.profile = grainOf(made.look);
    patch.maxSurfaceDisplacementMetres = made.lift;
    return true;
}

// How many cells to make room for: none when the region is refused.
size_t room(const Region& r, uint32_t most) { return r.side <= maxSideCells && r.grainCount() <= std::min(most, 1u << 20) ? size_t(r.grainCount()) : 0; }

} // namespace

float reliefCellMetres(const MaterialProfile& profile, const NormalHeightTile& tile) {
    const Pictures t(tile);
    return nemi_fdg_macro_pitch(flatMaterial(profile), t.heights, t.normals, t.width, t.height, t.given);
}

bool configureReliefPatch(const MaterialProfile& profile, const NormalHeightTile& tile, Patch& patch) {
    const Pictures t(tile);
    return take(nemi_fdg_macro_relief_patch(flatMaterial(profile), t.heights, t.normals, t.width, t.height, t.given, flatPatch(patch)), patch);
}

bool configureGranularPatch(const MaterialProfile& profile, Patch& patch) {
    return take(nemi_fdg_macro_grain_patch(flatMaterial(profile), flatPatch(patch)), patch);
}

bool validateSurfaceUv(const MaterialProfile& profile, const SurfaceUv& m) { return nemi_fdg_macro_good_map(flatMaterial(profile), flat(m)); }

float3 surfaceToWorld(const Patch& p, float3 local) {
    return p.origin + p.axisU * local.x + cross(p.axisU, p.axisV) * local.y + p.axisV * local.z;
}

GrainSampleStatus sampleMaterialGrain(const MaterialProfile& profile, const Patch& patch, uint32_t u, uint32_t v, const NormalHeightTile& tile, float2 uv,
                                      MaterialGrainSample& out) {
    const ThreadMemory memory;
    const Pictures t(tile);
    ::Grain grain{};
    float below[4]{};
    const auto found = GrainSampleStatus(nemi_fdg_macro_grain_found(flatMaterial(profile), flatPatch(patch), whole(u), whole(v), t.heights, t.normals, t.width,
                                                                    t.height, uv.x, uv.y, {&grain, 1}, {below, 4}));
    if (found == GrainSampleStatus::Present) {
        out = {grainOf(grain), {below[1], below[2], below[3]}};
        out.grain.localCentre.y += below[0];
    }
    return found;
}

bool buildReliefCells(const Patch& p, const MaterialProfile& profile, const NormalHeightTile& tile, const SurfaceUv& mapping, const Region& region,
                      const SurfaceBudget& budget, std::vector<ReliefCell>& out, std::string* error) {
    const ThreadMemory memory;
    const Pictures t(tile);
    std::vector<::SurfaceCell> cells(room(region, budget.maxReliefCells));
    const bool good = !nemi_fdg_macro_cells(flatPatch(p), flatMaterial(profile), t.heights, t.normals, t.width, t.height, t.given, flat(mapping),
                                            whole(region.u), whole(region.v), whole(region.side), int32_t(region.representation),
                                            whole(budget.maxReliefCells), items(std::span(cells)));
    if (error) *error = good ? "" : nemi_fdg_error();
    if (!good) return false;
    out.clear();
    out.reserve(cells.size());
    for (const auto& c : cells)
        out.push_back({uint32_t(c.u), uint32_t(c.v), {c.low_low, c.high_low, c.low_high, c.high_high}, {c.nx, c.ny, c.nz}, {c.pu, c.pv}});
    return true;
}

bool buildGranularRegion(const Patch& p, const MaterialProfile& profile, const NormalHeightTile& tile, const SurfaceUv& mapping, const Region& region,
                         const SurfaceBudget& budget, std::vector<SurfaceGrain>& out, std::string* error) {
    const ThreadMemory memory;
    const Pictures t(tile);
    std::vector<::Grain> grains(room(region, budget.maxGrainCandidates));
    std::vector<float> below(grains.size() * 5);
    int32_t count = 0;
    const bool good = !nemi_fdg_macro_grains(flatPatch(p), flatMaterial(profile), t.heights, t.normals, t.width, t.height, t.given, flat(mapping),
                                             whole(region.u), whole(region.v), whole(region.side), int32_t(region.representation),
                                             whole(budget.maxGrainCandidates), items(std::span(grains)), view(std::span<float>(below)), &count);
    if (error) *error = good ? "" : nemi_fdg_error();
    if (!good) return false;
    out.clear();
    out.reserve(size_t(count));
    for (size_t i = 0; i < size_t(count); ++i) {
        const float* b = &below[i * 5];
        out.push_back({grainOf(grains[i]), {b[0], b[1], b[2]}, {b[3], b[4]}});
    }
    return true;
}

} // namespace nemi::render::macro
