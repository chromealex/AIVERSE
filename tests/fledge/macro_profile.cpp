// What materials say about MACRO (engine/render/MacroMaterialAuthoring.h). The recorded result is that of the C++ that the Fledge code took the
// place of.
#include <array>
#include "by_order.h"
#include "engine/render/MacroMaterialAuthoring.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <limits>
using namespace nemi;
using namespace nemi::render::macro;
using std::string;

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
template <class... T> static void all(const T&... v) { (add(&v, sizeof v), ...); }
static void add(const string& s) { add(s.data(), s.size() + 1); }
static void add(const MaterialProfile& p) {
    all(p.mode, p.maxDetail, p.tileMetresU, p.tileMetresV, p.maxDisplacementMetres, p.heightTex, p.density);
    const auto& g = p.grain;
    all(g.seed, g.cellMetres, g.minDiameter, g.maxDiameter, g.maxHeight, g.minAspect, g.layoutVersion, g.microShadowStrength);
    const auto& a = p.appearance;
    all(a.strength, a.chroma, a.firstScaleMetres, a.minScaleMetres, a.persistence, a.maxOctaves, a.grainMix, a.grainTint, a.pattern,
        a.roughnessVariation, a.anisotropy, a.dielectricIor, a.diffuseCoupling);
    all(p.fineRelief.subdivisionsU, p.fineRelief.subdivisionsV, p.fineRelief.amplitudeMetres, p.fineRelief.twoSided);
    const auto& t = p.transmission;
    all(t.strength, t.ior, t.thicknessMetres, t.absorptionR, t.absorptionG, t.absorptionB);
    all(p.coating.kind, p.coating.coverage, p.coating.thicknessMetres, p.coating.scaleMetres);
}

static bool rare(uint32_t n) { return !below(n); }
static string q(const string& s) { return '"' + s + '"'; }
static string number(double low, double high) {
    if (rare(60)) return rare(2) ? "null" : q("1");
    if (rare(40)) return std::array{"-1", "1e39", "2e40", "0", "1", "3"}[below(6)];
    char text[40];
    std::snprintf(text, sizeof text, "%.*g", 3 + int(below(7)), low + (high - low) * below(1025) / 1024);
    return text;
}
static string whole(int low, int high) { return rare(40) ? (rare(2) ? "1.5" : "77") : std::to_string(low + int(below(uint32_t(high - low + 1)))); }
template <size_t N> static string one(const char* const (&from)[N]) { return q(from[below(N)]); }

struct Fields {
    string text;
    void operator()(const char* key, const string& value, uint32_t in = 2) {
        if (below(in)) return;
        text += (text.empty() ? "" : ",") + q(key) + ":" + value;
    }
    string done() {
        if (rare(80)) (*this)("typo", "1", 1);
        return rare(150) ? "7" : "{" + text + "}";
    }
};

static string profile() {
    Fields f;
    const char* const presets[] = {"sand", "stone", "wood", "brushedMetal", "polishedMetal", "glass", "concrete", "fabric", "rust", "porousStone",
                                   "porousConcrete", "leather", "snow", "packedSnow", "frost", "ice", "iceCrystals", "snowflakes", "frostedGlass",
                                   "clearGlassSlab", "clearIceSlab", "fineSand", "soil"};
    const uint32_t kind = below(3); // normal, height, granular
    f("version", rare(80) ? "2" : "1", 1);
    f("preset", rare(50) ? q("dust") : one(presets), 3);
    f("mode", rare(60) ? one({"off", "Normal"}) : rare(20) ? q("off") : rare(80) ? "1" : q(std::array{"normal", "normalHeight", "granular"}[kind]), rare(3) ? 3 : 1);
    if (!rare(20)) f("tileMetres", "[" + number(.01, 4) + "," + number(.01, 4) + (rare(60) ? ",1]" : "]"), 1);
    f("maxDisplacementMetres", number(.0001, .01), 3);
    f("maxDetail", whole(1, 3));
    f("density", number(0, 1), 3);
    if (kind == 1 || rare(12)) f("heightTexture", rare(30) ? one({"/a.png", "a//b", "..", "a:b", "a/./b", "#a", "a/", "a\\\\b", ""}) : q("textures/a.png"), 1);
    if (kind == 2 || rare(6)) {
        Fields g;
        const string seeds[] = {"5", "0", q("18446744073709551615"), q("18446744073709551616"), "18446744073709551615", "-3", "1e3", q("0x1"), q(""), "1.0", "true",
                                std::to_string(state), q(std::to_string(state))};
        g("seed", seeds[rare(3) ? below(13) : 0]);
        const int layout = 1 + int(below(10));
        g("layoutVersion", rare(30) ? whole(0, 12) : std::to_string(layout));
        g("cellMetres", number(.0004, .002), rare(4) ? 2 : 1);
        g("minDiameter", number(.0001, .0002), rare(4) ? 2 : 1);
        g("maxDiameter", number(.0002, rare(4) ? .003 : .0004), rare(4) ? 2 : 1);
        g("maxHeight", number(0, .0005));
        g("minAspect", layout == 8 || layout == 9 ? "1" : layout == 5 || layout == 6 ? number(.02, .25) : number(.01, 1), rare(4) ? 2 : 1);
        g("microShadowStrength", number(0, 1));
        f("grain", g.done(), 1);
    }
    if (rare(2)) {
        Fields a;
        a("pattern", one({"isotropic", "fibresU", "fibresV", "brushedU", "brushedV", "sedimentLight", "sedimentDark", rare(8) ? "x" : "fibresU"}));
        for (const char* key : {"strength", "chroma", "persistence", "grainMix", "grainTint", "roughnessVariation", "anisotropy", "diffuseCoupling"}) a(key, number(0, 1));
        a("firstScaleMetres", number(.0001, .01));
        a("minScaleMetres", number(1e-9, .0001));
        a("dielectricIor", number(1, 2.5));
        a("maxOctaves", whole(1, 24));
        f("appearance", a.done(), 1);
    }
    if (kind == 1 ? rare(2) : rare(40)) {
        Fields r;
        r("subdivisionsU", rare(20) ? "3" : std::array{"1", "2", "4", "8"}[below(4)]);
        r("subdivisionsV", std::array{"1", "2", "4", "8"}[below(4)]);
        r("amplitudeMetres", number(0, .0001));
        r("twoSided", rare(30) ? "1" : rare(2) ? "true" : "false");
        f("fineRelief", r.done(), 1);
    }
    if (rare(6)) {
        Fields t;
        t("strength", rare(2) ? "0" : number(0, 1));
        t("ior", number(1, 2.5));
        t("thicknessMetres", number(0, 1));
        for (const char* key : {"absorptionR", "absorptionG", "absorptionB"}) t(key, number(0, 10000));
        f("transmission", t.done(), 1);
    }
    if (rare(4)) {
        Fields c;
        c("kind", one({"none", "wet", "dust", "rust", "snow", rare(9) ? "mud" : "snow"}));
        c("coverage", number(0, 1));
        c("thicknessMetres", number(0, .05));
        c("scaleMetres", number(.0001, 1));
        f("coating", c.done(), 1);
    }
    return f.done();
}

