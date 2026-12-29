// PRISMA, the effects over a finished picture: the list of effects, how settings are read and repaired, what they cost, zones around the
// camera and the plan of the passes (engine/render/PrismaData.h, PrismaVolumes.h, PrismaVolumeData.h, PrismaRenderGraph.h). The recorded
// results are those of the C++ before.
#include "engine/render/PrismaCompositor.h"
#include "engine/render/PrismaVolumeData.h"
#include "engine/render/graph/ShaderGraph.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <stdexcept>
using namespace nemi;
using namespace nemi::render;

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
static void add(const std::string& s) {
    if (dump) std::fprintf(dump, "%s\n", s.c_str());
    for (const char c : s) hash = (hash ^ uint8_t(c)) * 16777619u;
    hash = (hash ^ 0xffu) * 16777619u;
}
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
static void add(const std::vector<std::string>& list) {
    add(double(list.size()));
    for (const auto& s : list) add(s);
}
template <size_t N> static const char* one(const char* const (&list)[N]) { return list[below(N)]; }

static const float kNan = std::numeric_limits<float>::quiet_NaN(), kInf = std::numeric_limits<float>::infinity();
static const PrismaQuality kLevels[] = {PrismaQuality::Off, PrismaQuality::Low, PrismaQuality::Medium, PrismaQuality::High};

static void add(const PrismaEffect& e) {
    add(double(e.type)), add(e.enabled), add(double(e.minQuality)), add(e.text), add(double(e.values.size()));
    for (const float v : e.values) add(v);
    add(e.shaderGraph.isNull() ? "" : e.shaderGraph.dump(-1));
}
static void add(const PrismaSettings& s) {
    add(s.enabled), add(double(s.hdr)), add(bool(s.compositor)), add(double(s.effects.size()));
    for (const auto& e : s.effects) add(e);
}

// ---- settings as an author writes them, with mistakes

static std::string numeral(double lo, double hi) {
    const uint32_t how = below(40);
    if (how == 0) return "1e30";
    if (how == 1) return "-1e30";
    if (how == 2) return "-0.0";
    if (how == 3) return std::to_string(int(below(2000)) - 1000);
    char out[40];
    const double at = how < 30 ? real(lo, hi) : real(lo - (hi - lo), hi + (hi - lo));
    std::snprintf(out, sizeof out, how % 2 ? "%.3f" : "%.7g", at);
    return out;
}
static std::string junk() { return one({"null", "true", "\"some\"", "[]", "{}", "[1, 2]", "[1, \"x\", 3]", "{\"a\": 1}", "7", "\"\"", "[0.1, 0.2, 0.3, 0.4]", "\"\\u00e9 \\\"q\\\"\""}); }
static std::string written(const PrismaParamDef& p) {
    if (chance(6)) return junk();
    const char* name = p.name;
    if (p.kind == PrismaParamKind::Bool) return chance(50) ? "true" : "false";
    if (p.kind == PrismaParamKind::Text) return std::strcmp(name, "mode") ? one({"\"luts/warm.png\"", "\"\"", "\"a\""}) : one({"\"hybrid\"", "\"full\"", "\"half\"", "\"\""});
    if (p.kind == PrismaParamKind::Number || chance(20)) return numeral(p.lo, p.hi);
    std::string out = "[";
    for (int i = 0; i < 3; ++i) out += (i ? ", " : "") + (chance(3) ? junk() : numeral(p.lo, p.hi));
    return out + "]";
}
static std::string effectText(const PrismaTypeDef& d) {
    static const std::string graph = graph::makeDefault("postfx").dump(-1);
    std::string out = "{";
    if (chance(5)) out += "\"enabled\": " + std::string(one({"true", "false", "1", "\"no\""})) + ", ";
    out += "\"type\": \"" + std::string(chance(2) ? "blom" : d.id) + "\"";
    if (d.type == PrismaType::ShaderGraph && chance(70)) out += ", \"graph\": " + (chance(70) ? graph : one({"{}", "null", "3", "{\"nodes\": []}"}));
    if (d.type == PrismaType::RayTracedReflections && chance(50)) out += std::string(", \"quality\": ") + one({"\"low\"", "\"medium\"", "\"high\"", "\"ultra\"", "0", "1", "2.4", "4", "5", "-1", "\"best\"", "true"});
    const uint32_t many = one({"\x14", "\x32", "\x5a"})[0];
    for (const auto& p : d.params) if (chance(many)) {
        const std::string value = written(p);
        out += ", \"" + std::string(p.name) + "\": " + value;
    }
    if (chance(20)) out += ", \"enabled\": " + std::string(one({"true", "false", "false", "null"}));
    if (chance(20)) out += ", \"minQuality\": " + std::string(one({"\"low\"", "\"medium\"", "\"high\"", "\"off\"", "\"top\"", "2"}));
    if (chance(6)) {
        const std::string key = one({"speed", "Intensity", "graph", ""});
        out += ", \"" + key + "\": ";
        out += junk();
    }
    return out + "}";
}
static const char* kCompositor = R"({"targets": [{"id": "half", "divisor": 2}, {"id": "soft", "divisor": 2}, {"id": "all"}], "output": "all", "passes": [
    {"id": "b", "op": "bright", "inputs": ["scene"], "target": "half"}, {"id": "x", "op": "blurX", "inputs": ["half"], "target": "soft"},
    {"id": "a", "op": "add", "inputs": ["scene", "soft"], "target": "all", "amount": 0.5}]})";
