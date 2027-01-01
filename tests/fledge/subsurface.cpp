// Light inside of things (engine/render/Subsurface.h). The recorded result is that of the C++ that the Fledge code took the place of: it must
// not change with the platform.
#include <array>
#include "by_order.h"
#include "engine/render/Subsurface.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
using namespace nemi;
using namespace nemi::render;

static uint64_t state = 1;
static uint32_t below(uint32_t most) {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return uint32_t(state % most);
}
static uint32_t hash = 2166136261u;
static void add(const void* from, size_t size) {
    for (size_t i = 0; i < size; ++i) hash = (hash ^ static_cast<const uint8_t*>(from)[i]) * 16777619u;
}
static void add(float v) { v = v == 0 ? 0 : v; add(&v, 4); }
static void add(const std::string& s) { add(s.data(), s.size() + 1); }
static void add(float3 v) { add(v.x), add(v.y), add(v.z); }
static void add(const Subsurface& s) {
    add(s.preset), add(s.color), add(s.mfp), add(s.transmissionTint);
    for (const float v : {s.strength, s.backlight, s.backlightFalloff, s.wrap, s.thinTransmission, s.thickness, s.anisotropy, s.ior, float(s.mode),
                          float(s.thicknessTex), float(s.thicknessChannel), float(s.localLights), float(s.ambientTransmission),
                          float(s.occlusionAffectsScatter)})
        add(v);
}

static float any() {
    static const float edges[] = {0, 1, -1, .5f, 255, 1e-4f, 1e-7f, 10, 64, 100, 3, .999f, std::numeric_limits<float>::infinity(),
                                  std::numeric_limits<float>::quiet_NaN()};
    return below(6) ? float(int(below(4000001)) - 800000) / float(1u << below(24)) : edges[below(14)];
}
static float some() { return float(below(4097)) / 4096; }
static std::string number() {
    static const char* odd[] = {"1e2", "-0", "4", "0.0001", "10", "1E-9", "3.4e38", "0.123456789", "64", "2"};
    if (!below(5)) return odd[below(10)];
    char text[40];
    std::snprintf(text, sizeof text, "%.*f", int(below(9)), double(below(9) ? some() : some() * 200 - 90));
    return text;
}
static std::string value(const std::string& type) {
    if (!below(25)) return "null";
    if (!below(25)) return "\"x\"";
    if (!below(25)) return "[" + number() + "]";
    if (type == "color") return below(5) ? "[" + number() + "," + number() + "," + (below(20) ? number() : "true") + "]" : number();
    if (type == "bool") return below(2) ? "true" : "false";
    if (type == "mode") return std::string("\"") + std::array{"none", "wrap", "thin", "volume", "Thin"}[below(5)] + "\"";
    if (type == "channel") return below(3) ? std::string("\"") + "rgbax"[below(5)] + "\"" : number();
    if (type == "texture") return std::array{"\"\"", "\"a.png\"", "\"none.png\"", "7"}[below(4)];
    return number();
}

int main(int argc, char**) {
    const auto names = subsurfacePresetNames();
    if (std::getenv("NEMI_TIME")) {
        const auto start = std::chrono::steady_clock::now();
        float sum = 0;
        Subsurface s = subsurfacePreset("wax");
        for (int i = 0; i < 1000000; ++i) s.strength = float(i & 7) * .1f, sum += gpuPackSubsurface(s, i & 1).v[0][3];
        const auto middle = std::chrono::steady_clock::now();
        for (int i = 0; i < 2000; ++i) sum += subsurfacePreset(names[size_t(i) % names.size()]).wrap;
        const std::chrono::duration<double, std::nano> pack = middle - start, preset = std::chrono::steady_clock::now() - middle;
        std::printf("%.0f ns for the rows, %.0f us for a preset (%g)\n", pack.count() / 1e6, preset.count() / 2e6, double(sum));
        return 0;
    }
    for (const auto& p : subsurfaceParameters()) add(std::string(p.key)), add(std::string(p.type)), add(std::string(p.description)), add(p.min), add(p.max), add(p.def);
    for (const auto& name : names) add(name), add(subsurfacePreset(name));
    int warned = 0;
    for (int n = 0; n < 20000; ++n) {
        if (argc > 1) hash = 2166136261u;
        Subsurface s = below(3) ? Subsurface{} : subsurfacePreset(names[below(uint32_t(names.size()))]);
        std::string json;
        if (!below(12)) json = below(5) ? "\"" + (below(4) ? names[below(uint32_t(names.size()))] : std::string("none")) + "\"" : value("number");
        else {
            for (const auto& p : subsurfaceParameters()) {
                if (below(3)) continue;
                const std::string type = p.type;
                if (type == "preset" && !below(2)) continue;
                json += (json.empty() ? "" : ",") + std::string("\"") + std::string(p.key) + "\":" +
                        (type == "preset" ? "\"" + (below(9) ? names[below(uint32_t(names.size()))] : std::string("none")) + "\"" : value(type));
            }
            if (!below(15)) json += std::string(json.empty() ? "" : ",") + "\"colour\":[1,1,1],\"description\":\"\\u00e9\"";
            json = "{" + json + "}";
        }
        std::string said;
        const auto warn = [&](const std::string& m) { said += m + "\n"; };
        const auto load = [&](const std::string& path) { said += path + "?\n"; return path == "a.png" ? 5 : -1; };
        add(applySubsurfaceJson(s, Json::parse(json), warn, below(3) ? SubsurfaceTextureLoader(load) : SubsurfaceTextureLoader()) ? "good" : "bad");
        warned += !said.empty();
        add(said), add(s), add(subsurfaceToJson(s).dump(-1));
        const auto rows = [&](const Subsurface& b) {
            const auto r = gpuPackSubsurface(b, int(below(5)) - 1);
            for (const auto& row : r.v)
                for (const float v : row) add(v);
        };
        rows(s);
        const bool usual = below(2);
        const auto next = [&] { return usual ? some() : any(); };
        const float thin = below(3) ? next() : 0, strength = below(3) ? next() : 0;
        const Subsurface old = legacySubsurface(thin, strength, {some(), some(), some()}, next(), below(3) ? next() : 0);
        add(old), rows(old);
        Subsurface wild = s;
        for (float* v : {&wild.color.x, &wild.mfp.y, &wild.mfp.z, &wild.strength, &wild.wrap, &wild.thickness, &wild.thinTransmission, &wild.ior, &wild.anisotropy})
            if (below(2)) *v = any();
        rows(wild);
        if (argc > 1) std::printf("%d %08x %s %s %s", n, hash, json.c_str(), subsurfaceToJson(s).dump(-1).c_str(), (said + "\n").c_str());
    }
    std::printf("subsurface: %d of 20000 with warnings, %08x\n", warned, hash);
    return argc > 1 || hash == BY_ORDER(0xa31cda27u, 0x549e2f10u) ? 0 : 1;
}
