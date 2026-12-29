// Calls engine/fledge/relief_rays.fdg.
#include "MacroFlat.h"
#include "MacroRayReliefVisibility.h"
#include "MacroRays.h"
#include "MacroResidualReliefRay.h"
#include <algorithm>

namespace nemi::render::macro {
using namespace fledge::detail;
namespace {

GroundPicture picture(const NormalHeightTile& t) {
    // Sizes that do not fit into the numbers of Fledge are too large anyway.
    return {int32_t(std::min(t.width, maxNormalTileSide + 1)), int32_t(std::min(t.height, maxNormalTileSide + 1)), GrainGround_Picture, t.explicitHeight};
}
fl_arr_f32 normals(const NormalHeightTile& t) { return {const_cast<float*>(t.normals.empty() ? nullptr : &t.normals[0].x), int64_t(t.normals.size() * 3)}; }

::ReliefRay flat(const ReliefRay& r) {
    return {r.u, r.v, r.footprintMetres, r.maxRayMetres, macro::flat(r.toward), int32_t(std::min(r.maxCells, 65536u))};
}

ReliefRayStatus statusOf(::ReliefEnd end) {
    return end == ReliefEnd_Hit ? ReliefRayStatus::Hit : end == ReliefEnd_Miss ? ReliefRayStatus::Miss : end == ReliefEnd_Limited ? ReliefRayStatus::BudgetLimited
                                                                                                                             : ReliefRayStatus::Invalid;
}
ReliefRayHit hitOf(const ReliefMeet& m) { return {m.at, m.u, m.v, from(m.normal), m.seen, uint32_t(m.cells)}; }

FieldRay flat(const CombinedReliefRay& r) { return {r.amplitude, r.slope, r.rise, r.travelRate, r.maxRay}; }
FieldSearch flat(const BoundedReliefSearchParams& p) { return {p.limit, p.lipschitz, p.error, p.tolerance}; }

CombinedReliefStatus take(const FieldMeet& m, CombinedReliefIntersection& out) {
    if (m.end == FieldEnd_Hit) out = {m.at, m.upper};
    return m.end == FieldEnd_Hit ? CombinedReliefStatus::Hit : m.end == FieldEnd_Miss ? CombinedReliefStatus::Miss : m.end == FieldEnd_Incomplete ? CombinedReliefStatus::Incomplete
                                                                                                                           : CombinedReliefStatus::Unsupported;
}

} // namespace

double boundedReliefHeightFade(double footprintFade, double dirX, double dirY, double dirZ, double bound, double pitchU, double pitchV, double grainCell,
                               bool denseAuthored) noexcept {
    return nemi_fdg_relief_fade(footprintFade, dirX, dirY, dirZ, bound, pitchU, pitchV, grainCell, denseAuthored);
}

double relief_ray_detail::wrap(double x) noexcept { return x - std::floor(x); }
bool relief_ray_detail::lastRoot(double a, double b, double c, double start, double dt, double maxRay, double& root) noexcept {
    const double r = nemi_fdg_relief_last_root(a, b, c, start, dt, maxRay);
    root = std::max(r, 0.0);
    return r >= 0;
}

ReliefRayStatus intersectContinuousRelief(const MaterialProfile& p, const NormalHeightTile& tile, const ReliefRay& ray, ReliefRayHit& out,
                                          double grainCell) noexcept {
    const SmallMemory memory;
    const ReliefMeet m = nemi_fdg_relief_meet(flatMaterial(p), view(tile.heights), normals(tile), picture(tile), flat(ray), grainCell);
    const ReliefRayStatus status = statusOf(m.end);
    if (status == ReliefRayStatus::Hit || status == ReliefRayStatus::Miss) out = hitOf(m);
    return status;
}

CompositeReliefHit intersectCompositeRelief(const MaterialProfile& p, const NormalHeightTile& tile, const ReliefRay& ray) noexcept {
    const SmallMemory memory;
    const GroundMeet m = nemi_fdg_relief_meet_both(flatMaterial(p), view(tile.heights), normals(tile), picture(tile), flat(ray));
    CompositeReliefHit out;
    out.substrateStatus = statusOf(m.ground.end);
    if (out.substrateStatus == ReliefRayStatus::Hit || out.substrateStatus == ReliefRayStatus::Miss) out.substrate = hitOf(m.ground);
    out.grain = macro::hitOf(m.grain);
    out.surface = m.grain.hit ? CompositeSurface::Grain : out.substrateStatus == ReliefRayStatus::Hit ? CompositeSurface::Substrate : CompositeSurface::Base;
    out.grainBudgetLimited = m.limited;
    out.rayMetres = m.at;
    return out;
}

bool validRayReliefSource(const RayReliefSource& s) noexcept {
    if (!s.tile || (s.mode != RayReliefMode::Composite && s.mode != RayReliefMode::Continuous)) return false;
    const SmallMemory memory;
    return nemi_fdg_relief_good_source(flatMaterial(s.material), view(s.tile->heights), normals(*s.tile), picture(*s.tile), s.mode == RayReliefMode::Composite);
}

bool rayReliefAxes(const GiGpuBvhTri& t, const std::array<float2, 3>& uv, const RayReliefSource& s, RayGrainAxes& axes) noexcept {
    return s.tile && took(nemi_fdg_relief_axes(flatMaterial(s.material), picture(*s.tile), s.mode == RayReliefMode::Composite, macro::flat(t.a), macro::flat(t.b),
                                               macro::flat(t.c), macro::flat(uv[0]), macro::flat(uv[1]), macro::flat(uv[2])),
                          axes);
}

float rayReliefDistance(const GiGpuBvhTri& t, const std::array<float2, 3>& uv, const RayReliefSource& s, float3 direction, float u, float v, float baseHit,
                        float limit, float2 cone) noexcept {
    if (!s.tile) return baseHit;
    const SmallMemory memory;
    return nemi_fdg_relief_distance(flatMaterial(s.material), view(s.tile->heights), normals(*s.tile), picture(*s.tile), s.mode == RayReliefMode::Composite,
                                    rayAt(t, uv, direction, u, v, baseHit, limit, cone));
}

bool prepareCombinedReliefRay(const CombinedReliefRay& ray, CombinedReliefInterval& out) noexcept {
    const double limit = nemi_fdg_field_steady_limit(flat(ray));
    if (limit > 0) out = {limit};
    return limit > 0;
}
CombinedReliefStatus detail::steadyRelief(const CombinedReliefRay& ray, ReliefHeightAt at, void* self, CombinedReliefIntersection& out) noexcept {
    return take(nemi_fdg_field_meet_steady(flat(ray), {at, self}), out);
}
bool prepareBoundedReliefSearch(const CombinedReliefRay& ray, double error, BoundedReliefSearchParams& out) noexcept {
    const FieldSearch s = nemi_fdg_field_search_of(flat(ray), error);
    if (s.limit > 0) out = {s.limit, s.steep, s.wrong, s.near};
    return s.limit > 0;
}
CombinedReliefStatus detail::searchRelief(const BoundedReliefSearchParams& p, ReliefHeightAt at, void* self, CombinedReliefIntersection& out) noexcept {
    const SmallMemory memory;
    return take(nemi_fdg_field_search(flat(p), 0, {at, self}), out);
}
CombinedReliefStatus detail::boundedRelief(const CombinedReliefRay& ray, double error, ReliefHeightAt at, void* self, CombinedReliefIntersection& out) noexcept {
    const SmallMemory memory;
    return take(nemi_fdg_field_meet(flat(ray), error, {at, self}), out);
}

bool prepareResidualReliefField(const ResidualReliefRay& p, CombinedReliefRay& out) noexcept {
    const FieldRay r = nemi_fdg_field_of({p.sourceBound, p.sourceSlope, p.strength, p.fade, p.applied, p.appliedRate, p.baseRise, p.travelRate, p.maxRay,
                                          p.precision, p.clearance});
    if (r.bound > 0) out = {r.bound, r.slope, r.rise, r.travel, r.most};
    return r.bound > 0;
}
bool prepareResidualReliefRay(const ResidualReliefRay& p, CombinedReliefRay& out) noexcept {
    CombinedReliefRay ray;
    CombinedReliefInterval interval;
    if (!prepareResidualReliefField(p, ray) || !prepareCombinedReliefRay(ray, interval)) return false;
    out = ray;
    return true;
}

} // namespace nemi::render::macro