static std::string anyEffect() {
    const auto& all = prismaCatalog();
    return effectText(all[below(uint32_t(all.size()))]);
}
static std::string chain(uint32_t most, bool map) {
    std::string out = "{\"effects\": ";
    if (chance(4)) out += junk();
    else {
        out += "[";
        for (uint32_t n = below(most + 1), i = 0; i < n; ++i) {
            out += i ? ", " : "";
            out += chance(3) ? junk() : anyEffect();
        }
        out += "]";
    }
    if (chance(25)) out += ", \"enabled\": " + std::string(one({"true", "false", "3"}));
    if (chance(35)) out += ", \"hdr\": " + std::string(one({"\"auto\"", "\"on\"", "\"off\"", "true", "false", "\"yes\"", "null"}));
    if (chance(map ? 25 : 5)) out += ", \"replace\": " + std::string(one({"true", "false"}));
    if (chance(10)) out += ", \"compositor\": " + std::string(one({kCompositor, "{\"targets\": []}", "3", kCompositor, "null"}));
    if (chance(6)) {
        const std::string key = one({"volume", "effect", "Enabled"});
        out += ", \"" + key + "\": ";
        out += junk();
    }
    return out + "}";
}

static void lists() {
    for (const auto& t : prismaCatalog()) {
        add(double(t.type)), add(t.id), add(t.label), add(t.help), add(double(t.cost)), add(double(t.defaultMinQuality));
        for (const auto& p : t.params) {
            add(p.name), add(double(p.kind)), add(p.help), add(p.label), add(p.lo), add(p.hi);
            for (const float v : p.def) add(v);
        }
        add(prismaType(t.id) == &t), add(prismaType(t.type).id), add(prismaCostName(t.cost));
        const PrismaEffect usual = defaultPrismaEffect(t.type);
        add(usual), add(prismaEffectJson(usual).dump(-1));
    }
    for (const auto& p : prismaPresets()) add(p.id), add(p.label), add(p.help), add(Json::parse(p.effectsJson).dump(-1));
    for (const auto& p : prismaProfiles()) add(p.id), add(p.label), add(p.width), add(p.height), add(p.msPerMpixUnit), add(p.msPerPass), add(double(p.tier));
    for (const PrismaQuality q : kLevels) add(prismaQualityName(q));
    for (const char* name : {"off", "low", "medium", "high", "ultra", "", "Low"}) {
        PrismaQuality q = PrismaQuality::Off;
        int level = 7;
        add(parsePrismaQuality(name, q)), add(double(q)), add(parseRtReflectionQuality(name, level)), add(level), add(prismaType(name) == nullptr);
    }
    for (int i = -1; i < 6; ++i) add(rtReflectionQualityName(i));
    expect("the lists", taken("the lists"), 0x20bcc626u);
}

