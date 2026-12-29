// Driving on a grid map (Driving.h): the grid-map host of the vehicle system (engine/vehicles/Vehicles.h) -
// vehicle adoption, getting in / out, the hero's stick as the driver's controls, the sweep of the body over the map
// grid and other units, decks, damage and the race seats. Fixed maths only; every loop runs in entity-index order.
#include "engine/game/Driving.h"
#include "engine/vehicles/VehicleSystems.h"
#include "engine/core/SweptShapes.h"
namespace {
// Conservative rejection only: exact deckSpot, deck ordering and mouth rules still decide for nearby cars.
// Q16 normalization can displace a projected endpoint by < segment-length raw units per axis.
}
#include "engine/game/Systems.h"
#include "engine/core/Archive.h"
#include "engine/core/FixedMath.h"
#include "engine/roads/RoadNet.h"
#include "engine/mechanics/VehicleData.h"
#include "engine/mechanics/VehiclePersistence.h"
#include <algorithm>
#include <stdexcept>

namespace nemi::game {
using namespace detail;
namespace vl = lib::mechanics;
namespace vs = vehicles;

namespace {
const Real kUnit = Real::fromInt(1);

Vec3 forwardOf(Real yaw) { return {fxSinTurns(yaw), Real{}, fxCosTurns(yaw)}; }   // yaw 0 = +z, a quarter turn = +x
Vec3 rightOf(Vec3 f) { return {f.z, Real{}, -f.x}; }
Real number(const Json& j, const char* key, Real def, const std::string& where, bool positive) {
    Real v = j.getFx(key, def);
    if (v < Real{} || (positive && v == Real{}))
        throw std::runtime_error(where + "." + key + (positive ? ": must be positive" : ": must not be negative"));
    return v;
}
// Where a point is relative to a deck: distance along the centre line, distance from it, the way back to it.
struct DeckSpot {
    Real along, side;
    Vec3 toAxis;
    bool outside = true;   // past either end (the open mouths), or the deck has no line
};
const Real kMouth = Real::fromRatio(3, 2);   // cells from an end where the deck is still at ground height

DeckSpot deckSpot(const DrivingDeck& d, Vec3 p) {
    DeckSpot best;
    bool have = false;
    for (size_t i = 0; i + 1 < d.pts.size(); ++i) {
        const Vec3 a = flat(d.pts[i]);
        const Real len = d.at[i + 1] - d.at[i];
        const Vec3 dir = flat(d.pts[i + 1] - d.pts[i]) / len;
        const Real t = flat(p - a).dot(dir), tc = fxClamp(t, Real{}, len);
        const Vec3 dv = flat(a + dir * tc - p);
        const Real dist = dv.length();
        if (have && dist >= best.side) continue;
        best = {d.at[i] + tc, dist, dv, (i == 0 && t < Real{}) || (i + 2 == d.pts.size() && t > len)};
        have = true;
    }
    return best;
}
Real deckMouth(const DrivingDeck& d) { return fxMin(kMouth, d.length() / 2); }
// deep: far enough from both ends to be above / below the ground level
bool deckDeep(const DrivingDeck& d, Vec3 p) {
    const DeckSpot s = deckSpot(d, p);
    const Real m = deckMouth(d);
    return !s.outside && s.along > m && s.along < d.length() - m;
}
std::vector<DrivingDeck>& decksOf(Simulation& sim) {
    auto* d = sim.world().resource<DrivingDecks>();
    return d ? d->decks : sim.world().setResource<DrivingDecks>().decks;
}
} // namespace

// ================================================================= the vehicle system's host (Vehicles.h)

namespace {
DrivingData& drivingDataOf(const World& w) {
    static DrivingData kNone;   // no driving: an empty rule set (never written)
    const DrivingConfig* c = w.resourceConst<DrivingConfig>();
    return c && c->data ? *c->data : kNone;
}
} // namespace
static void drAdoptAndDrop(Simulation& sim, GameCore& m);
static void drAdoptOne(Simulation& sim, GameCore& m, Entity e);
static bool drLeave(Simulation& sim, GameCore& m, Entity car, Entity hero, bool forced);
static const vehicles::VehicleType* drTypeOf(const DrivingData& T, uint16_t unitType);

// ================================================================= data

const DrivingData* drivingData(const World& w) {
    const DrivingConfig* c = w.resourceConst<DrivingConfig>();
    return c && c->data ? c->data.get() : nullptr;
}

const std::vector<DrivingDeck>* drivingDecks(Simulation& sim) {
    DrivingData& T = drivingDataOf(sim.world());
    if (!T.rules.enabled) return nullptr;
    const auto* d = sim.world().resource<DrivingDecks>();
    return d ? &d->decks : nullptr;
}

void setupDriving(Simulation& sim, GameCore& m, const Json& rulesJson) {
    sim.world().eraseResource<DrivingConfig>();
    auto data = std::make_shared<DrivingData>();
    DrivingData& T = *data;
    std::vector<std::string> ids;
    for (auto& t : m.rules().types) ids.push_back(t.id);
    T.rules = vs::parseDriving(rulesJson["driving"], ids);
    if (!T.rules.enabled) return;
    sim.world().setResource<DrivingConfig>(DrivingConfig{std::move(data)});   // shared: snapshots copy a pointer
    if (!directControlRules(sim.world())) throw std::runtime_error("driving: needs the 'directControl' block (the hero is the driver)");
    T.rules.doorTicks = uint32_t((T.rules.doorSeconds * int64_t(sim.tickRate())).toInt());
    // how far a body of each type reaches from its centre (cars: half their length): the sweep's cheap first test
    T.reach.assign(m.rules().types.size(), Real{});
    for (size_t i = 0; i < T.reach.size(); ++i) T.reach[i] = m.rules().types[i].radius;
    for (auto& v : T.rules.vehicles) if (size_t(v.type) < T.reach.size()) T.reach[size_t(v.type)] = fxMax(v.length / 2, v.width / 2);
    sim.world().setResource<DrivingDecks>();
    drAdoptAndDrop(sim, m);
}

const vs::VehicleDrive* drivingCarOf(Simulation& sim, Entity driver) {
    DrivingData& T = drivingDataOf(sim.world());
    if (!T.rules.enabled || !driver.valid()) return nullptr;
    const vs::VehicleDrive* c = vs::driveOf(sim.world(), vs::vehicleOf(sim.world(), driver));
    return c && c->driver == driver ? c : nullptr;
}

Entity drivingVehicleOf(Simulation& sim, Entity driver) {
    return drivingCarOf(sim, driver) ? vs::vehicleOf(sim.world(), driver) : kNullEntity;
}

const vs::VehicleDrive* drivingCar(Simulation& sim, Entity vehicle) {
    DrivingData& T = drivingDataOf(sim.world());
    return T.rules.enabled ? vs::driveOf(sim.world(), vehicle) : nullptr;
}

bool drivingSetAutopilot(Simulation& sim, Entity vehicle, const vl::VehicleInput& input) {
    DrivingData& T = drivingDataOf(sim.world());
 return T.rules.enabled && vs::setAutopilot(sim.world(), vehicle, input); }
bool drivingClearAutopilot(Simulation& sim, Entity vehicle) {
    DrivingData& T = drivingDataOf(sim.world());
 return T.rules.enabled && vs::clearAutopilot(sim.world(), vehicle); }
bool drivingSetLocked(Simulation& sim, Entity vehicle, bool locked) {
    DrivingData& T = drivingDataOf(sim.world());
 return T.rules.enabled && vs::setLocked(sim.world(), vehicle, locked); }
bool drivingLocked(Simulation& sim, Entity vehicle) {
    DrivingData& T = drivingDataOf(sim.world());
 return T.rules.enabled && vs::isLocked(sim.world(), vehicle); }
Real drivingSpeed(Simulation& sim, Entity vehicle) {
    DrivingData& T = drivingDataOf(sim.world());
 return T.rules.enabled ? vs::speedOf(sim.world(), vehicle) : Real{}; }

void hashDriving(Simulation& sim, Hasher& h) {
    DrivingData& T = drivingDataOf(sim.world());
    if (!T.rules.enabled) return;
    const auto* d = drivingDecks(sim);
    vs::hashVehicles(sim.world(), h, d && !d->empty());
    if (T.race) T.race->hash(sim.world(), h);   // maps with a race only
}

// The vehicles themselves are unit pools (VehicleDrive, VehicleOccupant: Save.cpp); here the decks and the race.
void ioDriving(Simulation& sim, Archive& a) {
    DrivingData& T = drivingDataOf(sim.world());
    if (!T.rules.enabled) return;
    auto& decks = decksOf(sim);
    uint32_t nd = uint32_t(decks.size());
    nemi::io(a, nd);
    if (!a.writing()) { if (nd > 100000) { a.fail(); return; } decks.assign(nd, {}); }
    for (auto& d : decks) a(d.id, d.width, d.pts, d.at);
    if (!a.writing()) {
        World& w = sim.world();
        for (Entity e : vs::vehicleEntities(w)) {
            const vs::VehicleDrive& c = *vs::driveOf(w, e);
            if (!vs::valid(c) || c.deck >= int(nd) || !w.has<Unit>(e) || !T.rules.type(c.type)) { a.fail(); return; }
        }
    }
    if (T.race) {   // maps with a race only: layout unchanged otherwise
        auto* rs = vs::VehicleRace::state(sim.world());
        vs::VehicleRace::io(a, rs ? *rs : sim.world().setResource<vs::RaceState>());
    }
}

// ================================================================= levels

void drivingLoadMap(Simulation& sim, const Json& map, const Json& roadTypes) {
    DrivingData& T = drivingDataOf(sim.world());
    if (!T.rules.enabled) return;
    auto& decks = decksOf(sim);
    decks.clear();
    // map "surfaces": road surface zones in cells (names from rules driving.surfaces / the built-in table)
    T.surfaceZones.clear();
    if (map.has("surfaces")) T.surfaceZones = vl::readVehicleSurfaceZones(map["surfaces"], T.rules.surfaces, "map surfaces");
    Json list = map["decks"];
    if (!list.isNull() && !list.isArray()) throw std::runtime_error("map decks: expected a list");
    // spline roads: their bridge and tunnel spans are decks too (heights over the ground, engine/roads roadDecks)
    if (map["roadNetwork"].isObject()) {
        const std::vector<roads::RoadTypeDef> types = roads::loadRoadTypes(roadTypes);
        const roads::RoadNetwork net = roads::parseRoadNetwork(map["roadNetwork"], types);
        const Json more = roads::roadDecks(net, types, roads::buildRoadGeometry(net, types));
        if (more.size() > 0) {
            if (list.isNull()) list = Json::array();
            for (auto& d : more.items()) list.push(d);
        }
    }
    if (list.isNull()) return;
    for (auto& dj : list.items()) {
        DrivingDeck d;
        d.id = dj.getStr("id");
        const std::string where = "map decks" + (d.id.empty() ? std::string() : " '" + d.id + "'");
        d.width = number(dj, "width", Real::fromInt(2), where, true);
        const Json& path = dj["path"];
        if (!path.isArray() || path.size() < 2) throw std::runtime_error(where + ".path: needs at least two points [x, z] or [x, z, height]");
        for (auto& pj : path.items()) {
            if (!pj.isArray() || pj.size() < 2 || pj.size() > 3) throw std::runtime_error(where + ".path: a point is [x, z] or [x, z, height]");
            const Vec3 p{pj[size_t(0)].fx(), pj.size() > 2 ? pj[size_t(2)].fx() : Real{}, pj[size_t(1)].fx()};
            Real at{};
            if (!d.pts.empty()) {
                const Real len = flat(p - d.pts.back()).length();
                if (len < Real::fromRatio(1, 16)) throw std::runtime_error(where + ".path: two points in the same place");
                at = d.at.back() + len;
            }
            d.pts.push_back(p);
            d.at.push_back(at);
        }
        if (decks.size() >= 32000) throw std::runtime_error("map decks: too many");
        decks.push_back(std::move(d));
    }
}

int drivingDeckOf(Simulation& sim, Entity vehicle) {
    const vs::VehicleDrive* c = drivingCar(sim, vehicle);
    return c ? c->deck : -1;
}

int drivingDeckIndex(Simulation& sim, const std::string& id) {
    if (const auto* d = drivingDecks(sim))
        for (size_t i = 0; i < d->size(); ++i) if ((*d)[i].id == id) return int(i);
    return -1;
}

Real drivingHeight(Simulation& sim, Entity vehicle) {
    DrivingData& T = drivingDataOf(sim.world());
    const auto* ds = drivingDecks(sim);
    const vs::VehicleDrive* c = drivingCar(sim, vehicle);
    if (!ds || !c || c->deck < 0) return {};
    const DrivingDeck& d = (*ds)[size_t(c->deck)];
    const Real mpc = T.rules.metersPerCell;
    const DeckSpot s = deckSpot(d, Vec3{c->controller.position.x / mpc, Real{}, c->controller.position.z / mpc});
    for (size_t i = 0; i + 1 < d.pts.size(); ++i)
        if (s.along <= d.at[i + 1] || i + 2 == d.pts.size())
            return d.pts[i].y + (d.pts[i + 1].y - d.pts[i].y) * fxClamp((s.along - d.at[i]) / (d.at[i + 1] - d.at[i]), Real{}, kUnit);
    return {};
}

// ================================================================= getting in and out

static void drAdoptAndDrop(Simulation& sim, GameCore& m) {
    DrivingData& T = drivingDataOf(sim.world());
    World& w = sim.world();
    // gone or destroyed vehicles: the driver is thrown out where the wreck is (in the vehicles' entity order)
    struct Gone { Entity car, hero; };
    std::vector<Gone> gone;
    w.eachExisting<vs::VehicleDrive>([&](Entity e, vs::VehicleDrive& c) { if (w.get<Unit>(e).hp <= Real{}) gone.push_back({e, c.driver}); });
    w.eachExisting<vs::VehicleOccupant>([&](Entity hero, vs::VehicleOccupant& o) { if (!w.alive(o.vehicle)) gone.push_back({o.vehicle, hero}); });
    std::sort(gone.begin(), gone.end(), [](const Gone& a, const Gone& b) { return a.car.index < b.car.index; });
    for (const Gone& g : gone) {
        if (g.hero.valid()) drLeave(sim, m, g.car, g.hero, true);
        if (w.alive(g.car)) w.remove<vs::VehicleDrive>(g.car);
    }
    std::vector<Entity> fresh;
    w.each<Unit, Transform>([&](Entity e, Unit& u, Transform&) {
        if (u.hp <= Real{} || (u.flags & (kUnitOffMap | kUnitUnderConstruction)) || !drTypeOf(T, u.type)) return;
        if (!w.has<vs::VehicleDrive>(e)) fresh.push_back(e);
    });
    std::sort(fresh.begin(), fresh.end(), [](Entity a, Entity b) { return a.index < b.index; });
    for (Entity e : fresh) drAdoptOne(sim, m, e);
}

static void drAdoptOne(Simulation& sim, GameCore& m, Entity e) {
    DrivingData& T = drivingDataOf(sim.world());
    World& w = sim.world();
    Unit& u = w.get<Unit>(e);
    const vs::VehicleType& vt = *drTypeOf(T, u.type);
    const Vec3 p = w.get<Transform>(e).pos;
    vs::addVehicle(w, e, vt, {p.x * T.rules.metersPerCell, Real{}, p.z * T.rules.metersPerCell}, fromQ16(directControlAngleOf(u.facing)));
    w.get<Unit>(e).flags |= kUnitPossessed;          // unit orders and the movement system leave it to this file
    if (auto* o = w.tryGet<Orders>(e)) o->queue.clear();
    if (w.has<Mobile>(e)) m.stopMoving(sim, e);
}

Entity drivingEnterTarget(Simulation& sim, GameCore& m, Entity hero) {
    DrivingData& T = drivingDataOf(sim.world());
    World& w = sim.world();
    const auto* ds = drivingDecks(sim);
    if (!ds || !w.alive(hero)) return kNullEntity;
    const Unit& hu = w.get<Unit>(hero);
    if (hu.hp <= Real{} || (hu.flags & kUnitOffMap)) return kNullEntity;
    const Vec3 hp = w.get<Transform>(hero).pos;
    const Real hr = m.rules().types[hu.type].radius;
    Entity best = kNullEntity;
    Real bestD{};
    for (Entity e : vs::vehicleEntities(w)) {
        const vs::VehicleDrive& c = *vs::driveOf(w, e);
        if (c.driver.valid()) continue;
        const Unit& cu = w.get<Unit>(e);
        if (cu.hp <= Real{}) continue;
        const Real d = flat(w.get<Transform>(e).pos - hp).length() - drTypeOf(T, cu.type)->length / 2 - hr;
        if (d > T.rules.enterRange) continue;
        if (c.deck >= 0 && deckDeep((*ds)[size_t(c.deck)], w.get<Transform>(e).pos)) continue;   // above / below the hero
        if (!best.valid() || d < bestD) { best = e; bestD = d; }   // entity order: ties keep the lower index
    }
    return best;
}

// The car's pose comes from its VehicleDrive, or (the car is gone) from the driver's VehicleOccupant.
static bool drLeave(Simulation& sim, GameCore& m, Entity car, Entity hero, bool forced) {
    DrivingData& T = drivingDataOf(sim.world());
    World& w = sim.world();
    vs::VehicleDrive* c = w.alive(car) ? vs::driveOf(w, car) : nullptr;
    if (!w.alive(hero)) { if (c) { c->driver = kNullEntity; c->player = 0; } return true; }
    const vs::VehicleOccupant* o = w.tryGet<vs::VehicleOccupant>(hero);
    if (!c && !o) return true;
    const Vec3 at = c ? c->controller.position : o->position;
    const Real yaw = c ? c->controller.yaw : o->yaw, v = c ? vl::vehicleForwardSpeed(c->controller) : o->speed;
    const int deck = c ? c->deck : o->deck;
    if (!forced && fxAbs(v) > T.rules.exitSpeed) return false;
    Unit& hu = w.get<Unit>(hero);
    const UnitType& ht = m.rules().types[hu.type];
    const MapGrid& g = m.state(sim).grid;
    const Vec3 pos{at.x / T.rules.metersPerCell, w.get<Transform>(hero).pos.y, at.z / T.rules.metersPerCell};
    if (const auto* ds = drivingDecks(sim); ds && deck >= 0 && deck < int(ds->size()) && !forced && deckDeep((*ds)[size_t(deck)], pos)) return false;   // no way down from a bridge, no door room in a tunnel
    const Vec3 f = forwardOf(yaw), r = rightOf(f);
    Real len = kUnit, wid = kHalf;
    if (w.alive(car)) if (auto* vt = drTypeOf(T, w.get<Unit>(car).type)) { len = vt->length; wid = vt->width; }
    const Real side = wid / 2 + ht.radius + Real::fromRatio(1, 10), ends = len / 2 + ht.radius + Real::fromRatio(1, 10);
    const Vec3 spots[4] = {pos + r * side, pos - r * side, pos - f * ends, pos + f * ends};   // driver's door (left on screen) first
    Vec3 out = pos;
    bool found = false;
    for (const Vec3& s : spots) if (g.passableAt(s, ht.pathLayer)) { out = s; found = true; break; }
    if (!found && !forced) return false;
    hu.flags = uint16_t(hu.flags & ~kUnitInCargo);
    w.get<Transform>(hero).pos = out;
    hu.facing = f;
    vs::unseatDriver(w, c, hero, sim.tick() + T.rules.doorTicks);
    if (forced && T.rules.wreckDamage > Real{}) m.dealDamage(sim, hero, T.rules.wreckDamage, 0, car, 0);
    return true;
}

// ================================================================= per tick

// ================================================================= races (engine/vehicles/VehicleRace.h)

void drivingLoadRace(Simulation& sim, const Json& rules, const Json& map) {
    DrivingData& T = drivingDataOf(sim.world());
    if (T.race) T.race.reset();   // a world without driving shares kNone with other threads: do not write it
    if (!map.has("race")) return;
    if (!T.rules.enabled) throw std::runtime_error("map race: the cars are the vehicles of rules \"driving\"");
    T.race = vs::VehicleRace::read(sim.world(), rules, map, T.rules.metersPerCell, sim.tickRate(), T.rules);   // map cells -> metres
}

bool drivingRacing(Simulation& sim) {
    DrivingData& T = drivingDataOf(sim.world());
 return T.race && vs::VehicleRace::state(sim.world()); }

vl::RaceView drivingRaceView(Simulation& sim, uint8_t player) {
    DrivingData& T = drivingDataOf(sim.world());
    return T.race ? T.race->view(sim.world(), player, sim.tick()) : vl::RaceView{};
}

// former inline accessors of the class (ECS-only E3)
bool drivingIsDriving(Simulation& sim, Entity hero) { return drivingCarOf(sim, hero) != nullptr; }
static const vehicles::VehicleType* drTypeOf(const DrivingData& T, uint16_t unitType) { return T.rules.type(unitType); }

} // namespace nemi::game
