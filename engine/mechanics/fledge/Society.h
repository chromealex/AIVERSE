#pragma once
// What people of a settlement are to each other, the politics of a city, buses by a timetable, quests, and matches of heroes: rows of numbers for
// relations.fdg, city_politics.fdg, transit.fdg, quests.fdg and hero_match.fdg, which say what stands where.
#include "engine/mechanics/fledge/Life.h"
#include <cstddef>

namespace nemi::fledge {

// A row that has several rows one after the other: `part(size)` gives the next.
// What a call gives, read where it lies; it stays until this goes.
class SocietyRow {
public:
    SocietyRow();
    ~SocietyRow();
    SocietyRow(const SocietyRow&) = delete;
    SocietyRow& operator=(const SocietyRow&) = delete;
    LifeWords part(size_t size) {
        at += size;
        return all.subspan(at - size, size);
    }
    LifeWords rest() { return part(all.size() - at); }
    void take(LifeWords rows) { all = rows; }

private:
    std::byte memory[1]; // a SmallMemory, which this header does not name to stay small
    LifeWords all;
    size_t at = 0;
};

struct RelationRows {
    LifeRow &people, &relations, &memories, &owners;
    explicit RelationRows(LifeRoom& room) : people(room.row()), relations(room.row()), memories(room.row()), owners(room.row()) {}
};
bool soundMemoryKinds(LifeWords kinds);
int64_t opinionOf(std::span<const int64_t, 11> laws, uint32_t bits, LifeWords felt, int64_t about);
int64_t moodFrom(std::span<const int64_t, 11> laws, LifeWords bits, LifeWords felt);
// `sizes`: people, relations, memories, owners, events in `out`.
bool stepRelations(std::span<const int64_t, 11> laws, LifeWords kinds, const RelationRows& now, int64_t tick, LifeWords orders, SocietyRow& out, std::span<int32_t, 6> sizes);

template <class S> struct CityBook {
    LifeRow& services;
    std::vector<S>& reach;
    LifeRow &edicts, &shifts, &factions, &cares;
    CityBook(LifeRoom& room, LifePlaces<S>& places) : services(room.row()), reach(places.row()), edicts(room.row()), shifts(room.row()), factions(room.row()), cares(room.row()) {}
};
// Rows with room for what may come; `many` says how many there are: lots, active edicts, services covered, factions with approval.
template <class S> struct CityRows {
    std::array<int64_t, 14> purse{};
    LifeRow& lots;
    std::vector<S>& places;
    LifeRow &active, &cover, &approval;
    std::array<int32_t, 4> many{};
    CityRows(LifeRoom& room, LifePlaces<S>& numbers) : lots(room.row()), places(numbers.row()), active(room.row()), cover(room.row()), approval(room.row()) {}
};
bool soundCitySettings(std::span<const int64_t, 9> laws);
template <class S> bool soundCityBook(const CityBook<S>& book);
template <class S> bool stepCityRows(std::span<const int64_t, 9> laws, const CityBook<S>& book, CityRows<S>& city, int64_t tick, LifeWords orders, std::span<const S> places, std::span<int64_t, 4> told, LifeRow& events);

struct TransitRows {
    LifeRow &lines, &stops, &travel, &known;
    int64_t change = 0, most = 0;
    explicit TransitRows(LifeRoom& room) : lines(room.row()), stops(room.row()), travel(room.row()), known(room.row()) {}
};
struct TransitNow {
    LifeRow &groups, &vehicles, &riders, &routes, &legs;
    explicit TransitNow(LifeRoom& room) : groups(room.row()), vehicles(room.row()), riders(room.row()), routes(room.row()), legs(room.row()) {}
};
bool soundTransit(const TransitRows& net);
LifeRow transitWay(const TransitRows& net, int64_t from, int64_t to, int64_t time); // empty: none; else when it arrives and its legs
// `sizes`: groups, vehicles, riders, new routes, their legs, loads of stops, of lines. `sums`: delivered, boarded, left behind, waited.
bool stepTransitRows(const TransitRows& net, const TransitNow& now, LifeWords demands, int64_t tick, SocietyRow& out, std::span<int32_t, 8> sizes, std::span<int64_t, 4> sums);

struct QuestBook {
    LifeRow &quests, &stages, &goals, &branches, &before;
    explicit QuestBook(LifeRoom& room) : quests(room.row()), stages(room.row()), goals(room.row()), branches(room.row()), before(room.row()) {}
};
bool soundQuests(const QuestBook& book);
bool soundQuest(const QuestBook& book); // the first
// `sizes`: progress and counts in `out`, then the notes.
bool stepQuestRows(const QuestBook& book, LifeRow& now, LifeRow& counts, int64_t& tracked, int64_t tick, LifeWords orders, LifeWords happened, SocietyRow& out, std::span<int32_t, 3> sizes);
bool migrateQuestRows(const QuestBook& book, LifeRow& now, LifeRow& counts, int64_t tick, SocietyRow& out, std::span<int32_t, 3> sizes);

bool soundDraft(LifeWords turns, int64_t ticks, LifeWords pool);
bool stepDraftRows(LifeWords turns, int64_t ticks, LifeWords pool, std::span<int64_t, 3> now, LifeWords gone, int64_t tick, LifeWords choices, LifeRow& taken);
struct HeroShop {
    std::array<int64_t, 15> laws{};
    LifeRow &items, &parts;
    explicit HeroShop(LifeRoom& room) : items(room.row()), parts(room.row()) {}
};
bool soundHeroShop(const HeroShop& shop);
// `sizes`: what heroes have, blows and parcels in `out`, then the events.
bool stepHeroRows(const HeroShop& shop, LifeRow& heroes, LifeRow& things, LifeRow& blows, LifeRow& parcels, int64_t tick, LifeWords orders, SocietyRow& out, std::span<int32_t, 4> sizes);

} // namespace nemi::fledge