static void singles() {
    for (int i = 0; i < 20000; ++i) {
        const std::string text = anyEffect();
        const Json j = Json::parse(text);
        std::vector<std::string> issues;
        for (const bool strict : {false, true}) try {
            const PrismaEffect e = parsePrismaEffect(j, strict, &issues);
            add(e);
            add(prismaEffectJson(e).dump(-1));
            const auto& d = prismaType(e.type);
            const auto& p = d.params.empty() ? prismaCatalog()[0].params[0] : d.params[below(uint32_t(d.params.size()))];
            add(e.get(p.name));
            for (int c = 0; c < 3; ++c) add(e.color(p.name)[c]);
        } catch (const std::runtime_error& error) { add(error.what()); }
        add(issues);
    }
    expect("effects one by one", taken("effects one by one"), 0xf83a8d12u);
}

static PrismaSettings anySettings(uint32_t most) {
    const Json game = Json::parse(chain(most, false));
    const Json map = chance(50) ? Json() : Json::parse(chain(most, true));
    return parsePrisma(game, map);
}
static void blocks() {
    for (int i = 0; i < 6000; ++i) {
        const auto block = [](bool map) { return Json::parse(chance(5) ? junk() : chance(8) ? "[" + anyEffect() + "]" : chain(9, map)); };
        const Json game = block(false), map = chance(40) ? Json() : block(true);
        std::vector<std::string> issues;
        const PrismaSettings s = parsePrisma(game, map, &issues);
        add(s), add(issues);
        for (const PrismaQuality q : kLevels) add(double(s.activeAt(q).size())), add(s.anyActive(q));
    }
    expect("the game's settings and a map's", taken("the game's settings and a map's"), 0x9b6d839cu);
}

static float spoiled() {
    const uint32_t how = below(20);
    return how == 0 ? kNan : how == 1 ? kInf : how == 2 ? -kInf : how == 3 ? -0.0f : how < 12 ? real(0, 1) : real(-300, 300);
}
static void repairs() {
    for (int i = 0; i < 4000; ++i) {
        PrismaSettings s;
        for (uint32_t n = below(4) + 1; n; --n) {
            PrismaEffect e = defaultPrismaEffect(PrismaType(below(uint32_t(PrismaType::Count))));
            if (chance(30)) e.values.resize(below(uint32_t(e.values.size()) + 4));
            for (float& v : e.values) if (chance(60)) v = spoiled();
            s.effects.push_back(std::move(e));
        }
        sanitizePrismaSettings(s);
        add(s);
    }
    expect("repaired settings", taken("repaired settings"), 0x70dc3090u);
}

static void costs() {
    for (const PrismaQuality q : kLevels) {
        const auto b = bloomPlan(q);
        const auto t = tiltBlurPlan(q);
        const auto s = shaftsPlan(q);
        const auto a = aoPlan(q);
        const auto m = ssrPlan(q);
        const auto f = flarePlan(q);
        const auto k = streakPlan(q);
        for (const int v : {b.startDiv, b.levels, t.div, t.passes, s.div, s.samples, a.div, a.directions, a.steps, m.div, m.maxSteps, m.refine, f.div, f.blurPasses, k.div, k.passes, smaaSearchSteps(q)}) add(v);
    }
    for (int i = 0; i < 20000; ++i) {
        const float x = real(-9, 9), y = real(-9, 9), w = chance(5) ? 0 : real(-2, 2), k = chance(4) ? spoiled() : real(-1, 1), scale = chance(4) ? spoiled() : real(0, 1.3);
        add(shaftsOffscreenFade(x, y, w)), add(prismaLensAutoScale(k));
        const int width = int(below(4000)), height = int(below(3000));
        const auto size = prismaScaledRenderSize(width, height, scale);
        add(size.first), add(size.second);
    }
    for (int i = 0; i < 3000; ++i) {
        const PrismaSettings s = anySettings(8);
        std::string report = prismaCostReport(s).dump(-1);
        for (const char* file : {"render/PrismaData.cpp", "fledge/post_cost.fdg"}) // where the model of the cost is
            if (const size_t at = report.find(file); at != std::string::npos) report.erase(at, std::strlen(file));
        add(report);
        for (const auto& e : s.effects) {
            add(prismaEffectWarnings(e));
            for (const PrismaQuality q : kLevels) for (const bool all : {false, true}) {
                const PrismaWork w = prismaEffectWork(e, q, all);
                add(w.units), add(w.passes);
                for (const auto& p : prismaProfiles()) add(prismaMs(w, p));
            }
        }
    }
    const PrismaWork base = prismaBaseWork();
    add(base.units), add(base.passes);
    for (int i = 0; i < 4000; ++i) {
        PrismaEffect e = defaultPrismaEffect(chance(4) ? PrismaType::Bloom : PrismaType::RayTracedReflections);
        if (chance(70)) applyRtReflectionQuality(e, int(below(7)) - 1);
        if (e.type == PrismaType::RayTracedReflections) for (const auto& p : prismaType(e.type).params) if (p.kind == PrismaParamKind::Number && chance(30)) {
            const float v = real(p.lo, p.hi);
            for (float& at : e.values) if (&at == e.color(p.name)) at = v;
        }
        add(e);
        const int width = int(below(4000)) - 9, height = int(below(3000)) - 9;
        for (const PrismaQuality q : kLevels) {
            const auto r = rtReflectionPlan(e, width, height, q);
            add(r.width), add(r.height), add(r.hybrid), add(r.samplesPerPixel), add(r.bounces), add(r.requestedBounces), add(r.bounceMaxRoughness), add(r.glass), add(r.glassLayers);
        }
    }
    expect("what the effects cost", taken("what the effects cost"), 0x01d52767u);
}

