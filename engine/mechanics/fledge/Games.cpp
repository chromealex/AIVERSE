// The C++ side of sports.fdg and sports_team.fdg.
#include "engine/mechanics/fledge/Games.h"
#include "engine/fledge/Call.h"
#include "engine/fledge/RandomCall.h"

namespace nemi::fledge {
namespace {

using namespace detail;

template <class T> Items list(const std::vector<T>& row) { return items(std::span<const T>(row)); }
template <class T, size_t N> Items list(const std::array<T, N>& row) { return items(std::span<const T>(row)); }
template <class T, size_t N> Items list(std::span<const T, N> row) { return items(std::span<const T>(row)); }

#define BOTH(name) pick<S>(nemi_fdg_##name, nemi_fdg_##name##_float)
#define RULES list(rules.whole), list(rules.real), list(rules.field), rules.boundary, list(rules.spots)
#define NOW list(now.whole), list(now.real), list(now.stunned), list(now.many), list(now.players), list(now.bodies)

} // namespace

template <class S> bool soundGameField(std::span<const S, 7> field, int32_t boundary, std::span<const S> spots) { return BOTH(sports_sound_field)(list(field), boundary, list(spots)); }
template <class S> bool soundGameRules(std::span<const int64_t, 16> whole, std::span<const S, 12> real) { return BOTH(sports_sound_rules)(list(whole), list(real)); }
template <class S> bool soundGame(const GameNow<S>& now) { return BOTH(sports_sound_match)(list(now.whole), list(now.real), list(now.stunned), now.many[0]); }
int32_t gameAttacks(std::span<const int64_t, 16> rules, std::span<const int64_t, 21> now, int64_t team) { return nemi_fdg_sports_attacks(list(rules), list(now), team); }
int64_t gameTicksLeft(std::span<const int64_t, 16> rules, std::span<const int64_t, 21> now) { return nemi_fdg_sports_ticks_left(list(rules), list(now)); }
template <class S> void ballRolled(std::span<S, 4> ball, S friction, S dt, int64_t ticks) { BOTH(sports_rolled)(items(ball), value(friction), value(dt), ticks); }
template <class S> int64_t ballMeets(std::span<S, 4> ball, S friction, S pickup, S x, S y, S speed, S dt, int64_t horizon) {
    return BOTH(sports_meets)(items(ball), value(friction), value(pickup), value(x), value(y), value(speed), value(dt), horizon);
}
template <class S> bool stepGame(const GameRules<S>& rules, GameNow<S>& now, int64_t tick, S dt, LifeWords actions, std::span<const S> targets, Random& rng, LifeRow& events) {
    const SmallMemory memory;
    std::array<int32_t, 1> ok{};
    Stream dice(rng);
    const fl_arr_long told = BOTH(sports_step)(RULES, NOW, tick, value(dt), list(actions), list(targets), Items(dice), items(std::span(ok)));
    events.assign(told.ptr, told.ptr + told.len);
    return ok[0] != 0;
}

template <class S> bool soundTeam(int64_t id, LifeWords slots, std::span<const S> places) { return BOTH(sports_team_sound)(id, list(slots), list(places)); }
template <class S> bool soundTeamSettings(std::span<const int64_t, 5> whole, std::span<const S, 9> real) { return BOTH(sports_team_sound_settings)(list(whole), list(real)); }
bool soundTeamMemory(LifeWords held, std::span<const int64_t, 6> memory) { return nemi_fdg_sports_team_sound_memory(list(held), list(memory)); }
template <class S> std::array<S, 2> teamTarget(std::span<const S, 7> field, std::span<const S, 7> place, int32_t way, int32_t phase, S x, S y) {
    std::array<S, 2> out{};
    BOTH(sports_team_target)(list(field), list(place), way, phase, value(x), value(y), items(std::span(out)));
    return out;
}
template <class S> void teamAssigned(std::span<const S, 7> field, LifeWords slots, std::span<const S> places, int32_t way, LifeWords mates, std::span<const S> at, LifeWords held, std::vector<int32_t>& out) {
    const SmallMemory memory;
    const fl_arr_int got = BOTH(sports_team_assigned)(list(field), list(slots), list(places), way, list(mates), list(at), list(held));
    out.assign(got.ptr, got.ptr + got.len);
}
template <class S> bool planTeam(GameTeam<S>& team, const GameRules<S>& rules, const GameNow<S>& now, int64_t whose, int64_t tick, S dt, Random& rng, LifeRow& what, std::vector<S>& goes) {
    const SmallMemory memory;
    std::array<int32_t, 1> ok{};
    Stream dice(rng);
    const fl_arr_long held = BOTH(sports_team_plan)(list(team.whole), list(team.real), team.id, list(team.slots), list(team.places), list(team.mates), list(team.memory), list(team.held), RULES, NOW, whose, tick, value(dt), Items(dice), list(what), list(goes), items(std::span(ok)));
    if (!ok[0]) return false;
    team.held.assign(held.ptr, held.ptr + held.len);
    return true;
}

#define GAMES(S) \
    template bool soundGameField<S>(std::span<const S, 7>, int32_t, std::span<const S>); \
    template bool soundGameRules<S>(std::span<const int64_t, 16>, std::span<const S, 12>); \
    template bool soundGame<S>(const GameNow<S>&); \
    template void ballRolled<S>(std::span<S, 4>, S, S, int64_t); \
    template int64_t ballMeets<S>(std::span<S, 4>, S, S, S, S, S, S, int64_t); \
    template bool stepGame<S>(const GameRules<S>&, GameNow<S>&, int64_t, S, LifeWords, std::span<const S>, Random&, LifeRow&); \
    template bool soundTeam<S>(int64_t, LifeWords, std::span<const S>); \
    template bool soundTeamSettings<S>(std::span<const int64_t, 5>, std::span<const S, 9>); \
    template std::array<S, 2> teamTarget<S>(std::span<const S, 7>, std::span<const S, 7>, int32_t, int32_t, S, S); \
    template void teamAssigned<S>(std::span<const S, 7>, LifeWords, std::span<const S>, int32_t, LifeWords, std::span<const S>, LifeWords, std::vector<int32_t>&); \
    template bool planTeam<S>(GameTeam<S>&, const GameRules<S>&, const GameNow<S>&, int64_t, int64_t, S, Random&, LifeRow&, std::vector<S>&);
GAMES(Fixed)
GAMES(FloatReal)

} // namespace nemi::fledge
