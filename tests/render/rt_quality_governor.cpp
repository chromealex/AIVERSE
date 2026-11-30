// RT reflection quality tiers (rt/shading-complete), CPU only: device ceilings (gfx::rayTracingTierFor),
// RtQualityGovernor ladder / hysteresis / no flicker, PRISMA "quality" presets (parse, override, JSON round trip).
#include "engine/data/Json.h"
#include "engine/gfx/GpuTier.h"
#include "engine/render/PrismaData.h"
#include "engine/render/QualityGovernor.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>

using namespace aiverse;
using namespace aiverse::render;

namespace {
int g_errors = 0, g_checks = 0;
#define CHECK(c) do { ++g_checks; if (!(c)) { ++g_errors; std::printf("FAILED %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)
int feed(RtQualityGovernor& g, double ms, int samples, double budget = 16.7) {
    int changes = 0;
    for (int i = 0; i < samples; ++i) changes += g.update(ms, budget) ? 1 : 0;
    return changes;
}
} // namespace

int aiverseMain(int, char**) {
    using gfx::RayTracingTier;
    // ---- device ceilings
    CHECK(gfx::rayTracingTierFor("Apple M3 Max", true, true) == RayTracingTier::Full);
    CHECK(gfx::rayTracingTierFor("NVIDIA GeForce RTX 4070", true, true) == RayTracingTier::Full);
    CHECK(gfx::rayTracingTierFor("llvmpipe (LLVM 20.1.8, 256 bits)", true, true) == RayTracingTier::Full);
    CHECK(gfx::rayTracingTierFor("Adreno (TM) 740", true, true) == RayTracingTier::Hybrid);
    CHECK(gfx::rayTracingTierFor("Mali-G715 Immortalis", true, true) == RayTracingTier::Hybrid);
    CHECK(gfx::rayTracingTierFor("Apple A17 Pro GPU", true, true) == RayTracingTier::Hybrid);
    CHECK(gfx::rayTracingTierFor("Adreno (TM) 610", true, true) == RayTracingTier::Off);   // weak mobile (GpuTier.h)
    CHECK(gfx::rayTracingTierFor("NVIDIA GeForce RTX 4070", false, true) == RayTracingTier::Off);
    CHECK(gfx::rayTracingTierFor("NVIDIA GeForce RTX 4070", true, false) == RayTracingTier::Off);

    RtReflectionSettings ultra;
    ultra.full = true; ultra.resolutionScale = 1.0f; ultra.bounces = 3; ultra.denoiseIterations = 4;
    ultra.samplesPerPixel = 2; ultra.maxRoughness = 0.6f; ultra.shadowRays = true;

    // ---- ladder: every level keeps the earlier steps; the last one is off
    {
        RtQualityGovernor g;
        g.reset(ultra, RayTracingTier::Full);
        CHECK(g.level() == 0 && g.applied() == ultra && g.tier() == RayTracingTier::Full);
        const RtReflectionSettings s1 = g.settingsAt(1), s2 = g.settingsAt(2), s3 = g.settingsAt(3), s4 = g.settingsAt(4),
                                   s5 = g.settingsAt(5), s6 = g.settingsAt(6);
        CHECK(s1.bounces == 1 && s1.full && s1.resolutionScale == 1.0f);
        CHECK(s2.denoiseIterations == 2 && s2.samplesPerPixel == 1 && s2.bounces == 1);
        CHECK(s3.resolutionScale == 0.75f);
        CHECK(s4.maxRoughness == 0.35f && !s4.shadowRays && s4.resolutionScale == 0.75f);
        CHECK(!s5.full && s5.maxRoughness == 0.35f);
        CHECK(s6.resolutionScale == 0.25f && !s6.full);
        CHECK(g.offAt(7) && !g.offAt(6));
    }
    // ---- ceilings cap the authored tier
    {
        RtQualityGovernor g;
        g.reset(ultra, RayTracingTier::Hybrid);
        CHECK(!g.applied().full && g.tier() == RayTracingTier::Hybrid && g.applied().bounces == 3);
        g.reset(ultra, RayTracingTier::Off);
        CHECK(g.tier() == RayTracingTier::Off);
        CHECK(feed(g, 5.0, 400) == 0 && g.tier() == RayTracingTier::Off);   // never comes back on an Off device
    }
    // ---- no samples / fast frames: nothing changes (byte-identical frames without GPU timings)
    {
        RtQualityGovernor g;
        g.reset(ultra, RayTracingTier::Full);
        CHECK(feed(g, 4.0, 1000) == 0 && g.level() == 0);
        CHECK(!g.update(0.0, 16.7) && !g.update(-1.0, 16.7) && !g.update(5000.0, 16.7));   // invalid samples ignored
    }
    // ---- sustained load steps down one level at a time, at least 20 samples apart, down to SSR
    {
        RtQualityGovernor g;
        g.reset(ultra, RayTracingTier::Full);
        CHECK(feed(g, 30.0, 19) == 0);                     // 19 slow samples: still authored
        int steps = 0, lastLevel = 0, samplesSince = 19, minGap = 1 << 30;   // 19 samples since reset
        for (int i = 0; i < 400; ++i) {
            ++samplesSince;
            if (g.update(30.0, 16.7)) {
                ++steps;
                CHECK(g.level() > lastLevel);
                minGap = std::min(minGap, samplesSince);
                samplesSince = 0;
                lastLevel = g.level();
            }
        }
        std::printf("  sustained 30 ms / 16.7 ms: %d steps to level %d (tier %s), min gap %d samples\n", steps, g.level(),
                    gfx::rayTracingTierName(g.tier()), minGap);
        CHECK(g.level() == RtQualityGovernor::kLevels - 1 && g.tier() == RayTracingTier::Off);
        CHECK(minGap >= 20);
        // Load gone: steps come back (slowly), back to the authored settings.
        int ups = 0;
        for (int i = 0; i < 4000 && g.level() > 0; ++i) ups += g.update(5.0, 16.7) ? 1 : 0;
        std::printf("  load gone: %d steps up to level %d\n", ups, g.level());
        CHECK(g.level() == 0 && g.applied() == ultra);
    }
    // ---- hysteresis: a time between 65 % and 100 % of the budget never changes the level; an oscillation
    //      around the budget does not flicker (step-ups that are taken back wait longer each time)
    {
        RtQualityGovernor g;
        g.reset(ultra, RayTracingTier::Full);
        CHECK(feed(g, 14.0, 2000) == 0);
        CHECK(feed(g, 25.0, 30) == 1 && g.level() == 1);
        CHECK(feed(g, 14.0, 2000) == 0 && g.level() == 1);   // inside the band: stays
        // Load that depends on the level: level 0 costs 20 ms (over budget), level 1 costs 9 ms (fast).
        int changes = 0, last = 0, lastGap = 0;
        bool growing = true;
        for (int i = 0; i < 20000; ++i) {
            if (g.update(g.level() == 0 ? 20.0 : 9.0, 16.7)) {
                ++changes;
                if (g.level() == 0) {   // a retried step up: each one waits at least as long as the previous
                    const int gap = i - last;
                    if (gap < lastGap) growing = false;
                    lastGap = gap;
                }
                last = i;
            }
        }
        std::printf("  oscillating load (20 ms at level 0, 9 ms at level 1): %d changes in 20000 samples, last retry gap %d\n",
                    changes, lastGap);
        CHECK(changes <= 16);       // a few retries ...
        CHECK(growing);             // ... each waiting longer (x2) than the one before
        CHECK(lastGap >= 3000);
        CHECK(g.level() <= 1);
    }
    // ---- lock freezes
    {
        RtQualityGovernor g;
        g.reset(ultra, RayTracingTier::Full);
        g.lock();
        CHECK(feed(g, 40.0, 500) == 0 && g.level() == 0);
    }

    // ---- PRISMA presets
    {
        std::vector<std::string> issues;
        PrismaSettings s = parsePrisma(Json::parse(R"({"effects":[{"type":"rayTracedReflections","quality":"ultra"}]})"), Json(), &issues);
        const PrismaEffect* e = s.find(PrismaType::RayTracedReflections);
        CHECK(e && issues.empty());
        if (e) {
            CHECK(e->text == "full" && e->get("resolutionScale") == 1.0f && e->get("bounces") == 3.0f);
            CHECK(e->get("glass") > 0.5f && e->get("hitAo") > 0.5f && e->get("hitAoRays") == 2.0f && e->get("shadowRays") > 0.5f);
            CHECK(e->get("quality") == 4.0f);
            const Json j = prismaEffectJson(*e);
            CHECK(j.getStr("quality") == "ultra");
            const PrismaEffect back = parsePrismaEffect(j, true, nullptr);
            CHECK(back.text == e->text && back.values == e->values);
        }
        s = parsePrisma(Json::parse(R"({"effects":[{"type":"rayTracedReflections","quality":"low","maxRoughness":0.7,"mode":"full"}]})"),
                        Json(), &issues);
        e = s.find(PrismaType::RayTracedReflections);
        CHECK(e && e->get("resolutionScale") == 0.25f && e->get("glass") < 0.5f);
        CHECK(e && std::abs(e->get("maxRoughness") - 0.7f) < 1e-6f && e->text == "full");   // explicit keys win
        s = parsePrisma(Json::parse(R"({"effects":[{"type":"rayTracedReflections","quality":"medium"}]})"), Json(), &issues);
        e = s.find(PrismaType::RayTracedReflections);
        CHECK(e && e->text == "hybrid" && e->get("glassLayers") == 2.0f && e->get("hitAo") < 0.5f);
        s = parsePrisma(Json::parse(R"({"effects":[{"type":"rayTracedReflections","quality":"high"}]})"), Json(), &issues);
        e = s.find(PrismaType::RayTracedReflections);
        CHECK(e && e->get("bounces") == 2.0f && e->get("shadowRays") > 0.5f && e->get("hitAo") > 0.5f);
        issues.clear();
        s = parsePrisma(Json::parse(R"({"effects":[{"type":"rayTracedReflections","quality":"extreme"}]})"), Json(), &issues);
        CHECK(!issues.empty());
        // No preset: defaults unchanged (glass / AO off, adaptive on with a 16.7 ms budget, custom quality).
        s = parsePrisma(Json::parse(R"({"effects":[{"type":"rayTracedReflections"}]})"), Json(), &issues);
        e = s.find(PrismaType::RayTracedReflections);
        CHECK(e && e->get("glass") < 0.5f && e->get("hitAo") < 0.5f && e->get("quality") == 0.0f && e->get("adaptive") > 0.5f);
        CHECK(e && std::abs(e->get("gpuBudgetMs") - 16.7f) < 1e-4f && e->get("lumaLights") > 0.5f);
        CHECK(e && !prismaEffectJson(*e).has("quality"));
        int level = -1;
        CHECK(parseRtReflectionQuality("high", level) && level == 3 && std::string(rtReflectionQualityName(3)) == "high");
    }
    std::printf("rt_quality_governor: %d checks, %d failures\n", g_checks, g_errors);
    return g_errors ? 1 : 0;
}