// ---- zones

static std::string point(bool size) {
    std::string out = "[";
    for (int i = 0; i < 3; ++i) out += (i ? ", " : "") + (chance(1) ? junk() : chance(1) ? "1e7" : numeral(size ? 0.5 : -12, 12));
    return out + "]";
}
static std::string zoneText() {
    if (chance(2)) return junk();
    std::string out = "{";
    if (chance(60)) out += "\"id\": " + std::string(one({"\"cave\"", "\"hall\"", "\"sea\"", "\"roof\"", "\"\"", "4", "\"game:1\"", "\"yard\"", "\"well\"", "\"gate\""})) + ", ";
    const uint32_t shape = below(4);
    if (shape) out += "\"shape\": \"" + std::string(shape == 1 ? "sphere" : shape == 2 ? "box" : one({"global", "global", "global", "cone"})) + "\", ";
    if (shape == 1 || shape == 2) if (!chance(2)) out += "\"center\": " + point(false) + ", ";
    if (shape == 1 && chance(80)) out += "\"radius\": " + numeral(0.1, 9) + ", ";
    if (shape == 2 && !chance(2)) out += "\"halfExtents\": " + point(true) + ", ";
    if (chance(50)) out += "\"weight\": " + (chance(4) ? junk() : numeral(0, 1)) + ", ";
    if (chance(60)) out += "\"blendDistance\": " + (chance(4) ? junk() : numeral(0, 12)) + ", ";
    if (chance(15)) out += "\"enabled\": " + std::string(one({"true", "false", "2"})) + ", ";
    if (chance(40)) out += "\"priority\": " + std::string(one({"1", "2", "-3", "100000", "100001", "1.5", "-0.5", "\"2\"", "1e2", "2", "0", "5"})) + ", ";
    if (chance(30)) out += "\"layerMask\": " + std::string(one({"1", "4294967295", "4294967296", "-1", "6", "2.0", "\"1\"", "0", "3", "2147483648", "99999999999999999999999"})) + ", ";
    return out + "\"profile\": " + (chance(3) ? junk() : chain(4, false)) + "}";
}
static std::string zonesText() {
    if (chance(3)) return junk();
    std::string out = "{";
    if (chance(15)) out += "\"replace\": true, ";
    if (chance(3)) return out + "\"volumes\": " + junk() + "}";
    out += "\"volumes\": [";
    for (uint32_t n = below(6), i = 0; i < n; ++i) {
        out += i ? ", " : "";
        out += zoneText();
    }
    return out + "]}";
}
static PrismaVolumeStack anyZones(std::vector<std::string>* issues) {
    const Json game = Json::parse(zonesText());
    const Json map = chance(40) ? Json() : Json::parse(zonesText());
    return parsePrismaVolumes(game, map, issues);
}
static void add(const PrismaVolume& v) {
    add(v.id), add(v.overrideEnabled), add(v.overrideHdr), add(double(v.shape)), add(v.radius), add(v.blendDistance), add(v.weight), add(v.priority), add(double(v.layerMask)), add(v.enabled);
    for (const float x : {v.center.x, v.center.y, v.center.z, v.halfExtents.x, v.halfExtents.y, v.halfExtents.z}) add(x);
    add(v.profile);
    for (const auto& m : v.effectMasks) {
        add(double(m.type)), add(m.enabled), add(m.minQuality), add(m.text), add(m.graph);
        for (const auto n : m.numeric) add(n);
    }
}
static void zones() {
    for (int i = 0; i < 6000; ++i) {
        std::vector<std::string> issues;
        PrismaVolumeStack stack = anyZones(&issues);
        for (const auto& v : stack.volumes) add(v);
        add(issues);
        const PrismaSettings base = anySettings(5);
        if (chance(20)) for (auto& v : stack.volumes) { // zones that code makes, not a file
            if (chance(50)) v.effectMasks.clear();
            if (chance(20)) v.weight = spoiled();
            if (chance(20)) v.blendDistance = spoiled();
            if (chance(20)) v.radius = spoiled();
            if (chance(10)) v.center.y = spoiled();
            if (chance(10)) v.halfExtents.z = spoiled();
            for (auto& e : v.profile.effects) if (chance(30)) {
                if (const uint32_t n = uint32_t(e.values.size())) {
                    float& v = e.values[below(n)];
                    v = spoiled();
                }
                if (chance(20)) e.values.resize(e.values.size() / 2);
            }
        }
        for (int k = 0; k < 3; ++k) {
            const float x = chance(2) ? spoiled() : real(-15, 15), y = real(-15, 15), z = real(-15, 15);
            const uint32_t mask = chance(70) ? ~0u : below(8);
            for (const auto& v : stack.volumes) add(PrismaVolumeStack::influence(v, {x, y, z}, mask));
            add(stack.resolve(base, {x, y, z}, mask));
        }
    }
    for (int i = 0; i < 300; ++i) {
        std::string id = chance(10) ? "" : std::string(below(110), 'a');
        if (chance(10)) id += "\"é";
        const float x = chance(5) ? spoiled() : real(-500, 500), y = real(-1, 1), z = real(-1e5, 1e5);
        const auto shape = PrismaVolumeShape(below(3));
        try { add(makePrismaVolumeJson(id, shape, {x, y, z}).dump(-1)); }
        catch (const std::invalid_argument& error) { add(error.what()); }
    }
    expect("zones around the camera", taken("zones around the camera"), 0x741686cfu);
}

