// Grains, relief and light of the fine details of a surface (engine/render/Macro*.h). The recorded results are those of the C++ before.
#include "engine/render/MacroCoating.h"
#include "engine/render/MacroMicroOptics.h"
#include "engine/render/MacroMicroShadow.h"
#include "engine/render/MacroRayReliefVisibility.h"
#include "engine/render/MacroResidualReliefRay.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <memory>
#include <numbers>
using namespace nemi::render;
using namespace nemi::render::macro;

static uint64_t state = 1;
static uint32_t below(uint32_t n) {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return uint32_t(state % n);
}
static bool chance(uint32_t percent) { return below(100) < percent; }
static float real(double lo, double hi) { return float(lo + (hi - lo) * (below(1u << 24u) / double(1u << 24u))); }

static uint32_t hash = 2166136261u;
static FILE* dump;
static void add(double v) {
    if (dump) std::fprintf(dump, "%.17g\n", v);
    uint64_t bits = 0;
    if (v != 0) std::memcpy(&bits, &v, 8);
    if (v != v) bits = 1;
    for (int i = 0; i < 8; ++i) hash = (hash ^ uint32_t((bits >> (8 * i)) & 255u)) * 16777619u;
}
static void add(float3 v) { add(v.x), add(v.y), add(v.z); }
static uint32_t taken(const char* what) {
    if (dump) std::fprintf(dump, "# %s\n", what);
    const uint32_t out = hash;
    hash = 2166136261u;
    return out;
}
static int failed = 0;
static void expect(const char* what, uint32_t is, uint32_t want) {
    if (is != want) std::printf("FAIL %s: %08x, want %08x\n", what, is, want), failed = 1;
}

// ---- Materials ----

static float odd() {
    switch (below(6)) {
        case 0: return std::numeric_limits<float>::quiet_NaN();
        case 1: return std::numeric_limits<float>::infinity();
        case 2: return -real(0, 3);
        case 3: return 0;
        case 4: return real(0, 5000);
        default: return 1e30f;
    }
}
static MaterialProfile material(int spoiled) {
    MaterialProfile p = microstructurePreset(MicrostructurePreset(below(23)));
    if (chance(70)) {
        p.mode = MaterialMode(1 + below(3));
        if (chance(60)) p.mode = MaterialMode::Granular;
        p.maxDetail = uint8_t(1 + below(3));
        if (chance(70)) p.maxDetail = 3;
        p.heightTex = p.mode == MaterialMode::NormalHeight || (p.mode == MaterialMode::Granular && chance(50)) ? int(below(4)) : -1;
        p.tileMetresU = real(.01, 2);
        p.tileMetresV = chance(50) ? p.tileMetresU : real(.01, 2);
        auto& g = p.grain;
        g.layoutVersion = uint8_t(1 + below(10));
        g.seed = below(4000) * 4294967311ull;
        g.cellMetres = real(.0003, .01);
        g.maxDiameter = g.cellMetres * real(.3, g.layoutVersion == 10 ? 2 : 1);
        g.minDiameter = g.maxDiameter * real(.2, 1);
        g.minAspect = fibreLayout(g.layoutVersion) ? real(.02, .25) : crystalLayout(g.layoutVersion) ? 1.f : real(.3, 1);
        g.maxHeight = g.cellMetres * real(.05, g.layoutVersion == 10 ? 2 : .5);
        g.microShadowStrength = chance(70) ? real(0, 1) : 0.f;
        p.density = chance(50) ? 1.f : real(.2, 1);
        p.maxDisplacementMetres = g.maxHeight * real(.7, 3);
        p.transmission = {};
        p.fineRelief = {};
        if (p.mode == MaterialMode::NormalHeight && chance(50)) p.fineRelief = {uint8_t(2u << below(3)), uint8_t(1u << below(4)), p.maxDisplacementMetres * real(.05, .5), chance(50)};
        auto& a = p.appearance;
        a = {real(0, 1), real(0, 1), real(.0001, .01), real(.000001, .0001), real(0, 1), uint8_t(1 + below(24)), real(0, 1), real(0, 1), AppearancePattern(below(7)), real(0, 1),
             real(0, 1), chance(50) ? 0.f : real(1, 2.5), real(0, 1)};
        if (chance(20)) a.strength = 0;
        if (chance(20)) a.roughnessVariation = a.anisotropy = 0;
        p.coating = {};
        if (chance(50)) p.coating = {CoatingKind(below(5)), real(0, 1), real(0, .05), real(.00002, 1)};
    }
    if (int(below(100)) < spoiled) {
        float* const numbers[] = {&p.tileMetresU, &p.tileMetresV, &p.maxDisplacementMetres, &p.density, &p.grain.cellMetres, &p.grain.minDiameter, &p.grain.maxDiameter,
                                  &p.grain.maxHeight, &p.grain.minAspect, &p.grain.microShadowStrength, &p.appearance.strength, &p.appearance.firstScaleMetres,
                                  &p.appearance.roughnessVariation, &p.appearance.dielectricIor, &p.coating.coverage, &p.coating.thicknessMetres, &p.coating.scaleMetres};
        const uint32_t which = below(uint32_t(std::size(numbers)) + 3);
        if (which < std::size(numbers)) *numbers[which] = odd();
        else if (which == std::size(numbers)) p.maxDetail = uint8_t(below(5));
        else if (which == std::size(numbers) + 1) p.grain.layoutVersion = uint8_t(below(13));
        else p.heightTex = int(below(3)) - 1;
    }
    return p;
}

