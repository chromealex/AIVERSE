// Folders of baked light, their settings and the ground that is baked: written, read again and spoiled in many ways.
// The recorded results are those of the C++ before.
#include "engine/bake/BakeScene.h"
#include "engine/bake/CapturedBake.h"
#include "engine/bake/Half.h"
#include "engine/data/Json.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
using namespace nemi;
using namespace nemi::bake;

static uint64_t state = 1;
static uint32_t below(uint32_t n) {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return uint32_t(state % n);
}
static float between(float a, float b) { return a + (b - a) * float(below(1u << 20u)) / float(1u << 20u); }
static float3 three(float a, float b) {
    const float x = between(a, b), y = between(a, b), z = between(a, b);
    return {x, y, z};
}

static uint64_t sum = 14695981039346656037ull;
static void take(const void* from, size_t size) {
    for (size_t i = 0; i < size; ++i) sum = (sum ^ static_cast<const unsigned char*>(from)[i]) * 1099511628211ull;
}
static void number(double v) {
    if (v != v) v = 1e300;
    if (v == 0) v = 0;
    take(&v, sizeof v);
}
static void words(const std::string& s) {
    number(double(s.size()));
    take(s.data(), s.size());
}
static void three(float3 v) { number(v.x), number(v.y), number(v.z); }

static std::map<std::string, std::string> disk;
static bool readFile(const std::string& path, std::string& out) {
    const auto at = disk.find(path);
    if (at == disk.end()) return false;
    out = at->second;
    return true;
}
static bool writeFile(const std::string& path, const std::string& bytes) {
    disk[path] = bytes;
    return true;
}

static void show(const LightmapData& d) {
    number(d.version), number(d.directional), number(d.referenceDaylight), number(double(d.hash >> 32u)), number(double(uint32_t(d.hash)));
    number(double(int(d.mode))), number(d.rgbmRange), number(d.intensity);
    three(d.shadowColor);
    for (const auto& p : d.pages) {
        number(p.width), number(p.height);
        take(p.rgbm.data(), p.rgbm.size());
        take(p.mask.data(), p.mask.size());
    }
    for (const auto& [key, r] : d.regions) {
        words(hex64(key));
        number(r.page);
        for (float v : r.st) number(v);
    }
    number(d.terrain.page);
    for (float v : d.terrain.st) number(v);
    for (int i = 0; i < 2; ++i) number(d.terrain.origin[i]), number(d.terrain.extent[i]);
    three(d.probes.origin), three(d.probes.cell);
    number(d.probes.nx), number(d.probes.ny), number(d.probes.nz);
    for (float v : d.probes.coeffs) number(v);
    words(d.settingsJson), words(d.statsJson);
}

static void smallThings() {
    for (int i = 0; i < 20000; ++i) {
        const auto bits = uint32_t(below(1u << 16u) << 16u | below(1u << 16u));
        float f;
        std::memcpy(&f, &bits, 4);
        if (f == f) number(floatToHalf(f));
        const float g = between(-1e-4f, 1e-4f);
        number(floatToHalf(g));
    }
    for (uint32_t h = 0; h < 65536; ++h) number(halfToFloat(uint16_t(h)));
    for (int i = 0; i < 3000; ++i) {
        mat4 world;
        for (float& v : world.m) v = between(-300, 300);
        if (i % 5 == 0) world.m[below(16)] = float(int(below(9)) - 4) / 512.0f;
        const std::string name = i % 7 ? "models/" + std::to_string(below(100)) + (i % 3 ? ".json" : ".glb") : i % 2 ? ".json" : "";
        const uint64_t key = lightmapRegionKey(name, int(below(40)) - 2, world);
        words(hex64(key));
        words(bakeFolderFor(name));
        std::string hex = hex64(key).substr(below(17));
        if (i % 4 == 0) hex += "gG:/@`AfF"[below(9)];
        uint64_t back = 0;
        const bool good = parseHex64(hex, back);
        number(good);
        if (good) number(double(back >> 32u)), number(double(uint32_t(back)));
        const float3 sky = three(-1, 3), ground = three(-1, 3), sun = three(0, 5);
        number(LightmapData::daylight(sky, ground, sun, between(-1, 1)));
    }
    for (const char* name : {"indirect", "baked-indirect", "shadowmask", "subtractive", "", "Indirect"}) {
        BakedMode mode = BakedMode::Subtractive;
        number(parseBakedMode(name, mode));
        words(bakedModeName(mode));
    }
}

static Json odd() {
    switch (below(9)) {
        case 0: return Json::string("x");
        case 1: return Json();
        case 2: return Json::fromBool(below(2) == 0);
        case 3: return Json::array();
        case 4: return Json::object();
        case 5: return Json::number(double(between(-100, 100)), 3);
        case 6: return Json::number(int64_t(below(1u << 30u)) * int64_t(below(1u << 30u)) - (int64_t(1) << 58));
        case 7: return Json::number(int64_t(below(20)) - 4);
        default: return Json::string("subtractive");
    }
}

