// Texture graphs (engine/render/graph/TextureGraph*.h): the plans of their places, how graphs with parameters and functions are read and
// refused, the pictures of every kind of place, and the shaders. The recorded results are those of the C++ before.
#include "engine/render/graph/TextureGraphGpu.h"
#include "engine/render/graph/TextureGraphOutputReuse.h"
#include "engine/render/graph/TextureGraphTemplates.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <stdexcept>
using namespace nemi;
using namespace nemi::render;
using namespace nemi::render::texture_graph;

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
static void add(const std::vector<size_t>& list) {
    add(double(list.size()));
    for (const size_t v : list) add(double(v));
}
template <class F> static void tried(F f) {
    try {
        f();
    } catch (const std::exception& e) { add(std::string("! ") + e.what()); }
}

// ---- plans

static void plans() {
    for (int round = 0; round < 3000; ++round) {
        const size_t n = 1 + below(chance(5) ? 70 : 24);
        std::vector<std::vector<size_t>> inputs(n);
        std::vector<size_t> order(n), at(n);
        for (size_t i = 0; i < n; ++i) order[i] = i;
        for (size_t i = n; i-- > 1;) {
            const size_t other = below(uint32_t(i + 1));
            std::swap(order[i], order[other]);
        }
        for (size_t k = 1; k < n; ++k) {
            const uint32_t count = below(4);
            for (uint32_t i = 0; i < count; ++i) inputs[order[k]].push_back(order[chance(60) ? k - 1 : below(uint32_t(k))]);
        }
        std::vector<size_t> targets(1 + below(chance(5) ? 12 : 4));
        for (auto& t : targets) t = below(uint32_t(n));
        std::vector<bool> simple(n);
        std::vector<size_t> bytes(n);
        for (size_t i = 0; i < n; ++i) {
            simple[i] = chance(75);
            bytes[i] = size_t(1 + below(4)) * 1000;
        }
        size_t budget = size_t(1 + below(60)) * 1000, most = 1 + below(8), arity = 3;
        const uint32_t wrong = below(40), who = below(uint32_t(n));
        if (wrong == 0) order[who] = order[0];
        if (wrong == 1) std::swap(order[who], order[n - 1]);
        if (wrong == 2) inputs[who].push_back(n + below(3));
        if (wrong == 3) targets.clear();
        if (wrong == 4) targets[0] = n;
        if (wrong == 5) most = 9;
        if (wrong == 6) bytes[who] = 0;
        if (wrong == 7) inputs[who].insert(inputs[who].end(), 4, order[0]);
        if (wrong == 8) arity = 1 + below(4);
        if (wrong == 9) order.pop_back();
        if (wrong == 10) simple.pop_back();
        if (wrong == 11) budget = ~size_t(0);
        const bool keep = chance(30);
        tried([&] {
            const auto p = planDagLifetime(inputs, order, targets);
            add(double(p.peakLive)), add(double(p.retainedOutputs));
            for (const auto& s : p.steps) add(double(s.node)), add(s.releaseAfter);
        });
        tried([&] {
            const auto p = gpu::planPointwiseFusion(inputs, order, targets, simple, most);
            add(double(p.reachable)), add(double(p.passes));
            for (const auto& r : p.regions) add(r.nodes), add(r.inputs);
            for (const auto& e : p.edges) add(e);
        });
        gpu::PassSchedule schedule;
        tried([&] {
            const auto p = gpu::lowerDagSlots(inputs, order, targets, bytes, budget, arity, keep);
            add(double(p.allocatedBytes)), add(double(p.peakLive)), add(p.outputSlots), add(p.schedule.slotBytes), add(double(p.schedule.resultSlot));
            for (const auto& s : p.schedule.passes) add(double(s.pipeline)), add(double(s.output)), add(s.inputs);
            schedule = p.schedule;
        });
        if (!schedule.passes.empty()) {
            const uint32_t spoil = below(12);
            auto& pass = schedule.passes[below(uint32_t(schedule.passes.size()))];
            const size_t slot = below(uint32_t(schedule.slotBytes.size()));
            if (spoil == 0) pass.inputs.push_back(slot);
            if (spoil == 1) pass.output = slot;
            if (spoil == 2) schedule.slotBytes[slot] = 0;
            if (spoil == 3) schedule.externalReady = {slot, below(uint32_t(schedule.slotBytes.size()))};
            if (spoil == 4) pass.pipeline = 64;
            if (spoil == 5) schedule.resultSlot = slot;
            add(gpu::validPassSchedule(schedule, budget)), add(gpu::validPassSchedule(schedule, 20000));
        }
        const auto source = [&](size_t i) { return i % 7 == 6 && !keep ? std::string() : "node " + std::to_string(i); };
        const auto keys = gpu::incrementalKeys(schedule, source);
        add(double(keys.size()));
        for (const auto& k : keys) add(k.source), add(k.inputs);
        if (!keys.empty()) {
            auto before = keys;
            const uint32_t changes = below(3);
            for (uint32_t i = 0; i < changes; ++i) before[below(uint32_t(keys.size()))].source += "!";
            for (const bool again : gpu::incrementalDirty(before, keys, keys.size() + (chance(4) ? 1 : 0))) add(again);
        }
        std::vector<std::string> names;
        for (size_t i = 0; i < n; ++i) names.push_back(std::string(below(chance(2) ? 200000 : 30), char('a' + i % 26)));
        std::map<std::string, size_t> outputs;
        for (size_t i = 0; i < std::min<size_t>(targets.size(), 7); ++i) outputs["output" + std::to_string(i)] = targets[i];
        tried([&] {
            for (const auto& [name, key] : gpu::outputDependencyKeys(inputs, order, names, outputs, "setup")) add(name), add(key);
        });
    }
    expect("plans", taken("plans"), 0x997c4c9cu);
}