static void add(const AppearanceGpuParams& p) {
    for (int i = 0; i < 4; ++i) add(p.metric[i]), add(p.detail[i]), add(p.keys[i]);
}
static float3 direction(float least);

static void materials() {
    int on = 0;
    for (int i = 0; i < 6000; ++i) {
        const MaterialProfile p = material(20);
        MaterialProfile q = chance(30) ? material(0) : p;
        if (chance(50)) {
            float* const numbers[] = {&q.tileMetresU, &q.density, &q.maxDisplacementMetres, &q.grain.cellMetres, &q.appearance.chroma, &q.coating.coverage, &q.grain.minDiameter};
            *numbers[below(uint32_t(std::size(numbers)))] *= .99f;
        }
        for (const MaterialProfile* m : {&p, static_cast<const MaterialProfile*>(&q)})
            add(microfacetEnabled(*m)), add(microOpticsEnabled(*m)), add(coatingEnabled(*m)), add(appearanceEnabled(*m)), add(analyticSurfaceEnabled(*m)),
                add(heightReliefProfileEnabled(*m)), add(fusedMacroEnabled(*m));
        on += fusedMacroEnabled(p);
        add(equivalentAppearance(p, q)), add(equivalentAnalyticSurface(p, q)), add(equivalentHeightReliefProfile(p, q));
        AppearanceGpuParams look;
        add(packAppearanceGpu(p, below(5000) * 4294967311ull, look));
        add(look);
        AnalyticGpuParams grains;
        float3 eye = direction(.05f);
        if (chance(5)) eye.x = odd();
        const bool flat = chance(50);
        add(packAnalyticGpu(p, eye, flat, chance(50), grains));
        add(grains.appearance);
        for (int k = 0; k < 4; ++k) add(grains.grain[k]), add(grains.shape[k]), add(grains.view[k]), add(grains.pigment[k]);
        TransmissionGpuParams plate;
        add(packTransmissionGpu(p, flat, plate));
        for (int k = 0; k < 4; ++k) add(plate.layer[k]), add(plate.absorption[k]);
        const float x = chance(20) ? odd() : real(-.5, 3), small = real(0, .06);
        add(microfacetStrengthByte(x)), add(microOpticsIorByte(x)), add(coatingThicknessByte(small)), add(coatingScaleByte(x));
        const uint32_t seed = appearanceSeed(p.grain.seed, below(100));
        add(seed), add(appearanceMix32(seed));
        const uint32_t u = below(1u << 31u) * 2u + 1u, v = below(100000);
        add(appearanceLatticeHash(seed, u, v, below(30)));
        add(grainAppearanceSeed(seed, int32_t(u), -int32_t(v)));
    }
    std::printf("materials: %d of 6000 are shown\n", on);
    expect("materials", taken("materials"), 0x66f3bfbfu);
}

// ---- Light ----

static float3 direction(float least) {
    const double z = std::clamp(double(real(least, 1)), -1., 1.), turn = double(real(0, 6.2831853));
    const double side = std::sqrt(std::max(0., 1 - z * z));
    return {float(side * std::cos(turn)), float(side * std::sin(turn)), float(z)};
}
static float may(float v, uint32_t percent = 3) { return chance(percent) ? odd() : v; }

