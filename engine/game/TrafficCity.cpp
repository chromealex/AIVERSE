// The living city (rules traffic.services / traffic.incidents, Traffic.h): incidents and the services that answer
// them. A person run over leaves a body and an ambulance comes for it; a crime somebody saw brings the police, who
// get out and fight; an exploded car burns until the fire engine puts it out, then the tow truck takes the wreck to
// the lot; a car left on a driving lane is towed too. Fires hurt what stands next to them, so one thing leads to
// another. Service vehicles are traffic cars with a destination (exitToward: the shortest way over the junction
// graph) that drive out of the nearest station object, or come from out of sight when none is near.
// Fixed maths only, entity-index order, randomness from sim.rng().
#include "Traffic.h"
#include "TrafficInternal.h"
#include "Systems.h"
#include "ServiceCustody.h"
#include "../core/FixedMath.h"
#include <algorithm>
#include <stdexcept>

namespace nemi::game {
using namespace detail;
namespace tl = lib::mechanics;

namespace {
Vec2 v2(Vec3 p) { return {p.x, p.z}; }
uint32_t ticksOf(Real seconds, uint32_t rate) { return uint32_t(std::max<int64_t>(0, (seconds * int64_t(rate)).toInt())); }
bool living(World& w, Entity e) { return e.valid() && w.alive(e) && w.get<Unit>(e).hp > Real{}; }
const char* kKindNames[kIncidentKinds] = {"injured", "crime", "fire", "wreck"};
} // namespace

// ================================================================= data

void parseTrafficCity(const Json& j, TrafficRules& r, const std::vector<std::string>& ids, uint32_t rate) {
    auto typeOf = [&](const std::string& id, const std::string& where) {
        for (size_t i = 0; i < ids.size(); ++i) if (ids[i] == id) return uint16_t(i);
        throw std::runtime_error(where + ": unknown type '" + id + "'");
    };
    auto typeList = [&](const Json& v, const std::string& where) {
        std::vector<uint16_t> out;
        if (v.isString()) out.push_back(typeOf(v.str(), where));
        else if (v.isArray()) for (const Json& e : v.items()) out.push_back(typeOf(e.str(), where));
        else if (!v.isNull()) throw std::runtime_error(where + ": a type id or a list of type ids");
        std::sort(out.begin(), out.end());
        return out;
    };
    auto seconds = [&](const Json& o, const char* key, uint32_t def, const std::string& where) {
        if (!o.isObject() || !o.has(key)) return def;
        const Real v = o.getFx(key);
        if (v < Real{}) throw std::runtime_error(where + "." + key + ": must not be negative");
        return ticksOf(v, rate);
    };
    if (const Json& sv = j["services"]; sv.isObject())
        for (const auto& [id, v] : sv.members()) {
            const std::string where = "traffic.services." + id;
            TrafficService s;
            s.id = id;
            const std::string answers = v.getStr("answers");
            int kind = -1;
            for (int k = 0; k < kIncidentKinds; ++k) if (answers == kKindNames[k]) kind = k;
            if (kind < 0) throw std::runtime_error(where + ".answers: 'injured', 'crime', 'fire' or 'wreck' (got '" + answers + "')");
            s.answers = uint8_t(kind);
            const Json& types = v["types"];
            if (types.isArray()) for (const Json& e : types.items()) s.types.push_back({typeOf(e.str(), where + ".types"), 1});
            else if (types.isObject()) for (const auto& [tid, wgt] : types.members()) s.types.push_back({typeOf(tid, where + ".types"), int(std::clamp<int64_t>(wgt.integer(1), 1, 1000000))});
            if (s.types.empty()) throw std::runtime_error(where + ".types: the vehicle types of the service");
            s.stations = typeList(v["stations"], where + ".stations");
            if (v.has("range")) s.range = v.getFx("range");
            if (v.has("crew")) s.crew = typeOf(v.getStr("crew"), where + ".crew");
            s.crewCount = int(std::clamp<int64_t>(v.getInt("crewCount", s.crewCount), 1, 8));
            s.custody = v.getBool("custody", false);
            s.carry = v.getBool("carry", false);
            s.officers = typeList(v["officers"], where + ".officers");
            s.wards = typeList(v["wards"], where + ".wards");
            s.workTicks = std::max<uint32_t>(1, seconds(v, "work", ticksOf(Real::fromInt(5), rate), where));
            s.maxWorkTicks = std::max(s.workTicks, seconds(v, "maxWork", ticksOf(Real::fromInt(60), rate), where));
            s.max = int(std::clamp<int64_t>(v.getInt("max", 1), 1, 32));
            if (const Json& sp = v["speed"]; sp.isArray() && sp.size() == 2) { s.speedMin = sp[0].fx(); s.speedMax = sp[1].fx(); }
            else if (sp.isNumber()) s.speedMin = s.speedMax = sp.fx();
            else if (!sp.isNull()) throw std::runtime_error(where + ".speed: a number or [min, max]");
            if (s.speedMin <= Real{} || s.speedMax < s.speedMin) throw std::runtime_error(where + ".speed: 0 < min <= max");
            s.siren = v.getBool("siren", kind != kIncidentWreck);
            s.owner = uint8_t(std::clamp<int64_t>(v.getInt("owner", 0), 0, 255));
            if (r.services.size() >= 100) throw std::runtime_error("traffic.services: at most 100");
            r.services.push_back(std::move(s));
        }
    const Json& in = j["incidents"];
    if (!in.isObject()) return;
    TrafficIncidentRules& ir = r.incidents;
    const std::string where = "traffic.incidents";
    if (in.has("body")) ir.body = typeOf(in.getStr("body"), where + ".body");
    if (in.has("wreck")) ir.wreck = typeOf(in.getStr("wreck"), where + ".wreck");
    if (in.has("fire")) ir.fire = typeOf(in.getStr("fire"), where + ".fire");
    ir.bodyTicks = seconds(in, "bodyTime", ticksOf(Real::fromInt(90), rate), where);
    ir.wreckTicks = seconds(in, "wreckTime", ticksOf(Real::fromInt(300), rate), where);
    ir.burnTicks = seconds(in, "burn", ticksOf(Real::fromInt(45), rate), where);
    ir.crimeTicks = seconds(in, "crimeTime", ticksOf(Real::fromInt(60), rate), where);
    ir.timeoutTicks = std::max<uint32_t>(rate, seconds(in, "timeout", ticksOf(Real::fromInt(150), rate), where));
    ir.abandonTicks = seconds(in, "abandon", 0, where);
    ir.treatTicks = seconds(in, "treat", ticksOf(Real::fromInt(60), rate), where);
    if (in.has("fireDamage")) ir.fireDamage = in.getFx("fireDamage");
    if (in.has("fireRadius")) ir.fireRadius = in.getFx("fireRadius");
    if (in.has("witness")) ir.witness = in.getFx("witness");
    if (in.has("lethal")) ir.lethal = in.getFx("lethal");
    if (ir.fireDamage < Real{} || ir.fireRadius < Real{} || ir.witness < Real{}) throw std::runtime_error(where + ": fireDamage, fireRadius and witness must not be negative");
    ir.lots = typeList(in["lots"], where + ".lots");
    if (const Json& b = in["bodies"]; b.isObject()) {
        for (const auto& [tid, body] : b.members()) ir.bodies.push_back({typeOf(tid, where + ".bodies"), typeOf(body.str(), where + ".bodies." + tid)});
        std::sort(ir.bodies.begin(), ir.bodies.end());
    }
    if (in.has("patient")) ir.patient = typeOf(in.getStr("patient"), where + ".patient");
    for (const Json& e : in["unarmed"].items()) ir.unarmed.push_back(e.str());
}

void trSetupCity(Simulation& sim) {
    TrafficData& T = trafficDataOf(sim.world());
    T.stations.assign(T.rules.services.size(), {});
    T.lots.clear();
    bool any = !T.rules.incidents.lots.empty();
    for (auto& s : T.rules.services) any = any || !s.stations.empty();
    if (!any) return;
    World& w = sim.world();
    struct Found { uint32_t index; uint16_t type; Vec2 p; };
    std::vector<Found> found;
    w.each<Unit, Transform>([&](Entity e, Unit& u, Transform& t) { found.push_back({e.index, u.type, v2(t.pos)}); });
    std::sort(found.begin(), found.end(), [](const Found& a, const Found& b) { return a.index < b.index; });
    for (auto& f : found) {
        if (std::binary_search(T.rules.incidents.lots.begin(), T.rules.incidents.lots.end(), f.type)) T.lots.push_back(f.p);
        for (size_t si = 0; si < T.rules.services.size(); ++si) {
            if (!std::binary_search(T.rules.services[si].stations.begin(), T.rules.services[si].stations.end(), f.type)) continue;
            TrafficStation s;
            const auto d = fledge::roadDoor(T, f.p, 8);   // pulls out on the station's side of the road
            if (d.road < 0) continue;
            s.piece = d.road; s.along = d.along; s.dir = int8_t(d.way);
            s.pos = f.p;
            T.stations[si].push_back(s);
        }
    }
}

// ================================================================= incidents

uint32_t trafficReport(Simulation& sim, uint8_t kind, Vec2 pos, Entity subject, Entity offender, bool witnessed) {
    TrafficData& T = trafficDataOf(sim.world());
    auto* st = trafficStore(sim);
    if (!st || kind >= kIncidentKinds) return 0;
    World& w = sim.world();
    if (kind == kIncidentCrime && !witnessed) {   // nobody saw it: nobody calls the police
        bool seen = false;
        const Real r2 = T.rules.incidents.witness * T.rules.incidents.witness;
        for (TrafficPerson& p : byIndex<TrafficPerson>(w)) if (living(w, p.e) && (v2(w.get<Transform>(p.e).pos) - pos).lengthSq() <= r2) { seen = true; break; }
        if (!seen) return 0;
    }
    // the same thing again at the same place: one incident
    const Real merge = kind == kIncidentCrime ? Real::fromInt(10) : Real::fromInt(2);
    for (auto& i : st->incidents)
        if (i.kind == kind && (i.pos - pos).lengthSq() <= merge * merge && (kind == kIncidentCrime || i.subject == subject || !subject.valid())) {
            if (kind == kIncidentCrime && i.state < 2) { i.pos = pos; if (offender.valid()) i.offender = offender; }
            return i.id;
        }
    if (st->incidents.size() >= 256) return 0;
    TrafficIncident inc;
    inc.id = st->nextIncident++;
    inc.kind = kind; inc.pos = pos; inc.subject = subject; inc.offender = offender; inc.born = sim.tick();
    st->incidents.push_back(inc);
    return inc.id;
}

// ================================================================= the vehicles on call

} // namespace nemi::game
