// City traffic (rules "traffic", Traffic.h): the road network from the map's tiles, signals and their light props,
// the bot driver of each traffic car, and the pedestrians. Fixed maths only; every loop runs in entity-index order,
// randomness only from sim.rng().
#include "Traffic.h"
#include "engine/game/fledge/MatchSession.h"
#include "TrafficInternal.h"
#include "engine/mechanics/world/SimulationLod.h"
#include "TrafficRoads.h"
#include "Systems.h"
#include "TrafficPriority.h"
#include "ServiceCustody.h"
#include "engine/game/fledge/TrafficWays.h"
#include "engine/mechanics/traffic/TrafficRoutes.h"
#include "../core/Archive.h"
#include "../core/FixedMath.h"
#include <algorithm>
#include <stdexcept>

namespace nemi::game {

TrafficData& trafficDataOf(const World& w) {
    static TrafficData kNone;   // no traffic: queries see an empty city (never written)
    const TrafficConfig* c = w.resourceConst<TrafficConfig>();
    return c && c->data ? *c->data : kNone;
}
void trafficScaleLimits(World& w, int percent) { if (trafficData(w)) trafficScaleLimits(trafficDataOf(w), percent); }
const TrafficData* trafficData(const World& w) {
    const TrafficConfig* c = w.resourceConst<TrafficConfig>();
    return c && c->data ? c->data.get() : nullptr;
}

using namespace nemi::roads;   // spline roads (engine/roads)

using namespace detail;
namespace tl = lib::mechanics;

namespace {
const Real kUnit = Real::fromInt(1);

Real number(const Json& j, const char* key, Real def, const std::string& where, bool positive) {
    if (!j.isObject() || !j.has(key)) return def;
    Real v = j.getFx(key, def);
    if (v < Real{} || (positive && v == Real{}))
        throw std::runtime_error(where + "." + key + (positive ? ": must be positive" : ": must not be negative"));
    return v;
}
int integer(const Json& j, const char* key, int def, int lo, int hi, const std::string& where) {
    if (!j.isObject() || !j.has(key)) return def;
    const int64_t v = j.getInt(key, def);
    if (v < lo || v > hi) throw std::runtime_error(where + "." + key + ": " + std::to_string(lo) + ".." + std::to_string(hi));
    return int(v);
}
// [min, max] pair: "key": [a, b] or a single number
void range(const Json& j, const char* key, Real& lo, Real& hi, const std::string& where) {
    if (!j.isObject() || !j.has(key)) return;
    const Json& v = j[key];
    if (v.isNumber()) { lo = hi = v.fx(); }
    else if (v.isArray() && v.size() == 2) { lo = v[0].fx(); hi = v[1].fx(); }
    else throw std::runtime_error(where + "." + key + ": a number or [min, max]");
    if (lo < Real{} || hi < lo) throw std::runtime_error(where + "." + key + ": 0 <= min <= max");
}
uint32_t ticksOf(Real seconds, uint32_t rate) { return uint32_t(std::max<int64_t>(0, (seconds * int64_t(rate)).toInt())); }
Vec2 v2(Vec3 p) { return {p.x, p.z}; }

} // namespace

// ================================================================= data

TrafficRules parseTraffic(const Json& j, const std::vector<std::string>& ids, uint32_t tickRate) {
    TrafficRules r;
    if (!j.isObject() || !j.getBool("enabled", true)) return r;
    r.enabled = true;
    auto typeOf = [&](const std::string& id, const std::string& where) {
        for (size_t i = 0; i < ids.size(); ++i) if (ids[i] == id) return uint16_t(i);
        throw std::runtime_error(where + ": unknown type '" + id + "'");
    };
    auto weighted = [&](const Json& v, const std::string& where) {
        std::vector<TrafficWeighted> out;
        if (v.isArray()) {
            for (const Json& e : v.items()) {
                TrafficWeighted t;
                if (e.isString()) t.type = typeOf(e.str(), where);
                else if (e.isObject()) { t.type = typeOf(e.getStr("type"), where); t.weight = integer(e, "weight", 1, 1, 1000000, where); }
                else throw std::runtime_error(where + ": type ids or {\"type\", \"weight\"}");
                out.push_back(t);
            }
        } else if (v.isObject()) {
            for (const auto& [id, wgt] : v.members()) {
                TrafficWeighted t; t.type = typeOf(id, where);
                const int64_t n = wgt.integer(1);
                if (n < 1 || n > 1000000) throw std::runtime_error(where + "." + id + ": weight 1..1000000");
                t.weight = int(n);
                out.push_back(t);
            }
        } else if (!v.isNull()) throw std::runtime_error(where + ": a list of type ids or {id: weight}");
        return out;
    };

    const Json& roads = j["roads"];
    r.roadTiles = roads.getStr("tiles");
    r.roadNetwork = roads.getBool("network", false);
    if (r.roadTiles.empty() && !r.roadNetwork)
        throw std::runtime_error("traffic.roads.tiles: the map tile characters of road cells (or \"network\": true: the map's spline roads)");
    r.net.laneWidth = number(roads, "laneWidth", r.net.laneWidth, "traffic.roads", true);
    r.net.parkingLanes = integer(roads, "parkingLanes", 0, 0, 8, "traffic.roads");
    r.net.maxRoadWidth = integer(roads, "maxWidth", 6, 1, 64, "traffic.roads");
    const std::string side = roads.getStr("side", "right");
    if (side == "left") r.net.leftHand = true;
    else if (side != "right") throw std::runtime_error("traffic.roads.side: 'right' or 'left' (got '" + side + "')");

    const Json& c = j["cars"];
    r.cars = weighted(c["types"], "traffic.cars.types");
    r.maxCars = integer(c, "max", r.cars.empty() ? 0 : r.maxCars, 0, 512, "traffic.cars");
    r.carOwner = uint8_t(integer(c, "owner", 0, 0, 255, "traffic.cars"));
    r.spawnMin = number(c, "spawnMin", r.spawnMin, "traffic.cars", false);
    r.spawnMax = number(c, "spawnMax", r.spawnMax, "traffic.cars", true);
    r.despawn = number(c, "despawn", r.despawn, "traffic.cars", true);
    if (r.spawnMax <= r.spawnMin || r.despawn < r.spawnMax) throw std::runtime_error("traffic.cars: spawnMin < spawnMax <= despawn");
    range(c, "speed", r.speedMin, r.speedMax, "traffic.cars");
    if (r.speedMax <= Real{}) throw std::runtime_error("traffic.cars.speed: must be positive");
    r.turnSpeed = number(c, "turnSpeed", r.turnSpeed, "traffic.cars", true);
    r.decel = number(c, "decel", r.decel, "traffic.cars", true);
    r.gap = number(c, "gap", r.gap, "traffic.cars", false);
    r.straight = integer(c, "straight", r.straight, 0, 1000, "traffic.cars");
    r.turn = integer(c, "turn", r.turn, 0, 1000, "traffic.cars");
    if (r.straight + r.turn == 0) throw std::runtime_error("traffic.cars: straight + turn must be positive");
    r.driver.steerGain = number(c, "steering", r.driver.steerGain, "traffic.cars", true);

    const Json& b = j["buses"];
    r.buses = weighted(b["types"], "traffic.buses.types");
    r.maxBuses = integer(b, "max", r.buses.empty() ? 0 : 2, 0, 128, "traffic.buses");
    if (const Json& stops = b["stops"]; stops.isArray()) for (const Json& e : stops.items()) r.stopTypes.push_back(typeOf(e.str(), "traffic.buses.stops"));
    else if (stops.isString()) r.stopTypes.push_back(typeOf(stops.str(), "traffic.buses.stops"));
    std::sort(r.stopTypes.begin(), r.stopTypes.end());
    r.autoStops = integer(b, "autoStops", 0, 0, 100000, "traffic.buses");
    range(b, "speed", r.busMin, r.busMax, "traffic.buses");
    range(b, "dwell", r.dwellMin, r.dwellMax, "traffic.buses");
    r.passengers = integer(b, "passengers", r.passengers, 0, 16, "traffic.buses");
    if (const Json& ln = b["lines"]; ln.isNumber()) r.autoLines = integer(b, "lines", 4, 0, 7, "traffic.buses");
    else if (ln.isArray()) {
        r.autoLines = 0;
        for (size_t i = 0; i < ln.size(); ++i) {
            const std::string at = "traffic.buses.lines[" + std::to_string(i) + "]";
            TrafficRules::LineDef d;
            d.id = ln[i].getStr("id", std::to_string(i + 1));
            const Json& via = ln[i]["via"];
            if (!via.isArray() || via.size() < 2) throw std::runtime_error(at + ".via: at least two points [[x, z], ...]");
            for (const Json& q : via.items()) { if (q.size() < 2) throw std::runtime_error(at + ".via: points are [x, z]"); d.via.push_back({q[0].fx(), q[1].fx()}); }
            r.lineDefs.push_back(std::move(d));
        }
        if (r.lineDefs.size() > 64) throw std::runtime_error("traffic.buses.lines: at most 64");
    }
    if (const Json& dp = b["depot"]; dp.isArray()) {
        if (dp.size() < 2) throw std::runtime_error("traffic.buses.depot: [x, z]");
        r.busDepots.push_back({dp[0].fx(), dp[1].fx()});
    }
    if (const Json& ds = b["depots"]; ds.isArray())
        for (size_t i = 0; i < ds.size(); ++i) {
            if (!ds[i].isArray() || ds[i].size() < 2) throw std::runtime_error("traffic.buses.depots[" + std::to_string(i) + "]: [x, z]");
            r.busDepots.push_back({ds[i][0].fx(), ds[i][1].fx()});
        }
    if (!r.busDepots.empty()) { r.busDepot = true; r.busCrew = b.getStr("crew", ""); }
    if (!r.buses.empty() && r.busMax <= Real{}) throw std::runtime_error("traffic.buses.speed: must be positive");

    const Json& em = j["emergency"];
    r.emergency = weighted(em["types"], "traffic.emergency.types");
    for (const Json& t : j["wideRoads"].items()) r.wideRoadTypes.push_back(typeOf(t.str(), "traffic.wideRoads"));
    r.maxEmergency = integer(em, "max", r.emergency.empty() ? 0 : 1, 0, 32, "traffic.emergency");
    range(em, "speed", r.emMin, r.emMax, "traffic.emergency");
    range(em, "interval", r.emIntervalMin, r.emIntervalMax, "traffic.emergency");
    r.yieldRadius = number(em, "yield", r.yieldRadius, "traffic.emergency", false);
    if (!r.emergency.empty() && r.emMax <= Real{}) throw std::runtime_error("traffic.emergency.speed: must be positive");

    const Json& s = j["signals"];
    r.signals = !(s.type() == Json::Type::Bool && !s.boolean(true));
    r.greenS = number(s, "green", r.greenS, "traffic.signals", true);
    r.yellowS = number(s, "yellow", r.yellowS, "traffic.signals", false);
    r.allRedS = number(s, "allRed", r.allRedS, "traffic.signals", false);
    r.walkS = number(s, "walk", fxMin(r.walkS, r.greenS), "traffic.signals", false);
    r.timing.green = std::max<uint32_t>(1, ticksOf(r.greenS, tickRate));
    r.timing.yellow = ticksOf(r.yellowS, tickRate);
    r.timing.allRed = ticksOf(r.allRedS, tickRate);
    r.timing.walk = ticksOf(r.walkS, tickRate);
    const std::string off = s.getStr("offset", "random");
    if (off == "random") r.offsetMode = 0; else if (off == "wave") r.offsetMode = 1; else if (off == "none") r.offsetMode = 2;
    else throw std::runtime_error("traffic.signals.offset: 'random', 'wave' or 'none' (got '" + off + "')");
    if (const Json& lights = s["lights"]; lights.isObject()) {
        const char* names[3] = {"green", "yellow", "red"};
        for (int i = 0; i < 3; ++i) {
            const std::string id = lights.getStr(names[i]);
            if (id.empty()) throw std::runtime_error(std::string("traffic.signals.lights.") + names[i] + ": a prop type id");
            r.light[i] = typeOf(id, std::string("traffic.signals.lights.") + names[i]);
        }
    }
    r.placeLights = s.getBool("place", true);
    r.lightRadius = number(s, "radius", fxMax(r.despawn, r.spawnMax) + Real::fromInt(4), "traffic.signals", true);

    const Json& p = j["pedestrians"];
    r.walkTiles = p.getStr("walk");
    r.people = weighted(p["types"], "traffic.pedestrians.types");
    // (on spline roads the sidewalks come from the road network; tile maps name their sidewalk characters)
    if (!r.people.empty() && r.walkTiles.empty() && !(r.roadNetwork || r.roadTiles.empty()))
        throw std::runtime_error("traffic.pedestrians.walk: the map tile characters of sidewalk cells");
    r.maxPeople = integer(p, "max", r.people.empty() ? 0 : r.maxPeople, 0, 1024, "traffic.pedestrians");
    r.peopleOwner = uint8_t(integer(p, "owner", 0, 0, 255, "traffic.pedestrians"));
    r.peopleMin = number(p, "spawnMin", r.peopleMin, "traffic.pedestrians", false);
    r.peopleMax = number(p, "spawnMax", r.peopleMax, "traffic.pedestrians", true);
    r.peopleDespawn = number(p, "despawn", r.peopleDespawn, "traffic.pedestrians", true);
    r.peopleGrace = uint32_t((number(p, "grace", Real{}, "traffic.pedestrians", false) * Real::fromInt(int64_t(tickRate))).floorInt());
    if (r.peopleMax <= r.peopleMin || r.peopleDespawn < r.peopleMax) throw std::runtime_error("traffic.pedestrians: spawnMin < spawnMax <= despawn");
    Real rlo = Real::fromInt(r.routeMin), rhi = Real::fromInt(r.routeMax);
    range(p, "route", rlo, rhi, "traffic.pedestrians");
    r.routeMin = std::max(1, int(rlo.toInt())); r.routeMax = std::max(r.routeMin, int(rhi.toInt()));
    range(p, "pause", r.pauseMin, r.pauseMax, "traffic.pedestrians");
    r.side = number(p, "side", r.side, "traffic.pedestrians", false);
    if (r.side >= kHalf) throw std::runtime_error("traffic.pedestrians.side: below 0.5 cells");
    if (const Json& pn = p["panic"]; pn.isObject()) {
        r.panicRadius = number(pn, "radius", r.panicRadius, "traffic.pedestrians.panic", false);
        r.panicSeconds = number(pn, "seconds", r.panicSeconds, "traffic.pedestrians.panic", false);
        r.panicSpeed = number(pn, "speed", r.panicSpeed, "traffic.pedestrians.panic", true);
    }
    parseTrafficCity(j, r, ids, tickRate);
    parseTrafficPopulation(j, r, ids, tickRate);
    parseTrafficGangs(j, r, ids, tickRate);
    if (p.has("driver")) r.driverPerson = typeOf(p.getStr("driver"), "traffic.pedestrians.driver");
    return r;
}

TrafficStore* trafficStore(Simulation& sim) {
    TrafficData& T = trafficDataOf(sim.world());
 return trafficActive(T) ? sim.world().resource<TrafficStore>() : nullptr; }

void setupTraffic(Simulation& sim, GameCore& m, const Json& rulesJson, const Json& map) {
    sim.world().eraseResource<TrafficConfig>();
    auto data = std::make_shared<TrafficData>();
    TrafficData& T = *data;
    std::vector<std::string> ids;
    for (auto& t : m.rules().types) ids.push_back(t.id);
    const Json& mapBlock = map["traffic"];
    if (mapBlock.type() == Json::Type::Bool && !mapBlock.boolean(true)) return;   // this map has no traffic
    T.rules = parseTraffic(rulesJson["traffic"], ids, sim.tickRate());
    if (!trafficActive(T)) return;
    sim.world().setResource<TrafficConfig>(TrafficConfig{std::move(data), std::make_shared<TrafficScratch>()});   // shared: snapshots copy pointers
    T.coldTripCatchUp = world::readSimulationLod(rulesJson["simulationLod"]).enabled;
    const DrivingData* drv = drivingData(sim.world());
    std::vector<std::pair<std::string, const std::vector<TrafficWeighted>*>> fleets = {{"cars", &T.rules.cars}, {"buses", &T.rules.buses}, {"emergency", &T.rules.emergency}};
    for (auto& sv : T.rules.services) fleets.push_back({"services." + sv.id, &sv.types});
    for (auto& [name, list] : fleets) {
        if (list->empty()) continue;
        if (!drv || !drv->rules.enabled) throw std::runtime_error("traffic." + name + ": needs the 'driving' block (traffic cars are its vehicles)");
        for (auto& t : *list) {
            bool found = false;
            for (auto& v : drv->rules.vehicles) found = found || v.type == t.type;
            if (!found) throw std::runtime_error("traffic." + name + ".types: '" + ids[t.type] + "' is not in driving.vehicles");
        }
    }
    if (drv && drv->rules.enabled) T.mpc = drv->rules.metersPerCell;
    // service state (ServiceState.h): saved and hashed with the world
    sim.registerPersistentComponent<CustodyCar>("traffic.custody_car", 1);
    sim.registerPersistentComponent<InCustody>("traffic.in_custody", 1);
    sim.registerPersistentComponent<StandIn>("traffic.stand_in", 1);
    sim.registerPersistentComponent<ServicePassenger>("traffic.passenger", 1);
    sim.registerPersistentComponent<CarryCar>("traffic.carry_car", 1);
    sim.registerPersistentComponent<VehicleSignals>("traffic.vehicle_signals", 1);
    sim.registerPersistentComponent<VehicleDoor>("traffic.vehicle_door", 1);
    sim.registerPersistentComponent<ServiceHold>("traffic.service_hold", 1);
    sim.registerPersistentComponent<ServiceCrew>("traffic.service_crew", 1);
    sim.registerPersistentComponent<CrossingWait>("traffic.crossing_wait", 1);   // PedestrianVehicles.inc
    sim.registerPersistentComponent<CustodyPlayer>("traffic.custody_player", 1);   // on seat entities (ECS-only E1.4)
    sim.registerPersistentResource<ServiceLedger>("traffic.service_ledger", 2);   // v2: held players moved to CustodyPlayer
    T.noParking.clear();
    for (const Json& r : mapBlock["noParking"].items()) {   // map traffic.noParking: rectangles in cells
        if (!r.isArray() || r.size() != 4) throw std::runtime_error("traffic.noParking: expected [x0, z0, x1, z1] rectangles");
        T.noParking.push_back({r[0].fx(), r[1].fx(), r[2].fx(), r[3].fx()});
    }

    const MapGrid& g = m.state(sim).grid;
    const int w = g.w, h = g.h;
    std::vector<uint8_t> road(size_t(w) * size_t(h), 0), side(road.size(), 0);
    const Json& rn = map["roadNetwork"];
    const bool splines = rn.isObject() && rn["edges"].size() > 0 && (T.rules.roadNetwork || T.rules.roadTiles.empty());
    if (splines) {   // spline roads (TrafficRoads.cpp): curved pieces, junctions at the nodes
        const std::vector<RoadTypeDef> types = loadRoadTypes(rulesJson["roadTypes"]);
        const RoadNetwork roads = parseRoadNetwork(rn, types);
        std::vector<std::vector<Vec2>> decks;   // bridges / tunnels (docs/driving.md § Levels) join the roads at their mouths
        for (const Json& d : map["decks"].items()) {
            std::vector<Vec2> path;
            for (const Json& q : d["path"].items())
                if (q.isArray() && q.size() >= 2) path.push_back({q[0].fx(), q[1].fx()});
            if (path.size() >= 2) decks.push_back(std::move(path));
        }
        T.net = buildTrafficNetFromRoads(w, h, roads, types, T.rules.net, side, decks);
        for (size_t i = 0; i < road.size(); ++i) road[i] = T.net.pieceAt[i] >= 0 || T.net.junctionAt[i] >= 0;
    } else {
        // masks from the map's tile characters
        if (T.rules.roadTiles.empty()) throw std::runtime_error("traffic: roads.network is on but the map has no roadNetwork");
        const Json& rows = map["tiles"]["rows"];
        if (!rows.isArray()) throw std::runtime_error("traffic: the map needs a tiles layer (tiles.rows) to find its roads");
        for (int z = 0; z < h && size_t(z) < rows.size(); ++z) {
            const std::string row = rows[size_t(z)].str();
            for (int x = 0; x < w && size_t(x) < row.size(); ++x) {
                if (T.rules.roadTiles.find(row[size_t(x)]) != std::string::npos) road[size_t(z * w + x)] = 1;
                else if (!T.rules.walkTiles.empty() && T.rules.walkTiles.find(row[size_t(x)]) != std::string::npos) side[size_t(z * w + x)] = 1;
            }
        }
        T.net = tl::buildTrafficNet(w, h, road, T.rules.net);
    }
    if (!T.rules.signals) for (auto& j : T.net.junctions) j.signal = false;
    fledge::trafficCrossings(T, side);
    for (size_t i = 0; i < side.size(); ++i) if (T.walk[i] && !g.passable(int(i % size_t(w)), int(i / size_t(w)), kLayerGround)) T.walk[i] = side[i] = 0;   // props, buildings
    T.side = std::move(side);
    // signalised junctions by bucket: light props exist only around the heroes
    T.bw = (w + 15) / 16; T.bh = (h + 15) / 16;
    T.jbucket.assign(size_t(T.bw) * size_t(T.bh), {});
    for (size_t i = 0; i < T.net.junctions.size(); ++i) {
        const auto& jn = T.net.junctions[i];
        if (jn.signal) T.jbucket[size_t(((jn.z0 + jn.z1) / 2 / 16) * T.bw + (jn.x0 + jn.x1) / 2 / 16)].push_back(int32_t(i));
    }
    fledge::trafficKnown(T, road, !splines, sim.tickRate());   // spline junctions have no box of cells to look into
    trFindStops(sim);
    if (!T.rules.buses.empty() && T.rules.maxBuses > 0) fledge::trafficLines(T);
    trSetupCity(sim);
    trSetupPopulation(sim, map);
    sim.world().setResource<TrafficStore>();
}

// Bus stops: map objects of the stop types (shelters, signs) within 3 cells of a driven road. The bus calls on the
// side of the road the object stands on.
void trFindStops(Simulation& sim) {
    TrafficData& T = trafficDataOf(sim.world());
    T.stops.clear();
    if (T.rules.buses.empty()) return;
    World& w = sim.world();
    std::vector<std::pair<uint32_t, Vec2>> found;
    w.each<Unit, Transform>([&](Entity e, Unit& u, Transform& t) {
        if (std::binary_search(T.rules.stopTypes.begin(), T.rules.stopTypes.end(), u.type)) found.push_back({e.index, v2(t.pos)});
    });
    std::sort(found.begin(), found.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
    std::vector<Vec2> signs;
    for (auto& f : found) signs.push_back(f.second);
    fledge::trafficStops(T, signs);
}

// ================================================================= queries

tl::TrafficLight trafficLight(Simulation& sim, int j, tl::TrafficAxis axis) {
    TrafficData& T = trafficDataOf(sim.world());
    if (j < 0 || size_t(j) >= T.net.junctions.size() || !T.net.junctions[size_t(j)].signal) return tl::TrafficLight::Green;
    return tl::trafficLight(T.rules.timing, T.offset[size_t(j)], sim.tick(), axis);
}

int trafficJunctionAt(const TrafficData& T, Real x, Real z) {
    const int cx = int(x.floorInt()), cz = int(z.floorInt());
    int best = -1; int64_t bd = 0;
    for (size_t i = 0; i < T.net.junctions.size(); ++i) {
        const auto& jn = T.net.junctions[i];
        const int dx = cx < jn.x0 ? jn.x0 - cx : cx > jn.x1 ? cx - jn.x1 : 0, dz = cz < jn.z0 ? jn.z0 - cz : cz > jn.z1 ? cz - jn.z1 : 0;
        const int64_t d = int64_t(dx) * dx + int64_t(dz) * dz;
        if (d > 9) continue;
        if (best < 0 || d < bd) { best = int(i); bd = d; }
    }
    return best;
}

bool trafficOnRoad(const TrafficData& T, Vec2 p) {
    const int x = int(p.x.floorInt()), z = int(p.y.floorInt());
    if (x < 0 || z < 0 || x >= T.net.w || z >= T.net.h) return false;
    const size_t i = size_t(z * T.net.w + x);
    return T.net.pieceAt[i] >= 0 || T.net.junctionAt[i] >= 0;
}

void trafficScaleLimits(TrafficData& T, int percent) {
    if (!T.base) { T.base = true; T.baseLimits[0] = T.rules.maxCars; T.baseLimits[1] = T.rules.maxPeople; T.baseLimits[2] = T.rules.population.live; T.baseLimits[3] = T.rules.population.parked; }
    percent = std::clamp(percent, 100, 5000);
    auto scaled = [&](int v) { return int(int64_t(v) * percent / 100); };
    T.rules.maxCars = scaled(T.baseLimits[0]); T.rules.maxPeople = scaled(T.baseLimits[1]);
    T.rules.population.live = scaled(T.baseLimits[2]); T.rules.population.parked = scaled(T.baseLimits[3]);
}

namespace {
} // namespace

// ================================================================= hash / save

void hashTraffic(Simulation& sim, Hasher& h) {
    auto* st = trafficStore(sim);
    if (!st) return;
    const World& cw = sim.world();
    const auto cars = gatherByIndex<TrafficCar>(cw);
    const auto people = gatherByIndex<TrafficPerson>(cw);
    h.u32(uint32_t(cars.size()));
    for (auto& c : cars) {
        h.u64(c.e.packed()); h.u32(c.kind); h.i32(c.lastStop); h.u32(c.dwellUntil); h.i32(c.line); h.u32(c.lineLeg);
        h.i32(c.service); h.i32(c.citizen); h.u32(c.task); h.u32(c.call); h.u32(c.taskUntil); h.i32(c.destPiece); h.i32(c.homePiece); h.fx(c.destAlong); h.fx(c.homeAlong);
        h.u32(uint32_t(c.crew.size()));
        for (Entity cm : c.crew) h.u64(cm.packed());
        h.u32(c.wp); h.i32(c.tailPiece); h.i32(c.tailDir); h.u32(c.tailLane); h.fx(c.cruise);
        h.u32(c.stopped); h.u64(c.blocker.packed()); h.u64(c.ignore.packed()); h.u32(c.ignoreUntil); h.u32(c.reverseUntil); h.u32(c.lostSince); h.fx(c.anchor.x); h.fx(c.anchor.y); h.u32(c.anchorTick);
        h.u32(uint32_t(c.route.size()));
        for (auto& p : c.route) { h.fx(p.p.x); h.fx(p.p.y); h.i32(p.junction); h.u32(uint32_t(p.axis) | uint32_t(p.turn) << 8); }
    }
    h.u32(uint32_t(people.size()));
    for (auto& p : people) {
        h.u64(p.e.packed()); h.u32(uint32_t(p.state) | uint32_t(p.panic) << 8); h.u32(p.idx); h.u32(p.legEnd); h.u32(p.until); h.u32(p.moved);
        h.i32(p.citizen); h.i32(p.goal);
        h.fx(p.side); h.fx(p.hp); h.v3(p.lastPos); h.u32(p.legPt); h.u32(uint32_t(p.leg.size()));
        for (const Vec3& q : p.leg) h.v3(q);
        h.u32(uint32_t(p.path.size()));
        for (int32_t c : p.path) h.i32(c);
    }
    h.u32(uint32_t(st->lights.size()));
    for (auto& l : st->lights) { h.u64(l.e.packed()); h.i32(l.junction); h.u32(uint32_t(l.axis) | uint32_t(l.shown) << 8); }
    h.u32(uint32_t(st->incidents.size()));
    for (auto& i : st->incidents) {
        h.u32(i.id); h.u32(uint32_t(i.kind) | uint32_t(i.state) << 8); h.fx(i.pos.x); h.fx(i.pos.y); h.u64(i.subject.packed()); h.u64(i.offender.packed());
        h.u32(i.born); h.u32(i.assigned); h.u64(i.responder.packed()); h.u32(i.victim); h.u32(i.fatal); h.i32(i.citizen);
    }
    h.u32(uint32_t(st->patients.size()));
    for (auto& q : st->patients) { h.u32(q.type); h.fx(q.at.x); h.fx(q.at.y); h.u32(q.release); h.i32(q.citizen); }
    h.u32(uint32_t(st->citizens.size())); h.u32(st->citizenCursor);
    for (auto& c : st->citizens) if (c.held || c.off || c.journey) { h.u32(c.held); h.u32(c.off); h.u32(c.journey); }
    {
        const TrafficGang& g = st->gang;
        h.u32(g.state); h.i32(g.leader); h.i32(g.target); h.i32(g.loot); h.u64(g.car.packed()); h.u32(g.until); h.u32(g.call); h.u32(g.held);
        h.u32(uint32_t(g.members.size())); for (int32_t cm : g.members) h.i32(cm);
        h.u32(uint32_t(g.crew.size())); for (Entity cm : g.crew) h.u64(cm.packed());
        h.u32(uint32_t(st->exempt.size())); for (Entity cm : st->exempt) h.u64(cm.packed());
        h.u32(st->nextGang); h.u64(uint64_t(st->gangLoot)); h.u32(st->gangRobberies); h.u32(st->gangCaught);
    }
    for (auto& c : st->citizens) {
        h.u32(uint32_t(c.type) | uint32_t(c.shift) << 16 | uint32_t(c.state) << 24); h.i32(c.home); h.i32(c.work); h.u64(c.e.packed());
        h.fx(c.from.x); h.fx(c.from.y); h.u32(c.left); h.u32(c.eta);
        h.u32(uint32_t(c.commute) | uint32_t(c.leg) << 8 | uint32_t(c.carType) << 16); h.u64(c.car.packed()); h.i32(c.stopA); h.i32(c.stopB); h.i32(c.line); h.i32(c.school); h.u32(c.via);
    }
    h.u32(uint32_t(st->blows.size()));
    for (auto& b : st->blows) { h.u64(b.e.packed()); h.fx(b.damage); h.u32(b.tick); }
    h.u32(uint32_t(st->happened.size()));
    for (auto& e : st->happened) { h.u32(uint32_t(e.type) | uint32_t(e.unitType) << 16); h.v3(e.pos); h.u64(e.a.packed()); h.u64(e.b.packed()); h.fx(e.blow); }
    h.u32(st->nextIncident); h.u32(st->towed);
    const auto used = entitiesByIndex<TrafficUsedCar>(cw);
    h.u32(uint32_t(used.size()));
    for (Entity e : used) { h.u64(e.packed()); h.u32(cw.tryGetConst<TrafficUsedCar>(e)->since); }
    h.u32(uint32_t(st->gone.size()));
    for (auto& c : st->gone) { h.u64(c.e.packed()); h.u32(c.call); h.u32(uint32_t(c.crew.size())); for (Entity cm : c.crew) h.u64(cm.packed()); }
    h.u32(uint32_t(st->lit.size()));
    for (int32_t j : st->lit) h.i32(j);
    h.u32(uint32_t(st->placed)); h.u32(st->nextAdopt); h.u32(st->nextEmergency);
}

void io(Archive& a, TrafficWaypoint& p) { a(p.p.x, p.p.y, p.junction, p.axis, p.turn); }
void io(Archive& a, TrafficCar& c) {
    a(c.service, c.task, c.call, c.taskUntil, c.destPiece, c.homePiece, c.destAlong, c.homeAlong, c.crew, c.citizen, c.line, c.lineLeg);
    a(c.e, c.kind, c.lastStop, c.dwellUntil, c.route, c.wp, c.tailPiece, c.tailDir, c.tailLane, c.cruise, c.stopped, c.blocker, c.ignore, c.ignoreUntil, c.reverseUntil, c.lostSince, c.anchor.x, c.anchor.y, c.anchorTick);
}
void io(Archive& a, TrafficPerson& p) { a(p.e, p.state, p.path, p.idx, p.legEnd, p.leg, p.legPt, p.until, p.moved, p.side, p.hp, p.lastPos, p.panic, p.citizen, p.goal); }
void io(Archive& a, TrafficCitizen& c) { a(c.type, c.home, c.work, c.shift, c.state, c.e, c.from.x, c.from.y, c.left, c.eta, c.commute, c.leg, c.carType, c.car, c.stopA, c.stopB, c.line, c.school, c.via, c.held, c.off, c.journey); }
void io(Archive& a, TrafficIncident& i) { a(i.id, i.kind, i.state, i.pos.x, i.pos.y, i.subject, i.offender, i.born, i.assigned, i.responder, i.victim, i.fatal, i.citizen); }
void io(Archive& a, TrafficPatient& q) { a(q.type, q.at.x, q.at.y, q.release, q.citizen); }
void io(Archive& a, TrafficBlow& b) { a(b.e, b.damage, b.tick); }
void io(Archive& a, TrafficEvent& e) { a(e.type, e.unitType, e.pos, e.a, e.b, e.blow); }
void io(Archive& a, TrafficLightProp& l) { a(l.e, l.junction, l.axis, l.shown); }

void ioTraffic(Simulation& sim, Archive& a) {
    auto* st = trafficStore(sim);
    if (!st) return;
    // cars, people and used cars are components (ECS-only E2.5); the stream keeps the former sorted lists
    World& w = sim.world();
    auto cars = gatherByIndex<TrafficCar>(w);
    auto people = gatherByIndex<TrafficPerson>(w);
    a(cars, people, st->lights, st->lit, st->placed, st->nextAdopt, st->nextEmergency);
    {
        const auto list = entitiesByIndex<TrafficUsedCar>(w);
        uint32_t n = a.count(uint32_t(list.size()), 12);
        std::vector<std::pair<Entity, uint32_t>> used;
        if (a.writing()) for (Entity e : list) used.push_back({e, w.tryGetConst<TrafficUsedCar>(e)->since});
        else used.resize(n);
        for (auto& [e, since] : used) { if (!a.ok()) return; a(e, since); }
        if (!a.writing() && a.ok()) {
            for (Entity e : list) w.remove<TrafficUsedCar>(e);
            for (size_t i = 0; i < used.size(); ++i) {
                if (!w.alive(used[i].first) || (i && used[i - 1].first.index >= used[i].first.index)) { a.fail(); return; }
                w.add<TrafficUsedCar>(used[i].first, TrafficUsedCar{used[i].second});
            }
        }
    }
    a(st->incidents, st->nextIncident, st->towed, st->patients, st->happened, st->blows, st->citizens, st->citizenCursor, st->gone);
    if (!a.writing() && a.ok() && (!scatterByIndex(w, std::move(cars)) || !scatterByIndex(w, std::move(people)))) { a.fail(); return; }
    {
        TrafficGang& g = st->gang;
        a(g.state, g.leader, g.target, g.loot, g.members, g.car, g.crew, g.until, g.call, g.held, st->exempt, st->nextGang, st->gangLoot, st->gangRobberies, st->gangCaught);
    }
    if (!a.writing()) for (TrafficCar& c : byIndex<TrafficCar>(w)) c.input = {};
}

// ================================================================= per tick

void tickTrafficCollect(Simulation& sim) { runMatchSystem(sim, MatchSystem::Traffic); }

// ----------------------------------------------------------------- lights

// ----------------------------------------------------------------- cars

int trafficKindOf(Simulation& sim, Entity vehicle) {
    auto* st = trafficStore(sim);
    if (!st) return -1;
    const TrafficCar* c = sim.world().tryGetConst<TrafficCar>(vehicle);
    return c ? int(c->kind) : -1;
}

// ----------------------------------------------------------------- people

// ----------------------------------------------------------------- bus depot


// former inline accessors of the class (ECS-only E3)
bool trafficActive(const TrafficData& T) { return T.rules.enabled; }
size_t trafficLineCount(const TrafficData& T) { return T.lines.size(); }
const std::string& trafficLineId(const TrafficData& T, int line) { static const std::string none; return line >= 0 && size_t(line) < T.lines.size() ? T.lines[size_t(line)].id : none; }
const std::vector<int32_t>& trafficLineStops(const TrafficData& T, int line) { return T.lines[size_t(line)].stops; }
uint32_t trafficOffset(const TrafficData& T, int junction) { return junction >= 0 && size_t(junction) < T.offset.size() ? T.offset[size_t(junction)] : 0; }
int trafficStripAt(const TrafficData& T, int cell) { return cell >= 0 && size_t(cell) < T.stripAt.size() ? T.stripAt[size_t(cell)] : -1; }

} // namespace nemi::game
