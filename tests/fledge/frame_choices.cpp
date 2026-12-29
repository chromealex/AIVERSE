// What is chosen for a frame: the quality of a slow device, the lens of close views, squares of the screen, lamps and rooms with mirrors
// (engine/render/QualityGovernor.h, MacroFocus.h, MacroScreenTiles.h, LumaWeaveClusters.h, ReflectionProbes.h). The recorded results are those of
// the C++ before.
#include "engine/render/LumaWeaveClusters.h"
#include "engine/render/MacroFocus.h"
#include "engine/render/MacroScreenTiles.h"
#include "engine/render/QualityGovernor.h"
#include "engine/render/ReflectionProbes.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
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

// ---- Quality ----

static void quality() {
    for (int device = 0; device < 160; ++device) {
        QualityGovernor g;
        if (chance(40)) g.setMinFps(chance(20) ? odd() : real(20, 65));
        const int steps = int(below(5)) - 1;
        if (chance(60)) g.setResolutionSteps(steps);
        const int shadows = int(below(4)), lights = int(below(4)), materials = int(below(5)) - 1, pages = chance(50) ? -1 : int(below(40));
        g.reset(shadows, lights, materials, pages);
        double base = real(5, 60), gain = chance(40) ? 0 : real(0, .15);
        for (int f = 0; f < 6000; ++f) {
            if (chance(100) && below(1500) == 0) base = real(5, 60), gain = chance(40) ? 0 : real(0, .15);
            if (below(4000) == 0) g.reset(int(below(4)), 2);
            double ms = base * (1 - gain * g.netStepsDown()) * g.resolutionScale() * real(.9, 1.1);
            if (below(200) == 0) ms = 250;
            if (base > 57) ms += 230;
            const double seconds = below(500) == 0 ? 0 : ms / 1000;
            const bool changed = g.update(seconds);
            if (changed) {
                add(f), add(g.shadows()), add(g.lights()), add(g.materials()), add(g.sunVsmPageJobs()), add(g.resolutionLevel());
                add(g.stepsDown()), add(g.stepsUp()), add(g.windowMeanMs()), add(g.lastStepGainPct()), add(g.hasStepGain()), add(g.lastChangeDown());
                add(g.netNonVsmStepsDown());
            }
            if (f % 100 == 0) add(g.bestFrameMs()), add(g.windowMeanMs()), add(g.absoluteSlowMs());
        }
        g.lock();
        add(g.update(1)), add(g.locked()), add(g.minFps()), add(g.resolutionSteps());
    }
    expect("quality of a slow device", taken("quality"), 0x99a48a66);

    for (int device = 0; device < 200; ++device) {
        RtReflectionSettings s;
        s.full = chance(50);
        s.resolutionScale = real(.1, 1.2);
        s.bounces = 1 + int(below(3)), s.denoiseIterations = int(below(5)), s.samplesPerPixel = 1 + int(below(3));
        s.maxRoughness = real(.1, .9);
        s.shadowRays = chance(50);
        RtQualityGovernor g;
        g.reset(s, nemi::gfx::RayTracingTier(below(3)));
        double ms = real(1, 12);
        for (int f = 0; f < 3000; ++f) {
            if (below(400) == 0) ms = real(1, 12);
            const double now = ms * (1 - .1 * g.level()) * real(.8, 1.2);
            const bool changed = g.update(below(100) == 0 ? double(odd()) : now, 5);
            if (!changed) continue;
            const RtReflectionSettings& a = g.applied();
            add(f), add(g.level()), add(int(g.tier())), add(a.full), add(a.resolutionScale), add(a.bounces), add(a.denoiseIterations);
            add(a.samplesPerPixel), add(a.maxRoughness), add(a.shadowRays), add(g.smoothedMs()), add(g.changes());
        }
        add(g.smoothedMs()), add(g.offAt(g.level()));
    }
    expect("quality of reflections by rays", taken("rays"), 0xdbe24d18);
}

// ---- Lens ----

