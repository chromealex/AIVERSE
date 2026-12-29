// Gangs (rules traffic.gangs, Traffic.h): crime that starts by itself. A citizen without work is the ringleader:
// now and then he gets a few others without work together, they take a car, drive to a shop / bank (a place kind
// with loot), go in, come out with the money and drive off to his home. Going in is a crime report: the police
// come; a patrol that arrives while they are inside fights them, one that arrives later chases their car (the call
// follows it). A patrol that gets to the car arrests them (jail, the loot is lost); if none does they are home with
// the money. Nobody near (no hero around the home and the target): the same story as dice and a timer.
// Fixed maths only, entity-index order, randomness from sim.rng().
#include "Traffic.h"
#include "TrafficInternal.h"
#include "Systems.h"
#include <algorithm>
#include <stdexcept>

namespace nemi::game {
using namespace detail;
namespace tl = lib::mechanics;

namespace {
uint32_t ticksOf(Real seconds, uint32_t rate) { return uint32_t(std::max<int64_t>(0, (seconds * int64_t(rate)).toInt())); }
} // namespace

void parseTrafficGangs(const Json& j, TrafficRules& r, const std::vector<std::string>& ids, uint32_t rate) {
    const Json& g = j["gangs"];
    if (!g.isObject()) return;
    TrafficGangRules& gr = r.gangs;
    const std::string where = "traffic.gangs";
    auto seconds = [&](const char* key, Real def) {
        const Real v = g.getFx(key, def);
        if (v < Real{}) throw std::runtime_error(where + "." + key + ": seconds, not negative");
        return ticksOf(v, rate);
    };
    if (const Json& ev = g["every"]; ev.isArray() && ev.size() == 2) { gr.everyMin = ticksOf(ev[0].fx(), rate); gr.everyMax = ticksOf(ev[1].fx(), rate); }
    else if (ev.isNumber()) gr.everyMin = gr.everyMax = ticksOf(ev.fx(), rate);
    else { gr.everyMin = rate * 120; gr.everyMax = rate * 300; }
    if (gr.everyMax < gr.everyMin || gr.everyMin == 0) throw std::runtime_error(where + ".every: [from, to] seconds, positive");
    if (const Json& sz = g["size"]; sz.isArray() && sz.size() == 2) { gr.sizeMin = int(sz[0].integer(2)); gr.sizeMax = int(sz[1].integer(4)); }
    if (gr.sizeMin < 1 || gr.sizeMax < gr.sizeMin || gr.sizeMax > 8) throw std::runtime_error(where + ".size: [from, to] people, 1..8");
    gr.robTicks = seconds("rob", Real::fromInt(8));
    gr.jailTicks = seconds("jail", Real::fromInt(240));
    gr.catchChance = int(std::clamp<int64_t>(g.getInt("caughtUnseen", 40), 0, 100));
    gr.owner = uint8_t(std::clamp<int64_t>(g.getInt("owner", r.peopleOwner), 0, 255));
    if (g.has("crew")) {
        const std::string id = g.getStr("crew");
        gr.crew = UINT16_MAX;
        for (size_t i = 0; i < ids.size(); ++i) if (ids[i] == id) gr.crew = uint16_t(i);
        if (gr.crew == UINT16_MAX) throw std::runtime_error(where + ".crew: unknown type '" + id + "'");
    }
    if (const Json& t = g["targets"]; t.isObject())
        for (const auto& [kind, loot] : t.members()) {
            size_t ki = r.population.kinds.size();
            for (size_t i = 0; i < r.population.kinds.size(); ++i) if (r.population.kinds[i].id == kind) ki = i;
            if (ki == r.population.kinds.size()) throw std::runtime_error(where + ".targets: unknown place kind '" + kind + "' (traffic.population.kinds)");
            gr.targets.push_back({uint16_t(ki), int32_t(std::clamp<int64_t>(loot.integer(0), 0, 100000000))});
        }
    std::sort(gr.targets.begin(), gr.targets.end());
    gr.on = !gr.targets.empty() && g.getBool("enabled", true);
}

} // namespace nemi::game
