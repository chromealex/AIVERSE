// Calls engine/fledge/macro_optics.fdg.
#include "MacroMicroOptics.h"
#include "MacroAnalytic.h"
#include "MacroCoating.h"
#include "MacroFlat.h"

namespace nemi::render::macro {
using namespace fledge::detail;
namespace {

// The bits of `features` in macro_optics.fdg.
enum Feature { Looks = 1, Shines = 2, Bends = 4, Coated = 8, Grains = 16, Relief = 32 };

bool has(const MaterialProfile& p, int what) { return p.mode != MaterialMode::Off && (nemi_fdg_macro_features(flatMaterial(p)) & what); }

vec3 flat(float3 v) { return {v.x, v.y, v.z}; }
float3 from(vec3 v) { return {v.x, v.y, v.z}; }

void take(const vec4& v, float (&out)[4]) { out[0] = v.x, out[1] = v.y, out[2] = v.z, out[3] = v.w; }

AppearanceGpuParams looks(const MacroPack& m) {
    AppearanceGpuParams p;
    take(m.metric, p.metric);
    take(m.detail, p.detail);
    p.keys[0] = uint32_t(m.seed), p.keys[1] = uint32_t(m.bands), p.keys[2] = uint32_t(m.tier), p.keys[3] = uint32_t(m.layer);
    return p;
}

::BendField flat(MicroOpticsField f) { return {f.ior, f.iorWeight, f.diffuseWeight}; }

} // namespace

uint32_t appearanceMix32(uint32_t x) noexcept { return uint32_t(nemi_fdg_macro_mix(x)); }
uint32_t appearanceSeed(uint64_t seed, uint64_t domain) noexcept { return uint32_t(nemi_fdg_macro_seed(seed, domain)); }
uint32_t appearanceLatticeHash(uint32_t seed, uint32_t u, uint32_t v, uint32_t channel) noexcept {
    return uint32_t(nemi_fdg_macro_hash(seed, u, v, channel));
}

uint32_t microfacetStrengthByte(float v) noexcept { return uint32_t(nemi_fdg_macro_byte(0, v)); }
uint32_t microOpticsIorByte(float v) noexcept { return uint32_t(nemi_fdg_macro_byte(1, v)); }
uint32_t coatingThicknessByte(float v) noexcept { return uint32_t(nemi_fdg_macro_byte(2, v)); }
uint32_t coatingScaleByte(float v) noexcept { return uint32_t(nemi_fdg_macro_byte(3, v)); }

bool microfacetEnabled(const MaterialProfile& p) noexcept { return has(p, Shines); }
bool microOpticsEnabled(const MaterialProfile& p) noexcept { return has(p, Bends); }
bool coatingEnabled(const MaterialProfile& p) noexcept { return has(p, Coated); }
bool appearanceEnabled(const MaterialProfile& p) noexcept { return has(p, Looks); }
bool analyticSurfaceEnabled(const MaterialProfile& p) noexcept { return p.mode == MaterialMode::Granular && has(p, Grains); }
bool heightReliefProfileEnabled(const MaterialProfile& p) noexcept { return has(p, Relief); }
bool fusedMacroEnabled(const MaterialProfile& p) noexcept { return has(p, Looks | Grains | Relief); }

bool equivalentAppearance(const MaterialProfile& a, const MaterialProfile& b) noexcept { return nemi_fdg_macro_same(flatMaterial(a), flatMaterial(b), 0); }
bool equivalentAnalyticSurface(const MaterialProfile& a, const MaterialProfile& b) noexcept {
    return nemi_fdg_macro_same(flatMaterial(a), flatMaterial(b), 1);
}
bool equivalentHeightReliefProfile(const MaterialProfile& a, const MaterialProfile& b) noexcept {
    return nemi_fdg_macro_same(flatMaterial(a), flatMaterial(b), 2);
}

bool packAppearanceGpu(const MaterialProfile& p, uint64_t domainKey, AppearanceGpuParams& out) noexcept {
    if (p.mode == MaterialMode::Off) return false;
    const MacroPack m = nemi_fdg_macro_pack_look(flatMaterial(p), domainKey);
    if (m.good) out = looks(m);
    return m.good;
}

bool packAnalyticGpu(const MaterialProfile& p, float3 towardCamera, bool orthographic, bool depthZeroToOne, AnalyticGpuParams& out) noexcept {
    if (p.mode != MaterialMode::Granular) return false;
    const MacroPack m = nemi_fdg_macro_pack_grains(flatMaterial(p), flat(towardCamera), orthographic, depthZeroToOne);
    if (!m.good) return false;
    out.appearance = looks(m);
    take(m.grain, out.grain);
    take(m.shape, out.shape);
    take(m.view, out.view);
    take(m.pigment, out.pigment);
    return true;
}

MicrofacetField evaluateMicrofacetField(const AppearanceGpuParams& p, float2 metres, float footprint) noexcept {
    const ShineField f = nemi_fdg_macro_shine(p.keys[0], p.keys[1], p.keys[2], p.metric[2], metres.x, metres.y, footprint);
    return {f.rougher, f.stretch};
}

float refineMicrofacetRoughness(float rough, float delta) noexcept { return nemi_fdg_macro_rougher(rough, delta); }

MicrofacetAlpha microfacetAlpha(float rough, float strength) noexcept {
    const vec2 a = nemi_fdg_macro_highlight_size(rough, strength);
    return {a.x, a.y};
}

float microfacetDirectLobe(float legacyD, float legacyVis, float rough, float strength, float3 H, float3 L, float3 V) noexcept {
    return nemi_fdg_macro_highlight(legacyD, legacyVis, rough, strength, flat(H), flat(L), flat(V));
}

DielectricInterface dielectricInterface(float etaI, float etaT, float cosine) noexcept {
    const FaceLight f = nemi_fdg_macro_face(etaI, etaT, cosine);
    return {f.good, f.whole, f.back, f.cosine};
}

float dielectricF0(float ior) noexcept { return nemi_fdg_macro_straight_back(ior); }
float dielectricAbsorption(float coefficientPerMetre, float metres) noexcept { return nemi_fdg_macro_absorbed(coefficientPerMetre, metres); }

MicroOpticsField evaluateMicroOpticsField(const AppearanceGpuParams& p, float2 metres, float footprint) noexcept {
    const ::BendField f = nemi_fdg_macro_bend_field(p.keys[2], p.metric[2], metres.x, metres.y, footprint);
    return {f.bends, f.weight, f.couple};
}

float microOpticsF0(MicroOpticsField f) noexcept { return nemi_fdg_macro_back_of(flat(f)); }
float microOpticsFresnel(float original, MicroOpticsField f, float cosine, float metallic) noexcept {
    return nemi_fdg_macro_exact_back(original, flat(f), cosine, metallic);
}
float microOpticsDiffuse(MicroOpticsField f, float ndl, float ndv) noexcept { return nemi_fdg_macro_inner_light(flat(f), ndl, ndv); }

SlabOptics evaluateSlabOptics(const TransmissionProfile& t, float3 incident, float3 normal) noexcept {
    MaterialProfile p;
    p.transmission = t;
    const PlateLight l = nemi_fdg_macro_plate(flatMaterial(p), flat(incident), flat(normal));
    return {l.good, from(l.offset), from(l.out), from(l.left), l.back, l.path};
}

bool packTransmissionGpu(const MaterialProfile& p, bool orthographic, TransmissionGpuParams& out) noexcept {
    if (!transmissionEnabled(p)) return false;
    const auto& t = p.transmission;
    out = {{t.ior, t.thicknessMetres, t.strength, orthographic ? 1.f : 0.f}, {t.absorptionR, t.absorptionG, t.absorptionB, 0.f}};
    return true;
}

CoatingField evaluateCoatingField(const AppearanceGpuParams& p, float2 metres, float footprint) noexcept {
    const CoatField f = nemi_fdg_macro_coat_field(p.keys[0], p.keys[2], p.keys[3], metres.x, metres.y, footprint);
    return {CoatingKind(f.kind), f.cover, f.weight};
}

CoatingSurface applyCoating(CoatingSurface s, CoatingField f) noexcept {
    const CoatSurface c = nemi_fdg_macro_coat({flat(s.baseLinear), s.roughness, s.metallic}, {int32_t(f.kind), f.coverage, f.weight});
    return {from(c.colour), c.rough, c.metal};
}

} // namespace nemi::render::macro
