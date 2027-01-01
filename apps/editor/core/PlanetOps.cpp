#include "PlanetOps.h"
#include "PlanetForestDocument.h"
#include "apps/editor/fledge/EditorOps.h"
#include "apps/editor/fledge/Relief.h"
#include <algorithm>
#include <functional>
#include <map>
#include <stdexcept>
#include "engine/nav/MapGrid.h"
#include "engine/spatial/CubeSphere.h"

namespace nemi::editor {

using render::float3;

namespace {
// Per face size: float corner directions (RtsSphere, duplicates identical) and duplicate lists.
struct CornerCache {
    std::vector<float3> dirs;
    std::vector<int> canon;
};
const CornerCache& cornersOf(int N) {
    static std::map<int, CornerCache> cache;
    auto it = cache.find(N);
    if (it != cache.end()) return it->second;
    CornerCache c;
    spatial::CubeSphere cs(N);
    const int S = (N + 1) * (N + 1);
    c.dirs.resize(size_t(6 * S));
    c.canon.resize(size_t(6 * S));
    for (int f = 0; f < 6; ++f)
        for (int j = 0; j <= N; ++j)
            for (int i = 0; i <= N; ++i) {
                const int id = cs.cornerId(f, i, j);
                c.canon[size_t(id)] = cs.canonicalCorner(f, i, j);
                const Vec3 d = cs.cornerDir(f, i, j);
                c.dirs[size_t(id)] = {float(d.x.toDouble()), float(d.y.toDouble()), float(d.z.toDouble())};
            }
    for (size_t k = 0; k < c.dirs.size(); ++k) c.dirs[k] = c.dirs[size_t(c.canon[k])];
    return cache.emplace(N, std::move(c)).first->second;
}

} // namespace

DocBody* planetBody(MapDoc& doc, const std::string& id, std::string* err) {
    if (!doc.data.planet()) { if (err) *err = "the map has no world block (planets)"; return nullptr; }
    for (size_t i = 0; i < doc.data.bodies.size(); ++i) {
        DocBody& b = doc.data.bodies[i];
        if (b.id == id || std::to_string(i) == id) {
            if (!b.surface()) { if (err) *err = "body '" + id + "' has no surface"; return nullptr; }
            return &b;
        }
    }
    if (err) *err = "unknown body '" + id + "'";
    return nullptr;
}

float3 planetDir(int face, float a, float b, int N) {
    const auto way = fledge::faceWay(std::clamp(face, 0, 5), a, b, N);
    return {way.x, way.y, way.z};
}

static int planetSculpt(MapDoc& doc, const std::string& id, Sculpt op, float3 dir, float radius, float strength, uint32_t seed) {
    DocBody* body = planetBody(doc, id);
    if (!body) return 0;
    const CornerCache& cc = cornersOf(body->faceSize);
    std::vector<int16_t>& items = body->corners;
    items.resize(cc.dirs.size(), 0);
    const std::vector<int16_t> before = body->detailScale > 0 ? items : std::vector<int16_t>{};
    dir = render::normalize(dir);
    const int changed = fledge::sculptPlanet(items, body->faceSize, {&cc.dirs[0].x, cc.dirs.size() * 3}, cc.canon, brushOf(op),
                                             {dir.x, dir.y, dir.z, radius, strength, 0, seed});
    if (changed < 0) return 0;
    if (!before.empty() && changed) planetDetailFollowCorners(*body, before);
    doc.touched();
    return changed;
}

static int paintCells(MapDoc& doc, const std::string& id, float3 dir, float radius, const std::function<bool(DocBody&, int, int, int)>& set) {
    DocBody* body = planetBody(doc, id);
    if (!body) return 0;
    const int N = body->faceSize;
    dir = render::normalize(dir);
    int changed = 0;
    for (const int cell : fledge::cellsUnder(N, {dir.x, dir.y, dir.z}, radius))
        if (set(*body, cell / (N * N), cell % N, cell / N % N)) ++changed;
    if (changed) doc.touched();
    return changed;
}

static int planetPaint(MapDoc& doc, const std::string& id, float3 dir, float radius, char cell) {
    return paintCells(doc, id, dir, radius, [cell](DocBody& b, int f, int x, int y) {
        char& c = b.cells[b.cellIndex(f, x, y)];
        if (c == cell) return false;
        c = cell;
        return true;
    });
}

// material rows per face: faces[f].material (digits 0..3, '.' = by cell kind), kept in DocBody::faceExtra
static int planetMaterial(MapDoc& doc, const std::string& id, float3 dir, float radius, int layer) {
    DocBody* body = planetBody(doc, id);
    if (!body) return 0;
    const int N = body->faceSize;
    std::vector<std::vector<std::string>> rows(6, std::vector<std::string>(size_t(N), std::string(size_t(N), '.')));
    for (int f = 0; f < 6 && f < int(body->faceExtra.size()); ++f) {
        const Json& r = body->faceExtra[size_t(f)]["material"];
        for (size_t y = 0; y < r.size() && int(y) < N; ++y) {
            const std::string t = r[y].str();
            for (size_t x = 0; x < t.size() && int(x) < N; ++x) rows[size_t(f)][y][x] = t[x];
        }
    }
    const char v = layer >= 0 && layer <= 3 ? char('0' + layer) : '.';
    bool touchedFace[6] = {};
    const int n = paintCells(doc, id, dir, radius, [&](DocBody&, int f, int x, int y) {
        char& c = rows[size_t(f)][size_t(y)][size_t(x)];
        if (c == v) return false;
        c = v; touchedFace[f] = true;
        return true;
    });
    body->faceExtra.resize(6, Json::object());
    for (int f = 0; f < 6; ++f) {
        if (!touchedFace[f]) continue;
        Json a = Json::array();
        for (auto& r : rows[size_t(f)]) a.push(Json::string(r));
        body->faceExtra[size_t(f)].set("material", a);
    }
    return n;
}

namespace {

DocBody& bodyOf(MapDoc& map, const std::string& id) {
    std::string error;
    DocBody* body = planetBody(map, id, &error);
    if (!body) throw std::runtime_error(error);
    return *body;
}

// The ways from the middle of a body to the places of a brush: "dir", or "points" on a "face".
std::vector<float3> waysOf(const Json& with, int cells) {
    const auto pair = [](const Json& at, size_t i) { return float(at[i].toDouble()); };
    if (const Json& way = with["dir"]; way.isArray()) return {render::normalize({pair(way, 0), pair(way, 1), pair(way, 2)})};
    std::vector<float3> out;
    for (const auto& at : with["points"].items()) out.push_back(planetDir(int(with.getInt("face")), pair(at, 0), pair(at, 1), cells));
    return out;
}

Json sculpted(Workspace& ws, const Json& with) {
    const std::string id = with.getStr("body");
    const DocBody& body = bodyOf(ws.map, id);
    Sculpt brush = Sculpt::Raise;
    if (!parseSculpt(with.getStr("op"), brush)) throw std::runtime_error("unknown brush");
    const auto number = [&with](const char* key) { return float(with[key].toDouble()); };
    const auto seed = uint32_t(with.getInt("seed"));
    ws.map.beginEdit();
    int changed = 0;
    for (const float3 way : waysOf(with, body.faceSize)) {
        std::string error;
        const int count = with.getBool("detail") ? planetDetailSculpt(ws, id, brush, way, number("radius"), number("strength"), number("hardness"), seed, &error)
                                                 : planetSculpt(ws.map, id, brush, way, number("radius"), number("strength"), seed);
        if (count < 0) throw std::runtime_error(error);
        changed += count;
    }
    Json out = Json::object();
    out.set("changed", Json::number(int64_t(changed)));
    out.set("scale", Json::number(int64_t(body.detailScale)));
    return out;
}

Json painted(MapDoc& map, const Json& with) {
    const std::string id = with.getStr("body");
    const float3 way = waysOf(with, bodyOf(map, id).faceSize).at(0);
    const float radius = float(with["radius"].toDouble());
    map.beginEdit();
    return Json::number(int64_t(with.has("cell") ? planetPaint(map, id, way, radius, with.getStr("cell")[0]) : planetMaterial(map, id, way, radius, int(with["layer"].integer()))));
}

void putRange(Json& to, const std::vector<int16_t>& heights) {
    if (heights.empty()) return;
    const auto [low, high] = std::minmax_element(heights.begin(), heights.end());
    to.set("low", Json::number(int64_t(*low)));
    to.set("high", Json::number(int64_t(*high)));
}

// The finer ground of a body; "scale" makes it anew, 0 takes it away.
Json finerGround(Workspace& ws, const Json& with) {
    DocBody& body = bodyOf(ws.map, with.getStr("body"));
    if (with["scale"].isNumber()) {
        const int scale = int(std::min<int64_t>(with.getInt("scale"), 16));
        ws.map.beginEdit();
        body.detail.clear();
        body.detailScale = 0;
        if (scale > 0) ensurePlanetDetail(ws, body, scale);
        else body.detailFile.clear();
        ws.map.touched();
    }
    Json out = Json::object();
    out.set("id", Json::string(body.id));
    out.set("scale", Json::number(int64_t(body.detailScale)));
    out.set("samples", Json::number(int64_t(body.detail.size())));
    putRange(out, body.detail);
    return out;
}

Json bodies(const MapData& data) {
    Json out = Json::object(), all = Json::array();
    for (const DocBody& body : data.bodies) {
        Json one = Json::object();
        one.set("id", Json::string(body.id));
        one.set("meta", body.meta);
        one.set("faceSize", Json::number(int64_t(body.faceSize)));
        one.set("scale", Json::number(int64_t(body.detailScale)));
        putRange(one, body.corners);
        all.push(std::move(one));
    }
    out.set("bodies", all);
    out.set("start", Json::string(data.worldExtra.getStr("start")));
    return out;
}

// Puts a forest into the map; its step to undo has the name of the action.
Json planted(MapDoc& map, const Json& rules, const Json& with, const std::string& action) {
    if (!putPlanetForest(map, rules, with["forest"], with["catalog"])) return Json::fromBool(false);
    if (map.undoDepth()) map.setHistoryLabel(map.undoId(map.undoDepth() - 1), "Planet forest: " + action);
    return Json::fromBool(true);
}

} // namespace

bool changePlanetForest(MapDoc& doc, const Json& rules, const std::string& action, const Json& params) {
    Json around = Json::object(), got = Json::array();
    around.set("dir", Json::string("."));
    got.push(studioPlanetForestDocument(doc, rules));
    around.set("got", got);
    const Json step = fledge::editorStep("planets", "planet_forest_" + action, params, around, {});
    return step.has("ask") && planted(doc, rules, step["ask"][size_t(1)], action).boolean();
}

std::optional<Json> planetAnswer(Workspace& ws, const std::string& what, const Json& with) {
    if (!what.starts_with("planet.")) return {};
    const std::string part = what.substr(7);
    if (part == "body") {
        Json out = Json::object();
        out.set("scale", Json::number(int64_t(bodyOf(ws.map, with.str()).detailScale)));
        return out;
    }
    if (part == "sculpt") return sculpted(ws, with);
    if (part == "paint") return painted(ws.map, with);
    if (part == "detail") return finerGround(ws, with);
    if (part == "bodies") return bodies(ws.map.data);
    if (part == "forest") return studioPlanetForestDocument(ws.map, ws.project.rulesJson);
    if (part == "plant") return planted(ws.map, ws.project.rulesJson, with, with.getStr("action"));
    return {};
}

} // namespace nemi::editor