// ---- passes of a frame

static PrismaRenderGraph anyGraph(uint32_t size, bool mistakes) {
    PrismaRenderGraph g;
    const auto slip = [&](uint32_t percent) { return mistakes && chance(percent); };
    uint32_t made = 0, wells = 1 + below(3);
    for (uint32_t i = 0; i < size + wells; ++i) {
        PrismaGraphResource r;
        r.name = slip(1) ? "" : "r" + std::to_string(slip(1) ? 0 : i);
        r.format = PrismaGraphFormat(below(3)), r.width = slip(1) ? below(2) * 20000 : 64u << below(2), r.height = 64u << below(2);
        r.external = i < wells, r.history = i >= wells && chance(8), r.allowAlias = !chance(8);
        g.addResource(std::move(r));
    }
    for (uint32_t i = 0; i < size;) {
        PrismaGraphPass p;
        p.name = slip(1) ? "" : "p" + std::to_string(slip(1) ? 0 : i);
        for (uint32_t n = below(4); n; --n) p.reads.push_back(slip(1) ? below(size + 9) : below(wells + made));
        for (uint32_t n = chance(80) ? 1 : 2; n && i < size; --n, ++i) p.writes.push_back(slip(1) ? below(size + 9) : wells + made++);
        const uint32_t passes = uint32_t(g.passes().size());
        if (passes && chance(25)) p.after.push_back(slip(6) ? below(passes + 3) : below(passes));
        g.addPass(std::move(p));
    }
    return g;
}
static void add(const PrismaGraphPlan& p) {
    add(p.valid), add(p.error), add(double(p.bytes));
    for (const auto id : p.order) add(id);
    for (const auto& r : p.resources) add(r.first), add(r.last), add(r.slot);
    for (const auto& s : p.slots) add(double(s.format)), add(s.width), add(s.height), add(s.lastUse), add(s.dedicated), add(double(s.bytes));
}
static void graphs() {
    for (int i = 0; i < 12000; ++i) {
        const uint32_t size = below(18);
        add(anyGraph(size, chance(60)).compile());
    }
    add(PrismaRenderGraph{}.compile());
    add(anyGraph(700, false).compile());
    expect("the plan of the passes", taken("the plan of the passes"), 0xe2e77c78u);
}

