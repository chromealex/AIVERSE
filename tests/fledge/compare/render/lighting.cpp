#include "engine/render/RenderLightingRuntime.h"
#include "engine/render/Math3D.h"
#if __has_include("engine/render/LumaScreen.cpp")
#define NEW 1
#include "engine/fledge/Call.h"
#include "engine/fledge/generated/nemi_fdg.h"
#include <bit>
#endif
#include <random>
using namespace nemi;
using namespace nemi::render;
static std::mt19937 r;
static uint32_t below(uint32_t n) { return uint32_t(r() % n); }
static bool one(uint32_t n) { return below(n) == 0; }
static float real(double a, double b) { return float(a + (b - a) * (double(r() >> 8) / 16777216.)); }
#ifndef NEW
static Json walls(const Json& settings, float3 center, const Lighting& environment) {
    Json cfg=settings;
    cfg.set("backend",settings["indirect"]);
    const int n=settings.getInt("probes"),layers=settings.getInt("layers");
    const float spacing=float(settings["spacing"].toDouble());
    auto xyz=[](float x,float y,float z){Json j=Json::array();for(float v:{x,y,z})j.push(Json::number(double(v),6));return j;};
    cfg.set("dimensions",xyz(float(n),float(layers),float(n)));
    cfg.set("origin",xyz(center.x-(n-1)*spacing*.5f,center.y,center.z-(n-1)*spacing*.5f));
    cfg.set("sunDirection",xyz(environment.sunDir.x,environment.sunDir.y,environment.sunDir.z));
    cfg.set("sunColor",xyz(environment.sunColor.x,environment.sunColor.y,environment.sunColor.z));
    cfg.set("sunIntensity",Json::number(double(environment.sunIntensity),6));
    cfg.set("skyColor",xyz(environment.skyColor.x,environment.skyColor.y,environment.skyColor.z));
    cfg.set("skyIntensity",Json::number(1.0,1));
    return cfg;
}
static std::string ask(int what, const std::string& a, const std::string& b, float3 center, const Lighting& e) {
    try {
        const Json j = Json::parse(a);
        switch (what) {
        case 0: return renderLightingSettings(j).dump(-1);
        case 1: return renderHybridAoSettings(j).dump(-1);
        case 2: return normalizeLocalShadowSettings(j).dump(-1);
        case 3: return patchRenderLightingSettings(j, Json::parse(b)).dump(-1);
        default: return walls(renderLightingSettings(j), center, e).dump(-1);
        }
    } catch (const std::exception& x) { return std::string("error ") + x.what(); }
}
static hybrid::SceneAoPolicy rules(const std::string& a) { try { return sceneAoPolicy(Json::parse(a)); } catch (const std::exception&) { return {}; } }
#else
using namespace nemi::fledge::detail;
static std::string ask(int what, const std::string& a, const std::string& b, float3 c, const Lighting& e) {
    const ThreadMemory memory;
    return text(nemi_fdg_light_ask(what, given(a), given(b), {c.x, c.y, c.z}, {e.sunDir.x, e.sunDir.y, e.sunDir.z}, {e.sunColor.x, e.sunColor.y, e.sunColor.z}, {e.skyColor.x, e.skyColor.y, e.skyColor.z}, e.sunIntensity));
}
static hybrid::SceneAoPolicy rules(const std::string& a) { const ThreadMemory memory; return std::bit_cast<hybrid::SceneAoPolicy>(nemi_fdg_light_rules(given(a))); }
#endif
static std::string value() {
    const char* odd[] = {"null", "true", "false", "\"off\"", "\"auto\"", "3.5", "-1", "1e3", "[]", "{}", "\"\"", "0", "0.0000001", "5000000", "1e400"};
    return odd[below(15)];
}
static std::string number(double most) { char b[40]; std::snprintf(b, 40, one(2) ? "%.0f" : "%.4f", double(real(0, most))); return b; }
static std::string corners() {
    const char* yes[] = {"certified", "customSourcesCertified", "temporal", "secondaryViews", "regionalWorld", "planetaryWorld", "reactiveTemporal", "deformedTemporal", "nativeValidation", "nativeAssist", "nativeAssistAdaptive"};
    const char* whole[] = {"divisor", "samples", "maxVisits", "triangles", "nodes", "instances", "geometryMiB", "scratchMiB", "targetMiB", "poseMiB", "traceMegaWork", "buildMegaWork", "maxPrimitives", "historyMiB", "historyMegaWork", "historyFrames", "secondaryMaxViews",
                           "regionHalfExtent", "regionHalfHeight", "nativeValidationGeometryMiB", "nativeValidationScratchMiB", "nativeValidationBuildMegaWork", "nativeValidationMegaWork"};
    const char* part[] = {"radius", "bias", "epsilon", "boundsPadding", "distanceError", "barycentricGuard", "parallelGuard", "strength", "historyWeight"};
    std::string s = "{";
    for (uint32_t i = below(6); i; --i) {
        if (s.size() > 1) s += ",";
        std::string k, v;
        switch (below(5)) {
        case 0: k = one(2) ? "mode" : "alpha", v = k == "mode" ? (one(2) ? "\"auto\"" : "\"software\"") : (one(2) ? "\"cutout\"" : one(2) ? "\"transmission\"" : "\"opaque\""); break;
        case 1: k = yes[below(11)], v = one(2) ? "true" : "false"; break;
        case 2: case 3: k = whole[below(23)], v = std::to_string(1 + below(one(3) ? 600 : 14)); break;
        default: k = part[below(9)], v = number(one(3) ? 2 : 0.01); break;
        }
        if (one(40)) v = value();
        if (one(60)) k = "other";
        s += "\"" + k + "\":" + v;
    }
    return s + "}";
}
static std::string lamps() {
    std::string s = "{";
    for (uint32_t i = below(4); i; --i) {
        if (s.size() > 1) s += ",";
        const char* m[] = {"auto", "vsm", "rayTraced", "hybrid", "off", "x"};
        std::string k, v;
        switch (below(5)) { case 0: k = "mode", v = "\"" + std::string(m[below(one(9) ? 6 : 5)]) + "\""; break; case 1: k = "certified", v = "true"; break; case 2: k = "diagnostics", v = "false"; break; case 3: k = "faceBudget", v = std::to_string(1 + below(17)); break; default: k = "pageJobs", v = std::to_string(below(34)); }
        if (one(20)) v = value();
        if (one(40)) k = "y";
        s += "\"" + k + "\":" + v;
    }
    return s + "}";
}
static std::string light() {
    if (one(40)) return value();
    std::string s = "{";
    for (uint32_t i = below(6); i; --i) {
        if (s.size() > 1) s += ",";
        const char* a[] = {"\"off\"", "\"cpu\"", "\"auto\"", "\"gpu\""}, *q[] = {"\"balanced\"", "\"high\"", "\"ultra\"", "\"exact\""};
        std::string k, v;
        switch (below(12)) {
        case 0: k = "version", v = "1"; break;
        case 1: k = "indirect", v = a[below(4)]; break;
        case 2: k = "direct", v = one(2) ? "\"luma\"" : "\"legacy\""; break;
        case 3: k = "quality", v = q[below(4)]; break;
        case 4: k = "probes", v = std::to_string(4 + below(14)); break;
        case 5: k = "layers", v = std::to_string(2 + below(8)); break;
        case 6: k = "spacing", v = number(20); break;
        case 7: k = "samples", v = std::to_string(8 + below(60)); break;
        case 8: k = "distance", v = number(260); break;
        case 9: k = "cpuBudgetMs", v = number(20); break;
        case 10: k = "hybridAo", v = corners(); break;
        default: k = "localShadows", v = lamps();
        }
        if (one(40)) v = value();
        if (one(60)) k = "other";
        s += "\"" + k + "\":" + v;
    }
    return s + "}";
}
int main(int n, char** v) {
    uint32_t good = 0, all = 0;
    for (int i = 0; i < 40000; ++i) {
        r.seed(uint32_t(i) + 7);
        const int what = i % 6;
        const std::string a = what == 1 || what == 5 ? corners() : what == 2 ? lamps() : light(), b = light();
        float3 c{real(-90, 90), real(-9, 9), real(-1e6, 1e6)};
        Lighting e;
        e.sunDir = {real(-1, 1), real(-1, 1), real(-1, 1)}, e.sunColor = {real(0, 1), real(0, 1), real(0, 1)}, e.skyColor = {real(0, 1e-5), real(0, 1), 1}, e.sunIntensity = real(0, 9);
        std::string out;
        if (what == 5) {
            const auto p = rules(a);
            float x[9] = {p.radius, p.bias, p.epsilon, p.boundsPadding, p.distanceError, p.barycentricGuard, p.parallelGuard, p.strength, p.historyWeight};
            for (float y : x) out += std::to_string(std::bit_cast<uint32_t>(y)) + " ";
            for (uint32_t y : {uint32_t(p.mode), uint32_t(p.alpha), uint32_t(p.certified), uint32_t(p.customSourcesCertified), p.divisor, p.samples, p.maxVisits, p.triangles, p.nodes, p.instances, p.geometryMiB, p.scratchMiB, p.targetMiB, p.poseMiB, p.traceMegaWork, p.buildMegaWork, p.maxPrimitives,
                 uint32_t(p.temporal), p.historyMiB, p.historyMegaWork, p.historyFrames, uint32_t(p.secondaryViews), p.secondaryMaxViews, uint32_t(p.regionalWorld), uint32_t(p.planetaryWorld), uint32_t(p.reactiveTemporal), uint32_t(p.deformedTemporal), p.regionHalfExtent, p.regionHalfHeight,
                 uint32_t(p.nativeValidation), uint32_t(p.nativeAssist), uint32_t(p.nativeAssistAdaptive), p.nativeValidationGeometryMiB, p.nativeValidationScratchMiB, p.nativeValidationBuildMegaWork, p.nativeValidationMegaWork}) out += std::to_string(y) + " ";
        } else out = ask(what, a, b, c, e);
        ++all, good += out.rfind("error", 0) != 0;
        std::printf("%d %s | %s\n", what, a.c_str(), out.c_str());
    }
    std::fprintf(stderr, "%u of %u good\n", good, all);
}