static void light() {
    for (int i = 0; i < 20000; ++i) {
        const MaterialProfile p = material(0);
        AppearanceGpuParams look;
        packAppearanceGpu(p, i, look);
        const float far = chance(5) ? 1e5f : 1.f;
        const float x = may(real(-far, far)), y = may(real(-far, far)), foot = may(chance(50) ? 1e-7f : real(0, .005));
        const auto shine = evaluateMicrofacetField(look, {x, y}, foot);
        add(shine.roughnessDelta), add(shine.anisotropy);
        const float rough = may(real(0, 1.1)), strength = may(real(0, 1));
        const float by = may(real(-1.2, 1.2));
        add(refineMicrofacetRoughness(rough, by));
        const auto alpha = microfacetAlpha(rough, strength);
        add(alpha.along), add(alpha.across);
        const float3 h = direction(-.1f), l = direction(-.1f), v = direction(-.1f);
        const float d = real(0, 20), seen = real(0, 1);
        add(microfacetDirectLobe(d, seen, rough, strength, h, l, v));
        const float from = may(real(1, 2.5)), to = chance(10) ? from : may(real(1, 2.5)), c = may(real(-.1, 1.1));
        const auto face = dielectricInterface(from, to, c);
        add(face.valid), add(face.totalInternalReflection), add(face.reflectance), add(face.transmittedCosine);
        add(dielectricF0(from));
        const float each = may(real(0, 100)), metres = may(real(0, .1));
        add(dielectricAbsorption(each, metres));
        const auto optics = evaluateMicroOpticsField(look, {x, y}, foot);
        add(optics.ior), add(optics.iorWeight), add(optics.diffuseWeight), add(microOpticsF0(optics));
        const float metal = real(0, 1);
        add(microOpticsFresnel(seen, optics, c, metal)), add(microOpticsDiffuse(optics, c, h.z));
        TransmissionProfile t{real(0, 1), may(real(1, 2.5)), may(real(0, 1)), real(0, 100), real(0, 100), may(real(0, 100))};
        const float3 n = direction(-1), way = chance(70) ? n * -1.f : direction(-1);
        const auto slab = evaluateSlabOptics(t, way, n);
        add(slab.valid), add(slab.offset), add(slab.exitOffset), add(slab.transmittance), add(slab.reflectance), add(slab.pathMetres);
        const auto coat = evaluateCoatingField(look, {x, y}, foot);
        add(double(coat.kind)), add(coat.coverage), add(coat.weight);
        const float3 colour{real(0, 1), real(0, 1), real(0, 1)};
        const auto s = applyCoating({colour, rough, metal}, coat);
        add(s.baseLinear), add(s.roughness), add(s.metallic);
    }
    expect("light", taken("light"), 0x9b500383u);
}

// ---- Bodies of grains ----

static float3 point(float size) {
    float3 p;
    p.x = real(-size, size), p.y = real(-size, size), p.z = real(-size, size);
    if (chance(5)) p.x = 0;
    if (chance(5)) p.y = 0;
    if (chance(5)) p.z = 0;
    if (chance(1)) p.x = odd();
    return p;
}

