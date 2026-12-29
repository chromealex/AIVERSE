#include "FxEffect.h"
#include "SpectraParticleProgram.h"
#include "VfxGraph.h"
#include "engine/fx/fledge/EffectFile.h"
#include "engine/render/graph/ShaderGraph.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>

namespace nemi::fx {

namespace {

constexpr const char* kQualityNames[] = {"off", "low", "medium", "high"};

float num(const Json& j, float def) { return j.isNumber() ? float(j.fx().toDouble()) : def; }

int hexDigit(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

// Adds what stands in other files or has a compiler of its own. `file` gives the emitters as they are written.
template <class File>
bool finish(const File& file, const std::string& where, const std::vector<fledge::EffectLink>& links, const SdfResourceReader& sdfReader, EffectDef& out,
            std::vector<std::string>& errors, size_t before) {
    size_t remainingSdfBytes = kSdfEffectReadBudget;
    const SdfResourceReader bounded = [&](const std::string& path, std::string& bytes) {
        if (!sdfReader(path, bytes) || bytes.size() > kSdfBinaryMaxBytes || bytes.size() > remainingSdfBytes) return false;
        remainingSdfBytes -= bytes.size();
        return true;
    };
    for (size_t i = 0; i < out.emitters.size(); ++i) {
        EmitterDef& d = out.emitters[i];
        const std::string place = where + ".emitters[" + std::to_string(links[i].index) + "]";
        if (links[i].compiled) {
            const Json& e = file()["emitters"][size_t(links[i].index)];
            if (e.has("shaderGraph")) {
                try { render::graph::compile(e["shaderGraph"], "particle"); d.shaderGraph = e["shaderGraph"]; }
                catch (const std::exception& ex) { errors.push_back(place + ".shaderGraph: " + ex.what()); }
            }
            if (links[i].inputs) d.graphInputs = e["graphInputs"];
            if (e.has("particleProgram")) {
                std::vector<float> compiled;
                std::vector<std::string> faults;
                if (spectra::program::compile(e["particleProgram"], compiled, faults)) d.particleProgram = e["particleProgram"];
                for (const auto& fault : faults) errors.push_back(place + ".particleProgram: " + fault);
            }
        }
        if (d.collision.staticSdfAsset.empty()) continue;
        const std::string path = std::exchange(d.collision.staticSdfAsset, {});
        std::string fault;
        if (!validSdfResourcePath(path)) fault = "unsafe SDF resource path";
        else if (!sdfReader) fault = "external SDF requires a resource reader";
        else if (loadSdfBinary(path, bounded, d.collision.staticSdf, fault)) d.collision.staticSdfAsset = path;
        if (!fault.empty()) errors.push_back(place + ".collision.staticSdf.staticSdf: " + fault);
    }
    return errors.size() == before;
}

} // namespace

float sampleKeys(const std::vector<FxSizeKey>& keys, float t, float def) {
    if (keys.empty()) return def;
    if (t <= keys.front().t) return keys.front().k;
    if (t >= keys.back().t) return keys.back().k;
    for (size_t i = 1; i < keys.size(); ++i)
        if (t <= keys[i].t) {
            const float span = std::max(1e-6f, keys[i].t - keys[i - 1].t);
            return keys[i - 1].k + (keys[i].k - keys[i - 1].k) * ((t - keys[i - 1].t) / span);
        }
    return keys.back().k;
}

float4 sampleColor(const std::vector<FxColorKey>& keys, float t) {
    if (keys.empty()) return {1, 1, 1, 1};
    if (t <= keys.front().t) return keys.front().rgba;
    if (t >= keys.back().t) return keys.back().rgba;
    for (size_t i = 1; i < keys.size(); ++i)
        if (t <= keys[i].t) {
            const float f = (t - keys[i - 1].t) / std::max(1e-6f, keys[i].t - keys[i - 1].t);
            const float4 a = keys[i - 1].rgba, b = keys[i].rgba;
            return {a.x + (b.x - a.x) * f, a.y + (b.y - a.y) * f, a.z + (b.z - a.z) * f, a.w + (b.w - a.w) * f};
        }
    return keys.back().rgba;
}

float FxRange::at(float t, float r) const {
    if (curve.empty()) return min + (max - min) * r;
    t = std::clamp(t, 0.0f, 1.0f);
    const float hi = sampleKeys(curve, t, 0);
    const float lo = curveMin.empty() ? hi : sampleKeys(curveMin, t, 0);
    return lo + (hi - lo) * r;
}

float FxRange::average() const {
    if (curve.empty()) return (min + max) * 0.5f;
    float s = 0;
    for (int i = 0; i < 16; ++i) s += at((float(i) + 0.5f) / 16, 0.5f);
    return s / 16;
}

const char* qualityName(FxQuality q) { return kQualityNames[std::min<size_t>(size_t(q), 3)]; }
bool qualityFromName(const std::string& s, FxQuality& out) {
    for (size_t i = 0; i < 4; ++i) if (s == kQualityNames[i]) { out = FxQuality(i); return true; }
    return false;
}

float EmitterDef::endTime() const {
    if (loop && (continuous() || !bursts.empty())) return std::numeric_limits<float>::infinity();
    float t = continuous() ? duration : 0.0f;
    // A burst at time tb fires in the step whose window [t0, t1) holds tb; ending emission at
    // exactly tb would drop it when a step boundary lands on tb, so keep 10 us past it.
    for (auto& b : bursts) t = std::max(t, b.cycles > 0 ? b.time + float(b.cycles - 1) * b.interval + 1e-5f : std::max(duration, b.time + 1e-5f));
    return delay.max + t;
}

bool EffectDef::looping() const {
    if (!model.source.empty() && model.loop) return true;
    for (auto& e : emitters) if (e.loop && (e.continuous() || !e.bursts.empty())) return true;
    return false;
}

float EffectDef::lifetime() const {
    float t = model.source.empty() ? 0 : model.loop ? std::numeric_limits<float>::infinity() : model.duration;
    for (auto& e : emitters) {
        float life = e.life.max;
        if (e.lifeBySpeed.enabled) for (auto& k : e.lifeBySpeed.keys) life = std::max(life, e.life.max * k.k);
        float extra = e.trail.enabled && !e.trail.dieWithParticles ? (e.trail.lifeFraction > 0 ? e.trail.lifeFraction * life : e.trail.time) : 0.0f;
        t = std::max(t, e.endTime() + life + extra);
    }
    return t;
}

bool parseColor(const Json& j, float4& out) {
    if (j.isString()) {
        std::string s = j.str();
        if (s.size() != 7 && s.size() != 9) return false;
        if (s[0] != '#') return false;
        float c[4] = {1, 1, 1, 1};
        for (size_t i = 0; i * 2 + 1 < s.size(); ++i) {
            int hi = hexDigit(s[1 + i * 2]), lo = hexDigit(s[2 + i * 2]);
            if (hi < 0 || lo < 0) return false;
            c[i] = float(hi * 16 + lo) / 255.0f;
        }
        out = {c[0], c[1], c[2], c[3]};
        return true;
    }
    if (j.isArray() && (j.size() == 3 || j.size() == 4)) {
        float c[4] = {1, 1, 1, 1};
        for (size_t i = 0; i < j.size(); ++i) {
            if (!j[i].isNumber()) return false;
            c[i] = std::clamp(num(j[i], 1), 0.0f, 1.0f);
        }
        out = {c[0], c[1], c[2], c[3]};
        return true;
    }
    return false;
}

std::string colorToHex(float4 c) {
    auto b = [](float v) { return int(std::lround(std::clamp(v, 0.0f, 1.0f) * 255.0f)); };
    char s[16];
    std::snprintf(s, sizeof s, "#%02x%02x%02x%02x", b(c.x), b(c.y), b(c.z), b(c.w));
    return s;
}

bool FxTrail::operator==(const FxTrail& o) const {
    auto ck = [](const std::vector<FxColorKey>& a, const std::vector<FxColorKey>& b) {
        if (a.size() != b.size()) return false;
        for (size_t i = 0; i < a.size(); ++i)
            if (a[i].t != b[i].t || a[i].rgba.x != b[i].rgba.x || a[i].rgba.y != b[i].rgba.y || a[i].rgba.z != b[i].rgba.z || a[i].rgba.w != b[i].rgba.w) return false;
        return true;
    };
    return enabled == o.enabled && time == o.time && lifeFraction == o.lifeFraction && width == o.width && ck(color, o.color) &&
           ck(lifeColor, o.lifeColor) && texture == o.texture && blend == o.blend && blendSpace == o.blendSpace && inheritColor == o.inheritColor &&
           sizeAffectsWidth == o.sizeAffectsWidth && sizeAffectsLifetime == o.sizeAffectsLifetime && ribbon == o.ribbon && ribbons == o.ribbons &&
           ratio == o.ratio && minDistance == o.minDistance && textureMode == o.textureMode && dieWithParticles == o.dieWithParticles &&
           minQuality == o.minQuality;
}

bool parseEffect(const Json& j, const std::string& where, EffectDef& out, std::vector<std::string>& errors,
                 const SdfResourceReader& sdfReader) {
    out = {};
    const size_t before = errors.size();
    std::vector<fledge::EffectLink> links;
    if (!fledge::readEffect(j.dump(-1), where, out, errors, links)) {
        errors.push_back(where + ": not JSON");
        return false;
    }
    return finish([&]() -> const Json& { return j; }, where, links, sdfReader, out, errors, before);
}

bool parseEffectText(const std::string& text, const std::string& where, EffectDef& out, std::vector<std::string>& errors,
                     const SdfResourceReader& sdfReader) {
    out = {};
    const size_t before = errors.size();
    std::vector<fledge::EffectLink> links;
    if (!fledge::readEffect(text, where, out, errors, links)) return parseEffect(Json::parse(text), where, out, errors, sdfReader);
    std::optional<Json> file;
    const auto read = [&]() -> const Json& {
        if (!file) file = Json::parse(text);
        return *file;
    };
    return finish(read, where, links, sdfReader, out, errors, before);
}

bool compileSpectraGraph(const Json& graph, const Json& overrides, EffectDef& out, std::vector<std::string>& errors,
                         const SdfResourceReader& sdfReader) {
    errors.clear();
    out = {};
    std::string effect;
    if (!fledge::effectOfGraph(graph, overrides, effect, errors)) return false;
    EffectDef parsed;
    if (!parseEffectText(effect, "vfx graph", parsed, errors, sdfReader)) return false;
    out = std::move(parsed);
    return true;
}

Json effectToJson(const EffectDef& def, bool includeSdf) {
    Json root = Json::parse(fledge::writeEffect(def, includeSdf));
    auto& list = root.find("emitters")->itemsMut();
    for (size_t i = 0; i < list.size(); ++i) {
        const EmitterDef& d = def.emitters[i];
        auto& members = list[i].membersMut();
        size_t at = 0;
        const auto add = [&](const char* key, const Json& value) {
            if (!value.isNull()) members.emplace(members.begin() + std::ptrdiff_t(at++), key, value);
        };
        add("shaderGraph", d.shaderGraph);
        add("graphInputs", d.graphInputs);
        add("particleProgram", d.particleProgram);
    }
    return root;
}

} // namespace nemi::fx