static void settings() {
    static const char* names[] = {"mode", "quality", "texelsPerUnit", "pageSize", "minRegion", "maxRegion", "padding", "samples", "bounces", "aoDistance", "aoStrength", "followDaylight",
        "directional", "denoise", "indirectIntensity", "maskSamples", "probeSpacing", "probeHeight", "probeSamples", "maxProbes", "threads", "seed", "rgbmRange", "other"};
    static const char* qualities[] = {"preview", "medium", "high", "best"};
    static const char* modes[] = {"indirect", "baked-indirect", "shadowmask", "subtractive", "all"};
    for (int i = 0; i < 6000; ++i) {
        Json j = Json::object();
        for (const char* name : names) {
            if (below(3)) continue;
            Json v = odd();
            if (name == names[0] && below(8)) v = Json::string(modes[below(5)]);
            else if (name == names[1] && below(8)) v = Json::string(qualities[below(4)]);
            else if (below(3)) v = below(2) ? Json::number(int64_t(below(3000))) : Json::number(double(between(0, 200)), 4);
            j.set(name, std::move(v));
        }
        BakeSettings s;
        std::string error;
        bool good = false;
        const std::string document = i == 0 ? "" : i == 1 ? "[1]" : i == 2 ? "{" : j.dump(-1);
        try { good = settingsFromJson(document, s, error); } catch (const std::exception& e) { error = e.what(); }
        number(good);
        words(error);
        if (good) words(settingsToJson(s)), number(s.threads);
    }
}

static LightmapData folder() {
    LightmapData d;
    d.directional = below(2) == 0;
    d.referenceDaylight = between(0, 3);
    d.hash = uint64_t(below(1u << 31u)) << 33u | below(1u << 31u);
    d.mode = BakedMode(below(3));
    d.rgbmRange = between(1, 60);
    d.intensity = between(0, 2);
    d.shadowColor = three(0, 1);
    const uint32_t pages = 1 + below(3);
    for (uint32_t p = 0; p < pages; ++p) {
        auto& page = d.pages.emplace_back();
        page.width = 1 + int(below(6)), page.height = 1 + int(below(6));
        page.rgbm.resize(size_t(page.width * page.height * 4));
        for (auto& v : page.rgbm) v = uint8_t(below(256));
        if (d.directional || below(2)) page.mask = page.rgbm;
    }
    for (uint32_t i = below(12); i-- > 0;) {
        LightmapRegion r;
        r.page = uint16_t(below(pages));
        for (float& v : r.st) v = between(-1, 1);
        const uint64_t key = uint64_t(below(1u << 31u)) << below(33);
        d.regions[key] = r;
    }
    if (below(2)) {
        d.terrain.page = int(below(pages));
        for (float& v : d.terrain.st) v = between(0, 1);
        for (int i = 0; i < 2; ++i) d.terrain.origin[i] = between(-50, 50), d.terrain.extent[i] = between(0, 90);
    }
    if (below(2)) {
        auto& g = d.probes;
        g.origin = three(-9, 9), g.cell = three(0, 4);
        g.nx = 1 + int(below(3)), g.ny = 1 + int(below(3)), g.nz = 1 + int(below(3));
        g.coeffs.resize(size_t(g.nx * g.ny * g.nz * 12));
        for (float& v : g.coeffs) v = between(-20, 20);
    }
    d.settingsJson = below(5) ? "{\"samples\": 3}" : "{";
    d.statsJson = "{\"pages\": 2}";
    return d;
}

// Changes one value somewhere in the document.
static Json spoiled(const Json& from, int depth) {
    if (depth == 0 || (!from.isObject() && !from.isArray()) || from.size() == 0) return odd();
    const uint32_t which = below(uint32_t(from.size()));
    uint32_t at = 0;
    if (from.isArray()) {
        Json out = Json::array();
        for (const Json& v : from.items()) out.push(at++ == which ? spoiled(v, depth - 1) : v);
        return out;
    }
    Json out = Json::object();
    const bool drop = below(4) == 0;
    for (const auto& [name, v] : from.members()) {
        if (at++ != which) out.set(name, v);
        else if (!drop) out.set(name, spoiled(v, depth - 1));
    }
    return out;
}

static Json unity(uint32_t pages) {
    Json list = Json::array();
    for (uint32_t i = below(4); i-- > 0;) {
        Json r = Json::object();
        r.set("source", Json::string("r" + std::to_string(i)));
        r.set("model", Json::string(below(9) ? "a.glb" : ""));
        r.set("node", Json::number(int64_t(below(3))));
        r.set("page", Json::number(int64_t(below(pages + (below(5) == 0)))));
        Json st = Json::array(), world = Json::array();
        st.push(Json::number(double(between(0, 0.5f)), 4)), st.push(Json::number(double(between(0, 0.5f)), 4));
        st.push(Json::number(double(between(0, 0.5f)), 4)), st.push(Json::number(double(between(0, 0.51f)), 4));
        for (int k = 0; k < 16; ++k) world.push(k % 4 == 3 ? Json::number(int64_t(k == 15)) : Json::number(double(between(-9, 9)), 3));
        r.set("scaleOffset", std::move(st));
        r.set("world", std::move(world));
        list.push(std::move(r));
    }
    return list;
}