// ---- how fast

static double sink = 0;
template <class F> static void timed(const char* what, int times, F&& f) {
    double best = 1e30;
    const char* row = std::getenv("NEMI_ROW"); // only the rows with these letters, for a profiler
    if (row && !std::strstr(what, row)) return;
    for (int round = 0; round < 12; ++round) {
        const auto start = std::chrono::steady_clock::now();
        for (int i = 0; i < times; ++i) f(i);
        best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - start).count() / times);
    }
    std::printf("%-44s %12.0f ns\n", what, best);
}
static void times() {
    timed("the look \"cinematic\" read", 200, [&](int) { sink += double(parsePrisma(Json::parse("{\"effects\": " + std::string(prismaPresets()[0].effectsJson) + "}"), Json()).effects.size()); });
    state = 77;
    std::vector<PrismaSettings> chains;
    std::vector<PrismaVolumeStack> stacks;
    while (chains.size() < 32) {
        chains.push_back(anySettings(8));
        if (chains.back().effects.size() < 4) chains.pop_back();
    }
    while (stacks.size() < 32) {
        stacks.push_back(anyZones(nullptr));
        if (stacks.back().volumes.size() < 3) stacks.pop_back();
    }
    std::vector<Json> written;
    for (const auto& s : chains) {
        Json list = Json::array(), all = Json::object();
        for (const auto& e : s.effects) list.push(prismaEffectJson(e));
        all.set("effects", list);
        written.push_back(all);
    }
    timed("settings of 4 to 8 effects read", 64, [&](int i) { sink += double(parsePrisma(written[size_t(i) % 32], Json()).effects.size()); });
    timed("the same repaired", 3200, [&](int i) { sanitizePrismaSettings(chains[size_t(i) % 32]); });
    timed("the same written", 320, [&](int i) { for (const auto& e : chains[size_t(i) % 32].effects) sink += double(prismaEffectJson(e).size()); });
    timed("their cost for the editor", 64, [&](int i) { sink += double(prismaCostReport(chains[size_t(i) % 32]).size()); });
    timed("zones mixed for a camera", 640, [&](int i) { sink += double(stacks[size_t(i) % 32].resolve(chains[size_t(i) % 32], {float(i % 9) - 4, 0, 1}).effects.size()); });
    timed("work of one effect", 3200, [&](int i) { sink += prismaEffectWork(chains[size_t(i) % 32].effects[0], PrismaQuality::High).units; });
    timed("one plan", 3200, [&](int i) { sink += bloomPlan(kLevels[i % 4]).levels; });
    timed("a number of an effect by name", 3200, [&](int i) { sink += chains[size_t(i) % 32].effects[0].get("intensity"); });
    const PrismaRenderGraph g = anyGraph(14, false);
    timed("a frame of 14 passes planned", 640, [&](int) { sink += double(g.compile().bytes); });
}

int main() {
    if (const char* path = std::getenv("NEMI_DUMP")) dump = std::fopen(path, "w");
    if (const char* time = std::getenv("NEMI_TIME"); time && *time == '1') {
        times();
        return sink == 1.5;
    }
    lists();
    singles();
    blocks();
    repairs();
    costs();
    zones();
    graphs();
    if (dump) std::fclose(dump);
    std::puts(failed ? "FAILED" : "ok");
    return failed;
}