// ---- fine structure

static std::string say(double v) {
    char out[40];
    std::snprintf(out, sizeof out, "%.7g", v);
    return std::strchr(out, 'e') ? "0" : out;
}
template <size_t N> static const char* one(const char* const (&list)[N]) { return list[below(N)]; }

static std::string morphProperties(const char* op, bool wrong) {
    static const char* const tiles[] = {"0.01", "0.02", "0.004"};
    static const char* const features[] = {"0.001", "0.002", "0.0005"};
    std::string s = "{";
    const auto put = [&](const std::string& name, const std::string& v) { s += (s.size() > 1 ? ",\"" : "\"") + name + "\":" + v; };
    if (chance(60)) put("tileMetresU", tiles[0]);
    if (chance(40)) put("tileMetresV", one(tiles));
    if (chance(40)) put("featureMetresU", one(features));
    if (chance(40)) put("featureMetresV", one(features));
    if (chance(60)) put("width", say(real(.02, .49)));
    const bool cap = !std::strcmp(op, "macroGrains") || !std::strcmp(op, "macroPores") || !std::strcmp(op, "macroFlakes");
    if (chance(60)) put("jitter", say(real(0, cap ? 2 : 1)));
    if (chance(60)) put("density", say(real(0, 1)));
    if (chance(60)) put("seed", std::to_string(below(4000000000u)));
    if (chance(50)) put("axis", chance(50) ? "\"u\"" : "\"v\"");
    if (wrong) {
        static const char* const names[] = {"tileMetresU", "featureMetresV", "width", "jitter", "density", "seed", "axis"};
        static const char* const values[] = {"-1", "\"x\"", "3.3", "0.0033", "100000000", "false"};
        const std::string name = one(names);
        if (s.find(name) == std::string::npos) put(name, one(values));
    }
    return s + "}";
}

static void morphs() {
    for (int round = 0; round < 3000; ++round) {
        const auto name = std::string(macroMorphNames[below(8)]);
        const Json q = Json::parse(morphProperties(name.c_str(), chance(20)));
        tried([&] {
            const auto m = macroMorphSpec(name, q);
            add(m.kind), add(m.periodU), add(m.periodV), add(m.tileU), add(m.tileV), add(m.width), add(m.jitter), add(m.density), add(m.seed), add(m.alongU);
            for (int i = 0; i < 40; ++i) {
                const float u = real(-1.5, 1.5), v = i % 8 ? real(-1.5, 1.5) : real(0, 4) / 4;
                const float fade = real(-.1, 1);
                add(sampleMacroMorphFiltered(m, u, v, fade));
                add(sampleMacroMorph(m, u, v, 1 << below(11)));
            }
            add(sampleMacroMorph(m, 0, 0, 0)), add(sampleMacroMorphFiltered(m, NAN, 0, 1)), add(sampleMacroMorphFiltered(m, 0, INFINITY, 1));
            const float footprint = real(-.0001, .002);
            add(macroMorphFootprintFade(m, footprint)), add(macroMorphFootprintFade(m, 0));
        });
    }
    expect("fine structure", taken("fine structure"), 0xb74ee564u);
}

// ---- graphs

static const char* const kFormulas[] = {"a b *", "a 1 b - max", "a a * b b * + abs", "a invert b min", "0.5", "a b + a b + * 1 min", "a\t0.5  - 0 max"};
static const char* const kBadFormulas[] = {"", "a b", "a +", "a 2 *", "x", "a b min min", " "};
static const char* const kScalarCode[] = {"a b c mix", "u v * sin sat", "a p0 * b p1 * + c -", "u 0.1 + v sampleA", "a b step c mix v u sampleB +", "a 0.001 - b / fract",
    "u v sampleC neg invert", "a sqrt cos b max -1.25 min p2 +", "u param:k + v sample:h param:k *", "c 16 * 16 * p3 / abs"};
static const char* const kColourCode[] = {"ar br c mix", "ag 0.5 * bb +", "u v sampleAg", "ab invert v u sampleBr *", "u param:k * v sample:h.g", "p0 u * fract sin", "u v sampleC ar max"};
static const char* const kBadCode[] = {"", "a b", "nothing", "17", "neg", "u sampleA", "sample:x", "a +", "while", "a;", "ar", "a nan +", "a 1e2 *", "a neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg neg"};

struct Maker {
    struct Made { std::string id; Kind kind; };
    std::vector<Made> made;
    std::string text;
    int serial = 0;
    bool external = false;
    std::string prefix = "n";
    int most = 12;
    std::string spoiled; // what to do wrong