static MacroFocusSettings lensSettings() {
    MacroFocusSettings s = chance(50) ? MacroFocusSettings{} : automaticMacroFocusSettings();
    s.enabled = chance(95), s.autofocus = chance(70);
    if (chance(50)) s.strength = real(-.2, 1.2);
    if (chance(50)) s.maxBlurPixels = real(-1, 30);
    if (chance(50)) s.fullBlurHalfHeightMetres = real(.0001, .5);
    if (chance(50)) s.sharpRangeFraction = real(0, 1.2);
    if (chance(50)) s.minSharpRangeMetres = real(0, .01);
    if (chance(30)) s.focusDistanceMetres = real(0, 5);
    if (chance(50)) s.responseSeconds = real(0, 3);
    if (chance(50)) s.autofocusSpotPixels = real(-1, 10);
    if (chance(50)) s.bokehMode = MacroBokehMode(below(4));
    if (chance(50)) s.bokehBudget = MacroBokehBudget(below(4));
    if (chance(50)) s.bokehTargetGpuMs = real(-2, 70);
    if (chance(50)) s.focalPlaneSlope = real(-2, 2);
    if (chance(50)) s.fadeEndHalfHeightMetres = real(0, .5);
    if (chance(10)) {
        float* all[] = {&s.strength, &s.maxBlurPixels, &s.fullBlurHalfHeightMetres, &s.sharpRangeFraction, &s.minSharpRangeMetres, &s.focusDistanceMetres,
                        &s.responseSeconds, &s.autofocusSpotPixels, &s.bokehTargetGpuMs, &s.focalPlaneSlope, &s.fadeEndHalfHeightMetres};
        *all[below(11)] = odd();
    }
    return s;
}
static void lens() {
    for (int i = 0; i < 40000; ++i) {
        const MacroFocusSettings wanted = lensSettings(), s = sanitizeMacroFocusSettings(wanted);
        add(s.strength), add(s.maxBlurPixels), add(s.fullBlurHalfHeightMetres), add(s.sharpRangeFraction), add(s.minSharpRangeMetres);
        add(s.focusDistanceMetres), add(s.responseSeconds), add(s.autofocusSpotPixels), add(int(s.bokehMode)), add(int(s.bokehBudget));
        add(s.bokehTargetGpuMs), add(s.focalPlaneSlope), add(s.fadeEndHalfHeightMetres), add(s.enabled), add(s.gradualFarDefocus);
        MacroFocusFrame f;
        f.tier = uint8_t(below(5));
        f.targetDistanceMetres = chance(5) ? odd() : real(.001, chance(50) ? .3 : 10);
        f.projectionY = chance(5) ? odd() : real(.5, 60);
        f.orthographic = chance(30), f.valid = chance(95);
        const float near = chance(5) ? odd() : real(-.001, .01), far = chance(5) ? odd() : real(1, 100);
        const MacroFocusPlan p = planMacroFocus(f, wanted, near, far);
        add(p.valid), add(p.autofocus), add(p.orthographic), add(p.tier), add(p.focusDistance), add(p.projectionY), add(p.radiusCapPixels);
        add(p.fullBlurHalfHeight), add(p.sharpFraction), add(p.minSharpRange), add(p.referenceRadiusPixels), add(p.referenceSharpRange);
        add(p.fadeEndHalfHeightMetres);
        const MacroFocusAtDistance at = macroFocusAtDistance(p, chance(5) ? odd() : real(.001, 5));
        add(at.radiusPixels), add(at.sharpRange);
        const int w = int(below(8000)) - 10, h = int(below(5000)) - 10;
        const MacroBokehPlan b = planMacroBokeh(wanted, w, h, chance(50));
        add(b.tapLimit), add(b.compactSmallRadius), add(macroBokehTimingAdaptive(wanted, b)), add(macroFocusSpotRadius(wanted, w % 40, h % 40));
        const float radius = chance(5) ? odd() : real(0, 25);
        add(macroFocusBokehMiddleWeight(radius, b)), add(macroFocusBokehPixelTapLimit(radius, b, s.bokehMode)), add(macroFocusBokehExtraWeight(radius, s.bokehMode));
        add(macroFocusBokehMix(radius));
        std::array<float, 9> depth;
        for (float& d : depth) d = chance(20) ? 1 : chance(5) ? odd() : real(0, 1);
        add(macroFocusSpotDepth(depth, chance(80)));
        const double elapsed = chance(5) ? odd() : chance(5) ? 0 : real(0, .3);
        add(macroFocusHistoryContinuous(elapsed));
        const float alpha = macroFocusResponseAlpha(elapsed, s.responseSeconds);
        add(alpha);
        MacroFocusTemporalSample old;
        old.filteredDistance = chance(5) ? odd() : real(0, 5);
        old.rawDistance = real(0, 5);
        old.radiusCap = chance(5) ? odd() : real(0, 20);
        const float raw = real(0, 5), cap = real(0, 20);
        const MacroFocusTemporalSample now = filterMacroFocusSample(raw, cap, old, alpha, chance(80));
        add(now.filteredDistance), add(now.rawDistance), add(now.radiusCap), add(macroFocusProtectionDistance(now));
        const float distance = chance(5) ? odd() : real(0, 5), focus = chance(5) ? odd() : real(0, 3), sharp = chance(5) ? odd() : real(0, .5);
        add(macroFarDefocus(distance, focus, sharp, chance(50) ? 0 : real(0, 1)));
    }
    for (unsigned i = 0; i < 50; ++i) add(macroFocusDiskTap(i)[0]), add(macroFocusDiskTap(i)[1]);
    expect("lens", taken("lens"), 0xc3a0f4d7);

    MacroBokehGovernor g{};
    uint64_t number = 0;
    for (int i = 0; i < 60000; ++i) {
        if (below(300) == 0) {
            const float target = chance(5) ? odd() : real(4, 30);
            g.reset(uint8_t(12u << below(4)), target, number);
        }
        number += chance(80) ? 1 : below(4);
        const double ms = chance(3) ? double(odd()) : below(400) < 200 ? real(1, 12) : real(8, 60);
        add(g.observe(number, i % 2000 < 1000 ? ms * .3 : ms, chance(97)));
        add(g.cap), add(g.cooldown), add(double(g.lastSequence));
        const uint64_t read = below(20), done = below(30);
        add(macroBokehTimingFresh(number, read, done));
    }
    expect("samples of the lens under load", taken("governor"), 0xe549c5af);
}