static void bodies() {
    int hits = 0;
    for (int i = 0; i < 40000; ++i) {
        const uint32_t seed = below(1u << 30u) * 3u;
        const int32_t u = int32_t(below(2000)) - 1000, v = chance(50) ? int32_t(below(1u << 31u)) : -int32_t(below(1u << 31u));
        add(analyticRandom(seed, u, v, below(14)));
        const uint8_t layout = uint8_t(1 + below(10));
        const auto site = analyticGrainSite(seed, u, v, layout);
        add(site.jitter.x), add(site.jitter.y), add(site.axis.x), add(site.axis.y), add(site.heightScale);
        const MaterialProfile p = material(0);
        const auto g = analyticMaterialGrain(p.grain, seed, u, v);
        add(g.site.jitter.x), add(g.site.jitter.y), add(g.site.axis.x), add(g.site.axis.y), add(g.site.heightScale), add(g.radius), add(g.minorRadius);
        const float radius = may(real(0, 1), 1), foot = may(real(0, .3), 1), cosine = real(0, 1), tall = real(0, 1);
        add(reliefViewAngleFade(cosine));
        add(analyticGrainVisibility(radius, foot, cosine, layout, chance(50)));
        const float3 way = direction(.01f);
        const float relief = chance(50) ? 0.f : real(0, 5);
        add(denseGrainHeightScale(layout, way, tall, relief));
        add(analyticGrainEdgeWeight(tall, radius, foot));
        const uint32_t plane = below(5);
        add(analyticFacetNormal(plane)), add(analyticFacetOffset(seed, u, v, plane));
        const float3 q = point(1.3f), d = point(1.5f);
        AnalyticFacetExit e;
        hits += intersectFacetedUnitSphere(q, d, seed, u, v, e);
        add(e.ray), add(e.gradient), add(e.facet), add(e.chord);
        hits += intersectPoreUnitSphere(q, d, e);
        add(e.ray), add(e.gradient), add(e.facet), add(e.chord);
        float lo = real(-1, .5), hi = real(-.5, 2);
        const bool last = chance(50);
        bool inner = false;
        if (poreSolidInterval(q, d, lo, hi, last, inner)) add(lo), add(hi), add(inner);
        else add(-1);
        const float limit = may(real(0, 3), 1);
        float entry = 0, chord = 0;
        hits += microShadowGrainEntry(q, d, limit, seed, u, v, layout, entry, &chord);
        add(entry), add(chord);
        GrainCandidateWindow w;
        const float fx = may(real(0, 1), 1), fy = real(0, 1), dx = real(-5, 5), dy = may(real(-5, 5), 1), r = real(0, 1);
        add(compositeGrainWindow({fx, fy}, {dx, dy}, w, r));
        add(w.minU), add(w.maxU), add(w.minV), add(w.maxV);
        const float3 normal = direction(chance(10) ? -1.f : .1f);
        add(rotateGrainSupport(q, normal.z > -.9f ? normal : float3{0, 0, 1}, last ? 1.f : -1.f));
        const float wide = real(.01, 1), high = real(.01, 1);
        const GrainSupportFrame frame(normal, wide, high, layout);
        add(frame.support), add(frame.horizontal), add(frame.vertical), add(frame.toLocal(q)), add(frame.toChartNormal(normal));
        const float a = real(-.1, 1.1), b = real(-.1, 1.1);
        const auto size = crystalVariation(a, b);
        add(size.armLength), add(size.branchLength), add(crystalAxis(uint32_t(i)).x), add(crystalAxis(uint32_t(i)).y);
        CrystalInterval c;
        const float3 cq{q.x, q.y, real(-.5, 1.5)};
        const uint8_t shape = chance(5) ? layout : uint8_t(8 + below(2));
        const float nearest = chance(50) ? 0.f : -5.f, most = chance(20) ? limit : 1e20f;
        const bool met = intersectCrystalShape(shape, cq, d, nearest, most, size, last, c);
        hits += met;
        add(met), add(c.lo), add(c.hi), add(c.exitNormal);
    }
    std::printf("bodies: %d of 160000 rays hit\n", hits);
    expect("bodies", taken("bodies"), 0x91e66657u);
}

// ---- Rays ----

static AnalyticSample sample() {
    AnalyticSample s;
    const double far = chance(80) ? 50. : 1.1e6;
    s.lattice = {real(-far, far), real(-far, far)};
    if (chance(10)) s.lattice.x = std::floor(s.lattice.x);
    s.toward = chance(50) ? direction(.6f) : direction(.01f);
    s.footprintCells = chance(80) ? real(0, .05) : real(0, 1);
    s.maxRayCells = chance(70) ? 1e6f : real(0, 1);
    if (chance(30)) s.originCell = {below(1u << 31u) * 2u, 4294967290u + below(6)};
    if (chance(3)) s.lattice.y = odd();
    if (chance(3)) s.footprintCells = odd();
    if (chance(3)) s.maxRayCells = odd();
    if (chance(3)) s.toward.z = odd();
    return s;
}
static void add(const AnalyticHit& h) {
    add(h.hit), add(h.rayCells), add(h.normal), add(h.visibility), add(h.cellU), add(h.cellV), add(h.localMetres.x), add(h.localMetres.y), add(h.localFootprintMetres);
}

