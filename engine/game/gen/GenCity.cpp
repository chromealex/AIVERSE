// City planner (preset shape "city", agent-gta2): a street network with a hierarchy, a river with bridges,
// roundabouts, blocks zoned by distance from the centre, buildings fitted to the lots, parks, car parks, street
// trees, lamps and furniture, parked cars, people and the hero. Integer maths and its own splitmix generator only:
// the same request gives the same map everywhere. Format: docs/city-planner.md.
//
// Everything stands on one level: bridges cross water, junctions are at grade (crossroads, T-junctions,
// roundabouts). The "city" block of the result carries the road graph for traffic and for tools.
#include "engine/data/ProjectKeys.h"
#include "GenFledge.h"
#include <algorithm>

namespace nemi::gen {
namespace {

// Bits of city_fill.fdg: what a kind of things is.
enum Bit : int32_t { Building = 1, Home = 2, Shop = 4, Works = 8, Tree = 16, Bush = 32, Lamp = 64, Prop = 128, Person = 256, Car = 512, FitsKerb = 1024, FitsRow = 2048 };

struct Kit {
    std::vector<::CityType> types;
    int hero = -1;
    bool has(int32_t bit) const { return std::any_of(types.begin(), types.end(), [bit](const ::CityType& t) { return (t.bits & bit) != 0; }); }
};

Kit findKit(const Ctx& c) {
    static constexpr struct { const char* tag; int32_t bit; } kTags[] = {{"tree", Tree}, {"bush", Bush}, {"lamp", Lamp}, {"prop", Prop},
                                                                         {"pedestrian", Person}, {"ambient_pedestrian", Person}, {"vehicle", Car}};
    static constexpr struct { const char* tag; int32_t bit; } kZones[] = {{"residential", Home}, {"commercial", Shop}, {"industrial", Works}};
    Kit k;
    const game::Rules& R = c.R;
    const auto tagged = [&R](const game::UnitType& t, const char* name) {
        for (size_t i = 0; i < R.tagNames.size(); ++i) if (R.tagNames[i] == name) return (t.tags >> i & 1) != 0;
        return false;
    };
    const Json& vehicles = c.rulesJson["driving"]["vehicles"];   // vehicles of the driving block need no tag
    for (const game::UnitType& t : R.types) {
        int32_t bits = 0;
        if (t.structure && tagged(t, "building")) {
            bits |= Building;
            for (const auto& z : kZones) if (tagged(t, z.tag)) bits |= z.bit;
        }
        for (const auto& v : kTags) if (tagged(t, v.tag)) bits |= v.bit;
        const Json& v = vehicles[t.id];
        const Real length = v["length"].fx(Real::fromInt(1));
        if (v["width"].fx(Real::fromRatio(1, 2)) <= Real::fromRatio(3, 4)) {
            if (length <= Real::fromInt(2)) bits |= FitsKerb;
            if (length <= Real::fromRatio(6, 4)) bits |= FitsRow;
        }
        k.types.push_back({.bits = bits, .wide = t.footprintW, .high = t.footprintH});
    }
    for (auto& [id, v] : vehicles.members()) {
        (void)v;
        if (const int t = R.findType(id); t >= 0) k.types[size_t(t)].bits |= Car;
    }
    const Json& heroes = project_keys::control(c.rulesJson)["heroes"];
    const std::string hero = heroes.isString() ? heroes.str() : heroes.isArray() && heroes.size() ? heroes[size_t(0)].str() : c.pstr("hero", "");
    if (!hero.empty()) k.hero = R.findType(hero);
    return k;
}

int permille(const Ctx& c, const char* key, int def) {
    const Json& v = c.P[key];
    if (v.type() == Json::Type::Bool) return v.boolean() ? 1000 : 0;
    if (!v.isNumber()) return def;
    return int(std::clamp<int64_t>((q16(v.fx()) * 1000) >> 16, 0, 1000));
}

// The groups of tiles in the order of city_fill.fdg.
constexpr const char* kLooks[] = {"x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7", "x8", "x9", "x10", "x11", "x12", "x13", "x14", "x15",
                                  "ns", "ew", "ns2", "ew2", "street", "walk", "water", "grass", "parking", "lot",
                                  "nsOpenE", "nsOpenW", "ns2OpenE", "ns2OpenW", "ewOpenS", "ewOpenN", "ew2OpenS", "ew2OpenN",
                                  "ns2EndN", "ns2EndS", "ew2EndW", "ew2EndE"};

// Reads what city_fill.make gives: parts of a length and then the items.
struct Reader {
    const int32_t* at;
    int next() { return *at++; }
    template <int N, class Fn> void each(Fn&& fn) {
        for (int i = next(); i > 0; --i, at += N) fn(at);
    }
};

Json num(int v) { return Json::number(int64_t(v)); }
Json quarter(int q) { return (q % 4) == 0 ? Json::number(int64_t(q / 4)) : Json::number(Real::fromRatio(q, 4)); }

} // namespace

bool generateCity(Ctx& c, const GenRequest& req, Json& map, std::string* err) {
    const Json& sz = c.P["size"];
    const bool mapSize = req.params["size"].isNull() && map["size"].isArray();
    const int W = int(mapSize ? map["size"][size_t(0)].integer(96) : sz.isArray() ? sz[size_t(0)].integer(96) : 96);
    const int H = int(mapSize ? map["size"][size_t(1)].integer(72) : sz.isArray() ? sz[size_t(1)].integer(72) : 72);
    if (W < 32 || H < 32 || W > 1024 || H > 1024) { if (err) *err = "generate (city): size must be 32..1024 cells per side"; return false; }
    const bool organic = c.pstr("layout", "grid") == "organic";
    if (organic && std::min(W, H) < 128) { if (err) *err = "generate (city): layout \"organic\" needs at least 128 cells per side"; return false; }
    const Kit kit = findKit(c);
    const size_t n = size_t(W) * size_t(H);

    // ---- what the plan needs: letters of the cells and tiles
    std::string letters = ".......#...";
    letters[4] = '~';
    std::vector<std::string> layers;
    for (auto& l : map["generate"]["layerIds"].items()) layers.push_back(l.str());
    if (layers.empty()) for (auto& l : c.rulesJson["terrain"]["layers"].items()) layers.push_back(l.getStr("id"));
    const auto layerOf = [&](std::initializer_list<const char*> names) {
        for (const char* nm : names) for (size_t i = 0; i < layers.size() && i < 4; ++i) if (layers[i] == nm) return char('0' + i);
        return '.';
    };
    const char lRoad = layerOf({"asphalt", "road"}), lWalk = layerOf({"pavement", "concrete", "sidewalk"}), lGrass = layerOf({"grass"});
    const char lLot = layerOf({"lot", "gravel", "dirt", "earth", "pavement", "concrete"});
    const bool material = lRoad != '.' || lWalk != '.' || lGrass != '.';
    // in the order of the kinds of cells: lot, road, street, pavement, water, park, car park, island, building, yard, drive
    letters += {lLot, lRoad, lRoad, lWalk, '.', lGrass, lRoad, lGrass, lLot, lGrass, lRoad};
    const bool tileset = c.P["tileset"].isString();
    const Json& tb = c.P["tileBases"];
    std::vector<int32_t> looks, tileOf;
    {
        const Json& ch = c.P["chars"];
        const auto chr = [&](const char* key, char def) { const std::string s = ch[key].isString() ? ch[key].str() : ""; return s.empty() ? def : s[0]; };
        const char road = chr("road", 'a'), street = chr("street", 's'), lot = chr("lot", 'l'), park = chr("park", 'g');
        // roundabout islands ("blocked"): a tileset terrain whose cell is '#'
        letters += {lot, road, street, chr("pavement", 'p'), chr("water", 'w'), park, chr("parking", 'k'), chr("blocked", park), lot, park, street};
        // a base is a tile index, or a list of them: looks of the same piece (clean, cracked, patched), one per segment
        for (const char* key : kLooks) {
            const Json& v = tb[key];
            looks.push_back(int32_t(tileOf.size()));
            if (v.isArray()) for (const Json& t : v.items()) tileOf.push_back(int32_t(t.integer(-1)));
            else if (v.isNumber()) tileOf.push_back(int32_t(v.integer(-1)));
            looks.push_back(int32_t(tileOf.size()) - looks.back());
        }
    }
    const int relief = std::clamp(c.pint("relief", organic ? 8 : 0), 0, 40);
    std::vector<int32_t> heights(relief > 0 ? size_t(W + 1) * size_t(H + 1) : 0);
    std::string ground(n, '.'), stuff(material ? n : 0, '.'), cells(tileset ? n : 0, '.');

    // ---- the city itself (engine/fledge/city_plan.fdg, city_fill.fdg)
    const ::CityPlan plan{
        .seed = c.seed64 ^ 0x63697479706c616eull, .noise = c.seed, .wide = W, .high = H, .spacing = c.pint("arterialSpacing", 26),
        .river = permille(c, "river", 1000), .river_wide = c.pint("riverWidth", organic ? 8 : 6), .block_wide = c.pint("blockWidth", 14),
        .block_high = c.pint("blockDepth", 12), .downtown = permille(c, "downtown", 380), .suburbs = permille(c, "suburbs", 880),
        .radials = permille(c, "radials", 800), .roundabouts = permille(c, "roundabouts", 250), .parks = permille(c, "parks", 150),
        .parking = permille(c, "parking", 80), .trees = permille(c, "trees", 180), .props = permille(c, "props", 60), .people = permille(c, "people", 40),
        .cars = permille(c, "cars", 220), .tree_budget = c.pint("treeBudget", 1500), .relief = relief, .hero = kit.hero, .crowd = c.np >= 2 ? 2 : 0,
        .grown = organic, .tiled = tileset && tb.isObject(), .exact = std::is_same_v<Real, Fixed>};
    const fledge::detail::ThreadMemory memory;
    const auto made = nemi_fdg_city_make(plan, listOf(kit.types), listOf(letters), listOf(looks), listOf(tileOf), listOf(heights), listOf(ground), listOf(stuff), listOf(cells));
    if (made.len < 1) { if (err) *err = "generate (city): the city could not be made"; return false; }
    Reader r{made.ptr};
    const int left = r.next(), top = r.next(), across = r.next(), down = r.next();
    const bool river = r.next() != 0;
    const int riverFrom = r.next(), riverTo = r.next();
    const int nRounds = r.next(), nParks = r.next(), nHouses = r.next(), nBuildings = r.next(), nCars = r.next(), nPeople = r.next();

    // ---- the map
    const auto rowsOf = [&](const std::string& s) {
        Json rows = Json::array();
        for (int z = 0; z < H; ++z) rows.push(Json::string(s.substr(size_t(z) * size_t(W), size_t(W))));
        return rows;
    };
    Json out = Json::object();
    for (auto& [k, v] : map.members()) {
        if (k == "generate" || k == "terrain" || k == "entities" || k == "size" || k == "tiles" || k == "city" || k == "generated" || k == "name") continue;
        out.set(k, v);
    }
    if (map.has("name")) out.set("name", map["name"]);
    Json size = Json::array(); size.push(num(W)); size.push(num(H));
    out.set("size", size);
    if (!map["players"].isArray() || map["players"].size() == 0) {
        Json players = Json::array();
        const char* names[2] = {"Player", "City"};
        for (int i = 0; i < std::max(1, std::min(c.np, 2)); ++i) { Json pl = Json::object(); pl.set("name", Json::string(names[i])); pl.set("team", num(i + 1)); players.push(pl); }
        out.set("players", players);
    }
    Json terrain = Json::object();
    terrain.set("rows", rowsOf(ground));
    if (relief > 0) {
        Json cs = Json::array();
        for (int32_t v : heights) cs.push(num(v));
        terrain.set("corners", cs);
    }
    out.set("terrain", terrain);
    if (material) out.set("terrainMaterial", rowsOf(stuff));   // visual: by the ids of the game's terrain layers

    // the plan for traffic and tools: roads (cell rectangles), junctions, bridges, blocks
    Json jroads = Json::array(), blocks = Json::array(), parkingAccess = Json::array(), curbParking = Json::array(), junctions = Json::array(), bridges = Json::array();
    int nRoads = 0, nBlocks = 0, nWays = 0;
    r.each<6>([&](const int32_t* v) {
        Json j = Json::object();
        j.set("id", num(nRoads++));
        j.set("class", Json::string(v[5] ? "street" : "arterial"));
        j.set("axis", Json::string(v[4] ? "ns" : "ew"));
        j.set("pos", num(v[0])); j.set("from", num(v[1])); j.set("to", num(v[2])); j.set("width", num(v[3]));
        j.set("lanes", num(v[3]));                          // one lane per cell, half each way
        jroads.push(j);
    });
    r.each<6>([&](const int32_t* v) {
        static const char* kUse[3] = {"buildings", "park", "parking"};
        static const char* kZone[3] = {"residential", "commercial", "industrial"};
        Json b = Json::object();
        b.set("x", num(v[0])); b.set("z", num(v[1])); b.set("w", num(v[2])); b.set("h", num(v[3]));
        b.set("use", Json::string(kUse[v[4]])); b.set("zone", Json::string(kZone[v[5]]));
        blocks.push(b);
        ++nBlocks;
    });
    r.each<2>([&](const int32_t* v) {
        Json a = Json::object();
        a.set("x", num(v[0])); a.set("z", num(v[1])); a.set("w", num(2)); a.set("h", num(1));
        parkingAccess.push(a);
    });
    r.each<4>([&](const int32_t* v) {
        Json bay = Json::object();
        bay.set("x", num(v[0])); bay.set("z", num(v[1]));
        bay.set("axis", Json::string(v[2] ? "ns" : "ew"));
        bay.set("road", num(v[3]));
        curbParking.push(bay);
    });
    r.each<7>([&](const int32_t* v) {
        static const char* kMeet[4] = {"roundabout", "cross", "t", "corner"};
        Json j = Json::object();
        j.set("x", num(v[0])); j.set("z", num(v[1])); j.set("w", num(v[2])); j.set("h", num(v[3]));
        Json rs = Json::array(); rs.push(num(v[4])); rs.push(num(v[5]));
        j.set("roads", rs);
        j.set("type", Json::string(kMeet[v[6]]));
        junctions.push(j);
    });
    r.each<3>([&](const int32_t* v) {
        Json b = Json::object();
        b.set("road", num(v[0])); b.set("from", num(v[1])); b.set("to", num(v[2]));
        bridges.push(b);
    });
    Json entities = Json::array();
    r.each<5>([&](const int32_t* v) {
        Json e = Json::object();
        e.set("type", Json::string(c.R.types[size_t(v[0])].id));
        e.set("owner", num(v[1]));
        Json pos = Json::array(); pos.push(quarter(v[2])); pos.push(quarter(v[3]));
        e.set("pos", pos);
        if (v[4] >= 0) e.set("facing", num(v[4]));
        entities.push(e);
    });
    out.set("entities", entities);
    Json fixed = Json::array();
    r.each<3>([&](const int32_t* v) { Json f = Json::array(); f.push(num(v[0])); f.push(num(v[1])); f.push(num(v[2])); fixed.push(f); });
    if (tileset) {   // one character per kind (params "chars"), exact road tiles when the tileset says where they are ("tileBases")
        Json tiles = Json::object();
        tiles.set("tileset", c.P["tileset"]);
        tiles.set("rows", rowsOf(cells));
        if (fixed.size()) tiles.set("fixed", fixed);
        tiles.set("seed", Json::number(int64_t(c.seed & 0x7fffffff)));
        out.set("tiles", tiles);
    }

    Json city = Json::object();
    city.set("cellMeters", c.rulesJson["driving"]["metersPerCell"].isNumber() ? c.rulesJson["driving"]["metersPerCell"] : num(4));
    city.set("traffic", Json::string("right"));
    city.set("roads", jroads);
    city.set("blocks", blocks);
    city.set("parkingAccess", parkingAccess);
    city.set("curbParking", curbParking);
    if (organic) {   // curved roads: centre lines in cells, the brush is `width` cells wide
        static const char* kWay[3] = {"avenue", "ring", "street"};
        const auto pointOf = [](int x, int z) { Json pt = Json::array(); pt.push(Json::number(Real::fromRatio(x, 256))); pt.push(Json::number(Real::fromRatio(z, 256))); return pt; };
        const auto cellOf = [](const int32_t* p) { Json cell = Json::array(); cell.push(num(p[0] >> 8)); cell.push(num(p[1] >> 8)); return cell; };
        std::vector<const int32_t*> points;
        Json paths = Json::array();
        for (nWays = r.next(); int(points.size()) < nWays;) {
            Json j = Json::object(), pts = Json::array();
            const int width = r.next(), sort = r.next(), count = r.next();
            j.set("id", num(nRoads + int(points.size())));
            j.set("class", Json::string(sort == 2 ? "street" : "arterial"));
            j.set("kind", Json::string(kWay[sort]));
            j.set("width", num(width)); j.set("lanes", num(width));
            for (int i = 0; i < count; ++i) pts.push(pointOf(r.at[i * 2], r.at[i * 2 + 1]));
            j.set("points", pts);
            paths.push(j);
            points.push_back(r.at);
            r.at += count * 2;
        }
        city.set("paths", paths);
        r.each<3>([&](const int32_t* v) {
            const int32_t* p = points[size_t(v[0])];
            Json b = Json::object();
            b.set("road", num(nRoads + v[0])); b.set("from", cellOf(p + v[1] * 2)); b.set("to", cellOf(p + v[2] * 2));
            bridges.push(b);
        });
        r.each<5>([&](const int32_t* v) {                    // junctions of curved roads: a point and a radius instead of a rectangle
            static const char* kMeet[4] = {"t", "cross", "join", "end"};
            Json j = Json::object(), rs = Json::array();
            j.set("x", Json::number(Real::fromRatio(v[0], 256))); j.set("z", Json::number(Real::fromRatio(v[1], 256)));
            j.set("radius", num(3));
            rs.push(num(v[2])); if (v[3] >= 0) rs.push(num(v[3]));
            j.set("roads", rs);
            j.set("type", Json::string(kMeet[v[4]]));
            junctions.push(j);
        });
        Json dt = Json::object();
        dt.set("x", num(left)); dt.set("z", num(top)); dt.set("w", num(across)); dt.set("h", num(down));
        city.set("downtown", dt);
    }
    city.set("junctions", junctions);
    city.set("bridges", bridges);
    if (river) { Json rv = Json::object(); rv.set("from", num(riverFrom)); rv.set("to", num(riverTo)); city.set("river", rv); }
    out.set("city", city);

    Json g = Json::object();
    g.set("preset", Json::string(req.preset));
    g.set("seed", Json::number(int64_t(req.seed & 0x7fffffffffffffffull)));
    g.set("players", num(c.np));
    g.set("roads", num(nRoads)); g.set("junctions", num(int(city["junctions"].size()))); g.set("bridges", num(int(city["bridges"].size())));
    g.set("roundabouts", num(nRounds)); g.set("blocks", num(nBlocks)); g.set("parks", num(nParks));
    if (organic) { g.set("paths", num(nWays)); g.set("houses", num(nHouses)); }
    g.set("buildings", num(nBuildings)); g.set("cars", num(nCars)); g.set("people", num(nPeople));
    Json warn = Json::array();
    if (!kit.has(Building)) warn.push(Json::string("no structure type has the tag 'building': blocks without buildings became parks"));
    if (kit.hero < 0) warn.push(Json::string("no hero type (rules directControl.heroes or params.hero): no player start"));
    if (!kit.has(Car)) warn.push(Json::string("no vehicle types (rules driving.vehicles or the tag 'vehicle')"));
    if (warn.size()) g.set("warnings", warn);
    out.set("generated", g);
    map = std::move(out);
    return true;
}

} // namespace nemi::gen