    std::string triple(double lo, double hi) {
        const std::string a = say(real(lo, hi)), b = say(real(lo, hi)), c = say(real(lo, hi));
        return "[" + a + "," + b + "," + c + "]";
    }
    std::string properties(const std::string& op) {
        std::string s = "{";
        const auto put = [&](const std::string& name, const std::string& v) { s += (s.size() > 1 ? ",\"" : "\"") + name + "\":" + v; };
        const auto word = [](const char* w) { return "\"" + std::string(w) + "\""; };
        if (macroMorphId(op) >= 0) return morphProperties(op.c_str(), false);
        if (op == "image") {
            const int w = 1 + int(below(9)), h = 1 + int(below(9));
            std::string rgb;
            for (int i = 0; i < w * h * 6; ++i) rgb += "0123456789abcdef"[below(16)];
            put("width", std::to_string(w)), put("height", std::to_string(h)), put("rgb", "\"" + rgb + "\"");
        }
        if (isExternalImageSource(op)) {
            static const char* const assets[] = {"rgb", "rgba", "chain"};
            static const char* const lights[] = {"light", "lightChain"};
            const bool light = op == "hdrAsset" || chance(40);
            put("asset", word(light ? one(lights) : one(assets))), put("revision", "\"" + std::string(64, 'a') + "\"");
            static const char* const filters[] = {"nearest", "bilinear", "trilinear"};
            static const char* const modes[] = {"base", "auto", "explicit"};
            if (chance(70)) put("filter", word(one(filters)));
            if (chance(70)) put("mipMode", word(one(modes)));
            if (chance(50)) put("mipLevel", say(real(0, 12)));
            if (chance(50)) put("mipBias", say(real(-3, 3)));
            if (chance(50)) put("hdrExposure", std::to_string(int(below(9)) - 4));
            if (chance(50)) put("hdrMapping", word(chance(50) ? "clamp" : "reinhard"));
            static const char* const channels[] = {"red", "green", "blue", "alpha"};
            if (op == "imageAssetChannel" && chance(80)) put("channel", word(one(channels)));
        }
        if (op == "hdrConstant") {
            if (chance(80)) put("radiance", triple(-2, 30));
            if (chance(50)) put("alpha", say(real(0, 1)));
        }
        if ((op == "hdrExposure" || op == "hdrToneMap") && chance(80)) put("ev", std::to_string(int(below(25)) - 12));
        if (op == "hdrToneMap" && chance(60)) put("mapping", word(chance(50) ? "clamp" : "reinhard"));
        if (isBufferSource(op) && chance(80)) {
            std::string list = "[";
            const uint32_t count = 1 + below(12);
            for (uint32_t i = 0; i < count; ++i) list += (i ? "," : "") + (op == "bufferScalar" ? say(real(0, 1)) : triple(0, 1));
            put("values", list + "]");
        }
        if (op == "formula" && chance(80)) put("expression", Json::string(one(kFormulas)).dump(-1));
        if (op == "customScalar" || op == "customColor") {
            const bool colour = op == "customColor";
            if (!colour) put("code", word(one(kScalarCode)));
            else put("red", word(one(kColourCode))), put("green", word(one(kColourCode)));
            for (const char* p : {"p0", "p1", "p2", "p3"})
                if (chance(50)) put(p, say(real(-3, 3)));
            if (chance(60)) put("resourceFilter", word(chance(50) ? "bilinear" : "nearest"));
            if (chance(60)) put("resourceAddress", word(chance(50) ? "repeat" : "clamp"));
            const uint32_t slot = below(2);
            put("resources", "{\"h\":{\"slot\":" + std::to_string(slot) + ",\"kind\":\"" + (colour ? "color" : "scalar") + "\"}}");
            static const char* const kinds[] = {"{\"type\":\"float\",\"value\":0.75}", "{\"type\":\"int\",\"value\":-2}", "{\"type\":\"bool\",\"value\":true}"};
            put("uniforms", "{\"k\":" + std::string(one(kinds)) + "}");
        }
        if (op == "constant" && chance(80)) put("value", say(real(0, 1)));
        if (op == "color") put("value", triple(0, 1));
        if (op == "noise" || op == "fbm" || op == "voronoi") {
            if (chance(80)) put("period", std::to_string(1 + below(chance(20) ? 256 : 12)));
            if (chance(80)) put("seed", std::to_string(below(4294967295u)));
            if (op == "fbm" && chance(80)) put("octaves", std::to_string(1 + below(6)));
        }
        if (op == "gradient" && chance(60)) put("axis", word(chance(50) ? "x" : "y"));
        if (op == "pattern" || op == "patternMask") {
            static const std::vector<std::string> names = texturePatterns();
            put("pattern", "\"" + names[below(uint32_t(names.size()))] + "\"");
            if (chance(70)) put("scale", std::to_string(1 + below(16)));
            if (chance(70)) put("seed", std::to_string(below(1000000)));
        }
        if (op == "threshold" && chance(70)) put("threshold", say(real(0, 1)));
        if (op == "remap") {
            if (chance(70)) put("low", say(real(0, 1)));
            if (chance(70)) put("high", say(real(0, 1)));
        }
        if ((op == "blur" || op == "erosion") && chance(70)) put("radius", std::to_string(1 + below(4)));
        if ((op == "warp" || op == "distort") && chance(70)) put("amount", std::to_string(below(17)));
        if (op == "macroHeight") {
            if (chance(70)) put("amplitudeMetres", say(real(-.001, .001)));
            if (chance(50)) put("reliefBoundMetres", say(real(.001, .01)));
        }
        if (op == "normal") {
            if (chance(70)) put("strength", say(real(0, 16)));
            if (chance(50)) put("normalMetric", word(chance(70) ? "physical" : "legacy"));
            if (chance(50)) put("tileMetresU", say(real(.001, 1)));
            if (chance(50)) put("reliefBoundMetres", say(real(.001, .1)));
        }
        return s + "}";
    }
    std::string node(const std::string& op, const std::vector<std::string>& in, std::string q) {
        std::string s = "{\"id\":\"" + prefix + std::to_string(serial) + "\",\"op\":\"" + op + "\",\"inputs\":[";
        for (size_t i = 0; i < in.size(); ++i) s += (i ? ",\"" : "\"") + in[i] + "\"";
        return s + "]" + (q == "{}" && chance(50) ? "" : ",\"properties\":" + q) + "}";
    }
    std::string give(const std::string& op, Kind kind, const std::vector<std::string>& in, const std::string& q) {
        text += (text.empty() ? "" : ",") + node(op, in, q);
        made.push_back({prefix + std::to_string(serial++), kind});
        return made.back().id;
    }
    std::string some(Kind kind, int depth = 0) {
        std::vector<std::string> have;
        for (const auto& m : made)
            if (m.kind == kind) have.push_back(m.id);
        if (!have.empty() && (depth > 3 || serial >= most || chance(60))) return have[below(uint32_t(have.size()))];
        std::vector<const Op*> can;
        for (const Op& o : catalog())
            if (o.output == kind && (external || !isExternalImageSource(o.id)) && (o.inputs.empty() || (depth < 3 && serial < most))) can.push_back(&o);
        const Op* pick = can.empty() ? nullptr : can[below(uint32_t(can.size()))];
        if (!pick) pick = &op(kind == Kind::Normal ? "normal" : "metallicRoughness");
        std::vector<std::string> in;
        for (const Kind k : pick->inputs) in.push_back(some(k, depth + 1));
        const std::string q = properties(pick->id);
        return give(pick->id, kind, in, q);
    }
};

