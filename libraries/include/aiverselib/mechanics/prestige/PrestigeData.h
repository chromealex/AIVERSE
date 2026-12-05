// JSON for the prestige-layers package: layer definitions from a native module config / game data,
// and state snapshots for tools (MCP prestige_preview, Studio balance panel). Numbers may be JSON
// numbers or strings ("1.5e300"); both parse exactly through BigFloat::parse.
//
// {"layers": [
//   {"id": "run"},
//   {"id": "prestige", "currency": "stars", "source": "run.cash", "threshold": "1e6",
//    "gain": "root", "root": 2, "scale": 1, "resets": ["run"]},
//   {"id": "ascension", "currency": "souls", "source": "prestige.stars", "threshold": 1000,
//    "gain": "log10", "resets": ["run", "prestige"],
//    "keep": [{"layer": "prestige", "value": "@resets"}, {"layer": "run", "value": "*", "after": 3}]}]}
#pragma once
#include "PrestigeLayers.h"
#include "engine/data/Json.h"

namespace aiverse::lib::mechanics {
inline std::optional<BigFloat> prestigeNumber(const aiverse::Json& j) {
    if(j.isString()) return BigFloat::parse(j.str());
    if(j.isNumber()) return BigFloat::parse(j.numberLiteral());
    return std::nullopt;
}

inline std::optional<PrestigeGraph> prestigeFromJson(const aiverse::Json& root, std::string* error = nullptr) {
    auto fail = [&](const std::string& why) -> std::optional<PrestigeGraph> { if(error) *error = why; return std::nullopt; };
    const auto& layers = root["layers"];
    if(!layers.isArray()) return fail("prestige: \"layers\" array required");
    std::vector<PrestigeLayerDef> defs;
    for(const auto& l : layers.items()) {
        if(!l.isObject()) return fail("prestige: layer must be an object");
        for(const auto& [key, v] : l.members()) {
            (void)v;
            static const char* known[] = {"id", "currency", "source", "threshold", "gain", "root", "scale", "resets", "keep"};
            bool ok = false; for(auto* k : known) ok |= key == k;
            if(!ok) return fail("prestige: unknown field " + key);
        }
        PrestigeLayerDef d;
        d.id = l.getStr("id");
        d.currency = l.getStr("currency");
        if(l.has("source")) {
            auto src = l.getStr("source"); auto dot = src.find('.');
            if(dot == std::string::npos) return fail(d.id + ": source is \"layer.value\"");
            d.sourceLayer = src.substr(0, dot); d.sourceValue = src.substr(dot + 1);
        }
        if(l.has("threshold")) { auto v = prestigeNumber(l["threshold"]); if(!v) return fail(d.id + ": bad threshold"); d.threshold = *v; }
        if(l.has("scale")) { auto v = prestigeNumber(l["scale"]); if(!v) return fail(d.id + ": bad scale"); d.scale = *v; }
        auto gain = l.getStr("gain", "root");
        if(gain == "root") d.gain = PrestigeGain::Root;
        else if(gain == "log10") d.gain = PrestigeGain::Log10;
        else return fail(d.id + ": gain is root or log10");
        int64_t rootN = l.getInt("root", 2);
        if(rootN < 1 || rootN > 64) return fail(d.id + ": root 1..64");
        d.root = uint32_t(rootN);
        for(const auto& r : l["resets"].items()) d.resets.push_back(r.str());
        for(const auto& k : l["keep"].items()) {
            PrestigeKeep keep; keep.layer = k.getStr("layer"); keep.value = k.getStr("value", "*");
            int64_t after = k.getInt("after", 0); if(after < 0) return fail(d.id + ": keep.after >= 0");
            keep.after = uint64_t(after);
            d.keep.push_back(std::move(keep));
        }
        defs.push_back(std::move(d));
    }
    return PrestigeGraph::make(std::move(defs), error);
}

// {"layer": {"resets": n, "values": {"cash": "1.5e30"}}}; missing layers start empty.
inline std::optional<PrestigeState> prestigeStateFromJson(const PrestigeGraph& g, const aiverse::Json& j, std::string* error = nullptr) {
    auto fail = [&](const std::string& why) -> std::optional<PrestigeState> { if(error) *error = why; return std::nullopt; };
    PrestigeState s = g.initial();
    if(j.isNull()) return s;
    if(!j.isObject()) return fail("prestige state must be an object");
    for(const auto& [layer, v] : j.members()) {
        auto i = g.find(layer); if(!i) return fail("prestige state: unknown layer " + layer);
        int64_t resets = v.getInt("resets", 0); if(resets < 0) return fail(layer + ": resets >= 0");
        s.layers[*i].resets = uint64_t(resets);
        for(const auto& [key, n] : v["values"].members()) {
            auto value = prestigeNumber(n);
            if(!value || !g.set(s, layer, key, *value)) return fail(layer + "." + key + ": bad value");
        }
    }
    return s;
}

inline aiverse::Json prestigeStateToJson(const PrestigeGraph& g, const PrestigeState& s) {
    auto out = aiverse::Json::object();
    for(size_t i = 0; i < g.layers().size() && i < s.layers.size(); ++i) {
        auto layer = aiverse::Json::object(), values = aiverse::Json::object();
        layer.set("resets", aiverse::Json::number(int64_t(s.layers[i].resets)));
        for(const auto& [k, v] : s.layers[i].values) values.set(k, aiverse::Json::string(v.text()));
        layer.set("values", values);
        out.set(g.layers()[i].id, layer);
    }
    return out;
}
} // namespace aiverse::lib::mechanics