static int grainHits = 0;
static void grainRays() {
    for (int i = 0; i < 40000; ++i) {
        const MaterialProfile p = material(3);
        const AnalyticSample s = sample();
        AnalyticHit h = intersectAnalyticGrains(p, s);
        add(h);
        grainHits += h.hit;
        const float limit = p.maxDisplacementMetres / p.grain.cellMetres, lift = real(-1, 1) * limit, tilt = real(0, .8);
        const float under = chance(50) ? 0.f : real(0, 1) * limit, fade = may(real(0, 1), 2);
        const bool together = chance(80), lost = chance(3);
        const auto ground = [&](int32_t u, int32_t v, float x, float y, float& height) {
            height = lift * (float(u & 1) + x) * .5f;
            return !(lost && (v & 3) == 0 && y > .3f);
        };
        const auto slope = [&](int32_t u, int32_t v, float x, float y, float& height, float3& normal) {
            normal = normalize(float3{tilt * (x - .5f), tilt * float(v & 1), 1});
            return ground(u, v, x, y, height);
        };
        bool complete = false;
        const bool leans = chance(60);
        h = leans ? intersectAnalyticGrainsAnchored(p, s, together, under, fade, slope, complete) : intersectAnalyticGrainsAnchored(p, s, together, under, fade, ground, complete);
        add(h), add(complete);
        grainHits += h.hit;
        const MicroShadowReceiver at{may(h.rayCells, 2), h.hit, h.cellU, h.cellV};
        const float strong = real(.5, 2);
        const float3 sun = direction(.05f) * strong;
        const auto a = evaluateStandaloneMicroShadow(p, s, at, sun);
        add(a.visibility), add(a.candidates), add(a.complete);
        const auto b = leans ? evaluateMicroShadow(p, s, at, sun, together, fade, slope) : evaluateMicroShadow(p, s, at, sun, together, fade, ground);
        add(b.visibility), add(b.candidates), add(b.complete);
    }
    std::printf("grains: %d of 80000 rays hit\n", grainHits);
    expect("grains", taken("grains"), 0x3713c1c2u);
}

static NormalHeightTile tile(const MaterialProfile& p) {
    NormalHeightTile t;
    t.width = 2u + below(chance(50) ? 6 : 60);
    t.height = 2u + below(chance(50) ? 6 : 60);
    t.explicitHeight = p.heightTex >= 0;
    t.heights.resize(size_t(t.width) * t.height);
    t.normals.resize(t.heights.size());
    const float a = real(0, 6), scale = real(.1, 1) * p.maxDisplacementMetres;
    for (size_t i = 0; i < t.heights.size(); ++i) {
        const float x = float(i % t.width) / float(t.width), y = float(i / t.width) / float(t.height);
        t.heights[i] = scale * float(std::sin(6.2831853 * x + a) * std::cos(12.566371 * y)) * (chance(5) ? .1f : 1.f);
        t.normals[i] = direction(.5f);
    }
    if (chance(3)) t.heights[below(uint32_t(t.heights.size()))] = odd();
    if (chance(2)) t.heights.pop_back();
    if (chance(2)) t.explicitHeight = !t.explicitHeight;
    return t;
}
static void add(const ReliefRayHit& h) { add(h.rayMetres), add(h.u), add(h.v), add(h.geometricNormal), add(h.visibility), add(h.visitedCells); }

static void reliefRays() {
    int hits = 0, both = 0;
    for (int i = 0; i < 4000; ++i) {
        const MaterialProfile p = material(3);
        const NormalHeightTile t = tile(p);
        for (int k = 0; k < 10; ++k) {
            ReliefRay r;
            const double far = chance(80) ? 2. : 1e5;
            r.u = chance(10) ? double(below(5)) : double(real(-far, far));
            r.v = double(real(-far, far));
            r.toward = chance(50) ? direction(.6f) : direction(.01f);
            if (chance(5)) r.toward = {0, 0, 1};
            if (chance(5)) r.toward = {.6f, 0, .8f};
            const double pitch = p.tileMetresU / t.width;
            r.footprintMetres = chance(70) ? pitch * double(real(0, .3)) : pitch * double(real(0, 2));
            r.maxRayMetres = chance(60) ? 1e6 : p.maxDisplacementMetres * double(real(0, 2));
            r.maxCells = chance(80) ? 64 : below(10);
            if (chance(2)) r.u = double(odd());
            if (chance(2)) r.footprintMetres = double(odd());
            if (chance(2)) r.toward.x = odd();
            ReliefRayHit h;
            h.rayMetres = 7;
            const auto status = intersectContinuousRelief(p, t, r, h, chance(50) ? 0. : double(p.grain.cellMetres));
            add(double(status)), add(h);
            hits += status == ReliefRayStatus::Hit;
            const auto c = intersectCompositeRelief(p, t, r);
            add(double(c.surface)), add(double(c.substrateStatus)), add(c.substrate), add(c.grain), add(c.grainBudgetLimited), add(c.rayMetres);
            both += c.surface == CompositeSurface::Grain;
        }
    }
    std::printf("relief: %d of 40000 rays hit, %d of 40000 a grain on it\n", hits, both);
    expect("relief", taken("relief"), 0x90837ed1u);
}

