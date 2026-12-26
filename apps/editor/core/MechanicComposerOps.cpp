// Mechanics from a description for agents and Studio (engine/playtest/MechanicComposer.h, docs/mechanic-composer.md).
#include "Workspace.h"
#include "engine/data/JsonCompose.h"
#include "engine/game/MechanicTrial.h"
#include <stdexcept>

namespace aiverse::editor {
namespace {
const char* kAsk = R"J("text":{"type":"string","maxLength":4000,"description":"what the unit does, Russian or English: 'The archer slows enemies by 30 % for 4 seconds on a hit'"},
"type":{"type":"string","description":"the unit type when the text does not name it"},
"parts":{"type":"array","maxItems":16,"description":"instead of text: [{effect, trigger: hit|cast|pulse|death|always, type, target: enemies|allies|self, other (type summoned or trained, resource earned), amount, percent, seconds, radius, chance (percent), every (seconds), range, count}] with ids of mechanic_blocks; numbers left out get defaults","items":{"type":"object"}},
"seed":{"type":"integer","minimum":0})J";

struct Asked { playtest::MechanicPlan plan; std::vector<std::string> unknown; };
Asked ask(Workspace& ws, const Json& p) {
    if (ws.project.dir.empty()) throw std::runtime_error("no game is open (open_game)");
    if (!ws.project.rulesJson["types"].isObject()) throw std::runtime_error("the open game has no unit types in rules.json");
    if (p.has("text") == p.has("parts")) throw std::runtime_error("pass either 'text' or 'parts'");
    Asked a;
    std::vector<playtest::MechanicPart> parts;
    if (p.has("text")) {
        auto r = playtest::readMechanic(p.getStr("text"), ws.project.rulesJson, p.getStr("type"));
        parts = std::move(r.parts); a.unknown = std::move(r.unknown);
        if (parts.empty()) throw std::runtime_error("nothing in the text matches a building block (mechanic_blocks lists them); describe the effect, or write it with rules_merge or a script");
    } else for (const Json& j : p["parts"].items()) {
        parts.push_back(playtest::mechanicPartFrom(j));
        if (parts.back().type.empty()) parts.back().type = p.getStr("type");
    }
    a.plan = playtest::planMechanic(ws.project.rulesJson, std::move(parts));
    return a;
}
Json report(Workspace& ws, const Asked& a, const Json& p) {
    Json r = game::mechanicTrial(ws.project.rulesJson, a.plan, uint64_t(p["seed"].integer(1)));
    r.set("changes", playtest::mechanicChangesJson(a.plan.changes));
    if (!a.unknown.empty()) { Json u = Json::array(); for (auto& s : a.unknown) u.push(Json::string(s)); r.set("notUnderstood", std::move(u)); }
    size_t ok = 0;
    for (auto& x : r["parts"].items()) ok += x.getBool("pass");
    r.set("summary", Json::string(std::to_string(a.plan.parts.size()) + " parts, " + std::to_string(ok) + " do in a match what they promise, " + std::to_string(a.plan.changes.size()) +
        " changes of the rules" + (a.unknown.empty() ? "" : ", " + std::to_string(a.unknown.size()) + " clauses not understood")));
    return r;
}
} // namespace

void registerMechanicComposerOps(Workspace& ws) {
    ws.registerOp({"mechanic_blocks", "Building blocks of mechanics the engine already has: effects and what sets them off, with the ECS systems and components behind each, the numbers they take and what a trial measures.",
        Json::parse(R"({"type":"object","properties":{},"additionalProperties":false})"),
        [](const Json&) { Json r = Json::object(); r.set("effects", playtest::mechanicEffects()); r.set("triggers", playtest::mechanicTriggers()); return r; }});
    ws.registerOp({"mechanic_compose",
        "Compose a mechanic from a description out of existing ECS systems and components, without saving anything: the parts found, the systems and components each uses, every change of "
        "rules.json before and after, and a trial: the same small match with and without each part, with the numbers that show whether it works. Clauses that match nothing come back in "
        "'notUnderstood'. Save it with mechanic_apply.",
        Json::parse(std::string(R"({"type":"object","properties":{)") + kAsk + R"(},"additionalProperties":false})"),
        [&ws](const Json& p) { return report(ws, ask(ws, p), p); }});
    ws.registerOp({"mechanic_apply",
        "Write a mechanic into rules.json: the same input as mechanic_compose. Runs the trial first and saves nothing when a part does not work or a clause was not understood, unless 'force' is true. "
        "Returns 'changes'; pass them as 'undo' to take the mechanic out again (refused when those places were edited since).",
        Json::parse(std::string(R"({"type":"object","properties":{)") + kAsk + R"(,"force":{"type":"boolean"},"undo":{"type":"array","items":{"type":"object"},"description":"the 'changes' of an earlier mechanic_apply"}},"additionalProperties":false})"),
        [&ws](const Json& p) {
            Json r = Json::object();
            std::vector<playtest::MechanicChange> changes;
            const bool undo = p.has("undo");
            if (undo) {
                if (ws.project.dir.empty()) throw std::runtime_error("no game is open (open_game)");
                changes = playtest::mechanicChangesFrom(p["undo"]);
                if (changes.empty()) throw std::runtime_error("'undo' is empty");
            } else {
                const Asked a = ask(ws, p);
                r = report(ws, a, p);
                if ((!r.getBool("passed") || !a.unknown.empty()) && !p.getBool("force")) {
                    r.set("saved", Json::fromBool(false));
                    r.set("summary", Json::string("not saved: " + r.getStr("summary") + " ('force' saves anyway)"));
                    return r;
                }
                changes = a.plan.changes;
            }
            // through the checked, saved and announced path of every rules edit
            Json next = ws.project.rulesJson;
            playtest::applyMechanic(next, changes, undo);
            const auto edit = [&](const char* op, const char* path, Json value) {
                Json q = Json::object();
                q.set("path", Json::string(path));
                if (!value.isNull()) q.set("value", std::move(value));
                if (const Json done = ws.call(op, q, "mechanic"); done.has("error")) throw std::runtime_error(done.getStr("error"));
            };
            if (!undo) {                                  // types and the statuses they name in one write
                Json both = Json::object();
                for (const char* key : {"types", "statuses"}) if (!(next[key] == ws.project.rulesJson[key])) both.set(key, next[key]);
                edit("rules_merge", "", std::move(both));
            } else {                                      // first nobody names the status, then it goes
                if (!(next["types"] == ws.project.rulesJson["types"])) edit("rules_set", "types", next["types"]);
                if (!next.has("statuses")) { if (ws.project.rulesJson.has("statuses")) edit("rules_delete", "statuses", {}); }
                else if (!(next["statuses"] == ws.project.rulesJson["statuses"])) edit("rules_set", "statuses", next["statuses"]);
            }
            r.set("saved", Json::fromBool(true));
            if (undo) r.set("summary", Json::string("mechanic removed: " + std::to_string(changes.size()) + " changes taken back"));
            return r;
        }});
}

} // namespace aiverse::editor
