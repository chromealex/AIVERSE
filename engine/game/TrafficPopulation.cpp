// Population (rules traffic.population, Traffic.h): thousands of citizens, each with a home, most with a job and
// a shift. Homes and workplaces are places: map objects of the listed types and the entries of the map's "places".
//
// A citizen nobody is near costs nothing but a look every two seconds: at home, at work, or on his way with a
// departure time and an arrival time (his position is the straight line between the two). When that position comes
// near a hero he becomes a real pedestrian on the nearest sidewalk who walks to the door of his destination and
// goes in; when the hero leaves, he goes on unseen from where he was. So anybody can be followed to his workplace.
// A shop with one keeper is open while the keeper is in (Traffic::present). How they travel (on foot, by bus, in
// their own car) is TrafficCommute.cpp.
// Fixed maths and integers only; the citizens are created from the simulation RNG on the first tick.
#include "Traffic.h"
#include "TrafficInternal.h"
#include "engine/sim/RecurringWork.h"
#include "engine/mechanics/world/SimulationLod.h"
#include "Systems.h"
#include <algorithm>
#include <stdexcept>

namespace nemi::game {
using namespace detail;
namespace tl = lib::mechanics;

namespace {
Vec2 v2(Vec3 p) { return {p.x, p.z}; }
uint32_t ticksOf(Real seconds, uint32_t rate) { return uint32_t(std::max<int64_t>(0, (seconds * int64_t(rate)).toInt())); }
int minutesOf(const Json& v, const std::string& where) {   // hours as a number (8.5 = 08:30)
    if (!v.isNumber()) throw std::runtime_error(where + ": hours of the day (0..24)");
    const Real h = v.fx();
    if (h < Real{} || h > Real::fromInt(24)) throw std::runtime_error(where + ": hours of the day (0..24)");
    return int((h * 60).toInt()) % 1440;
}
} // namespace

void parseTrafficPopulation(const Json& j, TrafficRules& r, const std::vector<std::string>& ids, uint32_t rate) {
    const Json& p = j["population"];
    if (!p.isObject()) return;
    TrafficPopulationRules& pr = r.population;
    const std::string where = "traffic.population";
    auto typeOf = [&](const std::string& id, const std::string& at) {
        for (size_t i = 0; i < ids.size(); ++i) if (ids[i] == id) return uint16_t(i);
        throw std::runtime_error(at + ": unknown type '" + id + "'");
    };
    const int64_t count = p.getInt("count", 0);
    if (count < 0 || count > 200000) throw std::runtime_error(where + ".count: 0..200000");
    pr.count = int(count);
    auto boundedInteger=[&](const char* key,uint32_t maximum){
        if(!p.has(key))return uint32_t(0);
        const auto& value=p[key];
        if(!value.isNumber()||q16(value.fx())%kQ16One||
           value.integer()<0||uint64_t(value.integer())>maximum)
            throw std::runtime_error(where+"."+key+": expected integer in 0.."+std::to_string(maximum));
        return uint32_t(value.integer());
    };
    pr.updatePeriodTicks=boundedInteger("updatePeriodTicks",36000);
    pr.maxUpdatesPerTick=boundedInteger("maxUpdatesPerTick",200000);
    const Real day = p.getFx("dayLength", Real::fromInt(1200));
    if (day < Real::fromInt(24)) throw std::runtime_error(where + ".dayLength: at least 24 seconds");
    pr.dayTicks = std::max<uint32_t>(1440 / 60, ticksOf(day, rate));
    if (p.has("startHour")) pr.startMinute = minutesOf(p["startHour"], where + ".startHour");
    if (p.has("walk")) pr.walk = p.getFx("walk");
    if (pr.walk <= Real{}) throw std::runtime_error(where + ".walk: must be positive");
    pr.live = int(std::clamp<int64_t>(p.getInt("live", pr.live), 0, 2000));
    pr.parents = int(std::clamp<int64_t>(p.getInt("parents", 0), 0, 100));
    pr.carShare = int(p.getInt("car", 0));
    pr.busShare = int(p.getInt("bus", 0));
    if (pr.carShare < 0 || pr.busShare < 0 || pr.carShare + pr.busShare > 100) throw std::runtime_error(where + ": car + bus are percent of the citizens (0..100 together)");
    if (p.has("drive")) pr.drive = p.getFx("drive");
    if (p.has("ride")) pr.ride = p.getFx("ride");
    if (pr.drive <= Real{} || pr.ride <= Real{}) throw std::runtime_error(where + ": drive and ride must be positive");
    pr.parked = int(std::clamp<int64_t>(p.getInt("parked", pr.parked), 0, 500));
    if (p.has("stopRange")) pr.stopRange = fxClamp(p.getFx("stopRange"), Real{}, Real::fromInt(1000));
    {
        const Json& ct = p["carTypes"];
        if (ct.isArray()) for (const Json& e : ct.items()) pr.carTypes.push_back({typeOf(e.str(), where + ".carTypes"), 1});
        else if (ct.isObject()) for (const auto& [tid, wgt] : ct.members()) pr.carTypes.push_back({typeOf(tid, where + ".carTypes"), int(std::clamp<int64_t>(wgt.integer(1), 1, 1000000))});
        if (pr.carTypes.empty()) pr.carTypes = r.cars;
        if (pr.carShare > 0 && pr.carTypes.empty()) throw std::runtime_error(where + ".car: needs carTypes (or cars.types): what they drive");
        if (pr.busShare > 0 && r.buses.empty()) throw std::runtime_error(where + ".bus: needs traffic.buses");
    }
    if (const Json& kinds = p["kinds"]; kinds.isObject())
        for (const auto& [id, v] : kinds.members()) {
            TrafficPlaceKind k;
            k.id = id;
            k.lives = int(std::clamp<int64_t>(v.getInt("lives", 0), 0, 100000));
            k.jobs = int(std::clamp<int64_t>(v.getInt("jobs", 0), 0, 100000));
            k.children = int(std::clamp<int64_t>(v.getInt("children", 0), 0, 100000));
            k.liveWithin = int(std::clamp<int64_t>(v.getInt("liveWithin", 0), 0, 100000));
            if (const Json& sh = v["shifts"]; sh.isArray())
                for (size_t i = 0; i < sh.size(); ++i) {
                    const std::string at = where + ".kinds." + id + ".shifts[" + std::to_string(i) + "]";
                    if (!sh[i].isArray() || sh[i].size() != 2) throw std::runtime_error(at + ": [from, to] hours");
                    k.shifts.push_back({minutesOf(sh[i][0], at), minutesOf(sh[i][1], at)});
                }
            if (k.jobs > 0 && k.shifts.empty()) k.shifts.push_back({9 * 60, 18 * 60});
            if (k.shifts.size() > 8) throw std::runtime_error(where + ".kinds." + id + ".shifts: at most 8");
            pr.kinds.push_back(std::move(k));
        }
    if (const Json& objs = p["objects"]; objs.isObject())
        for (const auto& [type, kind] : objs.members()) {
            const std::string kid = kind.str();
            size_t ki = pr.kinds.size();
            for (size_t i = 0; i < pr.kinds.size(); ++i) if (pr.kinds[i].id == kid) ki = i;
            if (ki == pr.kinds.size()) throw std::runtime_error(where + ".objects." + type + ": unknown kind '" + kid + "'");
            pr.objects.push_back({typeOf(type, where + ".objects"), uint16_t(ki)});
        }
    std::sort(pr.objects.begin(), pr.objects.end());
    const Json& types = p["types"];
    if (types.isArray()) for (const Json& e : types.items()) pr.types.push_back({typeOf(e.str(), where + ".types"), 1});
    else if (types.isObject()) for (const auto& [tid, wgt] : types.members()) pr.types.push_back({typeOf(tid, where + ".types"), int(std::clamp<int64_t>(wgt.integer(1), 1, 1000000))});
    if (pr.types.empty()) pr.types = r.people;
    if (pr.count > 0 && pr.types.empty()) throw std::runtime_error(where + ".types: the citizens' unit types (or pedestrians.types)");
    if (pr.count > 0 && r.walkTiles.empty()) throw std::runtime_error(where + ": needs pedestrians.walk (the sidewalk tiles they walk on)");
}

// Places: map objects of the listed types (entity order) and then the map's "places": [{"kind", "pos": [x, z]}].
// A place needs a sidewalk cell within 6 cells: that is its door.
void trSetupPopulation(Simulation& sim, const Json& map) {
    TrafficData& T = trafficDataOf(sim.world());
    T.places.clear();
    const TrafficPopulationRules& pr = T.rules.population;
    if (pr.count <= 0) return;
    auto door = [&](Vec2 p) { return trSidewalkNear(T, p, 6, true); };
    struct Found { Entity e; uint16_t kind; Vec2 p; };
    std::vector<Found> found;
    if (!pr.objects.empty())
        sim.world().each<Unit, Transform>([&](Entity e, Unit& u, Transform& t) {
            auto it = std::lower_bound(pr.objects.begin(), pr.objects.end(), std::pair<uint16_t, uint16_t>{u.type, 0});
            if (it != pr.objects.end() && it->first == u.type) found.push_back({e, it->second, v2(t.pos)});
        });
    std::sort(found.begin(), found.end(), [](const Found& a, const Found& b) { return a.e.index < b.e.index; });
    if (const Json& list = map["places"]; list.isArray())
        for (size_t i = 0; i < list.size(); ++i) {
            const Json& v = list[i];
            const std::string kid = v.getStr("kind");
            size_t ki = pr.kinds.size();
            for (size_t k = 0; k < pr.kinds.size(); ++k) if (pr.kinds[k].id == kid) ki = k;
            if (ki == pr.kinds.size()) throw std::runtime_error("map places[" + std::to_string(i) + "]: unknown kind '" + kid + "' (traffic.population.kinds)");
            const Json& pos = v["pos"];
            if (pos.size() < 2) throw std::runtime_error("map places[" + std::to_string(i) + "].pos: [x, z]");
            found.push_back({kNullEntity, uint16_t(ki), Vec2{pos[0].fx(), pos[1].fx()}});
        }
    for (auto& f : found) {
        const int cell = door(f.p);
        if (cell >= 0 && T.places.size() < 1000000) { TrafficPlace pl; pl.kind = f.kind; pl.pos = f.p; pl.cell = cell; pl.object = f.e; T.places.push_back(pl); }
    }
    trSetupCommute(T);
    T.gangTargets.clear();
    for (size_t i = 0; i < T.places.size(); ++i)
        for (auto& t : T.rules.gangs.targets) if (t.first == T.places[i].kind && T.places[i].piece >= 0) T.gangTargets.push_back({int32_t(i), t.second});
}

int trafficMinuteOfDay(Simulation& sim) {
    TrafficData& T = trafficDataOf(sim.world());
    const TrafficPopulationRules& pr = T.rules.population;
    return int((int64_t(pr.startMinute) + int64_t(sim.tick()) * 1440 / pr.dayTicks) % 1440);
}

const TrafficCitizen* trafficCitizenOf(Simulation& sim, Entity e) {
    auto* st = trafficStore(sim);
    if (!st) return nullptr;
    int32_t id = -1;
    const World& w = sim.world();
    if (const TrafficPerson* p = w.tryGetConst<TrafficPerson>(e)) id = p->citizen;
    else if (const TrafficCar* c = w.tryGetConst<TrafficCar>(e)) id = c->citizen;
    return id >= 0 && size_t(id) < st->citizens.size() ? &st->citizens[size_t(id)] : nullptr;
}

int trafficPresent(Simulation& sim, int place) {
    auto* st = trafficStore(sim);
    int n = 0;
    if (st) for (auto& c : st->citizens) n += c.work == place && c.state == kCitizenWork;
    return n;
}

} // namespace nemi::game
