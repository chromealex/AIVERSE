#include "HeroDuel.h"
#include "Call.h"
#include "engine/core/Fixed.h"

namespace nemi::fledge::duel {
using namespace nemi::fledge::detail;

namespace {
#define CALL(name) pick<S>(nemi_fdg_##name, nemi_fdg_##name##_float)

// All numbers of rows that lie one after the other.
template <class N, class Row> Items flat(std::span<Row> rows) {
    static_assert(sizeof(Row) % sizeof(N) == 0);
    return {const_cast<std::remove_const_t<Row>*>(rows.data()), rows.size() * (sizeof(Row) / sizeof(N)), sizeof(N)};
}
template <class N, class Row> Items flat(Row& row) { return flat<N>(std::span<Row>(&row, 1)); }
} // namespace

std::string map(int players, int ticks, int kills) {
    const ThreadMemory memory;
    return text(nemi_fdg_duel_map(players, ticks, kills));
}

int verdict(std::span<const Facts> heroes, const Rules& rules, uint32_t tick) {
    const SmallMemory memory;
    return nemi_fdg_duel_verdict(flat<int32_t>(heroes), value(rules), tick);
}

void steer(Facts& hero, int64_t said) {
    const SmallMemory memory;
    nemi_fdg_duel_steer(flat<int32_t>(hero), said);
}

template <class S> void home(Places<S>& out, size_t i, size_t n, int64_t size) {
    const SmallMemory memory;
    CALL(duel_home)(flat<S>(out), int32_t(i), int32_t(n), size);
}

template <class S> void press(Places<S>& at, Facts& hero, int64_t said, const Rules& rules) {
    const SmallMemory memory;
    CALL(duel_press)(flat<S>(at), flat<int32_t>(hero), said, value(rules));
}

template <class S> int step(std::span<Places<S>> at, std::span<Facts> heroes, std::span<Shot<S>> shots, std::span<ShotFacts> facts, size_t flying, const Rules& rules, uint32_t tick) {
    const SmallMemory memory;
    return CALL(duel_step)(flat<S>(at), flat<int32_t>(heroes), flat<S>(shots), flat<int32_t>(facts), int32_t(flying), value(rules), tick);
}

template <class S> Did think(Thumbs& thumbs, Chance& chance, int slot, uint64_t now, std::span<const Places<S>> at, std::span<const Facts> heroes) {
    const SmallMemory memory;
    const int did = CALL(duel_think)(Items{&thumbs, 1, sizeof(Thumbs)}, flat<int64_t>(chance), slot, now, flat<S>(at), flat<int32_t>(heroes));
    return {(did & 1) != 0, (did & 2) != 0};
}

#define BOTH(S) \
    template void home(Places<S>&, size_t, size_t, int64_t); \
    template void press(Places<S>&, Facts&, int64_t, const Rules&); \
    template int step(std::span<Places<S>>, std::span<Facts>, std::span<Shot<S>>, std::span<ShotFacts>, size_t, const Rules&, uint32_t); \
    template Did think(Thumbs&, Chance&, int, uint64_t, std::span<const Places<S>>, std::span<const Facts>);
BOTH(Fixed)
BOTH(FloatReal)

void times(std::vector<double>& ms, std::array<double, 3>& out) {
    const ThreadMemory memory;
    nemi_fdg_battle_times(items(std::span(ms)), items(std::span(out)));
}

std::string line(std::span<const int64_t, 16> counts, std::span<const double, 11> numbers) {
    const ThreadMemory memory;
    return text(nemi_fdg_battle_line(items(counts), items(numbers)));
}

} // namespace nemi::fledge::duel
