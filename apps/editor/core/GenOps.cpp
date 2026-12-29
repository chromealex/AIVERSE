#include "GenOps.h"
#include "MapOps.h"
#include <fstream>
#include <iterator>
#include "engine/game/gen/MapGen.h"
#include "engine/game/gen/GenSeed.h"
#include "engine/game/Tiles.h"

namespace nemi::editor {

namespace {
Json str(const std::string& s) { return Json::string(s); }

// A new map in place of the open one, as one step to undo.
Json bake(Workspace& ws, const Json& with) {
    const std::string preset = with.getStr("preset");
    Json cur = ws.map.data.w > 0 ? ws.map.toJson() : Json::object();
    Json in = Json::object();
    in.set("name", str(ws.map.data.name));
    Json size = Json::array(); size.push(Json::number(int64_t(ws.map.data.w))); size.push(Json::number(int64_t(ws.map.data.h)));
    in.set("size", size);
    for (auto& [k, v] : cur.members())   // keep victory, triggers, lighting, ... (players' names / factions too)
        if (k != "terrain" && k != "entities" && k != "fields" && k != "regions" && k != "roads" && k != "terrainMaterial" && k != "size" && k != "name")
            in.set(k, v);
    Json gen = Json::object();
    gen.set("preset", str(preset));
    gen.set("players", with["players"]);
    if (with.getBool("useTemplate")) {
        Json t = cur;
        t.erase("generate"); t.erase("generated");
        // a map that was itself generated is a fine template too: its kit / object counts carry over
        gen.set("templateData", t);
    } else {
        Json t = Json::object(); t.set("entities", Json::array()); t.set("players", Json::array());
        gen.set("templateData", t);
    }
    in.set("generate", gen);
    const std::string dir = ws.project.dir;
    auto read = [&dir](const std::string& p, std::string& out) {
        std::ifstream f(dir + "/" + p, std::ios::binary);
        if (!f) return false;
        out.assign(std::istreambuf_iterator<char>(f), {});
        return true;
    };
    std::string err;
    if (!gen::prepareGenerate(in, read, &err)) throw std::runtime_error(err);
    gen::GenRequest req;
    req.preset = preset;
    req.seed = uint64_t(gen::integerSeed(with["seed"], 1));
    req.players = int(with.getInt("players"));
    req.symmetry = with.getStr("symmetry");
    req.params = with["params"];
    if (with.getBool("keepSize") && !req.params.has("size")) req.params.set("size", size);
    Json visual = ws.project.manifest["terrain"];
    if (!gen::generateMap(req, ws.project.rules, ws.project.rulesJson, in, &err, &visual)) throw std::runtime_error(err);
    const Json summary = in["generated"];
    MapDoc generated;
    std::string lerr;
    if (!generated.loadJson(in, &lerr)) throw std::runtime_error("generated map does not load: " + lerr);
    ws.map.beginEdit();
    ws.map.data = std::move(generated.data);
    ws.map.data.extra.erase("generate");
    ws.map.touched();
    Json out = Json::object();
    out.set("generated", summary);
    out.set("size", mapNeed(ws, "size"));
    out.set("planet", Json::fromBool(ws.map.data.planet()));
    out.set("surfaces", mapNeed(ws, "surfaces"));
    out.set("entities", Json::number(int64_t(ws.map.data.entities.size())));
    return out;
}

} // namespace

std::optional<Json> generatorAnswer(Workspace& ws, const std::string& what, const Json& with) {
    if (what == "gen.presets") return gen::presetList(ws.project.rulesJson);
    if (what == "gen.bake") return bake(ws, with);
    if (what != "gen.check") return {};
    std::string error;
    Json params;
    if (!gen::presetParams(with.str(), ws.project.rulesJson, params, &error)) throw std::runtime_error(error);
    return Json::fromBool(true);
}

} // namespace nemi::editor
