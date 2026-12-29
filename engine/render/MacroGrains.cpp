// Calls engine/fledge/grain_shapes.fdg and grain_rays.fdg.
#include "MacroFlat.h"
#include "MacroMicroShadow.h"
#include "MacroRays.h"
#include <bit>

namespace nemi::render::macro {
using namespace fledge::detail;
namespace {

AnalyticGrainSite placed(const GrainBody& b) { return {{b.x, b.y}, {b.turn_x, b.turn_y}, b.tall}; }

bool took(const GrainExit& e, AnalyticFacetExit& out) {
    if (e.hit) out = {e.at, from(e.normal), e.facet, e.chord};
    return e.hit;
}

// The ground that the engine knows, as a function of Fledge.
struct Ground {
    GrainGroundAt at;
    void* self;

    static GrainBase ask(void* ground, int32_t u, int32_t v, float x, float y) {
        const auto& g = *static_cast<const Ground*>(ground);
        GrainBase base{{0, 0, 1}, 0, true};
        float3 normal{0, 0, 1};
        base.good = g.at(g.self, u, v, x, y, base.lift, normal);
        base.normal = flat(normal);
        return base;
    }
    GroundPicture picture() const { return {0, 0, GrainGround(at ? GrainGround_Asked : GrainGround_Flat), false}; }
    fl_fn_int_int_f32_f32__GrainBase function() { return {&ask, this}; }
};

GrainRay flat(const AnalyticSample& s) {
    return {macro::flat(s.toward), s.lattice.x, s.lattice.y, s.footprintCells, s.maxRayCells, std::bit_cast<int32_t>(s.originCell[0]),
            std::bit_cast<int32_t>(s.originCell[1])};
}

MaterialProfile material(const RayGrainProfile& g) {
    MaterialProfile p;
    p.mode = MaterialMode::Granular;
    p.maxDetail = 3;
    p.grain = g.grain;
    p.density = g.density;
    p.maxDisplacementMetres = g.grain.maxHeight;
    return p;
}

} // namespace

float analyticRandom(uint32_t seed, int32_t u, int32_t v, uint32_t ch) noexcept { return nemi_fdg_macro_chance(seed, u, v, int32_t(ch)); }

AnalyticGrainSite analyticGrainSite(uint32_t seed, int32_t u, int32_t v, uint8_t layout) noexcept { return placed(nemi_fdg_grain_site(layout, seed, u, v)); }

AnalyticMaterialGrain analyticMaterialGrain(const GrainProfile& p, uint32_t seed, int32_t u, int32_t v) noexcept {
    const GrainBody b = nemi_fdg_grain_body(flatGrain(p), seed, u, v);
    return {placed(b), b.radius, b.minor};
}

float reliefViewAngleFade(float cosine) noexcept { return nemi_fdg_grain_view_fade(cosine); }
float analyticGrainVisibility(float minorRadius, float footprintCells, float viewCosine, uint8_t layout, bool authoredSubstrate) noexcept {
    return nemi_fdg_grain_seen(minorRadius, footprintCells, viewCosine, layout, authoredSubstrate);
}
float denseGrainHeightScale(uint8_t layout, float3 dir, float heightCells, float substrateEnvelopeCells) noexcept {
    return nemi_fdg_grain_low_view(layout, flat(dir), heightCells, substrateEnvelopeCells);
}
float analyticGrainEdgeWeight(float chord, float minorRadius, float footprintCells) noexcept {
    return nemi_fdg_grain_edge(chord, minorRadius, footprintCells);
}

float3 analyticFacetNormal(uint32_t plane) noexcept { return from(nemi_fdg_grain_facet_normal(int32_t(plane))); }
float analyticFacetOffset(uint32_t seed, int32_t u, int32_t v, uint32_t plane) noexcept { return nemi_fdg_grain_facet_far(seed, u, v, int32_t(plane)); }
bool intersectFacetedUnitSphere(float3 q, float3 d, uint32_t seed, int32_t u, int32_t v, AnalyticFacetExit& out) noexcept {
    return took(nemi_fdg_grain_faceted_exit(flat(q), flat(d), seed, u, v), out);
}
bool intersectPoreUnitSphere(float3 q, float3 d, AnalyticFacetExit& out) noexcept { return took(nemi_fdg_grain_hollow_exit(flat(q), flat(d)), out); }
bool poreSolidInterval(float3 q, float3 d, float& lo, float& hi, bool last, bool& cavityExit) noexcept {
    const HoleSpan s = nemi_fdg_grain_without_hole(flat(q), flat(d), lo, hi, last);
    cavityExit = s.inner;
    if (s.hit) lo = s.low, hi = s.high;
    return s.hit;
}

bool compositeGrainWindow(float2 frac, float2 displacement, GrainCandidateWindow& out, float radius) noexcept {
    const CellWindow w = nemi_fdg_grain_window(frac.x, frac.y, displacement.x, displacement.y, radius);
    if (w.good) out = {w.u0, w.u1, w.v0, w.v1};
    return w.good;
}

float3 rotateGrainSupport(float3 point, float3 normal, float sign) noexcept { return from(nemi_fdg_grain_turned(flat(point), flat(normal), sign)); }

GrainSupportFrame::GrainSupportFrame(float3 normal, float radius, float height, uint8_t layout) noexcept {
    const GrainStand s = nemi_fdg_grain_stand(flat(normal), radius, height, layout);
    support = from(s.up);
    horizontal = s.wide;
    vertical = s.tall;
}
float3 GrainSupportFrame::toLocal(float3 p) const noexcept { return from(nemi_fdg_grain_into({flat(support), horizontal, vertical, true}, flat(p))); }
float3 GrainSupportFrame::toChartNormal(float3 n) const noexcept {
    return from(nemi_fdg_grain_normal_out({flat(support), horizontal, vertical, true}, flat(n)));
}

CrystalVariation crystalVariation(float a, float b) noexcept {
    const CrystalSize s = nemi_fdg_crystal_size(a, b);
    return {s.arm, s.branch};
}
float2 crystalAxis(unsigned i) noexcept {
    const vec2 a = nemi_fdg_crystal_arm(int32_t(i % 6));
    return {a.x, a.y};
}
bool intersectCrystalShape(uint8_t layout, float3 q, float3 d, float minRay, float maxRay, CrystalVariation v, bool last, CrystalInterval& out) noexcept {
    const CrystalSpan s = nemi_fdg_crystal_hit(layout, flat(q), flat(d), minRay, maxRay, {v.armLength, v.branchLength}, last);
    if (s.hit) out = {s.low, s.high, from(s.normal)};
    return s.hit;
}

AnalyticHit detail::grainsOn(const MaterialProfile& p, const AnalyticSample& s, bool composite, float substrateRayCells, float substrateFade, GrainGroundAt at,
                             void* self, bool& complete) noexcept {
    Ground ground{at, self};
    const GrainMeet m = nemi_fdg_grain_meet(flatMaterial(p), flat(s), composite, substrateRayCells, substrateFade, ground.picture(), ground.function());
    complete = m.whole;
    return hitOf(m);
}

AnalyticHit intersectAnalyticGrains(const MaterialProfile& p, const AnalyticSample& s) noexcept {
    bool complete = true;
    return detail::grainsOn(p, s, false, 0, 0, nullptr, nullptr, complete);
}

bool microShadowGrainEntry(float3 q, float3 d, float limit, uint32_t seed, int32_t u, int32_t v, uint8_t layout, float& entry, float* chord) noexcept {
    const GrainEntry e = nemi_fdg_grain_entry(layout, flat(q), flat(d), limit, seed, u, v);
    if (!e.hit) return false;
    entry = e.at;
    if (chord) *chord = e.chord;
    return true;
}

MicroShadowResult detail::shadeOn(const MaterialProfile& p, const AnalyticSample& s, const MicroShadowReceiver& r, float3 light, bool composite,
                                  float substrateFade, GrainGroundAt at, void* self) noexcept {
    Ground ground{at, self};
    const GrainShade out = nemi_fdg_grain_shade(flatMaterial(p), flat(s), r.rayCells, r.grainHit, r.cellU, r.cellV, flat(light), composite, substrateFade,
                                                ground.picture(), ground.function());
    return {out.light, uint32_t(out.cells), out.whole};
}

bool validRayGrain(const RayGrainProfile& g) noexcept { return g.grain.layoutVersion == 1 && analyticSurfaceEnabled(material(g)); }

bool prepareRayGrainAxes(float3 e1, float3 e2, const std::array<float2, 3>& uv, RayGrainAxes& out) noexcept {
    return took(nemi_fdg_grain_axes(flat(e1), flat(e2), flat(uv[0]), flat(uv[1]), flat(uv[2])), out);
}

bool rayGrainChartValid(const GiGpuBvhTri& t, const std::array<float2, 3>& uv, const RayGrainProfile& g) noexcept {
    return nemi_fdg_grain_good_triangle(flatMaterial(material(g)), flat(t.a), flat(t.b), flat(t.c), flat(uv[0]), flat(uv[1]), flat(uv[2]));
}

float rayGrainDistance(const GiGpuBvhTri& t, const std::array<float2, 3>& uv, const RayGrainProfile& g, float3 direction, float u, float v, float baseHit,
                       float limit, float2 cone) noexcept {
    return nemi_fdg_grain_distance(flatMaterial(material(g)), rayAt(t, uv, direction, u, v, baseHit, limit, cone));
}

} // namespace nemi::render::macro