static float edge() {
    static const float values[] = {0, 1, -1, 2.5f, .02f, .25f, .05f, 1e-5f, 1e-6f, 1e-12f, 1e4f, 1e3f, 10, std::numeric_limits<float>::infinity(),
                                   std::numeric_limits<float>::quiet_NaN(), std::numeric_limits<float>::max()};
    return values[below(16)];
}

int main(int argc, char**) {
    if (std::getenv("NEMI_TIME")) {
        const auto preset = microstructurePreset(MicrostructurePreset::Soil);
        const Json j = Json::parse(R"({"version":1,"mode":"granular","tileMetres":[1,1],"grain":{"cellMetres":0.001,"seed":4},"appearance":{"strength":1}})");
        const auto start = std::chrono::steady_clock::now();
        int good = 0;
        for (int i = 0; i < 1000000; ++i) good += validMaterialProfile(preset);
        const auto middle = std::chrono::steady_clock::now();
        MaterialProfile p;
        for (int i = 0; i < 20000; ++i) good += parseMaterialProfile(j, -1, p);
        const std::chrono::duration<double, std::nano> check = middle - start, read = std::chrono::steady_clock::now() - middle;
        std::printf("%.0f ns for a check, %.1f us to read one (%d)\n", check.count() / 1e6, read.count() / 2e7, good);
        return 0;
    }
    int read = 0, refused = 0;
    for (int i = 0; i <= int(MicrostructurePreset::Soil); ++i) add(microstructurePreset(MicrostructurePreset(i)));
    for (int n = 0; n < 40000; ++n) {
        if (argc > 1) hash = 2166136261u;
        const string text = profile();
        const Json j = Json::parse(text);
        MaterialProfile p, other;
        string error, library;
        const bool good = parseMaterialProfile(j, int(below(5)) - 1, p, &error);
        ++(good ? read : refused);
        add(p), add(error);
        validateLibraryMacroProfile(j, other, &library);
        add(other), add(library);
        for (int k = 0; good && k < 4; ++k) {
            MaterialProfile w = p;
            const float v = edge();
            float* const all[] = {&w.tileMetresU, &w.maxDisplacementMetres, &w.density, &w.grain.cellMetres, &w.grain.minDiameter, &w.grain.maxDiameter, &w.grain.maxHeight,
                                  &w.grain.minAspect, &w.grain.microShadowStrength, &w.appearance.strength, &w.appearance.firstScaleMetres, &w.appearance.minScaleMetres,
                                  &w.appearance.dielectricIor, &w.fineRelief.amplitudeMetres, &w.transmission.strength, &w.transmission.ior, &w.transmission.absorptionG,
                                  &w.coating.coverage, &w.coating.thicknessMetres, &w.coating.scaleMetres};
            *all[below(20)] = v;
            const bool ok = validMaterialProfile(w), plate = validTransmissionProfile(w.transmission), layout = validGrainLayoutShape(w.grain);
            add(&ok, 1), add(&plate, 1), add(&layout, 1);
        }
        if (argc > 1) std::printf("%d %08x %s | %s | %s\n", n, hash, text.c_str(), error.c_str(), library.c_str());
    }
    for (const char* path : {"a", "a/b.png", "", "/a", "a/", "a//b", ".", "a/..", "#a", "a\\b", "c:a", "a\nb"}) {
        const bool ok = validMacroLibraryTexturePath(path);
        add(&ok, 1);
    }
    std::printf("macro_profile: %d read, %d refused, %08x\n", read, refused, hash);
    return argc > 1 || hash == BY_ORDER(0xd10c2bf6u, 0x339e3809u) ? 0 : 1;
}
