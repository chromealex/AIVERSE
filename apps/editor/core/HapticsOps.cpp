// Haptic feedback authoring (engine/platform/HapticsData.h): game.json "haptics" holds the project's effects
// and event rules. haptics_get / haptics_validate / haptics_preview are read-only; haptics_set saves the block
// through Project::saveManifest (one History step, Undo / Redo). No device is touched: the same data drives
// platform::haptics::System in the game client.
#include "HapticsOps.h"

#include "engine/platform/HapticsData.h"

#include <cmath>
#include <stdexcept>

namespace aiverse::editor {
namespace {
namespace hp = aiverse::platform::haptics;

void needProject(const Workspace& ws) {
    if (ws.project.dir.empty()) throw std::runtime_error("no game is open: call open_game first");
}

hp::Config parsed(const Json& block) {
    hp::Config c;
    std::string error;
    if (block.isNull()) return hp::defaultConfig();
    if (!hp::parseConfig(block, c, &error)) throw std::runtime_error(error);
    return c;
}

Json summary(const hp::Config& c) {
    Json r = Json::object();
    r.set("effects", Json::number(int64_t(c.effects.size())));
    r.set("rules", Json::number(int64_t(c.rules.size())));
    Json events = Json::array();
    for (const auto& rule : c.rules) {
        bool seen = false;
        for (const auto& e : events.items()) seen = seen || e.str() == rule.event;
        if (!seen) events.push(Json::string(rule.event));
    }
    r.set("events", events);
    return r;
}

// The envelope and motor curve of one effect at `scale`, sampled every `step` seconds, plus its phone waveform.
Json curve(const hp::Effect& e, float scale, float step) {
    Json points = Json::array();
    const int n = std::min(400, int(std::ceil(e.duration / step - 1e-4f)) + 1);
    for (int i = 0; i < n; ++i) {
        const float t = std::min(e.duration, float(i) * step);
        hp::Sample s = hp::sampleEffect(e, t);
        s.intensity = hp::clamp01(s.intensity * scale);
        const hp::Motors m = hp::motorsFor(s);
        Json p = Json::object();
        p.set("t", Json::number(double(t), 4));
        p.set("intensity", Json::number(double(s.intensity), 4));
        p.set("sharpness", Json::number(double(s.sharpness), 4));
        p.set("low", Json::number(double(m.low), 4));
        p.set("high", Json::number(double(m.high), 4));
        points.push(std::move(p));
    }
    const hp::Pattern pat = hp::patternFor(e, scale);
    Json phone = Json::object();
    Json ms = Json::array(), amp = Json::array();
    for (size_t i = 0; i < pat.ms.size(); ++i) { ms.push(Json::number(int64_t(pat.ms[i]))); amp.push(Json::number(int64_t(pat.amplitude[i]))); }
    phone.set("ms", ms);
    phone.set("amplitude", amp);
    phone.set("totalMs", Json::number(int64_t(pat.totalMs())));
    Json r = Json::object();
    r.set("effect", Json::string(e.id));
    r.set("duration", Json::number(double(e.duration), 4));
    r.set("scale", Json::number(double(scale), 4));
    r.set("samples", points);
    r.set("phone", phone);
    return r;
}

} // namespace

void registerHapticsOps(Workspace& ws) {
    Workspace* w = &ws;
    auto add = [&ws](const char* name, const char* desc, const char* schema, Workspace::OpFn fn) {
        ws.registerOp({name, desc, Json::parse(schema), std::move(fn), false});
    };
    add("haptics_get",
        "Haptic feedback of the open game: game.json 'haptics' {effects: {id: {duration, intensity, sharpness | keys: "
        "[[time, intensity, sharpness]]}}, rules: [{event, effect, min, max, curve, gain, threshold, cooldown, continuous, target, "
        "priority, who, magnitude}]}. Returns the block (null = engine defaults), what it resolves to with the built-in effect "
        "library, the defaults, a version for haptics_set and validation. Presentation only: never part of the simulation.",
        R"({"properties":{},"additionalProperties":false})", [w](const Json&) {
            needProject(*w);
            const Json& block = w->project.manifest["haptics"];
            Json r = Json::object();
            r.set("haptics", block);
            r.set("version", Json::string(block.dump()));
            r.set("defaults", hp::writeConfig(hp::defaultConfig()));
            hp::Config c;
            std::string error;
            const bool ok = block.isNull() ? (c = hp::defaultConfig(), true) : hp::parseConfig(block, c, &error);
            r.set("valid", Json::fromBool(ok));
            if (!ok) r.set("error", Json::string(error));
            else { r.set("resolved", hp::writeConfig(c)); r.set("summary", summary(c)); }
            return r;
        });
    add("haptics_validate",
        "Validate a game.json 'haptics' block without saving it (null validates removal: the engine defaults). Returns counts, "
        "the events it reacts to, or the first error with its path.",
        R"({"properties":{"haptics":{"type":["object","null"]}},"required":["haptics"],"additionalProperties":false})",
        [](const Json& p) {
            Json r = summary(parsed(p["haptics"]));
            r.set("ok", Json::fromBool(true));
            return r;
        });
    add("haptics_set",
        "Replace (or with null remove) game.json 'haptics'. Validated before saving; one History step (Undo/Redo). Pass "
        "expectedVersion from haptics_get to refuse a stale edit. Effects not in the block come from the built-in library; "
        "a 'rules' array replaces the default rules.",
        R"({"properties":{"haptics":{"type":["object","null"]},"expectedVersion":{"type":"string"}},"required":["haptics"],"additionalProperties":false})",
        [w](const Json& p) {
            needProject(*w);
            Json m = w->project.manifest;
            if (p.has("expectedVersion") && p.getStr("expectedVersion") != m["haptics"].dump())
                throw std::runtime_error("Haptic settings changed. Read haptics_get again before saving.");
            const Json& block = p["haptics"];
            const hp::Config c = parsed(block);   // throws: nothing saved
            const bool changed = m["haptics"].dump() != block.dump();
            if (block.isNull()) m.erase("haptics");
            else m.set("haptics", block);
            Json r = summary(c);
            r.set("changed", Json::fromBool(changed));
            if (changed) {
                Json previous = std::move(w->project.manifest);
                w->project.manifest = std::move(m);
                std::string err;
                if (!w->project.saveManifest(&err, "Edit haptic feedback")) {
                    w->project.manifest = std::move(previous);
                    throw std::runtime_error(err);
                }
                w->note({Change::Project, 0, 0, -1, -1, -1, "тактильные сигналы"});
            }
            r.set("version", Json::string(w->project.manifest["haptics"].dump()));
            r.set("ok", Json::fromBool(true));
            r.set("summary", Json::string(changed ? "game.json: haptics updated" : "game.json: haptics unchanged"));
            return r;
        });
    add("haptics_preview",
        "Preview without a device: either an effect (by id from the project or built-in library, or an inline 'definition') "
        "at 'scale', or an 'event' with a 'magnitude' run through the rules (which effects fire, at what level). Returns the "
        "intensity / sharpness envelope, the low / high gamepad motor curves and the phone waveform. Read-only.",
        R"({"properties":{"effect":{"type":"string"},"definition":{"type":"object"},"scale":{"type":"number","minimum":0,"maximum":2},
            "event":{"type":"string"},"magnitude":{"type":"number"},"haptics":{"type":["object","null"],"description":"block to preview instead of the project's"},
            "step":{"type":"number","minimum":0.001,"maximum":0.5}},"additionalProperties":false})",
        [w](const Json& p) {
            const hp::Config c = parsed(p.has("haptics") ? p["haptics"] : w->project.dir.empty() ? Json() : w->project.manifest["haptics"]);
            const float step = p.has("step") ? float(p["step"].toDouble()) : 0.01f;
            Json r = Json::object();
            if (p.has("event")) {
                hp::RuleSet rules;
                rules.configure(c);
                const double magnitude = p.has("magnitude") ? p["magnitude"].toDouble() : 1.0;
                Json fired = Json::array();
                for (const auto& t : rules.evaluate(p.getStr("event"), float(magnitude), 0)) {
                    Json f = curve(*t.effect, t.rule->continuous ? std::min(1.f, t.level) : t.level, step);
                    f.set("level", Json::number(double(t.level), 4));
                    f.set("continuous", Json::fromBool(t.rule->continuous));
                    f.set("target", Json::string(hp::targetName(t.rule->target)));
                    fired.push(std::move(f));
                }
                r.set("event", Json::string(p.getStr("event")));
                r.set("magnitude", Json::number(magnitude, 4));
                r.set("fired", fired);
                r.set("summary", Json::string(std::to_string(fired.size()) + " rule(s) fire for " + p.getStr("event")));
                return r;
            }
            hp::Effect e;
            if (p.has("definition")) {
                std::string error;
                if (!hp::parseEffect("preview", p["definition"], e, &error)) throw std::runtime_error(error);
            } else {
                const std::string id = p.getStr("effect");
                auto it = c.effects.find(id);
                if (it == c.effects.end()) throw std::runtime_error("unknown effect '" + id + "': pass effect (an id), definition or event");
                e = it->second;
            }
            r = curve(e, p.has("scale") ? float(p["scale"].toDouble()) : 1.f, step);
            r.set("summary", Json::string(e.id + ": " + std::to_string(int(std::lround(e.duration * 1000))) + " ms"));
            return r;
        });
}

} // namespace aiverse::editor
