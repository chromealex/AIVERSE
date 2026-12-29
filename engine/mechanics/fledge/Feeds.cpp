// The C++ side of feeds.fdg.
#include "engine/mechanics/fledge/Feeds.h"
#include "engine/fledge/Call.h"

namespace nemi::fledge {
namespace {

using namespace detail;

#define BOTH(name) pick<S>(nemi_fdg_feeds_##name, nemi_fdg_feeds_##name##_float)
#define CHARGE items(std::span(laws.whole)), value(laws.base), items(laws.tiers), items(laws.worth)
#define MOUNTS rows.many[0], rows.many[1], rows.many[2], rows.many[3], items(rows.words), items(rows.numbers)

} // namespace

bool soundFeed(FeedLaws laws) { return nemi_fdg_feeds_sound(items(laws)); }
bool soundFeedState(std::span<const uint32_t, 8> state) { return nemi_fdg_feeds_sound_state(items(state)); }
bool feedFits(FeedLaws laws, std::span<const uint32_t, 8> state) { return nemi_fdg_feeds_fits(items(laws), items(state)); }
bool stepFeedRows(FeedLaws laws, std::span<uint32_t, 8> state, uint32_t tick, bool fire, bool reload, bool cancel, FeedDraw draw, void* store, std::span<int64_t, 9> told) {
    return nemi_fdg_feeds_step(items(laws), items(state), tick, fire, reload, cancel, {draw, store}, items(told));
}

template <class S> bool soundChargeLaws(const ChargeLaws<S>& laws) { return BOTH(sound_charge)(CHARGE); }
bool soundChargeState(std::span<const uint32_t, 3> state) { return nemi_fdg_feeds_sound_charged(items(state)); }
template <class S> void chargeReleased(const ChargeLaws<S>& laws, int64_t held, std::span<int64_t, 3> told, std::span<S, 2> out) { BOTH(release)(CHARGE, held, items(told), items(out)); }
template <class S> int32_t stepChargeRows(const ChargeLaws<S>& laws, std::span<uint32_t, 3> state, uint32_t tick, bool held, bool cancel, std::span<int64_t, 3> told, std::span<S, 2> out) {
    return BOTH(charge)(CHARGE, items(state), tick, held, cancel, items(told), items(out));
}

template <class S> bool soundMounts(const MountRows<S>& rows, MountCheck check) { return BOTH(mounts)(MOUNTS, int32_t(check)); }
bool soundMounted(LifeWords mounted) { return nemi_fdg_feeds_sound_mounted(items(mounted)); }
template <class S> bool mountedStats(const MountRows<S>& rows) { return BOTH(stats)(MOUNTS); }

#define FOR(S) \
    template bool soundChargeLaws<S>(const ChargeLaws<S>&); \
    template void chargeReleased<S>(const ChargeLaws<S>&, int64_t, std::span<int64_t, 3>, std::span<S, 2>); \
    template int32_t stepChargeRows<S>(const ChargeLaws<S>&, std::span<uint32_t, 3>, uint32_t, bool, bool, std::span<int64_t, 3>, std::span<S, 2>); \
    template bool soundMounts<S>(const MountRows<S>&, MountCheck); \
    template bool mountedStats<S>(const MountRows<S>&);
FOR(Fixed)
FOR(FloatReal)
#undef FOR

} // namespace nemi::fledge
