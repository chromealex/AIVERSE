// The C++ side of relations.fdg, city_politics.fdg, transit.fdg, quests.fdg and hero_match.fdg.
#include "engine/mechanics/fledge/Society.h"
#include "engine/fledge/Call.h"
#include <new>

namespace nemi::fledge {
namespace {

using namespace detail;

template <class T> Items list(const std::vector<T>& row) { return items(std::span<const T>(row)); }
Items list(LifeWords row) { return items(row); }

void give(SocietyRow& out, fl_arr_long rows) { out.take(LifeWords(rows.ptr, size_t(rows.len))); }
template <class Row> void copy(Row& out, fl_arr_long from) { out.assign(from.ptr, from.ptr + from.len); }

#define BOTH(name) pick<S>(nemi_fdg_##name, nemi_fdg_##name##_float)
#define NET list(net.lines), list(net.stops), list(net.travel), list(net.known), net.change, net.most
#define QUESTS list(book.quests), list(book.stages), list(book.goals), list(book.branches), list(book.before)
#define CITY list(book.services), list(book.reach), list(book.edicts), list(book.shifts), list(book.factions), list(book.cares)

} // namespace

static_assert(sizeof(SmallMemory) == 1);
SocietyRow::SocietyRow() { new (memory) SmallMemory; }
SocietyRow::~SocietyRow() { std::launder(reinterpret_cast<SmallMemory*>(memory))->~SmallMemory(); }

bool soundMemoryKinds(LifeWords kinds) { return nemi_fdg_relations_sound(list(kinds)); }
int64_t opinionOf(std::span<const int64_t, 11> laws, uint32_t bits, LifeWords felt, int64_t about) { return nemi_fdg_relations_opinion(items(laws), int32_t(bits), list(felt), about); }
int64_t moodFrom(std::span<const int64_t, 11> laws, LifeWords bits, LifeWords felt) { return nemi_fdg_relations_mood(items(laws), list(bits), list(felt)); }
bool stepRelations(std::span<const int64_t, 11> laws, LifeWords kinds, const RelationRows& now, int64_t tick, LifeWords orders, SocietyRow& out, std::span<int32_t, 6> sizes) {
    give(out, nemi_fdg_relations_step(items(laws), list(kinds), list(now.people), list(now.relations), list(now.memories), list(now.owners), tick, list(orders), items(sizes)));
    return sizes[5] != 0;
}

bool soundCitySettings(std::span<const int64_t, 9> laws) { return nemi_fdg_politics_sound_settings(items(laws)); }
template <class S> bool soundCityBook(const CityBook<S>& book) { return BOTH(politics_sound)(CITY); }
template <class S> bool stepCityRows(std::span<const int64_t, 9> laws, const CityBook<S>& book, CityRows<S>& city, int64_t tick, LifeWords orders, std::span<const S> places, std::span<int64_t, 4> told, LifeRow& events) {
    const SmallMemory memory;
    std::array<int32_t, 1> ok{};
    copy(events, BOTH(politics_step)(items(laws), CITY, items(std::span(city.purse)), list(city.lots), list(city.places), list(city.active), list(city.cover), list(city.approval), items(std::span(city.many)), tick, list(orders), items(places), items(told), items(std::span(ok))));
    return ok[0] != 0;
}

bool soundTransit(const TransitRows& net) {
    const ThreadMemory memory;
    return nemi_fdg_transit_sound(NET);
}
LifeRow transitWay(const TransitRows& net, int64_t from, int64_t to, int64_t time) {
    const ThreadMemory memory;
    LifeRow out;
    copy(out, nemi_fdg_transit_way(NET, from, to, time));
    return out;
}
bool stepTransitRows(const TransitRows& net, const TransitNow& now, LifeWords demands, int64_t tick, SocietyRow& out, std::span<int32_t, 8> sizes, std::span<int64_t, 4> sums) {
    give(out, nemi_fdg_transit_step(NET, list(now.groups), list(now.vehicles), list(now.riders), list(now.routes), list(now.legs), list(demands), tick, items(sizes), items(sums)));
    return sizes[7] != 0;
}

bool soundQuests(const QuestBook& book) {
    const SmallMemory memory;
    return nemi_fdg_quests_sound(QUESTS);
}
bool soundQuest(const QuestBook& book) {
    const SmallMemory memory;
    return nemi_fdg_quests_sound_one(QUESTS);
}
bool stepQuestRows(const QuestBook& book, LifeRow& now, LifeRow& counts, int64_t& tracked, int64_t tick, LifeWords orders, LifeWords happened, SocietyRow& out, std::span<int32_t, 3> sizes) {
    give(out, nemi_fdg_quests_step(QUESTS, list(now), list(counts), items(std::span(&tracked, 1)), tick, list(orders), list(happened), items(sizes)));
    return sizes[2] != 0;
}
bool migrateQuestRows(const QuestBook& book, LifeRow& now, LifeRow& counts, int64_t tick, SocietyRow& out, std::span<int32_t, 3> sizes) {
    give(out, nemi_fdg_quests_migrate(QUESTS, list(now), list(counts), tick, items(sizes)));
    return sizes[2] != 0;
}

bool soundDraft(LifeWords turns, int64_t ticks, LifeWords pool) { return nemi_fdg_draft_sound(list(turns), ticks, list(pool)); }
bool stepDraftRows(LifeWords turns, int64_t ticks, LifeWords pool, std::span<int64_t, 3> now, LifeWords gone, int64_t tick, LifeWords choices, LifeRow& taken) {
    const SmallMemory memory;
    std::array<int32_t, 1> ok{};
    copy(taken, nemi_fdg_draft_step(list(turns), ticks, list(pool), items(now), list(gone), tick, list(choices), items(std::span(ok))));
    return ok[0] != 0;
}
bool soundHeroShop(const HeroShop& shop) { return nemi_fdg_heroes_sound(items(std::span(shop.laws)), list(shop.items), list(shop.parts)); }
bool stepHeroRows(const HeroShop& shop, LifeRow& heroes, LifeRow& things, LifeRow& blows, LifeRow& parcels, int64_t tick, LifeWords orders, SocietyRow& out, std::span<int32_t, 4> sizes) {
    give(out, nemi_fdg_heroes_step(items(std::span(shop.laws)), list(shop.items), list(shop.parts), list(heroes), list(things), list(blows), list(parcels), tick, list(orders), items(sizes)));
    return sizes[3] != 0;
}

#define SOCIETY(S) \
    template bool soundCityBook<S>(const CityBook<S>&); \
    template bool stepCityRows<S>(std::span<const int64_t, 9>, const CityBook<S>&, CityRows<S>&, int64_t, LifeWords, std::span<const S>, std::span<int64_t, 4>, LifeRow&);
SOCIETY(Fixed)
SOCIETY(FloatReal)

} // namespace nemi::fledge
