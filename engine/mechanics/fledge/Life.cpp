// The C++ side of life_body.fdg, ecology.fdg, animals.fdg, pipes.fdg and herds.fdg.
#include "engine/mechanics/fledge/Life.h"
#include "engine/fledge/Call.h"
#include <bit>

namespace nemi::fledge {
namespace {

using namespace detail;

template <class T> Items list(const std::vector<T>& row) { return items(std::span<const T>(row)); }
Items list(LifeWords row) { return items(row); }
void keep(LifeRow& out, const fl_arr_long& rows) { out.assign(rows.ptr, rows.ptr + rows.len); }

#define LAWS(l) l.period, l.noise, list(l.kinds), list(l.diets), list(l.places), list(l.rooms), list(l.near)

} // namespace

std::string lifeFault(LifeWords laws) {
    const SmallMemory memory;
    return text(nemi_fdg_life_fault(list(laws)));
}
bool soundLifeWeather(LifeWords laws) { return nemi_fdg_life_weather_sound(list(laws)); }
LifeWeather lifeWeather(LifeWords laws, int64_t warm, int64_t wind, int64_t rain, int64_t sun) {
    const auto w = nemi_fdg_life_weather(list(laws), warm, wind, rain, sun);
    return {w.ambient, w.chill, w.wet, w.sun, w.wind, w.growth, w.activity};
}
bool soundLife(LifeWords bodies) { return nemi_fdg_life_sound(list(bodies)); }
int64_t lifeFelt(int64_t wetChill, int64_t ambient, int64_t chill, int64_t wetness, std::span<const int64_t, 12> care) { return nemi_fdg_life_felt(wetChill, ambient, chill, wetness, items(care)); }
int64_t lifeMood(uint32_t state) { return nemi_fdg_life_mood(std::bit_cast<int32_t>(state)); }
bool stepLife(LifeWords laws, LifeRow& bodies, LifeWords cares, std::span<const int64_t, 4> weather, LifeRow& felts, LifeRow& events) {
    const SmallMemory memory;
    std::array<int32_t, 1> ok{};
    keep(events, nemi_fdg_life_step(list(laws), list(bodies), list(cares), weather[0], weather[1], weather[2], weather[3], list(felts), items(std::span(ok))));
    return ok[0] != 0;
}

std::string ecologyFault(const EcologyRows& l) {
    const SmallMemory memory;
    return text(nemi_fdg_ecology_fault(LAWS(l)));
}
bool soundEcology(LifeWords groups) { return nemi_fdg_ecology_sound(list(groups)); }
bool stepEcologyRows(const EcologyRows& l, LifeRow& groups, int64_t tick, LifeWords harvests, LifeWords factors, int64_t growth, std::span<int64_t, 2> dice, LifeRow& events, LifeRow& changes) {
    const SmallMemory memory;
    std::array<int32_t, 1> ok{};
    const auto rows = nemi_fdg_ecology_step(LAWS(l), list(groups), tick, list(harvests), list(factors), growth, items(dice), items(std::span(ok)));
    if (ok[0] == 0 || rows.len < 3) return false;
    const int64_t *a = rows.ptr + 3, *b = a + rows.ptr[0], *c = b + rows.ptr[1];
    groups.assign(a, b);
    events.assign(b, c);
    changes.assign(c, c + rows.ptr[2]);
    return true;
}
bool soundBushes(LifeWords bushes) { return nemi_fdg_ecology_bushes_sound(list(bushes)); }
bool growBushes(LifeRow& bushes, int64_t tick, LifeWords harvests, LifeWords factors, int64_t growth, LifeRow& events) {
    const SmallMemory memory;
    std::array<int32_t, 1> ok{};
    keep(events, nemi_fdg_ecology_grow(list(bushes), tick, list(harvests), list(factors), growth, items(std::span(ok))));
    return ok[0] != 0;
}

bool soundAnimals(LifeWords all) { return nemi_fdg_animals_sound(list(all)); }
template <class S> std::string animalFault(const AnimalRows<S>& l) {
    const SmallMemory memory;
    return text(pick<S>(nemi_fdg_animals_fault, nemi_fdg_animals_fault_float)(l.hour, items(std::span(l.bounds)), list(l.kinds), list(l.ids), list(l.reach)));
}
template <class S> bool stepAnimals(const AnimalRows<S>& l, LifeRow& all, std::vector<S>& spots, std::span<const int32_t> moved, int64_t tick, const AnimalSight<S>& s, int64_t activity, std::span<int64_t, 2> dice, std::span<int32_t> dead, LifeRow& events) {
    const SmallMemory memory;
    std::array<int32_t, 1> ok{};
    keep(events, pick<S>(nemi_fdg_animals_step, nemi_fdg_animals_step_float)(l.hour, items(std::span(l.bounds)), list(l.kinds), list(l.ids), list(l.reach), list(all), list(spots), items(moved), tick, list(s.seen), list(s.at), list(s.facts),
                                                                             list(s.factAt), list(s.green), activity, items(dice), items(dead), items(std::span(ok))));
    return ok[0] != 0;
}

bool soundPipes(int64_t sweeps, LifeWords nodes, LifeWords pipes) { return nemi_fdg_pipes_sound(sweeps, list(nodes), list(pipes)); }
bool flowPipes(int64_t sweeps, LifeRow& nodes, LifeRow& pipes, LifeRow& told) {
    const SmallMemory memory;
    std::array<int32_t, 1> ok{};
    keep(told, nemi_fdg_pipes_flow(sweeps, list(nodes), list(pipes), items(std::span(ok))));
    return ok[0] != 0;
}
bool soundRooms(LifeWords rooms, LifeWords walls, LifeWords devices) { return nemi_fdg_rooms_sound(list(rooms), list(walls), list(devices)); }
bool warmRooms(LifeRow& rooms, LifeWords walls, LifeRow& devices, int64_t outside, int64_t& gone) {
    const SmallMemory memory;
    std::array<int32_t, 1> ok{};
    gone = nemi_fdg_rooms_warm(list(rooms), list(walls), list(devices), outside, items(std::span(ok)));
    return ok[0] != 0;
}

uint32_t herdChance(uint64_t seed, uint32_t tick, int64_t herd, uint32_t salt) { return uint32_t(nemi_fdg_herds_chance(std::bit_cast<int64_t>(seed), tick, herd, salt)); }
template <class S> std::array<S, 2> herdWay(S wide, uint64_t seed, uint32_t tick, int64_t herd) {
    std::array<S, 2> out{wide, S{}};
    pick<S>(nemi_fdg_herds_goal, nemi_fdg_herds_goal_float)(items(std::span(out)), std::bit_cast<int64_t>(seed), tick, herd);
    return out;
}
template <class S> bool stepHerdRows(std::span<const S, 5> reach, const HerdPace& p, LifeRow& herds, LifeRow& members, std::vector<S>& places, LifeWords who, std::span<const S> at, uint64_t seed, uint32_t tick, LifeRow& steers, std::vector<S>& ways, std::span<int32_t> left, LifeRow& events) {
    const SmallMemory memory;
    std::array<int32_t, 1> ok{};
    HerdTimes pace;
    pace.fright = p.fright;
    pace.rest = p.rest;
    pace.born = p.born;
    pace.died = p.died;
    pace.day = p.day;
    pace.most = p.most;
    keep(events, pick<S>(nemi_fdg_herds_step, nemi_fdg_herds_step_float)(items(reach), pace, list(herds), list(members), list(places), list(who), items(at), std::bit_cast<int64_t>(seed), tick, list(steers), list(ways), items(left), items(std::span(ok))));
    return ok[0] != 0;
}
void tameAnimals(LifeWords tastes, LifeRow& bonds, LifeWords wishes, uint32_t tick, bool dayEnds, LifeRow& events) {
    const SmallMemory memory;
    std::array<int32_t, 1> count{};
    const auto rows = nemi_fdg_herds_tame(list(tastes), list(bonds), list(wishes), tick, dayEnds, items(std::span(count)));
    if (rows.len < count[0]) return;
    bonds.assign(rows.ptr, rows.ptr + count[0]);
    events.assign(rows.ptr + count[0], rows.ptr + rows.len);
}

#define FOR(S)                                                                                                                                                                                                                                                        \
    template std::string animalFault<S>(const AnimalRows<S>&);                                                                                                                                                                                                        \
    template bool stepAnimals<S>(const AnimalRows<S>&, LifeRow&, std::vector<S>&, std::span<const int32_t>, int64_t, const AnimalSight<S>&, int64_t, std::span<int64_t, 2>, std::span<int32_t>, LifeRow&);                                                            \
    template std::array<S, 2> herdWay<S>(S, uint64_t, uint32_t, int64_t);                                                                                                                                                                                             \
    template bool stepHerdRows<S>(std::span<const S, 5>, const HerdPace&, LifeRow&, LifeRow&, std::vector<S>&, LifeWords, std::span<const S>, uint64_t, uint32_t, LifeRow&, std::vector<S>&, std::span<int32_t>, LifeRow&);
FOR(Fixed)
FOR(FloatReal)

} // namespace nemi::fledge
