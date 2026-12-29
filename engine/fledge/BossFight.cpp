#include "engine/fledge/BossFight.h"
#include "engine/fledge/Call.h"
#include "engine/core/Fixed.h"
#include <bit>

namespace nemi::fledge {
using detail::items;
using detail::pick;

template <class S> std::vector<std::string> runBossFight(const BossFight<S>& f, BossFightReport& out) {
    const detail::ThreadMemory memory;
    const auto& b = f.boss;
    out = {};
    return detail::texts(pick<S>(nemi_fdg_boss_fight, nemi_fdg_boss_fight_float)(b.id, items(b.phases), items(b.attacks), items(b.ranges), items(b.waves), items(b.rings), items(b.rage), f.there,
                                 items(f.heads), items(f.areas), items(f.blows), items(f.burdens), items(f.statuses), items(f.helpers.words), items(f.helpers.numbers), items(std::span(f.words)),
                                 items(std::span(f.numbers)), std::bit_cast<int64_t>(f.seed), items(std::span(out))));
}
template std::vector<std::string> runBossFight(const BossFight<Fixed>&, BossFightReport&);
template std::vector<std::string> runBossFight(const BossFight<FloatReal>&, BossFightReport&);

} // namespace nemi::fledge
