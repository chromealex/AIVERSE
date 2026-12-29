// Whole planet maps (docs/planets.md §4): a planet preset used as the map's "generate" builds the `world` block
// (bodies, per-face rows, corners, material), the players' starts and every object, from the template's world
// (bodies, orbits, visuals) or a default sun + planet + moon. Layouts: "shared" (all players on the main body,
// rotational symmetry about the polar axis, exact for 2 and 4 players), "separate" (every player on an identical
// planet of its own). Moons carry extra resources (moonResources). engine/fledge/planet_fill.fdg makes the ground, the starts, the graded
// causeways between them and places everything; this file reads the template, writes the map and validates it with the engine's own
// pathfinder. Integer only.
#include "GenFledge.h"
#include "engine/spatial/CubeSphere.h"
#include "engine/core/FixedMath.h"
#include "engine/sim/Simulation.h"
#include "engine/game/GameCore.h"
#include <cstdlib>
#include <map>

namespace nemi::gen {

namespace {

constexpr int32_t Q(int num, int den) { return int32_t(int64_t(num) * kOne / den); }

struct Body {
    std::string id;
    Json def = Json::object();
    bool moon = false, star = false;
    int N = 0;
    ::WorldBody rules{};
};

// What planet_fill.fdg says about the things it puts.
enum class Event : int32_t { Start, Put, NoRoom, Few, Repairs, Riches };

// position of a template entity / start: body id ("" = flat), face, (x, y) in cells
struct TPos { bool planet = false; std::string body; int face = 0; int64_t x = 0, y = 0; bool ok = false; };
TPos tpos(const Json& p) {
    TPos t;
    if (p.isObject()) { t.planet = true; t.body = p.getStr("body"); t.face = int(p.getInt("face", 0)); t.x = q16(p.getFx("x")); t.y = q16(p.getFx("y")); t.ok = true; }
    else if (p.isArray() && p.size() >= 2) { t.x = q16(p[size_t(0)].fx()); t.y = q16(p[size_t(p.size() >= 3 ? 2 : 1)].fx()); t.ok = true; }
    return t;
}

Json atOf(const std::string& body, const ::WorldEvent& e) {
    Json at = Json::object();
    at.set("body", Json::string(body)); at.set("face", Json::number(int64_t(e.face)));
    at.set("x", Json::numberText(fmtQ16(e.x))); at.set("y", Json::numberText(fmtQ16(e.y)));
    return at;
}

} // namespace

bool generateWorld(Ctx& c, const GenRequest& req, Json& map, std::string* err) {
    const fledge::detail::ThreadMemory memory;
    std::vector<Body> bodies;
    const Json& tmpl = c.tmpl;
    const std::string layout = c.pstr("layout", "shared");
    if (layout != "shared" && layout != "separate") { if (err) *err = "generate.params.layout: shared or separate"; return false; }
    const int np = c.np;
    const bool shared = layout == "shared";
    const int symN = shared && req.symmetry != "none" ? std::max(1, np) : 1;
    const int defN = std::clamp(c.pint("faceSize", np <= 2 ? 24 : np <= 4 ? 32 : 40), 8, 128);

    // ---- bodies: the template's world (orbits, visuals) or sun + planet + moon
    const Json& tw = tmpl["world"];
    std::vector<Json> defs;
    std::string startId = tw.getStr("start");
    for (auto& b : tw["bodies"].items()) defs.push_back(b);
    auto planetDef = [&](const std::string& id, int N, const char* kind) {
        Json b = Json::object();
        b.set("id", Json::string(id)); b.set("kind", Json::string(kind));
        b.set("radius", Json::number(int64_t(std::max(4, N * 2 / 3))));
        b.set("faceSize", Json::number(int64_t(N)));
        b.set("orbitAltitude", Json::number(int64_t(std::max(3, N / 6))));
        return b;
    };
    if (defs.empty()) {
        Json sun = Json::object();
        sun.set("id", Json::string("sun")); sun.set("kind", Json::string("star")); sun.set("radius", Json::number(int64_t(40)));
        Json vis = Json::object(); vis.set("color", Json::parse("[255, 220, 160]")); sun.set("visual", vis);
        defs.push_back(sun);
        Json p = planetDef("terra", defN, "planet");
        p.set("orbit", Json::parse("{\"around\": \"sun\", \"radius\": 400, \"period\": 1200, \"phase\": 0.1}"));
        defs.push_back(p);
        if (c.pbool("moon", true)) {
            Json m = planetDef("luna", std::max(8, defN / 2), "moon");
            m.set("orbit", Json::parse("{\"around\": \"terra\", \"radius\": 60, \"period\": 300}"));
            defs.push_back(m);
        }
        startId = "terra";
    }
    if (!shared) {   // one identical planet per player around the star; the template's main body is the prototype
        Json proto;
        for (auto& d : defs) if (d.getStr("kind", "planet") == "planet" && (startId.empty() || d.getStr("id") == startId)) { proto = d; break; }
        if (!proto.isObject()) proto = planetDef("terra", defN, "planet");
        std::vector<Json> nd;
        std::string star;
        for (auto& d : defs) if (d.getStr("kind") == "star") { nd.push_back(d); if (star.empty()) star = d.getStr("id"); }
        for (int p = 0; p < np; ++p) {
            Json b = proto;
            b.set("id", Json::string("world" + std::to_string(p + 1)));
            b.erase("terrain"); b.erase("generate"); b.erase("generated");
            if (!star.empty()) {
                Json o = Json::object();
                o.set("around", Json::string(star)); o.set("radius", Json::number(int64_t(400)));
                o.set("period", Json::number(int64_t(1200))); o.set("phase", Json::numberText(fmtQ16(int64_t(p) * kOne / np)));
                b.set("orbit", o);
            }
            nd.push_back(b);
        }
        for (auto& d : defs) if (d.getStr("kind") == "moon") {   // moons go around the star, between the worlds
            Json m = d;
            Json o = Json::object();
            o.set("around", Json::string(star.empty() ? "world1" : star)); o.set("radius", Json::number(int64_t(250))); o.set("period", Json::number(int64_t(700)));
            if (!star.empty()) m.set("orbit", o);
            nd.push_back(m);
        }
        defs = nd;
        startId = "world1";
    }
    if (defs.size() > 16) { if (err) *err = "generate: at most 16 bodies"; return false; }
    const int baseR = std::clamp(c.pint("baseRadius", std::max(4, defN / 3)), 2, 24);
    const int32_t moonMul = std::clamp(c.pq("moonResources", 2 * kOne), 0, 8 * kOne);
    for (size_t i = 0; i < defs.size(); ++i) {
        Body B;
        B.def = defs[i];
        B.def.erase("terrain"); B.def.erase("generated");
        B.id = B.def.getStr("id", "body" + std::to_string(i));
        const std::string kind = B.def.getStr("kind", "planet");
        B.star = kind == "star";
        B.moon = kind == "moon";
        B.rules = {.kind = B.star ? 0 : B.moon ? 2 : 1, .side = 1, .build = INT32_MAX, .walk = INT32_MAX};
        if (!B.star) {
            const int N = int(B.def.getInt("faceSize", defN));
            if (N < 4 || N > 256) { if (err) *err = "body '" + B.id + "': faceSize must be 4..256 for generation"; return false; }
            B.N = B.rules.side = N;
            const Real radius = B.def.getFx("radius", Real::fromInt(std::max(4, N * 2 / 3)));
            const int64_t cellSize = q16((radius * spatial::kFxTwoPi / (4 * N)));
            if (c.model == game::TerrainModel::Heightfield) {   // rise per cell edge in kHU, with a margin under the rules' limits
                B.rules.build = int32_t((((q16(c.R.terrain.buildSlope) * cellSize) >> 16) * kHU >> 16) * 7 / 10);
                B.rules.walk = int32_t((((q16(c.R.terrain.maxSlopeGround) * cellSize) >> 16) * kHU >> 16) * 7 / 10);
            }
        }
        bodies.push_back(std::move(B));
    }
    int mainB = -1;
    for (size_t i = 0; i < bodies.size(); ++i) if (!bodies[i].star && (startId.empty() || bodies[i].id == startId) && mainB < 0) mainB = int(i);
    for (size_t i = 0; i < bodies.size() && mainB < 0; ++i) if (!bodies[i].star) mainB = int(i);
    if (mainB < 0) { if (err) *err = "generate: the world has no body with a surface"; return false; }

    // ---- terrain per body (a moon uses the moon preset's params unless the body says otherwise)
    Json moonP;
    presetParams("moon", c.rulesJson, moonP, nullptr);
    std::vector<::PlanetRelief> reliefs;
    std::vector<::PlanetAir> airs;
    std::vector<::WorldBody> bodyRules;
    for (size_t i = 0; i < bodies.size(); ++i) {
        const Body& B = bodies[i];
        Ctx bc(c.R, c.rulesJson);
        bc.P = c.P; bc.preset = c.preset; bc.model = c.model;
        if (B.moon && c.preset != "moon") { bc.P = moonP; bc.preset = "moon"; }
        bc.seed = !shared && !B.moon ? c.seed : hash32(c.seed ^ uint32_t(i * 0x9e3779b9u));   // every world of a separate layout is the same planet
        airs.push_back(airOf(bc));
        if (B.moon && c.preset != "moon") for (auto& [k, v] : c.P["moonParams"].members()) bc.P.set(k, v);
        reliefs.push_back(reliefOf(bc));
        bodyRules.push_back(B.rules);
    }

    // ---- what to place: the template's player-1 kit and neutral objects, else the rules
    struct KitItem { int type; int64_t dx, dy; int count; Json extra; };
    struct Spec { int near = 0, far = 0, moon = 0, pole = 0; std::vector<std::pair<int64_t, int64_t>> nearOff; Json extra = Json::object(); };
    std::vector<KitItem> kit;
    std::map<int, Spec> specs;
    const int tnp = std::max<int>(1, int(tmpl["players"].size()));
    // anchor of template player p: start, else its first object
    std::vector<TPos> anchors(static_cast<size_t>(tnp));
    for (int p = 1; p <= tnp; ++p) {
        const Json& pj = tmpl["players"][size_t(p - 1)];
        if (pj.has("start")) anchors[size_t(p - 1)] = tpos(pj["start"]);
    }
    for (auto& e : tmpl["entities"].items()) {
        const int o = int(e.getInt("owner", 0));
        if (o >= 1 && o <= tnp && !anchors[size_t(o - 1)].ok) anchors[size_t(o - 1)] = tpos(e.has("at") ? e["at"] : e["pos"]);
    }
    // cells between a template position and a template anchor (dx, dy in the anchor's face frame), -1: other body
    auto tBodyN = [&](const std::string& id) { for (auto& b : tw["bodies"].items()) if (b.getStr("id") == id) return int(b.getInt("faceSize", 0)); return 0; };
    auto tBodyKind = [&](const std::string& id) { for (auto& b : tw["bodies"].items()) if (b.getStr("id") == id) return b.getStr("kind", "planet"); return std::string("planet"); };
    auto offsetOf = [&](const TPos& a, const TPos& p, int64_t& dx, int64_t& dy) {
        if (!a.ok || !p.ok) return false;
        if (!a.planet) { dx = p.x - a.x; dy = p.y - a.y; return true; }
        if (p.body != a.body) return false;
        const int N = tBodyN(a.body);
        if (N <= 0) return false;
        if (p.face == a.face) { dx = p.x - a.x; dy = p.y - a.y; return true; }
        const spatial::CubeSphere S(N);
        const Vec3 da = S.dirFromFace(a.face, fromQ16(a.x), fromQ16(a.y)), dp = S.dirFromFace(p.face, fromQ16(p.x), fromQ16(p.y));
        Vec3 e, s;
        spatial::CubeSphere::faceTangents(a.face, da, e, s);
        const Vec3 v = dp - da;
        const int64_t cellRad = q16((spatial::kFxTwoPi / (4 * N)));   // radians per cell on the unit sphere
        dx = q16(v.dot(e)) * kOne / cellRad; dy = q16(v.dot(s)) * kOne / cellRad;
        return true;
    };
    const int64_t nearR = int64_t(std::max(6, c.pint("nearRadius", std::max(8, defN / 3)))) << 16;
    for (auto& e : tmpl["entities"].items()) {
        const int ti = c.R.findType(e.getStr("type"));
        if (ti < 0) continue;
        const int o = int(e.getInt("owner", 0));
        const TPos p = tpos(e.has("at") ? e["at"] : e["pos"]);
        int64_t dx = 0, dy = 0;
        if (o == 1) {
            if (offsetOf(anchors[0], p, dx, dy)) {
                Json ex = Json::object();
                if (e.has("garrison")) ex.set("garrison", e["garrison"]);
                kit.push_back({ti, dx, dy, 1, ex});
            }
            continue;
        }
        if (o > 1) continue;
        Spec& s = specs[ti];
        if (e.has("amount") && !s.extra.has("amount")) s.extra.set("amount", e["amount"]);
        if (p.planet && !anchors[0].ok) { s.far++; continue; }
        if (p.planet && p.body != anchors[0].body) { if (tBodyKind(p.body) == "moon") s.moon++; else s.far++; continue; }
        int64_t best = INT64_MAX; int an = 0;
        for (int k = 0; k < tnp; ++k) {
            int64_t ax, ay;
            if (!offsetOf(anchors[size_t(k)], p, ax, ay)) continue;
            const int64_t d = isqrt(((ax * ax) >> 16) + ((ay * ay) >> 16)) << 8;
            if (d < best) { best = d; an = k; if (k == 0) { dx = ax; dy = ay; } }
        }
        if (best <= nearR) { s.near++; if (an == 0) s.nearOff.push_back({dx, dy}); }
        else s.far++;
    }
    for (auto& [ti, s] : specs) { s.near = (s.near + tnp - 1) / tnp; s.far = (s.far + tnp / 2) / tnp; }
    bool factionKit = false;
    for (auto& f : c.R.factions) if (!f.start.empty()) factionKit = true;
    if (kit.empty() && !factionKit) {   // rules heuristics, as on flat maps
        int hall = -1, worker = -1, key = -1;
        for (size_t i = 0; i < c.R.types.size(); ++i) {
            const auto& t = c.R.types[i];
            if (t.key && key < 0) key = int(i);
            if (t.structure && hall < 0 && t.resourceNode < 0)
                for (uint16_t pt : t.produces) if (c.R.types[pt].worker && !c.R.types[pt].structure) { hall = int(i); worker = pt; break; }
        }
        if (hall >= 0) { kit.push_back({hall, 0, 0, 1, Json::object()}); kit.push_back({worker, 3 << 16, 3 << 16, 4, Json::object()}); }
        else if (key >= 0) kit.push_back({key, 0, 0, 1, Json::object()});
    }
    if (specs.empty())
        for (size_t i = 0; i < c.R.types.size(); ++i) {
            Spec s;
            const Kind k = classify(c, int(i));
            if (k == Kind::Mine || k == Kind::Spot) { s.near = 4; s.far = 2; s.moon = 4; }
            else if (k == Kind::Tree) { s.near = 2; s.far = 4; s.moon = 4; }
            else if (k == Kind::Creep) { s.far = 1; s.extra.set("owner", Json::number(int64_t(-1))); }
            else continue;
            specs[int(i)] = s;
        }
    for (auto& o : c.P["objects"].items()) {
        const int ti = c.R.findType(o.getStr("type"));
        if (ti < 0) { c.warn("objects: unknown type '" + o.getStr("type") + "'"); continue; }
        Spec& s = specs[ti];
        s.near = int(o.getInt("near", s.near)); s.far = int(o.getInt("far", s.far)); s.moon = int(o.getInt("moon", s.moon)); s.pole = int(o.getInt("pole", s.pole));
        if (o.has("near")) s.nearOff.clear();
        if (o.has("amount")) s.extra.set("amount", o["amount"]);
    }
    const int32_t resMul = std::clamp(c.pq("resources", kOne), 0, 8 * kOne);

    // ---- everything is made in one go: ground, starts, roads and what stands on it
    std::vector<::FillType> types;
    std::vector<int32_t> rich;
    for (size_t i = 0; i < c.R.types.size(); ++i) {
        const game::UnitType& t = c.R.types[i];
        types.push_back({.wide = t.footprintW, .high = t.footprintH, .building = t.structure, .yard = false});
        const Kind k = classify(c, int(i));
        rich.push_back(k == Kind::Mine || k == Kind::Spot || k == Kind::Tree);
    }
    std::vector<::FillItem> items;
    for (const KitItem& it : kit) items.push_back({.x = it.dx, .y = it.dy, .kind = it.type, .count = it.count});
    std::vector<::WorldSort> sorts;
    std::vector<::FillPlace> places;
    std::vector<Json> extras;
    for (const auto& [ti, spec] : specs) {
        sorts.push_back({.kind = ti, .owner = int32_t(spec.extra.getInt("owner", 0)), .near = spec.near, .far = spec.far, .moon = spec.moon, .pole = spec.pole,
                         .places = int32_t(places.size()), .placed = int32_t(spec.nearOff.size())});
        for (const auto& [x, y] : spec.nearOff) places.push_back({.x = x, .y = y, .radius = 0});
        extras.push_back(spec.extra);
        extras.back().erase("owner");
    }
    size_t cornerCount = 0, cellCount = 0;
    for (const Body& B : bodies) if (!B.star) { cornerCount += size_t(6 * (B.N + 1) * (B.N + 1)); cellCount += size_t(6 * B.N * B.N); }
    std::vector<int32_t> heights(cornerCount);
    std::vector<uint8_t> cells(cellCount), biomes(cellCount);
    const ::WorldPlan plan{.seed = c.seed64, .near = nearR, .riches = resMul, .moon_riches = moonMul, .players = np, .main = mainB, .turns = symN, .base = baseR,
                           .core = std::clamp(c.pint("coreRadius", 3), 1, baseR), .shared = shared, .joined = c.pstr("connect", "ground") != "none"};
    const auto made = fledge::detail::pick<Real>(nemi_fdg_world_make, nemi_fdg_world_make_float)(plan, listOf(bodyRules), listOf(reliefs), listOf(airs), listOf(types),
        listOf(items), listOf(sorts), listOf(places), listOf(rich), listOf(heights), listOf(cells), listOf(biomes));
    Json entities = Json::array();
    std::map<std::string, int> objCount;
    std::vector<::WorldEvent> starts;
    std::vector<int> nearResources;
    int repairs = 0;
    for (const ::WorldEvent& e : std::span(made.ptr, size_t(made.len))) {
        switch (Event(e.what)) {
            case Event::Start: starts.push_back(e); break;
            case Event::Put: {
                const std::string& type = c.R.types[size_t(e.kind)].id;
                Json thing = Json::object();
                thing.set("type", Json::string(type));
                thing.set("owner", Json::number(int64_t(e.owner)));
                thing.set("at", atOf(bodies[size_t(e.body)].id, e));
                for (auto& [k, v] : (e.from < 0 ? kit[size_t(-1 - e.from)].extra : extras[size_t(e.from)]).members()) thing.set(k, v);
                entities.push(thing);
                objCount[type]++;
                break;
            }
            case Event::NoRoom: c.warn("kit: no room for '" + c.R.types[size_t(e.kind)].id + "'"); break;
            case Event::Few: c.warn("only " + std::to_string(e.from) + " of " + std::to_string(e.more) + " '" + c.R.types[size_t(e.kind)].id + "' near each base"); break;
            case Event::Repairs: repairs = e.from; break;
            case Event::Riches: nearResources.push_back(e.from); break;
        }
    }
    if (int(starts.size()) != np) { if (err) *err = "generate: the world could not be made"; return false; }

    // ---- write the map
    Json out = Json::object();
    out.set("name", Json::string(map.getStr("name", "Generated world")));
    Json players = Json::array();
    for (int p = 0; p < np; ++p) {
        Json pj = p < int(map["players"].size()) ? map["players"][size_t(p)] : Json::object();
        if (!pj.has("name")) pj.set("name", Json::string("Player " + std::to_string(p + 1)));
        if (!pj.has("team")) pj.set("team", Json::number(int64_t(p + 1)));
        pj.set("start", atOf(bodies[size_t(starts[size_t(p)].body)].id, starts[size_t(p)]));
        players.push(pj);
    }
    for (auto& [k, v] : map.members()) {
        if (k == "generate" || k == "terrain" || k == "fields" || k == "entities" || k == "regions" || k == "roads" || k == "terrainMaterial" ||
            k == "size" || k == "players" || k == "name" || k == "tiles" || k == "territory" || k == "generated" || k == "world") continue;
        out.set(k, v);
    }
    out.set("players", players);
    Json world = Json::object();
    Json bodyList = Json::array();
    size_t cornerAt = 0, cellAt = 0;
    for (const Body& B : bodies) {
        Json b = B.def;
        b.erase("generate");
        if (!B.star) {
            Ctx bc(c.R, c.rulesJson);
            bc.layerIds = c.layerIds;
            PlanetGround ground(B.N);
            std::copy_n(heights.begin() + int64_t(cornerAt), ground.hc.size(), ground.hc.begin());
            std::copy_n(cells.begin() + int64_t(cellAt), ground.cell.size(), ground.cell.begin());
            std::copy_n(biomes.begin() + int64_t(cellAt), ground.biome.size(), ground.biome.begin());
            cornerAt += ground.hc.size();
            cellAt += ground.cell.size();
            planetWrite(bc, ground, b);
        }
        bodyList.push(b);
    }
    world.set("bodies", bodyList);
    world.set("start", Json::string(bodies[size_t(starts[0].body)].id));
    for (auto& [k, v] : tw.members()) if (k != "bodies" && k != "start") world.set(k, v);
    out.set("world", world);
    out.set("entities", entities);

    // ---- fairness: the engine's own pathfinder on the generated map
    Json g = Json::object();
    g.set("preset", Json::string(c.preset));
    g.set("seed", Json::number(int64_t(req.seed & 0x7fffffffffffffffull)));
    g.set("players", Json::number(int64_t(np)));
    g.set("layout", Json::string(layout));
    g.set("symmetry", Json::string(symN > 1 ? (symN == 2 || symN == 4 ? "polar-exact" : "polar") : "none"));
    g.set("repairs", Json::number(int64_t(repairs)));
    Json counts = Json::object();
    for (auto& [k, v] : objCount) counts.set(k, Json::number(int64_t(v)));
    g.set("objects", counts);
    {   // resources within nearRadius of each start (equalised by symmetry; reported for every layout)
        Json nr = Json::array();
        for (int v : nearResources) nr.push(Json::number(int64_t(v)));
        g.set("nearResources", nr);
        if (np > 1 && *std::min_element(nearResources.begin(), nearResources.end()) != *std::max_element(nearResources.begin(), nearResources.end())) c.warn("resources near the starts differ: " + nr.dump(-1));
    }
    if (shared && np >= 2) {
        Json probe = out;
        probe.erase("generated");
        SimConfig cfg;
        Simulation sim(cfg, std::make_unique<game::GameCore>());
        try { sim.setup(c.rulesJson, probe); }
        catch (const std::exception& e) { if (err) *err = std::string("generated world does not load: ") + e.what(); return false; }
        auto* mod = sim.module().getIf<game::GameCore>();
        game::MapGrid& grid = mod->state(sim).grid;
        std::vector<Vec3> pos;
        const game::Surface* surf = mod->surface(sim);
        for (int p = 0; p < np; ++p) {
            const Json& at = players[size_t(p)]["start"];
            const int b = surf->findBody(at.getStr("body"));
            pos.push_back(game::Surface::anchor(b) + surf->facePoint(b, int(at.getInt("face")), at.getFx("x"), at.getFx("y")));
        }
        Json paths = Json::array();
        bool all = true;
        int64_t mn = INT64_MAX, mx = 0;
        for (int a = 0; a < np; ++a)
            for (int b = a + 1; b < np; ++b) {
                int ca = grid.cellOf(pos[size_t(a)]), cb = grid.cellOf(pos[size_t(b)]);
                int ax = ca % grid.w, ay = ca / grid.w, bx = cb % grid.w, by = cb / grid.w;
                grid.nearestPassable(ax, ay, game::kLayerGround, 8); grid.nearestPassable(bx, by, game::kLayerGround, 8);
                const Vec3 pa = grid.cellCenter(ax, ay), pb = grid.cellCenter(bx, by);
                std::vector<Vec3> path;
                bool found = grid.findPath(pa, pb, game::kLayerGround, path, grid.w * grid.h * 2);
                if (found && !path.empty() && grid.cellOf(path.back()) != grid.index(bx, by)) found = false;
                int64_t len = 0;
                Vec3 q = pa;
                for (auto& wp : path) { len += q16((wp - q).length()); q = wp; }
                Json e = Json::array();
                e.push(Json::number(int64_t(a + 1))); e.push(Json::number(int64_t(b + 1)));
                e.push(found ? Json::numberText(fmtQ16(len)) : Json::string("none"));
                paths.push(e);
                all = all && found;
                if (found) { mn = std::min(mn, len); mx = std::max(mx, len); }
            }
        g.set("paths", paths);
        g.set("connected", Json::fromBool(all));
        if (!all) c.warn("some start areas are not connected by ground");
        if (mn != INT64_MAX && mn > 0) {
            // neighbours only for rotations: opposite players are farther by design; compare each player's nearest rival
            std::vector<int64_t> nearest(static_cast<size_t>(np), INT64_MAX);
            for (auto& e : paths.items()) {
                if (!e[size_t(2)].isNumber()) continue;
                const int64_t l = q16(e[size_t(2)].fx());
                const int a = int(e[size_t(0)].integer()) - 1, b = int(e[size_t(1)].integer()) - 1;
                nearest[size_t(a)] = std::min(nearest[size_t(a)], l); nearest[size_t(b)] = std::min(nearest[size_t(b)], l);
            }
            const int64_t lo = *std::min_element(nearest.begin(), nearest.end()), hi = *std::max_element(nearest.begin(), nearest.end());
            const int64_t spread = lo > 0 && hi != INT64_MAX ? (hi - lo) * 1000 / lo : 0;
            g.set("pathSpread", Json::number(spread));
            if (spread > c.pint("maxPathSpread", 150)) c.warn("path distances to the nearest rival differ by " + std::to_string(spread / 10) + "%");
        }
    } else if (!shared) {
        bool orbit = false;
        for (auto& t : c.R.types) if (t.layer & game::kLayerOrbit) orbit = true;
        if (!orbit) c.warn("separate worlds but no orbit-layer unit in the rules: players cannot reach each other");
        g.set("connected", Json::fromBool(orbit));
    }
    if (!c.warnings.empty()) { Json wj = Json::array(); for (auto& s : c.warnings) wj.push(Json::string(s)); g.set("warnings", wj); }
    out.set("generated", g);
    map = std::move(out);
    return true;
}

} // namespace nemi::gen