// ---- Squares of the screen ----

static void put(const ScreenTile& t) { add(t.id), add(t.x), add(t.y), add(t.width), add(t.height), add(t.samplesPerAxis); }
static void put(const ScreenTilePlan& p) {
    add(p.width), add(p.height), add(double(p.sampleCount)), add(p.uniqueDemands), add(p.skippedTiles), add(p.downgradedTiles), add(p.retainedTiles);
    add(p.deferredPromotions), add(p.budgetLimited), add(double(p.tiles.size()));
    for (const ScreenTile& t : p.tiles) put(t);
}
static void tiles() {
    ScreenTilePlan plan;
    ScreenTileHistory history;
    uint64_t frame = 1;
    uint32_t w = 640, h = 360;
    for (int i = 0; i < 6000; ++i) {
        if (below(60) == 0) w = below(chance(10) ? 20000 : 2000), h = below(1200);
        frame += below(80) == 0 ? 2 : 1;
        history.begin(frame, w, h);
        const uint32_t count = screenTileColumns(w) * screenTileColumns(h);
        std::vector<ScreenTileDemand> wishes(chance(3) ? below(3000) : below(80));
        const uint32_t levels = chance(50) ? 1 : chance(80) ? 3 : 0;
        const uint32_t corner = below(std::max(1u, count));
        for (ScreenTileDemand& d : wishes) {
            d.id = chance(70) ? std::min(corner + below(30), std::max(count, 1u) - 1) : below(std::max(1u, count));
            d.priority = levels ? below(levels) : uint32_t(state >> 32u);
            d.samplesPerAxis = chance(60) ? 4 : 2;
        }
        if (!wishes.empty() && chance(3)) wishes[0].samplesPerAxis = below(6);
        if (!wishes.empty() && chance(3)) wishes[0].id = count + below(3);
        const uint64_t budget = chance(3) ? maxScreenTileSampleBudget + below(2) : below(600000);
        const uint32_t jobs = chance(3) ? maxScreenTileJobs + below(2) : below(40);
        const bool middle = chance(70), cover = chance(50);
        const bool good = planScreenTiles(w, h, wishes, budget, jobs, plan, middle ? ScreenTileOrder::CentreFirst : ScreenTileOrder::Scanline, history.preferences(),
                                          cover ? ScreenTileQualityPolicy::CoverageFirst : ScreenTileQualityPolicy::QualityFirst);
        add(good);
        put(plan);
        if (good)
            for (ScreenTile t : plan.tiles) {
                if (below(50) == 0) t.x += 1;
                add(history.encoded(t));
                if (below(50) == 0) add(history.encoded(t));
            }
        if (chance(98)) history.finish();
        for (const ScreenTilePreference& p : history.preferences()) add(p.id), add(p.rate), add(p.lowRateFrames);
        ScreenTile t;
        const uint32_t id = below(std::max(1u, count) + 5), rate = below(6);
        add(makeScreenTile(w, h, id, rate, t));
        put(t);
        add(double(screenTileCentreDistance(w, h, id)));
        const uint64_t draws = below(4000), all = below(100000);
        add(limitScreenTileReplayJobs(jobs, draws, all));
        ScreenGrid grid;
        const uint32_t each = 1u << below(3);
        if (makeTileScreenGrid(w, h, each, chance(50), grid)) {
            t.samplesPerAxis = grid.samplesPerAxis;
            add(validScreenTile(grid, t));
            uint64_t out = 7;
            const uint32_t pixel = below(1100), lane = below(18);
            add(screenTilePixelId(grid, t, pixel, out)), add(double(out));
            add(screenTileSampleId(grid, t, pixel, lane, out)), add(double(out));
        }
    }
    expect("squares of the screen", taken("tiles"), 0x43d62ac7);

    AdaptiveReplayGovernor g;
    ReplayViewScheduler turns;
    uint64_t number = 0, view = 0, fence = 1;
    for (int i = 0; i < 60000; ++i) {
        view += below(200) == 0 ? below(12) : chance(95) ? 1 : 0;
        if (below(3000) == 0) view = below(10);
        number += chance(90) ? 1 : 0;
        const double ms = chance(2) ? double(odd()) : i % 3000 < 1500 ? real(3, 14) : real(12, 40);
        const uint64_t read = 5 + below(3), done = read + below(chance(5) ? 12 : 8);
        g.observe(view, number, ms, read, done);
        if (below(2000) == 0) g.reset(number);
        const auto l = g.limits();
        add(int(l.tier)), add(l.viewJobs), add(l.submissionJobs), add(l.samplesPerPixel), add(l.timingFresh), add(l.viewGpuMs), add(double(l.sampleSequence));
        const uint32_t available = below(8), occupied = below(5), limit = below(6);
        add(limitAdaptiveScratchJobs(available, occupied, limit));
        if (chance(30)) fence += below(30) == 0 ? below(3) : 1;
        const uint64_t who = 1 + below(i % 9000 < 3000 ? 1 : i % 9000 < 6000 ? 5 : 40);
        const uint32_t wanted = below(5), stable = below(4), burst = below(5);
        const ReplayFairGrant r = turns.claim(fence, who, wanted, stable, burst);
        add(r.jobs), add(r.previousContenders), add(r.deferred), add(r.duplicate), add(r.registryFull);
        if (below(5000) == 0) turns.clear();
    }
    expect("views take turns", taken("turns"), 0x3268f698);
}
static ScreenResolveSample sample(uint32_t site) {
    ScreenResolveSample s;
    for (float& c : s.baseColor) c = real(0, 1);
    for (float& c : s.candidateColor) c = real(0, 1);
    s.owners[0] = below(3), s.owners[1] = below(2) ? 0 : below(3);
    s.owners[2] = chance(80) ? s.owners[0] : below(3), s.owners[3] = s.owners[1];
    s.depths[0] = chance(20) || !(s.owners[0] || s.owners[1]) ? 1 : real(0, 1);
    s.depths[1] = chance(70) ? s.depths[0] * real(.5, 1) : real(0, 1);
    s.depths[2] = 1, s.depths[3] = chance(80);
    s.sites[0] = site, s.sites[1] = chance(95) ? site : 0;
    s.sites[2] = s.owners[0] || s.owners[1] ? chance(80) ? 3 : 2 : 2;
    if (below(120) == 0) s.sites[2] = below(8);
    if (below(120) == 0) s.sites[3] = 1;
    if (below(120) == 0) s.depths[below(4)] = odd();
    if (below(120) == 0) s.baseColor[below(4)] = odd();
    if (below(120) == 0) s.candidateColor[below(4)] = odd();
    return s;
}
static void resolves() {
    for (int i = 0; i < 40000; ++i) {
        const uint32_t w = 1 + below(100), h = 1 + below(100), rate = 1u << below(3);
        ScreenGrid grid;
        makeTileScreenGrid(w, h, rate, true, grid);
        const uint64_t pixel = below(w * h + (chance(5) ? 5 : 0));
        ScreenResolveSample s[17];
        const uint32_t n = chance(95) ? rate * rate : below(18);
        for (uint32_t k = 0; k < n; ++k) {
            uint64_t id = 0;
            add(screenPixelSampleId(grid, pixel, k, id));
            s[k] = sample(uint32_t(id) + (below(300) == 0));
            add(validResolveBase(s[k])), add(selectResolveCandidate(s[k]));
        }
        ScreenResolvedPixel out;
        add(resolveScreenPixelAt(grid, pixel, {s, n}, out));
        for (int again = 0; again < 2; ++again) {
            for (float c : out.color) add(c);
            for (float c : out.depthRange) add(c);
            for (uint32_t m : out.masks) add(m);
            if (!again) add(resolveScreenPixel({s, n}, out));
        }
    }
    expect("samples become pixels", taken("resolve"), 0x3863302c);
}

