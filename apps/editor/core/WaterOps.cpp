#include "WaterOps.h"
#include "engine/world/NereidFlowAuthoring.h"
#include "apps/editor/AuthoringWater.h"
#include "apps/editor/fledge/WaterCells.h"
#include <algorithm>
#include <map>
#include <stdexcept>

namespace nemi::editor {

using namespace game::water;

namespace {

ShoreTypes types(const Workspace& ws) { return loadShoreTypes(ws.project.rulesJson["shoreTypes"]); }

Json metres(double v) { return Json::number(v, 1); }
Json count(int64_t n) { return Json::number(n); }

// Both ends and what bends them of every spline road (cells).
std::vector<float> roadCurves(const Json& roads) {
    std::vector<float> out;
    if (!roads.isObject()) return out;
    using Place = std::array<float, 2>;
    const auto place = [](const Json& x, const Json& z) { return Place{float(x.toDouble()), float(z.toDouble())}; };
    std::map<int64_t, Place> nodes;
    for (const auto& n : roads["nodes"].items()) nodes[n.getInt("id")] = place(n["x"], n["z"]);
    for (const auto& e : roads["edges"].items()) {
        const auto a = nodes.find(e.getInt("a")), b = nodes.find(e.getInt("b"));
        if (a == nodes.end() || b == nodes.end()) continue;
        const auto bend = [&](const char* key, const Place& other) {
            const Json& c = e[key];
            return c.isArray() && c.size() >= 2 ? place(c[size_t(0)], c[size_t(1)]) : other;
        };
        for (const Place& p : {a->second, bend("c1", a->second), bend("c2", b->second), b->second}) out.insert(out.end(), p.begin(), p.end());
    }
    return out;
}

// The layer of tiles of a map as one letter for each cell, 0 where it has none.
struct TileLetters {
    Json* rows = nullptr;
    std::vector<uint8_t> letters;

