// Read-only tools over the big-numbers and prestige-layers library packages (capability I2):
// number_format_preview prints one value in every notation for a language, prestige_preview
// validates a layered prestige definition, shows pending gains and the state after a prestige.
// Nothing is saved; the same library code runs inside native game modules.
#include "NumberOps.h"
#include <aiverselib/mechanics/prestige/PrestigeData.h>
#include <stdexcept>

namespace aiverse::editor {
namespace {
using aiverse::lib::strategy::BigFloat;
using aiverse::lib::strategy::Notation;
using aiverse::lib::strategy::NumberFormat;
namespace strategy = aiverse::lib::strategy;
namespace mech = aiverse::lib::mechanics;

const std::pair<const char*, Notation> kNotations[] = {
    {"suffix", Notation::Suffix}, {"scientific", Notation::Scientific}, {"engineering", Notation::Engineering},
    {"letters", Notation::Letters}, {"full", Notation::Full}};

NumberFormat formatFrom(const Json& p) {
    NumberFormat f = strategy::numberFormatFor(p.getStr("language", "en"));
    if (p.has("digits")) f.digits = int(std::clamp<int64_t>(p.getInt("digits", 3), 1, 18));
    if (p.has("fractionDigits")) f.fractionDigits = int(std::clamp<int64_t>(p.getInt("fractionDigits", 2), 0, 18));
    if (p.has("notation")) {
        const std::string n = p.getStr("notation");
        bool found = false;
        for (const auto& [name, value] : kNotations) if (n == name) { f.notation = value; found = true; }
        if (!found) throw std::runtime_error("notation: suffix, scientific, engineering, letters or full");
    }
    return f;
}

BigFloat numberArg(const Json& v, const char* what) {
    auto n = mech::prestigeNumber(v);
    if (!n) throw std::runtime_error(std::string(what) + ": a number or a numeric string such as \"1.5e300\"");
    return *n;
}

Json formatPreview(const Json& p) {
    if (!p.has("value")) throw std::runtime_error("value required");
    BigFloat v = numberArg(p["value"], "value");
    NumberFormat f = formatFrom(p);
    Json all = Json::object();
    for (const auto& [name, value] : kNotations) { NumberFormat g = f; g.notation = value; all.set(name, Json::string(strategy::formatNumber(v, g))); }
    Json r = Json::object();
    r.set("canonical", Json::string(v.text()));
    r.set("text", Json::string(strategy::formatNumber(v, f)));
    r.set("notations", all);
    r.set("language", Json::string(p.getStr("language", "en")));
    r.set("summary", Json::string(v.text() + " -> " + strategy::formatNumber(v, f)));
    return r;
}

Json prestigePreview(const Json& p) {
    if (!p["definition"].isObject()) throw std::runtime_error("definition {\"layers\": [...]} required");
    std::string error;
    auto g = mech::prestigeFromJson(p["definition"], &error);
    Json r = Json::object();
    if (!g) { r.set("valid", Json::fromBool(false)); r.set("error", Json::string(error)); r.set("summary", Json::string("Invalid: " + error)); return r; }
    auto state = mech::prestigeStateFromJson(*g, p["state"], &error);
    if (!state) throw std::runtime_error(error);
    NumberFormat f = formatFrom(p);
    auto pendingJson = [&](const mech::PrestigeState& s) {
        Json out = Json::object();
        for (size_t i = 1; i < g->layers().size(); ++i) {
            const auto& id = g->layers()[i].id;
            auto gain = g->pending(s, id);
            Json row = Json::object();
            row.set("available", Json::fromBool(gain && !gain->zero()));
            if (gain) { row.set("gain", Json::string(gain->text())); row.set("display", Json::string(strategy::formatNumber(*gain, f))); }
            row.set("source", Json::string(g->value(s, g->layers()[i].sourceLayer, g->layers()[i].sourceValue).text()));
            row.set("threshold", Json::string(g->layers()[i].threshold.text()));
            out.set(id, row);
        }
        return out;
    };
    r.set("valid", Json::fromBool(true));
    r.set("pending", pendingJson(*state));
    std::string summary = "Valid: " + std::to_string(g->layers().size()) + " layers";
    if (p.has("prestige")) {
        auto after = *state;
        auto result = g->prestige(after, p.getStr("prestige"));
        Json res = Json::object();
        res.set("ok", Json::fromBool(result.ok));
        if (!result.ok) res.set("error", Json::string(result.error));
        else {
            res.set("gained", Json::string(result.gained.text()));
            res.set("display", Json::string(strategy::formatNumber(result.gained, f)));
            Json dropped = Json::array(); for (const auto& d : result.dropped) dropped.push(Json::string(d));
            res.set("dropped", dropped);
            res.set("state", mech::prestigeStateToJson(*g, after));
            res.set("pendingAfter", pendingJson(after));
        }
        r.set("result", res);
        summary += result.ok ? "; " + p.getStr("prestige") + " gains " + strategy::formatNumber(result.gained, f) : "; " + p.getStr("prestige") + ": " + result.error;
    }
    r.set("state", mech::prestigeStateToJson(*g, *state));
    r.set("summary", Json::string(summary));
    return r;
}
} // namespace

void registerNumberOps(Workspace& ws) {
    ws.registerOp({"number_format_preview",
        "How a huge or fractional number looks in game UI: canonical BigFloat text and the value in suffix (1.23K), "
        "scientific, engineering, letters (aa, ab...) and full notation for a language (en, ru, de, fr, es, pt, it, pl, tr, "
        "ja, zh, ko: separators and localized suffixes). 'value' is a number or a string such as \"1.5e300\". Read-only.",
        Json::parse(R"({"properties": {"value": {"description": "number or numeric string, e.g. \"-2.5e-3\" or \"1e9000\""},
            "language": {"type": "string"}, "notation": {"type": "string", "enum": ["suffix", "scientific", "engineering", "letters", "full"]},
            "digits": {"type": "integer", "description": "significant digits 1..18, default 3"},
            "fractionDigits": {"type": "integer", "description": "decimal places in full notation, default 2"}}, "required": ["value"]})"),
        [](const Json& p) { return formatPreview(p); }});
    ws.registerOp({"prestige_preview",
        "Check a layered prestige definition (prestige-layers package) without saving anything: validates "
        "{\"layers\": [...]} (ordered layers, source \"layer.value\", threshold, gain root|log10, resets of lower layers, "
        "keep rules), shows the pending gain of every layer for an optional 'state' {layer: {resets, values}}, and with "
        "'prestige' (layer id) the gain, the dropped layers and the state afterwards. Values are BigFloat strings.",
        Json::parse(R"({"properties": {"definition": {"type": "object"}, "state": {"type": "object"},
            "prestige": {"type": "string"}, "language": {"type": "string"}, "notation": {"type": "string"}}, "required": ["definition"]})"),
        [](const Json& p) { return prestigePreview(p); }});
}
} // namespace aiverse::editor