// ---- Lamps ----

static LumaLight lamp(uint64_t key) {
    LumaLight l;
    l.key = key;
    l.kind = LumaLightKind(below(4));
    l.position.x = real(-30, 30), l.position.y = real(0, 6), l.position.z = real(-30, 30);
    const float a = real(0, 6), b = real(-1, 1), c = std::sqrt(1 - b * b);
    l.direction = {std::cos(a) * c, b, std::sin(a) * c};
    l.color.x = real(0, 2), l.color.y = real(0, 2), l.color.z = real(0, 2);
    l.radius = real(.05, 8), l.intensity = real(0, 50);
    l.cosOuter = real(-.9, .9), l.cosInner = l.cosOuter + (1 - l.cosOuter) * real(0, 1);
    l.sourceRadius = l.radius * real(0, .9), l.halfLength = real(.01, 4), l.importanceBias = real(.1, 4);
    l.castsShadows = chance(50), l.contributesToGi = chance(50);
    l.shadowMode = ShadowVisibilityMode(below(5));
    l.virtualShadowLifetime = below(3);
    return l;
}
static void put(const LumaLightBounds& b) { add(b.min), add(b.max); }
static void lamps() {
    LumaWeaveRegistry scene;
    for (int i = 0; i < 2500; ++i) {
        std::vector<LumaLight> next = scene.lights();
        if (below(40) == 0) next.clear();
        const uint32_t more = below(chance(10) ? 60 : 4);
        for (uint32_t k = 0; k < more; ++k) next.push_back(lamp(1 + below(400) + (chance(5) ? 1ull << 60u : 0)));
        if (next.size() > 150) next.resize(100);
        for (int k = 0; k < 3 && !next.empty(); ++k) {
            LumaLight& l = next[below(uint32_t(next.size()))];
            if (chance(50)) l.position.x += real(-1, 1);
            if (chance(20)) l.shadowMode = ShadowVisibilityMode(below(5));
            if (chance(20)) l = lamp(l.key);
        }
        if (chance(20) && !next.empty()) std::swap(next[0], next[below(uint32_t(next.size()))]);
        if (chance(10) && !next.empty()) {
            LumaLight& l = next[below(uint32_t(next.size()))];
            float* all[] = {&l.position.x, &l.position.z, &l.direction.y, &l.color.x, &l.color.z, &l.radius, &l.intensity, &l.cosInner, &l.cosOuter, &l.sourceRadius, &l.halfLength, &l.importanceBias};
            *all[below(12)] = odd();
            if (chance(20)) l.key = 0;
            if (chance(10)) l.shadowMode = ShadowVisibilityMode(5 + below(3));
            add(lumaValidLight(l));
            put(lumaLightBounds(l));
        }
        try {
            const LumaPublishResult r = scene.publish(next);
            add(r.changed), add(double(r.revision)), add(double(r.inserted)), add(double(r.removed)), add(double(r.updated));
            for (const LumaLightEdit& e : r.edits) add(double(e.key)), add(e.hadPrevious), add(e.hasCurrent), put(e.previous), put(e.current), add(e.affectGi);
        } catch (const std::exception& e) {
            add(double(std::strlen(e.what())));
        }
    }
    expect("lamps that changed", taken("lamps"), 0x38a8e06f);

    LumaWeaveClusters cells;
    for (int i = 0; i < 700; ++i) {
        std::vector<LumaLight> next(chance(5) ? 0 : 1 + below(chance(10) ? 500 : 60));
        for (size_t k = 0; k < next.size(); ++k) next[k] = lamp(k + 1);
        if (chance(3) && !next.empty()) next[0].position.x = 1e7f;
        scene.publish(next);
        try {
            const float wanted = chance(5) ? odd() : real(.2, 5);
            LumaClusterConfig c = lumaFitClusterConfig(scene, wanted, 1 + below(64));
            if (chance(40)) {
                c.origin.x = real(-40, 10), c.origin.y = real(-3, 3), c.origin.z = real(-40, 10);
                c.cellSize.x = real(.3, 6), c.cellSize.y = real(.3, 6), c.cellSize.z = real(.3, 6);
                c.nx = 1 + int(below(20)), c.ny = 1 + int(below(10)), c.nz = 1 + int(below(20));
                c.bounded = chance(50);
                if (chance(20)) c.maxFastReferences = 1 + below(300);
                if (chance(5)) c.cellSize.y = odd();
                if (chance(5)) c.nz = below(3) * 200;
            }
            const LumaClusterBuildStats s = cells.rebuild(scene, c);
            add(double(s.clusters)), add(double(s.sources)), add(double(s.occupied)), add(double(s.overflows)), add(double(s.references));
            add(double(s.spatialTests)), add(double(s.maxCellLights)), add(s.bounded), add(double(s.registryRevision));
            const LumaClusterCsrPacket p = cells.exportCsr(scene);
            add(p.config.origin), add(p.config.cellSize), add(p.config.nx), add(p.config.ny), add(p.config.nz), add(p.bounded);
            for (const LumaGpuClusterEntry& e : p.cells) add(e.first), add(e.count), add(e.total), add(e.flags);
            for (uint32_t id : p.indices) add(id);
            for (int k = 0; k < 20; ++k) {
                float3 at;
                at.x = real(-40, 40), at.y = real(-3, 9), at.z = real(-40, 40);
                const LumaClusterCandidates q = cells.query(at, scene);
                add(double(q.fastIndices.size())), add(q.requiresFullScan), add(q.potentialCount);
            }
        } catch (const std::exception& e) {
            add(double(std::strlen(e.what())));
        }
    }
    expect("cells of lamps", taken("cells"), 0xa0c80a95);
}