    explicit TileLetters(MapData& d) {
        if (Json* tiles = d.extra.find("tiles"); tiles && tiles->isObject()) rows = tiles->find("rows");
        if (!rows || !rows->isArray() || int(rows->size()) != d.h) rows = nullptr;
        if (!rows) return;
        letters.resize(size_t(d.w) * size_t(d.h));
        for (size_t y = 0; y < size_t(d.h); ++y) {
            const std::string row = rows->at(y).str();
            std::copy_n(row.begin(), std::min(row.size(), size_t(d.w)), letters.begin() + ptrdiff_t(y * size_t(d.w)));
        }
    }
    void write(size_t wide) const {
        for (size_t y = 0; rows && y < rows->size(); ++y) {
            std::string row = rows->at(y).str();
            const std::string old = row;
            std::copy_n(letters.begin() + ptrdiff_t(y * wide), std::min(row.size(), wide), row.begin());
            if (row != old) rows->at(y) = Json::string(row);
        }
    }
};

uint8_t letter(const Json& text) { return text.str().empty() ? uint8_t(0) : uint8_t(text.str()[0]); }

uint8_t tileFor(const Network& n, const char* what) {
    const auto it = n.tiles.find(what);
    return it == n.tiles.end() || it->second.empty() ? uint8_t(0) : uint8_t(it->second[0]);
}

std::vector<int32_t> changedBefore(const Json& cells) {
    std::vector<int32_t> out;
    for (const auto& c : cells.items()) {
        if (!c.isArray() || c.size() < 2) continue;
        const int64_t at = c[size_t(0)].integer();
        out.push_back(at < 0 || at > INT32_MAX ? -1 : int32_t(at));
        out.push_back(c[size_t(1)].isString() ? letter(c[size_t(1)]) : '.');
        out.push_back(c.size() > 2 ? letter(c[size_t(2)]) : 0);
    }
    return out;
}

Json changedNow(std::span<const int32_t> list) {
    Json out = Json::array();
    for (size_t i = 0; i + 2 < list.size(); i += 3) {
        Json c = Json::array();
        c.push(count(list[i]));
        for (size_t k = 1; k < 3; ++k) if (k == 1 || list[i + k]) c.push(Json::string(std::string(1, char(list[i + k]))));
        out.push(std::move(c));
    }
    return out;
}

Json bankOf(const Body& body, const Bank& bank) {
    Json k = Json::object(), pieces = Json::array(), sums = Json::object();
    k.set("side", count(bank.side));
    k.set("length", metres(double(bank.length)));
    double open = 0; // the land side is water too (a mouth): no shore there
    for (size_t i = 1; i < bank.pts.size(); ++i) if (bank.pts[i].open && bank.pts[i - 1].open) open += double(bank.pts[i].s - bank.pts[i - 1].s);
    if (open > 0.5) k.set("openMetres", metres(open));
    std::map<std::string, double> by;
    for (const auto& s : body.shores) {
        if (s.side != bank.side) continue;
        by[s.type] += double(s.to - s.from);
        Json q = Json::object();
        q.set("from", metres(double(s.from)));
        q.set("to", metres(double(s.to)));
        q.set("type", Json::string(s.type));
        if (!s.generated) q.set("manual", Json::fromBool(true));
        pieces.push(std::move(q));
    }
    for (const auto& [type, length] : by) sums.set(type, metres(length));
    k.set("metres", std::move(sums));
    k.set("segments", std::move(pieces));
    return k;
}

Json bodiesOf(const Network& n, const Geometry& g) {
    Json bodies = Json::array();
    for (const auto& body : n.bodies) {
        Json b = Json::object(), banks = Json::array();
        b.set("id", count(body.id));
        b.set("kind", Json::string(kindName(body.kind)));
        for (const auto& bank : g.banks) if (n.bodies[size_t(bank.body)].id == body.id) banks.push(bankOf(body, bank));
        b.set("banks", std::move(banks));
        bodies.push(std::move(b));
    }
    return bodies;
}

// [x, z, cells] of every piece of land after the first: needs a bridge.
void tellLand(Json& r, std::span<const int32_t> land, int wide) {
    const size_t parts = land.size() / 2;
    r.set("landParts", count(int64_t(parts)));
    if (parts < 2) return;
    Json apart = Json::array();
    for (size_t i = 1; i < parts; ++i) {
        Json q = Json::array();
        for (const int32_t v : {land[2 * i + 1] % wide, land[2 * i + 1] / wide, land[2 * i]}) q.push(count(v));
        apart.push(std::move(q));
    }
    r.set("separatedLand", std::move(apart));
    r.set("warning", Json::string(std::to_string(parts) + " land parts without a bridge between them (spline road bridges join them)"));
}

// Writes `n` into the map instead of what the last time wrote, and keeps it there with its new shores and what it changed.
Json bake(Workspace& ws, Network n) {
    MapData& d = ws.map.data;
    const ShoreTypes T = types(ws);
    const int W = d.w, H = d.h;
    const std::span cells(reinterpret_cast<uint8_t*>(d.cells.data()), d.cells.size());
    TileLetters tiles(d);
    fledge::restoreWater(cells, tiles.letters, changedBefore(n.baked["cells"]));
    Geometry g = buildGeometry(n, W, H, T.cellMeters);
    const auto wet = waterCells(n, g, W, H, T.cellMeters);
    markOpen(g, wet, W, H);
    const auto roads = roadCurves(d.extra["roadNetwork"]);
    std::vector<uint8_t> built = fledge::roadCells(roads, W, H, 0);
    for (size_t i = 0; i < built.size(); ++i) built[i] = !wet[i] && (built[i] || d.cells[i] == '#' || d.cells[i] == '+'); // a bridge is no town
    classify(n, g, T, [&](int x, int z) { return built[size_t(z) * size_t(W) + size_t(x)] != 0; }, W, H);
    const auto written = fledge::writeWater(cells, tiles.letters, wet, cliffCells(n, g, T, W, H), tileFor(n, "water"), tileFor(n, "cliff"));
    tiles.write(size_t(W));
    Json baked = Json::object();
    baked.set("cells", changedNow(written.changed));
    n.baked = baked;
    if (n.empty()) d.extra.erase("waterNetwork");
    else d.extra.set("waterNetwork", networkToJson(n));
    Json r = Json::object();
    r.set("waterCells", count(written.water));
    r.set("cliffCells", count(written.cliffs));
    r.set("changedCells", count(int64_t(written.changed.size() / 3)));
    tellLand(r, fledge::landParts(cells, fledge::roadCells(roads, W, H, 1), W), W); // wider than a cell, so that slanting roads hold together
    r.set("bodies", bodiesOf(n, g));
    Json issues = Json::array();
    for (const auto& i : g.issues) issues.push(Json::string(i));
    if (issues.size()) r.set("issues", std::move(issues));
    return r;
}

Json shoreTypes(const Workspace& ws) {
    const ShoreTypes all = types(ws);
    Json list = Json::array(), r = Json::object();
    for (const auto& t : all.list) list.push(shoreTypeToJson(t));
    r.set("cellMeters", Json::number(double(all.cellMeters), 2));
    r.set("types", std::move(list));
    return r;
}

} // namespace

std::optional<Json> waterAnswer(Workspace& ws, const std::string& what, const Json& with) {
    if (what == "water.types") return shoreTypes(ws);
    if (what == "water.flow") editAuthoredWaterFlow(ws.map, with);
    if (what == "water.flow" || what == "water.state") return world::nereidFlowState(authoredWaterDocument(ws.map));
    if (what != "water.bake") return std::nullopt;
    Network n = parseNetwork(with, types(ws)); // says what is wrong
    ws.map.beginEdit();
    Json out = bake(ws, std::move(n)), last = Json::array();
    ws.map.touched();
    for (const int side : {ws.map.data.w, ws.map.data.h}) last.push(count(side - 1));
    out.set("last", std::move(last));
    return out;
}

} // namespace nemi::editor
