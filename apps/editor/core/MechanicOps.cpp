// Host of apps/editor/fledge/mechanic_ops.fdg: tables of native mechanics (engine/mechanics/MechanicDocument.h), the reader and the trial of
// composed ones (engine/playtest/MechanicComposer.h, docs/mechanic-composer.md).
#include "MechanicOps.h"

#include "SceneEntityOps.h"
#include "engine/game/MechanicTrial.h"
#include "engine/mechanics/MechanicDocument.h"
#include "engine/mechanics/TransmuteDocument.h"

#include <stdexcept>

namespace nemi::editor {
namespace {
namespace ma = lib::mechanics::authoring;
namespace tx = lib::mechanics::transmute;

Json whole(int64_t n) { return Json::number(n); }

Json catalog() {
    Json out = Json::array();
    for (auto group : ma::groups) for (const auto& spec : group) {
        Json item = Json::object(), fields = Json::object();
        item.set("componentId", Json::string(spec.id));
        item.set("description", Json::string(spec.description));
        item.set("defaults", ma::defaults(spec));
        for (const auto& f : spec.fields) {
            Json field = Json::object();
            field.set("label", Json::string(f.label));
            field.set("minimum", whole(f.low));
            field.set("maximum", whole(f.high));
            fields.set(f.key, std::move(field));
        }
        item.set("fields", std::move(fields));
        out.push(std::move(item));
    }
    return out;
}

// The entity that an "entityId" names: no "at" for a thing that is not one of the entities of the map.
Json place(const Workspace& ws, const Json& with) {
    Json out = Json::object(), id = Json::object();
    const bool known = with.getStr("id") == tx::kBodyKey || ma::findSpec(with.getStr("id")) != nullptr;
    out.set("known", Json::fromBool(known));
    if (!known) return out;
    id.set("entityId", with["entity"]);
    const auto ref = resolveSceneEntity(ws, id);
    if (ref.source != DocumentEntityRef::Source::MapEntity) return out;
    const auto& entity = ws.map.data.entities.at(ref.index);
    const int type = ws.project.rules.findType(entity.type);
    out.set("at", whole(int64_t(ref.index)));
    out.set("components", entity.extra["components"]);
    out.set("collider", Json::fromBool(type >= 0 && ws.project.rules.types[size_t(type)].collider));
    return out;
}

Json body(const Json& with) {
    tx::BodyConfig config;
    if (with.has("original") && !tx::readBodyConfig(with["original"], config)) throw std::runtime_error("Invalid TransmuteBody document");
    if (with.has("patch") && (!with["patch"].size() || !tx::patchBodyConfig(with["patch"], config)))
        throw std::runtime_error("Invalid TRANSMUTE property or range");
    return tx::writeBodyConfig(config);
}

Json config(const Json& with) {
    if (with.getStr("id") == tx::kBodyKey) return body(with);
    const auto& spec = *ma::findSpec(with.getStr("id"));
    if (!with.has("original")) return ma::defaults(spec);
    return with.has("patch") ? ma::editedConfig(spec, with["original"], with["patch"]) : ma::readConfig(spec, with["original"]);
}

Json plan(const Json& rules, const Json& p) {
    std::vector<playtest::MechanicPart> parts;
    Json out = Json::object(), unknown = Json::array();
    if (p.has("text")) {
        auto read = playtest::readMechanic(p.getStr("text"), rules, p.getStr("type"));
        parts = std::move(read.parts);
        for (auto& clause : read.unknown) unknown.push(Json::string(std::move(clause)));
    } else for (const Json& j : p["parts"].items()) {
        parts.push_back(playtest::mechanicPartFrom(j));
        if (parts.back().type.empty()) parts.back().type = p.getStr("type");
    }
    if (!parts.empty() || p.has("parts")) {
        const auto made = playtest::planMechanic(rules, std::move(parts));
        out.set("trial", game::mechanicTrial(rules, made, uint64_t(p["seed"].integer(1))));
        out.set("changes", playtest::mechanicChangesJson(made.changes));
        parts = made.parts;
    }
    out.set("count", whole(int64_t(parts.size())));
    out.set("unknown", std::move(unknown));
    return out;
}

// The types and statuses of the rules after the changes, or as they were before them.
Json turn(const Json& rules, const Json& with) {
    const auto changes = playtest::mechanicChangesFrom(with["changes"]);
    Json next = rules, out = Json::object();
    playtest::applyMechanic(next, changes, with.getBool("undo"));
    out.set("count", whole(int64_t(changes.size())));
    for (const char* key : {"types", "statuses"}) if (next.has(key)) out.set(key, next[key]);
    return out;
}
} // namespace

std::optional<Json> mechanicAnswer(Workspace& ws, const std::string& what, const Json& with) {
    if (!what.starts_with("mechanic.")) return {};
    const std::string part = what.substr(9);
    if (part == "catalog") return catalog();
    if (part == "place") return place(ws, with);
    if (part == "config") return config(with);
    if (part == "plan") return plan(ws.project.rulesJson, with);
    if (part == "turn") return turn(ws.project.rulesJson, with);
    if (part != "blocks") return {};
    Json out = Json::object();
    out.set("effects", playtest::mechanicEffects());
    out.set("triggers", playtest::mechanicTriggers());
    return out;
}

} // namespace nemi::editor
