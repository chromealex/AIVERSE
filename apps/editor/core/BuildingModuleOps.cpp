// Doors, gates, windows and sliding roofs of houses: a run of the runtime of a game without a window on a style and a recipe, and what a
// running game tells of its own through its channel "building.modules". What is asked is in apps/editor/fledge/building_ops.fdg.
#include "BuildingBridgeOps.h"
#include "engine/buildings/BuildingModuleRuntime.h"

namespace nemi::editor {
namespace {
using namespace nemi::building;
using namespace nemi::lib::systems;

Json run(const Workspace& ws, const Json& with) {
    BuildingModuleSandboxOptions o;
    const std::string style = with.getStr("style"), file = with.getStr("recipeFile");
    o.styleJson = buildingFile(ws, "building-styles", style + ".json").dump(-1);
    o.recipe = with.has("recipe") ? readFunctionalBuildingRecipe(with["recipe"], "recipe")
        : readFunctionalBuildingRecipe(buildingFile(ws, "building-recipes", file), "building-recipes/" + file.substr(0, file.size() - 5));
    o.ticks = uint32_t(with.getInt("ticks"));
    o.tickRate = uint32_t(with.getInt("tickRate"));
    o.defaultStepPermille = uint16_t(with.getInt("defaultSpeed"));
    o.sampleEvery = uint32_t(with.getInt("sampleEvery"));
    o.verifyReplay = with.getBool("verifyReplay");
    for (const auto& s : with["script"].items()) {
        BuildingModuleScriptStep step;
        step.tick = uint32_t(s.getInt("tick"));
        step.socketId = s.getStr("socket");
        (void)parseBuildingModuleAction(s.getStr("action"), step.action);
        step.stepPermille = s.has("durationMs") ? buildingModuleStepForDuration(uint32_t(s.getInt("durationMs")), o.tickRate) : uint16_t(s.getInt("speed"));
        o.script.push_back(std::move(step));
    }
    for (const auto& b : with["blockers"].items()) o.blockers.push_back({b.getStr("socket"), uint32_t(b.getInt("from", 0)), uint32_t(b.getInt("until", 0))});
    Json out = buildingModuleSandboxJson(runBuildingModuleSandbox(o));
    out.set("style", Json::string(style));
    out.set("ticks", with["ticks"]);
    out.set("tickRate", with["tickRate"]);
    return out;
}

Json live(Workspace& ws, const std::string& scene) {
    Json now, out = Json::object();
    if (ws.buildingModuleProvider) now = ws.buildingModuleProvider(std::stoull(scene));
    out.set("available", Json::fromBool(now.isObject()));
    if (now.isObject()) out.set("snapshot", std::move(now));
    else out.set("reason", Json::string(ws.buildingModuleProvider ? "Building scene module state unavailable" : "No running building runtime attached"));
    return out;
}
} // namespace

std::optional<Json> buildingModuleAnswer(Workspace& ws, const std::string& what, const Json& with) {
    if (what == "building.modules") return run(ws, with);
    if (what == "building.live") return live(ws, with.str());
    return {};
}

} // namespace nemi::editor