// ---- Rooms ----

static void rooms() {
    using namespace reflection_probe;
    for (int i = 0; i < 20000; ++i) {
        std::vector<ReflectionProbe> all(below(16));
        std::vector<uint8_t> baked;
        std::vector<int> places;
        for (ReflectionProbe& p : all) {
            p.id = std::to_string(below(100));
            float3 size;
            size.x = float(1 + below(4)) * 2, size.y = 3, size.z = float(1 + below(4)) * 3;
            p.boxMin.x = float(below(20)) - 10, p.boxMin.y = float(below(3)) * 3, p.boxMin.z = real(-10, 10);
            p.boxMax = p.boxMin + size;
            p.position.x = p.boxMin.x + size.x * real(-.02, 1.02), p.position.y = p.boxMin.y + 1, p.position.z = p.boxMin.z + 1;
            p.blendDistance = chance(20) ? 0 : real(0, 3);
            p.intensity = real(0, 8);
            p.resolution = 10 + int(below(510));
            p.enabled = chance(90);
            baked.push_back(chance(90));
            places.push_back(int(below(15)));
            ReflectionProbe wrong = p;
            if (below(60) == 0) wrong.boxMax.y = odd();
            if (below(60) == 0) wrong.blendDistance = odd();
            if (below(60) == 0) wrong.intensity = odd();
            add(double(validate(wrong).size()));
        }
        if (chance(5) && !baked.empty()) baked.pop_back();
        float3 eye;
        eye.x = real(-12, 12), eye.y = real(0, 9), eye.z = real(-12, 12);
        const bool some = chance(50);
        const std::vector<int> active = selectActive(all, baked, eye, some ? [](const ReflectionProbe& p) { return p.id.size() == 2; } : std::function<bool(const ReflectionProbe&)>{});
        for (int k : active) add(k);
        float u[kUniformVec4 * 4];
        packUniforms(all, active, places, int(all.size()), u);
        for (float v : u) add(v);
        for (int k = 0; k < 4; ++k) {
            float3 at, way;
            at.x = real(-12, 12), at.y = real(0, 9), at.z = real(-12, 12);
            way.x = chance(10) ? 0 : real(-1, 1), way.y = real(-1, 1), way.z = real(-1, 1);
            way = way * (1 / std::sqrt(way.x * way.x + way.y * way.y + way.z * way.z));
            const Blend b = blendAt(all, active, at);
            add(b.count), add(b.total);
            for (int j = 0; j < b.count; ++j) add(b.index[size_t(j)]), add(b.weight[size_t(j)]);
            if (all.empty()) continue;
            const ReflectionProbe& p = all[below(uint32_t(all.size()))];
            add(boxProject(p, at, way, real(-.1, 1.1))), add(weight(p, at)), add(volume(p)), add(contains(p, at));
        }
    }
    expect("rooms with mirrors", taken("rooms"), 0x7a7afb5c);
}