static void triangles() {
    int hits = 0, good = 0;
    for (int i = 0; i < 4000; ++i) {
        MaterialProfile p = material(3);
        if (chance(60)) p.grain.layoutVersion = 1;
        if (chance(80)) p.fineRelief = {};
        RayReliefSource source{p, std::make_shared<NormalHeightTile>(tile(p)), chance(50) ? RayReliefMode::Continuous : RayReliefMode::Composite};
        add(validRayReliefSource(source)), add(rayReliefPadding(source));
        const auto g = rayGrainProfile(p);
        add(validRayGrain(g)), add(rayGrainPadding(g));
        for (int k = 0; k < 6; ++k) {
            const float3 n = direction(-1), side = normalize(cross(n, std::abs(n.x) > .5f ? float3{0, 1, 0} : float3{1, 0, 0})), up = cross(n, side);
            const float3 from = point(3);
            std::array<float2, 3> metric, uv;
            std::array<float3, 3> at;
            const float stretch = chance(80) ? 1.f : real(.95, 1.05);
            for (size_t c = 0; c < 3; ++c) {
                const float x = real(-.1, .1), y = real(-.1, .1);
                metric[c] = {x + 1, y - 2};
                at[c] = from + side * (x * stretch) + up * y;
                uv[c] = {metric[c].x / p.tileMetresU, metric[c].y / p.tileMetresV};
            }
            if (chance(3)) metric[1].x = odd();
            if (chance(3)) uv[2].y = odd();
            GiGpuBvhTri t;
            t.a = {at[0].x, at[0].y, at[0].z, 0}, t.b = {at[1].x, at[1].y, at[1].z, 0}, t.c = {at[2].x, at[2].y, at[2].z, 0};
            RayGrainAxes axes{{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
            add(prepareRayGrainAxes(at[1] - at[0], at[2] - at[0], metric, axes)), add(axes.u), add(axes.v), add(axes.n);
            add(rayGrainChartValid(t, metric, g)), add(rayReliefChartValid(t, uv, source));
            good += rayGrainChartValid(t, metric, g);
            const float3 face = normalize(cross(at[1] - at[0], at[2] - at[0])), d = direction(.5f);
            const float3 way = (side * d.x + up * d.y + face * d.z) * -1.f;
            const float u = real(0, .5), v = real(0, .5), hit = real(.01, 3), limit = hit * real(1, 2);
            const float2 cone{real(0, .00001), real(0, .0001)};
            const float a = rayGrainDistance(t, metric, g, way, u, v, hit, limit, cone), b = rayReliefDistance(t, uv, source, way, u, v, hit, limit, cone);
            hits += (a < hit) + (b < hit);
            add(a), add(b);
        }
    }
    std::printf("triangles: %d of 24000 have grains, %d of 48000 rays are shorter\n", good, hits);
    expect("triangles", taken("triangles"), 0xfba570a2u);
}

static void fields() {
    int met[4]{};
    for (int i = 0; i < 20000; ++i) {
        const auto wide = [](double lo, double hi) { return double(real(lo, hi)); };
        CombinedReliefRay r;
        r.amplitude = wide(.001, .05);
        r.slope = wide(0, chance(50) ? .3 : 5);
        r.rise = wide(.1, 1);
        r.travelRate = wide(0, 1);
        r.maxRay = chance(80) ? wide(.5, 5) : wide(0, .1);
        const double error = chance(50) ? 0 : wide(0, 1e-6), a = wide(.2, 1) * r.amplitude, b = wide(0, 200), c = wide(0, 6);
        if (chance(2)) r.slope = double(odd());
        if (chance(2)) r.maxRay = double(odd());
        if (chance(2)) r.rise = double(odd());
        const bool hole = chance(3);
        const auto height = [&](double t) { return hole && t > .01 ? std::numeric_limits<double>::quiet_NaN() : a * std::sin(b * t + c); };
        CombinedReliefInterval one{-1};
        add(prepareCombinedReliefRay(r, one)), add(one.limit);
        BoundedReliefSearchParams s{-1, -1, -1, -1};
        add(prepareBoundedReliefSearch(r, error, s)), add(s.limit), add(s.lipschitz), add(s.error), add(s.tolerance);
        CombinedReliefIntersection hit{-1, -1};
        add(double(intersectCombinedRelief(r, height, hit))), add(hit.distance), add(hit.upper);
        const auto end = intersectBoundedCombinedRelief(r, height, hit, error);
        ++met[int(end)];
        add(double(end)), add(hit.distance), add(hit.upper);
        add(double(searchBoundedRelief(s, [&](double t) { return height(t) - r.rise * t; }, hit))), add(hit.distance), add(hit.upper);
        ResidualReliefRay q{r.amplitude, r.slope, wide(0, 1.05), wide(.01, 1), wide(-1, 1) * r.amplitude, wide(-.05, .05), r.rise, r.travelRate, r.maxRay, error, wide(.01, 1)};
        if (chance(2)) q.fade = double(odd());
        CombinedReliefRay f{-1, -1, -1, -1, -1};
        add(prepareResidualReliefField(q, f)), add(prepareResidualReliefRay(q, f)), add(f.amplitude), add(f.slope), add(f.rise), add(f.maxRay);
        add(double(intersectResidualRelief(q, height, hit))), add(hit.distance);
        add(double(intersectBoundedResidualRelief(q, height, hit, error))), add(hit.distance);
    }
    std::printf("fields: %d not looked at, %d not sure, %d missed, %d hit\n", met[0], met[1], met[2], met[3]);
    expect("fields", taken("fields"), 0x52f2637cu);
}

// ---- Times ----

static double sink = 0;
template <class F> static void timed(const char* what, int each, F&& f) {
    double best = 1e30;
    for (int round = 0; round < 7; ++round) {
        const auto from = std::chrono::steady_clock::now();
        f();
        best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - from).count() / each);
    }
    std::printf("%-46s %10.1f ns\n", what, best);
}