static ImageSource picture(const std::string& asset, const std::string&, size_t) {
    ImageSource s;
    const bool chain = asset.find("hain") != std::string::npos, light = asset.compare(0, 5, "light") == 0;
    s.width = chain ? 12 : 7, s.height = chain ? 5 : 9;
    s.hasAlpha = asset != "rgb", s.authoredMips = chain;
    size_t points = 0;
    for (int w = s.width, h = s.height;; w = std::max(1, w / 2), h = std::max(1, h / 2)) {
        if (chain) s.mips.push_back({w, h, points});
        points += size_t(w) * h;
        if (!chain || (w == 1 && h == 1)) break;
    }
    for (size_t i = 0; i < points; ++i) {
        const uint32_t v = uint32_t(i * 2654435761u) ^ uint32_t(i << 7);
        if (light) s.rgba32f.insert(s.rgba32f.end(), {float(v & 1023u) / 100, float((v >> 10) & 1023u) / 300 - 1, float((v >> 20) & 255u) / 40, float(v >> 24) / 200});
        else s.rgb.push_back(v);
    }
    if (asset == "short") s.width = 8;
    if (asset == "badChain") s.mips[1].width += 1;
    if (asset == "lightNan") s.rgba32f[5] = NAN;
    if (asset == "both") s.rgba32f.resize(points * 4);
    if (asset == "noChain") s.authoredMips = false, s.mips = {{s.width, s.height, 0}};
    return s;
}

static const char* const kOutputs[] = {"color", "normal", "height", "roughness", "metallic", "metallicRoughness", "ao", "emissive", "mask", "radiance"};

struct Written { std::string text, overrides; };

