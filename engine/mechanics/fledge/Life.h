#pragma once
// Bodies of survivors, populations, plants that grow again, animals, pipes and rooms, herds: rows of numbers for life_body.fdg, ecology.fdg,
// animals.fdg, pipes.fdg and herds.fdg, which say what stands where.
#include "engine/core/Fixed.h"
#include "engine/fledge/Perks.h"
#include <array>
#include <cstdint>
#include <span>
#include <string>

namespace nemi::fledge {

using LifeRow = PerkRow;
using LifeWords = std::span<const int64_t>;
using LifeRoom = PerkRoom;

struct LifeWeather {
    int64_t ambient, chill, wet, sun, wind, growth, activity;
};
std::string lifeFault(LifeWords laws);
bool soundLifeWeather(LifeWords laws);
LifeWeather lifeWeather(LifeWords laws, int64_t warm, int64_t wind, int64_t rain, int64_t sun);
bool soundLife(LifeWords bodies);
int64_t lifeFelt(int64_t wetChill, int64_t ambient, int64_t chill, int64_t wetness, std::span<const int64_t, 12> care);
int64_t lifeMood(uint32_t state);
bool stepLife(LifeWords laws, LifeRow& bodies, LifeWords cares, std::span<const int64_t, 4> weather, LifeRow& felts, LifeRow& events);

struct EcologyRows {
    int64_t period, noise;
    LifeRow &kinds, &diets, &places, &rooms, &near;
    EcologyRows(LifeRoom& room, int64_t p, int64_t n) : period(p), noise(n), kinds(room.row()), diets(room.row()), places(room.row()), rooms(room.row()), near(room.row()) {}
};
std::string ecologyFault(const EcologyRows& laws);
bool soundEcology(LifeWords groups);
bool stepEcologyRows(const EcologyRows& laws, LifeRow& groups, int64_t tick, LifeWords harvests, LifeWords factors, int64_t growth, std::span<int64_t, 2> dice, LifeRow& events, LifeRow& changes);
bool soundBushes(LifeWords bushes);
bool growBushes(LifeRow& bushes, int64_t tick, LifeWords harvests, LifeWords factors, int64_t growth, LifeRow& events);

template <class S> struct AnimalRows {
    int64_t hour;
    std::array<S, 4> bounds;
    LifeRow &kinds, &ids;
    std::vector<S>& reach;
};
template <class S> struct AnimalSight {
    LifeRow &seen, &facts, &green;
    std::vector<S>&at, &factAt;
};
bool soundAnimals(LifeWords all);
template <class S> std::string animalFault(const AnimalRows<S>& laws);
template <class S> bool stepAnimals(const AnimalRows<S>& laws, LifeRow& all, std::vector<S>& spots, std::span<const int32_t> moved, int64_t tick, const AnimalSight<S>& sight, int64_t activity, std::span<int64_t, 2> dice, std::span<int32_t> dead, LifeRow& events);

bool soundPipes(int64_t sweeps, LifeWords nodes, LifeWords pipes);
bool flowPipes(int64_t sweeps, LifeRow& nodes, LifeRow& pipes, LifeRow& told);
bool soundRooms(LifeWords rooms, LifeWords walls, LifeWords devices);
bool warmRooms(LifeRow& rooms, LifeWords walls, LifeRow& devices, int64_t outside, int64_t& gone);

struct HerdPace {
    int64_t fright, rest, born, died, day, most;
};
uint32_t herdChance(uint64_t seed, uint32_t tick, int64_t herd, uint32_t salt);
template <class S> std::array<S, 2> herdWay(S wide, uint64_t seed, uint32_t tick, int64_t herd);
// `left` has a place for each herd and one for the number of steers.
template <class S> bool stepHerdRows(std::span<const S, 5> reach, const HerdPace& pace, LifeRow& herds, LifeRow& members, std::vector<S>& places, LifeWords who, std::span<const S> at, uint64_t seed, uint32_t tick, LifeRow& steers, std::vector<S>& ways, std::span<int32_t> left, LifeRow& events);
void tameAnimals(LifeWords tastes, LifeRow& bonds, LifeWords wishes, uint32_t tick, bool dayEnds, LifeRow& events);

// Lists of numbers of the simulation that keep their memory for the next call of the thread, like PerkRoom.
template <class S> class LifePlaces {
public:
    LifePlaces() : before(used) {}
    LifePlaces(const LifePlaces&) = delete;
    LifePlaces& operator=(const LifePlaces&) = delete;
    ~LifePlaces() { used = before; }
    std::vector<S>& row() {
        if (used == rows.size()) rows.emplace_back();
        auto& out = rows[used++];
        out.clear();
        return out;
    }

private:
    inline static thread_local std::deque<std::vector<S>> rows;
    inline static thread_local size_t used = 0;
    size_t before;
};

} // namespace nemi::fledge