static MaterialProfile plain(int layout) {
    MaterialProfile p;
    p.mode = MaterialMode::Granular;
    p.heightTex = 0;
    p.grain.layoutVersion = uint8_t(layout);
    p.grain.minAspect = crystalLayout(uint8_t(layout)) ? 1.f : fibreLayout(uint8_t(layout)) ? .2f : .65f;
    p.grain.microShadowStrength = 1;
    p.maxDisplacementMetres = .0003f;
    p.tileMetresU = p.tileMetresV = .05f;
    p.appearance = {.5f, .5f, .002f, 1e-6f, .7f, 12, .5f, .5f, AppearancePattern::FibresU, .5f, .5f, 1.4f, .5f};
    p.coating = {CoatingKind::Dust, .5f, .001f, .01f};
    return p;
}

static void times() {
    constexpr int n = 20000;
    MaterialProfile off;
    const MaterialProfile one = plain(1), other = plain(2);
    timed("which parts of the shader a material needs", n * 4, [&] {
        for (int i = 0; i < n; ++i) sink += appearanceEnabled(one) + analyticSurfaceEnabled(one) + heightReliefProfileEnabled(one) + coatingEnabled(one);
    });
    timed("the same of one without MACRO", n * 4, [&] {
        for (int i = 0; i < n; ++i) sink += appearanceEnabled(off) + analyticSurfaceEnabled(off) + heightReliefProfileEnabled(off) + coatingEnabled(off);
    });
    timed("numbers for the shader", n, [&] {
        AnalyticGpuParams q;
        for (int i = 0; i < n; ++i) packAnalyticGpu(one, {0, 0, 1}, false, true, q), sink += q.grain[0];
    });
    timed("two materials alike", n, [&] {
        for (int i = 0; i < n; ++i) sink += equivalentAppearance(one, other) + equivalentAnalyticSurface(one, one) + equivalentHeightReliefProfile(one, one);
    });
    AppearanceGpuParams look;
    packAppearanceGpu(one, 1, look);
    timed("light and coat of a place", n, [&] {
        for (int i = 0; i < n; ++i) {
            const float2 at{float(i) * 1e-5f, .1f};
            sink += evaluateMicrofacetField(look, at, 1e-6f).roughnessDelta + evaluateMicroOpticsField(look, at, 1e-6f).ior + evaluateCoatingField(look, at, 1e-6f).weight;
        }
    });
    NormalHeightTile t;
    t.width = t.height = 64;
    t.explicitHeight = true;
    for (int i = 0; i < 4096; ++i) t.heights.push_back(.0001f * float(std::sin(i * .3))), t.normals.push_back({0, .1f, .995f});
    const float3 high = normalize({.2f, .1f, 1}), low = normalize({.8f, .3f, .6f});
    for (int layout : {1, 2, 4, 7, 9, 10}) {
        const MaterialProfile p = plain(layout);
        char name[64];
        std::snprintf(name, sizeof name, "ray to grains of layout %d", layout);
        timed(name, n * 2, [&] {
            for (int i = 0; i < n; ++i)
                for (const float3& way : {high, low}) sink += intersectAnalyticGrains(p, {{float(i) * .37f, float(i) * .11f}, way, .01f}).rayCells;
        });
        std::snprintf(name, sizeof name, "shade of grains of layout %d", layout);
        timed(name, n, [&] {
            for (int i = 0; i < n; ++i) sink += evaluateStandaloneMicroShadow(p, {{float(i) * .37f, float(i) * .11f}, high, .01f}, {}, low).visibility;
        });
    }
    MaterialProfile fine = plain(1);
    fine.mode = MaterialMode::NormalHeight;
    fine.fineRelief = {4, 4, .00005f, false};
    MaterialProfile coarse = fine;
    coarse.fineRelief = {};
    const auto ray = [&](int i, const float3& way) {
        ReliefRay r;
        r.u = i * .0137, r.v = i * .0071, r.toward = way, r.footprintMetres = 1e-5;
        return r;
    };
    timed("ray to heights", n * 2, [&] {
        ReliefRayHit h;
        for (int i = 0; i < n; ++i)
            for (const float3& way : {high, low}) intersectContinuousRelief(coarse, t, ray(i, way), h), sink += h.rayMetres;
    });
    timed("ray to finer heights", n * 2, [&] {
        ReliefRayHit h;
        for (int i = 0; i < n; ++i)
            for (const float3& way : {high, low}) intersectContinuousRelief(fine, t, ray(i, way), h), sink += h.rayMetres;
    });
    timed("ray to grains on heights", n * 2, [&] {
        for (int i = 0; i < n; ++i)
            for (const float3& way : {high, low}) sink += intersectCompositeRelief(one, t, ray(i, way)).rayMetres;
    });
    GiGpuBvhTri tri;
    tri.a = {0, 0, 0, 0}, tri.b = {1, 0, 0, 0}, tri.c = {0, 1, 0, 0};
    const std::array<float2, 3> metric{{{0, 0}, {1, 0}, {0, 1}}}, uv{{{0, 0}, {20, 0}, {0, 20}}};
    const auto grains = rayGrainProfile(one);
    const RayReliefSource source{coarse, std::make_shared<NormalHeightTile>(t), RayReliefMode::Continuous};
    timed("ray at a triangle with grains", n, [&] {
        for (int i = 0; i < n; ++i) sink += rayGrainDistance(tri, metric, grains, low * -1.f, float(i) * 2e-5f, .3f, 2, 3, {0, 1e-6f});
    });
    timed("ray at a triangle with heights", n, [&] {
        for (int i = 0; i < n; ++i) sink += rayReliefDistance(tri, uv, source, low * -1.f, float(i) * 2e-5f, .3f, 2, 3, {0, 1e-6f});
    });
    timed("whether a triangle can have grains", n, [&] {
        for (int i = 0; i < n; ++i) sink += rayGrainChartValid(tri, metric, grains);
    });
    timed("ray to a steady field", n, [&] {
        CombinedReliefIntersection h;
        for (int i = 0; i < n; ++i) intersectCombinedRelief({.02, .5, .8, .6, 1}, [&](double x) { return .01 + .001 * x; }, h), sink += h.distance;
    });
    timed("ray to any field", n, [&] {
        CombinedReliefIntersection h;
        for (int i = 0; i < n; ++i) intersectBoundedCombinedRelief({.02, 4, .8, .6, 1}, [&](double x) { return .015 * std::sin(x * 200); }, h, 1e-7), sink += h.distance;
    });
}

int main() {
    if (const char* path = std::getenv("NEMI_DUMP")) dump = std::fopen(path, "w");
    if (const char* time = std::getenv("NEMI_TIME"); time && *time == '1') {
        times();
        return sink == 1.5;
    }
    materials();
    light();
    bodies();
    grainRays();
    reliefRays();
    triangles();
    fields();
    if (dump) std::fclose(dump);
    std::puts(failed ? "FAILED" : "ok");
    return failed;
}
