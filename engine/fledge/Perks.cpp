#include "Perks.h"
#include "Call.h"
#include "engine/core/Fixed.h"

namespace nemi::fledge {
using detail::Items;
using detail::items;
using detail::pick;
using detail::SmallMemory;
using detail::text;

namespace {
template <class List> PerkRow row(const List& list) { return PerkRow(list.ptr, list.ptr + list.len); }
Items all(const PerkRow& list) { return items(std::span<const int64_t>(list)); }
Items at(const void* data, size_t words, size_t size) { return {const_cast<void*>(data), words * 8 / size, size}; }
}

#define STEPS(s) items((s).toNext), items((s).curve), (s).most, (s).growth
#define HAND(h) all((h).player), all((h).slots), (h).deck, all((h).gains), all((h).units), all((h).offer)
#define CHANCE(c) items((c).state), {(c).weigh, (c).owner}

int64_t wholeCurve(PerkWords points, int64_t x, bool straight) { return nemi_fdg_whole_curve(items(points), x, straight); }

std::string perkConfigWrong(int64_t choices, int64_t rerolls, int64_t mostLevel, int64_t mostUnits, int64_t mostSquad, int64_t growth) {
    const SmallMemory memory;
    return text(nemi_fdg_perks_config_wrong(choices, rerolls, mostLevel, mostUnits, mostSquad, growth));
}
std::string deckRulesWrong(int64_t mostSlots, int64_t mostSame, int64_t budget, PerkWords choices) {
    const SmallMemory memory;
    return text(nemi_fdg_perks_deck_rules_wrong(mostSlots, mostSame, budget, items(choices)));
}
std::string deckUnitWrong(int64_t id, int64_t cost, PerkWords perks) {
    const SmallMemory memory;
    return text(nemi_fdg_perks_unit_wrong(id, cost, items(perks)));
}
std::string perksWrong(PerkWords book, const PerkSteps& steps) {
    const SmallMemory memory;
    return text(nemi_fdg_perks_wrong(items(book), items(steps.toNext), items(steps.curve)));
}
std::string deckWrong(PerkWords book, const PerkHand& hand, void* owner, bool (*known)(void*, int64_t)) {
    const SmallMemory memory;
    return text(nemi_fdg_perks_deck_wrong(items(book), all(hand.player), all(hand.slots), hand.deck, {known, owner}));
}
int64_t deckChoices(int64_t own, int64_t tech, PerkWords choices, int64_t otherwise) {
    return nemi_fdg_perks_choice_count(own, tech, items(choices), otherwise);
}
bool soundPerkPlayer(const PerkHand& hand) { return nemi_fdg_perks_sound(HAND(hand)); }
int64_t perkPointsToNext(const PerkSteps& steps, int64_t level) { return nemi_fdg_perks_to_next(STEPS(steps), level); }
int64_t perkLevelsReady(const PerkSteps& steps, int64_t points, int64_t level) { return nemi_fdg_perks_levels_ready(STEPS(steps), points, level); }
int64_t perkProgress(const PerkSteps& steps, int64_t points, int64_t level) { return nemi_fdg_perks_progress(STEPS(steps), points, level); }
PerkRow getPerkPoints(const PerkSteps& steps, std::span<int64_t, 12> player, int64_t amount, int64_t factor) {
    const SmallMemory memory;
    return row(nemi_fdg_perks_get_points(STEPS(steps), items(player), amount, factor));
}
int64_t perkValue(std::span<int64_t> effects, int64_t base, int64_t slot, int64_t bearer, int64_t low, int64_t high, std::span<int32_t> order) {
    return nemi_fdg_perks_value(items(effects), base, slot, bearer, low, high, items(order));
}
int64_t perkScaled(int64_t amount, int64_t factor) { return nemi_fdg_perks_scaled(amount, factor); }
int64_t perkHealth(int64_t now, int64_t before, int64_t after) { return nemi_fdg_perks_health(now, before, after); }
bool canRecruitUnit(PerkWords book, const PerkHand& hand, int64_t slot) { return nemi_fdg_perks_can_recruit(items(book), HAND(hand), slot); }
bool canSelectPerk(PerkWords book, const PerkHand& hand, int64_t perk, int64_t slot) {
    return nemi_fdg_perks_can_select(items(book), HAND(hand), perk, slot);
}
bool soundPerkItem(PerkWords book, const PerkHand& hand, int64_t kind, int64_t perk, int64_t slot) {
    return nemi_fdg_perks_item_sound(items(book), HAND(hand), kind, perk, slot);
}
int32_t botPerkChoice(PerkWords book, const PerkHand& hand, bool hurt) { return nemi_fdg_perks_bot_choice(items(book), HAND(hand), hurt); }
PerkRow openPerkOffer(PerkWords book, const PerkSteps& steps, PerkHand& hand, const PerkChance& chance) {
    const SmallMemory memory;
    return row(nemi_fdg_perks_open(items(book), STEPS(steps), HAND(hand), CHANCE(chance)));
}
PerkRow rerollPerkOffer(PerkWords book, PerkHand& hand, const PerkChance& chance, int64_t revision) {
    const SmallMemory memory;
    return row(nemi_fdg_perks_reroll(items(book), HAND(hand), CHANCE(chance), revision));
}
PerkRow selectPerkItem(PerkWords book, const PerkSteps& steps, PerkHand& hand, const PerkChance& chance, int64_t revision, int64_t index, int64_t tick) {
    const SmallMemory memory;
    return row(nemi_fdg_perks_select(items(book), STEPS(steps), HAND(hand), CHANCE(chance), revision, index, tick));
}
PerkRow grantPerkTo(PerkWords book, PerkHand& hand, int64_t perk, int64_t slot) {
    const SmallMemory memory;
    return row(nemi_fdg_perks_grant(items(book), HAND(hand), perk, slot));
}
PerkRow firstPerks(PerkWords book, const PerkHand& hand) {
    const SmallMemory memory;
    return row(nemi_fdg_perks_first(items(book), all(hand.slots), hand.deck));
}
bool perkCleared(bool fromStart, int64_t gainSlot, int64_t slot, bool keepFirst) { return nemi_fdg_perks_cleared(fromStart, gainSlot, slot, keepFirst); }

std::string summonRulesWrong(PerkWords rules) {
    const SmallMemory memory;
    return text(nemi_fdg_summons_wrong(items(rules)));
}
bool soundSummons(PerkWords state) {
    const SmallMemory memory;
    return nemi_fdg_summons_sound(items(state));
}
PerkRow summonCall(PerkWords rules, int64_t point, int64_t action, int64_t player, PerkWords state) {
    const SmallMemory memory;
    return row(nemi_fdg_summons_ask(items(rules), point, action, player, items(state)));
}
int64_t summonSeen(PerkWords rules, PerkWords point, PerkWords state, int64_t player, int64_t tick) {
    const SmallMemory memory;
    return nemi_fdg_summons_view(items(rules), items(point), items(state), player, tick);
}
PerkRow confirmCall(PerkWords rules, PerkWords point, PerkWords state, PerkWords call, PerkWords ally) {
    const SmallMemory memory;
    return row(nemi_fdg_summons_confirm(items(rules), items(point), items(state), items(call), items(ally)));
}
PerkRow cancelCall(PerkWords rules, PerkWords state, int64_t point, int64_t player) {
    const SmallMemory memory;
    return row(nemi_fdg_summons_cancel(items(rules), items(state), point, player));
}
PerkRow registerCalled(PerkWords state, PerkWords ally) {
    const SmallMemory memory;
    return row(nemi_fdg_summons_register(items(state), items(ally)));
}
PerkRow forgetCaller(PerkWords state, int64_t player) {
    const SmallMemory memory;
    return row(nemi_fdg_summons_forget(items(state), player));
}

#define CALL(name) pick<S>(nemi_fdg_##name, nemi_fdg_##name##_float)

template <class S> std::string summonPointWrong(PerkWords point, std::span<const S> place) {
    const SmallMemory memory;
    return text(CALL(summons_point_wrong)(items(point), items(place)));
}
template <class S> PerkRow stepCalls(PerkWords rules, const SummonSpots<S>& s, PerkWords state, PerkWords died, PerkWords removed, int64_t tick) {
    const SmallMemory memory;
    return row(CALL(summons_step)(items(rules), items(s.points), items(s.places), items(state), items(s.players), items(s.spots), items(died), items(removed), tick));
}
template <class S> std::string pickupRulesWrong(std::span<const S, 6> numbers, std::span<const int64_t, 3> rules) {
    const SmallMemory memory;
    return text(CALL(pickups_wrong)(items(numbers), items(rules)));
}
template <class S> bool soundPickups(const void* orbs, size_t many, int64_t next) {
    const size_t words = many * 9;
    return CALL(pickups_sound)(at(orbs, words, 8), at(orbs, words, 8), at(orbs, words, 4), int32_t(many), next);
}
template <class S> PerkRow stepOrbs(std::span<const S, 6> numbers, std::span<const int64_t, 3> rules, const PickupRows& r, int64_t next, int64_t tick) {
    const SmallMemory memory;
    const size_t orbs = r.room * 9, drops = r.dropped * 5, takers = r.taking * 6;
    return row(CALL(pickups_step)(items(numbers), items(rules), at(r.orbs, orbs, 8), at(r.orbs, orbs, 8), at(r.orbs, orbs, 4), int32_t(r.many), next,
                                  at(r.drops, drops, 8), at(r.drops, drops, 8), at(r.takers, takers, 8), at(r.takers, takers, 8), at(r.takers, takers, 1), tick));
}

#define BOTH(S) \
    template std::string summonPointWrong(PerkWords, std::span<const S>); \
    template PerkRow stepCalls(PerkWords, const SummonSpots<S>&, PerkWords, PerkWords, PerkWords, int64_t); \
    template std::string pickupRulesWrong(std::span<const S, 6>, std::span<const int64_t, 3>); \
    template bool soundPickups<S>(const void*, size_t, int64_t); \
    template PerkRow stepOrbs(std::span<const S, 6>, std::span<const int64_t, 3>, const PickupRows&, int64_t, int64_t);
BOTH(Fixed)
BOTH(FloatReal)

} // namespace nemi::fledge