static Written writeGraph(bool functions, bool external, int size) {
    Maker m;
    m.external = external;
    Written w;
    std::string head = "{\"version\":1,\"size\":" + std::to_string(size), library, parameters;
    if (functions) {
        // a function with an input of its own, one that calls it, and parameters
        static const char* const bodies[] = {"noise", "fbm", "voronoi"};
        const std::string base = one(bodies);
        library = ",\"functions\":{\"soft\":{\"parameters\":{\"p\":{\"default\":" + std::to_string(1 + below(9)) +
                  ",\"bindings\":[{\"node\":\"base\",\"property\":\"period\"}]}},\"inputs\":[{\"id\":\"x\",\"type\":\"scalar\"}],\"nodes\":[{\"id\":\"base\",\"op\":\"" + base +
                  "\",\"inputs\":[]},{\"id\":\"mul\",\"op\":\"multiply\",\"inputs\":[\"base\",\"x\"]},{\"id\":\"inv\",\"op\":\"invert\",\"inputs\":[\"x\"]}],\"outputs\":{\"out\":\"mul\",\"other\":\"inv\"}}" +
                  ",\"twice\":{\"parameters\":{\"q\":{\"default\":3,\"bindings\":[{\"node\":\"s\",\"property\":\"arguments.p\"}]}},\"inputs\":[{\"id\":\"y\",\"type\":\"scalar\"}],"
                  "\"nodes\":[{\"id\":\"s\",\"op\":\"function\",\"inputs\":[\"y\"],\"properties\":{\"function\":\"soft\",\"output\":\"out\"}},"
                  "{\"id\":\"t\",\"op\":\"function\",\"inputs\":[\"s\"],\"properties\":{\"function\":\"soft\",\"output\":\"other\",\"arguments\":{\"p\":5}}}],\"outputs\":{\"out\":\"t\"}}}";
        const std::string from = m.some(Kind::Scalar);
        const std::string call = m.prefix + std::to_string(m.serial);
        m.give("function", Kind::Scalar, {from}, chance(50) ? "{\"function\":\"soft\",\"output\":\"out\",\"arguments\":{\"p\":7}}" : "{\"function\":\"twice\",\"output\":\"out\"}");
        const bool twice = m.text.find("\"twice\"") != std::string::npos;
        const std::string flat = m.give("constant", Kind::Scalar, {}, "{}");
        parameters = ",\"parameters\":{\"level\":{\"default\":0.25,\"bindings\":[{\"node\":\"" + flat + "\",\"property\":\"value\"}]},\"steps\":{\"default\":6,\"bindings\":[{\"node\":\"" + call +
                     "\",\"property\":\"arguments." + (twice ? "q" : "p") + "\"}]}}";
        if (chance(60)) {
            w.overrides = "{\"level\":" + say(real(0, 1));
            if (chance(50)) w.overrides += ",\"steps\":" + std::to_string(1 + below(20));
            w.overrides += "}";
        }
    }
    std::string outputs;
    const uint32_t count = 1 + below(4);
    std::map<std::string, bool> used;
    for (uint32_t i = 0; i < count; ++i) {
        const std::string name = one(kOutputs);
        if (!used.emplace(name, true).second) continue;
        const std::string from = m.some(outputKind(name));
        outputs += (outputs.empty() ? "\"" : ",\"") + name + "\":\"" + from + "\"";
    }
    w.text = head + parameters + library + ",\"nodes\":[" + m.text + "],\"outputs\":{" + outputs + "}}";
    return w;
}

static void add(const Program& p) {
    add(p.size), add(p.order), add(double(p.nodes.size()));
    for (const texture_graph::Node& n : p.nodes) {
        add(n.id), add(n.info->id), add(n.inputs), add(n.parameters.dump(-1)), add(gpu::fusionPointwise(n));
        if (!n.image) continue;
        const ImageSource& s = *n.image;
        add(imageSourceIdentity(n)), add(s.width), add(s.height), add(s.hasAlpha), add(s.authoredMips);
        for (const auto& l : s.mips) add(l.width), add(l.height), add(double(l.offset));
        for (const uint32_t v : s.rgb) add(v);
        for (const float v : s.rgba32f) add(v);
    }
    for (const auto& [name, i] : p.outputs) add(name), add(double(i));
    add(requiresMaterialized(p)), add(double(imageSourceBytes(p)));
}

static void addTexts(const gpu::Source& s) { add(s.msl), add(s.glsl), add(s.reason); }

static Program compiled(const Written& w) {
    return compile(Json::parse(w.text), w.overrides.empty() ? Json::object() : Json::parse(w.overrides), picture);
}

static void draws(const Program& p) {
    const int n = p.size > 8 && chance(50) ? 8 + int(below(uint32_t(p.size - 8))) : 0;
    for (size_t i = 0; i < p.nodes.size(); ++i) {
        const auto images = evaluateMany(p, {i}, n);
        add(images[0].width), add(images[0].name);
        for (const uint8_t v : images[0].rgba) add(v);
        if (p.nodes[i].info->output == Kind::Radiance)
            for (const float v : evaluateRadiance(p, i, n)) add(v);
    }
    std::vector<size_t> all;
    for (const auto& [name, i] : p.outputs) all.push_back(i);
    for (const auto& image : evaluateMany(p, all))
        for (const uint8_t v : image.rgba) add(v);
}