static void folders() {
    int good = 0, all = 0;
    for (int i = 0; i < 250; ++i) {
        disk.clear();
        const LightmapData d = folder();
        std::string error;
        number(saveLightmapData("m.bake", d, writeFile, error));
        words(error);
        const std::string index = disk["m.bake/lightmap.json"];
        words(index);
        words(disk["m.bake/probes.bin"]);
        for (int k = 0; k < 40; ++k) {
            Json j = Json::parse(index);
            if (below(3) == 0) j.set("unityRenderers", unity(uint32_t(d.pages.size())));
            if (k > 1) j = spoiled(j, 1 + int(below(4)));
            disk["m.bake/lightmap.json"] = j.dump(2);
            LightmapData back;
            error.clear();
            bool read = false;
            try { read = loadLightmapData("m.bake", readFile, back, error); } catch (const std::exception& e) { error = e.what(); }
            ++all;
            good += read;
            number(read);
            words(error);
            if (read) show(back);
            LightmapData head;
            try { read = readLightmapHeader("m.bake", readFile, head, error); } catch (const std::exception& e) { read = false, error = e.what(); }
            number(read);
            words(error);
            if (read) show(head);
        }
    }
    std::printf("%d of %d spoiled folders can be read\n", good, all);
}

static void grounds() {
    int baked = 0, all = 0;
    for (int i = 0; i < 160; ++i) {
        disk.clear();
        CapturedBake in;
        in.nx = 2 + int(below(5)), in.nz = 2 + int(below(5));
        in.step = float(1 + below(4)) * 0.5f;
        in.ex = in.step * float(in.nx - 1) - (below(2) ? 0.0f : 0.1f), in.ez = in.step * float(in.nz - 1);
        in.heights.resize(size_t(in.nx * in.nz));
        for (float& v : in.heights) v = between(-1, 1);
        in.splatStrength = between(0, 1);
        for (uint32_t k = below(5); k-- > 0;) in.layers.push_back({"", between(0.2f, 3), three(0, 1)});
        in.weights.resize(in.heights.size() * 4);
        for (auto& v : in.weights) v = below(3) ? uint8_t(below(256)) : uint8_t(0);
        switch (below(30)) {
            case 0: in.nx = 1; break;
            case 1: in.step = 0; break;
            case 2: in.heights.pop_back(); break;
            case 3: in.weights.pop_back(); break;
            case 4: in.splatStrength = 1.5f; break;
            case 5: if (!in.layers.empty()) in.ez = INFINITY; break;
            case 6: if (!in.layers.empty()) in.layers.back().scale = 0; break;
            case 7: if (!in.layers.empty()) in.layers.back().tint.y = NAN; break;
            case 8: in.ex += 1; break;
            default: break;
        }
        if (!in.layers.empty() && below(2)) {   // a picture out of a baked folder
            LightmapData d;
            auto& page = d.pages.emplace_back();
            page.width = 1 + int(below(5)), page.height = 1 + int(below(5));
            page.rgbm.resize(size_t(page.width * page.height * 4));
            for (auto& v : page.rgbm) v = uint8_t(below(256));
            std::string error;
            saveLightmapData("t", d, writeFile, error);
            in.layers[0].texture = below(6) ? "t/lm0.png" : "missing.png";
        }
        in.settings.texelsPerUnit = between(0.5f, 3);
        in.settings.pageSize = 64;
        in.settings.samples = 2;
        in.settings.bounces = int(below(2));
        in.settings.maskSamples = 2;
        in.settings.probeSpacing = below(3) ? 0.0f : 2.0f;
        in.settings.probeSamples = 16;
        in.settings.threads = 1;
        in.settings.mode = BakedMode(below(3));
        in.settings.followDaylight = below(2) == 0;
        in.folder = "g.bake";
        in.force = true;
        const auto result = runCapturedBake(in, readFile, writeFile, {});
        words(result.error), words(result.warnings);
        number(double(result.hash >> 32u)), number(double(uint32_t(result.hash)));
        ++all;
        if (!result.error.empty()) continue;
        ++baked;
        LightmapData back;
        std::string error;
        number(loadLightmapData("g.bake", readFile, back, error));
        show(back);
    }
    std::printf("%d of %d grounds baked\n", baked, all);
}

int main() {
    struct Part { const char* name; void (*run)(); uint64_t expected; };
    const Part parts[] = {{"small things", smallThings, 0x4774af0abafc075b}, {"settings", settings, 0x20b3c5d545e7fbc6}, {"folders", folders, 0x6ff23ae9122dea28}, {"grounds", grounds, 0x9f0c6140a8934e46}};
    bool good = true;
    for (const Part& p : parts) {
        state = 0x9e3779b97f4a7c15ull;
        sum = 14695981039346656037ull;
        p.run();
        if (sum != p.expected) {
            std::printf("%s: %016llx\n", p.name, static_cast<unsigned long long>(sum));
            good = false;
        }
    }
    return good ? 0 : 1;
}
