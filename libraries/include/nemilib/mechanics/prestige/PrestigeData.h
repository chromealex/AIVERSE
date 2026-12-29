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
#include "engine/data/fledge/RuleRows.h"

namespace nemi::lib::mechanics {
inline std::optional<BigFloat> prestigeNumber(const nemi::Json& j) {
    if(j.isString()) return BigFloat::parse(j.str());
    if(j.isNumber()) return BigFloat::parse(j.numberLiteral());
    return std::nullopt;
}

inline std::optional<PrestigeGraph> prestigeFromJson(const nemi::Json& root, std::string* error = nullptr) {
    std::vector<PrestigeLayerDef> defs;
    try {
        fledge::RuleRows in(root, fledge::RuleFile::Prestige);
        in.list(defs, [&](PrestigeLayerDef& d) {
            auto large = [&](BigFloat& to, const char* fault) {
                if(!in.next()) return;
                const auto v = BigFloat::parse(in.text());
                if(!v) throw JsonError(d.id + fault);
                to = *v;
            };
            in(d.id, d.currency);
            if(in.next()) in(d.sourceLayer, d.sourceValue);
            large(d.threshold, ": bad threshold");
            large(d.scale, ": bad scale");
            in(d.gain, d.root);
            in.list(d.resets, [&](std::string& x) { in(x); });
            in.list(d.keep, [&](PrestigeKeep& x) { in(x.layer, x.value, x.after); });
        });
    } catch(const JsonError& e) {
        if(error) *error = e.what();
        return std::nullopt;
    }
    return PrestigeGraph::make(std::move(defs), error);
}

// {"layer": {"resets": n, "values": {"cash": "1.5e30"}}}; missing layers start empty.
inline std::optional<PrestigeState> prestigeStateFromJson(const PrestigeGraph& g, const nemi::Json& j, std::string* error = nullptr) {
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

inline nemi::Json prestigeStateToJson(const PrestigeGraph& g, const PrestigeState& s) {
    auto out = nemi::Json::object();
    for(size_t i = 0; i < g.layers().size() && i < s.layers.size(); ++i) {
        auto layer = nemi::Json::object(), values = nemi::Json::object();
        layer.set("resets", nemi::Json::number(int64_t(s.layers[i].resets)));
        for(const auto& [k, v] : s.layers[i].values) values.set(k, nemi::Json::string(v.text()));
        layer.set("values", values);
        out.set(g.layers()[i].id, layer);
    }
    return out;
}
} // namespace nemi::lib::mechanics