static void shaders(const Program& p) {
    std::vector<size_t> all;
    for (const auto& [name, i] : p.outputs) all.push_back(i);
    for (const size_t i : all) {
        add(gpu::sharesNormalInput(p, i));
        tried([&] { addTexts(gpu::compile(p, i, p.size)); });
        tried([&] {
            const auto two = gpu::plan(p, i, 8, true);
            addTexts(two.first), addTexts(two.second), add(two.twoPass), add(double(two.scratchBytes));
        });
    }
    for (size_t i = 0; i < p.nodes.size(); ++i) tried([&] { addTexts(gpu::compileMaterializedNode(p, i, 8)); });
    const bool fused = chance(60), kept = chance(30), padded = chance(50);
    const size_t budget = chance(20) ? size_t(2000 + below(60000)) : gpu::materializedBudgetBytes;
    const auto whole = [&](const std::vector<size_t>& targets, bool raw, size_t bpp, bool pad) {
        const auto r = gpu::compileMaterializedDag(p, targets, p.size, budget, fused, pad, kept, raw, bpp);
        for (const auto& s : r.nodes) addTexts(s);
        for (const auto& s : r.packs) addTexts(s);
        for (const auto& s : r.regionMembers) add(s);
        add(double(r.resultBytes)), add(double(r.resultCapacityBytes)), add(double(r.totalBytes)), add(double(r.imageSourceBytes)), add(double(r.reachableNodes)), add(double(r.fusedNodes));
        add(r.plan.outputSlots), add(double(r.plan.peakLive));
    };
    tried([&] { whole(all, false, 0, padded); });
    tried([&] { whole({all[0]}, true, 0, false); });
    tried([&] { whole({all[0]}, false, chance(50) ? 8 : 16, true); });
}

static void graphs(const char* what, int rounds, bool functions, bool external, uint32_t want) {
    for (int round = 0; round < rounds; ++round) {
        const Written w = writeGraph(functions, external, 8 + int(below(25)));
        if (dump) std::fprintf(dump, "graph %s %s\n", w.text.c_str(), w.overrides.c_str());
        tried([&] {
            const Program p = compiled(w);
            add(p), draws(p), shaders(p);
        });
    }
    expect(what, taken(what), want);
}

// One thing is wrong in each of these.
static void wrongGraphs() {
    static const std::pair<const char*, const char*> swaps[] = {
        {"\"version\":1", "\"version\":2"}, {"\"version\":1", "\"version\":\"1\""}, {"\"size\":", "\"size\":1"}, {"\"size\":", "\"size\":0.5"}, {"\"size\":", "\"none\":"},
        {"\"id\":\"n0\"", "\"id\":\"n1\""}, {"\"id\":\"n0\"", "\"id\":\"n 0\""}, {"\"inputs\":[\"", "\"inputs\":[\"zz"}, {"\"inputs\":[\"", "\"inputs\":[\"n0\",\""},
        {"\"inputs\":[]", "\"inputs\":3"}, {"\"op\":\"", "\"op\":\"x"}, {"\"properties\":{", "\"properties\":{\"other\":1,"}, {"\"properties\":{", "\"properties\":[],\"q\":{"},
        {"\"outputs\":{\"", "\"outputs\":{\"x"}, {"\"outputs\":{\"", "\"outputs\":{\"mask\":\"zz\",\""}, {"\"seed\":", "\"seed\":-"}, {"\"seed\":", "\"seed\":0.5,\"zeed\":"},
        {"\"period\":", "\"period\":null,\"q\":"}, {"\"period\":", "\"period\":1000"}, {"\"value\":", "\"value\":\"a\",\"q\":"}, {"\"value\":0.", "\"value\":7."},
        {"\"function\":\"soft\"", "\"function\":\"hard\""}, {"\"function\":\"soft\"", "\"function\":\"twice\""}, {"\"output\":\"out\"", "\"output\":\"in\""},
        {"\"type\":\"scalar\"", "\"type\":\"color\""}, {"\"type\":\"scalar\"", "\"type\":\"x\""}, {"arguments.", "arguments"}, {"\"default\":", "\"default\":null,\"q\":"},
        {"\"bindings\":[", "\"bindings\":[],\"q\":["}, {"\"property\":\"value\"", "\"property\":\"values\""}, {"\"level\"", "\"levels\""}, {"\"arguments\":{", "\"arguments\":3,\"q\":{"},
        {"\"inputs\":[\"x\"]", "\"inputs\":[\"inv\"]"}, {"\"out\":\"mul\"", "\"out\":\"x\""}, {"\"id\":\"mul\"", "\"id\":\"base\""}, {"\"id\":\"mul\"", "\"id\":\"x\""},
        {"\"parameters\":{\"p\":{\"default\":", "\"functions\":{},\"parameters\":{\"p\":{\"default\":"}, {"\"asset\":\"", "\"asset\":\"\",\"q\":\""}, {"aaaa\"", "aaaA\""},
        {"\"filter\":\"", "\"filter\":\"x"}, {"\"mipMode\":\"", "\"mipMode\":\"x"}, {"\"channel\":\"", "\"channel\":\"x"}, {"\"hdrMapping\":\"", "\"hdrMapping\":\"x"},
        {"\"mapping\":\"", "\"mapping\":\"x"}, {"\"axis\":\"", "\"axis\":\"w"}, {"\"pattern\":\"", "\"pattern\":\"x"}, {"\"radiance\":[", "\"radiance\":[1,"}, {"\"rgb\":\"", "\"rgb\":\"F"},
        {"\"rgb\":\"", "\"rgb\":\"ff"}, {"\"values\":[", "\"values\":[2,"}, {"\"values\":[", "\"values\":[],\"q\":["}, {"\"slot\":", "\"slot\":2"}, {"\"slot\":0", "\"slot\":2"},
        {"\"kind\":\"", "\"kind\":\"x"}, {"\"type\":\"float\"", "\"type\":\"bool\""}, {"\"type\":\"bool\"", "\"type\":\"int\""}, {"\"type\":\"int\",\"value\":-2", "\"type\":\"int\",\"value\":99"},
        {"\"normalMetric\":\"", "\"normalMetric\":\"x"}, {"\"strength\":", "\"strength\":-"}, {"\"amplitudeMetres\":0.", "\"amplitudeMetres\":90."}, {"\"radius\":", "\"radius\":9"},
        {"\"asset\":\"rgb\"", "\"asset\":\"short\""}, {"\"asset\":\"chain\"", "\"asset\":\"badChain\""}, {"\"asset\":\"light\"", "\"asset\":\"lightNan\""}, {"\"asset\":\"rgba\"", "\"asset\":\"both\""},
        {"\"asset\":\"chain\"", "\"asset\":\"noChain\""}, {"\"asset\":\"light\"", "\"asset\":\"rgb\""}, {"\"feature", "\"tile"}, {"\"nodes\":[", "\"nodes\":[],\"q\":["}};
    int changed = 0;
    for (int round = 0; round < 9000; ++round) {
        const bool functions = chance(50), external = chance(60);
        Written w = writeGraph(functions, external, 8);
        const auto& [from, to] = swaps[size_t(round) % std::size(swaps)];
        const size_t first = w.text.find(from);
        const size_t at = first == std::string::npos ? first : w.text.find(from, first + below(uint32_t(w.text.size() - first)));
        const size_t place = at == std::string::npos ? first : at;
        if (place == std::string::npos) continue;
        w.text.replace(place, std::strlen(from), to), ++changed;
        if (dump) std::fprintf(dump, "graph %s %s\n", w.text.c_str(), w.overrides.c_str());
        tried([&] { add(compiled(w)); });
    }
    for (const char* code : kBadFormulas) {
        const std::string q = Json::string(code).dump(-1);
        tried([&] { add(compiled({"{\"version\":1,\"nodes\":[{\"id\":\"a\",\"op\":\"constant\",\"inputs\":[]},{\"id\":\"f\",\"op\":\"formula\",\"inputs\":[\"a\",\"a\"],\"properties\":{\"expression\":" + q + "}}],\"outputs\":{\"mask\":\"f\"}}", ""})); });
    }
    for (const char* code : kBadCode) {
        const std::string q = Json::string(code).dump(-1);
        tried([&] { add(compiled({"{\"version\":1,\"nodes\":[{\"id\":\"a\",\"op\":\"constant\",\"inputs\":[]},{\"id\":\"f\",\"op\":\"customScalar\",\"inputs\":[\"a\",\"a\",\"a\"],\"properties\":{\"code\":" + q + "}}],\"outputs\":{\"mask\":\"f\"}}", ""})); });
    }
    add(changed);
    expect("wrong graphs", taken("wrong graphs"), 0x9fdb4cecu);
}