// ---- Speed: NEMI_TIME=1 ----

static double sink = 0;
template <class F> static void timed(const char* what, int n, F run) {
    double best = 1e30;
    for (int k = 0; k < 7; ++k) {
        const auto start = std::chrono::steady_clock::now();
        run();
        best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - start).count() / n);
    }
    std::printf("%-44s %10.1f ns\n", what, best);
}
static void times() {
    const int n = 100000;
    QualityGovernor q;
    q.reset(3, 3, 2, 32);
    timed("a frame of the quality", n, [&] { for (int i = 0; i < n; ++i) sink += q.update(.016 + (i & 7) * .0001); });
    RtQualityGovernor r;
    r.reset({}, nemi::gfx::RayTracingTier::Full);
    timed("a frame of the reflections by rays", n, [&] { for (int i = 0; i < n; ++i) sink += r.update(3.5 + (i & 7) * .1, 4); });
    MacroFocusFrame f;
    f.tier = 3, f.targetDistanceMetres = .05f, f.projectionY = 2, f.valid = true;
    const MacroFocusSettings s = automaticMacroFocusSettings();
    timed("a plan of the lens", n, [&] { for (int i = 0; i < n; ++i) f.targetDistanceMetres = .05f + float(i & 7) * .001f, sink += planMacroFocus(f, s, .001f, 100).radiusCapPixels; });
    timed("samples of the lens", n, [&] { for (int i = 0; i < n; ++i) sink += planMacroBokeh(s, 1920 + (i & 7), 1080, true).tapLimit; });
    std::vector<ScreenTileDemand> wishes(600);
    for (ScreenTileDemand& w : wishes) w.id = below(2040), w.priority = below(3), w.samplesPerAxis = 4;
    ScreenTilePlan plan;
    timed("squares of the screen, 600 ask", 400, [&] { for (int i = 0; i < 400; ++i) planScreenTiles(1920, 1080, wishes, 8000000, 3, plan, ScreenTileOrder::CentreFirst), sink += double(plan.sampleCount); });
    std::vector<ScreenTileDemand> few(wishes.begin(), wishes.begin() + 20);
    timed("squares of the screen, 20 ask", 10000, [&] { for (int i = 0; i < 10000; ++i) planScreenTiles(1920, 1080, few, 8000000, 3, plan, ScreenTileOrder::CentreFirst), sink += double(plan.sampleCount); });
    ReplayViewScheduler turns;
    uint64_t fence = 1;
    timed("the turn of a view", n, [&] { for (int i = 0; i < n; ++i) sink += turns.claim(fence += (i & 3) == 0, uint64_t(1 + (i & 3)), 3, 2, 3).jobs; });
    ScreenResolveSample samples[4];
    for (ScreenResolveSample& p : samples) p = sample(1), p.owners[0] = 1, p.sites[2] = 3, p.sites[3] = 0;
    timed("a pixel of four samples", n, [&] { ScreenResolvedPixel o; for (int i = 0; i < n; ++i) samples[0].baseColor[0] = float(i & 7) * .1f, sink += resolveScreenPixel(samples, o), sink += o.color[0]; });
    LumaWeaveRegistry scene;
    std::vector<LumaLight> next(200);
    for (size_t k = 0; k < next.size(); ++k) next[k] = lamp(k + 1);
    scene.publish(next);
    timed("200 lamps, 20 move", 2000, [&] { for (int i = 0; i < 2000; ++i) { for (size_t k = 0; k < 20; ++k) next[k * 10].position.x = float(i & 15) * .1f; sink += double(scene.publish(next).updated); } });
    LumaWeaveClusters cells;
    const LumaClusterConfig c = lumaFitClusterConfig(scene, 1);
    timed("a grid around 200 lamps", 5000, [&] { for (int i = 0; i < 5000; ++i) sink += lumaFitClusterConfig(scene, 1 + float(i & 3) * .1f).nx; });
    timed("cells of 200 lamps", 60, [&] { for (int i = 0; i < 60; ++i) sink += double(cells.rebuild(scene, c).references); });
    std::vector<ReflectionProbe> all(12);
    for (size_t k = 0; k < 12; ++k) all[k].boxMin = {float(k) * 3, 0, 0}, all[k].boxMax = {float(k) * 3 + 4, 3, 5}, all[k].position = {float(k) * 3 + 1, 1, 1};
    const std::vector<uint8_t> baked(12, 1);
    std::vector<int> active, places{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
    float u[reflection_probe::kUniformVec4 * 4];
    timed("rooms of a frame", 20000, [&] {
        for (int i = 0; i < 20000; ++i) {
            active = reflection_probe::selectActive(all, baked, {float(i & 31), 1, 2}, [](const ReflectionProbe& p) { return p.enabled; });
            reflection_probe::packUniforms(all, active, places, 12, u);
            sink += u[4];
        }
    });
}

int main() {
    if (const char* path = std::getenv("NEMI_DUMP")) dump = std::fopen(path, "w");
    if (const char* time = std::getenv("NEMI_TIME"); time && *time == '1') {
        times();
        return sink == 1.5;
    }
    quality();
    lens();
    tiles();
    resolves();
    lamps();
    rooms();
    if (dump) std::fclose(dump);
    std::puts(failed ? "FAILED" : "ok");
    return failed;
}
