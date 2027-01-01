#include "MapOps.h"
#include "SoundGenOps.h"
#include "engine/game/GameData.h"
#include "engine/nav/MapGrid.h"

#include <algorithm>
#include <filesystem>
#include <stdexcept>

namespace fs = std::filesystem;

namespace nemi::editor {
namespace {

Json str(const std::string& s) { return Json::string(s); }
Json whole(int64_t n) { return Json::number(n); }
Json sizeOf(const MapData& d) { return Json::parse("[" + std::to_string(d.w) + "," + std::to_string(d.h) + "]"); }

void brush(Workspace& ws, const Json& with) {
    MapDoc& map = ws.map;
    const std::string layer = with.getStr("layer"), resource = with.getStr("resource");
    const Json& value = with["value"];
    const bool round = with.has("circle");
    const auto at = [&](size_t i) { return int(with[round ? "circle" : "rect"][i].integer()); };
    const int a = at(0), b = at(1), c = at(2), d = round ? 0 : at(3);
    const int number = value.isNumber() ? int(std::clamp<int64_t>(value.integer(), -1000000, 1000000)) : 0;
    const char letter = value.isString() ? value.str()[0] : '.';
    if (layer == "fields" && ws.project.rules.findResource(resource) < 0) throw std::runtime_error("unknown resource '" + resource + "'");
    map.beginEdit();
    if (layer == "cells") round ? map.paint(a, b, c, letter) : map.paintRect(a, b, c, d, letter);
    if (layer == "levels") round ? map.setLevel(a, b, c, number) : map.setLevelRect(a, b, c, d, number);
    if (layer == "heights") map.raise(a, b, c, number);
    if (layer == "fields") round ? map.paintField(a, b, c, resource, number) : map.paintFieldRect(a, b, c, d, resource, number);
    if (layer == "regions") round ? map.paintRegion(a, b, c, letter) : map.paintRegionRect(a, b, c, d, letter);
    if (with.has("name")) map.data.regionNames[letter] = with.getStr("name");
}

bool nameRegion(MapDoc& map, char letter, const std::string& name) {
    auto& names = map.data.regionNames;
    const auto now = names.find(letter);
    if (now == names.end() ? name.empty() : now->second == name) return false;
    map.beginEdit();
    if (name.empty()) names.erase(letter);
    else names[letter] = name;
    return true;
}

Json shape(MapDoc& map, const Json& with) {
    if (with.has("resize")) map.resize(int(with["resize"][0].integer()), int(with["resize"][1].integer()));
    if (with.has("corners")) map.setCorners(with.getBool("corners"));
    if (with.has("mirror")) with.getStr("mirror") == "point" ? map.mirrorPoint() : map.mirrorHorizontal();
    if (with.has("history")) with.getStr("history") == "undo" ? map.undo() : map.redo();
    Json out = Json::object();
    out.set("size", sizeOf(map.data));
    out.set("corners", Json::fromBool(!map.data.corners.empty()));
    return out;
}

Json regions(const MapData& d) {
    Json names = Json::object(), out = Json::object();
    for (const auto& [letter, name] : d.regionNames) names.set(std::string(1, letter), str(name));
    out.set("cells", str(std::string(d.regions.begin(), d.regions.end())));
    out.set("names", names);
    return out;
}

// The lowest and the highest corner, and how many there are; null without one.
Json cornersOf(const std::vector<int16_t>& corners) {
    if (corners.empty()) return {};
    const auto [low, high] = std::minmax_element(corners.begin(), corners.end());
    Json out = Json::array();
    for (const int64_t n : {int64_t(*low), int64_t(*high), int64_t(corners.size())}) out.push(whole(n));
    return out;
}

Json facts(const Workspace& ws) {
    const MapDoc& map = ws.map;
    const MapData& d = map.data;
    Json out = Json::object(), keys = Json::array(), bodies = Json::array();
    out.set("name", str(d.name));
    out.set("file", mapNeed(ws, "file"));
    out.set("width", whole(d.w));
    out.set("height", whole(d.h));
    out.set("dirty", Json::fromBool(map.dirty));
    out.set("players", mapNeed(ws, "players"));
    out.set("entities", whole(int64_t(d.entities.size())));
    out.set("roads", whole(int64_t(d.roads.size())));
    out.set("corners", cornersOf(d.corners));
    out.set("cornersFile", str(map.cornersFileName()));
    const auto model = ws.project.rules.terrain.model;
    out.set("model", str(model == game::TerrainModel::Heightfield ? "heightfield" : model == game::TerrainModel::Flat ? "flat" : "levels"));
    for (const auto& [name, value] : d.extra.members()) keys.push(str(name));
    out.set("extraBlocks", keys);
    for (const auto& b : d.bodies) {
        Json one = Json::object();
        one.set("id", str(b.id));
        one.set("meta", b.meta);
        one.set("faceSize", whole(b.faceSize));
        one.set("corners", cornersOf(b.corners));
        one.set("cornersFile", str(map.bodyCornersFileName(b)));
        one.set("entities", whole(std::count_if(d.entities.begin(), d.entities.end(), [&b](const DocEntity& e) { return e.at.isObject() && e.at.getStr("body") == b.id; })));
        bodies.push(std::move(one));
    }
    out.set("bodies", bodies);
    out.set("world", d.worldExtra);
    return out;
}

Json objectRow(const MapData& d, size_t i) {
    const DocEntity& e = d.entities[i];
    Json out = Json::object();
    out.set("index", whole(int64_t(i)));
    out.set("id", str(e.id));
    out.set("type", str(e.type));
    out.set("owner", whole(e.owner));
    out.set("x", exactNumber(e.x));
    out.set("z", exactNumber(e.z));
    out.set("garrison", whole(e.garrison));
    out.set("amount", exactNumber(e.amount));
    return out;
}

// All objects, or the one with that "id" or "index" if there is one.
Json objects(const MapDoc& map, const Json& with) {
    const size_t count = map.data.entities.size();
    const bool one = with.has("id") || with.has("index");
    const int64_t place = with.has("id") ? map.findEntity(with.getStr("id")) : with["index"].integer();
    Json out = Json::array();
    for (size_t i = one ? size_t(std::max<int64_t>(place, 0)) : 0; i < count && (!one || int64_t(i) == place); ++i) out.push(objectRow(map.data, i));
    return out;
}

Json typeOf(const Workspace& ws, const std::string& id) {
    const int found = ws.project.rules.findType(id);
    if (found < 0) return {};
    const auto& type = ws.project.rules.types[size_t(found)];
    Json out = Json::object();
    out.set("name", str(type.name));
    out.set("structure", Json::fromBool(type.structure));
    out.set("wide", whole(type.footprintW));
    out.set("high", whole(type.footprintH));
    out.set("objects", whole(int64_t(ws.map.data.entities.size())));
    return out;
}

bool toggleRoad(MapDoc& map, const Json& ends) {
    const auto place = [&map](const Json& end) { return end.isString() ? map.findEntity(end.str()) : int(end.integer()); };
    return map.toggleRoad(place(ends[0]), place(ends[1]));
}

Json issues(const Workspace& ws) {
    Json out = Json::array();
    for (const auto& issue : ws.map.validate(ws.project.rules, ws.project.rulesJson)) {
        Json one = Json::object();
        one.set("error", Json::fromBool(issue.error));
        one.set("text", str(issue.text));
        if (!issue.key.empty()) one.set("key", str(issue.key));
        if (issue.entity >= 0) one.set("entity", whole(issue.entity));
        out.push(std::move(one));
    }
    return out;
}

// ---- the document

// The bytes of sidecar files are no text: they stay out of answers, and come back into a document that is put together again.
constexpr const char* kBytes[] = {"cornersBlob", "blob", "splatBlob"};

void dropBytes(Json& doc) {
    for (const char* name : kBytes) if (doc.isObject()) doc.erase(name);
    if (doc.isObject()) for (auto& [name, value] : doc.membersMut()) dropBytes(value);
    if (doc.isArray()) for (Json& value : doc.itemsMut()) dropBytes(value);
}

void withBytes(Json& doc, const Json& from) {
    if (doc.isArray() && from.isArray())
        for (size_t i = 0; i < std::min(doc.size(), from.size()); ++i) withBytes(doc.at(i), from[i]);
    if (!doc.isObject() || !from.isObject()) return;
    for (const char* name : kBytes) if (from.has(name) && !doc.has(name)) doc.set(name, from[name]);
    for (auto& [name, value] : doc.membersMut()) withBytes(value, from[name]);
}

Json document(const MapDoc& map, const Json& with) {
    Json all = map.toJson();
    const std::string name = with.getStr("member");
    if (!with.getBool("grids")) {
        all.erase("terrain");
        all.erase("fields");
        all.member("regions").erase("rows");
    }
    Json out = name.empty() ? std::move(all) : Json::object();
    if (!name.empty() && all.has(name)) out.set(name, all[name]);
    for (const char* place : {"terrain", "world"}) if (Json* part = out.find(place)) dropBytes(*part);
    return out;
}

void putDocument(MapDoc& map, const std::string& name, const Json& value) {
    const Json now = map.toJson();
    Json next = value;
    if (!name.empty()) (next = now).set(name, value);
    for (const char* place : {"terrain", "world"}) if (Json* part = next.find(place)) withBytes(*part, now[place]);
    MapData made;
    std::string error;
    if (!MapDoc::parseJson(next, made, &error)) throw std::runtime_error(error);
    const MapData& old = map.data;
    if (made.w == old.w && made.h == old.h && next["terrain"]["detail"].isObject()) { // only a file of a map brings the finer ground
        made.detailScale = old.detailScale;
        made.detail = old.detail;
        made.detailSplat = old.detailSplat;
        made.detailFile = old.detailFile;
    }
    map.beginEdit();
    map.data = std::move(made);
    map.touched();
}

// ---- files

std::string placeOf(const Workspace& ws, const std::string& file) { return fs::path(file).is_absolute() ? file : ws.project.dir + "/" + file; }

Json openMap(Workspace& ws, const std::string& name) {
    const std::string file = placeOf(ws, name);
    std::string error;
    if (!ws.map.load(file, &error)) throw std::runtime_error(error);
    Json out = Json::object();
    out.set("file", str(ws.relative(file)));
    out.set("size", sizeOf(ws.map.data));
    return out;
}

Json saveMap(Workspace& ws, const std::string& name) {
    const std::string file = placeOf(ws, name);
    std::error_code ec;
    fs::create_directories(fs::path(file).parent_path(), ec);
    std::string error;
    if (!ws.map.save(file, &error)) throw std::runtime_error(error);
    Json out = Json::object();
    out.set("file", str(ws.relative(file)));
    out.set("name", str(ws.map.data.name));
    return out;
}

Json newMap(MapDoc& map, const Json& with) {
    const auto side = [&with](size_t i) { return std::clamp(int(with["size"][i].integer()), 8, game::kMaxMapSize); };
    map.reset(side(0), side(1));
    if (with.has("name")) map.data.name = with.getStr("name");
    return sizeOf(map.data);
}

Json filesOfMaps(const Workspace& ws) {
    Json out = Json::array();
    std::error_code ec;
    for (const auto& e : fs::directory_iterator(ws.mapsDir(), ec)) out.push(str(e.path().filename().string()));
    return out;
}

void setThing(DocEntity& e, const Json& with) {
    for (const auto& [name, value] : with.members()) {
        if (name == "type") e.type = value.str();
        else if (name == "owner") e.owner = int(value.integer());
        else if (name == "x") e.x = float(value.toDouble());
        else if (name == "z") e.z = float(value.toDouble());
        else if (name == "id") e.id = value.str();
        else if (name == "at") e.at = value; // a place of a planet
        else if (name == "garrison") e.garrison = int(value.integer());
        else if (name == "amount") e.amount = float(value.toDouble());
        else if (value.isNull()) e.extra.erase(name);
        else e.extra.set(name, value);
    }
}

} // namespace

void changeThings(MapDoc& map, const Json& things) {
    auto& all = map.data.entities;
    for (const auto& change : things["set"].items()) setThing(all.at(size_t(change[size_t(0)].integer())), change[size_t(1)]);
    for (const auto& at : things["remove"].items()) {
        const auto i = ptrdiff_t(at.integer());
        map.data.removeRoadEndpoint(int(i));
        all.erase(all.begin() + i);
    }
    for (const auto& one : things["add"].items()) setThing(all.emplace_back(), one);
}

void changeMapPart(MapDoc& map, const std::string& name, const Json& value) {
    if (name == "players") map.data.players = playersFrom(value);
    else if (value.isNull()) map.data.extra.erase(name);
    else map.data.extra.set(name, value);
}

Json mapNeed(const Workspace& ws, const std::string& name) {
    const MapData& d = ws.map.data;
    if (name == "size") return sizeOf(d);
    if (name == "world") return Json::fromBool(d.worldSpace);
    if (name == "kind") return str(d.worldSpace ? "scene" : d.planet() ? "planet" : "flat");
    if (name == "path") return str(ws.map.path);
    if (name == "revision") return str(std::to_string(ws.map.revision));
    if (name == "file") return str(ws.map.path.empty() ? "" : ws.relative(ws.map.path));
    if (name == "players") return playersJson(d.players);
    if (name.starts_with("extra.")) return d.extra[name.substr(6)];
    if (name != "surfaces") return d.extra[name];
    Json out = Json::object();
    for (const auto& b : d.bodies) out.set(b.id, whole(b.faceSize));
    return out;
}

std::optional<Json> mapAnswer(Workspace& ws, const std::string& what, const Json& with) {
    if (!what.starts_with("map.")) return {};
    const std::string part = what.substr(4);
    if (part == "brush") { brush(ws, with); return Json::fromBool(true); }
    if (part == "region") return Json::fromBool(nameRegion(ws.map, with[size_t(0)].str()[0], with[size_t(1)].str()));
    if (part == "regions") return regions(ws.map.data);
    if (part == "shape") return shape(ws.map, with);
    if (part == "facts") return facts(ws);
    if (part == "letters") return str(ws.map.ascii(int(std::clamp<int64_t>(with.integer(), 1, 1000000))));
    if (part == "check") return issues(ws);
    if (part == "objects") return objects(ws.map, with);
    if (part == "type") return typeOf(ws, with.str());
    if (part == "road") return Json::fromBool(toggleRoad(ws.map, with));
    if (part == "ai") { game::parseAIPlayerRules(with["ai"], with.getStr("where")); return Json::fromBool(true); }
    if (part == "document") return document(ws.map, with);
    if (part == "put") { putDocument(ws.map, with.getStr("member"), with["value"]); return Json::fromBool(true); }
    if (part == "files") return filesOfMaps(ws);
    if (part == "open") return openMap(ws, with.str());
    if (part == "save") return saveMap(ws, with.str());
    if (part == "new") return newMap(ws.map, with);
    return {};
}

} // namespace nemi::editor
