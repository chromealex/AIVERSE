// Builds the houses and bridges that apps/editor/fledge/building_ops.fdg asks for and writes them into content/ of the open game.
#include "BuildingBridgeOps.h"
#include "SoundGenOps.h"
#include "engine/buildings/BuildingGlbWriter.h"
#include "engine/toolkit/BridgeGenerator.h"
#include "engine/toolkit/BuildingFeatureGenerator.h"
#include <filesystem>
#include <fstream>
#include <stdexcept>

namespace fs = std::filesystem;

namespace nemi::editor {
namespace {
using namespace nemi::lib::systems;

Json whole(uint64_t v) { return Json::number(int64_t(v)); }
float real(const Json& with, const char* key, float otherwise) { return with.has(key) ? float(with[key].toDouble()) : otherwise; }

template <class... T> Json spot(T... v) {
    Json a = Json::array();
    (a.push(exactNumber(double(v))), ...);
    return a;
}

BuildingStyle styleOf(const Workspace& ws, const Json& with) {
    const std::string id = with.getStr("style");
    return readBuildingStyle(buildingFile(ws, "building-styles", id + ".json"), "building-styles/" + id);
}

fs::path fileIn(const Workspace& ws, const char* folder, const Json& with) {
    const fs::path dir = fs::path(ws.project.dir) / "content" / folder;
    fs::create_directories(dir);
    return dir / (with.getStr("name") + ".glb");
}

Json built(const StyledStructure& st, const fs::path& file) {
    Json levels = Json::array(), out = Json::object();
    for (const auto& lv : st.visualLods) {
        Json o = Json::object();
        o.set("detailLevel", whole(lv.detailLevel));
        o.set("maxPixels", exactNumber(lv.maxPixels));
        o.set("triangles", whole(lv.mesh.triangles()));
        levels.push(std::move(o));
    }
    const auto &a = st.mesh.boundsMin, &b = st.mesh.boundsMax;
    out.set("path", Json::string(file.string()));
    out.set("bytes", whole(fs::file_size(file)));
    out.set("triangles", whole(st.mesh.triangles()));
    out.set("visualLods", std::move(levels));
    out.set("boundsMin", spot(a[0], a[1], a[2]));
    out.set("boundsMax", spot(b[0], b[1], b[2]));
    return out;
}

Json rooms(const Workspace& ws, const Json& with) {
    const auto style = styleOf(ws, with);
    const Json written = with.has("recipe") ? with["recipe"] : buildingFile(ws, "building-recipes", with.getStr("recipeFile"));
    const std::string name = with.getStr("name");
    auto recipe = readFunctionalBuildingRecipe(written, name);
    recipe.width = real(with, "width", recipe.width);
    recipe.height = real(with, "height", recipe.height);
    recipe.depth = real(with, "depth", recipe.depth);
    recipe.footingDepth = real(with, "footingDepth", recipe.footingDepth);
    if (with["seed"].isNumber()) recipe.seed = uint64_t(with.getInt("seed"));
    if (with.has("pgsExterior")) recipe.pgsExterior = with.getBool("pgsExterior");
    if (with.has("facadeSign")) recipe.facadeSign = with.getStr("facadeSign");
    if (BuildingDetailMode(with.getInt("detail")) == BuildingDetailMode::Strata) {
        recipe.detailMode = 1;
        if (const auto most = uint32_t(with.getInt("targetTriangles"))) recipe.targetTriangles = most;
    }
    const auto yaw = uint32_t(with.getInt("yaw"));
    auto res = generateFunctionalBuilding(style, recipe, {}, yaw);
    if (!res) throw std::runtime_error(res.error);
    const auto file = fileIn(ws, "GeneratedBuildings", with);
    buildingExport::Glb glb;
    if (with.getBool("lods")) {
        generateFunctionalBuildingVisualLods(style, recipe, res, {}, yaw);
        glb.addSemanticLods(res.building, name);
    } else glb.add(res.building.mesh, name, &res.building);
    glb.addLights(res.building.lights);
    glb.write(file.string());
    std::ofstream(file.string() + ".recipe.json", std::ios::binary) << written.dump(2);

    Json out = built(res.building, file), stairs = Json::array(), ways = Json::array();
    for (const auto& s : res.graph.stairs) {
        Json o = Json::object();
        o.set("kind", Json::string(buildingStairKindName(s.kind)));
        o.set("material", Json::string(buildingStairMaterialName(s.material)));
        o.set("floor", Json::number(int64_t(s.floor)));
        o.set("riser", exactNumber(s.riser));
        o.set("tread", exactNumber(s.tread));
        o.set("blondel", exactNumber(s.blondelSum));
        o.set("totalSteps", whole(s.totalSteps));
        o.set("landingDepthM", exactNumber(s.landingDepth));
        stairs.push(std::move(o));
    }
    for (const auto& w : res.graph.exteriorAccess) {
        Json o = Json::object();
        o.set("id", Json::string(w.id));
        o.set("kind", Json::string(buildingFeatureName(w.kind)));
        o.set("side", Json::string(buildingFeatureSideName(w.side)));
        o.set("floorFrom", Json::number(int64_t(w.floorFrom)));
        o.set("floorTo", Json::number(int64_t(w.floorTo)));
        o.set("safetyCage", Json::fromBool(w.safetyCage));
        o.set("entry", spot(w.entryX, w.entryY, w.entryZ));
        o.set("exit", spot(w.exitX, w.exitY, w.exitZ));
        ways.push(std::move(o));
    }
    out.set("stairs", std::move(stairs));
    out.set("exteriorAccess", std::move(ways));
    return out;
}

Json house(const Workspace& ws, const Json& with) {
    const auto style = styleOf(ws, with);
    const std::string name = with.getStr("name"), kind = with.getStr("structure");
    StructureSize size{};
    if (with.has("width") && with.has("height") && with.has("depth")) size = {real(with, "width", 0), real(with, "height", 0), real(with, "depth", 0)};
    const BuildingGenerationOptions how{BuildingDetailMode(with.getInt("detail")), uint32_t(with.getInt("targetTriangles")),
        real(with, "footingDepth", 0), WindowLightingMode(with.getInt("windowLighting")), with.getStr("facadeSign")};
    const auto seed = uint64_t(with.getInt("seed"));
    const auto yaw = uint32_t(with.getInt("yaw"));
    auto st = dressStructure(style, kind, seed, {}, yaw, size, how);
    if (st.mesh.vertices.empty()) throw std::runtime_error(st.fitError.empty() ? "unknown structure kind or invalid dimensions" : st.fitError);
    const auto file = fileIn(ws, "GeneratedBuildings", with);
    buildingExport::Glb glb;
    if (with.getBool("lods")) {
        generateStructureVisualLods(style, kind, seed, {}, yaw, size, st, how);
        glb.addSemanticLods(st, name);
    } else glb.add(st.mesh, name);
    glb.write(file.string());
    return built(st, file);
}

Json bridge(const Workspace& ws, const Json& with) {
    BridgeSpec spec;
    spec.scheme = parseBridgeScheme(with.getStr("scheme"));
    spec.material = parseBridgeMaterial(with.getStr("material"));
    spec.length = real(with, "length", spec.length);
    spec.deckHeight = real(with, "height", spec.deckHeight);
    spec.width = real(with, "width", spec.width);
    spec.spans = uint32_t(with.getInt("spans", spec.spans));
    spec.waterLevel = real(with, "waterLevel", spec.waterLevel);
    spec.footingDepth = real(with, "footingDepth", spec.footingDepth);
    spec.openFraction = real(with, "openFraction", spec.openFraction);
    spec.sidewalks = with.getBool("sidewalks", true);
    spec.streetLamps = with.getBool("streetLamps", true);
    spec.seed = uint64_t(with.getInt("seed"));
    spec.targetTriangles = uint32_t(with.getInt("targetTriangles"));
    spec.detail = BuildingDetailMode(with.getInt("detail"));
    const auto style = styleOf(ws, with);
    const auto yaw = uint32_t(with.getInt("yaw"));
    const std::string name = with.getStr("name");
    auto br = generateBridge(style, spec, {}, yaw);
    if (!br) throw std::runtime_error(br.error);
    const auto file = fileIn(ws, "GeneratedBridges", with);
    buildingExport::Glb glb;
    if (with.getBool("lods")) {
        generateBridgeVisualLods(style, spec, br, {}, yaw);
        glb.addSemanticLods(br.structure, name);
    } else glb.add(br.structure.mesh, name);
    glb.write(file.string());

    Json out = built(br.structure, file), piers = Json::array(), pontoons = Json::array(), gates = Json::array();
    out.set("material", Json::string(bridgeMaterialName(spec.material)));
    out.set("mainSpan", exactNumber(br.mainSpan));
    out.set("girderDepth", exactNumber(br.girderDepth));
    out.set("deckTopY", exactNumber(br.deckTopY));
    out.set("clearNavigationHeight", exactNumber(br.clearNavigationHeight));
    out.set("trafficPassable", Json::fromBool(br.trafficPassable));
    for (const auto& p : br.piers) {
        Json o = Json::object();
        o.set("x", exactNumber(p.x));
        o.set("z", exactNumber(p.z));
        o.set("bottomY", exactNumber(p.bottomY));
        o.set("topY", exactNumber(p.topY));
        o.set("width", exactNumber(p.width));
        o.set("inWater", Json::fromBool(p.inWater));
        o.set("hasCutwater", Json::fromBool(p.hasCutwater));
        piers.push(std::move(o));
    }
    for (const auto& p : br.pontoons) {
        Json o = Json::object();
        o.set("x", exactNumber(p.x));
        o.set("y", exactNumber(p.y));
        o.set("z", exactNumber(p.z));
        o.set("length", exactNumber(p.length));
        o.set("width", exactNumber(p.width));
        o.set("draft", exactNumber(p.draft));
        pontoons.push(std::move(o));
    }
    for (const auto& g : br.structure.gates) gates.push(spot(float(g.x.toDouble()), float(g.y.toDouble()), float(g.z.toDouble())));
    out.set("piers", std::move(piers));
    out.set("pontoons", std::move(pontoons));
    out.set("gates", std::move(gates));
    return out;
}
} // namespace

Json buildingFile(const Workspace& ws, const char* folder, const std::string& name) {
    return Json::parseFile((fs::path(ws.engineDir) / "engine" / "assets" / folder / name).string());
}

std::optional<Json> buildingAnswer(Workspace& ws, const std::string& what, const Json& with) {
    if (what == "building.house") return house(ws, with);
    if (what == "building.rooms") return rooms(ws, with);
    if (what == "building.bridge") return bridge(ws, with);
    return buildingModuleAnswer(ws, what, with);
}

} // namespace nemi::editor
