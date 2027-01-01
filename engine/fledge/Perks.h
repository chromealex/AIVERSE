// Perks of a match, decks, points on the ground and allies that are called in Fledge (perks.fdg, pickups.fdg and summons.fdg, which say
// what each number is), for Fixed and for FloatReal where there are places.
#pragma once
#include <cstdint>
#include <memory>
#include <span>
#include <string>
#include <vector>

namespace nemi::fledge {

using PerkWords = std::span<const int64_t>;
using PerkRow = std::vector<int64_t>;

// Points for each level: a list and then `growth` more for each, or a curve, x and y for each point.
struct PerkSteps {
    PerkWords toNext, curve;
    int64_t most = 0, growth = 0;
};
// Rows for one call that keep their memory for the next. A call from inside another gets rows of its own. The store of the thread is looked
// up once for a call, not for each row.
template <class T> class CallRows {
public:
    CallRows() : store(mine()), before(store.used) {}
    CallRows(const CallRows&) = delete;
    CallRows& operator=(const CallRows&) = delete;
    ~CallRows() { store.used = before; }
    std::vector<T>& row() {
        if (store.used == store.rows.size()) store.rows.push_back(std::make_unique<std::vector<T>>());
        std::vector<T>& out = *store.rows[store.used++];
        out.clear();
        return out;
    }
private:
    struct Store {
        std::vector<std::unique_ptr<std::vector<T>>> rows; // which does not move the rows themselves
        size_t used = 0;
    };
    static Store& mine() {
        static thread_local Store out;
        return out;
    }
    Store& store;
    size_t before;
};
using PerkRoom = CallRows<int64_t>;
// Room for `many` more numbers at the end of a row, to write one after the other.
template <class T> inline T* rowEnd(std::vector<T>& row, size_t many) {
    const size_t from = row.size();
    row.resize(from + many);
    return row.data() + from;
}
template <class T, class... V> inline void rowWrite(T*& to, const V&... v) {
    T* p = to;
    ((*p++ = T(v)), ...);
    to = p;
}
template <class T, class... V> inline void rowAdd(std::vector<T>& row, const V&... v) {
    T* to = rowEnd(row, sizeof...(v));
    rowWrite(to, v...);
}

// What a player has.
struct PerkHand {
    explicit PerkHand(PerkRoom& room) : player(room.row()), slots(room.row()), gains(room.row()), units(room.row()), offer(room.row()) {}
    PerkRow &player, &slots, &gains, &units, &offer;
    int32_t deck = 0;
};
// The stream of random numbers of the owner and what it makes of the weight of an item: kind, perk, slot, weight.
struct PerkChance {
    std::span<int64_t> state;
    void* owner = nullptr;
    int64_t (*weigh)(void*, int64_t, int64_t, int64_t, int64_t) = nullptr;
};

int64_t wholeCurve(PerkWords points, int64_t x, bool straight);

std::string perkConfigWrong(int64_t choices, int64_t rerolls, int64_t mostLevel, int64_t mostUnits, int64_t mostSquad, int64_t growth);
std::string deckRulesWrong(int64_t mostSlots, int64_t mostSame, int64_t budget, PerkWords choices);
std::string deckUnitWrong(int64_t id, int64_t cost, PerkWords perks);
std::string perksWrong(PerkWords book, const PerkSteps& steps);
std::string deckWrong(PerkWords book, const PerkHand& hand, void* owner, bool (*known)(void*, int64_t));
int64_t deckChoices(int64_t own, int64_t tech, PerkWords choices, int64_t otherwise);
bool soundPerkPlayer(const PerkHand& hand);
int64_t perkPointsToNext(const PerkSteps& steps, int64_t level); // -1: there is no next level
int64_t perkLevelsReady(const PerkSteps& steps, int64_t points, int64_t level);
int64_t perkProgress(const PerkSteps& steps, int64_t points, int64_t level);
PerkRow getPerkPoints(const PerkSteps& steps, std::span<int64_t, 12> player, int64_t amount, int64_t factor);
int64_t perkValue(std::span<int64_t> effects, int64_t base, int64_t slot, int64_t bearer, int64_t low, int64_t high, std::span<int32_t> order);
int64_t perkScaled(int64_t amount, int64_t factor);
int64_t perkHealth(int64_t now, int64_t before, int64_t after);
bool canRecruitUnit(PerkWords book, const PerkHand& hand, int64_t slot);
bool canSelectPerk(PerkWords book, const PerkHand& hand, int64_t perk, int64_t slot);
bool soundPerkItem(PerkWords book, const PerkHand& hand, int64_t kind, int64_t perk, int64_t slot);
int32_t botPerkChoice(PerkWords book, const PerkHand& hand, bool hurt);
// These change `hand.player`; empty if it can't be done.
PerkRow openPerkOffer(PerkWords book, const PerkSteps& steps, PerkHand& hand, const PerkChance& chance);
PerkRow rerollPerkOffer(PerkWords book, PerkHand& hand, const PerkChance& chance, int64_t revision);
PerkRow selectPerkItem(PerkWords book, const PerkSteps& steps, PerkHand& hand, const PerkChance& chance, int64_t revision, int64_t index, int64_t tick);
PerkRow grantPerkTo(PerkWords book, PerkHand& hand, int64_t perk, int64_t slot);
PerkRow firstPerks(PerkWords book, const PerkHand& hand);
bool perkCleared(bool fromStart, int64_t gainSlot, int64_t slot, bool keepFirst);

std::string summonRulesWrong(PerkWords rules);
bool soundSummons(PerkWords state);
PerkRow summonCall(PerkWords rules, int64_t point, int64_t action, int64_t player, PerkWords state);
int64_t summonSeen(PerkWords rules, PerkWords point, PerkWords state, int64_t player, int64_t tick); // what it is and 16 times its progress
PerkRow confirmCall(PerkWords rules, PerkWords point, PerkWords state, PerkWords call, PerkWords ally);
PerkRow cancelCall(PerkWords rules, PerkWords state, int64_t point, int64_t player);
PerkRow registerCalled(PerkWords state, PerkWords ally);
PerkRow forgetCaller(PerkWords state, int64_t player);
template <class S> std::string summonPointWrong(PerkWords point, std::span<const S> place);
template <class S> struct SummonSpots {
    PerkWords points, players;
    std::span<const S> places, spots; // place and radius of each point; place of each player
};
template <class S> PerkRow stepCalls(PerkWords rules, const SummonSpots<S>& spots, PerkWords state, PerkWords died, PerkWords removed, int64_t tick);

// Orbs, drops and takers as they lie in the memory of their owner: nine, five and six words of 8 bytes for each.
struct PickupRows {
    void* orbs = nullptr;
    size_t many = 0, room = 0;
    const void* drops = nullptr;
    size_t dropped = 0;
    const void* takers = nullptr;
    size_t taking = 0;
};
template <class S> std::string pickupRulesWrong(std::span<const S, 6> numbers, std::span<const int64_t, 3> rules);
template <class S> bool soundPickups(const void* orbs, size_t many, int64_t next);
template <class S> PerkRow stepOrbs(std::span<const S, 6> numbers, std::span<const int64_t, 3> rules, const PickupRows& rows, int64_t next, int64_t tick);

} // namespace nemi::fledge
