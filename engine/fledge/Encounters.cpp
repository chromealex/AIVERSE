#include "Encounters.h"
#include "Call.h"
#include "engine/core/Fixed.h"

namespace nemi::fledge {
using detail::given;
using detail::Items;
using detail::items;
using detail::pick;
using detail::SmallMemory;
using detail::text;
using detail::value;

namespace {
template <class T> Items seen(EncounterMemory m) { return {m.data, size_t(m.words * 8 / sizeof(T)), sizeof(T)}; }
template <class List> void keep(EncounterRow& out, const List& list) { out.assign(list.ptr, list.ptr + list.len); }
}

#define CALL(name) pick<S>(nemi_fdg_##name, nemi_fdg_##name##_float)
#define PLAN(p) items((p).rules), items((p).windows), items((p).variants)
#define REQUESTS(r) seen<int64_t>(r), seen<uint32_t>(r), seen<uint8_t>(r)
#define WINDOWS(w) seen<int64_t>((w).all), seen<uint32_t>((w).all), seen<uint8_t>((w).all), int32_t((w).size / 8), int32_t((w).marks)
#define BOOK(b) (b).id, items((b).phases), items((b).attacks), items((b).ranges), items((b).waves), items((b).rings), items((b).rage)

bool soundStatus(EncounterWords def) { return nemi_fdg_statuses_sound(items(def)); }
int64_t applyStatus(EncounterWords def, EncounterMemory active, int32_t held, bool immune, int64_t source, uint64_t serial, uint32_t last, uint32_t tick) {
    return nemi_fdg_statuses_apply(items(def), seen<int64_t>(active), seen<uint32_t>(active), held, immune, source, int64_t(serial), last, tick);
}
void stepStatuses(EncounterWords defs, EncounterMemory active, uint32_t tick, EncounterRow& out) {
    const SmallMemory memory;
    keep(out, nemi_fdg_statuses_step(items(defs), seen<int64_t>(active), seen<uint32_t>(active), tick));
}
std::string gameStatus(EncounterWords def, const std::string& slow, const std::string& every) {
    const SmallMemory memory;
    return text(nemi_fdg_statuses_game(items(def), given(slow), given(every)));
}

bool soundSchedule(const BossPlan& p) { return nemi_fdg_schedule_sound(PLAN(p)); }
bool scheduleAllows(EncounterWords rules, int64_t seenBits, int64_t latest, int64_t archetype) { return nemi_fdg_schedule_allows(items(rules), seenBits, latest, archetype); }
int64_t scheduleRecorded(EncounterWords rules, int64_t seenBits, int64_t archetype) { return nemi_fdg_schedule_recorded(items(rules), seenBits, archetype); }
int64_t chooseBoss(const BossPlan& p, std::span<int64_t, 5> state, int64_t before, std::span<int64_t, 2> chance) {
    return nemi_fdg_schedule_choose(PLAN(p), items(state), before, items(chance));
}
void stepSchedule(const BossPlan& p, std::span<int64_t, 5> state, EncounterWords chosen, EncounterMemory requests, uint32_t tick, EncounterWords players, std::span<int64_t, 2> chance, EncounterRow& out) {
    const SmallMemory memory;
    keep(out, nemi_fdg_schedule_step(PLAN(p), items(state), items(chosen), REQUESTS(requests), tick, items(players), items(chance)));
}
int32_t findBossRequest(EncounterMemory requests, int64_t window, int64_t player) { return nemi_fdg_schedule_find(seen<int64_t>(requests), window, player); }
bool bossCame(EncounterMemory requests, int64_t window, int64_t player, int64_t entity, uint32_t tick) { return nemi_fdg_schedule_came(REQUESTS(requests), window, player, entity, tick); }
bool bossWon(const BossWindows& w, EncounterMemory requests, int64_t entity, uint32_t tick) { return nemi_fdg_schedule_won(WINDOWS(w), REQUESTS(requests), entity, tick); }
int32_t cancelBosses(EncounterMemory requests, int64_t player) { return nemi_fdg_schedule_cancel(REQUESTS(requests), player); }
bool usualWaves(const BossWindows& w, EncounterMemory requests, uint32_t tick, int64_t player) { return nemi_fdg_schedule_waves(WINDOWS(w), REQUESTS(requests), tick, player); }
int32_t bossWins(EncounterMemory requests, int64_t player) { return nemi_fdg_schedule_wins(REQUESTS(requests), player); }

int64_t bossShare(int64_t harm, int64_t thousandths) { return nemi_fdg_boss_share(harm, thousandths); }
template <class S> bool soundBoss(const BossBook<S>& b) { return CALL(boss_sound)(BOOK(b)); }
template <class S> bool soundBossPhase(const BossBook<S>& b, bool first) { return CALL(boss_sound_phase)(BOOK(b), first); }
template <class S> void stepBoss(const BossBook<S>& b, std::span<int64_t> state, const BossMoment& now, S far, std::span<int64_t, 2> chance, EncounterRow& out) {
    const SmallMemory memory;
    keep(out, CALL(boss_step)(BOOK(b), items(state), int64_t(now.tick), now.health, now.most, value(far), now.there, now.busy, now.rest, items(chance)));
}
template <class S> bool soundMobs(const MobRules<S>& r) { return CALL(mobs_sound)(items(r.words), items(r.numbers)); }
template <class S> void keepApart(const MobRules<S>& r, int64_t id, std::span<const S, 7> places, S x, S y, EncounterMemory near, std::span<S, 2> out) {
    CALL(mobs_apart)(items(r.words), items(r.numbers), id, items(places), value(x), value(y), seen<int64_t>(near), seen<S>(near), items(out));
}
template <class S> int32_t stepMob(const MobRules<S>& r, const MobRun<S>& run, uint32_t tick, std::span<S, 2> point, void* owner, bool (*walks)(void*), std::span<S, 4> out) {
    const SmallMemory memory;
    return CALL(mobs_step)(items(r.words), items(r.numbers), items(run.state), items(run.ways), int64_t(tick), items(run.self), items(run.places), seen<int64_t>(run.seen), seen<S>(run.seen),
                           seen<uint8_t>(run.seen), seen<int64_t>(run.around), seen<S>(run.around), items(run.chance), items(point), fl_fn_void__bool{walks, owner}, items(out));
}

#define BOTH(S) \
    template bool soundBoss(const BossBook<S>&); \
    template bool soundBossPhase(const BossBook<S>&, bool); \
    template void stepBoss(const BossBook<S>&, std::span<int64_t>, const BossMoment&, S, std::span<int64_t, 2>, EncounterRow&); \
    template bool soundMobs(const MobRules<S>&); \
    template void keepApart(const MobRules<S>&, int64_t, std::span<const S, 7>, S, S, EncounterMemory, std::span<S, 2>); \
    template int32_t stepMob(const MobRules<S>&, const MobRun<S>&, uint32_t, std::span<S, 2>, void*, bool (*)(void*), std::span<S, 4>);
BOTH(Fixed)
BOTH(FloatReal)

} // namespace nemi::fledge