static void lists() {
    add(describeCatalog().dump(-1));
    for (const Op& o : catalog()) add(texture_graph::properties(o.id).dump(-1));
    add(texture_graph::properties("none").dump(-1));
    for (const char* s : {"a", "", "a b", "A-_9", "\xc3\xa4"}) add(safeId(s)), add(safeId(std::string(s) + std::string(64, 'x')));
    const Json all = templates();
    add(all.dump(-1));
    for (const Json& row : all.items()) {
        const Program p = compile(row["graph"]);
        for (const auto& [name, i] : p.outputs)
            for (const uint8_t v : evaluate(p, i, 32).rgba) add(v);
    }
    for (int i = 0; i < 4000; ++i) {
        const int power = int(below(260)) - 130;
        const float mantissa = real(1, 2);
        add(gpu::literal(std::ldexp(mantissa, power))), add(gpu::literal(-float(below(100000)) / 1000));
    }
    expect("lists and templates", taken("lists and templates"), 0x86a8a46cu);
}

// ---- speed

template <class F> static void timed(const char* what, int count, F f) {
    if (const char* only = std::getenv("NEMI_ROW"); only && !std::strstr(what, only)) return;
    double best = 1e30;
    for (int round = 0; round < 7; ++round) {
        const auto t0 = std::chrono::steady_clock::now();
        for (int i = 0; i < count; ++i) f(i);
        best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - t0).count() / count);
    }
    std::printf("%-46s %12.0f ns\n", what, best);
}

