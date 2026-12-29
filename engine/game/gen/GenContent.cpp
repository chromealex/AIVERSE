// Content stage of the generator: reads the start kit, resources, forests, creeps and neutral structures from the game's own types and
// the template, engine/fledge/map_fill.fdg finds places for them, and the result is written to the map. Fairness is checked with the
// engine's pathfinder. Integer / fixed only.
#include "GenFledge.h"
#include "engine/game/fledge/MapMake.h"
#include <cstdlib>
#include <map>

namespace nemi::gen {

std::string fmtQ16(int64_t raw) {
    const bool neg = raw < 0;
    uint64_t a = uint64_t(neg ? -raw : raw);
    uint64_t ip = a >> 16, fr = ((a & 0xffff) * 100000 + 32768) >> 16;
    if (fr >= 100000) { ++ip; fr -= 100000; }
    std::string s = std::to_string(ip);
    if (fr) {
        std::string f = std::to_string(fr);
        f = std::string(5 - f.size(), '0') + f;
        while (!f.empty() && f.back() == '0') f.pop_back();
        s += "." + f;
    }
    return (neg && (ip || fr)) ? "-" + s : s;
}

Kind classify(const Ctx& c, int ti) {
    const game::UnitType& t = c.R.types[size_t(ti)];
    const Json& tj = c.rulesJson["types"][t.id];
    bool isSpot = false;
    for (auto& o : c.R.types) if (o.placeOn == ti) isSpot = true;
    if (t.structure && t.resourceNode >= 0) {
        if (t.footprintW == 1 && t.footprintH == 1 && t.resourceAmount > Real{} && t.resourceAmount <= Real::fromInt(600)) return Kind::Tree;
        return Kind::Mine;
    }
    if (isSpot) return Kind::Spot;
    if (t.fieldSpawnRes >= 0) return Kind::Spawner;
    if (!t.structure && tj["neutral"].isObject()) return t.wanders ? Kind::Wanderer : Kind::Creep;
    if (t.structure && (t.captureTime > Real{} || t.garrisonMax > 0 || t.capturable || t.claimedByTerritory || t.portalInterval > Real{})) return Kind::NeutralStruct;
    return Kind::Other;
}

namespace {

int64_t dist(P2 a, P2 b) {
    const int64_t dx = a.x - b.x, dy = a.y - b.y;
    return fledge::mapRoot(((dx * dx) >> 16) + ((dy * dy) >> 16)) << 8;
}

struct ObjSpec {
    int type = -1;
    Kind kind = Kind::Other;
    int owner = 0;                       // 0 neutral, -1 hostile
    int near = 0, far = 0, centreCount = 0;
    std::vector<P2> nearOffsets;         // template offsets (player-1 frame)
    Json extra = Json::object();         // garrison, amount
};

struct KitItem { int type = -1; P2 off; int count = 1; Json extra = Json::object(); };


// start points ---------------------------------------------------------

std::vector<P2> templateAnchors(const Json& tmpl, int np) {
    std::vector<P2> a(size_t(np), P2{-1, -1});
    for (int p = 1; p <= np; ++p) {
        const Json& pj = tmpl["players"][size_t(p - 1)];
        if (pj["start"].isArray()) a[size_t(p - 1)] = {q16(pj["start"][size_t(0)].fx()), q16(pj["start"][size_t(1)].fx())};
    }
    for (auto& e : tmpl["entities"].items()) {
        const int o = int(e.getInt("owner", 0));
        if (o >= 1 && o <= np && a[size_t(o - 1)].x < 0) a[size_t(o - 1)] = {q16(e["pos"][size_t(0)].fx()), q16(e["pos"][size_t(e["pos"].size() >= 3 ? 2 : 1)].fx())};
    }
    return a;
}

} // namespace

// ---------------------------------------------------------------- content

void placeContent(Ctx& c) {
    const Json& tmpl = c.tmpl;
    std::vector<::FillType> types;
    for (const game::UnitType& t : c.R.types)
        types.push_back({.wide = t.footprintW, .high = t.footprintH, .building = t.structure, .yard = t.garrisonMax > 0 || t.portalInterval > Real{} || t.claimedByTerritory});

    // ---- the start kit
    std::vector<KitItem> kit;
    const int tnp = std::max<int>(1, int(tmpl["players"].size()));
    std::vector<P2> anchors = templateAnchors(tmpl, tnp);
    if (c.P["kit"].isArray()) {
        for (auto& k : c.P["kit"].items()) {
            const int ti = c.R.findType(k.getStr("type"));
            if (ti < 0) { c.warn("kit: unknown type '" + k.getStr("type") + "'"); continue; }
            KitItem it; it.type = ti; it.off = {q16(k["offset"][size_t(0)].fx()), q16(k["offset"][size_t(1)].fx())}; it.count = int(k.getInt("count", 1));
            if (k.has("garrison")) it.extra.set("garrison", k["garrison"]);
            kit.push_back(it);
        }
    } else if (anchors[0].x >= 0) {
        for (auto& e : tmpl["entities"].items()) {
            if (e.getInt("owner", 0) != 1) continue;
            const int ti = c.R.findType(e.getStr("type"));
            if (ti < 0) continue;
            KitItem it; it.type = ti;
            it.off = {q16(e["pos"][size_t(0)].fx()) - anchors[0].x, q16(e["pos"][size_t(e["pos"].size() >= 3 ? 2 : 1)].fx()) - anchors[0].y};
            if (e.has("garrison")) it.extra.set("garrison", e["garrison"]);
            kit.push_back(it);
        }
    }
    const bool factionStart = [&] { for (auto& f : c.R.factions) if (!f.start.empty()) return true; return false; }();
    if (kit.empty() && !factionStart) {   // heuristics: a producer of workers + workers, else a key unit, else the biggest garrison
        int hall = -1, worker = -1, key = -1, garr = -1;
        for (size_t i = 0; i < c.R.types.size(); ++i) {
            const auto& t = c.R.types[i];
            if (t.key && key < 0) key = int(i);
            if (t.structure && t.garrisonMax > 0 && (garr < 0 || t.garrisonMax > c.R.types[size_t(garr)].garrisonMax)) garr = int(i);
            if (t.structure && hall < 0 && t.resourceNode < 0)
                for (uint16_t pt : t.produces) if (c.R.types[pt].worker && !c.R.types[pt].structure) { hall = int(i); worker = pt; break; }
        }
        if (hall >= 0) {
            kit.push_back({hall, {0, 0}, 1, Json::object()});
            kit.push_back({worker, {int64_t(3) << 16, int64_t(3) << 16}, 4, Json::object()});
        } else if (key >= 0) kit.push_back({key, {0, 0}, 1, Json::object()});
        else if (garr >= 0) { KitItem it{garr, {0, 0}, 1, Json::object()}; it.extra.set("garrison", Json::number(int64_t(15))); kit.push_back(it); }
        if (kit.empty()) c.warn("no start kit: give params.kit or a template map with player 1's objects");
    }
    // the kit's frame: template offsets are turned from the template's start->centre direction to ours
    std::vector<::MapPlace> starts;
    for (const P2& p : c.starts) starts.push_back({p.x, p.y});
    int64_t frameTurn = 0;
    if (anchors[0].x >= 0 && tmpl["size"].isArray() && !c.P["kit"].isArray()) {
        const P2 tc{q16(tmpl["size"][size_t(0)].fx()) / 2, q16(tmpl["size"][size_t(1)].fx()) / 2};
        frameTurn = nemi_fdg_map_frame(foldOf(c), starts.at(0), tc.x - anchors[0].x, tc.y - anchors[0].y, c.pbool("snapKit", true));
    }

    // ---- neutral objects: from the template (counts near / far / centre) or from the rules
    std::map<int, ObjSpec> specs;
    const int64_t nearR = int64_t(std::max(10, c.pint("nearRadius", 14))) << 16;
    if (!tmpl["entities"].items().empty()) {
        P2 tc{q16(tmpl["size"][size_t(0)].fx()) / 2, q16(tmpl["size"][size_t(1)].fx()) / 2};
        std::map<int, std::array<int, 3>> cnt;
        for (auto& e : tmpl["entities"].items()) {
            const int o = int(e.getInt("owner", 0));
            if (o > 0) continue;
            const int ti = c.R.findType(e.getStr("type"));
            if (ti < 0) continue;
            P2 p{q16(e["pos"][size_t(0)].fx()), q16(e["pos"][size_t(e["pos"].size() >= 3 ? 2 : 1)].fx())};
            ObjSpec& s = specs[ti];
            s.type = ti; s.kind = classify(c, ti); s.owner = o < 0 ? -1 : 0;
            if (e.has("garrison") && !s.extra.has("garrison")) s.extra.set("garrison", e["garrison"]);
            if (e.has("amount") && !s.extra.has("amount")) s.extra.set("amount", e["amount"]);
            int64_t dn = INT64_MAX; int an = 0;
            for (int k = 0; k < tnp; ++k) if (anchors[size_t(k)].x >= 0 && dist(p, anchors[size_t(k)]) < dn) { dn = dist(p, anchors[size_t(k)]); an = k; }
            if (dist(p, tc) < (int64_t(3) << 16)) cnt[ti][2]++;
            else if (dn <= nearR) { cnt[ti][0]++; if (an == 0) s.nearOffsets.push_back({p.x - anchors[0].x, p.y - anchors[0].y}); }
            else cnt[ti][1]++;
        }
        for (auto& [ti, ct] : cnt) {
            specs[ti].near = (ct[0] + tnp - 1) / tnp;
            specs[ti].far = (ct[1] + tnp / 2) / tnp;
            specs[ti].centreCount = ct[2] ? 1 : 0;
        }
    } else {
        for (size_t i = 0; i < c.R.types.size(); ++i) {
            ObjSpec s; s.type = int(i); s.kind = classify(c, int(i));
            const auto& t = c.R.types[i];
            switch (s.kind) {
                case Kind::Mine: s.near = t.footprintW == 1 ? 6 : 1; s.far = t.footprintW == 1 ? 4 : 1; break;
                case Kind::Tree: s.near = 24; s.far = std::max(8, c.w * c.h / 40 / std::max(1, c.np)); break;
                case Kind::Spot: s.near = 3; s.far = 2; break;
                case Kind::Spawner: s.near = 1; s.far = 1; break;
                case Kind::Creep: s.owner = -1; s.far = 2; break;
                case Kind::Wanderer: s.owner = -1; s.centreCount = 1; break;
                case Kind::NeutralStruct: s.far = 2; if (t.garrisonMax > 0) s.extra.set("garrison", Json::number(int64_t(8))); break;
                default: continue;
            }
            specs[int(i)] = s;
        }
    }
    for (auto& o : c.P["objects"].items()) {          // explicit overrides
        const int ti = c.R.findType(o.getStr("type"));
        if (ti < 0) { c.warn("objects: unknown type '" + o.getStr("type") + "'"); continue; }
        ObjSpec& s = specs[ti];
        if (s.type < 0) { s.type = ti; s.kind = classify(c, ti); }
        s.near = int(o.getInt("near", s.near)); s.far = int(o.getInt("far", s.far)); s.centreCount = int(o.getInt("centre", s.centreCount));
        s.owner = int(o.getInt("owner", s.owner));
        if (o.has("garrison")) s.extra.set("garrison", o["garrison"]);
        if (o.has("amount")) s.extra.set("amount", o["amount"]);
        if (o.has("near")) s.nearOffsets.clear();
    }
    const int32_t treeMul = std::clamp(c.pq("trees", kOne), 0, 8 * kOne), resMul = std::clamp(c.pq("resources", kOne), 0, 8 * kOne);
    // far objects are counted per template player: scale by map area per player relative to the template's
    int32_t areaMul = kOne;
    if (tmpl["size"].isArray()) {
        const int64_t ta = std::max<int64_t>(1, tmpl["size"][size_t(0)].integer(64) * tmpl["size"][size_t(1)].integer(64)) / tnp;
        const int64_t ga = int64_t(c.w) * c.h / std::max(1, c.np);
        areaMul = int32_t(std::clamp<int64_t>(ga * kOne / ta, kOne / 8, 4 * kOne));
    }

    // ---- one list of everything, in the order of types
    std::vector<::FillItem> items;
    for (const KitItem& it : kit) items.push_back({.x = it.off.x, .y = it.off.y, .kind = it.type, .count = it.count});
    std::vector<::FillPlace> places;
    std::vector<::FillSort> sorts;
    std::vector<const Json*> extras;
    for (const auto& [ti, spec] : specs) {
        sorts.push_back({.kind = ti, .sort = int32_t(spec.kind), .owner = spec.owner, .near = spec.near, .far = spec.far, .middle = spec.centreCount,
                         .places = int32_t(places.size()), .placed = int32_t(spec.nearOffsets.size())});
        for (const P2& p : spec.nearOffsets) places.push_back({.x = p.x, .y = p.y, .radius = 0});
        extras.push_back(&spec.extra);
    }

    // ---- resource fields (ore, spice): around spawners, plus the template's fields (near ones keep their offset from the base, far
    // ones go to reachable random spots); without a template: patches near + far
    std::vector<::FillField> fields;
    std::vector<int32_t> spawns;   // resource, type
    for (size_t r = 0; r < c.R.resources.size(); ++r) {
        if (!c.R.resources[r].field) continue;
        const std::string& rid = c.R.resources[r].id;
        const int radius = std::clamp(c.pint("fieldRadius", 4), 1, 12);
        for (size_t i = 0; i < c.R.types.size(); ++i)
            if (c.R.types[i].fieldSpawnRes == int(r)) { spawns.push_back(int32_t(r)); spawns.push_back(int32_t(i)); }
        ::FillField field{.resource = int32_t(r), .places = int32_t(places.size()), .placed = 0, .radius = radius, .near = 0, .far = 0, .far_radius = radius};
        bool tmplFields = false;
        for (auto& f : tmpl["fields"].items()) {
            if (f.getStr("resource") != rid || !f["center"].isArray()) continue;
            tmplFields = true;
            const P2 p{q16(f["center"][size_t(0)].fx()), q16(f["center"][size_t(1)].fx())};
            const int fr = int(f.getInt("radius", 3));
            int64_t dn = INT64_MAX; int an = 0;
            for (int k = 0; k < tnp; ++k) if (anchors[size_t(k)].x >= 0 && dist(p, anchors[size_t(k)]) < dn) { dn = dist(p, anchors[size_t(k)]); an = k; }
            if (dn <= nearR + (int64_t(4) << 16)) { if (an == 0) { places.push_back({.x = p.x - anchors[0].x, .y = p.y - anchors[0].y, .radius = fr}); ++field.placed; } }
            else { ++field.far; field.far_radius = fr; }
        }
        if (!tmplFields && c.P["kit"].isNull() && tmpl["entities"].items().empty()) {   // no template at all
            field.near = 1;
            field.far = 2;
        }
        field.far = std::max(0, c.pint("fieldsFar", (field.far + tnp / 2) / std::max(1, tnp)));
        fields.push_back(field);
    }

    const ::FillPlan plan{.seed = c.seed64, .near = nearR, .turn = frameTurn, .trees = treeMul, .riches = resMul, .area = areaMul, .base = c.baseRadius,
                          .steepest = game::MapGrid::slopeUnits(c.R.terrain.buildSlope), .anywhere = c.connect == "none"};
    const std::vector<uint8_t> letters = diggableLetters(c);
    const auto made = nemi_fdg_map_fill(foldOf(c), footingOf(c), listOf(letters), listOf(c.cell), listOf(c.lvl), listOf(c.hg.v), plan, listOf(types),
        listOf(starts), listOf(c.corridors), listOf(c.biome), listOf(items), listOf(sorts), listOf(places), listOf(fields), listOf(spawns));
    const std::span events(made.ptr, size_t(made.len));

    // ---- what came of it: things that stay, fields and warnings
    const bool roads = tmpl["roads"].isArray() || c.pbool("roads", false);
    Json counts = Json::object();
    std::vector<::MapPlace> garrisons;
    const auto placeOf = [](int64_t x, int64_t y) { Json p = Json::array(); p.push(Json::numberText(fmtQ16(x))); p.push(Json::numberText(fmtQ16(y))); return p; };
    for (const ::FillEvent& e : events) {
        switch (Fill(e.what)) {
            case Fill::Put: {
                const bool node = roads && c.R.types[size_t(e.kind)].garrisonMax > 0;
                if (node) garrisons.push_back({e.x, e.y});
                if (e.gone) break;
                Json thing = Json::object();
                thing.set("type", Json::string(c.R.types[size_t(e.kind)].id));
                thing.set("owner", Json::number(int64_t(e.owner)));
                thing.set("pos", placeOf(e.x, e.y));
                for (auto& [k, v] : (e.from < 0 ? kit[size_t(-1 - e.from)].extra : *extras[size_t(e.from)]).members()) thing.set(k, v);
                if (node) thing.set("id", Json::string("g" + std::to_string(garrisons.size() - 1)));
                c.entities.push(thing);
                if (types[size_t(e.kind)].building) c.blockRects.push_back({e.cx, e.cy, types[size_t(e.kind)].wide, types[size_t(e.kind)].high});
                break;
            }
            case Fill::NoRoom: c.warn("kit: no room for '" + c.R.types[size_t(e.kind)].id + "'"); break;
            case Fill::Few: c.warn("only " + std::to_string(e.from) + " of " + std::to_string(e.cx) + " '" + c.R.types[size_t(e.kind)].id + "' near each base"); break;
            case Fill::Count: counts.set(c.R.types[size_t(e.kind)].id, Json::number(int64_t(e.from))); break;
            case Fill::Field: {
                Json f = Json::object();
                f.set("resource", Json::string(c.R.resources[size_t(e.kind)].id));
                Json centre = Json::array(); centre.push(Json::number(e.x)); centre.push(Json::number(e.y));
                f.set("center", centre);
                f.set("radius", Json::number(int64_t(e.from)));
                c.fields.push(f);
                break;
            }
            case Fill::Shut: c.warn("objects could not be cleared from the route between starts"); break;
        }
    }
    c.info.set("objects", counts);

    // roads between garrison buildings: each building to its 2 nearest others
    const auto pairs = nemi_fdg_map_neighbours(listOf(garrisons));
    for (int64_t i = 0; i + 1 < pairs.len; i += 2) {
        Json r = Json::array();
        r.push(Json::string("g" + std::to_string(pairs.ptr[i]))); r.push(Json::string("g" + std::to_string(pairs.ptr[i + 1])));
        c.roads.push(r);
    }
}

// ---------------------------------------------------------------- regions

void genRegions(Ctx& c) {
    const bool want = c.tmpl["regions"].isObject() || c.pbool("regions", false);
    if (!want || c.starts.empty()) return;
    const fledge::detail::ThreadMemory memory;
    std::vector<::MapPlace> homes;
    for (const P2& p : c.starts) homes.push_back({p.x, p.y});
    const auto made = nemi_fdg_map_lands(foldOf(c), listOf(c.cell), c.seed64, listOf(homes), std::clamp(c.pint("regionsPerPlayer", 3), 1, 8));
    if (made.len != int64_t(c.w) * c.h + 1) throw std::runtime_error("generate: the regions of the map could not be made");
    const size_t count = size_t(made.ptr[made.len - 1]);
    auto letter = [](size_t i) { return char(i < 26 ? 'A' + i : 'a' + (i - 26)); };
    Json rows = Json::array();
    for (int y = 0; y < c.h; ++y) {
        std::string r(size_t(c.w), '.');
        for (int x = 0; x < c.w; ++x)
            if (const int32_t land = made.ptr[c.ci(x, y)]; land >= 0) r[size_t(x)] = letter(size_t(land));
        rows.push(Json::string(r));
    }
    Json names = Json::object();
    for (size_t i = 0; i < count; ++i)
        names.set(std::string(1, letter(i)), Json::string(i < c.starts.size() ? "Home " + std::to_string(i + 1) : i + 1 == count ? "Centre" : "Land " + std::to_string(i + 1 - c.starts.size())));
    Json rg = Json::object();
    rg.set("rows", rows);
    rg.set("names", names);
    c.regions = rg;
}

// ---------------------------------------------------------------- fairness

static std::vector<uint8_t> dugWays(const Ctx& c) {
    const fledge::detail::ThreadMemory memory;
    std::vector<::MapPlace> starts;
    for (const P2& p : c.starts) starts.push_back({p.x, p.y});
    const std::vector<uint8_t> letters = diggableLetters(c);
    const auto list = nemi_fdg_map_dug_ways(foldOf(c), footingOf(c), listOf(letters), listOf(c.cell), listOf(c.lvl), listOf(c.hg.v), listOf(starts), listOf(c.blockRects));
    return {list.ptr, list.ptr + list.len};
}

void validateFairness(Ctx& c) {
    Json starts = Json::array(), paths = Json::array();
    for (auto& s : c.starts) { Json p = Json::array(); p.push(Json::numberText(fmtQ16(s.x))); p.push(Json::numberText(fmtQ16(s.y))); starts.push(p); }
    c.info.set("starts", starts);
    if (c.connect == "none" || c.starts.size() < 2) return;
    // path from just outside each base core toward the other's (engine A*), lengths in cells
    int64_t mn = INT64_MAX, mx = 0;
    bool allFound = true;
    game::MapGrid g;
    buildGrid(c, g);
    const bool dig = c.digPlain != 0;
    const std::vector<uint8_t> dug = dig ? dugWays(c) : std::vector<uint8_t>();   // caves: through diggable rock (imps dig the way)
    size_t pair = 0;
    for (size_t a = 0; a < c.starts.size(); ++a)
        for (size_t b = a + 1; b < c.starts.size(); ++b) {
            int ax = int(c.starts[a].x >> 16), ay = int(c.starts[a].y >> 16), bx = int(c.starts[b].x >> 16), by = int(c.starts[b].y >> 16);
            int64_t len = 0;
            bool found;
            if (dig) {
                found = dug.at(pair++) != 0;
                len = dist(c.starts[a], c.starts[b]);
            } else {
                g.nearestPassable(ax, ay, game::kLayerGround, 8); g.nearestPassable(bx, by, game::kLayerGround, 8);
                std::vector<Vec3> path;
                found = g.findPath(g.cellCenter(ax, ay), g.cellCenter(bx, by), game::kLayerGround, path, c.w * c.h * 2);
                Vec3 p = g.cellCenter(ax, ay);
                for (auto& wp : path) { len += q16((wp - p).xz().length()); p = wp; }
                if (found && !path.empty()) found = g.cellX(path.back().x) == bx && g.cellY(path.back().z) == by;
            }
            allFound = allFound && found;
            Json e = Json::array();
            e.push(Json::number(int64_t(a + 1))); e.push(Json::number(int64_t(b + 1)));
            e.push(found ? Json::numberText(fmtQ16(len)) : Json::string("none"));
            paths.push(e);
            if (found) { mn = std::min(mn, len); mx = std::max(mx, len); }
        }
    c.info.set("paths", paths);
    c.info.set("connected", Json::fromBool(allFound));
    if (!allFound) c.warn("some start areas are not connected by ground");
    if (mn != INT64_MAX && mn > 0) {
        const int64_t spread = (mx - mn) * 1000 / mn;     // per mille
        c.info.set("pathSpread", Json::number(spread));
        if (c.sym.kind == Sym::None && spread > c.pint("maxPathSpread", 150)) c.warn("path distances between starts differ by " + std::to_string(spread / 10) + "%");
    }
}

} // namespace nemi::gen