static void times() {
    double keep = 0;
    const std::string chain = "{\"version\":1,\"size\":256,\"nodes\":[{\"id\":\"a\",\"op\":\"noise\",\"inputs\":[]},{\"id\":\"b\",\"op\":\"gradient\",\"inputs\":[]},{\"id\":\"c\",\"op\":\"color\",\"inputs\":[],\"properties\":{\"value\":[1,0.5,0]}},"
                              "{\"id\":\"i\",\"op\":\"image\",\"inputs\":[],\"properties\":{\"width\":2,\"rgb\":\"ff000000ff00\"}},{\"id\":\"r\",\"op\":\"hdrFromColor\",\"inputs\":[\"c\"]},";
    const auto draw = [&](const char* name, const std::string& node) {
        const Program p = compile(Json::parse(chain + node + "],\"outputs\":{\"mask\":\"a\"}}"));
        const size_t target = p.nodes.size() - 1;
        timed(name, 1, [&](int) { keep += evaluate(p, target).rgba[77]; });
    };
    const auto place = [](const char* op, const char* in, const char* q = "{}") { return "{\"id\":\"z\",\"op\":\"" + std::string(op) + "\",\"inputs\":[" + in + "],\"properties\":" + q + "}"; };
    draw("draw 256: noise", place("fbm", ""));
    draw("draw 256: cells", place("voronoi", ""));
    draw("draw 256: pattern", place("pattern", "", "{\"pattern\":\"brick\"}"));
    draw("draw 256: grains", place("macroGrains", ""));
    draw("draw 256: scratches", place("macroScratches", ""));
    draw("draw 256: noise and add", place("add", "\"a\",\"b\""));
    draw("draw 256: gradient and colour", place("colorize", "\"b\",\"c\",\"c\""));
    draw("draw 256: gradient and formula", place("formula", "\"b\",\"b\"", "{\"expression\":\"a b * a + 0.5 - abs\"}"));
    draw("draw 256: gradient and long formula", place("customScalar", "\"b\",\"b\",\"b\"", "{\"code\":\"a b c mix u v * + p0 - sat\"}"));
    draw("draw 256: gradient and reads", place("customScalar", "\"b\",\"b\",\"b\"", "{\"code\":\"u 0.1 + v sampleA\",\"resourceFilter\":\"bilinear\"}"));
    draw("draw 256: gradient and normals", place("normal", "\"b\""));
    draw("draw 256: gradient and blur", place("blur", "\"b\""));
    draw("draw 256: gradient and warp", place("warp", "\"b\",\"b\",\"b\""));
    draw("draw 256: light", place("hdrAdd", "\"r\",\"r\""));
    draw("draw 256: picture", place("blendColor", "\"i\",\"i\",\"b\""));
    const Json all = templates();
    std::vector<Program> programs;
    for (const Json& row : all.items()) programs.push_back(compile(row["graph"]));
    const int count = int(programs.size());
    timed("read a graph", count * 4, [&](int i) { keep += double(compile(all[size_t(i % count)]["graph"]).nodes.size()); });
    timed("shader of a graph", count * 4, [&](int i) { 
        const Program& p = programs[size_t(i % count)];
        keep += double(gpu::plan(p, (i / count) % 2 ? p.outputs.begin()->second : p.outputs.rbegin()->second, 256).first.msl.size());
    });
    timed("shaders of all places, together", count, [&](int i) {
        const Program& p = programs[size_t(i % count)];
        std::vector<size_t> targets;
        for (const auto& [name, at] : p.outputs) targets.push_back(at);
        if (targets.size() > 9) targets.resize(9);
        keep += double(gpu::compileMaterializedDag(p, targets, 256, gpu::materializedBudgetBytes, true).nodes.size());
    });
    const std::vector<std::vector<size_t>> links = {{}, {}, {0, 1}, {2}, {2, 0}, {3, 4}, {5}, {5, 6, 1}, {7}};
    const std::vector<size_t> order = {0, 1, 2, 3, 4, 5, 6, 7, 8}, targets = {8, 5};
    timed("plan of nine places", 2000, [&](int) { keep += double(planDagLifetime(links, order, targets).peakLive); });
    timed("nine places together", 2000, [&](int) { keep += double(gpu::planPointwiseFusion(links, order, targets, std::vector<bool>(9, true)).passes); });
    timed("stores of nine places", 2000, [&](int) { keep += double(gpu::lowerDagSlots(links, order, targets, std::vector<size_t>(9, 1000), 100000).allocatedBytes); });
    const auto schedule = gpu::lowerDagSlots(links, order, targets, std::vector<size_t>(9, 1000), 100000).schedule;
    timed("is a schedule right", 20000, [&](int) { keep += gpu::validPassSchedule(schedule, 100000); });
    const auto morph = macroMorphSpec("macroGrains", Json::object());
    const auto lines = macroMorphSpec("macroFibres", Json::object());
    timed("one point of grains", 100000, [&](int i) { keep += sampleMacroMorphFiltered(morph, float(i) * .001f, .3f, 1); });
    timed("one point of fibres", 100000, [&](int i) { keep += sampleMacroMorphFiltered(lines, float(i) * .001f, .3f, 1); });
    const Json number = Json::parse("0.25");
    timed("a number of a property", 100000, [&](int) { keep += scalar(number, 1); });
    std::printf("%g\n", keep);
}

int main() {
    if (const char* path = std::getenv("NEMI_DUMP")) dump = std::fopen(path, "w");
    if (std::getenv("NEMI_TIME")) return times(), 0;
    lists();
    plans();
    morphs();
    graphs("graphs", 500, false, false, 0xac1d4f33u);
    graphs("graphs with pictures", 400, false, true, 0xb086688eu);
    graphs("graphs with functions", 300, true, false, 0x50e743b4u);
    wrongGraphs();
    if (dump) std::fclose(dump);
    if (!failed) std::printf("texture graphs: ok\n");
    return failed;
}
